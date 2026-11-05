#!/usr/bin/env python3
"""w_fam_try: compile a candidate and report the opcode-level residual against retail.

    python3 tools/w_fam_try.py mbg0:fn_19_7E60 /var/tmp/w_fam/src/a.c [more.c ...]
        [--compiler GC/1.3] [--flag -O4,p] [--show 12]

Prints one line per candidate: `file  words  mismatched  (ins/del/rep)` and, when
the candidate is not exact, the first --show disagreeing rows. Exit 0 if any
candidate is word-exact.
"""
from __future__ import annotations

import argparse
import difflib
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_side as S  # noqa: E402


def rows_for(unit: str, cand: list[str]):
    rally = S.retail(unit)
    sm = difflib.SequenceMatcher(None, rally, cand, autojunk=False)
    rows = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            for k in range(i2 - i1):
                rows.append((i1 + k, rally[i1 + k], cand[j1 + k], " "))
        elif tag == "insert":
            for k in range(j2 - j1):
                rows.append((i1 + k, "", cand[j1 + k], "+"))
        elif tag == "delete":
            for k in range(i2 - i1):
                rows.append((i1 + k, rally[i1 + k], "", "-"))
        else:
            n = min(i2 - i1, j2 - j1)
            for k in range(n):
                rows.append((i1 + k, rally[i1 + k], cand[j1 + k], "|"))
            for k in range(i1 + n, i2):
                rows.append((k, rally[k], "", "-"))
            for k in range(j1 + n, j2):
                rows.append((i1 + n, "", cand[k], "+"))
    return rally, cand, rows


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("sources", nargs="+")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flag", action="append", default=[])
    ap.add_argument("--show", type=int, default=12)
    a = ap.parse_args(argv)
    flags = a.flag or ["-O4,p"]
    out = ROOT / "build" / "scratch" / "w_fam"
    out.mkdir(parents=True, exist_ok=True)
    best = None
    for src in a.sources:
        obj = out / (Path(src).stem + "_t.o")
        ok, log = M.build(Path(src), obj, a.compiler, flags)
        if not ok:
            msg = (log.strip().splitlines() or [""])[-1][:160]
            print(f"{Path(src).name:32s} COMPILE-FAIL {msg}")
            continue
        cand = S.disassemble(obj)
        rally, cand, rows = rows_for(a.unit, cand)
        mism = sum(1 for r in rows if r[3] != " ")
        ins = sum(1 for r in rows if r[3] == "+")
        dele = sum(1 for r in rows if r[3] == "-")
        rep = sum(1 for r in rows if r[3] == "|")
        print(f"{Path(src).name:32s} words {len(cand):4d}/{len(rally):4d} mismatched {mism:4d}"
              f" (ins {ins} del {dele} rep {rep})")
        if mism == 0:
            return 0
        if best is None or mism < best[0]:
            best = (mism, rows)
    if best and a.show:
        for addr, r, c, mark in best[1][:a.show]:
            print(f"  {addr * 4:04X} {mark} R:{r:<34} C:{c}")
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
