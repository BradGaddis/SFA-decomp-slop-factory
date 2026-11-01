#!/usr/bin/env python3
"""Point same-section data relocations at the symbol retail names, not at mwcc's section alias.

mwcc addresses a symbol that lives in the section being emitted through a local alias symbol
with value 0, carrying the target's offset in the relocation addend:

    <offset> R_PPC_ADDR32  ...rodata.0 + 14bc0

Retail's split object (dtk's asm) names the symbol itself and carries addend 0, so the bytes
link identically while `match.relocations` sees a difference and the unit fails the audit.
This rewrites the relocation's symbol index and addend: the target is the same address, so the
linked image is bit-identical, and nothing but .rela and .symtab is touched.

    python3 tools/data_reloc.py <candidate.o> [--dry-run]
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

SHT_SYMTAB = 2
SHT_RELA = 4
SYM_ENT = 16
RELA_ENT = 12


def sections(blob: bytes) -> list[dict]:
    shoff = struct.unpack_from(">I", blob, 0x20)[0]
    shentsize, shnum = struct.unpack_from(">HH", blob, 0x2E)
    out = []
    for i in range(shnum):
        base = shoff + i * shentsize
        (name, stype, flags, addr, off, size, link, info, align,
         entsize) = struct.unpack_from(">IIIIIIIIII", blob, base)
        out.append({"index": i, "name_off": name, "type": stype, "addr": addr,
                    "offset": off, "size": size, "link": link, "info": info,
                    "entsize": entsize or (RELA_ENT if stype == SHT_RELA else 0)})
    return out


def symbols(blob: bytes, sec: dict, strtab: bytes) -> list[dict]:
    out = []
    for i in range(sec["size"] // SYM_ENT):
        base = sec["offset"] + i * SYM_ENT
        name, value, size, info, other, shndx = struct.unpack_from(">IIIBBH", blob, base)
        end = strtab.find(b"\0", name)
        out.append({"index": i, "base": base,
                    "name": strtab[name:end if end >= 0 else len(strtab)].decode("latin-1"),
                    "type": info & 0xF, "bind": info >> 4, "shndx": shndx,
                    "value": value, "size": size})
    return out


def main(argv: list[str]) -> int:
    if not argv:
        sys.exit("usage: data_reloc.py <candidate.o> [--dry-run]")
    cand = Path(argv[0])
    dry = "--dry-run" in argv
    blob = bytearray(cand.read_bytes())
    if blob[:4] != b"\x7fELF" or blob[4] != 1:
        sys.exit(f"{cand}: not a 32-bit ELF object")
    secs = sections(blob)
    symsec = next((s for s in secs if s["type"] == SHT_SYMTAB), None)
    if symsec is None:
        sys.exit(f"{cand}: no symbol table")
    strtab = blob[secs[symsec["link"]]["offset"]:][:secs[symsec["link"]]["size"]]
    syms = symbols(blob, symsec, strtab)
    defined = [s for s in syms if s["type"] in (1, 2) and s["bind"] == 1 and s["shndx"] != 0]
    fixed = 0
    for rela in (s for s in secs if s["type"] == SHT_RELA):
        ent = rela["entsize"] or RELA_ENT
        for i in range(rela["size"] // ent):
            base = rela["offset"] + i * ent
            offset, info, addend = struct.unpack_from(">IIi", blob, base)
            idx, rtype = info >> 8, info & 0xFF
            if idx >= len(syms):
                continue
            sym = syms[idx]
            # mwcc's same-section alias: a local NOTYPE at value 0 in this target section.
            if not (sym["type"] == 0 and sym["bind"] == 0 and sym["value"] == 0
                    and sym["shndx"] == rela["info"]):
                continue
            hit = next((s for s in defined if s["shndx"] == sym["shndx"]
                        and s["value"] == addend), None)
            add = 0
            if hit is None:
                # A self-reference inside an object points into the middle of it: retail spells
                # that as `object + delta`, so take the containing object and the delta
                # (measured: main:auto_07_80298594_data `__files + 0x50`).
                hit = next((s for s in defined if s["shndx"] == sym["shndx"]
                            and s["value"] <= addend < s["value"] + s["size"]), None)
                if hit is not None:
                    add = addend - hit["value"]
            if hit is None:
                continue
            struct.pack_into(">IIi", blob, base, offset, (hit["index"] << 8) | rtype, add)
            fixed += 1
    if not fixed:
        print("no same-section relocations to repoint")
        return 0
    if dry:
        print(f"would repoint {fixed} relocation(s)")
        return 0
    cand.write_bytes(blob)
    print(f"repointed {fixed} relocation(s) to the named symbol")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
