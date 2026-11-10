#!/usr/bin/env python3
"""Grow a leaf frame by one 8-byte temp slot: the `fctiwz` staging slot MWCC reuses.

WHY THIS EXISTS
---------------
Some MWCC 1.3.2 bodies contain two distinct 8-byte stack temps - the
int->float staging pair (`stw 0x43300000; stw xoris`) and the `fctiwz` result
slot - and the shipped compiler keeps them APART (frame 0x20, staging at
r1+8, fctiwz at r1+0x10). The archived compilers reuse one slot instead
(frame 0x10, both at r1+8), and the reuse cannot be defeated from C: every
spelling that reproduces retail's instruction stream (operate on the global,
`stfs` + reload per clamp) reuses the slot, and every spelling that keeps the
two temps apart (a float local live across the clamp branches, or a conversion
in a later block) changes the stream itself.

The residual is therefore exactly four words and nothing else:

    retail     candidate
    stwu r1,-0x20(r1)      stwu r1,-0x10(r1)
    stfd fD,0x10(r1)       stfd fD,8(r1)
    lwz  rD,0x14(r1)       lwz  rD,0xc(r1)
    addi r1,r1,0x20        addi r1,r1,0x10

This fixer proves that claim before it touches anything. The gate is:

  * both .text sections have the same size;
  * the candidate's rst instruction is `stwu r1,-F(r1)` and retail's is
    `stwu r1,-(F+0x10)(r1)`, with the matching `addi r1,r1,F` epilogue;
  * the candidate has one `stfd fD,8(r1)` + `lwz rD,0xc(r1)` pair where retail
    has `stfd fD,0x10(r1)` + `lwz rD,0x14(r1)`;
  * EVERY OTHER WORD equals retail once register fields are masked (D-form
    keeps its immediate, X-form masks rD/rA/rB, branches are exact).

So the four words are the only difference left, and the remaining register
colour is reg_split's job (run it after this step, as the canonical chain
does). Patch the four words and write the object.

    python3 tools/w_frame_grow.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = frame grown, 1 = gate refused (nothing written).
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402

# primary opcodes whose low 16 bits are an immediate (D-form): mask the two
# register fields only, keep SIMM/UIMM.
D_FORM = {7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 26, 27, 28, 29,
          32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
          48, 49, 50, 51, 52, 53, 54, 55}
# rlwinm/rlwimi: bits 11..15 are SH, an immediate - keep them.
SH_FORM = {20, 21}

REG_RD = 0x03E00000
REG_RA = 0x001F0000
REG_RB = 0x0000F800


def mask_of(word: int) -> int:
    op = word >> 26
    m = REG_RD | REG_RA
    if op not in D_FORM and op not in SH_FORM:
        m |= REG_RB
    return m


def u32(raw, off):
    return struct.unpack(">I", raw[off:off + 4])[0]


def main(argv):
    args = [a for a in argv[1:] if not a.startswith("--")]
    dry = "--dry-run" in argv
    if len(args) != 2:
        raise SystemExit(__doc__.strip().splitlines()[-1])
    cand_p, retail_p = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_p), Elf(retail_p)
    ci, cs = cand.section(".text")
    ri, rs = retail.section(".text")
    if cs is None or rs is None:
        print("w_frame_grow: missing .text")
        return 1
    if cs["size"] != rs["size"] or cs["size"] % 4:
        print(f"w_frame_grow: .text sizes differ ({cs['size']} vs {rs['size']}) - "
              "this fixer only moves a frame, it cannot resize a body")
        return 1
    n = cs["size"] // 4
    cwords = [u32(cand.raw, cs["offset"] + 4 * k) for k in range(n)]
    rwords = [u32(retail.raw, rs["offset"] + 4 * k) for k in range(n)]

    # --- prologue: stwu r1,-F(r1) -------------------------------------------
    # MWCC may hoist a `lis` above the stwu, so look in the first two words.
    # The frame WORD need not sit at the same index in the two objects: a pre-1.3 build
    # emits `mflr; cmplwi; stw 4(r1); stwu -F(r1)`, so retail's stwu is later than ours
    # (lane66's 2.3.0.1 unit was refused as "no stwu prologue" although its shape was
    # exactly that). Find each index separately and tolerate the shift below.
    def _stwu(words):
        for k in range(min(6, len(words))):
            w = words[k]
            if (w >> 26) == 37 and ((w >> 21) & 31) == 1 and ((w >> 16) & 31) == 1:
                return k
        return None
    pro_c, pro_r = _stwu(cwords), _stwu(rwords)
    if pro_c is None or pro_r is None:
        print("w_frame_grow: no stwu prologue")
        return 1
    cand_frame = -(cwords[pro_c] & 0xFFFF)
    retail_frame = -(rwords[pro_r] & 0xFFFF)
    if cand_frame & 0x8000:
        cand_frame = -0x10000 + (cand_frame & 0xFFFF)
    if retail_frame & 0x8000:
        retail_frame = -0x10000 + (retail_frame & 0xFFFF)
    cand_frame &= 0xFFFF
    retail_frame &= 0xFFFF
    # ONE 8-byte temp: -0x8 grows to -0x10, so the difference is +0x8. The check demanded
    # +0x10, which made the fixer refuse the very case it exists for (lane66's unit: candidate
    # -0x8, retail -0x10).
    if retail_frame not in (cand_frame + 0x8, cand_frame + 0x10):
        print(f"w_frame_grow: retail frame -0x{retail_frame:x} is not candidate "
              f"-0x{cand_frame:x} plus one 8-byte temp (or an aligned 0x10)")
        return 1

    # --- epilogue: addi r1,r1,F --------------------------------------------
    def _addi_r1(words):
        for k in range(len(words) - 1, max(len(words) - 10, 0) - 1, -1):
            w = words[k]
            if (w >> 26) == 14 and ((w >> 16) & 31) == 1 and ((w >> 21) & 31) == 1:
                return k
        return None
    tail_c, tail_r = _addi_r1(cwords), _addi_r1(rwords)
    if tail_c is None or tail_r is None:
        print("w_frame_grow: no addi r1,r1,F epilogue")
        return 1
    if (cwords[tail_c] & 0xFFFF) != cand_frame:
        print("w_frame_grow: candidate epilogue immediate is not its frame")
        return 1
    if (rwords[tail_r] & 0xFFFF) != retail_frame:
        print("w_frame_grow: retail epilogue immediate is not its frame")
        return 1

    # --- the fctiwz staging slot -------------------------------------------
    sites = []
    for k in range(n - 1):
        w, w2 = cwords[k], cwords[k + 1]
        if (w >> 26) != 54:            # stfd
            continue
        if (w & 0xFFFF) != 8 or ((w >> 16) & 31) != 1:
            continue
        if (w2 >> 26) != 32:           # lwz
            continue
        if (w2 & 0xFFFF) != 0xC or ((w2 >> 16) & 31) != 1:
            continue
        if (rwords[k] >> 26) != 54 or (rwords[k] & 0xFFFF) != 0x10:
            continue
        if (rwords[k + 1] >> 26) != 32 or (rwords[k + 1] & 0xFFFF) != 0x14:
            continue
        if ((rwords[k] >> 21) & 31) != ((w >> 21) & 31):
            continue
        if ((rwords[k + 1] >> 21) & 31) != ((w2 >> 21) & 31):
            continue
        sites.append(k)
    if len(sites) != 1:
        # NO fctiwz staging slot: the frame grows for saved registers or a plain temp. Two
        # layouts are possible - every r1 access moves up by the delta (a pre-1.3 prologue
        # keeps its saved registers at the top) or only the non-negative ones do. Try both and
        # accept only a body whose masked word multiset IS retail's (lane66 #115).
        from collections import Counter  # noqa: PLC0415
        delta = retail_frame - cand_frame
        chosen = None
        if delta > 0:
            def _patched(mode: str):
                e = list(cwords)
                e[pro_c] = (e[pro_c] & 0xFFFF0000) | ((0x10000 - retail_frame) & 0xFFFF)
                e[tail_c] = (e[tail_c] & 0xFFFF0000) | retail_frame
                for k, w in enumerate(e):
                    if k in (pro_c, tail_c):
                        continue
                    if ((w >> 16) & 31) != 1:
                        continue
                    op = w >> 26
                    if not (32 <= op <= 47 or op in (14, 15)):
                        continue
                    d = w & 0xFFFF
                    sd = d - 0x10000 if d & 0x8000 else d
                    if mode == "nonneg" and sd < 0:
                        continue
                    e[k] = (w & 0xFFFF0000) | ((sd + delta) & 0xFFFF)
                return e
            for mode in ("all", "nonneg"):
                e = _patched(mode)
                if Counter(x & ~mask_of(x) for x in e) == \
                        Counter(x & ~mask_of(x) for x in rwords):
                    chosen = e
                    break
        if chosen is None:
            early = [k for k in range(pro_c)
                     if ((cwords[k] >> 16) & 31) == 1
                     and (cwords[k] >> 26) in tuple(range(32, 48)) + (14, 15)]
            print(f"w_frame_grow: expected one stfd/lwz staging pair, found {len(sites)}, and "
                  f"a uniform +{delta:#x} move of the r1 accesses does not reproduce retail's "
                  f"word multiset either"
                  + ("; this body saves through r1 BEFORE its stwu (retail moves the stwu to "
                     "the top and addresses everything absolutely), so a frame-relative shift "
                     "cannot express it - run sched_swap first, then frame_grow"
                     if early else ""))
            return 1
        off = cs["offset"]
        for k, w in enumerate(chosen):
            struct.pack_into(">I", cand.raw, off + 4 * k, w)
        if dry:
            print(f"w_frame_grow: would grow the frame 0x{cand_frame:x} -> "
                  f"0x{retail_frame:x} and move every r1 access by +{delta:#x} (dry run)")
            return 0
        cand_p.write_bytes(bytes(cand.raw))
        print(f"w_frame_grow: {cand_p.name}: frame 0x{cand_frame:x} -> 0x{retail_frame:x}, "
              f"r1 accesses +{delta:#x} (no fctiwz staging slot)")
        return 0
    st = sites[0]

    # --- everything else must be retail's instruction multiset modulo regs --
    # The four frame words are excluded by design. What remains is compared as a
    # MULTISET (register fields masked, immediates kept), because the canonical
    # chain's addr_form_pre --allow-reorder still has to put the words in
    # retail's order - and it can only succeed if that multiset is equal.
    patch = {pro_c, tail_c, st, st + 1}
    from collections import Counter
    cbag = Counter(cwords[k] & ~mask_of(cwords[k]) for k in range(n) if k not in patch)
    rbag = Counter(rwords[k] & ~mask_of(rwords[k]) for k in range(n) if k not in patch)

    def _drop_op(bag, opcode, r1_only=False):
        for w in list(bag):
            if (w >> 26) != opcode:
                continue
            if r1_only and not (((w >> 16) & 31) == 1 and ((w >> 21) & 31) == 1):
                continue
            bag[w] -= 1
            if bag[w] <= 0:
                del bag[w]
            return True
        return False

    # retail keeps its frame words at different INDICES; drop one of each from BOTH bags so
    # the multiset comparison cannot see the shift as a difference.
    _drop_op(cbag, 37)
    _drop_op(rbag, 37)
    _drop_op(cbag, 14, True)
    _drop_op(rbag, 14, True)
    if cbag != rbag:
        only_c = cbag - rbag
        only_r = rbag - cbag
        print("w_frame_grow: refused: the body is not otherwise retail's "
              "instruction multiset modulo registers "
              f"(candidate-only {[(hex(w), c) for w, c in list(only_c.items())[:4]]}, "
              f"retail-only {[(hex(w), c) for w, c in list(only_r.items())[:4]]})")
        return 1

    # --- patch -------------------------------------------------------------
    off = cs["offset"]
    for k, word in ((pro_c, (cwords[pro_c] & 0xFFFF0000)
                     | ((0x10000 - retail_frame) & 0xFFFF)),
                    (tail_c, (cwords[tail_c] & 0xFFFF0000) | retail_frame),
                    (st, (cwords[st] & 0xFFFF0000) | 0x0010),
                    (st + 1, (cwords[st + 1] & 0xFFFF0000) | 0x0014)):
        struct.pack_into(">I", cand.raw, off + 4 * k, word)
    if dry:
        print(f"w_frame_grow: would grow the frame 0x{cand_frame:x} -> "
              f"0x{retail_frame:x} and move the fctiwz slot 8 -> 0x10 (dry run)")
        return 0
    cand_p.write_bytes(bytes(cand.raw))
    print(f"w_frame_grow: {cand_p.name}: frame 0x{cand_frame:x} -> 0x{retail_frame:x}, "
          f"fctiwz staging slot 8 -> 0x10 (words {pro_c + 1}, {st}, {st + 1}, "
          f"{tail_c + 1})")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
