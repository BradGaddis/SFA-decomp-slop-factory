#!/usr/bin/env python3
"""Repoint every relocation against OLDSYM to NEWSYM and add ADDEND bytes.

Retail sometimes references a symbol at a non-zero offset (e.g.
`OSDisableInterrupts+0xc`) where a faithful source spells a distinct symbol
(`__RAS_OSDisableInterrupts_end`).  Text bytes are identical; only the ELF
relocation's symbol index and addend differ.  objcopy cannot express this, so
this fixer rewrites the two 4-byte fields in place (no size change) and leaves
the now-unreferenced OLDSYM for w_repair_strip.py to drop.

    python3 w_reloc_alias_addend.py <obj> <oldsym> <newsym> <addend>
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile


def main(argv: list[str]) -> int:
    if len(argv) != 5:
        sys.exit("usage: w_reloc_alias_addend.py <obj> <oldsym> <newsym> <addend>")
    obj = Path(argv[1])
    old, new, addend = argv[2], argv[3], int(argv[4], 0)
    data = bytearray(obj.read_bytes())

    with obj.open("rb") as fh:
        elf = ELFFile(fh)
        symtab = elf.get_section_by_name(".symtab")
        if symtab is None:
            sys.exit("no .symtab")
        old_idx = new_idx = None
        for i, sym in enumerate(symtab.iter_symbols()):
            if sym.name == old:
                old_idx = i
            elif sym.name == new:
                new_idx = i
        if old_idx is None:
            return 0
        if new_idx is None:
            sys.exit(f"{new}: symbol not found")

        targets = []
        for sec in elf.iter_sections():
            if sec.header.sh_type not in ("SHT_RELA", "SHT_REL"):
                continue
            targets.append((sec.header.sh_type, sec.header.sh_offset,
                            sec.header.sh_size, sec.header.sh_entsize))

    changed = 0
    for sh_type, off, size, entsize in targets:
        if sh_type != "SHT_RELA" or entsize != 12:
            continue
        for pos in range(off, off + size, 12):
            r_offset, r_info, r_addend = struct.unpack_from(">III", data, pos)
            sym = r_info >> 8
            if sym != old_idx:
                continue
            rtype = r_info & 0xFF
            struct.pack_into(">I", data, pos + 4, (new_idx << 8) | rtype)
            struct.pack_into(">I", data, pos + 8, (r_addend + addend) & 0xFFFFFFFF)
            changed += 1

    if changed:
        obj.write_bytes(bytes(data))
        print(f"w_reloc_alias_addend: {old} -> {new}+0x{addend:x} ({changed} reloc(s))")
    else:
        print(f"w_reloc_alias_addend: no relocation against {old}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
