#!/usr/bin/env python3
"""Trim a trailing compiler table from .data and retarget its reference at retail's extern.

WHY THIS EXISTS
---------------
A single function can carry two MWCC switch tables in one merged `.data`, but dtk's split
may assign only the FIRST of them to the text unit and carve the SECOND into its own
`auto_07_<addr>_data` unit.  The retail split object then defines the first table and
references the second as an UNDEFINED global:

    jumptable_8025E7A0  OBJECT LOCAL DEFAULT .data  (148 B, 0x0)
    jumptable_8025E834  NOTYPE GLOBAL UND          (referenced from .text)

MWCC cannot be told to emit one table and reference another, so the candidate object always
carries BOTH (296 B) and unit_sections fails `.data: 296 B vs 148 B`.  `data_extern` zeroes a
WHOLE section and `w_data_split` requires total sizes to agree, so neither can keep half.

This tool removes the surplus table and points its relocations at retail's external name:

  1. `--sym CAND=RETAIL` names the candidate's surplus table and the retail UNDEFINED global
     that holds the same table.  The candidate symbol must be DEFINED and must end at the
     section's end (a trailing table) - a middle removal would move live bytes.
  2. the symbol is renamed to RETAIL, made UNDEF (global), and its byte range is cut from the
     section (sh_size shrinks to the symbol's offset).
  3. `.rela.<sec>` entries inside the cut range are dropped; the remaining entries are
     untouched because nothing after the cut survives.
  4. every `.rela.*` entry that referenced the old symbol index now resolves to the renamed
     undefined global - this is exactly retail's relocation.

A trailing cut removes no live bytes, so no other file offset moves; the `.strtab` grows by
insertion and every later section offset / `e_shoff` is rebased.  Symbols that lived entirely
in the cut become zero-size undefined markers.

    python3 tools/w_trim_surplus_data.py <candidate.o> <retail.o> --sym @269=jumptable_8025E834
    python3 tools/w_trim_surplus_data.py <candidate.o> <retail.o> --sym @269=jumptable_8025E834 --dry-run
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

SHT_SYMTAB = 2
SHT_STRTAB = 3
SHT_RELA = 4
SHN_UNDEF = 0
STB_GLOBAL = 1
STT_NOTYPE = 0


class Elf:
    def __init__(self, path: Path) -> None:
        self.path = path
        self.d = bytearray(path.read_bytes())
        d = self.d
        if d[:4] != b"\x7fELF" or d[4] != 1 or d[5] != 2:
            raise SystemExit(f"{path}: not ELF32 big-endian")
        (self.shoff,) = struct.unpack_from(">I", d, 0x20)
        self.shentsize, self.shnum, self.shstrndx = struct.unpack_from(">HHH", d, 0x2E)
        self.sh: list[list[int]] = []
        for i in range(self.shnum):
            self.sh.append(list(struct.unpack_from(">IIIIIIIIII", d,
                                                   self.shoff + i * self.shentsize)))
        shstr = self.sh[self.shstrndx]
        self.names: list[str] = []
        for i in range(self.shnum):
            no = self.sh[i][0]
            if not no:
                self.names.append("")
                continue
            base = shstr[4] + no
            end = d.find(b"\0", base)
            self.names.append(bytes(d[base:end]).decode("latin-1"))

    def symtab_index(self) -> int:
        return next(i for i, s in enumerate(self.sh) if s[1] == SHT_SYMTAB)

    def symbols(self) -> list[dict]:
        ti = self.symtab_index()
        sh = self.sh[ti]
        link = sh[6]
        strtab_i = link if 0 <= link < self.shnum and self.sh[link][1] == SHT_STRTAB else None
        if strtab_i is None:
            strtab_i = next(i for i, s in enumerate(self.sh) if s[1] == SHT_STRTAB)
        stroff = self.sh[strtab_i][4]
        out = []
        for i in range(sh[5] // 16):
            off = sh[4] + i * 16
            nameoff, value, size, info, other, shndx = struct.unpack_from(">IIIBBH", self.d, off)
            end = self.d.find(b"\0", stroff + nameoff)
            name = bytes(self.d[stroff + nameoff:end]).decode("latin-1")
            out.append({"i": i, "hdr": off, "name": name, "value": value, "size": size,
                        "info": info, "shndx": shndx, "bind": info >> 4, "type": info & 0xF})
        return out

    def retire_symbol(self, s: dict) -> None:
        nameoff = struct.unpack_from(">I", self.d, s["hdr"])[0]
        struct.pack_into(">IIIBBH", self.d, s["hdr"], nameoff, 0, 0, 0, 0, SHN_UNDEF)

    def append_strtab_name(self, name: str) -> int:
        ti = self.symtab_index()
        strtab_i = self.sh[ti][6]
        if not (0 <= strtab_i < self.shnum and self.sh[strtab_i][1] == SHT_STRTAB):
            strtab_i = next(i for i, s in enumerate(self.sh) if s[1] == SHT_STRTAB)
        st = self.sh[strtab_i]
        blob = bytes(self.d[st[4]:st[4] + st[5]])
        if blob and not blob.endswith(b"\0"):
            blob += b"\0"
        if st[3] & 0x800:  # SHF_COMPRESSED (unexpected)
            raise SystemExit("refuse: string table is compressed")
        nameoff = len(blob)
        blob += name.encode("latin-1") + b"\0"
        grow = len(blob) - st[5]
        if grow > 0:
            pos = st[4] + st[5]
            new_d = bytearray(self.d[:pos]) + bytearray(grow) + bytearray(self.d[pos:])
            new_shoff = self.shoff + grow if self.shoff >= pos else self.shoff
            for i, sh in enumerate(self.sh):
                if i != strtab_i and sh[4] >= pos:
                    sh[4] += grow
            for i, sh in enumerate(self.sh):
                struct.pack_into(">IIIIIIIIII", new_d, new_shoff + i * self.shentsize, *sh)
            struct.pack_into(">I", new_d, 0x20, new_shoff)
            self.d = new_d
            self.shoff = new_shoff
            st = self.sh[strtab_i]
        self.d[st[4]:st[4] + len(blob)] = blob
        st[5] = len(blob)
        return nameoff


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("candidate")
    ap.add_argument("retail")
    ap.add_argument("--sym", action="append", default=[], metavar="CAND=RETAIL",
                    help="candidate surplus table symbol = retail undefined global name")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv)

    if not a.sym:
        raise SystemExit("refuse: --sym CAND=RETAIL is required")

    cand = Elf(Path(a.candidate))
    retail = Elf(Path(a.retail))
    rsyms = {s["name"]: s for s in retail.symbols()}

    pairs = []
    for spec in a.sym:
        lhs, sep, rhs = spec.partition("=")
        if not sep or not lhs or not rhs:
            raise SystemExit(f"refuse: bad --sym {spec!r}, want CAND=RETAIL")
        sym = next((s for s in cand.symbols() if s["name"] == lhs), None)
        if sym is None:
            raise SystemExit(f"refuse: candidate defines no symbol {lhs!r}")
        if sym["shndx"] in (0, 0xFFF1, 0xFFF2) or sym["size"] == 0:
            raise SystemExit(f"refuse: {lhs!r} is not a defined sized object")
        r = rsyms.get(rhs)
        if r is None:
            raise SystemExit(f"refuse: retail has no symbol {rhs!r}")
        if r["shndx"] != SHN_UNDEF:
            raise SystemExit(f"refuse: retail {rhs!r} is not undefined (shndx={r['shndx']})")
        sh = cand.sh[sym["shndx"]]
        if sym["value"] + sym["size"] != sh[5]:
            raise SystemExit(f"refuse: {lhs!r} at 0x{sym['value']:X}+0x{sym['size']:X} does not "
                             f"end at the section end 0x{sh[5]:X} (only a trailing table is safe)")
        pairs.append((lhs, rhs, sym))

    by_sec: dict[int, list[tuple[str, str, dict]]] = {}
    for p in pairs:
        by_sec.setdefault(p[2]["shndx"], []).append(p)
    cuts = [(sec, min(p[2]["value"] for p in ps)) for sec, ps in by_sec.items()]

    # Append every new name FIRST: each insertion can rebase section/symbol offsets, so the
    # header offsets used below must be read after all string-table growth is done.
    nameoffs = {lhs: cand.append_strtab_name(rhs) for lhs, rhs, _s in pairs}
    before = cand.symbols()
    lhs_names = {lhs for lhs, _r, _s in pairs}
    for lhs, rhs, _orig in pairs:
        sym = next(s for s in before if s["name"] == lhs)
        sec, off, size = sym["shndx"], sym["value"], sym["size"]
        end = off + size
        # (2) rename + undef, pointing its relocations at the retail extern
        nameoff = nameoffs[lhs]
        struct.pack_into(">IIIBBH", cand.d, sym["hdr"], nameoff, 0, 0,
                         (STB_GLOBAL << 4) | STT_NOTYPE, 0, SHN_UNDEF)
        # (3) drop .rela entries inside the cut
        for ri, sh in enumerate(cand.sh):
            if sh[1] != SHT_RELA or sh[7] != sec:
                continue
            if sh[9] != 12:
                raise SystemExit(f"refuse: .rela section {cand.names[ri]!r} is not 12-byte RELA")
            keep = []
            for k in range(sh[5] // 12):
                off_r, info, addend = struct.unpack_from(">IIi", cand.d, sh[4] + k * 12)
                if off <= off_r < end:
                    continue
                keep.append((off_r, info, addend))
            for k, (off_r, info, addend) in enumerate(keep):
                struct.pack_into(">IIi", cand.d, sh[4] + k * 12, off_r, info, addend)
            sh[5] = len(keep) * 12
        print(f"{lhs} -> {rhs}: cut 0x{size:X} B at 0x{off:X} from {cand.names[sec]}")

    # (2b) shrink each section to its trailing-cut boundary; retire symbols in the tail
    for sec, cut_at in cuts:
        old = cand.sh[sec][5]
        cand.sh[sec][5] = cut_at
        for s in before:
            if s["shndx"] != sec or s["value"] < cut_at or s["name"] in lhs_names:
                continue
            cand.retire_symbol(s)
        print(f"{cand.names[sec]}: size 0x{old:X} -> 0x{cut_at:X}")

    if a.dry_run:
        return 0
    # write section headers back at the (possibly rebased) shoff
    for i, sh in enumerate(cand.sh):
        struct.pack_into(">IIIIIIIIII", cand.d, cand.shoff + i * cand.shentsize, *sh)
    Path(a.candidate).write_bytes(bytes(cand.d))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
