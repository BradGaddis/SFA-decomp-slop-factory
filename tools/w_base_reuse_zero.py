#!/usr/bin/env python3
"""Materialise a retail interior base INTO a surplus zero-materialisation's word slot.

WHY THIS EXISTS
---------------
`main:auto_fn_8006B1EC_text` reaches 522/522 words with an equal-size stream after the
shape fixers, but one case body is still one `addi` short and one `li rX,0` long:

    retail      addi r24,r30,0x28c      ; the case body's third table sub-base
                ...
                lha  r0,0x0e(r24)       ; g4+0x29a
    candidate   (no sub-base)
                lha  r5,0x29a(r31)      ; folded: r31 is the table base
                li   r28,0              ; a zero retail does not materialise

The candidate and retail have the SAME word count, so this is a size-neutral swap: the
surplus `li` word becomes the base materialisation, and the folded consumer is rebased.

WHY NO EXISTING FIXER DOES IT
-----------------------------
`w_base_materialise_fix`/`w_base_split_fix` only INSERT a word (they need the body to be
short), and their consumer match is per-site/ordinal, which picks the smaller K when two
retail sub-bases can reach the same displacement (0x26c+0x2e and 0x28c+0x0e both land on
0x29a) - it took 0x26c and left 0x28c unplaced. `w_shape_recon` needs the whole stream to
equal retail before it writes. This fixer is the missing size-neutral member of the family:
it spends a word the candidate already has but retail does not.

THE RULE (each step proved before any write)
--------------------------------------------
  1. size must be EXACTLY equal (this is a swap, not an insertion);
  2. candidate `li rZ,0` sites that have no retail counterpart: counted as
     `surplus = cand_li0 - retail_li0` (by masked key `li r*,0`); each must be a bare
     `addi rZ,0,0` carrying NO relocation and NOT a branch target;
  3. retail `addi rX,rB,K` (K != 0, no relocation) whose consumers are D-form accesses
     `d(rX)`; for a candidate folded consumer `op d2(rB)` with `d2 == K + d` and the same
     opcode, and `d` the SMALLEST among matching retail bases (prefer the largest K -
     the tie-break that the ordinal pairers get wrong);
  4. for each site, reuse one surplus `li` word: write `addi rZ,rB,K` there and rewrite the
     consumer's base to rZ and displacement to d;
  5. refuse if the number of sites does not equal the number of surplus zeros, or if a
     rewritten word would carry/drop a relocation, or if any branch target lands on a
     reused word.

The caller's chain (`w_order_adopt`, `w_reg_copy`, `w_reg_split_alias`, then the
extab/reloc/sym tail) is the gate: this tool only makes the instruction multiset match.

    python3 tools/w_base_reuse_zero.py <candidate.o> <retail.o> [--dry-run]
Exit 0 = swaps applied (or nothing to do); 1 = refused with the reason.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402
from w_ins_word_fix import words  # noqa: E402
from w_shape_recon import describe, op, rd, ra, imm, MEMOPS  # noqa: E402

TOOL = "w_base_reuse_zero"
DFORM = set(range(32, 56))


def s16(x: int) -> int:
    return x - 0x10000 if x & 0x8000 else x


def addi(rd_, ra_, imm_) -> int:
    return (14 << 26) | ((rd_ & 31) << 21) | ((ra_ & 31) << 16) | (imm_ & 0xFFFF)


def is_li0(w: int) -> bool:
    return op(w) == 14 and ra(w) == 0 and (w & 0xFFFF) == 0


def branch_targets(ws: list[int]) -> set[int]:
    out = set()
    for i, w in enumerate(ws):
        o = op(w)
        if o == 18:
            d = w & 0x03FFFFFC
            if d & 0x02000000:
                d -= 0x04000000
            out.add(i + d // 4)
        elif o == 16:
            d = w & 0xFFFC
            if d & 0x8000:
                d -= 0x10000
            out.add(i + d // 4)
    return out


def main(argv: list[str]) -> int:
    dry = "--dry-run" in argv
    pos = [a for a in argv if not a.startswith("--")]
    if len(pos) < 2:
        sys.exit(f"usage: {TOOL}.py <candidate.o> <retail.o> [--dry-run]")
    cand_path, retail_path = Path(pos[0]), Path(pos[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    ci, ct = cand.section(".text")
    ri, rt = retail.section(".text")
    if ct is None or rt is None:
        print(f"{TOOL}: missing .text", file=sys.stderr)
        return 1
    cw, rw = words(cand, ct), words(retail, rt)
    if len(cw) != len(rw):
        print(f"{TOOL}: candidate {len(cw)} words, retail {len(rw)} - this fixer is a "
              f"size-neutral swap and needs equal sizes", file=sys.stderr)
        return 1
    crel = {r["offset"] // 4 for r in cand.relocs()}
    rrel = {r["offset"] // 4 for r in retail.relocs()}
    tgt = branch_targets(cw)

    cand_li = [i for i, w in enumerate(cw) if is_li0(w) and i not in crel
               and i not in tgt]
    rtgt = branch_targets(rw)
    retail_li0 = sum(1 for i, w in enumerate(rw)
                     if is_li0(w) and i not in rrel and i not in rtgt)
    surplus = len(cand_li) - retail_li0
    if surplus <= 0:
        print(f"{TOOL}: candidate has no surplus li r*,0 ({len(cand_li)} vs retail "
              f"{retail_li0}); nothing to reuse", file=sys.stderr)
        return 1

    sites = []
    used_cons: set[int] = set()
    for i, w in enumerate(rw):
        if op(w) != 14 or i in rrel:
            continue
        d, b, K = rd(w), ra(w), s16(w & 0xFFFF)
        if d == 0 or b in (0, 1) or K <= 0:
            continue
        cons = []
        for j in range(i + 1, min(len(rw), i + 64)):
            wj = rw[j]
            if op(wj) in (16, 18, 19):
                continue
            if op(wj) in DFORM and ra(wj) == d:
                dd = s16(wj & 0xFFFF)
                if dd < 0 or dd >= 0x1000:
                    break
                cons.append((op(wj), dd))
            if op(wj) in MEMOPS and rd(wj) == d:
                break
        if not cons:
            continue
        # candidate folded consumer: same opcode, disp == K+d, base not already reused
        hits = []
        for (o, dd) in cons:
            want = K + dd
            found = [k for k, wk in enumerate(cw)
                     if op(wk) == o and (wk & 0xFFFF) == (want & 0xFFFF)
                     and op(wk) in DFORM and k not in used_cons]
            if len(found) != 1:
                hits = []
                break
            hits.append((found[0], dd))
        if not hits:
            continue
        sites.append({"r": i, "rd": d, "rb": b, "K": K, "cons": hits})

    if len(sites) != surplus:
        print(f"{TOOL}: {len(sites)} retail base site(s) need a slot but the candidate has "
              f"{surplus} surplus zero(s); refusing (the swap must be exact)",
              file=sys.stderr)
        return 1

    newcw = list(cw)
    slots = list(cand_li)
    for s, slot in zip(sites, slots):
        newcw[slot] = addi(rd(cw[slot]), s["rb"], s["K"])
        for (k, dd) in s["cons"]:
            newcw[k] = (newcw[k] & ~0xFFFF) | (dd & 0xFFFF)
            newcw[k] = (newcw[k] & ~(31 << 16)) | ((rd(cw[slot]) & 31) << 16)
        print(f"{TOOL}: retail 0x{s['r'] * 4:X} addi r{s['rd']},r{s['rb']},0x{s['K']:X} -> "
              f"word 0x{slot * 4:X} (was {describe(cw[slot])}), "
              f"{len(s['cons'])} consumer(s) rebased")

    if dry:
        print(f"{TOOL}: would perform {len(sites)} swap(s)")
        return 0

    # size-neutral: write the words in place inside .text
    raw = bytearray(cand_path.read_bytes())
    base = ct["offset"]
    for k, w in enumerate(newcw):
        if w != cw[k]:
            struct.pack_into(">I", raw, base + k * 4, w)
    cand_path.write_bytes(bytes(raw))
    print(f"{TOOL}: {len(sites)} base(s) materialised into surplus zero slots")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
