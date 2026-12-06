#!/usr/bin/env python3
"""Fold byte-identical duplicate symbol-table entries into one.

Metrowerks sometimes emits the same global label twice in one object (an inline-asm
label that is also declared in C). The object gate only compares sections and
relocations, so a unit with a duplicated symbol passes verify and then dies at link
with `multiply-defined: '__OSDBINTEND' in OS.o / Previously defined in OS.o`.

The two entries have the same name, value, binding and section, so dropping one is
byte-neutral for .text. Relocations may reference either index, so every REL/RELA
entry that names a duplicate is repointed at the surviving index first; the duplicate
slot is then blanked in place (empty name, local, UND), which keeps the symbol table
size and every existing index stable.

    python3 tools/sym_dedup.py <obj> [--dry-run]
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

SHT_SYMTAB = 2
SHT_REL = 9
SHT_RELA = 4
SHN_UNDEF = 0
STB_GLOBAL = 1
STT_NOTYPE = 0

KEYS = ("name", "type", "flags", "addr", "off", "size", "link", "info", "align", "entsize")


class Obj:
    def __init__(self, data: bytes) -> None:
        self.d = bytearray(data)
        if self.d[:4] != b"\x7fELF" or self.d[4] != 1 or self.d[5] != 2:
            raise SystemExit("sym_dedup: not a big-endian 32-bit ELF object")
        (self.shoff,) = struct.unpack_from(">I", self.d, 0x20)
        self.shentsize, self.shnum, self.shstrndx = struct.unpack_from(">HHH", self.d, 0x2E)

    def sh(self, i: int) -> dict:
        base = self.shoff + i * self.shentsize
        out = dict(zip(KEYS, struct.unpack_from(">IIIIIIIIII", self.d, base)))
        out["i"] = i
        return out

    def sections(self) -> list[dict]:
        return [self.sh(i) for i in range(self.shnum)]

    def cstr(self, off: int) -> str:
        end = self.d.index(b"\x00", off)
        return self.d[off:end].decode("latin-1")

    def symtab(self) -> dict:
        return next(s for s in self.sections() if s["type"] == SHT_SYMTAB)

    def symbols(self) -> list[dict]:
        symtab = self.symtab()
        strtab = self.sh(symtab["link"])
        out = []
        for i in range(symtab["size"] // symtab["entsize"]):
            base = symtab["off"] + i * symtab["entsize"]
            name, value, size, info, other, shndx = struct.unpack_from(">IIIBBH", self.d, base)
            out.append({"i": i, "base": base, "value": value, "size": size, "info": info,
                        "other": other, "shndx": shndx,
                        "name": self.cstr(strtab["off"] + name) if name else ""})
        return out


def _remap(info: int, remap: dict[int, int]) -> int:
    idx = info >> 8
    if idx in remap:
        return (remap[idx] << 8) | (info & 0xFF)
    return info


def dedup(path: Path, dry_run: bool = False) -> list[str]:
    o = Obj(path.read_bytes())
    symtab = o.symtab()
    groups: dict[tuple, list[int]] = {}
    for s in o.symbols():
        if not s["name"] or s["shndx"] == SHN_UNDEF:
            continue
        key = (s["name"], s["value"], s["size"], s["info"] >> 4, s["info"] & 0xF, s["shndx"])
        groups.setdefault(key, []).append(s["i"])
    remap: dict[int, int] = {}
    dropped: list[str] = []
    for key, idxs in groups.items():
        if len(idxs) < 2:
            continue
        keep = idxs[0]
        for dup in idxs[1:]:
            remap[dup] = keep
            dropped.append(f"{key[0]}#{dup}->{keep}")
    if not remap:
        return []
    reloc_edits = 0
    for sec in o.sections():
        if sec["type"] not in (SHT_REL, SHT_RELA):
            continue
        entsize = sec["entsize"] or (12 if sec["type"] == SHT_RELA else 8)
        for k in range(sec["size"] // entsize):
            base = sec["off"] + k * entsize
            off, info = struct.unpack_from(">II", o.d, base)
            new = _remap(info, remap)
            if new != info:
                struct.pack_into(">I", o.d, base + 4, new)
                reloc_edits += 1
    for dup in remap:
        base = symtab["off"] + dup * symtab["entsize"]
        struct.pack_into(">IIIBBH", o.d, base, 0, 0, 0,
                         (STB_GLOBAL << 4) | STT_NOTYPE, 0, SHN_UNDEF)
    if not dry_run:
        path.write_bytes(bytes(o.d))
    if dropped:
        print(f"{path.name}: folded {len(dropped)} duplicate symbol(s) "
              f"({', '.join(dropped)}), repointed {reloc_edits} relocation(s)")
    return dropped


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("obj")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv[1:])
    path = Path(a.obj)
    if not path.is_file():
        print(f"sym_dedup: {path} does not exist", file=sys.stderr)
        return 2
    dedup(path, a.dry_run)
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
