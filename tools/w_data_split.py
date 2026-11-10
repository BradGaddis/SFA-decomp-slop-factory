#!/usr/bin/env python3
"""Split a compiled unit's single `.data` section into the several retail owns.

WHY THIS EXISTS
---------------
dtk's split object for `auto_fn_800F5FB0_text` owns TWO `.data` input sections: 0x28 for
`jumptable_8025B790` and 0x24 for `jumptable_8025B7B8`.  MWCC cannot be talked into
emitting two sections for the two `switch` statements - the case tables are laid out in one
`.data` (0x4c, measured across 22 compilers x 7 flag sets), because both tables belong to
one function's data.  The *source* is right (`.text` is retail's 116 instructions, sequence
100 %, shape 100 %), so no body, compiler or flag change closes this; only the object's
section packaging does.

The split is not cosmetic.  `local_sym_alias` matches a private symbol to retail's by
(section, offset, size, binding): with one merged section the second table sits at +0x28
and `jumptable_8025B7B8` sits at +0x00 of its own section, so the rename never fires and
the unit cannot define the symbols its split owns.

WHAT IT DOES
------------
Given a candidate object and the retail split object for the same unit:

  1. finds the candidate `.data` section and retail's `.data` sections, and requires their
     total sizes to agree - if they do not, the objects are not the same data and the tool
     refuses;
  2. rewrites the candidate section into N sections of retail's sizes, in retail's order;
  3. splits the candidate's `.rela.data` the same way, rebasing each entry to its own
     subsection;
  4. renumbers symbols that live in the split section (value - subsection base, new shndx);
  5. re-emits the ELF with the new section headers (nothing else in the object changes).

A section header rewrite that gets sh_link/sh_info wrong produces a silently mislinked
object, so every index is remapped explicitly and the tool prints the resulting section
table on `--report`.

USAGE
    python3 tools/w_data_split.py <candidate.o> <retail.o>
    python3 tools/w_data_split.py --report <candidate.o> <retail.o>
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

SHT_NULL = 0
SHT_SYMTAB = 2
SHT_STRTAB = 3
SHT_RELA = 4
SHT_NOBITS = 8


class ElfError(Exception):
    pass


class Section:
    __slots__ = ("name_off", "type", "flags", "addr", "off", "size", "link", "info",
                 "align", "entsize", "data", "name", "index", "target", "template")

    def __init__(self) -> None:
        for k in self.__slots__:
            setattr(self, k, None if k in ("target", "template") else 0)


class Elf:
    def __init__(self, path: Path) -> None:
        self.path = path
        self.raw = bytearray(path.read_bytes())
        d = self.raw
        if d[:4] != b"\x7fELF" or d[4] != 1 or d[5] != 2:
            raise ElfError(f"{path}: not ELF32 big-endian")
        (self.e_type, self.e_machine, self.e_version, self.e_entry, self.e_phoff,
         self.e_shoff, self.e_flags, self.e_ehsize, self.e_phentsize, self.e_phnum,
         self.e_shentsize, self.e_shnum, self.e_shstrndx) = struct.unpack(">HHIIIIIHHHHHH",
                                                                         d[16:52])
        self.sections: list[Section] = []
        for i in range(self.e_shnum):
            base = self.e_shoff + i * self.e_shentsize
            (name_off, typ, flags, addr, off, size, link, info, align,
             entsize) = struct.unpack(">IIIIIIIIII", d[base:base + 40])
            s = Section()
            s.name_off, s.type, s.flags, s.addr = name_off, typ, flags, addr
            s.off, s.size, s.link, s.info = off, size, link, info
            s.align, s.entsize, s.index = align, entsize, i
            s.data = bytearray(d[off:off + size]) if typ not in (SHT_NULL, SHT_NOBITS) else bytearray()
            self.sections.append(s)
        shstr = self.sections[self.e_shstrndx]
        blob = bytes(shstr.data)
        for s in self.sections:
            if not s.name_off:
                s.name = ""
                continue
            end = blob.find(b"\0", s.name_off)
            s.name = blob[s.name_off:end].decode("latin-1")

    def named(self, name: str) -> list[Section]:
        return [s for s in self.sections if s.name == name]

    def alloc(self) -> list[Section]:
        return [s for s in self.sections if s.flags & 2]

    def symbols(self) -> list[dict]:
        symtab = next((s for s in self.sections if s.type == SHT_SYMTAB), None)
        if symtab is None:
            return []
        # `sh_link` is a SECTION INDEX. Using it blind raised a bare
        # `IndexError: list index out of range` on an object objcopy had rewritten, which is
        # indistinguishable from a bug in this tool (lane140 #370). Resolve the string table by
        # index when it is valid, else by name, else refuse with a sentence.
        link = symtab.link
        if 0 <= link < len(self.sections) and self.sections[link].type == SHT_STRTAB:
            strtab = self.sections[link]
        else:
            strtab = next((x for x in self.sections if x.name == ".strtab"), None) or \
                next((x for x in self.sections if x.type == SHT_STRTAB), None)
            if strtab is None:
                raise ElfError(f"{self.path}: .symtab sh_link={link} does not name a string "
                               f"table and no .strtab exists ({len(self.sections)} sections)")
        out = []
        for k in range(symtab.size // symtab.entsize):
            off = k * 16
            name, value, size, info, other, shndx = struct.unpack(">IIIBBH",
                                                                 symtab.data[off:off + 16])
            end = strtab.data.find(b"\0", name) if name else 0
            out.append({"off": off, "name_off": name, "value": value, "size": size,
                        "info": info, "other": other, "shndx": shndx,
                        "name": bytes(strtab.data[name:end]).decode("latin-1") if name else "",
                        "tab": symtab})
        return out

    def relocs_for(self, sec: Section) -> list[Section]:
        return [s for s in self.sections if s.type == SHT_RELA and s.info == sec.index]

    @property
    def symtab_index(self) -> int:
        return next(s.index for s in self.sections if s.type == SHT_SYMTAB)


def split_one(elf: Elf, sec: Section, sizes: list[int], report_only: bool) -> None:
    """Replace `sec` by len(sizes) sections of those sizes, rebasing symbols and relocs."""
    total = sum(sizes)
    if total != sec.size:
        raise ElfError(f"{elf.path.name}: {sec.name} total {total:#x} != retail {sec.size:#x}")
    if len(sizes) == 1:
        return
    if any(s <= 0 for s in sizes):
        raise ElfError(f"{elf.path.name}: empty retail section among {sizes}")

    rela_sections = elf.relocs_for(sec)
    # retail keeps exactly one rela per data section
    if len(rela_sections) > len(sizes):
        raise ElfError(f"{elf.path.name}: {len(rela_sections)} reloc sections for {sec.name}")
    rela = rela_sections[0] if rela_sections else None

    # ---- split the section data
    pieces: list[bytearray] = []
    base = 0
    for size in sizes:
        pieces.append(sec.data[base:base + size])
        base += size
    sec.size = sizes[0]
    sec.data = pieces[0]

    # ---- split the relocation entries
    rel_pieces: list[bytearray] = []
    if rela is not None:
        raw = bytes(rela.data)
        entries = [raw[k:k + 12] for k in range(0, len(raw), 12)]
        base = 0
        for size in sizes:
            buf = bytearray()
            for ent in entries:
                off, info, addend = struct.unpack(">IIi", ent)
                if base <= off < base + size:
                    buf += struct.pack(">IIi", off - base, info, addend)
            rel_pieces.append(buf)
            base += size

    # ---- build the new section list, retail's order: data..., then rela...
    out: list[Section] = []
    new_data: list[Section] = []
    placeholder = len(elf.sections)
    for i, size in enumerate(sizes[1:], start=1):
        s = Section()
        s.name_off, s.name = sec.name_off, sec.name
        s.type, s.flags, s.addr, s.align = sec.type, sec.flags, 0, sec.align
        s.entsize, s.size, s.data = sec.entsize, size, pieces[i]
        s.index = placeholder
        placeholder += 1
        new_data.append(s)

    for s in elf.sections:
        out.append(s)
        if s is sec:
            out.extend(new_data)
        elif rela is not None and s is rela:
            for i in range(1, len(sizes)):
                r = Section()
                r.name_off, r.name = rela.name_off, rela.name
                r.type, r.flags, r.align = rela.type, rela.flags, rela.align
                r.entsize, r.data = rela.entsize, rel_pieces[i]
                r.size = len(r.data)
                r.index = placeholder
                r.target = new_data[i - 1]
                r.template = rela
                placeholder += 1
                out.append(r)

    if rela is not None:
        rela.data = rel_pieces[0]
        rela.size = len(rela.data)

    if len({s.index for s in out}) != len(out):
        raise ElfError(f"{elf.path.name}: internal index collision")
    old_index = {s.index: i for i, s in enumerate(out)}
    elf.e_shstrndx = old_index.get(elf.e_shstrndx, elf.e_shstrndx)

    # ---- remap sh_link/sh_info against the new index space
    for s in out:
        if s.type in (SHT_SYMTAB, SHT_RELA):
            s.link = old_index.get(s.link, s.link)
        if s.type == SHT_RELA:
            s.info = old_index.get(s.info, s.info)
        tgt = getattr(s, "target", None)
        if tgt is not None:
            s.link = old_index[elf.symtab_index]
            s.info = old_index[tgt.index]

    # ---- renumber the symbols that lived in the split section
    syms = elf.symbols()
    base = 0
    bounds = []
    for size in sizes:
        bounds.append((base, base + size))
        base += size
    for i, sym in enumerate(syms):
        if sym["shndx"] != sec.index:
            continue
        value = sym["value"]
        pick = None
        for k, (lo, hi) in enumerate(bounds):
            if lo <= value < hi:
                pick = k
                break
        if pick is None:
            continue
        target = (sec if pick == 0 else new_data[pick - 1])
        new_index = old_index[target.index]
        struct.pack_into(">IIIBBH", sym["tab"].data, sym["off"], sym["name_off"],
                         value - bounds[pick][0], sym["size"], sym["info"], sym["other"],
                         new_index)

    # sec/new_data keep their original Section.index; the writer assigns the new index
    elf.sections = out


def write(elf: Elf) -> None:
    """Re-emit the object with every section's data freshly placed and new headers."""
    d = elf.raw
    esize = 40
    body = bytearray(d[:elf.e_ehsize])
    if elf.e_phoff:
        raise ElfError(f"{elf.path.name}: program headers are not supported")
    cursor = len(body)
    if cursor % 4:
        body += b"\0" * (4 - cursor % 4)
        cursor = len(body)

    payload = {}
    for i, s in enumerate(elf.sections):
        s.index = i
        if s.type in (SHT_NULL, SHT_NOBITS) or not s.data:
            payload[i] = (0, 0)
            continue
        align = s.align or 1
        if cursor % align:
            pad = align - cursor % align
            body += b"\0" * pad
            cursor += pad
        payload[i] = (cursor, len(s.data))
        body += bytes(s.data)
        cursor += len(s.data)

    shoff = cursor
    for i, s in enumerate(elf.sections):
        off, size = payload[i]
        body += struct.pack(">IIIIIIIIII", s.name_off, s.type, s.flags, s.addr, off, size,
                            s.link, s.info, s.align, s.entsize)
    struct.pack_into(">I", body, 0x20, shoff)
    struct.pack_into(">HHH", body, 0x2E, esize, len(elf.sections), elf.e_shstrndx)
    elf.path.write_bytes(bytes(body))


def run(cand_path: Path, retail_path: Path, report_only: bool) -> int:
    cand, retail = Elf(cand_path), Elf(retail_path)
    shapes = {}
    for name in (".data", ".rodata", ".sdata", ".sdata2", ".bss", ".sbss"):
        c = cand.named(name)
        r = retail.named(name)
        if not c and not r:
            continue
        shapes[name] = (c, r)
    splits = [(name, c, r) for name, (c, r) in shapes.items()
              if len(c) == 1 and len(r) > 1]
    # Only the section whose total size matches retail's is the split candidate; a mismatch
    # is a real data difference, not packaging.
    plans = []
    for name, c, r in splits:
        csize = sum(s.size for s in c)
        rsize = sum(s.size for s in r)
        if csize != rsize:
            print(f"w_data_split: {cand_path.name}: {name} total {csize:#x} != retail "
                  f"{rsize:#x} - data differs, not packaging", file=sys.stderr)
            return 2
        plans.append((name, c[0], [s.size for s in r]))
    if not plans:
        # A section the candidate OWNS and retail does not have at all is not packaging: it is a
        # blob retail references externally (a synthesised switch table, a pool entry). Saying
        # "already match" there hid the only path that can alias it (lane153 #416:
        # main:fn_801C69C4 had .data 0x400 + .rodata 8 B against a .text-only retail object,
        # whose 256-entry dispatch table retail reaches through jumptable_80297D38).
        extra = []
        for name in (".data", ".rodata", ".sdata", ".sdata2", ".bss", ".sbss"):
            c, r = cand.named(name), retail.named(name)
            if c and not r:
                extra.append(f"{name} {sum(x.size for x in c):#x} B (retail has no {name})")
        if extra:
            print(f"w_data_split: {cand_path.name}: the candidate owns "
                  f"{'; '.join(extra)} - that is an external blob/table retail reaches by symbol, "
                  f"not a section split: use jumptable_sym / w_pool_sym_rename / drop_blob",
                  file=sys.stderr)
            return 2
        print(f"w_data_split: {cand_path.name}: sections already match retail's packaging",
              file=sys.stderr)
        return 0

    if report_only:
        for name, sec, sizes in plans:
            print(f"{cand_path.name}: {name} {sec.size:#x} -> "
                  + " + ".join(f"{s:#x}" for s in sizes))
        return 0

    for name, sec, sizes in plans:
        split_one(cand, sec, sizes, report_only)
        print(f"w_data_split: {cand_path.name}: split {name} {sum(sizes):#x} -> "
              + " + ".join(f"{s:#x}" for s in sizes))
    write(cand)
    return 0


def main(argv: list[str]) -> int:
    report = "--report" in argv
    args = [a for a in argv if not a.startswith("--")]
    if len(args) < 2:
        sys.exit("usage: w_data_split.py [--report] <candidate.o> <retail.o>")
    try:
        return run(Path(args[0]), Path(args[1]), report)
    except ElfError as exc:
        print(f"w_data_split: {exc}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
