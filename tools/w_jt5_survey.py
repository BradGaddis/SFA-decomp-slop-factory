#!/usr/bin/env python3
"""w_jt5: shape survey of the jump-table slice.

For each unit: retail word count, call count, the jump-table symbols it references, whether the
disassembly contains a folded `sym+0x..@ha/@l` address (the form MWCC 4.2 does *not* emit from a
plain array expression - see finding w_jt5-reloc-fold), and the switch compare shapes.
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

UNITS = [
    ("m2", "fn_6_CF40"), ("m2", "fn_6_124E0"), ("m2", "fn_6_FA40"),
    ("m2", "fn_6_4084"), ("m2", "fn_6_153D8"), ("m2", "fn_6_6918"),
    ("m3", "fn_7_3CF8"), ("m3", "fn_7_4F30"), ("m3", "fn_7_3D4"),
    ("m3", "fn_7_1AE4"), ("m3", "fn_7_6264"),
    ("m10", "fn_13_5BA0"), ("m10", "fn_13_8D0C"),
]


def main() -> int:
    for module, unit in UNITS:
        s = (ROOT / "build" / "GF7E01" / module / "asm" / f"{unit}.s").read_text()
        ins = [l for l in s.splitlines() if l.startswith("/*")]
        calls = [l for l in ins if "\tbl " in l]
        tbl = sorted(set(re.findall(r"jumptable_\w+", s)))
        fold = sorted(set(re.findall(r"\w+\+0x[0-9A-Fa-f]+@(?:ha|l)", s)))
        cmpl = len(re.findall(r"\tcmplwi\t", s))
        stm = re.search(r"stmw\s+r(\d+)", s)
        frame = re.search(r"stwu\s+r1, -0x([0-9A-Fa-f]+)\(r1\)", s)
        bctr = s.count("bctr")
        print(f"{module}:{unit:12s} words={len(ins):5d} calls={len(calls):4d} "
              f"btb={len(tbl)} bctr={bctr} cmplwi={cmpl:3d} "
              f"frame=0x{frame.group(1) if frame else '?'} "
              f"firstsave=r{stm.group(1) if stm else '?'} fold={len(fold)}")
        if tbl:
            print("    tables:", ", ".join(tbl))
        if fold:
            print("    fold:", ", ".join(fold[:6]))
    return 0


if __name__ == "__main__":
    sys.exit(main())
