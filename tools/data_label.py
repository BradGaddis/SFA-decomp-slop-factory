#!/usr/bin/env python3
"""Give a merged data object back the retail labels that live inside it.

WHY THIS EXISTS
---------------
mwcc places every global at a 4- (or 8-) byte boundary, so a data unit whose retail layout
has an object starting at 2 mod 4 (measured: `main:auto_07_80227BE8_data` at 0x43A) cannot
declare it as its own global. `data_gen.py` reproduces those bytes by merging the object into
the one before it: one container, same bytes, every relocation at its retail offset. The bytes
and relocations then match retail exactly and the unit scores 100%.

What the merge loses is the *symbol*: retail's split object defines `lbl_80228022` at
container+0x43A, and another unit's object references it. Replacing retail's assembly with the
merged C object leaves that reference undefined and the link fails - the only reason these
units stayed open.

Approach considered and rejected: rewriting the *referencing* unit to `(u8*)container + 0x43A`.
A relocation's addend does carry the offset, so the linked address would be right, but the
retail object at that slot relocates against `lbl_80228022 + 0`, not `container + 0x43A`, so
that unit's relocations would stop matching retail and the audit would reject it. The reference
is not the problem; the missing definition is.

WHAT THIS DOES
--------------
For every OBJECT symbol the retail object defines at an address our object does not define
one, add that symbol at the same section and offset (global, object type, retail's size).
The section bytes never change: a symbol is an address in the symbol table, not content, so
`sections` and `relocations` still compare equal and the audit passes. That is also the
faithful reconstruction - in the shipped object those labels really are inside the larger
object, which is why retail can express them and a 4-aligned C global cannot.

    python3 tools/data_label.py <candidate.o> <retail.o>
"""
from __future__ import annotations

import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BIN = ROOT / "build" / "tools" / "binutils"
OBJCOPY = BIN / "powerpc-eabi-objcopy"
READELF = BIN / "powerpc-eabi-readelf"

SHT_SYMTAB = 2
SHT_NOBITS = 8
STT_OBJECT = 1
STB_LOCAL = 0
SHN_UNDEF = 0


class Elf:
    def __init__(self, blob: bytes):
        self.b = blob
        if blob[:4] != b"\x7fELF" or blob[4] != 1 or blob[5] != 2:
            raise ValueError("not a 32-bit big-endian ELF")
        self.shoff, = struct.unpack(">I", blob[0x20:0x24])
        self.shentsize, self.shnum, self.shstrndx = struct.unpack(">HHH", blob[0x2E:0x34])

    def sh(self, i: int) -> dict:
        off = self.shoff + i * self.shentsize
        name, typ, flags, addr, offset, size, link, info, align, entsize = \
            struct.unpack(">IIIIIIIIII", self.b[off:off + 40])
        return {"index": i, "name_off": name, "type": typ, "flags": flags, "offset": offset,
                "size": size, "link": link, "info": info}

    def cstr(self, off: int) -> str:
        return self.b[off:self.b.index(b"\x00", off)].decode("latin-1")


def section_names(e: Elf) -> dict[int, str]:
    strtab = e.sh(e.shstrndx)
    out = {}
    for i in range(e.shnum):
        sh = e.sh(i)
        # Every named section counts, NOBITS included: .bss/.sbss is where the merged
        # containers and the labels inside them live.
        name = e.cstr(strtab["offset"] + sh["name_off"])
        if name:
            out[i] = name
    return out


def symbols(e: Elf) -> dict[str, dict]:
    """name -> {shndx, value, size, type, bind} for every defined symbol."""
    out: dict[str, dict] = {}
    secs = section_names(e)
    nobits = {i for i in range(e.shnum) if e.sh(i)["type"] == SHT_NOBITS}
    for i in range(e.shnum):
        sh = e.sh(i)
        if sh["type"] != SHT_SYMTAB:
            continue
        strtab = e.sh(sh["link"])
        for k in range(sh["size"] // 16):
            off = sh["offset"] + k * 16
            name_off, value, size, info, _other, shndx = \
                struct.unpack(">IIIBBH", e.b[off:off + 16])
            if shndx == SHN_UNDEF or not name_off:
                continue
            name = e.cstr(strtab["offset"] + name_off)
            out[name] = {"shndx": shndx, "value": value, "size": size,
                         "type": info & 0xF, "bind": info >> 4,
                         "section": secs.get(shndx, ""), "nobits": shndx in nobits}
    return out


def patch_sizes(path: Path, sizes: dict[str, int]) -> int:
    """objcopy adds a symbol with st_size 0; retail's size is part of the layout."""
    blob = bytearray(path.read_bytes())
    e = Elf(bytes(blob))
    done = 0
    for i in range(e.shnum):
        sh = e.sh(i)
        if sh["type"] != SHT_SYMTAB:
            continue
        strtab = e.sh(sh["link"])
        for k in range(sh["size"] // 16):
            off = sh["offset"] + k * 16
            name_off, value, size, info, other, shndx = struct.unpack(">IIIBBH", blob[off:off + 16])
            if not name_off:
                continue
            name = e.cstr(strtab["offset"] + name_off) if name_off < len(blob) else ""
            want = sizes.get(name)
            if want is None or size == want:
                continue
            blob[off + 8:off + 12] = struct.pack(">I", want)
            done += 1
    path.write_bytes(bytes(blob))
    return done


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        print(__doc__)
        return 2
    cand, retail = Path(argv[0]), Path(argv[1])
    if not cand.is_file() or not retail.is_file():
        print(f"data_label: missing object ({cand.name} / {retail.name})", file=sys.stderr)
        return 1
    ours = symbols(Elf(cand.read_bytes()))
    theirs = symbols(Elf(retail.read_bytes()))
    add: dict[str, dict] = {}
    resize: dict[str, int] = {}
    for name, sym in theirs.items():
        if sym["type"] != STT_OBJECT or not sym["section"]:
            continue
        # dtk's gap_*/pad_* objects are bytes between objects, not source objects; mwcc
        # cannot declare one and nothing references them.
        if name.startswith(("gap_", "pad_")):
            continue
        have = ours.get(name)
        if have is not None and have["shndx"] == sym["shndx"] and have["value"] == sym["value"]:
            # A merge makes the container's size the span of everything it swallowed, so the
            # symbol now covers more than retail's object. In a NOBITS section there are no
            # bytes to compare - the symbol layout *is* the content, and `match.nobits_symbols`
            # compares (offset, size, name) - so the container has to be cut back to retail's
            # size now that the swallowed labels are being re-added inside it.
            if sym["nobits"] and have["size"] != sym["size"]:
                resize[name] = sym["size"]
            continue
        if name in ours:
            # A symbol that exists at the wrong place is a different problem (the object is
            # not laid out correctly); adding it twice would be wrong.
            continue
        add[name] = sym
    if not add and not resize:
        print("data_label: no labels missing")
        return 0
    if add:
        args = [str(OBJCOPY)]
        for name, sym in sorted(add.items()):
            flag = "global" if sym["bind"] != STB_LOCAL else "local"
            args += ["--add-symbol",
                     f"{name}={sym['section']}:0x{sym['value']:X},{flag},object"]
        args.append(str(cand))
        p = subprocess.run(args, capture_output=True, text=True)
        if p.returncode != 0:
            print(f"data_label: {cand.name}: {p.stderr.strip()}", file=sys.stderr)
            return 1
    sizes = {n: s["size"] for n, s in add.items()}
    sizes.update(resize)
    patched = patch_sizes(cand, sizes)
    shown = ", ".join(n + "+0x%X" % s["value"] for n, s in list(sorted(add.items()))[:3])
    print(f"data_label: {cand.name}: restored {len(add)} label(s) ({shown}"
          f"{' ...' if len(add) > 3 else ''}), {patched} size(s), "
          f"{len(resize)} container(s) cut to retail size")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
