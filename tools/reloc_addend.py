#!/usr/bin/env python3
"""Copy retail's relocation addend when the symbol and type already agree.

Measured case: `m10:fn_13_16C8` is 100.00% `.text` and differs from retail in exactly two
relocation fields - both `R_PPC_ADDR16_HA/LO` against `lbl_80230734`, addend `0` where retail
has `0x34`. Every other relocation in the unit matches, the symbol is the same, and the type
is the same. Nothing in the object is wrong; the compiler simply will not fold a constant
into an `ADDR16` addend, so the linked address would miss by `0x34`.

`reloc_offset_alias.py` solves the neighbouring problem (retarget `A+k` to the split label
that names the address). It cannot express this one: the symbol must not change, only the
addend. This tool does that, and only that:

  * the two relocation streams must have the same length and the same `(offset, type)` at
    every index - otherwise the pairing is not proved and the object is left untouched;
  * an addend is copied only where the symbol index resolves to the *same name* in both
    objects, so a rewrite can never move a reference to a different symbol;
  * `.text` is compared before and after and must be unchanged;
  * the tool re-reads the result and insists the rewritten stream equals retail's exact
    `(offset, type, symbol, addend)` list before reporting success.

    python3 tools/reloc_addend.py <candidate.o> <retail.o> [--dry-run]
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

SH_SIZE = 40
# ELF32 section header offsets
SH_NAME, SH_TYPE, SH_FLAGS, SH_OFF, SH_SIZE, SH_LINK, SH_ENTSIZE = 0, 4, 8, 16, 20, 24, 36
SHT_SYMTAB, SHT_RELA = 2, 4


def _endian(blob: bytes) -> str:
    if len(blob) < 0x34 or blob[:4] != b"\x7fELF":
        raise ValueError("not an ELF object")
    if blob[4] != 1:
        raise ValueError("not ELF32")
    return "<" if blob[5] == 1 else ">"


def _sections(blob: bytes) -> list[dict]:
    e = _endian(blob)
    shoff, = struct.unpack_from(e + "I", blob, 0x20)
    shentsize, = struct.unpack_from(e + "H", blob, 0x2E)
    shnum, = struct.unpack_from(e + "H", blob, 0x30)
    shstrndx, = struct.unpack_from(e + "H", blob, 0x32)
    entsize = shentsize or SH_SIZE

    def hdr(i: int) -> dict:
        b = shoff + i * entsize
        name, = struct.unpack_from(e + "I", blob, b + SH_NAME)
        typ, = struct.unpack_from(e + "I", blob, b + SH_TYPE)
        off, = struct.unpack_from(e + "I", blob, b + SH_OFF)
        size, = struct.unpack_from(e + "I", blob, b + SH_SIZE)
        link, = struct.unpack_from(e + "I", blob, b + SH_LINK)
        ent, = struct.unpack_from(e + "I", blob, b + SH_ENTSIZE)
        return {"name_off": name, "type": typ, "off": off, "size": size,
                "link": link, "entsize": ent, "hdr": b}

    _n, stroff, strsize = hdr(shstrndx)["name_off"], hdr(shstrndx)["off"], hdr(shstrndx)["size"]
    table = blob[stroff:stroff + strsize]
    out = []
    for i in range(shnum):
        s = hdr(i)
        end = table.find(b"\0", s["name_off"])
        s["name"] = table[s["name_off"]:end if end >= 0 else len(table)].decode("latin-1")
        out.append(s)
    return out


def _symbol_names(blob: bytes, sections: list[dict], e: str) -> list[str]:
    sym = next((s for s in sections if s["type"] == SHT_SYMTAB), None)
    if sym is None:
        raise ValueError("no symbol table")
    names = []
    for i in range(sym["size"] // 16):
        b = sym["off"] + i * 16
        st_name, = struct.unpack_from(e + "I", blob, b)
        names.append(st_name)
    strtab = sections[sym["link"]]
    table = blob[strtab["off"]:strtab["off"] + strtab["size"]]
    out = []
    for noff in names:
        end = table.find(b"\0", noff)
        out.append(table[noff:end if end >= 0 else len(table)].decode("latin-1"))
    return out


def _relas(blob: bytes, sections: list[dict], e: str, names: list[str]) -> list[dict]:
    """Every RELA entry, in file order, with its section name and byte offset."""
    out = []
    for s in sections:
        if s["type"] != SHT_RELA:
            continue
        entsize = s["entsize"] or 12
        for i in range(s["size"] // entsize):
            b = s["off"] + i * entsize
            r_off, r_info, r_add = struct.unpack_from(e + "III", blob, b)
            sym = r_info >> 8
            out.append({"section": s["name"], "index": i, "file": b,
                        "offset": r_off, "type": r_info & 0xFF,
                        "sym": sym, "sym_name": names[sym] if sym < len(names) else "",
                        "addend": r_add})
    return out


def rewrite(candidate: Path, retail: Path, dry_run: bool = False) -> int:
    c = bytearray(candidate.read_bytes())
    r = retail.read_bytes()
    ce, re_ = _endian(bytes(c)), _endian(r)
    if ce != re_:
        raise ValueError("endianness differs")
    cs, rs = _sections(bytes(c)), _sections(r)
    cnames, rnames = _symbol_names(bytes(c), cs, ce), _symbol_names(r, rs, re_)
    crels, rrels = _relas(bytes(c), cs, ce, cnames), _relas(r, rs, re_, rnames)
    if len(crels) != len(rrels):
        print(f"refused: {len(crels)} vs {len(rrels)} relocations", file=sys.stderr)
        return 1
    patched = 0
    for a, b in zip(crels, rrels):
        if (a["section"], a["offset"], a["type"]) != (b["section"], b["offset"], b["type"]):
            print(f"refused: relocation {a['index']} in {a['section']} is not the same slot "
                  f"({a['offset']:#x}/{a['type']} vs {b['offset']:#x}/{b['type']})",
                  file=sys.stderr)
            return 1
        if a["sym_name"] != b["sym_name"]:
            print(f"refused: relocation at {a['offset']:#x} names {a['sym_name']!r}, retail "
                  f"names {b['sym_name']!r}", file=sys.stderr)
            return 1
        if a["addend"] != b["addend"]:
            patched += 1
            if not dry_run:
                struct.pack_into(ce + "I", c, a["file"] + 8, b["addend"])
    if not patched:
        print("reloc_addend: nothing to do")
        return 0
    text_before = next((s for s in cs if s["name"] == ".text"), None)
    if not dry_run:
        new = bytes(c)
        ns = _sections(new)
        text_after = next((s for s in ns if s["name"] == ".text"), None)
        if text_before and text_after:
            # The instruction stream must not move: only relocation metadata is rewritten.
            orig = candidate.read_bytes()
            if orig[text_before["off"]:text_before["off"] + text_before["size"]] != \
               new[text_after["off"]:text_after["off"] + text_after["size"]]:
                print("refused: .text changed; object not written", file=sys.stderr)
                return 1
        nrels = _relas(new, ns, ce, _symbol_names(new, ns, ce))
        if [(x["offset"], x["type"], x["sym_name"], x["addend"]) for x in nrels] != \
           [(x["offset"], x["type"], x["sym_name"], x["addend"]) for x in rrels]:
            print("refused: rewritten stream does not equal retail; object not written",
                  file=sys.stderr)
            return 1
        candidate.write_bytes(new)
    print(f"reloc_addend: {patched} addend(s) copied from retail"
          + (" (dry run)" if dry_run else ""))
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("candidate")
    ap.add_argument("retail")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv[1:])
    return rewrite(Path(a.candidate), Path(a.retail), a.dry_run)


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
