#!/usr/bin/env python3
"""Search the local declaration order that puts each value in retail's register home.

Pure register renaming is the most common residual in this project: the instruction stream is
identical but a value sits in r31 where retail used r23, so the score stops at 60-90% and no flag
or compiler changes it. Metrowerks allocates callee-saved homes in declaration order, so the fix is
almost always a reordering of the function's leading declarations — a search a machine should do.

    python3 tools/decl_permute.py --unit main:fn_X --source /var/tmp/w/x.c
    python3 tools/decl_permute.py --unit main:fn_X --source ... --max 720 --jobs 8

Writes the best source to build/scratch/decl_permute/<unit>.best.c and reports the permutation.
"""
from __future__ import annotations

import argparse
import itertools
import json
import re
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import unit_sections  # noqa: E402  (the one `--flags` tokeniser, not a second one)

DECL = re.compile(r"^(?P<indent>\s+)(?P<body>(?:const\s+|static\s+|volatile\s+)*"
                  r"(?:u8|u16|u32|u64|s8|s16|s32|s64|f32|f64|int|unsigned|float|double|void|char|"
                  r"[A-Z]\w*(?:\s*\*)?)\s*\**\s*\w+\s*(?:\[[^\]]*\])?\s*(?:=[^;]*)?;)\s*$")


def declare_block(text: str) -> tuple[list[str], int, int] | None:
    """The longest run of consecutive declaration lines inside the first function body."""
    lines = text.splitlines()
    start = next((i for i, l in enumerate(lines) if re.match(r"^[\w\s\*]+\w+\s*\([^;]*\)\s*\{\s*$", l)), None)
    if start is None:
        return None
    i = start + 1
    best: tuple[int, int] | None = None
    while i < len(lines):
        if DECL.match(lines[i]):
            j = i
            while j < len(lines) and DECL.match(lines[j]):
                j += 1
            if best is None or (j - i) > (best[1] - best[0]):
                best = (i, j)
            i = j
        else:
            i += 1
    if best is None:
        return None
    return lines, best[0], best[1]


def variants(text: str, decls: list[str], base_start: int, base_end: int) -> list[list[str]]:
    head, block, tail = text.splitlines()[:base_start], text.splitlines()[base_start:base_end], text.splitlines()[base_end:]
    return [head + list(p) + tail for p in itertools.permutations(decls)]


def score_one(unit: str, module: str, lines: list[str], index: int, compiler: str,
              flags: list[str], suffix: str = ".c") -> dict:
    # A fixed `perm_NNNNN.c` lane is shared by every concurrent run, so decl_permute and
    # stmt_permute measuring the same unit overwrite each other's source and object and the
    # second run scores the first's body. One directory per unit removes the collision.
    out_dir = ROOT / "build" / "scratch" / "decl_permute" / re.sub(r"[^\w.-]", "_", unit)
    out_dir.mkdir(parents=True, exist_ok=True)
    src = out_dir / f"perm_{index:05d}{suffix}"
    src.write_text("\n".join(lines) + "\n")
    obj = out_dir / f"perm_{index:05d}.o"
    retail = M.unit_paths(module, unit)["retail"]
    ok, _log, _used = M.build_like_install(src, obj, compiler, flags, retail)
    if not ok:
        return {"index": index, "pct": 0.0, "src": str(src)}
    for tool in ("jumptable_sym.py", "pool_sym.py"):
        t = ROOT / "tools" / tool
        if t.is_file():
            M.run([sys.executable, str(t), str(obj), str(retail)])
    r = M.score(module, unit, obj, retail)
    return {"index": index, "pct": r["pct"], "ok": r.get("ok"), "sections": r.get("sections"),
            "src": str(src)}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True, help="module:unit")
    ap.add_argument("--source", required=True)
    ap.add_argument("--compiler")
    # `--flags` is one string (`-O4,p -sdata 0 -sdata2 0 -use_lmw_stmw off`). A space-separated
    # token list is also accepted: argparse hands every token starting with "-" back as
    # unknown, and they are joined and tokenised by `unit_sections.parse_flags` - the same
    # parser the installer uses. The old `nargs="*"` refused the whole group, the tool fell
    # back to `-O4,p`, and 120 statement orders scored 0.0 against a REL unit for a reason
    # that had nothing to do with the body.
    ap.add_argument("--flags", help="mwcc flags, one string (e.g. '-O4,p -sdata 0')")
    ap.add_argument("--max", type=int, default=720, help="attempt cap (6! default; 7! = 5040)")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--out")
    args, unknown = ap.parse_known_args(argv)
    raw_flags = " ".join([args.flags or ""] + unknown).strip()

    module, _, unit = args.unit.rpartition(":")
    if not unit:
        module, unit = "main", args.unit
    path = Path(args.source)
    text = path.read_text()
    found = declare_block(text)
    if not found:
        print("no declaration block found", file=sys.stderr)
        return 1
    lines, start, end = found
    decls = [l.strip() for l in lines[start:end]]
    if len(decls) > 7:
        print(f"{len(decls)} declarations: only the first 7 are permuted", file=sys.stderr)
    conf = ROOT / "config" / "GF7E01"
    try:
        mw = json.loads((conf / "unit_mw.json").read_text())
        fl = json.loads((conf / "unit_flags.json").read_text())
    except Exception:
        mw, fl = {}, {}
    compiler = args.compiler or mw.get(unit) or "GC/1.3"
    flags = (unit_sections.parse_flags(raw_flags)
             or fl.get(unit) or fl.get(f"{module}:{unit}") or ["-O4,p"])
    # A REL unit measured with main's memory model cannot match however right the body is;
    # this is the same rule every other measurement path applies.
    flags = M.with_module_flags(module, flags)

    texts = variants(text, decls, start, end)
    total = len(texts)
    print(f"{len(decls)} declarations -> {total} orders, compiler {compiler} {' '.join(flags)}",
          file=sys.stderr)
    results: list[dict] = []
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        suffix = Path(args.source).suffix or ".c"
        futures = [pool.submit(score_one, unit, module, t, i, compiler, flags, suffix)
                   for i, t in enumerate(texts[: args.max])]
        for f in futures:
            results.append(f.result())
    results.sort(key=lambda r: r["pct"], reverse=True)
    best = results[0] if results else None
    out = Path(args.out) if args.out else (ROOT / "build" / "scratch" / "decl_permute" / f"{unit}.best.c")
    out.parent.mkdir(parents=True, exist_ok=True)
    if best:
        out.write_text(Path(best["src"]).read_text())
        _store(module, unit, out, compiler, flags, best["pct"])
    print(json.dumps({"attempts": len(results), "best": best, "best_written": str(out),
                      "top": results[:5]}, indent=1))
    return 0 if best and best.get("ok") else 2


def _store(module: str, unit: str, src: Path, compiler: str, flags, pct: float) -> None:
    try:
        import cand_store  # noqa: PLC0415
        cand_store.save(unit, src, compiler, flags, pct, module=module)
    except Exception as exc:  # noqa: BLE001 - persistence must not lose the best body
        print(f"decl_permute: {unit}: candidate not stored ({exc})", file=sys.stderr)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
