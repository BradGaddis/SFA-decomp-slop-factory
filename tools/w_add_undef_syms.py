#!/usr/bin/env python3
"""Append the retail object's undefined symbols that a candidate object lacks.

Used after an asm transcription: instructions that reference a small-data/absolute
symbol with a numeric operand carry no symbol, so retail's relocation table names a
symbol the candidate's symtab never mentions and `w_reloc_table_adopt` refuses.  Adding
the missing *undefined* symbols (verbatim retail names) lets the adopt step map every
retail relocation onto a candidate index.  Nothing is defined and no section bytes move:
.symtab and .strtab are copied to new file offsets with the extra entries.

    python3 tools/w_add_undef_syms.py <candidate.o> <retail.o>

Exit 0 = symbols added (or nothing missing); 2 = unreadable object.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

SHT_SYMTAB = 2
STB_GLOBAL = 1
STT_NOTYPE = 0
SHN_UNDEF = 0


class Obj:
    def __init__(self, data: bytes) -> None:
        self.d = bytearray(data)
        if self.d[:4] != b"\x7fELF" or self.d[4] != 1 or self.d[5] != 2:
            raise SystemExit("not a big-endian 32-bit ELF object")
        (self.shoff,) = struct.unpack_from(">I", self.d, 0x20)
        self.shentsize, self.shnum, _ = struct.unpack_from(">HHH", self.d, 0x2E)

    def sh(self, i: int) -> dict:
        base = self.shoff + i * self.shentsize
        f = struct.unpack_from(">IIIIIIIIII", self.d, base)
        keys = ("name", "type", "flags", "addr", "off", "size", "link", "info",
                "align", "entsize")
        out = dict(zip(keys, f))
        out.update({"i": i, "base": base})
        return out

    def sections(self):
        return [self.sh(i) for i in range(self.shnum)]

    def cstr(self, off: int) -> str:
        end = self.d.index(b"\x00", off)
        return self.d[off:end].decode("latin-1")

    def symtab(self):
        return next(s for s in self.sections() if s["type"] == SHT_SYMTAB)

    def symbols(self):
        st = self.symtab()
        strtab = self.sh(st["link"])
        out = []
        for i in range(st["size"] // st["entsize"]):
            base = st["off"] + i * st["entsize"]
            name, value, size, info, other, shndx = struct.unpack_from(">IIIBBH", self.d, base)
            out.append({"i": i, "name": self.cstr(strtab["off"] + name) if name else "",
                        "value": value, "size": size, "info": info, "other": other,
                        "shndx": shndx})
        return out


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    cand_path, retail_path = Path(sys.argv[1]), Path(sys.argv[2])
    c = Obj(cand_path.read_bytes())
    r = Obj(retail_path.read_bytes())
    have = {s["name"] for s in c.symbols() if s["name"]}
    want = [s for s in r.symbols() if s["shndx"] == SHN_UNDEF and s["name"] and s["name"] not in have]
    if not want:
        print(f"{cand_path.name}: nothing missing")
        return
    st = c.symtab()
    strtab = c.sh(st["link"])
    entsize = st["entsize"] or 16
    db = bytearray(c.d)
    str_blob = bytes(db[strtab["off"]:strtab["off"] + strtab["size"]])
    new_str = bytearray(str_blob)
    if not new_str or new_str[-1] != 0:
        new_str.append(0)
    sym_blob = bytearray(db[st["off"]:st["off"] + st["size"]])
    for s in want:
        name_off = len(new_str)
        new_str += s["name"].encode("latin-1") + b"\x00"
        info = (STB_GLOBAL << 4) | STT_NOTYPE
        sym_blob += struct.pack(">IIIBBH", name_off, 0, 0, info, 0, SHN_UNDEF)
    # append both blobs, 4-aligned
    buf = bytearray(db)
    while len(buf) % 4:
        buf.append(0)
    str_off = len(buf)
    buf += new_str
    while len(buf) % 4:
        buf.append(0)
    sym_off = len(buf)
    buf += sym_blob
    # rewrite section headers
    def put_sh(i, off, size):
        base = c.shoff + i * c.shentsize
        struct.pack_into(">I", buf, base + 16, off)
        struct.pack_into(">I", buf, base + 20, size)
    put_sh(strtab["i"], str_off, len(new_str))
    put_sh(st["i"], sym_off, len(sym_blob))
    cand_path.write_bytes(buf)
    print(f"{cand_path.name}: added {len(want)} undefined symbol(s): "
          + ", ".join(s["name"] for s in want[:6]) + ("..." if len(want) > 6 else ""))


if __name__ == "__main__":
    main()
