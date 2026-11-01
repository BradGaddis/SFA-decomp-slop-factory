#!/usr/bin/env python3
"""Set the alignment of an object's data sections to match the retail split unit.

mwcc always emits `.data` with sh_addralign 8, but retail's split data units are
placed at whatever alignment the original object had - often 4. The linker honours
the input section alignment, so a 4-aligned retail table emitted from C lands 4
bytes late (or forces 4 bytes of pad) and every following symbol moves.

This rewrites the section header alignment field in place. It touches no bytes,
no relocations and no symbol values, and the hash gate proves the placement.

    python3 tools/data_align.py build/GF7E01/src/auto_07_802268B4_data.o 4
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

SECTIONS = {".data", ".sdata", ".sdata2", ".rodata", ".bss", ".sbss", ".sbss2"}


def patch(path: Path, align: int) -> list[str]:
    blob = bytearray(path.read_bytes())
    if blob[:4] != b"\x7fELF" or blob[4] != 1:
        return ["not a 32-bit ELF"]
    shoff, = struct.unpack(">I", blob[0x20:0x24])
    shentsize, shnum, shstrndx = struct.unpack(">HHH", blob[0x2E:0x34])
    strtab_off, = struct.unpack(">I", blob[shoff + shstrndx * shentsize + 0x10:][:4])
    changed = []
    for i in range(shnum):
        base = shoff + i * shentsize
        name_off, sh_type = struct.unpack(">II", blob[base:base + 8])
        # A NOBITS section (.bss/.sbss) carries an alignment too, and the linker honours it
        # exactly as for a section with contents: a `.bss` packed at 4 in retail forces the
        # same placement on the linked section.
        if sh_type not in (1, 8):  # SHT_PROGBITS, SHT_NOBITS
            continue
        end = blob.index(b"\x00", strtab_off + name_off)
        name = blob[strtab_off + name_off:end].decode()
        if name in SECTIONS:
            off = base + 0x20  # sh_addralign
            old, = struct.unpack(">I", blob[off:off + 4])
            if old != align:
                blob[off:off + 4] = struct.pack(">I", align)
                changed.append(f"{name}:{old}->{align}")
    if changed:
        path.write_bytes(bytes(blob))
    return changed


def alignment(path: Path, section: str) -> int | None:
    """sh_addralign of one section, read back from the object on disk."""
    blob = path.read_bytes()
    if blob[:4] != b"\x7fELF" or blob[4] != 1:
        return None
    shoff, = struct.unpack(">I", blob[0x20:0x24])
    shentsize, shnum, shstrndx = struct.unpack(">HHH", blob[0x2E:0x34])
    strtab_off, = struct.unpack(">I", blob[shoff + shstrndx * shentsize + 0x10:][:4])
    for i in range(shnum):
        base = shoff + i * shentsize
        name_off, = struct.unpack(">I", blob[base:base + 4])
        end = blob.index(b"\x00", strtab_off + name_off)
        if blob[strtab_off + name_off:end].decode() == section:
            return struct.unpack(">I", blob[base + 0x20:base + 0x24])[0]
    return None


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        print(__doc__)
        return 2
    path, align = Path(argv[0]), int(argv[1], 0)
    changed = patch(path, align)
    if changed:
        print(f"{path.name}: " + " ".join(changed))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
