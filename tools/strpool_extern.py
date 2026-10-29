#!/usr/bin/env python3
"""Turn an mwcc string pool into a reference to the retail pool symbol.

A function unit whose C source uses string literals makes mwcc emit the whole
pool in the unit's own `.data` under a compiler-named label (``...data.0``), so
the unit object carries data the retail split object does not own and the link
would duplicate bytes that the data unit already provides. The retail object
just refers to the pool symbol (``lbl_80269C70``) at its retail address.

This rewrites the object so that the pool label becomes an undefined global
with the retail name, and the local `.data` section contributes nothing:

  * the pool label is renamed to <symbol>, made GLOBAL/UND,
  * every other symbol defined in that section becomes UND,
  * the section loses SHF_ALLOC and its size, so the linker emits no bytes.

    python3 tools/strpool_extern.py build/GF7E01/src/<unit>.o lbl_80269C70
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

SHT_SYMTAB = 2
SHF_ALLOC = 0x2
STB_GLOBAL = 1
STT_NOTYPE = 0
SHN_UNDEF = 0


class Elf:
    def __init__(self, data: bytes) -> None:
        self.d = bytearray(data)
        if self.d[:4] != b"\x7fELF" or self.d[4] != 1:
            raise SystemExit("not a 32-bit ELF object")
        if self.d[5] != 2:
            raise SystemExit("not a big-endian ELF object")
        (self.shoff,) = struct.unpack_from(">I", self.d, 0x20)
        self.shentsize, self.shnum, self.shstrndx = struct.unpack_from(">HHH", self.d, 0x2E)

    def sh(self, i: int) -> dict:
        base = self.shoff + i * self.shentsize
        name, typ, flags, addr, off, size, link, info, align, entsize = struct.unpack_from(
            ">IIIIIIIIII", self.d, base)
        return {"i": i, "base": base, "name": name, "type": typ, "flags": flags,
                "addr": addr, "off": off, "size": size, "link": link, "info": info,
                "align": align, "entsize": entsize}

    def sections(self) -> list[dict]:
        return [self.sh(i) for i in range(self.shnum)]

    def cstr(self, off: int) -> str:
        end = self.d.index(b"\x00", off)
        return self.d[off:end].decode("latin-1")

    def section_name(self, sh: dict) -> str:
        return self.cstr(self.sh(self.shstrndx)["off"] + sh["name"])

    def symbols(self) -> list[dict]:
        symtab = next(s for s in self.sections() if s["type"] == SHT_SYMTAB)
        strtab = self.sh(symtab["link"])
        out = []
        for i in range(symtab["size"] // symtab["entsize"]):
            base = symtab["off"] + i * symtab["entsize"]
            name, value, size, info, other, shndx = struct.unpack_from(">IIIBBH", self.d, base)
            out.append({"i": i, "base": base, "name_off": name,
                        "name": self.cstr(strtab["off"] + name) if name else "",
                        "value": value, "size": size, "info": info, "other": other,
                        "shndx": shndx, "strtab": strtab})
        return out

    def add_strtab_name(self, strtab: dict, name: str) -> int:
        """Append `name` to a string table, shifting later sections' offsets."""
        text = name.encode() + b"\x00"
        end = strtab["off"] + strtab["size"]
        grow = len(text)
        # The section header table itself moves, so fix it up before the insert.
        self.d[end:end] = text
        for sh in self.sections_at(self.shoff + grow):
            if sh["i"] == 0 or sh["off"] < end:
                continue
            struct.pack_into(">I", self.d, sh["base"] + 16, sh["off"] + grow)
        struct.pack_into(">I", self.d, 0x20, self.shoff + grow)
        struct.pack_into(">I", self.d, strtab["base"] + grow + 20, strtab["size"] + grow)
        return strtab["size"]  # offset of the appended string

    def sections_at(self, shoff: int) -> list[dict]:
        out = []
        for i in range(self.shnum):
            base = shoff + i * self.shentsize
            name, typ, flags, addr, off, size, link, info, align, entsize = struct.unpack_from(
                ">IIIIIIIIII", self.d, base)
            out.append({"i": i, "base": base, "name": name, "type": typ, "flags": flags,
                        "addr": addr, "off": off, "size": size, "link": link,
                        "info": info, "align": align, "entsize": entsize})
        return out


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        print(__doc__)
        return 2
    path, symbol = Path(argv[0]), argv[1]
    elf = Elf(path.read_bytes())
    syms = elf.symbols()
    pool = next((s for s in syms
                 if s["shndx"] not in (0, 0xFFF1, 0xFFF2)
                 and elf.section_name(elf.sh(s["shndx"])) == ".data"
                 and s["name"].endswith("data.0")), None)
    if pool is None:
        print(f"{path.name}: no mwcc string pool label found; nothing to do")
        return 0
    data_sh = elf.sh(pool["shndx"])
    name_off = elf.add_strtab_name(pool["strtab"], symbol)
    # Reload: the insertion shifted the section table and every later section.
    elf = Elf(bytes(elf.d))
    syms = elf.symbols()
    data_sh = next(s for s in elf.sections() if elf.section_name(s) == ".data")
    for s in syms:
        if s["shndx"] != data_sh["i"] or not s["name"]:
            continue
        base = s["base"]
        info = (STB_GLOBAL << 4) | STT_NOTYPE
        name = name_off if s["shndx"] == pool["shndx"] and s["value"] == 0 and s["name"] == pool["name"] else s["name_off"]
        struct.pack_into(">IIIBBH", elf.d, base, name, 0, 0, info if name == name_off else 0,
                         0, SHN_UNDEF)
    # The section must not be allocated and must contribute no bytes.
    struct.pack_into(">I", elf.d, data_sh["base"] + 8, data_sh["flags"] & ~SHF_ALLOC)
    struct.pack_into(">I", elf.d, data_sh["base"] + 20, 0)
    struct.pack_into(">I", elf.d, data_sh["base"] + 16, data_sh["off"])
    path.write_bytes(bytes(elf.d))
    print(f"{path.name}: pool label -> UND {symbol}, .data dropped "
          f"({data_sh['size']} bytes)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
