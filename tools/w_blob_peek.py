#!/usr/bin/env python3
"""w_blob_peek.py - show only the non-free part of a blob host's asm.

The inlined lwalloc free is ~100 identical instructions in every host; printing
them again wastes attention.  This prints the instructions before the free's
first error path and the instructions after its last store, which is exactly the
code a host reconstruction has to supply.

usage: w_blob_peek.py <unit> [<unit> ...]
"""
import sys, re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def insns(unit):
    t = (ROOT / "build/GF7E01/m4/asm" / f"{unit}.s").read_text()
    out = []
    for m in re.finditer(r"/\* ([0-9A-F]{8}) ([0-9A-F]{8})  ([0-9A-F ]+) \*/\t(.*)", t):
        out.append((m.group(4).strip(), m.group(3).strip()))
    return out


def main():
    for unit in sys.argv[1:]:
        ins = insns(unit)
        start = next((i for i, (s, _) in enumerate(ins) if "lbl_8_rodata_304" in s),
                     len(ins))
        # the free ends at the last store into the free lists
        end = max((i for i, (s, _) in enumerate(ins) if s.startswith(("stwx", "stw r"))),
                  default=len(ins))
        print(f"===== {unit}  ({len(ins)} words)")
        for i, (s, b) in enumerate(ins[:start]):
            print(f"  {i:3d} {b}  {s}")
        print(f"  --- free blob: words {start}..{end} ({end-start} words) ---")
        for i in range(max(end - 2, start), len(ins)):
            print(f"  {i:3d} {ins[i][1]}  {ins[i][0]}")


if __name__ == "__main__":
    main()
