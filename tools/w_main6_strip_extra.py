#!/usr/bin/env python3
"""Drop the candidate's private data sections that retail's unit object does not own.

A reconstructed body routinely carries the file-scope data the whole original TU declared:
`.data`/`.sdata`/`.rodata`/`.sdata2` blobs, a local string pool, a static table. Retail's
split unit owns none of them, so the object changes the section layout of the image and the
install moves every later symbol - the failure mode that once took all 23 hash targets down.

When no relocation in a *kept* section of the candidate targets a symbol defined in such a
section, the data is dead: retail's own relocations do not mention it either (otherwise the
match would already have failed on `reloc_equal`). Dropping the section therefore cannot
change the linked image, and it restores the exact section set retail has.

    python3 tools/w_main6_strip_extra.py <candidate.o> <retail.o> [--dry-run]

Prints one line per removed section and exits non-zero if a section that retail does not own
had to be kept because the code references it (that unit needs data_extern, not this tool).
"""
from __future__ import annotations

import argparse
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OBJCOPY = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objcopy"
READELF = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-readelf"
SHT_SYMTAB, SHT_RELA, SHT_REL = 2, 4, 9
SHF_ALLOC = 0x2


class Elf:
    def __init__(self, path: Path) -> None:
        self.path = path
        self.d = path.read_bytes()
        (self.shoff,) = struct.unpack_from(">I", self.d, 0x20)
        self.shentsize, self.shnum, self.shstrndx = struct.unpack_from(">HHH", self.d, 0x2E)

    def sh(self, i: int) -> dict:
        base = self.shoff + i * self.shentsize
        f = struct.unpack_from(">IIIIIIIIII", self.d, base)
        keys = ("name", "type", "flags", "addr", "off", "size", "link", "info", "align", "entsize")
        return dict(zip(keys, f), i=i, base=base)

    def sections(self) -> list[dict]:
        return [self.sh(i) for i in range(self.shnum)]

    def name_of(self, sh: dict) -> str:
        strbase = self.sh(self.shstrndx)
        off = strbase["off"] + sh["name"]
        end = self.d.index(b"\x00", off)
        return self.d[off:end].decode("latin-1")

    def names(self) -> dict[int, str]:
        return {s["i"]: self.name_of(s) for s in self.sections()}

    def symtab(self) -> list[dict]:
        names = self.names()
        out = []
        for sec in self.sections():
            if sec["type"] != SHT_SYMTAB:
                continue
            strtab = self.sh(sec["link"])
            for i in range(sec["size"] // sec["entsize"]):
                base = sec["off"] + i * sec["entsize"]
                name, value, size, info, other, shndx = struct.unpack_from(">IIIBBH", self.d, base)
                if not name:
                    continue
                off = strtab["off"] + name
                end = self.d.index(b"\x00", off)
                out.append({"i": i, "name": self.d[off:end].decode("latin-1"),
                            "shndx": shndx, "info": info})
        return out

    def relocs(self) -> list[tuple[str, str]]:
        """(target section name, symbol name) for every relocation record."""
        names = self.names()
        syms = {s["i"]: s["name"] for s in self.symtab()}
        out = []
        for sec in self.sections():
            if sec["type"] not in (SHT_RELA, SHT_REL):
                continue
            target = names.get(sec["info"], "?")
            n = sec["size"] // (12 if sec["type"] == SHT_RELA else 8)
            for i in range(n):
                base = sec["off"] + i * (12 if sec["type"] == SHT_RELA else 8)
                if sec["type"] == SHT_RELA:
                    off, info, add = struct.unpack_from(">IIi", self.d, base)
                else:
                    off, info = struct.unpack_from(">II", self.d, base)
                out.append((target, syms.get(info >> 8, "?")))
        return out


def alloc_names(e: Elf) -> set[str]:
    return {e.name_of(s) for s in e.sections() if s["flags"] & SHF_ALLOC and e.name_of(s)}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("cand")
    ap.add_argument("retail")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv)
    cand, retail = Path(a.cand), Path(a.retail)
    if not cand.is_file():
        print(f"{cand}: missing")
        return 1
    c, r = Elf(cand), Elf(retail)
    keep = alloc_names(r)
    cnames = c.names()
    defined = {}          # section name -> set(symbol names)
    for s in c.symtab():
        if s["shndx"] in (0, 0xFFF1, 0xFFF2) or s["shndx"] >= c.shnum:
            continue
        defined.setdefault(cnames.get(s["shndx"], "?"), set()).add(s["name"])
    # a symbol is live when something outside its own section relocates against it
    live = set()
    for target, sym in c.relocs():
        for sec, syms in defined.items():
            if sym in syms and sec != target:
                live.add(sec)
    extra = [n for n in alloc_names(c) if n not in keep and n.startswith(".")]
    drop, blocked = [], []
    for n in extra:
        if n in live:
            blocked.append(n)
        else:
            drop.append(n)
    if drop and not a.dry_run:
        cmd = [str(OBJCOPY)]
        for n in drop:
            cmd += ["--remove-section", n]
        cmd.append(str(cand))
        subprocess.run(cmd, check=True, capture_output=True)
    print(f"{cand.name}: dropped {', '.join(drop) or '-'}"
          + (f"; KEPT-live {', '.join(blocked)}" if blocked else ""))
    return 1 if blocked else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
