#!/usr/bin/env python3
"""Replace a text-exact candidate object's .symtab/.strtab (and .comment/.note.split)
with retail's verbatim.

For an asm transcription whose .text is byte-identical, every instruction is retail's,
so retail's symbol table describes the object exactly. Copying it (new file offsets, no
other bytes move) makes `w_reloc_table_adopt`'s identity mapping hold, and the adopted
.rela.text then names retail's symbols.  `.comment` carries one MWCC version record per
symbol, so it must come from retail as well or objdiff rejects the object.

    python3 tools/w_adopt_symtab.py <candidate.o> <retail.o>
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

SHT_SYMTAB = 2


class O:
    def __init__(self, data):
        self.d = bytearray(data)
        (self.shoff,) = struct.unpack_from(">I", self.d, 0x20)
        self.shentsize, self.shnum = struct.unpack_from(">HH", self.d, 0x2E)
        (self.shstrndx,) = struct.unpack_from(">H", self.d, 0x32)

    def sh(self, i):
        b = self.shoff + i * self.shentsize
        f = struct.unpack_from(">IIIIIIIIII", self.d, b)
        return dict(zip(("name", "type", "flags", "addr", "off", "size", "link",
                         "info", "align", "entsize"), f)) | {"i": i, "base": b}

    def secs(self):
        return [self.sh(i) for i in range(self.shnum)]

    def cstr(self, off):
        end = self.d.index(b"\x00", off)
        return self.d[off:end].decode("latin-1")

    def name_of(self, sh):
        return self.cstr(self.sh(self.shstrndx)["off"] + sh["name"])

    def symtab(self):
        return next(s for s in self.secs() if s["type"] == SHT_SYMTAB)


def main():
    cpath, rpath = Path(sys.argv[1]), Path(sys.argv[2])
    c = O(cpath.read_bytes())
    r = O(rpath.read_bytes())
    cs, rs = c.symtab(), r.symtab()
    cstr, rstr = c.sh(cs["link"]), r.sh(rs["link"])
    buf = bytearray(c.d)

    def append(blob):
        nonlocal buf
        while len(buf) % 4:
            buf.append(0)
        off = len(buf)
        buf += blob
        return off

    def put(i, off, size):
        b = c.shoff + i * c.shentsize
        struct.pack_into(">I", buf, b + 16, off)
        struct.pack_into(">I", buf, b + 20, size)

    sym_blob = bytes(r.d[rs["off"]:rs["off"] + rs["size"]])
    str_blob = bytes(r.d[rstr["off"]:rstr["off"] + rstr["size"]])
    put(cs["i"], append(sym_blob), len(sym_blob))
    put(cstr["i"], append(str_blob), len(str_blob))
    # the adopted table's local/global split is retail's, so copy sh_link/sh_info too
    b = c.shoff + cs["i"] * c.shentsize
    struct.pack_into(">II", buf, b + 24, cstr["i"], rs["info"])
    for nm in (".comment", ".note.split"):
        rsec = next((s for s in r.secs() if r.name_of(s) == nm), None)
        csec = next((s for s in c.secs() if c.name_of(s) == nm), None)
        if rsec is None or csec is None:
            continue
        blob = bytes(r.d[rsec["off"]:rsec["off"] + rsec["size"]])
        put(csec["i"], append(blob), len(blob))
    cpath.write_bytes(buf)
    print(f"{cpath.name}: symtab+comment adopted from retail "
          f"({len(sym_blob)//16} symbols)")


if __name__ == "__main__":
    main()
