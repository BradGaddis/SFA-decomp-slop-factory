#!/usr/bin/env python3
"""Retarget a relocation from ``symbol+offset`` to the split label that names it.

dtk splits an object by the symbols it finds, and sometimes one shipped object
of eight bytes becomes two four-byte labels (``lbl_803867E8`` + ``lbl_803867EC``).
A source that declares the object once, as the original did, then addresses the
second half as ``lbl_803867E8+4``. The linked bytes are identical - ``+4`` from
the first label is the second label's address - but the relocation *names* the
wrong symbol, and ``objcopy --redefine-sym`` cannot express "point four bytes
into that symbol" (it would rewrite every reference to the symbol, and it cannot
carry an addend at all).

So these units sit at 100% .text and fail only the relocation comparison, which
makes them invisible to every existing post step. This one pairs the two
relocation streams positionally - the bytes already agree, so the k-th access is
the same access - and, for each slot where retail names ``B`` and the candidate
names ``A+k``, rewrites the candidate's reloc to symbol ``B`` with retail's
addend. A rewrite is legal only when the split proves the addresses are the same:

    addr(A) + k == addr(B) + retail_addend        (same section)

It is applied only when the predicted relocation list of every section equals
retail's exactly; otherwise the object is left untouched and the first remaining
difference is reported, because a partial rewrite would silently move an address.

    python3 tools/reloc_offset_alias.py <candidate.o> <retail.o> [--module M] [--dry-run]

Nothing is fabricated: the target symbol is written into the object's symbol
table as an undefined global of that exact name, which is what the linker needs
to resolve it from whichever unit the split gave it to.
"""
from __future__ import annotations

import os
import re
import struct
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(Path(__file__).resolve().parent))

import match as M  # noqa: E402

BIN = ROOT / "build" / "tools" / "binutils"
CONF = ROOT / "config" / "GF7E01"

SHT_SYMTAB = 2
SHT_RELA = 4
SHT_NOBITS = 8
STB_GLOBAL = 1
STT_NOTYPE = 0
SHN_UNDEF = 0


def _cstr(blob: bytes, off: int) -> str:
    end = blob.find(b"\0", off)
    return blob[off:end if end >= 0 else len(blob)].decode("latin-1")


class Elf32:
    """Minimal ELF32 reader (and RELA rewriter) for the objects MWCC emits."""

    def __init__(self, data: bytes):
        if data[:4] != b"\x7fELF":
            raise ValueError("not an ELF object")
        if data[4] != 1:
            raise ValueError("not a 32-bit ELF object")
        self.data = data
        self.e = "<" if data[5] == 1 else ">"
        self.e_shoff, = struct.unpack_from(self.e + "I", data, 0x20)
        self.e_shentsize, self.e_shnum, self.e_shstrndx = struct.unpack_from(
            self.e + "HHH", data, 0x2E)
        if not self.e_shnum or not self.e_shentsize:
            raise ValueError("object has no section table")
        fields = ("name_off", "type", "flags", "addr", "offset", "size",
                  "link", "info", "align", "entsize")
        self.sections = []
        for i in range(self.e_shnum):
            self.sections.append(dict(zip(fields, struct.unpack_from(
                self.e + "10I", data, self.e_shoff + i * self.e_shentsize))))
        shstr = self.sections[self.e_shstrndx]
        blob = data[shstr["offset"]:shstr["offset"] + shstr["size"]]
        for s in self.sections:
            s["name"] = _cstr(blob, s["name_off"])

    def by_name(self, name: str) -> dict | None:
        for s in self.sections:
            if s["name"] == name:
                return s
        return None

    def rela_sections(self) -> list[dict]:
        return [s for s in self.sections if s["type"] == SHT_RELA]

    def relocs(self) -> list[dict]:
        """Every RELA entry, file order, tagged with the section it patches."""
        out = []
        for sec in self.rela_sections():
            target = (self.sections[sec["info"]]["name"]
                      if sec["info"] < len(self.sections) else "?")
            for i in range(sec["size"] // 12):
                off, info, addend = struct.unpack_from(
                    self.e + "IIi", self.data, sec["offset"] + i * 12)
                out.append({"section": target, "index": i, "offset": off,
                            "sym_index": info >> 8, "type": info & 0xFF,
                            "addend": addend})
        return out

    def symbols(self) -> list[dict]:
        sym = self.by_name(".symtab")
        if sym is None:
            raise ValueError("no .symtab")
        strtab = self.sections[sym["link"]]
        names = self.data[strtab["offset"]:strtab["offset"] + strtab["size"]]
        out = []
        for i in range(sym["size"] // 16):
            name, value, size, info, other, shndx = struct.unpack_from(
                self.e + "IIIBBH", self.data, sym["offset"] + i * 16)
            out.append({"index": i, "name": _cstr(names, name), "value": value,
                        "size": size, "info": info, "shndx": shndx})
        return out

    def rewrite(self, edits: list[tuple[str, int, int, int]],
                add_names: list[str]) -> bytes:
        """Return new file bytes with RELA entries and symbols replaced.

        edits: [(section_name, entry_index, new_sym_index_or_None, new_addend)]
        with ``new_sym_index`` given as an index into the *returned* symbol table
        (appended symbols start after the existing ones).
        """
        symtab = self.by_name(".symtab")
        strtab = self.by_name(".strtab")
        add_str = b""
        add_syms = b""
        for i, name in enumerate(add_names):
            add_str += name.encode() + b"\0"
            add_syms += struct.pack(self.e + "IIIBBH",
                                    strtab["size"] + len(add_str) - len(name) - 1,
                                    0, 0, (STB_GLOBAL << 4) | STT_NOTYPE, 0,
                                    SHN_UNDEF)
        by_name = {}
        for sec in self.rela_sections():
            target = self.sections[sec["info"]]["name"]
            patches = {}
            for section, index, sym_index, addend in edits:
                if section != target:
                    continue
                pos = sec["offset"] + index * 12
                off, info, _ = struct.unpack_from(self.e + "IIi", self.data, pos)
                info = (sym_index << 8) | (info & 0xFF)
                patches[pos] = (off, info, addend)
            if patches:
                by_name[target] = patches
        # Rebuild the .rela sections with the patched entries.
        splices = []
        for sec in self.rela_sections():
            patches = by_name.get(self.sections[sec["info"]]["name"])
            if not patches:
                continue
            blob = bytearray(self.data[sec["offset"]:sec["offset"] + sec["size"]])
            for pos, (off, info, addend) in patches.items():
                struct.pack_into(self.e + "IIi", blob, pos - sec["offset"],
                                 off, info, addend)
            splices.append((sec["offset"], sec["offset"] + sec["size"], bytes(blob)))
        if add_syms:
            splices.append((symtab["offset"] + symtab["size"],
                            symtab["offset"] + symtab["size"], add_syms))
            splices.append((strtab["offset"] + strtab["size"],
                            strtab["offset"] + strtab["size"], add_str))
        splices.sort()

        def shift(x: int) -> int:
            delta = 0
            for start, end, data in splices:
                if end <= x:
                    delta += len(data) - (end - start)
            return x + delta

        out = bytearray()
        pos = 0
        for start, end, data in splices:
            out += self.data[pos:start]
            out += data
            pos = end
        out += self.data[pos:]
        table = bytearray(self.data[self.e_shoff:
                                    self.e_shoff + self.e_shentsize * self.e_shnum])
        for i, sec in enumerate(self.sections):
            base = i * self.e_shentsize
            if sec["type"] != SHT_NOBITS and sec["offset"]:
                struct.pack_into(self.e + "I", table, base + 16, shift(sec["offset"]))
            if sec["name"] in (".symtab", ".strtab"):
                grew = len(add_syms) if sec["name"] == ".symtab" else len(add_str)
                struct.pack_into(self.e + "I", table, base + 20, sec["size"] + grew)
        new_shoff = shift(self.e_shoff)
        if new_shoff + len(table) > len(out):
            out += b"\0" * (new_shoff + len(table) - len(out))
        out[new_shoff:new_shoff + len(table)] = table
        struct.pack_into(self.e + "I", out, 0x20, new_shoff)
        return bytes(out)


def split_symbols(module: str) -> dict[str, tuple[str, int]]:
    """name -> (section, address) from the module's split symbols."""
    path = CONF / ("symbols.txt" if module == "main" else f"{module}/symbols.txt")
    table: dict[str, tuple[str, int]] = {}
    if not path.is_file():
        return table
    for line in path.read_text(errors="replace").splitlines():
        m = re.match(r"^(\S+)\s*=\s*\.(\w+):0x([0-9A-Fa-f]+);", line.strip())
        if m:
            table[m.group(1)] = (m.group(2), int(m.group(3), 16))
    return table


def module_of(obj: Path) -> str:
    parts = obj.resolve().parts
    try:
        i = parts.index("GF7E01")
    except ValueError:
        return "main"
    rest = parts[i + 1:]
    return "main" if len(rest) <= 2 else rest[0]


def signed(addend: int) -> int:
    return addend - (1 << 32) if addend >= (1 << 31) else addend


def same_address(a: dict, b: dict, syms: dict[str, tuple[str, int]]) -> bool:
    ia, ib = syms.get(a["sym"]), syms.get(b["sym"])
    if ia is None or ib is None:
        return False
    return (ia[0] == ib[0]
            and ia[1] + signed(a["addend"]) == ib[1] + signed(b["addend"]))


def main(argv: list[str]) -> int:
    module = ""
    dry_run = explain = False
    positional = []
    i = 0
    while i < len(argv):
        if argv[i] in ("--dry-run", "-n"):
            dry_run = True
            i += 1
            continue
        if argv[i] == "--explain":
            explain = True
            i += 1
            continue
        if argv[i] == "--module" and i + 1 < len(argv):
            module = argv[i + 1]
            i += 2
            continue
        positional.append(argv[i])
        i += 1
    if len(positional) < 2:
        print("usage: reloc_offset_alias.py <candidate.o> <retail.o> [--module M] "
              "[--dry-run] [--explain]", file=sys.stderr)
        return 1
    cand, retail = Path(positional[0]), Path(positional[1])
    if not cand.is_file() or not retail.is_file():
        return 0
    try:
        celf = Elf32(cand.read_bytes())
        relf = Elf32(retail.read_bytes())
        csyms, rsyms = celf.symbols(), relf.symbols()
    except (ValueError, struct.error) as exc:
        print(f"reloc_offset_alias: {cand.name}: {exc}", file=sys.stderr)
        return 1
    syms = split_symbols(module or module_of(retail))

    # Positional pairing of the .text relocation streams. The bytes already agree for
    # this class, so slot k of one stream is slot k of the other.
    ctext = [r for r in celf.relocs() if r["section"] == ".text"]
    rtext = [r for r in relf.relocs() if r["section"] == ".text"]
    if not ctext or len(ctext) != len(rtext):
        if explain:
            print(f"explain: {cand.name}: {len(ctext)} candidate vs {len(rtext)} retail "
                  f".text relocations: streams do not pair positionally", file=sys.stderr)
        return 0
    plans, illegal = [], []
    for a, b in zip(ctext, rtext):
        a["sym"] = csyms[a["sym_index"]]["name"] if a["sym_index"] < len(csyms) else ""
        b["sym"] = rsyms[b["sym_index"]]["name"] if b["sym_index"] < len(rsyms) else ""
        # MWCC <1.3 records R_PPC_EMB_SDA21 at instruction+2 while GNU as and
        # MWCC >=1.3 record it at the instruction address; compare at instruction
        # granularity so the same field still lines up.
        if (a["offset"] & ~3) != (b["offset"] & ~3) or a["type"] != b["type"]:
            continue
        if a["sym"] == b["sym"]:
            continue
        if not same_address(a, b, syms):
            illegal.append((a, b))
            continue
        plans.append((a, b))
    if not plans:
        if explain and illegal:
            a, b = illegal[0]
            print(f"explain: {cand.name}: {len(illegal)} name difference(s) are not "
                  f"address-equivalent, e.g. {a['sym']}{signed(a['addend']):+d} vs "
                  f"{b['sym']}{signed(b['addend']):+d}", file=sys.stderr)
        return 0

    # Existing symbol names can be reused; a name the object does not carry yet is
    # appended as an undefined global (the linker resolves it from the split unit).
    index = {}
    for s in csyms:
        if s["name"] and s["name"] not in index:
            index[s["name"]] = s["index"]
    add_names = []
    for _a, b in plans:
        if b["sym"] not in index and b["sym"] not in add_names:
            add_names.append(b["sym"])
    base = len(csyms)
    for n, name in enumerate(add_names):
        index[name] = base + n
    edits = [(".text", a["index"], index[b["sym"]], b["addend"]) for a, b in plans]
    try:
        new = celf.rewrite(edits, add_names)
    except (struct.error, ValueError) as exc:
        print(f"reloc_offset_alias: {cand.name}: rewrite failed: {exc}", file=sys.stderr)
        return 1

    # The whole relocation list must become retail's, or nothing is written: a
    # partially applied rewrite would move an address without a name to match.
    fd, tmp_name = tempfile.mkstemp(dir=str(cand.parent), prefix=".relocalias.")
    tmp = Path(tmp_name)
    try:
        with os.fdopen(fd, "wb") as fh:
            fh.write(new)
        want = M.relocations(retail)
        got = M.relocations(tmp)
        if got != want:
            diff = []
            for sec in sorted(set(want) | set(got)):
                for line in sorted(set(want.get(sec, [])) - set(got.get(sec, [])))[:2]:
                    diff.append(f"{sec}: retail {line} not reproduced")
                for line in sorted(set(got.get(sec, [])) - set(want.get(sec, [])))[:2]:
                    diff.append(f"{sec}: still {line}")
            print(f"reloc_offset_alias: {cand.name}: refused, relocation list would "
                  f"still differ ({'; '.join(diff[:3])})", file=sys.stderr)
            return 0
        if dry_run:
            made = ", ".join(f"{a['sym']}{signed(a['addend']):+d}->{b['sym']}"
                             f"{signed(b['addend']):+d}" for a, b in plans)
            print(f"reloc_offset_alias: {cand.name}: would retarget {len(plans)} "
                  f"relocation(s) ({made})", file=sys.stderr)
            return 0
        os.replace(tmp, cand)
    finally:
        if tmp.is_file():
            tmp.unlink()
    made = ", ".join(f"{a['sym']}{signed(a['addend']):+d}->{b['sym']}"
                     f"{signed(b['addend']):+d}" for a, b in plans)
    print(f"reloc_offset_alias: {cand.name}: {len(plans)} relocation(s) retargeted "
          f"({made})", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
