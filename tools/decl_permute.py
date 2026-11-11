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
import math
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


def variants(text: str, decls: list[str], base_start: int, base_end: int,
             cap: int | None = None) -> list[list[str]]:
    """Every declaration order, or a WINDOWED SAMPLE when there are too many.

    `texts[:max]` on a full permutation list only permuted the TAIL: 17 declarations with
    --max 720 scored orders that kept the first 10 fixed, so a lane was told "only the first
    7 are permuted" and could never try moving a leading declaration. Sample permutations of
    every contiguous window instead, leaving the rest in place, so each declaration gets
    moved.
    """
    head = text.splitlines()[:base_start]
    block = text.splitlines()[base_start:base_end]
    tail = text.splitlines()[base_end:]
    total = math.factorial(len(decls)) if len(decls) <= 20 else float("inf")
    if cap is None or total <= cap:
        return [head + list(p) + tail for p in itertools.permutations(decls)]
    size = 6
    while size > 2 and math.factorial(size) * max(1, len(decls) - size + 1) > cap:
        size -= 1
    windows = max(1, len(decls) - size + 1)
    per = max(1, cap // windows)
    out: list[list[str]] = []
    seen: set[tuple] = set()
    import random as _random  # noqa: PLC0415
    rng = _random.Random(0)
    for off in range(windows):
        win = block[off:off + size]
        for perm in itertools.permutations(win):
            key = tuple(block[:off]) + tuple(perm) + tuple(block[off + size:])
            if key in seen:
                continue
            seen.add(key)
            out.append(head + list(key) + tail)
            if len(out) >= cap:
                return out
    # Windowed sampling leaves budget on the table (11 declarations, cap 720 -> 150 orders).
    # Fill the rest with deterministic whole-list shuffles so the cap is actually used.
    base = list(block)
    guard = 0
    while len(out) < cap and guard < cap * 20:
        guard += 1
        cand = base[:]
        rng.shuffle(cand)
        key = tuple(cand)
        if key in seen:
            continue
        seen.add(key)
        out.append(head + list(key) + tail)
    return out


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
    try:
        import body_report as _BR  # noqa: PLC0415
        m = _BR.metrics(obj, retail)
        seq_exact, folded_exact = m["seq_exact"], m["folded_exact"]
    except Exception:  # noqa: BLE001
        seq_exact = folded_exact = None
    # `unit_score.size_equal` can disagree with the word counts (a body of exactly retail's
    # size was reported False, lane241 #727), so take the metrics' own verdict when it exists
    # and fall back to the score only if the measurement failed.
    _size_eq = None
    try:
        _size_eq = m.get("size_equal")
    except Exception:  # noqa: BLE001 - metrics are optional
        _size_eq = None
    if _size_eq is None:
        _size_eq = r.get("size_equal")
    return {"index": index, "pct": r["pct"], "ok": r.get("ok"), "sections": r.get("sections"),
            "seq_exact": seq_exact, "folded_exact": folded_exact,
            "size_equal": _size_eq, "src": str(src)}


def _join_dash_flags(argv: list[str], names=("--flags",)) -> list[str]:
    """Rewrite `--flags -O4,p` to `--flags=-O4,p` before argparse sees it.

    argparse reads a leading `-` as the next OPTION, so the documented
    `--flags -O4,p` died with "argument --flags: expected one argument" while every JSON-argument
    tool accepts the same text (lane188 #569). The value is unambiguous: the token after
    `--flags` belongs to it whatever it starts with.
    """
    out: list[str] = []
    i = 0
    while i < len(argv):
        tok = argv[i]
        if tok in names and i + 1 < len(argv):
            out.append(f"{tok}={argv[i + 1]}")
            i += 2
            continue
        out.append(tok)
        i += 1
    return out


def main(argv: list[str]) -> int:
    argv = _join_dash_flags(list(argv))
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
    ap.add_argument("--json", action="store_true",
                    help="print the full result blob; the default is a short summary")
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
        print(f"{len(decls)} declarations: {math.factorial(len(decls)) if len(decls) <= 20 else 'too many'} "
              f"orders; sampling windowed permutations up to --max {args.max} so every "
              f"declaration is moved", file=sys.stderr)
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

    texts = variants(text, decls, start, end, cap=args.max)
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
    # Rank on the aligned tuple, not the positional pct: all 150 orders of one body scored
    # pct 5.49 while their seq_exact differed (finish8).
    results.sort(key=lambda r: (bool(r.get("size_equal")), r.get("seq_exact") or -1,
                                r.get("folded_exact") or -1, r.get("pct") or -1),
                 reverse=True)
    best = results[0] if results else None
    out = Path(args.out) if args.out else (ROOT / "build" / "scratch" / "decl_permute" / f"{unit}.best.c")
    out.parent.mkdir(parents=True, exist_ok=True)
    if best:
        out.write_text(Path(best["src"]).read_text())
        _store(module, unit, out, compiler, flags, best["pct"])
    if args.json:
        print(json.dumps({"attempts": len(results), "best": best, "best_written": str(out),
                          "ranking": "size_equal, then seq_exact, then folded_exact",
                          "top": results[:5]}, indent=1))
    else:
        # A 720-attempt run used to answer with a blob that buried the verdict; a lane wants
        # "what is the best order and is it installable" first (lane192 #582).
        _b = best or {}
        print(f"decl_permute: {unit}: {len(results)} order(s) tried, "
              f"compiler {args.compiler or 'GC/1.3'} -> best words "
              f"{_b.get('seq_exact')} seq / {_b.get('folded_exact')} folded, "
              f"size_equal {bool(_b.get('size_equal'))}, installable {bool(_b.get('ok'))}; "
              f"best body at {out}"
              + ("" if args.json else " (pass --json for the ranking)"))
    return 0 if best and best.get("ok") else 2


def _store(module: str, unit: str, src: Path, compiler: str, flags, pct: float) -> None:
    try:
        import cand_store  # noqa: PLC0415
        cand_store.save(unit, src, compiler, flags, pct, module=module)
    except Exception as exc:  # noqa: BLE001 - persistence must not lose the best body
        print(f"decl_permute: {unit}: candidate not stored ({exc})", file=sys.stderr)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
