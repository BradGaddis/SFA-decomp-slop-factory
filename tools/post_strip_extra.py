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


def alloc_sections(path: Path) -> list[str]:
    data = path.read_bytes()
    shoff, = struct.unpack_from(">I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", data, 0x2E)
    raw = []
    for i in range(shnum):
        base = shoff + i * shentsize
        name, typ, flags = struct.unpack_from(">III", data, base)
        raw.append((name, typ, flags))
    st = raw[shstrndx]
    stroff, = struct.unpack_from(">I", data, shoff + shstrndx * shentsize + 16)
    out = []
    for name, typ, flags in raw:
        o = stroff + name
        nm = data[o:data.index(b"\x00", o)].decode("latin-1")
        if flags & 0x2 and nm not in KEEP:  # SHF_ALLOC
            out.append(nm)
    return out


def alloc_sizes(path: Path) -> dict[str, int]:
    """name -> size for every alloc section: retail's zero-size section is not owned."""
    data = path.read_bytes()
    shoff, = struct.unpack_from(">I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", data, 0x2E)
    raw = []
    for i in range(shnum):
        base = shoff + i * shentsize
        name, typ, flags, addr, off, size = struct.unpack_from(">IIIIII", data, base)
        raw.append((name, flags, size))
    stroff, = struct.unpack_from(">I", data, shoff + shstrndx * shentsize + 16)
    out = {}
    for name, flags, size in raw:
        o = stroff + name
        nm = data[o:data.index(b"\x00", o)].decode("latin-1")
        if flags & 0x2 and nm not in KEEP:
            out[nm] = size
    return out


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        print(__doc__)
        return 2
    cand, retail = Path(argv[0]), Path(argv[1])
    want = alloc_sizes(retail)
    have = alloc_sizes(cand)
    # A section retail has at size 0 is not owned by the unit: the split gives that unit no
    # bytes there, and any bytes the candidate carries move every later symbol in the image.
    extra = [s for s, size in have.items()
             if size > 0 and (s not in want or want[s] == 0)]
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
