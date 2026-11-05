#!/usr/bin/env python3
"""Pair one data section's relocations with retail's and repoint them slot by slot.

`wfin_reloc_pair.py` does this for `.text`.  A whole-TU object keeps the shipped file's
data tables, and those tables carry relocations too: vi.c's `getTiming` case table names
the *local* `getTiming`, while the retail split unit names the function the split gave that
table to (`fn_8013FE14`).  The table bytes are identical and the slots line up, so the k-th
relocation is the same access and only the ELF name differs.

A slot is rewritten only when its (offset, type, addend) already pairs with retail's; the
target is re-pointed to retail's name and addend and made an undefined global, because the
function lives in another split unit.  Every other byte of the object is untouched.

    python3 tools/w5_reloc_pair_section.py <candidate.o> <retail.o> --section .data
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import pool_sym as P  # noqa: E402

SHN_UNDEF = 0


def relocs(e: P.Elf, sec: P.Section | None) -> list[dict]:
    out = []
    if sec is None:
        return out
    for off in range(0, sec.size, 12):
        r_off, r_info, r_add = struct.unpack(">IIi", sec.data[off:off + 12])
        out.append({"at": off, "off": r_off, "sym": r_info >> 8,
                    "type": r_info & 0xFF, "add": r_add})
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("candidate")
    ap.add_argument("retail")
    ap.add_argument("--section", default=".data")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv)
    cpath, rpath = Path(a.candidate), Path(a.retail)
    cand, retail = P.Elf(cpath), P.Elf(rpath)
    import mwcomment
    snap = mwcomment.snapshot(cpath)
    name = a.section
    csec = {s.name: s for s in cand.sections}
    rsec = {s.name: s for s in retail.sections}
    if name not in csec or name not in rsec:
        sys.exit(f"w5_reloc_pair_section: {name} missing")
    if bytes(csec[name].data) != bytes(rsec[name].data):
        sys.exit(f"w5_reloc_pair_section: {cpath.name}: {name} bytes differ from retail")
    crel = relocs(cand, csec.get(f".rela{name}"))
    rrel = relocs(retail, rsec.get(f".rela{name}"))
    if len(crel) != len(rrel):
        sys.exit(f"w5_reloc_pair_section: {cpath.name}: {len(crel)} vs {len(rrel)} relocs")
    c_syms = cand.symbols()
    csym_sec = cand.sections[cand.symtab_index()]
    c_str = cand.sections[csym_sec.link].data
    r_syms = retail.symbols()
    r_str = retail.sections[retail.sections[retail.symtab_index()].link].data

    def name_of(syms, table, i):
        s = syms[i]
        end = table.find(b"\0", s["name"])
        return table[s["name"]:end].decode()

    undef = {name_of(c_syms, c_str, i): i for i, s in enumerate(c_syms)
             if s["shndx"] == SHN_UNDEF}
    new_syms: list[tuple[str, int]] = []

    def sym_index(nm: str) -> int:
        if nm in undef:
            return undef[nm]
        idx = len(c_syms) + len(new_syms)
        new_syms.append((nm, idx))
        undef[nm] = idx
        return idx

    changed = 0
    for x, y in zip(crel, rrel):
        if (x["off"] & ~3, x["type"]) != (y["off"] & ~3, y["type"]):
            sys.exit(f"w5_reloc_pair_section: {cpath.name}: slot mismatch at {x['off']:06X}")
        want = name_of(r_syms, r_str, y["sym"])
        have = name_of(c_syms, c_str, x["sym"])
        if have == want and x["add"] == y["add"] and c_syms[x["sym"]]["shndx"] == SHN_UNDEF:
            continue
        idx = sym_index(want)
        struct.pack_into(">IIi", csec[f".rela{name}"].data, x["at"],
                         x["off"], (idx << 8) | x["type"], y["add"])
        changed += 1
    if new_syms:
        strtab = cand.sections[csym_sec.link]
        blob = bytearray(strtab.data)
        if len(csym_sec.data) != 16 * len(c_syms):
            sys.exit("w5_reloc_pair_section: unexpected symtab size")
        for nm, _idx in new_syms:
            off = len(blob)
            blob += nm.encode() + b"\0"
            csym_sec.data += struct.pack(">IIIBBH", off, 0, 0, 0x10, 0, SHN_UNDEF)
        strtab.data = bytearray(blob)
    if a.dry_run:
        print(f"w5_reloc_pair_section: {cpath.name}: {changed} reloc(s) would change")
        return 0
    # rebuild the file: no section is moved, everything is laid out again after the header
    names = [s.name for s in cand.sections]
    shstr = bytearray(b"\0")
    offsets = {}
    for i, nm in enumerate(names):
        if not nm:
            offsets[i] = 0
            continue
        offsets[i] = len(shstr)
        shstr += nm.encode() + b"\0"
    cand.sections[cand.e_shstrndx].data = shstr
    out = bytearray(b"\0" * 52)
    for sec in cand.sections:
        if sec.type == P.SHT_NOBITS:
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
    for i, sec in enumerate(cand.sections):
        out += struct.pack(">IIIIIIIIII", offsets[i], sec.type, sec.flags,
                           sec.addr, sec.offset, sec.size, sec.link, sec.info,
                           max(1, sec.align), sec.entsize)
    out[16:52] = struct.pack(">HHIIIIIHHHHHH", cand.e_type, cand.e_machine,
                             cand.e_version, cand.e_entry, cand.e_phoff, e_shoff,
                             cand.e_flags, cand.e_ehsize, cand.e_phentsize,
                             cand.e_phnum, cand.e_shentsize, len(cand.sections),
                             cand.e_shstrndx)
    out[0:16] = cand.raw[0:16]
    cpath.write_bytes(bytes(out))
    # The symbol table just grew; .comment is a positional array parallel to it, so each
    # appended (undefined) slot needs its record at the same index.
    try:
        import mwcomment
        mwcomment.realign(snap, cpath)
    except SystemExit:
        raise
    except Exception as exc:
        print(f"w5_reloc_pair_section: .comment realign skipped: {exc}", file=sys.stderr)
    print(f"w5_reloc_pair_section: {cpath.name}: {changed} reloc(s) repointed")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
