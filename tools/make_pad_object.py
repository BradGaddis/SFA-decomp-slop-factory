#!/usr/bin/env python3
"""Emit the zero padding object the DOL link places at the end of each section.

mwld records a section's size as the bytes its inputs contribute, but the retail image's
sections also carry the alignment padding that followed the last object (the DOL header
sizes include it: .text is 0x1f2d40, not the 0x1f2d28 of its content). Linking this object
last makes every section long enough, with retail's own fill (zeros - verified against the
retail DOL).

    python3 tools/make_pad_object.py build/GF7E01/pad_sections.o
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

# (section name, flags, size) in the order the sections appear in the image. The sizes are
# the retail section size minus the bytes the reconstruction contributes, measured from the
# retail DOL header and the linked ELF.
SECTIONS = [
    (".init", 0x6, 0x18),        # SHF_ALLOC | SHF_EXECINSTR
    ("extab", 0x2, 0x14),
    ("extabindex", 0x2, 0x18),
    (".text", 0x6, 0x18),
    (".ctors", 0x2, 0x4),
    (".dtors", 0x2, 0x10),
    (".rodata", 0x2, 0x18),
    (".sdata", 0x3, 0x7),        # SHF_ALLOC | SHF_WRITE
]


def main(argv: list[str]) -> int:
    if len(argv) != 1:
        sys.exit("usage: make_pad_object.py <out.o>")
    out = Path(argv[0])
    shstr = bytearray(b"\0")
    name_off = {}
    for name, _flags, _size in SECTIONS:
        name_off[name] = len(shstr)
        shstr += name.encode() + b"\0"
    for extra in (".shstrtab", ".symtab", ".strtab"):
        name_off[extra] = len(shstr)
        shstr += extra.encode() + b"\0"

    body = bytearray()
    bodies = []
    for _name, _flags, size in SECTIONS:
        bodies.append(len(body))
        body += b"\0" * size

    # symbols: one section symbol per section, so the object looks like assembler output
    strtab = bytearray(b"\0")
    syms = [(0, 0, 0, 0, 0, 0)]
    for i, (name, _flags, size) in enumerate(SECTIONS):
        syms.append((0, 0, 0, 0x03, 0, i + 1))  # STT_SECTION, STB_LOCAL
    symtab = b"".join(struct.pack(">IIIBBH", *s) for s in syms)

    shnum = len(SECTIONS) + 4
    shstrndx = len(SECTIONS) + 1
    shstr_off = len(body)
    body += shstr
    symtab_off = len(body)
    body += symtab
    strtab_off = len(body)
    body += strtab
    while len(body) % 4:
        body += b"\0"
    shoff = len(body)

    headers = bytearray()
    headers += struct.pack(">IIIIIIIIII", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
    for i, (name, flags, size) in enumerate(SECTIONS):
        headers += struct.pack(">IIIIIIIIII", name_off[name], 1, flags, 0,
                               bodies[i], size, 0, 0, 4, 0)
    headers += struct.pack(">IIIIIIIIII", name_off[".shstrtab"], 3, 0, 0, shstr_off,
                           len(shstr), 0, 0, 1, 0)
    headers += struct.pack(">IIIIIIIIII", name_off[".symtab"], 2, 0, 0, symtab_off,
                           len(symtab), shnum - 1, len(syms), 4, 16)
    headers += struct.pack(">IIIIIIIIII", name_off[".strtab"], 3, 0, 0, strtab_off,
                           len(strtab), 0, 0, 1, 0)
    shnum = len(SECTIONS) + 4
    shstrndx = len(SECTIONS) + 1

    out.parent.mkdir(parents=True, exist_ok=True)
    with out.open("wb") as fh:
        fh.write(b"\x7fELF\x01\x02\x01" + b"\0" * 9)
        fh.write(struct.pack(">HHIIIIIHHHHHH", 1, 20, 1, 0, 0, shoff, 0, 52, 0, 0,
                             40, shnum, shstrndx))
        fh.write(body)
        fh.write(headers)
    print(f"make_pad_object: {out}: {shnum - 1} sections, {len(body)} bytes")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
