#!/usr/bin/env python3
"""w_tri3_shape.py - mnemonic-level diff (source shape, registers ignored).

    python3 tools/w_tri3_shape.py <unit> <src.c> [--compiler GC/1.3] [-c N]

Prints every non-equal block of the mnemonic streams with retail word indices, so
a structural delta (a missing counter, an extra load) is one block instead of a
cascade.
"""
from __future__ import annotations

import argparse
import difflib
import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402
from w_tri3_score import mnemonics  # noqa: E402

FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off"]


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("-c", type=int, default=3)
    a = ap.parse_args()
    module, _, name = a.unit.partition(":")
    retail = M.unit_paths(module, name)["retail"]
    obj = Path(os.environ.get("MWCC_TMP", "/var/tmp/w_tri3/tmp")) / f"shape_{name}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log, used = M.build_like_install(Path(a.source), obj, a.compiler, FLAGS, retail)
    if not ok:
        print("COMPILE FAILED", log[-1200:])
        return 1
    A = mnemonics(retail)
    B = mnemonics(obj)
    sm = difflib.SequenceMatcher(a=A, b=B, autojunk=False)
    for t, i1, i2, j1, j2 in sm.get_opcodes():
        if t == "equal":
            continue
        print(f"--- {t} retail[{i1}:{i2}] cand[{j1}:{j2}]  (delta {len(A)-len(B):+d} total)")
        lo = max(0, i1 - a.c)
        for k in range(lo, i1):
            print(f"  R {k:4d}  {A[k]}")
        for k in range(i1, i2):
            print(f"  R {k:4d}  {A[k]}   <-- retail only")
        for k in range(j1, j2):
            print(f"  C {k:4d}  {B[k]}   <-- cand only")
    print(f"retail {len(A)} instrs, cand {len(B)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
