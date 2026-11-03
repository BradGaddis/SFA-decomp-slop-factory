#!/usr/bin/env python3
"""Name a relocation after the object that sits at the address it already targets.

THE CASE
--------
MWCC lowers a reference to offset 0 of a section to a *section-relative* symbol of its
own making (`...data.0`, `...bss.0`, a LOCAL NOTYPE at value 0, size 0) instead of the
C name, even when the C name is a global object declared at that offset.  Retail's split
object carries the named symbol in the same slot:

    ours   00000000 R_PPC_ADDR32  ...data.0 + 0
    retail 00000000 R_PPC_ADDR32  lbl_80269FC0 + 0

Both resolve to the same address - the linked image is already correct - but the unit is
dropped by the relocation comparison, exactly as it is for a compiler-local `@N` jump
table (local_sym_alias.py) or a compiler pool entry (pool_sym.py).  The difference here is
that the *name* cannot be recovered by renaming the local: the object it names must stay a
distinct GLOBAL symbol because other units reference it.

WHAT IT DOES
------------
For every relocation section, pair the candidate and retail streams positionally (the
bytes already agree, so slot k is the same access).  Where the target names differ, the
slot is retargeted to the candidate's own symbol that has retail's name and the same
(section, value) as the *current* target.  Only the symbol index in `r_info` is written;
no byte of code or data moves.

HARD GATES (a wrong retarget links silently, so each one is fatal)
  * every PROGBITS section of the candidate is byte-equal to retail's;
  * the relocation streams agree on offset, type and addend slot by slot;
  * retail's target is defined inside retail (a name, not an import);
  * the candidate defines retail's name at the same section and value the slot already
    targets, so the address is unchanged;
  * the current target is a compiler-local name (`...<sec>.<n>`, `.L*`, `@*`) or a
    section symbol - never a real user name being overwritten.

    python3 tools/sym_at_offset.py <candidate.o> <retail.o> [--dry-run]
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
SHN_ABS = 0xFFF1


def _localish(name: str) -> bool:
    if name.startswith(("@", ".L")):
        return True
    # mwcc's section-relative dummies: "...data.0", "...bss.0", "...sdata2.3"
    head, _, tail = name.rpartition(".")
    return bool(head) and head.startswith("...") and tail.isdigit()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("candidate")
    ap.add_argument("retail")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv)
    cand_path, retail_path = Path(a.candidate), Path(a.retail)
    cand, retail = P.Elf(cand_path), P.Elf(retail_path)

    for sec in cand.sections:
        if sec.type != P.SHT_PROGBITS or not sec.flags & 0x2:  # SHF_ALLOC only
            continue
        other = next((s for s in retail.sections if s.name == sec.name), None)
        if other is None:
            if sec.data:
                sys.exit(f"sym_at_offset: {cand_path.name}: owns {sec.name}, retail does not")
            continue
        if bytes(other.data) != bytes(sec.data):
            sys.exit(f"sym_at_offset: {cand_path.name}: {sec.name} differs from retail")

    c_syms = cand.symbols()
    r_syms = retail.symbols()
    c_str = cand.sections[cand.sections[cand.symtab_index()].link].data
    r_str = retail.sections[retail.sections[retail.symtab_index()].link].data

    def cname(i):
        return cand.sym_name(c_syms[i], c_str)

    def rname(i):
        return retail.sym_name(r_syms[i], r_str)

    by_name = {}
    for i, s in enumerate(c_syms):
        if s["shndx"] in (SHN_UNDEF, SHN_ABS):
            continue
        if not (s["info"] & 0x0F) in (0, 1, 5):  # NOTYPE / OBJECT / SECTION-ish
            continue
        by_name.setdefault(cname(i), []).append(i)

    changed = 0
    for rsec in cand.sections:
        if rsec.type != P.SHT_RELA:
            continue
        target_name = cand.sections[rsec.info].name
        rsec_r = next((s for s in retail.sections
                       if s.type == P.SHT_RELA and s.info < len(retail.sections)
                       and retail.sections[s.info].name == target_name), None)
        if rsec_r is None:
            continue
        n = rsec.size // 12
        if rsec_r.size // 12 != n:
            sys.exit(f"sym_at_offset: {cand_path.name}: {target_name} reloc count differs")
        for k in range(n):
            co, ci, ca = struct.unpack(">IIi", rsec.data[k * 12:k * 12 + 12])
            ro, ri, ra = struct.unpack(">IIi", rsec_r.data[k * 12:k * 12 + 12])
            if (co, ci & 0xFF, ca) != (ro, ri & 0xFF, ra):
                sys.exit(f"sym_at_offset: {cand_path.name}: {target_name} slot {k} "
                         f"does not pair with retail")
            cs, rs = c_syms[ci >> 8], r_syms[ri >> 8]
            have, want = cname(ci >> 8), rname(ri >> 8)
            if have == want:
                continue
            if not _localish(have):
                sys.exit(f"sym_at_offset: {cand_path.name}: slot {co:06X} names {have}, "
                         f"retail names {want} - not a section-relative placeholder")
            if rs["shndx"] in (SHN_UNDEF, SHN_ABS):
                sys.exit(f"sym_at_offset: {cand_path.name}: retail's {want} is not defined")
            hit = None
            for i in by_name.get(want, []):
                if c_syms[i]["shndx"] == cs["shndx"] and c_syms[i]["value"] == cs["value"]:
                    hit = i
                    break
            if hit is None:
                sys.exit(f"sym_at_offset: {cand_path.name}: no local definition of {want} "
                         f"at section {cs['shndx']} value {cs['value']:#x}")
            if not a.dry_run:
                struct.pack_into(">I", rsec.data, k * 12 + 4, (hit << 8) | (ci & 0xFF))
            changed += 1
            print(f"sym_at_offset: {co:06X} {have} -> {want}")

    if changed and not a.dry_run:
        # only relocation bytes changed: patch them into the file at their section offsets
        raw = bytearray(cand_path.read_bytes())
        for rsec in cand.sections:
            if rsec.type == P.SHT_RELA:
                raw[rsec.offset:rsec.offset + rsec.size] = bytes(rsec.data)
        cand_path.write_bytes(bytes(raw))
    print(f"sym_at_offset: {cand_path.name}: {changed} relocation(s) renamed")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
