#!/usr/bin/env python3
"""Reorder the section header table to retail's order WITHOUT remapping symbol st_shndx.

Variant of tools/w_section_index_adopt.py for the chain
  body_adopt -> drop_sections -> adopt_sections -> adopt_symtab -> reloc_table_adopt -> section_order
where the symbol table is already retail's verbatim (so every st_shndx is retail's index
value) and only the section HEADERS still carry MWCC's order. Remapping st_shndx there is
wrong: the values already name retail's sections. This tool rewrites only the header table
(and the sh_link/sh_info of relocation sections) and verifies section bytes + relocations
are unchanged.

    python3 w_section_order.py <candidate.o> <retail.o>
Exit 0 = reordered (or already in retail order); 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_sym_size_fix import relocs, section_bytes  # noqa: E402

SHT_RELA, SHT_REL, SHT_SYMTAB, SHT_DYNSYM = 4, 9, 2, 11


def read(path: Path):
    blob = bytearray(path.read_bytes())
    if len(blob) < 0x34 or blob[:4] != b"\x7fELF" or blob[4] != 1 or blob[5] != 2:
        raise SystemExit(f"w_section_order: {path}: not ELF32 BE")
    shoff = struct.unpack_from(">I", blob, 0x20)[0]
    entsize = struct.unpack_from(">H", blob, 0x2E)[0] or 40
    shnum = struct.unpack_from(">H", blob, 0x30)[0]
    shstrndx = struct.unpack_from(">H", blob, 0x32)[0]
    headers = [list(struct.unpack_from(">10I", blob, shoff + i * entsize)) for i in range(shnum)]
    strhdr = headers[shstrndx]

    def cstr(off):
        start = strhdr[4] + off
        end = blob.find(b"\0", start, strhdr[4] + strhdr[5])
        return blob[start:end].decode("utf-8", "replace")

    names = [cstr(h[0]) for h in headers]
    return blob, shoff, entsize, shnum, shstrndx, headers, names


def main(argv) -> int:
    if len(argv) != 3:
        print(__doc__)
        return 2
    cand, retail = Path(argv[1]), Path(argv[2])
    cb, rb = section_bytes(cand), section_bytes(retail)
    for name in sorted(set(cb) | set(rb)):
        if cb.get(name) != rb.get(name):
            print(f"w_section_order: {name} differs from retail")
            return 1
    if relocs(cand) != relocs(retail):
        print("w_section_order: relocations differ from retail")
        return 1
    cd, shoff, entsize, shnum, c_strndx, chead, cnames = read(cand)
    rd, _, _, _, _, rhead, rnames = read(retail)
    by_name = {}
    for i, n in enumerate(cnames):
        by_name.setdefault(n, i)
    order = [0]
    for n in rnames:
        if n and n in by_name and by_name[n] not in order:
            order.append(by_name[n])
    for i in range(1, shnum):
        if i not in order:
            order.append(i)
    remap = {old: new for new, old in enumerate(order)}
    if all(i == remap[i] for i in range(shnum)):
        print("w_section_order: already in retail order")
        return 0
    new_headers = []
    for new_i, old_i in enumerate(order):
        h = list(chead[old_i])
        if h[1] in (SHT_RELA, SHT_REL):
            if h[6] in remap:
                h[6] = remap[h[6]]
            if h[7] in remap:
                h[7] = remap[h[7]]
        elif h[1] in (SHT_SYMTAB, SHT_DYNSYM):
            if h[6] in remap:
                h[6] = remap[h[6]]
        new_headers.append(struct.pack(">10I", *h))
    cd[shoff:shoff + len(order) * entsize] = b"".join(new_headers)
    struct.pack_into(">H", cd, 0x32, remap.get(c_strndx, c_strndx))
    cand.write_bytes(cd)
    if section_bytes(cand) != cb or relocs(cand) != relocs(retail):
        print("w_section_order: rewrite changed bytes/relocs")
        return 1
    print(f"w_section_order: reordered {shnum} section headers to retail's order")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
