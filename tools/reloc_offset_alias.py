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

MWCC also writes a private ``.comment`` section that is a *parallel array* to the
symbol table: a 44-byte header followed by one 8-byte record per symbol, indexed
by symbol number. objdiff (and therefore `objdiff-cli report`) reads that array
by symbol count, so a symbol appended without its record makes the array one
entry short and the object unloadable ("Not enough bytes to read u32") even
though every ELF tool still accepts it. That is why the rewrite below grows the
comment section alongside the symbol table, copying retail's record for the
symbol when it has one.

The output is written to a temporary file and validated before it replaces the
candidate: the ELF must re-parse, every section must stay inside the file, the
.text bytes must be byte-identical, the relocation list must equal retail's, the
comment array must agree with the symbol count, ``readelf -h/-S/-r`` must succeed
and objdiff must load the result. Any failure leaves the original object in place
and exits non-zero, because a post step must never hand a corrupt object to the
linker or to the report.
"""
from __future__ import annotations

import os
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(Path(__file__).resolve().parent))

import match as M  # noqa: E402

BIN = ROOT / "build" / "tools" / "binutils"
OBJDIFF = ROOT / "build" / "tools" / "bin" / "objdiff-cli"
CONF = ROOT / "config" / "GF7E01"

SHT_NULL = 0
SHT_PROGBITS = 1
SHT_SYMTAB = 2
SHT_STRTAB = 3
SHT_RELA = 4
SHT_NOBITS = 8
STB_GLOBAL = 1
STT_NOTYPE = 0
SHN_UNDEF = 0

# MWCC .comment layout, as read by objdiff-core/src/obj/comment.rs and
# objdiff-core/src/obj/read.rs::parse_mw_comment_syms.
COMMENT_MAGIC = b"CodeWarrior"
COMMENT_VERSIONS = (8, 10, 11, 13, 14, 15)
COMMENT_HEADER_SIZE = 0x2C
COMMENT_SYM_SIZE = 8
COMMENT_VIS_FLAGS = (0x0, 0xD, 0xE)
COMMENT_ACTIVE_FLAGS = (0x0, 0x8, 0x10, 0x20)


def _cstr(blob: bytes, off: int) -> str:
    end = blob.find(b"\0", off)
    return blob[off:end if end >= 0 else len(blob)].decode("latin-1")


class ElfError(Exception):
    pass


class Elf32:
    """Minimal ELF32 reader (and RELA/symbol/comment rewriter) for MWCC objects."""

    def __init__(self, data: bytes):
        if data[:4] != b"\x7fELF":
            raise ElfError("not an ELF object")
        if data[4] != 1:
            raise ElfError("not a 32-bit ELF object")
        self.data = data
        self.e = "<" if data[5] == 1 else ">"
        self.e_shoff, = struct.unpack_from(self.e + "I", data, 0x20)
        self.e_shentsize, self.e_shnum, self.e_shstrndx = struct.unpack_from(
            self.e + "HHH", data, 0x2E)
        if not self.e_shnum or not self.e_shentsize:
            raise ElfError("object has no section table")
        if self.e_shentsize != 40:
            raise ElfError(f"unexpected section header size {self.e_shentsize}")
        fields = ("name_off", "type", "flags", "addr", "offset", "size",
                  "link", "info", "align", "entsize")
        self.sections = []
        for i in range(self.e_shnum):
            self.sections.append(dict(zip(fields, struct.unpack_from(
                self.e + "10I", data, self.e_shoff + i * self.e_shentsize))))
        if self.e_shstrndx >= self.e_shnum:
            raise ElfError("e_shstrndx outside the section table")
        shstr = self.sections[self.e_shstrndx]
        blob = data[shstr["offset"]:shstr["offset"] + shstr["size"]]
        for s in self.sections:
            s["name"] = _cstr(blob, s["name_off"])

    def index_of(self, name: str) -> int | None:
        for i, s in enumerate(self.sections):
            if s["name"] == name:
                return i
        return None

    def by_name(self, name: str) -> dict | None:
        i = self.index_of(name)
        return self.sections[i] if i is not None else None

    def bytes_of(self, name: str) -> bytes:
        s = self.by_name(name)
        if s is None or s["type"] == SHT_NOBITS:
            return b""
        return self.data[s["offset"]:s["offset"] + s["size"]]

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

    def symtab(self) -> dict | None:
        return self.by_name(".symtab")

    def symbols(self) -> list[dict]:
        sym = self.symtab()
        if sym is None:
            raise ElfError("no .symtab")
        strtab = self.sections[sym["link"]]
        names = self.data[strtab["offset"]:strtab["offset"] + strtab["size"]]
        out = []
        for i in range(sym["size"] // 16):
            name, value, size, info, other, shndx = struct.unpack_from(
                self.e + "IIIBBH", self.data, sym["offset"] + i * 16)
            out.append({"index": i, "name": _cstr(names, name), "value": value,
                        "size": size, "info": info, "shndx": shndx})
        return out

    # -- MWCC .comment -------------------------------------------------------
    def comment_records(self) -> list[bytes] | None:
        """The 8-byte per-symbol records, or None if the section is absent or
        is not the CodeWarrior comment objdiff knows how to read."""
        sec = self.by_name(".comment")
        if sec is None or not sec["size"]:
            return None
        blob = self.bytes_of(".comment")
        if len(blob) < COMMENT_HEADER_SIZE + COMMENT_SYM_SIZE:
            return None
        if blob[:len(COMMENT_MAGIC)] != COMMENT_MAGIC:
            return None
        if blob[11] not in COMMENT_VERSIONS or blob[20] != COMMENT_HEADER_SIZE:
            return None
        body = blob[COMMENT_HEADER_SIZE:]
        return [body[i:i + COMMENT_SYM_SIZE]
                for i in range(0, len(body) - COMMENT_SYM_SIZE + 1, COMMENT_SYM_SIZE)]

    def audit(self) -> list[str]:
        """Structural checks a reader (object-rs, readelf) makes. Empty = sane."""
        errs: list[str] = []
        n = len(self.data)
        if self.e_shoff + self.e_shnum * self.e_shentsize > n:
            errs.append("section header table runs past end of file")
            return errs
        if self.e_shoff % 4:
            errs.append(f"section header table at {self.e_shoff:#x} is not 4-byte "
                        f"aligned (dtk rejects that)")
        for i, s in enumerate(self.sections):
            if s["type"] == SHT_NOBITS:
                continue
            if s["offset"] + s["size"] > n:
                errs.append(f"section {i} {s['name']!r} runs past end of file")
            elif s["size"] and s["offset"] < self.e_shoff < s["offset"] + s["size"]:
                errs.append(f"section {i} {s['name']!r} overlaps the section table")
        shstr = self.sections[self.e_shstrndx]
        if shstr["type"] != SHT_STRTAB:
            errs.append(".shstrtab is not a string table")
        elif not errs:
            blob = self.data[shstr["offset"]:shstr["offset"] + shstr["size"]]
            for s in self.sections:
                if s["name_off"] and s["name_off"] >= len(blob):
                    errs.append("section name offset outside .shstrtab")
                    break
        sym = self.symtab()
        nsyms = 0
        if sym is not None:
            nsyms = sym["size"] // 16
            if sym["size"] % 16:
                errs.append(".symtab size is not a multiple of 16")
            if sym["link"] >= self.e_shnum or \
                    self.sections[sym["link"]]["type"] != SHT_STRTAB:
                errs.append(".symtab does not link a string table")
            else:
                strtab = self.sections[sym["link"]]
                nstr = strtab["size"]
                for k in range(nsyms):
                    name, = struct.unpack_from(self.e + "I", self.data,
                                               sym["offset"] + k * 16)
                    if name and name >= nstr:
                        errs.append(f"symbol {k} name offset outside .strtab")
                        break
        for sec in self.rela_sections():
            if sec["size"] % 12:
                errs.append(f"{sec['name']}: size is not a multiple of 12")
            if sec["info"] >= self.e_shnum:
                errs.append(f"{sec['name']}: sh_info outside the section table")
                continue
            for i in range(sec["size"] // 12):
                _, info, _ = struct.unpack_from(self.e + "IIi", self.data,
                                                sec["offset"] + i * 12)
                if sym is not None and (info >> 8) >= nsyms:
                    errs.append(f"{sec['name']}: entry {i} references symbol "
                                f"{(info >> 8)} of {nsyms}")
                    break
        # objdiff requires one 8-byte comment record per symbol; a short array
        # makes the object unloadable even though ELF tooling accepts it.
        recs = self.comment_records()
        if recs is not None and sym is not None:
            if len(recs) != nsyms:
                # DEFECT (lane w2_laneB, main:auto_fn_8007FE88_text): the message named the
                # mismatch but not the fix, so the same unit was resubmitted every wave and the
                # adopter refused identically each time. .comment is retail's, so the difference
                # is on the SYMBOL side: the candidate defines extra symbols that retail's object
                # does not. Adopting retail's .comment over them is the wrong repair - the extra
                # symbols have to go.
                errs.append(f".comment has {len(recs)} symbol records for "
                            f"{nsyms} symbols (objdiff reads one per symbol): retail's .comment "
                            f"is authoritative, so "
                            + (f"the candidate defines {nsyms - len(recs)} extra symbol(s) that "
                               f"retail's object does not - remove them (usually section/label "
                               f"symbols the source never defines)"
                               if nsyms > len(recs) else
                               f"the candidate is missing {len(recs) - nsyms} symbol(s) retail "
                               f"defines - the source must define them")
                            + " instead of copying retail's .comment over a different symtab")
            for k, rec in enumerate(recs):
                if len(rec) != COMMENT_SYM_SIZE:
                    break
                vis = rec[4]
                active = rec[5]
                pad, = struct.unpack_from(self.e + "H", rec, 6)
                if pad:
                    errs.append(f".comment record {k} has non-zero padding")
                    break
                if vis not in COMMENT_VIS_FLAGS:
                    errs.append(f".comment record {k} has unknown vis_flags {vis:#x}")
                    break
                if active not in COMMENT_ACTIVE_FLAGS:
                    errs.append(f".comment record {k} has unknown active_flags "
                                f"{active:#x}")
                    break
        return errs

    # -- rewrite -------------------------------------------------------------
    def rewrite(self, patches: dict[int, dict[int, bytes]],
                add_syms: list[tuple[str, bytes]]) -> bytes:
        """Return new file bytes.

        patches: {rela section index: {entry index: 12 packed bytes}}
        add_syms: [(name, 8-byte .comment record)] appended to .symtab and
                  .comment in that order (each new symbol is one global UNDEF).
        """
        symtab_i = self.index_of(".symtab")
        symtab = self.symtab()
        if symtab is None or symtab_i is None:
            raise ElfError("no .symtab")
        strtab_i = symtab["link"]
        strtab = self.sections[strtab_i]
        comment_i = self.index_of(".comment")
        comment = self.sections[comment_i] if comment_i is not None else None
        has_comment = self.comment_records() is not None if comment else False
        if add_syms and comment is not None and not has_comment:
            raise ElfError(".comment is not a CodeWarrior comment; cannot keep "
                           "the per-symbol array consistent")

        add_str = b""
        add_symblob = b""
        for name, _rec in add_syms:
            add_str += name.encode() + b"\0"
            add_symblob += struct.pack(self.e + "IIIBBH",
                                       strtab["size"] + len(add_str) - len(name) - 1,
                                       0, 0, (STB_GLOBAL << 4) | STT_NOTYPE, 0,
                                       SHN_UNDEF)
        add_comment = b"".join(rec for _n, rec in add_syms)

        splices: list[tuple[int, int, bytes]] = []
        for i, sec in enumerate(self.sections):
            if sec["type"] != SHT_RELA or i not in patches:
                continue
            blob = bytearray(self.data[sec["offset"]:sec["offset"] + sec["size"]])
            for entry, packed in patches[i].items():
                blob[entry * 12:entry * 12 + 12] = packed
            splices.append((sec["offset"], sec["offset"] + sec["size"], bytes(blob)))
        if add_symblob:
            p = symtab["offset"] + symtab["size"]
            splices.append((p, p, add_symblob))
            p = strtab["offset"] + strtab["size"]
            splices.append((p, p, add_str))
            if has_comment:
                p = comment["offset"] + comment["size"]
                splices.append((p, p, add_comment))
        splices.sort()
        # Insertion points must be ordered, disjoint and before the section table.
        pos = 0
        for start, end, _blob in splices:
            if start < pos:
                raise ElfError("internal: overlapping rewrite regions")
            if start > self.e_shoff:
                raise ElfError("internal: rewrite region after the section table")
            pos = end

        def shift(x: int) -> int:
            delta = 0
            for start, end, blob in splices:
                if end <= x:
                    delta += len(blob) - (end - start)
            return x + delta

        body = bytearray()
        pos = 0
        for start, end, blob in splices:
            body += self.data[pos:start]
            body += blob
            pos = end
        body += self.data[pos:self.e_shoff]
        # The section-header table has to keep the alignment the compiler gave it: dtk's
        # parser rejects a table that is not naturally aligned ("Invalid ELF section header
        # offset/size/alignment") while readelf and objdiff tolerate a misaligned one. The
        # growth of .symtab/.strtab/.comment is arbitrary, so pad the gap in front of the
        # table. Nothing references those bytes: every section ends before them.
        align = next((a for a in (16, 8, 4) if self.e_shoff % a == 0), 1)
        body += b"\0" * ((-len(body)) % align)

        grown = {symtab_i: symtab["size"] + len(add_symblob),
                 strtab_i: strtab["size"] + len(add_str)}
        if has_comment and comment_i is not None:
            grown[comment_i] = comment["size"] + len(add_comment)

        table = bytearray()
        for i, sec in enumerate(self.sections):
            fields = [sec["name_off"], sec["type"], sec["flags"], sec["addr"],
                      sec["offset"], sec["size"], sec["link"], sec["info"],
                      sec["align"], sec["entsize"]]
            if sec["type"] != SHT_NOBITS and sec["offset"]:
                fields[4] = shift(sec["offset"])
            if i in grown:
                fields[5] = grown[i]
            table += struct.pack(self.e + "10I", *fields)

        out = bytes(body) + bytes(table)
        return out[:0x20] + struct.pack(self.e + "I", len(body)) + out[0x24:]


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


def validate(new: Path, before: bytes, retail: Path) -> list[str]:
    """Everything a consumer of this object relies on. Empty list = usable."""
    errs: list[str] = []
    try:
        elf = Elf32(new.read_bytes())
    except (ElfError, struct.error) as exc:
        return [f"rewritten object does not parse as ELF: {exc}"]
    errs += elf.audit()
    if errs:
        return errs
    try:
        old = Elf32(before)
        if elf.bytes_of(".text") != old.bytes_of(".text"):
            errs.append(".text bytes changed (a rewrite may only move names)")
        want = M.relocations(retail)
        got = M.relocations(new)
        if got != want:
            for sec in sorted(set(want) | set(got)):
                for line in sorted(set(want.get(sec, [])) - set(got.get(sec, [])))[:2]:
                    errs.append(f"{sec}: retail {line} not reproduced")
                for line in sorted(set(got.get(sec, [])) - set(want.get(sec, [])))[:2]:
                    errs.append(f"{sec}: still {line}")
    except (ElfError, struct.error) as exc:
        errs.append(f"validation failed: {exc}")
    readelf = BIN / "powerpc-eabi-readelf"
    if readelf.is_file():
        cp = subprocess.run([str(readelf), "-h", "-S", "-r", "-s", str(new)],
                            capture_output=True)
        if cp.returncode:
            errs.append("readelf rejects the rewritten object: "
                        + cp.stderr.decode(errors="replace").strip()[:200])
    if OBJDIFF.is_file():
        # The report step loads every object with objdiff; if objdiff cannot load
        # it, `ninja` exits 1 at report.json even when the image is correct.
        cp = subprocess.run([str(OBJDIFF), "diff", "-1", str(new), "-2", str(new),
                             "--format", "json", "-o", "/dev/null"],
                            capture_output=True)
        if cp.returncode:
            errs.append("objdiff cannot load the rewritten object: "
                        + (cp.stdout + cp.stderr).decode(errors="replace").strip()[:200])
    dtk = ROOT / "build" / "tools" / "bin" / "dtk"
    if dtk.is_file():
        # dtk parses ELF with the same `object` crate but is stricter about the section
        # header table's alignment; it is also what splits the image, so an object it
        # rejects is not one the build may carry.
        cp = subprocess.run([str(dtk), "elf", "info", str(new)], capture_output=True)
        if cp.returncode:
            errs.append("dtk cannot load the rewritten object: "
                        + (cp.stdout + cp.stderr).decode(errors="replace").strip()[-200:])
    return errs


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
    before = cand.read_bytes()
    try:
        celf = Elf32(before)
        relf = Elf32(retail.read_bytes())
        csyms, rsyms = celf.symbols(), relf.symbols()
    except (ElfError, struct.error) as exc:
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

    # Each appended symbol needs its .comment record or objdiff cannot load the
    # object. Retail already carries one for the symbol; copy it when present.
    retail_records = None
    try:
        retail_records = relf.comment_records()
    except ElfError:
        retail_records = None
    retail_by_name: dict[str, bytes] = {}
    if retail_records is not None:
        for s in rsyms:
            if s["name"] and s["index"] < len(retail_records):
                retail_by_name.setdefault(s["name"], retail_records[s["index"]])
    add_syms = [(name, retail_by_name.get(name, b"\0" * COMMENT_SYM_SIZE))
                for name in add_names]

    base = len(csyms)
    for n, name in enumerate(add_names):
        index[name] = base + n
    rela_index = {sec["name"]: i for i, sec in enumerate(celf.sections)
                  if sec["type"] == SHT_RELA}
    text_rela = rela_index.get(".rela.text")
    if text_rela is None:
        print(f"reloc_offset_alias: {cand.name}: no .rela.text section", file=sys.stderr)
        return 0
    patches: dict[int, dict[int, bytes]] = {text_rela: {}}
    for a, b in plans:
        packed = struct.pack(celf.e + "IIi", a["offset"],
                             (index[b["sym"]] << 8) | a["type"], b["addend"])
        patches[text_rela][a["index"]] = packed

    try:
        new = celf.rewrite(patches, add_syms)
    except (ElfError, struct.error) as exc:
        print(f"reloc_offset_alias: {cand.name}: rewrite failed: {exc}", file=sys.stderr)
        return 1

    made = ", ".join(f"{a['sym']}{signed(a['addend']):+d}->{b['sym']}"
                     f"{signed(b['addend']):+d}" for a, b in plans)
    fd, tmp_name = tempfile.mkstemp(dir=str(cand.parent), prefix=".relocalias.")
    tmp = Path(tmp_name)
    try:
        with os.fdopen(fd, "wb") as fh:
            fh.write(new)
        os.chmod(tmp, cand.stat().st_mode & 0o7777)
        errs = validate(tmp, before, retail)
        if errs:
            print(f"reloc_offset_alias: {cand.name}: refused, original object left "
                  f"in place ({'; '.join(errs[:3])})", file=sys.stderr)
            return 1
        if dry_run:
            print(f"reloc_offset_alias: {cand.name}: would retarget {len(plans)} "
                  f"relocation(s) ({made})", file=sys.stderr)
            return 0
        os.replace(tmp, cand)
    except OSError as exc:
        print(f"reloc_offset_alias: {cand.name}: could not replace object: {exc}",
              file=sys.stderr)
        # Never leave a half-written candidate behind.
        try:
            cand.write_bytes(before)
        except OSError:
            pass
        return 1
    finally:
        if tmp.is_file():
            tmp.unlink()
    print(f"reloc_offset_alias: {cand.name}: {len(plans)} relocation(s) retargeted "
          f"({made})", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
