#!/usr/bin/env python3
"""Disassemble a candidate `.o`'s .text with capstone, the way the retail `.s` reads.

    python3 tools/w_relsmall_5_dis.py obj.o [--reloc]
"""
from __future__ import annotations

import argparse
import struct
import subprocess
import sys
from pathlib import Path

from capstone import CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN, Cs


def text_bytes(obj: Path) -> bytes:
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    import match as M
    return M.section_bytes(obj).get(".text", b"")


def relocs(obj: Path) -> dict[int, str]:
    out = subprocess.run(["readelf", "-r", str(obj)], capture_output=True, text=True)
    got = {}
    for ln in out.stdout.splitlines():
        f = ln.split()
        if len(f) >= 5 and f[0].startswith("0") and f[2].startswith("R_PPC"):
            try:
                got[int(f[0], 16)] = " ".join(f[4:])
            except ValueError:
                continue
    return got


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("obj")
    ap.add_argument("--reloc", action="store_true")
    a = ap.parse_args(argv)
    data = text_bytes(Path(a.obj))
    rl = relocs(Path(a.obj)) if a.reloc else {}
    md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
    md.detail = False
    for i, ins in enumerate(md.disasm(data, 0)):
        note = ""
        for off, name in rl.items():
            if off == i * 4:
                note = f"  ; {name}"
        print(f"{i * 4:08X}  {ins.mnemonic:<10s} {ins.op_str}{note}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
