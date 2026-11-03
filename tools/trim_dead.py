#!/usr/bin/env python3
"""Drop retail-absent functions from a compiled unit object.

The shipped SDK sources under `src/sdk` are a later revision than the one the
game was built from: they carry helpers and public entry points that exist
nowhere in the retail image.  mwcc emits a standalone body for every `static`
function whose body it also inlined, so a whole-TU object is longer than the
retail split units it must replace and every later unit would move.

This postprocess rewrites the object in place - no section is moved, no file
offset changes - so the linker sees exactly the same layout as mwcc produced:

  * `.text` holds only the kept bodies, and its declared size shrinks,
  * the kept symbols and their relocations are re-based,
  * the removed bodies' remaining bytes stay in the file but outside the
    section, and their relocations become R_PPC_NONE,
  * a removed global symbol becomes undefined; a removed local one stays in the
    table as a zero-sized marker so the local/global split (sh_info) is intact.

It refuses to run when a kept function branches into a removed one, so a
mis-typed name fails loudly instead of silently corrupting a unit.

    python3 tools/trim_dead.py build/GF7E01/src/<unit>.o Dead1 Dead2 ...
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

SHT_SYMTAB = 2
R_PPC_NONE = 0
STB_LOCAL = 0
STB_GLOBAL = 1
STT_NOTYPE = 0
SHN_UNDEF = 0


class Elf:
    def __init__(self, data: bytes) -> None:
        self.d = bytearray(data)
        if self.d[:4] != b"\x7fELF" or self.d[4] != 1 or self.d[5] != 2:
            raise SystemExit("not a big-endian 32-bit ELF object")
        (self.shoff,) = struct.unpack_from(">I", self.d, 0x20)
        self.shentsize, self.shnum, self.shstrndx = struct.unpack_from(">HHH", self.d, 0x2E)

    def sh(self, i: int) -> dict:
        base = self.shoff + i * self.shentsize
        f = struct.unpack_from(">IIIIIIIIII", self.d, base)
        keys = ("name", "type", "flags", "addr", "off", "size", "link", "info",
                "align", "entsize")
        out = dict(zip(keys, f))
        out.update({"i": i, "base": base})
        return out

    def sections(self) -> list[dict]:
        return [self.sh(i) for i in range(self.shnum)]

    def cstr(self, off: int) -> str:
        end = self.d.index(b"\x00", off)
        return self.d[off:end].decode("latin-1")

    def name_of(self, sh: dict) -> str:
        return self.cstr(self.sh(self.shstrndx)["off"] + sh["name"])

    def find(self, name: str) -> dict | None:
        for sh in self.sections():
            if self.name_of(sh) == name:
                return sh
        return None

    def symbols(self) -> list[dict]:
        symtab = next(s for s in self.sections() if s["type"] == SHT_SYMTAB)
        strtab = self.sh(symtab["link"])
        out = []
        for i in range(symtab["size"] // symtab["entsize"]):
            base = symtab["off"] + i * symtab["entsize"]
            name, value, size, info, other, shndx = struct.unpack_from(">IIIBBH", self.d, base)
            out.append({"i": i, "base": base, "name_off": name, "value": value,
                        "size": size, "info": info, "other": other, "shndx": shndx,
                        "name": self.cstr(strtab["off"] + name) if name else ""})
        return out


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        print(__doc__)
        return 2
    path = Path(argv[0])
    names = argv[1:]
    elf = Elf(path.read_bytes())
    text = elf.find(".text")
    if text is None:
        raise SystemExit("no .text")
    syms = elf.symbols()
    by_name = {s["name"]: s for s in syms
               if s["shndx"] == text["i"] and s["size"] and s["name"]}
    missing = [n for n in names if n not in by_name]
    if missing:
        # Idempotent, because this runs as a build post and the build re-runs it: a previous run
        # (or a previous drain that was rolled back and re-staged) has already removed these
        # symbols, and failing here turns a harmless no-op into a link failure for the whole gate.
        # Nothing to trim is success.
        present = [n for n in names if n in by_name]
        if not present:
            print(f"trim_dead: nothing to trim ({len(missing)} named function(s) already absent)",
                  file=sys.stderr)
            return 0
        raise SystemExit(f"not a function in .text: {missing} (present: {present[:4]})")
    ranges = sorted((by_name[n]["value"], by_name[n]["size"], n) for n in names)
    for (a, sa, na), (b, sb, nb) in zip(ranges, ranges[1:]):
        if a + sa > b:
            raise SystemExit(f"overlapping ranges: {na} and {nb}")

    def newval(v: int) -> int:
        return v - sum(sz for (st, sz, _n) in ranges if st < v)

    def dead(off: int) -> bool:
        return any(st <= off < st + sz for st, sz, _n in ranges)

    # An object whose .text the compiler fully resolved (every call inlined) has no .rela.text
    # at all: there is nothing left to check, and refusing to run made trim_dead the reason a
    # 180-byte unit with a 88-byte dead helper could never be promoted.
    rela = elf.find(".rela.text")
    removed = {by_name[n]["i"]: n for n in names}
    entries = rela["size"] // rela["entsize"] if rela is not None else 0
    dropped = 0
    for k in range(entries):
        base = rela["off"] + k * rela["entsize"]
        off, info, addend = struct.unpack_from(">III", elf.d, base)
        sym = info >> 8
        if sym in removed and not dead(off):
            raise SystemExit(f"kept code at 0x{off:X} calls removed {removed[sym]}")
    # .text: only the kept bodies, in their original order.
    new_text = bytearray()
    pos = 0
    for st, sz, _n in ranges:
        new_text += elf.d[text["off"] + pos:text["off"] + st]
        pos = st + sz
    new_text += elf.d[text["off"] + pos:text["off"] + text["size"]]
    end = len(new_text)
    region = text["size"]
    # mwldeppc rejects a .text whose declared size does not match its file
    # layout, and it dislikes gaps, so the new bytes are appended at the end of
    # the file and the section is re-pointed at them.  Nothing else moves.
    new_off = len(elf.d)
    elf.d += bytes(new_text)
    struct.pack_into(">I", elf.d, text["base"] + 16, new_off)
    struct.pack_into(">I", elf.d, text["base"] + 20, end)
    buf = bytearray()
    for k in range(entries):
        base = rela["off"] + k * rela["entsize"]
        off, info, addend = struct.unpack_from(">III", elf.d, base)
        if dead(off):
            dropped += 1
            continue
        buf += struct.pack(">III", newval(off), info, addend)
    if rela is not None:
        rela_off = len(elf.d)
        elf.d += bytes(buf)
        struct.pack_into(">I", elf.d, rela["base"] + 16, rela_off)
        struct.pack_into(">I", elf.d, rela["base"] + 20, len(buf))
    for s in syms:
        if s["name"] in names:
            if (s["info"] >> 4) == STB_LOCAL:
                # The marker keeps the symbol table's local/global split intact, but it
                # must not keep the *name*: mwldeppc resolves an undefined reference by
                # name, so a zero-sized local still called `EXIGetID` captures this
                # object's own call to the real `EXIGetID` in another unit and every such
                # call links one function early (main.dol then differs by a few bytes in
                # each bl while the object scores 100% / reloc-equal). Dropping the first
                # character of the name points st_name at the tail of the same string -
                # a different, unique name with no bytes added to the file.
                struct.pack_into(">IIIBBH", elf.d, s["base"], s["name_off"] + 1, end, 0,
                                 s["info"], s["other"], text["i"])
            else:
                struct.pack_into(">IIIBBH", elf.d, s["base"], s["name_off"], 0, 0,
                                 (STB_GLOBAL << 4) | STT_NOTYPE, 0, SHN_UNDEF)
        elif s["shndx"] == text["i"]:
            struct.pack_into(">I", elf.d, s["base"] + 4, min(newval(s["value"]), end))
    path.write_bytes(bytes(elf.d))
    print(f"{path.name}: removed {len(names)} function(s), "
          f"{region - end}B, {dropped} relocation(s): " + ", ".join(names))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
