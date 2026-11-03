#!/usr/bin/env python3
"""Give every allocatable section retail's alignment.

`data_fix.py` does this for data units, but it takes the alignment from the first `.balign`
in the split asm, which is `.text`'s (4) - it is not per section.  A unit whose source carries
`__attribute__((aligned(32)))` therefore declares `.data` 32-aligned where retail's object is
8-aligned, and the linker pads the output section before it, shifting every later unit.

This sets sh_addralign of each non-empty allocatable section present in both objects to
retail's value.  Bytes are untouched; only the section header changes.

    python3 tools/w5_section_align.py <candidate.o> <retail.o>
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import pool_sym as P  # noqa: E402


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("candidate")
    ap.add_argument("retail")
    a = ap.parse_args(argv)
    cpath, rpath = Path(a.candidate), Path(a.retail)
    cand, retail = P.Elf(cpath), P.Elf(rpath)
    raw = bytearray(cpath.read_bytes())
    changed = 0
    for i, sec in enumerate(cand.sections):
        if not sec.flags & 0x2 or sec.type == P.SHT_NULL:
            continue
        other = next((s for s in retail.sections if s.name == sec.name), None)
        if other is None or sec.align == other.align:
            continue
        base = cand.e_shoff + i * cand.e_shentsize
        struct.pack_into(">I", raw, base + 32, max(1, other.align))
        changed += 1
        print(f"w5_section_align: {sec.name} {sec.align} -> {other.align}")
    cpath.write_bytes(bytes(raw))
    print(f"w5_section_align: {cpath.name}: {changed} section alignment(s) set from retail")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
