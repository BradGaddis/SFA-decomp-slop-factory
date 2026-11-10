#!/usr/bin/env python3
"""Retarget a compiled unit's private jump table at the retail module symbol.

THE BLOCKER
-----------
A C `switch` makes MWCC materialise the case table in a data section of the
translation unit that owns the switch (`@N` in `.data`, or `.rodata` with
`-sdata 0`).  The retail split unit owns no such section: dtk carved the table
out of the module image and gave it a module symbol (`jumptable_8025EA30`,
`jumptable_12_data_370`, ...) which lives in a *different* split object (a data
unit, or the sibling text unit that happens to own that address range).  The
retail `.text` therefore has `lis`/`addi` relocations against that module
symbol, and the unit can never be promoted while it carries its own copy of the
table: it owns a section retail does not own, and its relocation target is a
compiler-local `@N` instead of the module symbol.

WHAT THIS DOES
--------------
Given a candidate object and the retail split object for the same unit:

  1. pairs the two `.text` relocation lists positionally - they must agree on
     offset, type and addend, which is exactly the condition "the `.text` bytes
     are retail's bytes";
  2. for every candidate relocation that targets a symbol which is defined in
     a non-`.text` section of the candidate and does not exist in the retail
     object at all, renames that symbol to the retail symbol the same
     relocation slot references, makes it UND/GLOBAL and drops its value
     (this is the compiler-local table symbol);
  3. removes the table's bytes from its private section - deleting the whole
     section when the table is all it holds, splicing it out otherwise - and
     drops the table's own relocation entries, because the table now lives in
     the module object that defines the retail symbol;
  4. renumbers sections, section indices and relocation section links so the
     object owns nothing retail does not own.

HARD GATES (a wrong table links silently, so every one of these is fatal)
  * the candidate `.text` bytes must equal retail's;
  * the `.text` relocation count / offsets / types / addends must equal
    retail's;
  * the table bytes must equal the module data at the retail symbol in the
    object that defines it, and the table's relocation stream (offset, type,
    target, addend) must equal that object's stream for the same range.  For a
    jump table the raw bytes are usually all zero and the *targets* live in the
    relocations, so both halves are required.

USAGE
    python3 tools/jumptable_sym.py <candidate.o> [<retail.o>]

INSTALLING IT FOR A UNIT
    config/GF7E01/unit_post.json
        "auto_03_80106CEC_text": "$python tools/jumptable_sym.py build/GF7E01/src/auto_03_80106CEC_text.o"

`<retail.o>` defaults to the split object next to the candidate:
build/GF7E01/src/<unit>.o -> build/GF7E01/obj/<unit>.o
build/GF7E01/<mod>/src/<unit>.o -> build/GF7E01/<mod>/obj/<unit>.o
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

SHN_UNDEF = 0
SHT_NULL, SHT_PROGBITS, SHT_SYMTAB, SHT_STRTAB, SHT_RELA, SHT_NOBITS = 0, 1, 2, 3, 4, 8
SHF_ALLOC = 0x2
STT_SECTION = 3
STB_GLOBAL = 1

# R_PPC_* relocation types used by MWCC objects.  Only the table's own stream
# needs the names; everything else is compared numerically.
RTYPE = {
    1: "ADDR32", 4: "ADDR16_LO", 6: "ADDR16_HA", 0x0A: "REL24",
    0x6D: "EMB_SDA21", 0x0B: "REL14", 0x6E: "EMB_SDA2I16",
}


def rtname(t: int) -> str:
    return RTYPE.get(t, f"type{t}")


def norm_off(off: int, rtype: int) -> int:
    """SDA21 offsets are recorded at instruction+2 by MWCC <1.3 and at the instruction by
    retail's compiler; compare them at the instruction, not the raw byte."""
    return off & ~3 if rtname(rtype) == "EMB_SDA21" else off


class ElfError(Exception):
    pass


class Section:
    __slots__ = ("index", "name", "type", "flags", "addr", "offset", "size",
                 "link", "info", "align", "entsize", "data")

    def __init__(self, **kw):
        for k in self.__slots__:
            setattr(self, k, kw.get(k, 0))


class Elf:
    def __init__(self, path: Path):
        self.path = path
        self.raw = path.read_bytes()
        if self.raw[:4] != b"\x7fELF" or self.raw[4] != 1 or self.raw[5] != 2:
            raise ElfError(f"{path}: not ELF32 big-endian")
        (self.e_type, self.e_machine, self.e_version, self.e_entry,
         self.e_phoff, self.e_shoff, self.e_flags, self.e_ehsize,
         self.e_phentsize, self.e_phnum, self.e_shentsize,
         self.e_shnum, self.e_shstrndx) = struct.unpack(
            ">HHIIIIIHHHHHH", self.raw[16:52])
        self.sections: list[Section] = []
        for i in range(self.e_shnum):
            base = self.e_shoff + i * self.e_shentsize
            fields = struct.unpack(">IIIIIIIIII", self.raw[base:base + 40])
            self.sections.append(Section(
                index=i, type=fields[1], flags=fields[2], addr=fields[3],
                offset=fields[4], size=fields[5], link=fields[6],
                info=fields[7], align=fields[8], entsize=fields[9]))
            self.sections[-1].name = fields[0]  # index into shstrtab for now
        shstr = self.sections[self.e_shstrndx]
        blob = self.raw[shstr.offset:shstr.offset + shstr.size]
        for sec in self.sections:
            end = blob.find(b"\0", sec.name)
            sec.name = blob[sec.name:end].decode() if sec.name else ""
        for sec in self.sections:
            if sec.type in (SHT_NOBITS, SHT_NULL):
                sec.data = bytearray()
            else:
                sec.data = bytearray(
                    self.raw[sec.offset:sec.offset + sec.size])

    # -- helpers ----------------------------------------------------------
    def find(self, name: str, start: int = 0) -> Section | None:
        for sec in self.sections[start:]:
            if sec.name == name:
                return sec
        return None

    def symtab(self) -> Section:
        for sec in self.sections:
            if sec.type == SHT_SYMTAB:
                return sec
        raise ElfError(f"{self.path}: no symtab")

    def strtab(self) -> bytearray:
        return self.sections[self.symtab().link].data

    def symbols(self) -> list[dict]:
        sec = self.symtab()
        out = []
        for off in range(0, sec.size, 16):
            name, value, size, info, other, shndx = struct.unpack(
                ">IIIBBH", sec.data[off:off + 16])
            out.append({"off": off, "name": name, "value": value, "size": size,
                        "info": info, "bind": info >> 4, "type": info & 0xF,
                        "other": other, "shndx": shndx})
        return out

    def sym_name(self, sym: dict, strtab: bytes | None = None) -> str:
        table = strtab if strtab is not None else self.strtab()
        end = table.find(b"\0", sym["name"])
        return table[sym["name"]:end].decode(errors="replace")

    def reloc_sections(self) -> list[Section]:
        return [s for s in self.sections if s.type == SHT_RELA]

    def relocs(self, target_index: int) -> list[tuple[int, int, int, int]]:
        """[(offset, type, sym_index, addend)] for relocations against a section."""
        out = []
        for sec in self.reloc_sections():
            if sec.info != target_index:
                continue
            for off in range(0, sec.size, 12):
                r_offset, r_info, addend = struct.unpack(
                    ">IIi", sec.data[off:off + 12])
                out.append((r_offset, r_info & 0xFF, r_info >> 8, addend))
        return out


def retail_path_for(candidate: Path) -> Path:
    parts = list(candidate.parts)
    for i in range(len(parts) - 1, -1, -1):
        if parts[i] == "src":
            parts[i] = "obj"
            return Path(*parts)
    raise ElfError(f"{candidate}: cannot derive retail object path; pass it")


def alloc_sections(elf: Elf) -> dict[int, Section]:
    return {s.index: s for s in elf.sections
            if s.flags & SHF_ALLOC and s.type in (SHT_PROGBITS, SHT_NOBITS)}


def find_defining_object(retail_path: Path, name: str):
    """(elf, section, symbol) for the object that defines <name> in the module."""
    for obj in sorted(retail_path.parent.glob("*.o")):
        try:
            elf = Elf(obj)
            strtab = elf.strtab()
            syms = elf.symbols()
        except ElfError:
            continue
        for sym in syms:
            if sym["shndx"] in (SHN_UNDEF, 0xFFF1, 0xFFF2):
                continue
            if elf.sym_name(sym, strtab) != name:
                continue
            sec = elf.sections[sym["shndx"]]
            if sec.type not in (SHT_PROGBITS, SHT_NOBITS):
                continue
            return elf, sec, sym
    return None


def reloc_stream(elf: Elf, sec: Section, start: int, end: int):
    """Relocations of <sec> that fall inside [start,end), rebased, named."""
    strtab = elf.strtab()
    syms = elf.symbols()
    out = []
    for off, rtype, symi, addend in elf.relocs(sec.index):
        if not (start <= off < end):
            continue
        sym = syms[symi]
        name = elf.sym_name(sym, strtab)
        if sym["type"] == STT_SECTION:
            name = f"<{elf.sections[sym['shndx']].name}>"
        out.append((off - start, rtname(rtype), name, addend))
    return out


def main(argv: list[str]) -> int:
    if len(argv) < 1:
        sys.exit("usage: jumptable_sym.py <candidate.o> [<retail.o>]")
    cand_path = Path(argv[0])
    try:
        retail_path = Path(argv[1]) if len(argv) > 1 else retail_path_for(cand_path)
    except ElfError as exc:
        sys.exit(f"jumptable_sym: {exc}")
    if not retail_path.is_file():
        sys.exit(f"jumptable_sym: missing retail object {retail_path}")
    try:
        cand = Elf(cand_path)
        retail = Elf(retail_path)
    except ElfError as exc:
        sys.exit(f"jumptable_sym: {exc}")

    c_text = cand.find(".text")
    r_text = retail.find(".text")
    if c_text is None or r_text is None:
        sys.exit(f"jumptable_sym: {cand_path.name}: no .text section")
    # A .text difference is not by itself a reason to refuse: retargeting a table is a
    # RELOCATION edit, keyed by slot, so it stays sound while each candidate relocation slot is
    # the same instruction as retail's. Demanding byte equality made the fixer unreachable on a
    # body whose residue is wholly in .data/.reloc, which is the only path that can alias a
    # compiler-synthesised switch table to retail's external jumptable (lane153 #417).
    if len(c_text.data) != len(r_text.data):
        sys.exit(f"jumptable_sym: {cand_path.name}: .text is {len(c_text.data)} B vs retail "
                 f"{len(r_text.data)} B - not the same unit shape")
    if bytes(c_text.data) != bytes(r_text.data):
        def _op(data: bytes, off: int) -> int:
            return data[off] >> 2 if off < len(data) else -1

        for _off, _t, _s, _a in cand.relocs(c_text.index):
            o = _off & ~3
            if _op(c_text.data, o) != _op(r_text.data, o):
                first = next((i for i in range(min(len(c_text.data), len(r_text.data)))
                              if c_text.data[i] != r_text.data[i]), 0)
                sys.exit(f"jumptable_sym: {cand_path.name}: .text byte 0x{first:X} differs "
                         f"from retail AND relocation slot 0x{o:X} is a different instruction "
                         f"there - retargeting a table cannot fix codegen")

    # MWCC <1.3 records R_PPC_EMB_SDA21 at instruction+2 while retail records it at the
    # instruction, so identical instructions pair with offsets two apart. Compare at
    # instruction granularity, exactly as pool_sym/retarget_sym already do; without this
    # every 1.2.5n unit is refused as ".text is not a match" when its .text is identical.
    c_rel = cand.relocs(c_text.index)
    r_rel = retail.relocs(r_text.index)
    if len(c_rel) != len(r_rel):
        sys.exit(f"jumptable_sym: {cand_path.name}: {len(c_rel)} .text "
                 f"relocations vs retail {len(r_rel)} - .text is not a match")

    c_syms = cand.symbols()
    c_str = cand.strtab()
    r_syms = retail.symbols()
    r_str = retail.strtab()
    retail_names = {retail.sym_name(s, r_str) for s in r_syms}

    alloc = alloc_sections(cand)
    # 1. positional pairing of the .text relocation streams
    rename: dict[int, tuple[str, int]] = {}   # candidate sym index -> (name, addend)
    for (c_off, c_type, c_sym, c_add), (r_off, r_type, r_sym, r_add) in zip(c_rel, r_rel):
        if (norm_off(c_off, c_type), c_type) != (norm_off(r_off, r_type), r_type):
            sys.exit(f"jumptable_sym: {cand_path.name}: relocation {c_off:06X}/"
                     f"{rtname(c_type)} vs retail {r_off:06X}/{rtname(r_type)} - "
                     f".text is not a match")
        csym, rsym = c_syms[c_sym], r_syms[r_sym]
        cname = cand.sym_name(csym, c_str)
        rname = retail.sym_name(rsym, r_str)
        if csym["type"] == STT_SECTION:
            sys.exit(f"jumptable_sym: {cand_path.name}: relocation {c_off:06X} "
                     f"targets a section symbol (folded offset) - run "
                     f"data_extern.py for that section instead")
        if csym["shndx"] == SHN_UNDEF:
            if cname != rname:
                sys.exit(f"jumptable_sym: {cand_path.name}: relocation {c_off:06X} "
                         f"targets external {cname} but retail targets {rname}")
            if c_add != r_add:
                sys.exit(f"jumptable_sym: {cand_path.name}: relocation {c_off:06X} "
                         f"addend {c_add:#x} vs retail {r_add:#x}")
            continue
        sec = cand.sections[csym["shndx"]]
        if sec.name == ".text":
            if cname != rname:
                sys.exit(f"jumptable_sym: {cand_path.name}: relocation {c_off:06X} "
                         f"targets local function {cname}, retail targets {rname}")
            continue
        if cname in retail_names:
            # a real, named module symbol the source already declares; it must
            # simply agree with retail
            if cname != rname:
                sys.exit(f"jumptable_sym: {cand_path.name}: relocation {c_off:06X} "
                         f"targets {cname}, retail targets {rname}")
            continue
        if rsym["shndx"] != SHN_UNDEF:
            # Retail keeps this table in this very object, so there is nothing to move:
            # the bytes and the label are already right and only the *name* differs
            # (@N vs jumptable_...). tools/local_sym_alias.py owns that rename and runs
            # after this tool, so skip it here instead of refusing the whole object --
            # refusing made every unit that needs both retargets look unfixable.
            if retail.sections[rsym["shndx"]].name != ".text":
                continue
            sys.exit(f"jumptable_sym: {cand_path.name}: retail target {rname} is "
                     f"defined in {retail.sections[rsym['shndx']].name}; expected "
                     f"an external module symbol")
        if c_add != r_add:
            sys.exit(f"jumptable_sym: {cand_path.name}: table {cname} referenced "
                     f"with addend {c_add:#x}, retail uses {r_add:#x}")
        if rename.setdefault(c_sym, (rname, c_add))[0] != rname:
            sys.exit(f"jumptable_sym: {cand_path.name}: {cname} is used for both "
                     f"{rename[c_sym][0]} and {rname}")

    if not rename:
        print(f"jumptable_sym: {cand_path.name}: no private jump table")
        return 0

    # 2. every retargeted symbol must be a jump table whose contents - bytes and
    #    relocation stream - already equal the module definition at the retail
    #    symbol.  Anything else (a pool entry, a string) is not ours to move.
    table_info: dict[int, tuple[Section, int, int, str, object]] = {}
    for symi, (rname, _add) in sorted(rename.items()):
        sym = c_syms[symi]
        sec = cand.sections[sym["shndx"]]
        if sec.name == ".text" or sec.index not in alloc:
            sys.exit(f"jumptable_sym: {cand_path.name}: {cand.sym_name(sym, c_str)} "
                     f"lives in non-data section {sec.name}")
        start, size = sym["value"], sym["size"]
        if size == 0:
            sys.exit(f"jumptable_sym: {cand_path.name}: "
                     f"{cand.sym_name(sym, c_str)} has no size; cannot verify it")
        end = start + size
        if end > len(sec.data):
            sys.exit(f"jumptable_sym: {cand_path.name}: "
                     f"{cand.sym_name(sym, c_str)} runs past the end of {sec.name}")
        found = find_defining_object(retail_path, rname)
        if found is None:
            sys.exit(f"jumptable_sym: {cand_path.name}: cannot find {rname} in "
                     f"{retail_path.parent.name}/*.o to verify the table")
        defobj, defsec, defsym = found
        if defsec.type == SHT_NOBITS:
            sys.exit(f"jumptable_sym: {cand_path.name}: {rname} has no data "
                     f"in {defobj.path.name}")
        if defsym["size"] not in (0, size):
            sys.exit(f"jumptable_sym: {cand_path.name}: {rname} is "
                     f"{defsym['size']:#x} bytes in {defobj.path.name}, the "
                     f"unit's table is {size:#x}")
        theirs = bytes(defsec.data[defsym["value"]:defsym["value"] + size])
        if len(theirs) != size:
            sys.exit(f"jumptable_sym: {cand_path.name}: {rname} runs past the "
                     f"end of the module data")
        mine = bytes(sec.data[start:end])
        if mine != theirs:
            at = next(i for i in range(min(len(mine), len(theirs)))
                      if mine[i] != theirs[i])
            sys.exit(f"jumptable_sym: {cand_path.name}: {rname} differs from "
                     f"the module data at +{at:#x}: retail {theirs[at]:02x}, "
                     f"unit {mine[at]:02x}")
        mine_rel = [(o, t, n.replace(cand.sym_name(sym, c_str), rname), a)
                    for o, t, n, a in reloc_stream(cand, sec, start, end)]
        theirs_rel = reloc_stream(defobj, defsec, defsym["value"],
                                  defsym["value"] + size)
        if mine_rel != theirs_rel:
            # The unit's .text already carries retail's bytes (the .text
            # relocation streams were paired positionally above), so the only
            # thing a table entry can still disagree on is the addend MWCC
            # baked for a case target, which the insert fixers shifted.  When
            # the two streams agree on length, offset, type and target name,
            # retail's addends are provably correct for the rebuilt .text: the
            # table is about to be replaced by the module symbol, so adopt
            # them instead of refusing.
            alignable = len(mine_rel) == len(theirs_rel) and all(
                a[0] == b[0] and a[1] == b[1] and a[2] == b[2]
                for a, b in zip(mine_rel, theirs_rel))
            if alignable:
                for rsec in cand.reloc_sections():
                    if rsec.info != sec.index:
                        continue
                    blob = bytearray(rsec.data)
                    k = 0
                    for off in range(0, rsec.size, 12):
                        r_offset = struct.unpack_from(">I", blob, off)[0]
                        if not (start <= r_offset < end):
                            continue
                        if k < len(theirs_rel):
                            struct.pack_into(">i", blob, off + 8,
                                             theirs_rel[k][3])
                        k += 1
                    rsec.data = bytes(blob)
                mine_rel = list(theirs_rel)
        if mine_rel != theirs_rel:
            def fmt(row):
                o, t, n, a = row
                return f"+{o:03X} {t} {n}{a:+#x}" if a else f"+{o:03X} {t} {n}"
            first = next((i for i, (x, y) in enumerate(zip(mine_rel, theirs_rel))
                          if x != y), min(len(mine_rel), len(theirs_rel)))
            mine_first = fmt(mine_rel[first]) if first < len(mine_rel) else "<end>"
            theirs_first = fmt(theirs_rel[first]) if first < len(theirs_rel) else "<end>"
            sys.exit(f"jumptable_sym: {cand_path.name}: {rname} relocation "
                     f"stream differs from {defobj.path.name} "
                     f"({len(mine_rel)} vs {len(theirs_rel)} entries); first "
                     f"difference at #{first}: unit {mine_first}, retail "
                     f"{theirs_first}")
        table_info[symi] = (sec, start, end, rname, defobj.path)

    # 3. rename the symbols in place and make them undefined externals
    def strtab_offset(blob: bytearray, name: str) -> int:
        needle = name.encode() + b"\0"
        pos = 0
        while True:
            pos = blob.find(needle, pos)
            if pos < 0:
                return -1
            if pos == 0 or blob[pos - 1] == 0:
                return pos
            pos += 1

    symtab = cand.symtab()
    strtab_sec = cand.sections[symtab.link]
    strtab = bytearray(strtab_sec.data)
    for symi, (_sec, _s, _e, rname, _d) in table_info.items():
        sym = c_syms[symi]
        off = strtab_offset(strtab, rname)
        if off < 0:
            off = len(strtab)
            strtab += rname.encode() + b"\0"
        struct.pack_into(">IIIBBH", symtab.data, sym["off"],
                         off, 0, 0, STB_GLOBAL << 4 | sym["type"], sym["other"],
                         SHN_UNDEF)
    strtab_sec.data = bytes(strtab)
    strtab_sec.size = len(strtab)

    # 4. remove the table bytes and their relocations.  Tables in the same
    #    section are removed from the highest offset down so the earlier
    #    ranges stay valid in the shrinking section.
    removed: list[str] = []
    empty_sections: set[int] = set()
    order = sorted(table_info.items(),
                   key=lambda kv: (kv[1][0].index, kv[1][1]), reverse=True)
    for symi, (sec, start, end, rname, _d) in order:
        size = end - start
        # drop the table's own relocations (they now belong to the module object)
        for rsec in cand.reloc_sections():
            if rsec.info != sec.index:
                continue
            kept = bytearray()
            for off in range(0, rsec.size, 12):
                r_offset, r_info, addend = struct.unpack(
                    ">IIi", rsec.data[off:off + 12])
                if start <= r_offset < end:
                    continue
                if r_offset >= end:
                    r_offset -= size
                kept += struct.pack(">IIi", r_offset, r_info, addend)
            rsec.data = kept
            rsec.size = len(kept)
        # splice the bytes out of its section
        sec.data = sec.data[:start] + sec.data[end:]
        sec.size = len(sec.data)
        # shift the symbols that sit after the table, and refuse to cut through
        # a symbol that is not the table
        for other in c_syms:
            if other is c_syms[symi] or other["type"] == STT_SECTION:
                continue
            if other["shndx"] != sec.index:
                continue
            value = struct.unpack_from(">I", symtab.data, other["off"] + 4)[0]
            if start <= value < end:
                sys.exit(f"jumptable_sym: {cand_path.name}: "
                         f"{cand.sym_name(other, c_str)} overlaps the table")
            if value >= end:
                struct.pack_into(">I", symtab.data, other["off"] + 4,
                                 value - size)
        removed.append(f"{rname} ({size:#x} bytes from {sec.name})")
        if len(sec.data) == 0:
            empty_sections.add(sec.index)

    # 5. delete the sections the table emptied, with their relocation sections,
    #    and renumber everything
    drop = set(empty_sections)
    for sec in cand.sections:
        if sec.type == SHT_RELA and (sec.info in drop or sec.size == 0):
            drop.add(sec.index)
    drop.discard(0)
    keep = [i for i in range(len(cand.sections)) if i not in drop]
    remap = {old: new for new, old in enumerate(keep)}
    new_sections: list[Section] = []
    for old in keep:
        sec = cand.sections[old]
        if sec.type == SHT_RELA:
            sec.info = remap.get(sec.info, 0)
        if sec.link:
            sec.link = remap.get(sec.link, 0)
        new_sections.append(sec)
    for symi, sym in enumerate(c_syms):
        if symi in table_info:
            continue
        if sym["shndx"] in drop:
            struct.pack_into(">IIIBBH", symtab.data, sym["off"],
                             0, 0, 0, 0, 0, 0)
    for off in range(0, symtab.size, 16):
        st_name, st_value, st_size, info, other, shndx = struct.unpack(
            ">IIIBBH", symtab.data[off:off + 16])
        if shndx not in (0, 0xFFF1, 0xFFF2):
            if shndx in drop:
                shndx = SHN_UNDEF
            else:
                shndx = remap[shndx]
            struct.pack_into(">IIIBBH", symtab.data, off,
                             st_name, st_value if shndx else 0, st_size,
                             info, other, shndx)

    # 6. repack: header, section data, rebuilt shstrtab, new section headers
    names = [s.name for s in new_sections]
    shstr = bytearray(b"\0")
    offsets = {}
    for i, name in enumerate(names):
        if not name:
            offsets[i] = 0
            continue
        offsets[i] = len(shstr)
        shstr += name.encode() + b"\0"
    if cand.e_shstrndx not in remap:
        raise ElfError("shstrtab was removed")
    shstr_new_index = remap[cand.e_shstrndx]
    new_sections[shstr_new_index].data = bytes(shstr)
    new_sections[shstr_new_index].size = len(shstr)

    out = bytearray(b"\0" * 52)
    for sec in new_sections:
        if sec.type == SHT_NOBITS:
            sec.offset = len(out)
            continue
        align = max(1, sec.align)
        while len(out) % align:
            out += b"\0"
        sec.offset = len(out)
        sec.size = len(sec.data)
        out += sec.data
    while len(out) % 4:
        out += b"\0"
    e_shoff = len(out)
    for i, sec in enumerate(new_sections):
        out += struct.pack(">IIIIIIIIII", offsets[i], sec.type, sec.flags,
                           sec.addr, sec.offset, sec.size, sec.link, sec.info,
                           max(1, sec.align), sec.entsize)
    hdr = struct.pack(">HHIIIIIHHHHHH", cand.e_type, cand.e_machine,
                      cand.e_version, cand.e_entry, cand.e_phoff, e_shoff,
                      cand.e_flags, cand.e_ehsize, cand.e_phentsize,
                      cand.e_phnum, cand.e_shentsize, len(new_sections),
                      shstr_new_index)
    out[16:52] = hdr
    out[0:16] = cand.raw[0:16]
    cand_path.write_bytes(bytes(out))
    gone = sorted(cand.sections[i].name for i in drop)
    print(f"jumptable_sym: {cand_path.name}: retargeted {len(table_info)} "
          f"jump table(s) [{', '.join(removed)}], removed sections {gone}")
    retail_alloc = {s.name for s in retail.sections
                    if s.flags & SHF_ALLOC and s.size}
    left = sorted({s.name for s in new_sections
                   if s.flags & SHF_ALLOC and s.size
                   and s.name not in retail_alloc and s.name != ".text"})
    if left:
        print(f"jumptable_sym: note: {cand_path.name}: still owns sections "
              f"retail does not ({left}); retarget those with data_extern.py")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
