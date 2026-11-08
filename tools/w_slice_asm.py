#!/usr/bin/env python3
"""Print the instructions of a unit listing between two section addresses.

The dtk .s listing puts the section-relative address in the first column of the
`/* ADDR LINKADDR BYTES */` comment and the linked address in the second, so a naive
grep for an address matches the wrong column half the time.  This slices on the first
column only.

    python3 tools/w_slice_asm.py m2:fn_6_6918 0x6C80 0x6CA4
    python3 tools/w_slice_asm.py m2:fn_6_6918 0x6C80 0x6CA4 --raw

--raw keeps the `/* ... */` prefix; the default prints tab-separated mnemonic+operands so a
region can be pasted straight into a transcription note.
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

ROW = re.compile(r"/\*\s+([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]{8})\s+([0-9A-Fa-f ]+?)\s*\*/\s*(.*)$")


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("start", type=lambda s: int(s, 0))
    ap.add_argument("end", type=lambda s: int(s, 0))
    ap.add_argument("--raw", action="store_true")
    a = ap.parse_args()

    module, _, stem = a.unit.rpartition(":")
    asm = M.unit_paths(module or "main", stem)["asm"]
    text = Path(asm).read_text(errors="replace")
    n = 0
    for line in text.splitlines():
        m = ROW.match(line.strip())
        if not m:
            continue
        addr = int(m.group(1), 16)
        if a.start < addr < a.end or addr == a.start:
            if a.raw:
                print(line)
            else:
                print(f"{m.group(4).strip()}")
            n += 1
    if n == 0:
        print(f"w_slice_asm: no instructions in [{a.start:#x},{a.end:#x})", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
