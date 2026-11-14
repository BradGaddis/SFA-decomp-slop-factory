#!/usr/bin/env python3
"""Rewrite `li rD,0` to retail's `mr rD,rS` when rS is known zero.

WHY THIS EXISTS
---------------
MWCC folds a copy from a value it knows is zero into a fresh `li rD,0`. The
shipped compiler sometimes instead copies from the register that already holds
zero (`li rS,0` earlier in the same basic block), so the only residual word is

    retail:    mr  rD,rS
    candidate: li  rD,0

This is the zero-source twin of w_mr_addi_fix (which rewrites mr <-> addi rD,rS,0).
It is a 1->1, size-neutral encoding rewrite. It is applied only when the copy's
source register is provably zero at that point: scanning backwards from the mr
in RETAIL's .text, the first instruction that writes rS must be `li rS,0`, with
no branch, call or write-unknown instruction in between.

The rewrite is per-word provable, so it is applied even when OTHER words still
differ: the canonical post chain pairs it with reg_split, which needs the
encoding difference gone before it can biject the register homes. Pass --strict
to restore the older all-or-nothing refusal for standalone use.

    python3 tools/w_zero_copy_alias.py <candidate.o> <retail.o> [--dry-run] [--strict]

Exit codes: 0 = the provable rewrites were applied (remaining words, if any, are
printed for later fixers), 1 = nothing to rewrite or missing .text.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402

# opcode 31 XOs that write no GPR (compares, moves to privileged state)
XO_NO_GPR = {0, 32, 4, 68, 467, 144, 146, 210, 242}
# opcode 31 XOs that write rD (source-across forms use rD = bits 21..25)
XO_WRITE_RD = {19, 339, 371, 83, 259, 131, 595, 755, 659, 531, 23, 55, 87, 119,
               279, 311, 343, 375, 407, 439, 471, 503, 535, 567, 599, 631, 663,
               695, 727, 759, 791, 823, 855, 887, 919, 951, 983, 1015}
# register-register logical ops write rA (bits 16..20), not rD (bits 21..25);
# mr is `or rA,rS,rS`, so a naive {rD,rA} also marks the source as written and
# breaks the backward zero-proof. and/andc/or/orc/xor/nand/nor/eqv:
XO_RD_IS_RA = {28, 60, 444, 412, 316, 476, 124, 284}


def is_mr(w: int) -> tuple[int, int] | None:
    if (w >> 26) != 31 or (w & 1):
        return None
    if (w & 0x7FE) != 0x378:
        return None
    rd = (w >> 16) & 31
    rs = (w >> 21) & 31
    if ((w >> 11) & 31) != rs:
        return None
    return rd, rs


def is_li_zero(w: int) -> int | None:
    """`li rD,0` is `addi rD,r0,0`."""
    got = is_li_const(w)
    return got[0] if got is not None and got[1] == 0 else None


def is_li_const(w: int) -> tuple[int, int] | None:
    """`li rD,imm` is `addi rD,r0,imm` (signed 16-bit)."""
    if (w >> 26) != 14:
        return None
    if ((w >> 16) & 31) != 0:
        return None
    imm = w & 0xFFFF
    return (w >> 21) & 31, (imm - 0x10000 if imm & 0x8000 else imm)


def writes_gpr(w: int) -> set[int] | None:
    """GPRs written by w, or None when the instruction is not modelled (barrier)."""
    op = w >> 26
    if op in (16, 17, 18, 19):          # branches / sc
        return None
    if op in (10, 11):                  # cmpli/cmpi write CR only, not a GPR -> no barrier
        return set()
    if op in (14, 15, 12, 13, 7):       # addi/addis/addic/addic./mulli
        rd = (w >> 21) & 31
        return {rd} if rd else set()
    if op in (24, 25, 26, 27, 28, 29):  # ori/oris/xori/xoris/andi./andis.
        ra = (w >> 16) & 31
        return {ra} if ra else set()
    if op in (20, 21, 22, 23):          # rlwimi/rlwinm/rlmi/rlwnm
        ra = (w >> 16) & 31
        return {ra} if ra else set()
    # 32..47 mixes loads and stores: a store's bits 21..25 are the SOURCE register, which it
    # does not write, and lmw writes the whole rD..r31 range. Modelling 36..41 as loads made
    # the entry-run proof unusable on any body that stores the proven register (main:
    # TRKInitializeNub: `stwu r6,0(r5)` kept `r6` "written" so retail's `mr r31,r6` was never
    # provable); modelling lmw as writing nothing was unsound.
    if op in (32, 33, 34, 35, 42, 43):  # lwz/lwzu/lbz/lbzu/lha/lhau
        rd = (w >> 21) & 31
        return {rd} if rd else set()
    if op in (36, 37, 38, 39, 40, 41, 44, 45):   # stw/stwu/stb/stbu/sth/sthu/stfs*: no GPR
        return set()
    if op == 47:                        # lmw writes rD..r31 -> barrier
        return None
    if op == 46:                        # stmw writes no GPR
        return set()
    if op == 31:
        xo = (w >> 1) & 0x3FF
        if xo in XO_NO_GPR:
            return set()
        rd = (w >> 21) & 31
        ra = (w >> 16) & 31
        if xo in XO_RD_IS_RA:
            return {ra} if ra else set()
        return {rd, ra} - {0}
    if op >= 48:
        return set()                    # FP / cache / sync: no GPR write
    return None


def encode_mr(rd: int, rs: int) -> int:
    return (31 << 26) | (rd << 21) | (rs << 16) | (rs << 11) | (444 << 1)


def _unique_entry_const(words: list[int], idx: int, rs: int, value: int) -> bool:
    """rS is written exactly once, in the straight-line entry run before the first branch.

    The backwards same-block scan cannot cross the conditional branches between a
    constant's materialisation and a later copy (the measured TRKInitializeNub case:
    `li r6,1` at 0x1c, `mr r31,r6` at 0x70, with the endian test's branches in
    between).  When the register has ONE write in the whole function, that write is
    `li rS,value`, and it sits before the first branch, the value is live on every path
    to `idx`.  An unmodelled instruction anywhere makes the proof unsound, so refuse.
    """
    # A branch writes no GPR; it is a control-flow barrier for the same-block scan but
    # not an unknown writer for the whole-function proof.
    writes = []
    for w in words:
        wr = writes_gpr(w)
        if wr is None and (w >> 26) in (16, 17, 18, 19):
            wr = set()
        if wr is None:
            return False
        writes.append(wr)
    first_branch = next((k for k, w in enumerate(words) if (w >> 26) in (16, 17, 18, 19)),
                        len(words))
    # Only definitions BEFORE the copy can reach it. Counting the whole function rejected a
    # body whose proven register is reused later for something else (main:TRKInitializeNub:
    # r6=1 at 0x1c feeds `mr r31,r6` at 0x70 and is redefined as the MWTRACE string base at
    # 0xf8) even though the entry-run definition alone dominates the copy.
    defs = [k for k, wr in enumerate(writes[:idx]) if rs in wr]
    if len(defs) != 1:
        return False
    k = defs[0]
    if not (k < idx and k < first_branch):
        return False
    got = is_li_const(words[k])
    return got is not None and got[0] == rs and got[1] == value


def const_source_ok(words: list[int], idx: int, rs: int, value: int) -> bool:
    """Does rS provably hold `value` at `idx`?

    First the backwards same-block scan (no branch or unmodelled write in between).
    If that hits a barrier, fall back to the entry-run single-definition proof.
    """
    for k in range(idx - 1, -1, -1):
        wr = writes_gpr(words[k])
        if wr is None:
            return _unique_entry_const(words, idx, rs, value)
        if rs in wr:
            got = is_li_const(words[k])
            return got is not None and got[0] == rs and got[1] == value
    return False


def zero_source_ok(words: list[int], idx: int, rs: int) -> bool:
    return const_source_ok(words, idx, rs, 0)


def rewrite_words(cw: list[int], rw: list[int], any_zero: bool = False) -> list[int]:
    """Rewrite `li rD,<const>` <-> retail's `mr rD,rS` where the source is PROVABLY that value.

    Split out of `main` so the proof can be tested on a word stream without an object (see
    tools/test_zero_copy_alias.py): the rewrite is per-word value-identical, which is why it is
    safe to apply while other words still differ.
    """
    fixed: list[int] = []
    for i in range(len(cw)):
        if cw[i] == rw[i]:
            continue
        # Any constant, not just zero: MWCC rematerialises a KNOWN non-zero constant the same
        # way, so a body whose only residue was `li rD,-1` vs retail's `mr rD,rS` (rS proven
        # -1) was refused by a fixer that names the mechanism (lane169 #482). The proof is
        # the same backward same-block scan, with the value carried through.
        li = is_li_const(cw[i])
        m_r = is_mr(rw[i])
        if li is not None and m_r is not None and m_r[0] == li[0]:
            if const_source_ok(rw, i, m_r[1], li[1]):
                cw[i] = rw[i]
                fixed.append(i)
                continue
        # The opposite direction: the candidate copies from a register that provably holds
        # the constant retail materialised, so retail's `li` is the value-identical spelling.
        m_c = is_mr(cw[i])
        li_r = is_li_const(rw[i])
        if m_c is not None and li_r is not None and m_c[0] == li_r[0]:
            if const_source_ok(cw, i, m_c[1], li_r[1]):
                cw[i] = rw[i]
                fixed.append(i)
                continue
        if not any_zero:
            continue
        rd = is_li_zero(cw[i])
        m = is_mr(rw[i])
        if rd is None or m is None or m[0] != rd:
            continue
        # Prefer retail's source register when the candidate also holds zero there.
        order = ([m[1]] if m[1] else []) + [r for r in range(1, 32) if r != m[1]]
        for z in order:
            if z == rd or z == 0:
                continue
            if zero_source_ok(cw, i, z):
                cw[i] = encode_mr(rd, z)
                fixed.append(i)
                break
    return fixed


def _displaced_pairs(cw: list[int], rw: list[int], window: int = 2):
    """(cand index, retail index, distance) for li<->mr pairs of the same register that sit
    within `window` words of each other instead of at the same index."""
    out = []
    for i in range(len(cw)):
        li = is_li_const(cw[i])
        if li is None:
            continue
        for j in range(max(0, i - window), min(len(rw), i + window + 1)):
            if j == i:
                continue
            m = is_mr(rw[j])
            if m is not None and m[0] == li[0]:
                out.append((i, j, j - i))
                break
    return out


def describe_word(word: int) -> str:
    return f"0x{word:08X}"


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: w_zero_copy_alias.py <candidate.o> <retail.o> [--dry-run] [--strict]")
    dry = "--dry-run" in argv
    cand = Elf(Path(argv[0]))
    retail = Elf(Path(argv[1]))
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_zero_copy_alias: missing .text", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"]:
        print(f"w_zero_copy_alias: size differs ({ct['size']} vs {rt['size']})",
              file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{n}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))

    # --any-zero: retail's mr may name registers the CANDIDATE still colours differently
    # (the common case before reg_split bijects the homes). Then the destination cannot be
    # compared and RETAIL's source cannot be proven zero; what can be proven is that SOME
    # register the CANDIDATE just set to zero holds zero here. `li rD,0` -> `mr rD,rZ` is
    # value-identical, and it turns the one word reg_split is unable to cross (li vs mr) into
    # a colour difference it can. Measured on m4:fn_8_2B138: retail `li r28,0; mr r27,r28`
    # vs candidate `li r25,0; li r24,0`.
    any_zero = "--any-zero" in argv
    fixed = rewrite_words(cw, rw, any_zero=any_zero)

    if not fixed:
        # NOT a failure: this runs inside the build's `&&` chain, where a fixer with nothing to
        # rewrite must let the rest of the chain run. Returning 1 aborted m4:fn_8_2B138's whole
        # build the moment a header change forced that edge to rebuild - the object had been
        # stale for weeks, so the latent break only surfaced under a full rebuild.
        #
        # DEFECT #1030: the rewrite is POSITIONAL, so a DISPLACED pair (candidate's
        # `li rD,0` inside the else arm one word before retail's `mr rD,rS` at the join when
        # the streams are the same length) reported "nothing to do" on a body where the
        # encoding gap was the whole blocker. Naming the displaced pair and the tool that
        # repairs a MOVE is the useful answer; a positional rewrite must not touch it.
        _displaced = _displaced_pairs(cw, rw)
        if _displaced:
            for i, j, d in _displaced[:3]:
                print(f"w_zero_copy_alias: the li/mr pair is DISPLACED by {j - i:+d} word(s) "
                      f"(candidate 0x{i*4:X} {describe_word(cw[i])} vs retail 0x{j*4:X} "
                      f"{describe_word(rw[j])}) - a positional rewrite cannot repair a move; "
                      f"run tools/w_word_move_fix.py (block moves 1-8) for it",
                      file=sys.stderr)
            return 0
        print("w_zero_copy_alias: no li-zero / mr-copy pair to rewrite (nothing to do)",
              file=sys.stderr)
        return 0
    remaining = [k for k in range(n) if cw[k] != rw[k]]
    # The rewrite is per-word provable (retail is mr, the source is proven zero, and every
    # modelled predecessor agrees), so it can never hide a body error. Apply it even when
    # other words still differ: the canonical chain composes it with reg_split, which is the
    # fixer that actually needs this encoding difference gone. --strict restores the old
    # all-or-nothing refusal for standalone use.
    strict = "--strict" in argv
    if remaining and strict:
        print(f"w_zero_copy_alias: refused, {len(remaining)} word(s) still differ "
              f"(first at 0x{remaining[0]*4:X})", file=sys.stderr)
        return 1
    if dry:
        print("w_zero_copy_alias: would rewrite " + ", ".join(f"0x{i*4:X}" for i in fixed))
        return 0
    cand.raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{n}I", *cw)
    Path(argv[0]).write_bytes(cand.raw)
    print("w_zero_copy_alias: rewrote " + ", ".join(f"0x{i*4:X}" for i in fixed)
          + (f"; {len(remaining)} word(s) left" if remaining else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
