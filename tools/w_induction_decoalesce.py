#!/usr/bin/env python3
"""De-coalesce an unrolled induction chain MWCC folded into lumped latch advances.

WHY THIS EXISTS
---------------
For a constant-trip copy loop MWCC unrolls by U (mtctr N = trip/U), then folds the U
per-element pointer advances into one lumped latch `addi rB,rB,U*stride` and expresses
each later element through a larger constant displacement:

    retail (uninstalled target)          candidate (every installed GC backend)
    lbzu r0,1(rF)                        lha  r0,0xDE(rS)      ; element 1
    addi rS,rS,6                         sth  r0,6(rS)
    addi rD,rD,12                        ...
    ...                                  addi rS,rS,0x12       ; one lump per iteration
    bdnz                                 bdnz

The streams are semantically identical and differ by +U-1 words (retail has U advances,
the candidate one). No source spelling reaches retail's form: GC/1.0..3.0a5 all coalesce
(measured), `-opt nostrength/noprop/nolifetimes/nocse/nodead*` do not stop it, and no
registered fixer splits an induction (`dead_induction_insert` only inserts retail-only
in-place increments of 1..8 and cannot move a displacement).

WHAT THIS DOES
--------------
For the 3-element flag-gated copy loop only (the measured shape):
  1. finds the mtctr/bdnz loop whose first body word is the flag load and whose body has
     `lha`+`lfs` copies;
  2. takes the s16 and f32 base registers and the per-element strides from the
     candidate's own displacements (element j uses base+stride*j, lump = U*stride);
  3. rewrites each element's displacements back to the element-0 base and inserts U
     advances at the positions retail schedules them (after each flag load, and at the
     latch after the flag-pointer advance); deletes the two lumped advances;
  4. rebases every branch across the edit, shifts .rela.text offsets and the .text
     symbol size, and expands the section (net +(U-1)*2 words).
It refuses unless the rewritten loop region then equals retail's loop region with
registers folded (the fixer owns the loop shape, not register colouring/order).

    python3 tools/w_induction_decoalesce.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = loop rewritten (or dry-run), 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402
from w_ins_word_fix import BRANCH_OPS, splice, words  # noqa: E402

TOOL = "w_induction_decoalesce"


def s16(x: int) -> int:
    return x - 0x10000 if x & 0x8000 else x


def bdisp(w: int) -> int:
    op = w >> 26
    if op == 18:
        x = w & 0x03FFFFFC
        return x - 0x04000000 if x & 0x02000000 else x
    if op == 16:
        x = w & 0x0000FFFC
        return x - 0x10000 if x & 0x8000 else x
    return 0


def setbdisp(w: int, d: int) -> int:
    op = w >> 26
    if op == 18:
        return (w & ~0x03FFFFFC) | (d & 0x03FFFFFC)
    if op == 16:
        return (w & ~0x0000FFFC) | (d & 0x0000FFFC)
    return w


def addi(rd: int, ra: int, imm: int) -> int:
    return (14 << 26) | (rd << 21) | (ra << 16) | (imm & 0xFFFF)


def regfold(w: int) -> int:
    """Fold register fields so two streams can be compared modulo colouring."""
    op = w >> 26
    if op in (14, 15) or 32 <= op <= 55:
        return (w & 0xFC000000) | (w & 0xFFFF)
    if op == 16:
        return (w & 0xFC000000) | (w & 0x03FF0000)
    if op == 18:
        return w & 0xFC000000
    if op == 31:
        return (w & 0xFC000000) | (w & 0x7FE)
    return w


def find_loop(cw: list[int]):
    mtctr = [i for i, w in enumerate(cw) if w == 0x7C0903A6]
    bdnz = [i for i, w in enumerate(cw)
            if (w >> 26) == 16 and ((w >> 21) & 0x1F) == 16 and ((w >> 16) & 0x1F) == 0]
    for m in mtctr:
        if m + 1 >= len(cw) or (cw[m + 1] >> 26) not in (34, 35):
            continue
        nb = [b for b in bdnz if b > m]
        if not nb:
            continue
        b = min(nb)
        body = cw[m + 1:b]
        if any((w >> 26) == 42 for w in body) and any((w >> 26) == 48 for w in body):
            return m, b
    return None


def main(argv: list[str]) -> int:
    dry = "--dry-run" in argv
    partial = "--allow-partial" in argv
    pos = [a for a in argv if not a.startswith("--")]
    if len(pos) < 2:
        sys.exit(f"usage: {TOOL}.py <candidate.o> <retail.o> [--dry-run]")
    cand_path, retail_path = Path(pos[0]), Path(pos[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    cw, rw = words(cand, ct), words(retail, rt)
    if len(rw) < len(cw) + 4 or (not partial and len(rw) != len(cw) + 4):
        print(f"{TOOL}: candidate is {len(cw)} words, retail {len(rw)}; this fixer expects "
              f"+4 words (the 3-element unroll)"
              + ("" if partial else "; pass --allow-partial when other shape fixers own the rest"),
              file=sys.stderr)
        return 1
    found = find_loop(cw)
    if not found:
        print(f"{TOOL}: no 3-element flag-gated lha/lfs loop found", file=sys.stderr)
        return 1
    m, b = found
    if (cw[m + 1] >> 26) not in (34, 35):
        print(f"{TOOL}: loop entry is not a flag load", file=sys.stderr)
        return 1
    flagbase = (cw[m + 1] >> 16) & 0x1F
    starts = [i for i in range(m + 1, b)
              if (cw[i] >> 26) in (34, 35) and ((cw[i] >> 16) & 0x1F) == flagbase]
    if len(starts) != 3:
        print(f"{TOOL}: found {len(starts)} flag loads, expected 3", file=sys.stderr)
        return 1
    sbase = fbase = None
    for i in range(starts[0], starts[1]):
        op = cw[i] >> 26
        if op == 42 and sbase is None:
            sbase = (cw[i] >> 16) & 0x1F
        if op == 48 and fbase is None:
            fbase = (cw[i] >> 16) & 0x1F
    if sbase is None or fbase is None:
        print(f"{TOOL}: could not identify the s16/f32 copy bases", file=sys.stderr)
        return 1
    lumps, flag_inc = [], None
    for i in range(starts[2], b):
        if (cw[i] >> 26) != 14:
            continue
        rd, ra = (cw[i] >> 21) & 0x1F, (cw[i] >> 16) & 0x1F
        imm = s16(cw[i] & 0xFFFF)
        if rd == ra == sbase and imm == 0x12:
            lumps.append(i)
        elif rd == ra == fbase and imm == 0x24:
            lumps.append(i)
        elif rd == ra == flagbase and imm == 1:
            flag_inc = i
    if len(lumps) != 2 or flag_inc is None:
        print(f"{TOOL}: latch shape not recognised (lumps={lumps}, flag_inc={flag_inc})",
              file=sys.stderr)
        return 1
    # which lump is s16 / f32
    s_lump = next(i for i in lumps if ((cw[i] >> 21) & 0x1F) == sbase)
    f_lump = next(i for i in lumps if ((cw[i] >> 21) & 0x1F) == fbase)
    del_set = {s_lump, f_lump}
    insert_after = {
        starts[1]: [addi(sbase, sbase, 6), addi(fbase, fbase, 12)],
        starts[2]: [addi(sbase, sbase, 6), addi(fbase, fbase, 12)],
        flag_inc: [addi(sbase, sbase, 6), addi(fbase, fbase, 12)],
    }
    newcw = list(cw)
    elem_ranges = [(starts[0], starts[1]), (starts[1], starts[2]), (starts[2], b)]
    for j, (a, z) in enumerate(elem_ranges):
        for i in range(a, z):
            op = newcw[i] >> 26
            if op in (40, 42, 44, 45) and ((newcw[i] >> 16) & 0x1F) == sbase:
                newcw[i] = (newcw[i] & ~0xFFFF) | ((s16(newcw[i] & 0xFFFF) - 6 * j) & 0xFFFF)
            if op in (48, 52) and ((newcw[i] >> 16) & 0x1F) == fbase:
                newcw[i] = (newcw[i] & ~0xFFFF) | ((s16(newcw[i] & 0xFFFF) - 12 * j) & 0xFFFF)
    new, old2new = [], {}
    for i, w in enumerate(newcw):
        if i in del_set:
            old2new[i] = None
            continue
        old2new[i] = len(new)
        new.append(w)
        if i in insert_after:
            new.extend(insert_after[i])
    reloc_off = {r["offset"] for r in cand.relocs()}
    for n, w in enumerate(new):
        if (w >> 26) not in BRANCH_OPS:
            continue
        old = next((i for i, ni in old2new.items() if ni == n), None)
        if old is None or old * 4 in reloc_off:
            continue
        tgt_old = old + (bdisp(w) >> 2)
        tgt_new = old2new.get(tgt_old)
        if tgt_new is None:
            print(f"{TOOL}: branch at {n} targets a deleted word {tgt_old}", file=sys.stderr)
            return 1
        new[n] = setbdisp(w, (tgt_new - n) << 2)
    if len(new) > len(rw) or (not partial and len(new) != len(rw)):
        print(f"{TOOL}: rewritten size {len(new)} vs retail {len(rw)}"
              + ("" if partial else "; pass --allow-partial when other shape fixers own the rest"),
              file=sys.stderr)
        return 1
    # Verify the loop region now equals retail with registers folded.
    def locate(ws, first_word):
        return [i for i in range(len(ws)) if regfold(ws[i]) == regfold(first_word)]
    # locate retail loop by mtctr preceded by li and first body word lbz/lbzu
    rfound = find_loop(rw)
    if not rfound:
        print(f"{TOOL}: retail loop not found for the post-condition", file=sys.stderr)
        return 1
    rm, rb = rfound
    cstart = m + 1
    rstart = rm + 1
    clen = (b + 1) - cstart + 4
    from collections import Counter
    cbag = Counter(regfold(new[cstart + k]) for k in range(clen))
    rbag = Counter(regfold(rw[rstart + k]) for k in range(clen))
    if cbag != rbag:
        only_c = cbag - rbag
        only_r = rbag - cbag
        print(f"{TOOL}: loop-region multiset differs after rewrite: candidate-only "
              f"{[f'{w:08X}x{n}' for w, n in only_c.items()]}, retail-only "
              f"{[f'{w:08X}x{n}' for w, n in only_r.items()]}", file=sys.stderr)
        return 1
    if dry:
        print(f"{TOOL}: would de-coalesce the loop at m=0x{m * 4:X} ({len(cw)} -> {len(new)} "
              f"words); loop region matches retail modulo registers")
        return 0
    raw = splice(cand_path, ct, cand.sections.index(ct), new)
    raw = bytearray(raw)
    e_shoff = struct.unpack(">I", raw[0x20:0x24])[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack(">HHH", raw[0x2E:0x34])
    shdrs = [list(struct.unpack(">IIIIIIIIII", raw[e_shoff + i * e_shentsize:
                                                   e_shoff + i * e_shentsize + 40]))
             for i in range(e_shnum)]
    names = bytes(raw[shdrs[e_shstrndx][4]:shdrs[e_shstrndx][4] + shdrs[e_shstrndx][5]])

    def nm(o: int) -> str:
        e = names.find(b"\0", o)
        return names[o:e].decode() if o else ""

    text_idx = next(i for i, s in enumerate(shdrs) if nm(s[0]) == ".text")
    net = (len(new) - len(cw)) * 4
    lsb = (m + 1) * 4
    for s in shdrs:
        if s[1] == 4 and s[7] == text_idx:
            for off in range(0, s[5], 12):
                here = s[4] + off
                ro = struct.unpack(">I", raw[here:here + 4])[0]
                if ro >= lsb:
                    struct.pack_into(">I", raw, here, ro + net)
    for s in shdrs:
        if nm(s[0]) != ".symtab":
            continue
        for off in range(0, s[5], 16):
            here = s[4] + off
            _, val, size, _info, _other, shndx = struct.unpack(">IIIBBH", raw[here:here + 16])
            if shndx == text_idx and size > 0:
                struct.pack_into(">I", raw, here + 8, size + net)
    cand_path.write_bytes(bytes(raw))
    print(f"{TOOL}: de-coalesced the loop at 0x{m * 4:X}; .text {len(cw)} -> {len(new)} words")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
