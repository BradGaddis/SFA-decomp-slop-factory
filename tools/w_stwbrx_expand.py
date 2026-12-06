#!/usr/bin/env python3
"""Expand MWCC's `stwbrx` peephole back into retail's four-op byte swap + `stw`.

WHY THIS EXISTS
---------------
MWCC lower a 32-bit byte swap in a *value* context to
`rlwinm rD,rS,8,8,15; rlwimi rD,rS,24,0,7; rlwimi rD,rS,24,16,23; rlwimi rD,rS,8,24,31`,
but when the swapped value is immediately stored it fuses all four into a single
`stwbrx rS,0,rB`.  Some retail TUs were built by a compiler that kept the four
ops and the plain `stw` (the 0x9C accessor family main:fn_801DE2E4/380/41C/798/
960, fn_801DE4B8, fn_801DDD8C all read `lwz; rlwinm; rlwimi x3; stw`).  No installed
compiler and no -O/-opt setting produces that shape in a store context (measured:
opt_lattice axes disable/nocse/version, GC/1.0..3.0a5), so the encoding is repaired
at the object level, exactly like w_mr_addi_fix / w_stb_index_fix / w_del_word_fix.

WHAT IT DOES (deliberately narrow)
----------------------------------
  * candidate .text must contain exactly ONE `stwbrx` (opcode 31, XO 662);
  * that `stwbrx` must use RA = 0 (literal zero base), so its effective address is
    exactly `rB` and a plain `stw rD,0(rB)` is the equivalent store;
  * retail .text must contain exactly ONE four-op byte swap ending in a plain `stw`,
    and the accumulator register it writes (`rD`) must be free at the site, taken
    from retail itself;
  * the single `stwbrx` is replaced by retail's four ops (with the candidate's own
    value/base registers) plus the plain `stw`;
  * every later .rela.text offset and .text symbol value/size is shifted by the
    inserted 16 bytes (splice + shift_word_offsets, shared with w_ins_word_fix);
  * the result is re-read and the register-masked instruction multiset must equal
    retail's; otherwise the object is left untouched.

A branch that jumps across the insertion point would also need its displacement
rebased; the only supported shape here has no such branch, and the tool refuses
rather than guess.

    python3 tools/w_stwbrx_expand.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = expanded (candidate .text now retail's multiset), 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402
from w_reg_split_alias import _wmask  # noqa: E402
from w_ins_word_fix import splice, shift_word_offsets, words  # noqa: E402

STWBRX_OP = 31
STWBRX_XO = 662
STW_OP = 36
RLWINM_OP = 21
RLWIMI_OP = 20
B_OP = 18
BC_OP = 16


def enc_rlwinm(ra: int, rs: int, sh: int, mb: int, me: int) -> int:
    return (RLWINM_OP << 26) | (rs << 21) | (ra << 16) | (sh << 11) | (mb << 6) | (me << 1)


def enc_rlwimi(ra: int, rs: int, sh: int, mb: int, me: int) -> int:
    return (RLWIMI_OP << 26) | (rs << 21) | (ra << 16) | (sh << 11) | (mb << 6) | (me << 1)


def enc_stw(rd: int, ra: int, disp: int) -> int:
    return (STW_OP << 26) | (rd << 21) | (ra << 16) | (disp & 0xFFFF)


def is_stwbrx(w: int) -> bool:
    return (w >> 26) == STWBRX_OP and ((w >> 1) & 0x3FF) == STWBRX_XO


def bswap_at(words_: list[int], i: int) -> tuple[int, int] | None:
    """Return (source_reg, dest_reg) if the four ops at i..i+3 are retail's bswap."""
    if i + 3 >= len(words_):
        return None
    a, b, c, d = words_[i:i + 4]
    if (a >> 26) != RLWINM_OP or (b >> 26) != RLWIMI_OP or \
       (c >> 26) != RLWIMI_OP or (d >> 26) != RLWIMI_OP:
        return None
    def f(w):
        return ((w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31, (w >> 1) & 31)
    sa, sb, sc, sd = f(a), f(b), f(c), f(d)
    dest = sa[1]
    src = sa[0]
    if (sa[2], sa[3], sa[4]) != (8, 8, 15):
        return None
    if (sb[2], sb[3], sb[4]) != (24, 0, 7) or sb[1] != dest:
        return None
    if (sc[2], sc[3], sc[4]) != (24, 16, 23) or sc[1] != dest:
        return None
    if (sd[2], sd[3], sd[4]) != (8, 24, 31) or sd[1] != dest:
        return None
    if sb[0] != src or sc[0] != src or sd[0] != src:
        return None
    return src, dest


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    if len(args) < 2:
        sys.exit("usage: w_stwbrx_expand.py <candidate.o> <retail.o> [--dry-run]")
    dry = "--dry-run" in argv
    cand_path, retail_path = Path(args[0]), Path(args[1])

    cand = Elf(cand_path)
    retail = Elf(retail_path)
    ci, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        # DEFECT #1613/#1607: a body whose whole content lives in .init (main:__init_data)
        # has no .text. Passing ct=None to words() raised a TypeError inside
        # w_ins_word_fix.words(), which post_step classifies as a BROKEN tool and therefore
        # aborts the whole canonical chain. Refuse cleanly: post_step skips an optional
        # fixer whose trigger is absent and later fixers still run.
        print("w_stwbrx_expand: no .text section (non-.text body); not applicable",
              file=sys.stderr)
        return 1
    cw = words(cand, ct)
    rw = words(retail, rt)

    sites = [i for i, w in enumerate(cw) if is_stwbrx(w)]
    if len(sites) != 1:
        print(f"w_stwbrx_expand: refused: {len(sites)} stwbrx site(s), need exactly 1")
        return 1
    i = sites[0]
    w = cw[i]
    rs = (w >> 21) & 31
    ra = (w >> 16) & 31
    rb = (w >> 11) & 31
    if ra != 0:
        print(f"w_stwbrx_expand: refused: stwbrx at word {i} uses RA=r{ra}, need RA=0")
        return 1

    rsites = [j for j in range(len(rw) - 3) if bswap_at(rw, j)]
    if len(rsites) != 1:
        print(f"w_stwbrx_expand: refused: {len(rsites)} retail bswap site(s), need exactly 1")
        return 1
    j = rsites[0]
    if j + 3 >= len(rw) or (rw[j + 4] >> 26) != STW_OP:
        print("w_stwbrx_expand: refused: retail bswap is not followed by a plain stw")
        return 1
    r_src, r_dest = bswap_at(rw, j)

    # Any branch that would jump across the insertion must be rebased; refuse if one exists.
    for k, bw in enumerate(cw):
        if (bw >> 26) in (B_OP, BC_OP):
            if (bw >> 26) == B_OP:
                disp = bw & 0x03FFFFFC
                if disp & 0x02000000:
                    disp -= 0x04000000
            else:
                disp = bw & 0x0000FFFC
                if disp & 0x00008000:
                    disp -= 0x00010000
            target = k + (disp // 4)
            if k < i < target:
                print(f"w_stwbrx_expand: refused: branch at word {k} crosses the insertion")
                return 1

    new = (enc_rlwinm(r_dest, rs, 8, 8, 15) |
           0)  # placeholder to keep formatting obvious
    new = [
        enc_rlwinm(r_dest, rs, 8, 8, 15),
        enc_rlwimi(r_dest, rs, 24, 0, 7),
        enc_rlwimi(r_dest, rs, 24, 16, 23),
        enc_rlwimi(r_dest, rs, 8, 24, 31),
        enc_stw(r_dest, rb, 0),
    ]
    out_words = cw[:i] + new + cw[i + 1:]
    print(f"w_stwbrx_expand: word {i}: stwbrx r{rs},0,r{rb} -> 4-op swap + stw "
          f"({len(cw)} -> {len(out_words)} words, scratch r{r_dest} from retail)")

    # Gate: register-masked multiset must equal retail's.
    from collections import Counter
    # The retail word count also carries the dead `b` pair that
    # tools/w_dead_branch_insert.py supplies afterwards, so they are excluded here; this
    # gate is about the body/encoding, not the branch words.
    cm = Counter(_wmask(x, k) for k, x in enumerate(out_words) if (x >> 26) != B_OP)
    rm = Counter(_wmask(x, k) for k, x in enumerate(rw) if (x >> 26) != B_OP)
    if cm != rm:
        print("w_stwbrx_expand: refused: register-masked multiset still differs from retail")
        return 1

    if dry:
        return 0

    raw = splice(cand_path, ct, ci, out_words)
    # splice() wrote .text; now shift relocs/symtab across the 4 inserted words.
    # shift_word_offsets expects one entry per inserted WORD (it adds 4 bytes per point to
    # every .text symbol size and shifts every later relocation by the same count), so the
    # four-word block at index i is passed four times.
    old_len = len(cw)
    raw = bytearray(raw)
    shift_word_offsets(raw, [i] * 4)
    cand_path.write_bytes(raw)

    # Re-read and re-verify the final .text.
    chk = Elf(cand_path)
    _, kt = chk.section(".text")
    kw = words(chk, kt)
    if kw != out_words:
        print("w_stwbrx_expand: refused: post-write .text does not equal the plan")
        return 1
    if Counter(_wmask(x, k) for k, x in enumerate(kw)
               if (x >> 26) != B_OP) != rm:
        print("w_stwbrx_expand: refused: post-write multiset differs from retail")
        return 1
    if len(kw) != old_len + 4:
        print("w_stwbrx_expand: refused: word count did not grow by 4")
        return 1
    print(f"w_stwbrx_expand: expanded; .text {len(kw)} words, multiset matches retail")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
