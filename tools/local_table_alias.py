#!/usr/bin/env python3
"""Give a unit's own jump table the name retail used.

Most units keep their `switch` table in a data section of the unit itself. dtk carved that table
out of the retail object and named it `jumptable_XXXXXXXX`, so the retail object still contains the
bytes — under a real name — while the candidate's table carries the compiler-local `@N`.
`tools/jumptable_sym.py` handles the case where the table lives in another object; it refuses when
the retail object defines the table itself ("defined in .data"), which left 545 units unfixable.

This handles that case: when the candidate's private table bytes equal the retail data at the
symbol the same relocation slot names, the only difference is the name — rename it.

    python3 tools/local_table_alias.py <candidate.o> <retail.o>
"""
from __future__ import annotations

import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BIN = ROOT / "build" / "tools" / "binutils"
SHN_UNDEF = 0


class Elf:
    def __init__(self, path: Path):
        self.raw = path.read_bytes()
        (self.shoff,) = struct.unpack(">I", self.raw[0x20:0x24])
        shentsize, shnum, shstrndx = struct.unpack(">HHH", self.raw[0x2E:0x34])
        self.sections = []
        for i in range(shnum):
            off = self.shoff + i * shentsize
            name, typ, flags, addr, offset, size, link, info, align, entsize = struct.unpack(
                ">IIIIIIIIII", self.raw[off:off + 40])
            self.sections.append({"name": name, "type": typ, "offset": offset, "size": size,
                                  "link": link, "entsize": entsize, "data": None})
        strtab = self.sections[shstrndx]
        base = strtab["offset"]
        for s in self.sections:
            end = self.raw.index(b"\0", base + s["name"])
            s["name"] = self.raw[base + s["name"]:end].decode(errors="replace")
            if s["type"] != 8:
                s["data"] = self.raw[s["offset"]:s["offset"] + s["size"]]
        symtab = next((i for i, s in enumerate(self.sections) if s["type"] == 2), None)
        self.symbols = []
        if symtab is not None:
            st = self.sections[symtab]
            strtab = self.sections[st["link"]]
            base = strtab["offset"]
            for off in range(0, st["size"], 16):
                name, value, size, info, other, shndx = struct.unpack(
                    ">IIIBBH", st["data"][off:off + 16])
                end = self.raw.index(b"\0", base + name)
                self.symbols.append({"name": self.raw[base + name:end].decode(errors="replace"),
                                     "value": value, "size": size, "shndx": shndx})

    def relocs(self, section: str) -> list[tuple[int, str, str]]:
        out = []
        for s in self.sections:
            if s["name"] == f".rela{section}" or s["name"] == f".rel{section}":
                symtab = self.sections[s["link"]]
                for off in range(0, s["size"], 12):
                    r_offset, r_info, r_addend = struct.unpack(">IIi", s["data"][off:off + 12])
                    sym = self.symbols[r_info >> 8]
                    out.append((r_offset & ~3, sym["name"], self.sections[sym["shndx"]]["name"]
                                if sym["shndx"] < len(self.sections) else ""))
                break
        return out

    def symbol(self, name: str):
        return next((s for s in self.symbols if s["name"] == name), None)

    def bytes_of(self, sym) -> bytes:
        sec = self.sections[sym["shndx"]]
        return sec["data"][sym["value"]:sym["value"] + sym["size"]]


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        print("usage: local_table_alias.py <candidate.o> <retail.o>", file=sys.stderr)
        return 1
    cand, retail = Path(argv[0]), Path(argv[1])
    if not cand.is_file() or not retail.is_file():
        return 0
    c, r = Elf(cand), Elf(retail)
    crel = c.relocs(".text")
    rrel = r.relocs(".text")
    if len(crel) != len(rrel):
        return 0
    renames: dict[str, str] = {}
    for (coff, cname, _csec), (roff, rname, rsec) in zip(crel, rrel):
        if coff != roff or cname == rname:
            continue
        if not re.match(r"^@\d+$", cname):
            continue
        csym = c.symbol(cname)
        rsym = r.symbol(rname)
        if csym is None or rsym is None or rsym["shndx"] == SHN_UNDEF:
            continue
        if rsec not in (".data", ".rodata", ".sdata"):
            continue
        cb, rb = c.bytes_of(csym), r.bytes_of(rsym)
        if not cb or cb != rb:
            # Different bytes mean this is not the same table; leave it to the strict tool.
            continue
        renames[cname] = rname
    if not renames:
        return 0
    args = [str(BIN / "powerpc-eabi-objcopy")]
    for old, new in sorted(renames.items()):
        args += ["--redefine-sym", f"{old}={new}"]
    args.append(str(cand))
    proc = subprocess.run(args, capture_output=True, text=True)
    if proc.returncode:
        print(f"local_table_alias: {cand.name}: {proc.stderr.strip()}", file=sys.stderr)
        return 1
    print(f"local_table_alias: {cand.name}: named {len(renames)} inline table(s) "
          f"({', '.join(f'{o}->{n}' for o, n in list(renames.items())[:3])})", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
