#!/usr/bin/env python3
"""Rewrite an mwcc "folded" data relocation back to the symbol it names.

THE BLOCKER
-----------
mwcc resolves a reference to an object it has *already emitted* in the same section
into a section-relative constant.  A data unit whose tables point at symbols defined
earlier in the same unit therefore comes out with

    R_PPC_ADDR32   ...data.0 + 44          instead of  lbl_802603C8 + 0

`...data.0` is a local NOTYPE symbol mwcc invents at the start of `.data`.  The
linked address is identical - the addend already carries the offset - but the retail
object names the symbol, so the relocation list differs and the unit cannot be
scored or promoted.

WHAT THIS DOES
--------------
For every relocation that targets one of those pseudo symbols, resolve the address
(section-relative value + addend), find the greatest defined object symbol at or
below that address in the same section, and re-point the relocation at it with the
remaining offset as the addend.  No bytes, section sizes or symbol values change.

    python3 tools/data_fold.py <candidate.o>
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

ELF_MAGIC = b"\x7fELF"
SHT_SYMTAB = 2
SHT_RELA = 4
STT_OBJECT = 1
STB_LOCAL = 0


class Elf:
    def __init__(self, blob: bytearray):
        self.b = blob
        if blob[:4] != ELF_MAGIC or blob[4] != 1 or blob[5] != 2:
            raise ValueError("not a 32-bit big-endian ELF")
        self.shoff, = struct.unpack(">I", blob[0x20:0x24])
        self.shentsize, self.shnum, self.shstrndx = struct.unpack(">HHH", blob[0x2E:0x34])

    def sh(self, i: int) -> dict:
        off = self.shoff + i * self.shentsize
        name, typ, flags, addr, offset, size, link, info, align, entsize = \
            struct.unpack(">IIIIIIIIII", self.b[off:off + 40])
        return {"name": name, "type": typ, "flags": flags, "addr": addr,
                "offset": offset, "size": size, "link": link, "info": info,
                "align": align, "entsize": entsize}

    def cstr(self, off: int) -> str:
        end = self.b.index(b"\x00", off)
        return self.b[off:end].decode("latin-1")


def symbols(e: Elf, symtab_index: int):
    sh = e.sh(symtab_index)
    strtab = e.sh(sh["link"])
    out = []
    for i in range(sh["size"] // 16):
        off = sh["offset"] + i * 16
        name, value, size, info, other, shndx = struct.unpack(">IIIBBH", e.b[off:off + 16])
        out.append({"index": i, "name": e.cstr(strtab["offset"] + name), "value": value,
                    "size": size, "info": info, "other": other, "shndx": shndx,
                    "offset": off})
    return out


def main(argv: list[str]) -> int:
    if not argv:
        print(__doc__)
        return 2
    path = Path(argv[0])
    e = Elf(bytearray(path.read_bytes()))
    symtab_index = next((i for i in range(e.shnum) if e.sh(i)["type"] == SHT_SYMTAB), None)
    if symtab_index is None:
        print("no symtab")
        return 0
    syms = symbols(e, symtab_index)
    pseudo = {s["index"]: s for s in syms
              if s["name"].startswith("...") and (s["info"] & 0xF) == 0}
    if not pseudo:
        print(f"{path.name}: no folded relocations")
        return 0
    by_section: dict[int, list[dict]] = {}
    for s in syms:
        if (s["info"] & 0xF) == STT_OBJECT and s["index"] not in pseudo and s["shndx"] < 0xFF00:
            by_section.setdefault(s["shndx"], []).append(s)
    for v in by_section.values():
        v.sort(key=lambda s: s["value"])
    fixed = 0
    for i in range(e.shnum):
        sh = e.sh(i)
        if sh["type"] != SHT_RELA:
            continue
        target = sh["info"]
        for k in range(sh["size"] // 12):
            off = sh["offset"] + k * 12
            r_offset, r_info, r_addend = struct.unpack(">IIi", e.b[off:off + 12])
            sym_index = r_info >> 8
            if sym_index not in pseudo:
                continue
            ps = pseudo[sym_index]
            addr = ps["value"] + r_addend
            cands = [s for s in by_section.get(target, []) if s["value"] <= addr]
            if not cands:
                continue
            best = cands[-1]
            new_index = best["index"]
            new_addend = addr - best["value"]
            if new_index == sym_index and new_addend == r_addend:
                continue
            e.b[off:off + 12] = struct.pack(">IIi", r_offset, (new_index << 8) | (r_info & 0xFF),
                                           new_addend)
            fixed += 1
    path.write_bytes(e.b)
    print(f"{path.name}: {fixed} folded relocation(s) retargeted")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
