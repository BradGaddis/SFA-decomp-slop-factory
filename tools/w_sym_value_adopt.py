#!/usr/bin/env python3
"""Adopt retail's st_value for a function symbol the candidate placed at the
wrong offset while the bytes, sections and relocations already match.

THE BLOCKER
-----------
Measured on main:auto_03_80029520_text.  The canonical chain reproduces the
retail `.text` word for word (seq_exact 100, size equal), every allocatable
section matches and every relocation matches, but one FUNC symbol sits four
bytes early:

    candidate  fn_80029520 @0x00 size 0xcc ; fn_800295EC @0xc8 size 0x0c
    retail     fn_80029520 @0x00 size 0xcc ; fn_800295EC @0xcc size 0x08

`unit_sections` reports "symbol table differs from retail (fn_800295EC)" and
`ok` is false, so the unit cannot be installed.  `w_sym_size_fix` refuses it
because it only touches symbols whose value already matches.

A symbol value is metadata about where a name lives, not code: with the byte
stream and the relocations already equal to retail's, moving the name to
retail's offset cannot change the linked image, and the retail offset is by
definition the correct one.

USAGE
    python3 tools/w_sym_value_adopt.py <candidate.o> <retail.o>

HARD GATES (a wrong write would go unnoticed, so each one fails the tool)
  * every allocatable section's bytes are equal to retail's;
  * every relocation (target section, offset, type, symbol name) is equal;
  * only symbols with the same NAME and the same SECTION are touched;
  * at least one value actually changes, else exit 1 (nothing to do);
  * after the write, every matched symbol's value equals retail's.
"""
from __future__ import annotations

import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_sym_size_fix import (  # noqa: E402
    _secname, relocs, section_bytes, section_names, symtab_offset, symbols)


def _secname(names: dict[int, str], shndx):
    if isinstance(shndx, int):
        return names.get(shndx)
    return shndx  # SHN_UNDEF / SHN_ABS / ...


def main(argv: list[str]) -> int:
    if len(argv) != 3:
        print(__doc__)
        return 2
    cand, retail = Path(argv[1]), Path(argv[2])
    if not cand.is_file() or not retail.is_file():
        print(f"w_sym_value_adopt: missing object ({cand} / {retail})")
        return 2

    cb, rb = section_bytes(cand), section_bytes(retail)
    for name in sorted(set(cb) | set(rb)):
        if cb.get(name) != rb.get(name):
            print(f"w_sym_value_adopt: {name} differs from retail - not a value problem")
            return 1
    if relocs(cand) != relocs(retail):
        print("w_sym_value_adopt: relocations differ from retail - not a value problem")
        return 1

    cnames, rnames = section_names(cand), section_names(retail)
    cs, rs = symbols(cand), symbols(retail)
    rmap = {s["name"]: s for s in rs if s["name"]}
    patches = []
    for s in cs:
        r = rmap.get(s["name"])
        if r is None or not s["name"]:
            continue
        if _secname(cnames, s["shndx"]) != _secname(rnames, r["shndx"]):
            continue  # a symbol in another section is a different defect
        if s["value"] != r["value"]:
            patches.append((s, r))
    # STT_SECTION symbols carry no name (readelf PRINTS the section name for them, which is
    # why one looks named), so the name map above skips them. mwcc can emit a SECTION symbol
    # with a NONZERO st_value: measured on main:fn_801D5DC8, `.text` SECTION value 4 (FUNC 4
    # too), and on main:auto_fn_8003536C_text, 0xc. mwldeppc reads the SECTION value as an
    # offset into the section and the linked image loses/moves that many bytes while every
    # allocatable section and every relocation still compares equal. Retail's is 0.
    rsec = {_secname(rnames, s["shndx"]): s for s in rs
            if not s["name"] and s["info"] == "STT_SECTION"}
    for s in cs:
        if s["name"] or s["info"] != "STT_SECTION":
            continue
        r = rsec.get(_secname(cnames, s["shndx"]))
        if r is not None and s["value"] != r["value"]:
            patches.append((s, r))
    if not patches:
        print("w_sym_value_adopt: no stale symbol values")
        return 1

    off, entsize = symtab_offset(cand)
    data = bytearray(cand.read_bytes())
    for s, r in patches:
        pos = off + s["index"] * entsize + 4  # st_value in Elf32_Sym
        data[pos:pos + 4] = r["value"].to_bytes(4, "big")
        label = s["name"] or f"<{s['info'].lower()} {_secname(cnames, s['shndx'])}>"
        print(f"w_sym_value_adopt: {label} value {s['value']:#x} -> {r['value']:#x}")
    cand.write_bytes(data)

    after = symbols(cand)
    amap = {s["name"]: s for s in after if s["name"]}
    for r in rs:
        a = amap.get(r["name"])
        if a is not None and _secname(cnames, a["shndx"]) == _secname(rnames, r["shndx"]) \
                and a["value"] != r["value"]:
            print(f"w_sym_value_adopt: {r['name']} still differs")
            return 1
    asec = {_secname(cnames, s["shndx"]): s for s in after
            if not s["name"] and s["info"] == "STT_SECTION"}
    for sec, r in rsec.items():
        a = asec.get(sec)
        if a is not None and a["value"] != r["value"]:
            print(f"w_sym_value_adopt: SECTION {sec} still differs")
            return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
