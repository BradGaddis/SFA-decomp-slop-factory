#!/usr/bin/env python3
"""w_rel10_sweep.py - compile every candidate in a directory and rank them honestly.

A wave writes variants faster than it can read scores. Positional word count is a bad
ranking: one missing instruction makes every later word differ, so a variant that closed
a home move can look worse than one that did not. Rank by sequence alignment (difflib on
32-bit words) and report words, pct, edit distance and what the first real edit is.

    python3 tools/w_rel10_sweep.py --unit m4:fn_8_4711C --dir /var/tmp/w_rel10/cand/x \\
        --compiler GC/1.3 --flags -O4,p --jobs 8 [--top 10] [--best FILE]

Exit 0 when some candidate is byte-exact with equal relocations.
"""
from __future__ import annotations

import argparse
import difflib
import os
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

TMP = Path(os.environ.get("MWCC_TMP", "/var/tmp/w_rel10/tmp"))


def words(b: bytes) -> list[bytes]:
    return [b[i:i + 4] for i in range(0, len(b) - len(b) % 4, 4)]


def one(module: str, name: str, src: Path, compiler: str, flags: list[str],
        retail_text: list, outdir: Path) -> dict:
    obj = outdir / (src.stem + "-" + compiler.replace("/", "_") + ".o")
    ok, log, used = M.build_like_install(src, obj, compiler, flags, M.unit_paths(module, name)["retail"])
    if not ok:
        return {"src": src.name, "path": str(src), "ok": False,
                "why": log.strip().splitlines()[-1][:160] if log.strip() else "compile fail"}
    try:
        ct = words(M.section_bytes(obj).get(".text", b""))
    except Exception:  # noqa: BLE001
        return {"src": src.name, "path": str(src), "ok": False, "why": "no .text"}
    sm = difflib.SequenceMatcher(a=retail_text, b=ct, autojunk=False)
    edits = 0
    first = None
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        edits += max(i2 - i1, j2 - j1)
        if first is None:
            first = (tag, i1, ct[j1:j1 + 2], retail_text[i1:i1 + 2])
    pct = 100.0 * sum(1 for a, b in zip(retail_text, ct) if a == b) / max(len(retail_text), 1)
    exact = not edits and len(retail_text) == len(ct)
    reloc = None
    if exact:
        reloc = M.relocations(M.unit_paths(module, name)["retail"]) == M.relocations(obj)
    return {"src": src.name, "path": str(src), "ok": True, "words": len(ct), "pct": pct, "edits": edits,
            "exact": exact, "reloc": reloc, "first": first, "obj": str(obj)}


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--dir", required=True)
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--top", type=int, default=8)
    ap.add_argument("--best", default="")
    a = ap.parse_args()

    module, _, name = a.unit.rpartition(":")
    if not name:
        module, name = "main", a.unit
    # `-O4,p` carries a comma inside one flag, so split on whitespace only.
    flags = M.with_module_flags(module, a.flags.split())
    retail = M.unit_paths(module, name)["retail"]
    retail_text = words(M.section_bytes(retail).get(".text", b""))
    srcdir = Path(a.dir)
    srcs = sorted(p for p in srcdir.iterdir() if p.suffix in (".c", ".cp", ".cpp"))
    outdir = TMP / "sweep" / f"{module}_{name}"
    outdir.mkdir(parents=True, exist_ok=True)

    comps = list(M.MW_VERSIONS) if a.compiler in ("all", "*") else [a.compiler]
    if len(comps) > 1:
        comps = sorted((p.name for p in M.COMPILERS.glob("GC/*")), key=lambda s: s)
        comps = ["GC/" + c for c in comps]

    jobs = [(s, c) for c in comps for s in srcs]

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        res = list(ex.map(
            lambda sc: one(module, name, sc[0], sc[1], flags, retail_text, outdir),
            jobs))
    for (s, c), r in zip(jobs, res):
        r["src"] = f"{c}/{r['src']}"

    good = [r for r in res if r["ok"]]
    bad = [r for r in res if not r["ok"]]
    good.sort(key=lambda r: (r["edits"], -r["pct"]))
    print(f"{a.unit}: retail {len(retail_text)} words, {len(srcs)} candidates "
          f"({len(bad)} did not compile), flags={' '.join(flags)}")
    for r in good[:a.top]:
        mark = "*" if r["exact"] else " "
        f = r["first"]
        where = ""
        if f:
            where = f" first@w{f[1]} {f[0]} cand={[w.hex() for w in f[2]]} retail={[w.hex() for w in f[3]]}"
        print(f" {mark} {r['edits']:4d} edits {r['pct']:6.2f}% {r['words']:4d}w "
              f"reloc={r['reloc']} {r['src']}{where}")
    for r in bad[:4]:
        print(f"   COMPILE {r['src']}: {r['why']}")
    hits = [r for r in good if r["exact"] and r["reloc"]]
    if hits:
        print(f"EXACT {hits[0]['src']} {hits[0]['obj']}")
        if a.best:
            Path(a.best).write_text(Path(hits[0]["path"]).read_text())
        return 0
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
