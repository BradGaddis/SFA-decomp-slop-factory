#!/usr/bin/env python3
"""w_tri3_sweep.py - rank compilers/flags for one candidate body.

    python3 tools/w_tri3_sweep.py <unit> <src.c> [--compilers GC/1.3,GC/1.2.5 ...]

Compiles the body once per (compiler, flagset) and reports matched words and the
number of SequenceMatcher edits, so a version difference in loop transforms shows
up as a score, not as a guess.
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
import match as M  # noqa: E402

FLAGSETS = {
    "p": ["-O4,p", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off"],
    "s": ["-O4,s", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off"],
}


def words(b: bytes) -> list[bytes]:
    return [b[i:i + 4] for i in range(0, len(b) - len(b) % 4, 4)]


def one(unit: str, src: Path, comp: str, fname: str) -> tuple:
    module, _, name = unit.partition(":")
    retail = M.unit_paths(module, name)["retail"]
    rw = words(M.section_bytes(retail).get(".text", b""))
    obj = Path(os.environ.get("MWCC_TMP", "/var/tmp/w_tri3/tmp")) / f"{name}_{comp.replace('/', '')}_{fname}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log, used = M.build_like_install(src, obj, comp, FLAGSETS[fname], retail)
    if not ok:
        return (9999, comp, fname, 0, 0, "compile-fail")
    cw = words(M.section_bytes(obj).get(".text", b"") or b"")
    sm = difflib.SequenceMatcher(a=rw, b=cw, autojunk=False)
    edits = sum(max(i2 - i1, j2 - j1) for t, i1, i2, j1, j2 in sm.get_opcodes() if t != "equal")
    eq = sum(1 for a, b in zip(rw, cw) if a == b)
    return (edits, comp, fname, len(cw), len(rw), f"{eq}/{len(rw)}")


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compilers", default="GC/1.3,GC/1.2.5,GC/1.3.2,GC/2.0,GC/2.5,GC/2.6,GC/2.7,GC/3.0a3,GC/3.0a5")
    ap.add_argument("--flags", default="p")
    ap.add_argument("--jobs", type=int, default=6)
    a = ap.parse_args()
    src = Path(a.source)
    jobs = [(c, f) for c in a.compilers.split(",") for f in a.flags.split(",")]
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        res = list(ex.map(lambda j: one(a.unit, src, j[0], j[1]), jobs))
    for r in sorted(res):
        print(f"edits={r[0]:5d} {r[1]:10s} -O4,{r[2]}  cand={r[3]:5d} retail={r[4]:5d} eq={r[5]}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
