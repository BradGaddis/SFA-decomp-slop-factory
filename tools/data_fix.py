#!/usr/bin/env python3
"""Make a compiled data unit link at its retail address.

Two mwcc artefacts push a reconstructed data unit off its address:

* mwcc attaches a `.comment` section to every object. When it is present mwldeppc
  drops data symbols nothing references and repacks the survivors, so a table
  emitted as several arrays shrinks and every following symbol moves.
* `.data` always comes out with sh_addralign 8, while retail's split unit is often
  4-aligned, so the fragment gets rounded up by another 4 bytes.

Removing `.comment` and lowering the alignment to the retail value fixes both.
The hash gate then proves the placement.

    python3 tools/data_fix.py build/GF7E01/src/<unit>.o <unit>
"""
from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OBJCOPY = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objcopy"
sys.path.insert(0, str(ROOT / "tools"))

import data_align  # noqa: E402


def retail_align(unit: str) -> int:
    asm = ROOT / "build" / "GF7E01" / "asm" / f"{unit}.s"
    if not asm.is_file():
        return 4
    m = re.search(r"^\s*\.balign\s+(\d+)", asm.read_text(errors="replace"), re.M)
    return int(m.group(1)) if m else 4


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        print(__doc__)
        return 2
    obj, unit = Path(argv[0]), argv[1]
    subprocess.run([str(OBJCOPY), "--remove-section=.comment", str(obj)], check=False)
    align = retail_align(unit)
    changed = data_align.patch(obj, align)
    print(f"{obj.name}: comment removed, align {align} {' '.join(changed)}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
