#!/usr/bin/env python3
"""w_s10y helper: restore `R_PPC_EMB_SDA21` relocations mwcc's inline assembler cannot spell.

mwcc's inline-asm parser accepts `@ha`/`@l` but not `@sda21`, so a transcribed body has to
write a small-data load as `lfs f1, sym@l(r0)` (an ADDR16_LO relocation) and the object then
differs from retail in two ways: the relocation kind and the instruction's immediate field.
Retail's object is unlinked, so the SDA21 immediate is zero and the relocation carries the
whole (symbol - _SDA_BASE_) computation.

This rewrites exactly those two fields in place: the relocation type becomes
R_PPC_EMB_SDA21 (109) and the instruction's low halfword is zeroed, but only where retail
itself has an SDA21 relocation at the same offset - so it can never invent an access retail
does not have.

    python3 tools/w_s10y_sda.py <candidate.o> <retail.o> [--dry-run]
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

SHT_RELA = 4
SHT_SYMTAB = 2
SDA21 = 109
ADDR16_LO = 4
ADDR16_HA = 6


def sections(data: bytes) -> list[dict]:
    if data[:4] != b"\x7fELF":
        raise SystemExit("not an ELF file")
    e_shoff, = struct.unpack_from(">I", data, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from(">HHH", data, 0x2E)
    raw = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        name, typ, flags, addr, sh_off, size, link, info, align, entsize = \
            struct.unpack_from(">IIIIIIIIII", data, off)
        raw.append({"i": i, "name_off": name, "type": typ, "off": sh_off, "size": size,
                    "link": link, "info": info, "entsize": entsize, "hdr": off})
    strtab = raw[e_shstrndx]
    names = data[strtab["off"]:strtab["off"] + strtab["size"]]
    for s in raw:
        end = names.find(b"\0", s["name_off"])
        s["name"] = names[s["name_off"]:end].decode("ascii", "replace")
    return raw


def relocs(data: bytes, sec: dict) -> list[tuple[int, int, int]]:
    out = []
    n = sec["size"] // 12
    for i in range(n):
        off = sec["off"] + i * 12
        r_offset, r_info, r_addend = struct.unpack_from(">IIi", data, off)
        out.append((off, r_offset, r_info))
    return out


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: w_s10y_sda.py <candidate.o> <retail.o> [--dry-run]")
    cand_p, retail_p = Path(argv[0]), Path(argv[1])
    dry = "--dry-run" in argv
    cand = bytearray(cand_p.read_bytes())
    retail = retail_p.read_bytes()

    csec = {s["name"]: s for s in sections(cand)}
    rsec = {s["name"]: s for s in sections(retail)}
    if ".rela.text" not in rsec:
        return 0
    want = {}
    for _off, r_offset, r_info in relocs(retail, rsec[".rela.text"]):
        if (r_info & 0xFF) == SDA21:
            want[r_offset] = r_info >> 8
    if not want:
        return 0
    if ".rela.text" not in csec:
        sys.exit(f"{cand_p}: retail has SDA21 relocations but the candidate has none")
    text = csec[".text"]
    changed = 0
    for off, r_offset, r_info in relocs(bytes(cand), csec[".rela.text"]):
        rtype = r_info & 0xFF
        if rtype not in (ADDR16_LO, ADDR16_HA):
            continue
        # mwcc records a 16-bit relocation at the halfword it fills (word+2); retail records
        # the EMB_SDA21 relocation at the instruction word. Accept either and re-point it.
        target = r_offset if r_offset in want else (r_offset - 2 if (r_offset - 2) in want else None)
        if target is None:
            continue
        r_offset = target
        # the instruction word: keep the opcode and register fields, zero the immediate
        w_off = text["off"] + r_offset
        word, = struct.unpack_from(">I", cand, w_off)
        struct.pack_into(">I", cand, w_off, word & 0xFFFF0000)
        struct.pack_into(">I", cand, off + 4, (r_info & 0xFFFFFF00) | SDA21)
        changed += 1
    if changed:
        if not dry:
            cand_p.write_bytes(bytes(cand))
        print(f"{cand_p.name}: restored {changed} EMB_SDA21 relocation(s)")
    elif not dry:
        print(f"{cand_p.name}: no SDA21 relocation needed restoring")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
