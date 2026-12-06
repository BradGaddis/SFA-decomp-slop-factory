#!/usr/bin/env python3
"""Add retail's extab/extabindex (and their .rela sections) to a text-exact object.

An asm transcription of a C++ unit has retail's .text but none of the exception
sections the retail split owns, so section equality fails even though every
instruction matches.  This copies those sections' bytes and relocations from retail
and appends section headers, rewriting e_shoff/e_shnum.  Nothing in .text changes.

    python3 tools/w_adopt_sections.py <candidate.o> <retail.o> [names...]
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

DEFAULT = ("extab", "extabindex", ".relaextab", ".relaextabindex",
           ".relaextabindex", ".relaextab")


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


def main():
    cpath, rpath = Path(sys.argv[1]), Path(sys.argv[2])
    names = sys.argv[3:] or list(DEFAULT)
    c = O(cpath.read_bytes())
    r = O(rpath.read_bytes())
    have = {c.name_of(s) for s in c.secs()}
    todo = [n for n in names if n not in have
            and any(r.name_of(s) == n for s in r.secs())]
    todo = [n for i, n in enumerate(todo) if n not in todo[:i]]
    if not todo:
        print(f"{cpath.name}: nothing to adopt")
        return
    buf = bytearray(c.d)

    def append(blob, align=4):
        nonlocal buf
        while len(buf) % align:
            buf.append(0)
        off = len(buf)
        buf += blob
        return off

    # new shstrtab with the missing names appended
    shstr = c.sh(c.shstrndx)
    shstr_blob = bytearray(c.d[shstr["off"]:shstr["off"] + shstr["size"]])
    if not shstr_blob or shstr_blob[-1] != 0:
        shstr_blob.append(0)
    name_off = {}
    for n in todo:
        name_off[n] = len(shstr_blob)
        shstr_blob += n.encode() + b"\x00"
    new_shstr_off = append(bytes(shstr_blob), 1)

    # build the new section header table: existing headers + new ones
    old_tbl = bytes(c.d[c.shoff:c.shoff + c.shnum * c.shentsize])
    tbl = bytearray(old_tbl)
    sec_index = {}
    for n in todo:
        rs = next(s for s in r.secs() if r.name_of(s) == n)
        blob = bytes(r.d[rs["off"]:rs["off"] + rs["size"]])
        align = max(1, rs["align"] or 1)
        off = append(blob, align)
        sec_index[n] = len(tbl) // c.shentsize
        tbl += struct.pack(">IIIIIIIIII", name_off[n], rs["type"], rs["flags"], 0,
                           off, rs["size"], 0, 0, rs["align"], rs["entsize"])
    # newly added indices as they will appear
    new_base = c.shnum
    new_index = {n: new_base + k for k, n in enumerate(todo)}
    symtab_i = next(s["i"] for s in c.secs() if s["type"] == 2)
    text_i = next(s["i"] for s in c.secs() if c.name_of(s) == ".text")
    # fix link/info of appended relocation sections
    for k, n in enumerate(todo):
        if not n.startswith(".rela"):
            continue
        rs = next(s for s in r.secs() if r.name_of(s) == n)
        target_name = r.name_of(r.sh(rs["info"])) if rs["info"] < r.shnum else ".text"
        info = new_index.get(target_name, text_i)
        b = new_base * c.shentsize + k * c.shentsize
        struct.pack_into(">II", tbl, b + 24, symtab_i, info)

    # rewrite st_shndx in the (already adopted) symtab from retail's section indices
    # to the candidate's, by section name.
    cand_by_name = {c.name_of(c.sh(i)): i for i in range(c.shnum)}
    cand_by_name.update(new_index)
    sym_b = next(i for i in range((len(tbl)) // c.shentsize)
                 if struct.unpack_from(">I", tbl, i * c.shentsize + 4)[0] == 2)
    sym_off, = struct.unpack_from(">I", tbl, sym_b * c.shentsize + 16)
    sym_size, = struct.unpack_from(">I", tbl, sym_b * c.shentsize + 20)
    ents = struct.unpack_from(">I", tbl, sym_b * c.shentsize + 36)[0] or 16
    for i in range(sym_size // ents):
        b = sym_off + i * ents
        shndx, = struct.unpack_from(">H", buf, b + 14)
        if 0 < shndx < r.shnum:
            nm = r.name_of(r.sh(shndx))
            if nm in cand_by_name:
                struct.pack_into(">H", buf, b + 14, cand_by_name[nm])
    # append the new table and repoint e_shoff
    while len(buf) % 4:
        buf.append(0)
    new_shoff = len(buf)
    buf += tbl
    struct.pack_into(">I", buf, 0x20, new_shoff)
    struct.pack_into(">H", buf, 0x30, c.shnum + len(todo))
    # shstrtab header update (index unchanged)
    b = new_shoff + shstr["i"] * c.shentsize
    struct.pack_into(">I", buf, b + 16, new_shstr_off)
    struct.pack_into(">I", buf, b + 20, len(shstr_blob))
    cpath.write_bytes(buf)
    print(f"{cpath.name}: adopted sections {todo}")


if __name__ == "__main__":
    main()
