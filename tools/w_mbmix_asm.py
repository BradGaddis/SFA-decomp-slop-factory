#!/usr/bin/env python3
"""w_mbmix: compact asm listing for one unit (mnemonic + operands, no byte columns)."""
from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def find(unit: str) -> Path:
    module, _, stem = unit.rpartition(":")
    base = ROOT / "build" / "GF7E01"
    if module in ("", "main"):
        p = base / "asm" / f"{stem}.s"
        if p.is_file():
            return p
    p = base / module / "asm" / f"{stem}.s"
    if p.is_file():
        return p
    for d in base.iterdir():
        p = d / "asm" / f"{stem}.s"
        if p.is_file():
            return p
    raise SystemExit(f"no asm for {unit}")


def main() -> int:
    path = find(sys.argv[1])
    mask = re.compile(r"^/\* [0-9A-F]+ [0-9A-F]+  (?:[0-9A-F]{2} )* \*/\t")
    for line in path.read_text().splitlines():
        if line.startswith(".fn") or line.startswith(".L_") or line.startswith("/*"):
            print(mask.sub("", line))
        elif line.startswith("\t."):
            print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
