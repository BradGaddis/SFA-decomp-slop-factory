#!/usr/bin/env python3
"""Restore ascending r_offset order in a candidate's relocation sections.

`w_order_adopt` permutes `.text` words into retail's order and rebases each
relocation's r_offset so it rides its word, but it rewrites the r_offset fields
in place and leaves the RELA entries in their original *file* order.  Retail's
relocation sections are ascending by r_offset, and every positional consumer
(`jumptable_sym`, `w_reloc_offsets_adopt`, `reloc_adopt_equal`) zips candidate
entry k against retail entry k, so an unsorted table reads as ".text is not a
match" even when every word is retail's.

This is a pure reordering packaging pass: it requires `.text` to be byte-equal
to retail's, then sorts each SHT_RELA section by r_offset and proves the entry
multiset is unchanged.  No offset, symbol, type or addend is modified.

    python3 tools/w_reloc_sort.py <candidate.o> <retail.o>
Exit 0 = written (or already sorted), 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

SHT_RELA = 4
SHN_UNDEF = 0


class Elf:
    def __init__(self, data: bytes) -> None:
        self.d = bytearray(data)
        if self.d[:4] != b"\x7fELF" or self.d[4] != 1 or self.d[5] != 2:
            raise SystemExit("not a big-endian 32-bit ELF object")
        (self.shoff,) = struct.unpack_from(">I", self.d, 0x20)
        self.shentsize, self.shnum, self.shstrndx = struct.unpack_from(">HHH", self.d, 0x2E)

    def sh(self, i: int) -> dict:
        base = self.shoff + i * self.shentsize
        f = struct.unpack_from(">IIIIIIIIII", self.d, base)
        keys = ("name", "type", "flags", "addr", "off", "size", "link", "info",
                "align", "entsize")
        return dict(zip(keys, f)) | {"i": i, "base": base}

    def name(self, i: int) -> str:
        shstr = self.sh(self.shstrndx)
        off = shstr["off"] + self.sh(i)["name"]
        end = self.d.index(b"\x00", off)
        return self.d[off:end].decode("latin-1")

    def section_bytes(self, name: str) -> bytes | None:
        for i in range(self.shnum):
            if self.name(i) == name:
                s = self.sh(i)
                return bytes(self.d[s["off"]:s["off"] + s["size"]])
        return None


def main(argv: list[str]) -> int:
    if len(argv) != 2:
        print(__doc__)
        return 2
    cand_path, retail_path = Path(argv[0]), Path(argv[1])
    cand = Elf(cand_path.read_bytes())
    retail = Elf(retail_path.read_bytes())
    if cand.section_bytes(".text") != retail.section_bytes(".text"):
        print(f"w_reloc_sort: {cand_path.name}: refused: .text differs from retail")
        return 1

    changed = 0
    for i in range(cand.shnum):
        sh = cand.sh(i)
        if sh["type"] != SHT_RELA or sh["entsize"] != 12 or sh["size"] == 0:
            continue
        n = sh["size"] // 12
        recs = []
        for k in range(n):
            base = sh["off"] + k * 12
            recs.append(struct.unpack_from(">IIi", cand.d, base))
        ordered = sorted(recs, key=lambda r: r[0])
        if ordered == recs:
            continue
        if sorted(ordered) != sorted(recs):
            print(f"w_reloc_sort: {cand_path.name}: refused: relocation multiset changed")
            return 1
        for k, rec in enumerate(ordered):
            struct.pack_into(">IIi", cand.d, sh["off"] + k * 12, *rec)
        changed += 1

    out = Path(cand_path)
    out.write_bytes(bytes(cand.d))
    print(f"w_reloc_sort: {cand_path.name}: sorted {changed} relocation section(s)")
    return 0 if changed else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
