#!/usr/bin/env python3
"""Drop the data sections a whole-TU candidate carries but the retail unit does not own.

A split unit is usually one function cut out of a whole translation unit, so compiling the
whole TU gives the object every file-scope static the TU declares.  Retail's split object
for that unit owns only `.text`: the statics live in a separate data unit and the split
object references them by name.  `data_extern.py` redirects the *named* symbols, but a
trimmed object can keep anonymous bytes in `.data/.sdata/.sdata2` with no symbol left to
redirect, and those bytes move every later symbol in the image.

This compares the candidate's section list with the retail object's and removes each
candidate section that retail does not have, by name, with objcopy.  Relocations are
untouched, so anything the candidate still needs must already resolve to a name the data
unit provides - which `wfin_reloc_pair.py` guarantees.

A NOBITS section (.bss/.sbss) is a section like any other here: mwcc writes it at size 0
and carries its layout in the *symbols*, so a size-only comparison called a whole-TU
candidate's .bss "no extra alloc section" while `unit_sections` counted eleven symbols in
it.  That gap is what parked the SI cluster behind a `data_extern --section .sbss` hack
that cannot name a section base retail never wrote.  The test is now the same one the
installer makes: a section is the candidate's own only if retail has it AND gives it
bytes; a section held together by symbols alone is dropped when retail has no such
section at all.

    python3 tools/post_strip_extra.py build/GF7E01/src/fn_801320D4.o build/GF7E01/obj/fn_801320D4.o
"""
from __future__ import annotations

import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OBJCOPY = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objcopy"
KEEP = {".text", ".symtab", ".strtab", ".shstrtab", ".comment", ".rela.text", ".rel.text"}


def _sections(path: Path) -> list[tuple[str, int, int, int]]:
    """(name, type, flags, size) for every section the linker or a reader can see.

    Only PROGBITS and NOBITS are data sections: a RELA/SYMTAB/STRTAB/note record is not
    owned bytes and removing it would break the object.  NOBITS is included whatever its
    flags say - mwcc marks its `.bss`/`.sbss` W-only (no SHF_ALLOC), and filtering on
    SHF_ALLOC made those sections invisible to a tool whose whole job is to drop them.
    """
    data = path.read_bytes()
    shoff, = struct.unpack_from(">I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", data, 0x2E)
    stroff, = struct.unpack_from(">I", data, shoff + shstrndx * shentsize + 16)
    out = []
    for i in range(shnum):
        base = shoff + i * shentsize
        name_off, typ, flags, _addr, _off, size = struct.unpack_from(">IIIIII", data, base)
        o = stroff + name_off
        nm = data[o:data.index(b"\x00", o)].decode("latin-1")
        if typ in (1, 8) and nm and nm not in KEEP:
            out.append((nm, typ, flags, size))
    return out


def alloc_sections(path: Path) -> list[str]:
    return [nm for nm, _t, _f, _s in _sections(path)]


def alloc_sizes(path: Path) -> dict[str, int]:
    """name -> size for every data section: retail's zero-size section is not owned."""
    return {nm: size for nm, _t, _f, size in _sections(path)}


def nobits_names(path: Path) -> set[str]:
    """Every SHT_NOBITS section name: mwcc's .bss/.sbss, whatever their flags say."""
    data = path.read_bytes()
    shoff, = struct.unpack_from(">I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", data, 0x2E)
    raw = []
    for i in range(shnum):
        base = shoff + i * shentsize
        name, typ = struct.unpack_from(">II", data, base)
        raw.append((name, typ))
    stroff, = struct.unpack_from(">I", data, shoff + shstrndx * shentsize + 16)
    out = set()
    for name, typ in raw:
        o = stroff + name
        nm = data[o:data.index(b"\x00", o)].decode("latin-1")
        if typ == 8:
            out.add(nm)
    return out


def section_symbols(path: Path) -> dict[str, int]:
    """name -> number of named (non-section) symbols defined inside each alloc section."""
    data = path.read_bytes()
    shoff, = struct.unpack_from(">I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", data, 0x2E)
    names: dict[int, str] = {}
    for i in range(shnum):
        base = shoff + i * shentsize
        name, typ, flags = struct.unpack_from(">III", data, base)
        stroff, = struct.unpack_from(">I", data, shoff + shstrndx * shentsize + 16)
        o = stroff + name
        names[i] = data[o:data.index(b"\x00", o)].decode("latin-1")
    out: dict[str, int] = {}
    symtab = None
    symtab_i = None
    for i in range(shnum):
        base = shoff + i * shentsize
        typ, link = struct.unpack_from(">II", data, base + 4)
        if typ == 2:                       # SHT_SYMTAB
            symtab_i = i
            symtab = struct.unpack_from(">IIIIII", data, base)
            symtab_link = link
    if symtab is None or symtab_i is None:
        return out
    _n, _t, _f, _a, off, size = symtab
    sbase = shoff + symtab_link * shentsize
    stroff_sym, = struct.unpack_from(">I", data, sbase + 16)
    for k in range(size // 16):
        b = off + k * 16
        st_name, _v, _sz, info, _o, ndx = struct.unpack_from(">IIIBBH", data, b)
        if ndx == 0 or ndx == 0xFFF1 or info >> 4 == 3:   # undef/abs/section
            continue
        if info & 0xF == 3:               # STT_SECTION
            continue
        nm = names.get(ndx)
        if nm is None:
            continue
        o = stroff_sym + st_name
        sym = data[o:data.index(b"\x00", o)]
        if sym:
            out[nm] = out.get(nm, 0) + 1
    return out


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        print(__doc__)
        return 2
    cand, retail = Path(argv[0]), Path(argv[1])
    want = alloc_sizes(retail)
    have = alloc_sizes(cand)
    held = section_symbols(cand)
    nobits = nobits_names(cand)
    # A section retail has at size 0 is not owned by the unit: the split gives that unit no
    # bytes there, and any bytes the candidate carries move every later symbol in the image.
    # A NOBITS .bss has size 0 by definition, so the symbols it holds are what marks it as the
    # candidate's own; retail having no such section is the proof it belongs to a data unit.
    # A zero-size NOBITS section retail does not have at all is still the candidate's: the
    # section symbol alone makes `unit_sections` count a layout entry retail never wrote.
    extra = [s for s, size in have.items()
             if (size > 0 or held.get(s) or s in nobits)
             and (s not in want or want[s] == 0)]
    if not extra:
        print(f"{cand.name}: no extra alloc section (candidate {have}, retail {sorted(want)})")
        return 0
    cmd = [str(OBJCOPY)]
    for s in extra:
        cmd += [f"--remove-section={s}"]
    cmd += [str(cand), str(cand)]
    subprocess.run(cmd, check=True)
    left = alloc_sections(cand)
    print(f"{cand.name}: removed {', '.join(extra)}; alloc sections now {left}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
