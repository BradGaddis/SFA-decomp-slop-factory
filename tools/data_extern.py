#!/usr/bin/env python3
"""Point a unit object's file-scope data at the retail symbols instead of
carrying its own copy.

A whole-TU object defines every static the shipped source declares, so it
contributes .bss/.sbss/.sdata/.data bytes that the retail split units do not own;
inserting that unit mid-image would move every later symbol in those sections.
The retail split objects instead reference the symbols the data units already
provide (`CommandList_802DE5B0`, `StopAtNextInt_80386590`).

This rewrites the object, not the source, so the code stays byte-identical:

  * every defined symbol of the named sections is renamed to its retail name and
    made undefined, so the linker resolves it from the retail data unit,
  * a section pseudo-symbol that mwcc folds offsets into (`...bss.0`) is renamed
    to the symbol the section's block starts at, which keeps the folded constant
    offsets correct,
  * the section loses SHF_ALLOC and its size, so it contributes no bytes.

New names are appended to a fresh string table at the end of the file, so no
section offset has to be rewritten.

    python3 tools/data_extern.py <obj> --section .bss=CommandList_802DE5B0 \
        --sym StopAtNextInt=StopAtNextInt_80386590 ...
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

SHF_ALLOC = 0x2
SHT_SYMTAB = 2
STB_GLOBAL = 1
STT_NOTYPE = 0
SHN_UNDEF = 0


class Obj:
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

    def symtab(self) -> dict:
        return next(s for s in self.sections() if s["type"] == SHT_SYMTAB)

    def symbols(self) -> list[dict]:
        symtab = self.symtab()
        strtab = self.sh(symtab["link"])
        out = []
        for i in range(symtab["size"] // symtab["entsize"]):
            base = symtab["off"] + i * symtab["entsize"]
            name, value, size, info, other, shndx = struct.unpack_from(">IIIBBH", self.d, base)
            out.append({"i": i, "base": base, "value": value, "size": size,
                        "info": info, "other": other, "shndx": shndx,
                        "name": self.cstr(strtab["off"] + name) if name else ""})
        return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("obj")
    ap.add_argument("--section", action="append", default=[],
                    help="SECTION=RETAIL_SYMBOL naming the symbol the block starts at")
    ap.add_argument("--sym", action="append", default=[],
                    help="LOCAL_NAME=RETAIL_SYMBOL for one object")
    a = ap.parse_args(argv)
    path = Path(a.obj)
    sections = dict(s.split("=", 1) for s in a.section)
    symmap = dict(s.split("=", 1) for s in a.sym)
    o = Obj(path.read_bytes())
    secs = {o.name_of(s): s for s in o.sections()}
    targets = {n: sections[n] for n in sections if n in secs}
    if not targets:
        print(f"{path.name}: no target section present")
        return 0
    # names to assign: explicit map plus each section's base pseudo-symbol
    assign: dict[tuple[int, str], str] = {}
    for s in o.symbols():
        if not s["name"] or s["shndx"] in (SHN_UNDEF, 0xFFF1, 0xFFF2) or s["shndx"] >= o.shnum:
            continue
        sec = o.name_of(o.sh(s["shndx"]))
        if sec not in targets:
            continue
        if s["name"] in symmap:
            assign[(s["i"], s["name"])] = symmap[s["name"]]
        elif s["name"].startswith("..."):
            assign[(s["i"], s["name"])] = targets[sec]
    if not assign:
        print(f"{path.name}: nothing to redirect in {sorted(targets)}")
        return 0
    # one fresh string table at EOF holding everything the old one had plus
    # the retail names, so no section has to move.
    symtab = o.symtab()
    strtab = o.sh(symtab["link"])
    blob = bytes(o.d[strtab["off"]:strtab["off"] + strtab["size"]])
    offsets = {}
    for new in sorted(set(assign.values())):
        offsets[new] = len(blob)
        blob += new.encode() + b"\x00"
    new_off = len(o.d)
    o.d += blob
    struct.pack_into(">I", o.d, strtab["base"] + 16, new_off)
    struct.pack_into(">I", o.d, strtab["base"] + 20, len(blob))
    info = (STB_GLOBAL << 4) | STT_NOTYPE
    for s in o.symbols():
        key = (s["i"], s["name"])
        if key not in assign:
            continue
        struct.pack_into(">IIIBBH", o.d, s["base"], offsets[assign[key]], 0, 0,
                         info, 0, SHN_UNDEF)
    # sh_info marks the first global symbol; renaming a local one moves that
    # boundary down, and the table must agree with the binding bits.
    symtab = o.symtab()
    first_global = None
    for s in o.symbols():
        if (s["info"] >> 4) == STB_GLOBAL and first_global is None:
            first_global = s["i"]
    if first_global is not None:
        struct.pack_into(">I", o.d, symtab["base"] + 28, first_global)
    # The section's relocation section has to go with it: leaving `.rela.data` at its old size
    # keeps a relocation whose target symbol is now undefined, and every consumer that pairs
    # relocations by offset then reports a reference retail resolves at compile time
    # (".data+44: candidate OnReset has no retail reloc") for a section that carries no bytes.
    rela_names = set()
    for name in targets:
        rela_names.update((f".rela{name}", f".rel{name}"))
    for name in targets:
        sh = o.sh(secs[name]["i"])
        struct.pack_into(">I", o.d, sh["base"] + 8, sh["flags"] & ~SHF_ALLOC)
        struct.pack_into(">I", o.d, sh["base"] + 20, 0)
        struct.pack_into(">I", o.d, sh["base"] + 16, sh["off"])
    for i in range(o.shnum):
        sh = o.sh(i)
        if o.name_of(sh) in rela_names:
            struct.pack_into(">I", o.d, sh["base"] + 20, 0)
    path.write_bytes(bytes(o.d))
    print(f"{path.name}: {len(assign)} data symbol(s) -> retail, "
          f"dropped {', '.join(sorted(targets))}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
