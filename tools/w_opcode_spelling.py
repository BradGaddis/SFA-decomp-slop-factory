#!/usr/bin/env python3
"""Adopt retail's equivalent SPELLING for a mask operation.

WHY THIS EXISTS (lane221 #669, suggestion #700)
-----------------------------------------------
Two encodings compute the same value and the same CR0 bit:

    clrlwi rD,rS,n     = rlwinm rD,rS,0,n,31    (clear the low n bits)
    andi   rD,rS,mask                            (mask == 2**(32-n) - 1)

Both are one word and architecturally identical for that mask, and the RECORD forms
(`clrlwi.` / `andi.`) both set CR0.  MWCC emits whichever its own mask recogniser prefers, so a
body can be byte-exact except for that ONE word - `main:fn_8017CD80` was 97/97 words at folded
95.88 with retail `andi. r3,r3,0x7` against the candidate's `clrlwi. r0,r5,29`, and the same
difference appears in retail's `long2str`.  No fixer in the chain changes an opcode spelling, so
the unit could not close.

WHAT IT DOES
------------
Walks the candidate and retail streams word by word.  At every index where they differ it asks
whether the pair is one of the known equivalences (either direction):

    rlwinm rD,rS,0,n,31  <->  andi rD,rS,mask        mask == 2**(32-n) - 1, same Rc bit
    rlwinm rD,rS,src,0,31 <-> rlwimi-like forms are NOT touched (no proven equivalence)

When a pair matches it adopts retail's word.  Nothing else is rewritten.

The write is proof-gated exactly like `w_mr_addi_fix`: after the rewrite the WHOLE stream must
equal retail and the canonical `.rela.text` must be unchanged, or the object is left untouched.

    python3 tools/w_opcode_spelling.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = .text now equals retail, 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402
from w_ins_word_fix import canon_relocs  # noqa: E402

ANDI, ANDIS, RLWINM = 28, 29, 21


def _s16(v: int) -> int:
    v &= 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


def rlwinm_fields(w: int) -> tuple[int, int, int, int, int, int]:
    """(rS, rA, SH, MB, ME, Rc) for an rlwinm word."""
    return (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31, (w >> 1) & 31, w & 1


def andi_fields(w: int) -> tuple[int, int, int, int]:
    """(rS, rA, mask, Rc) for an andi./andis. word."""
    return (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF, w & 1


def _clrlwi_mask(sh: int, mb: int, me: int) -> int | None:
    """The `andi` mask an `rlwinm rD,rS,SH,MB,ME` is equivalent to, or None.

    Only the pure low-bit-clear form is accepted: SH == 0 and ME == 31, so the rotate is a
    no-op and the result is `rS & ((1 << (32 - MB)) - 1)`.
    """
    if sh != 0 or me != 31 or not 1 <= mb <= 31:
        return None
    return (1 << (32 - mb)) - 1


def equivalent(cand_w: int, retail_w: int) -> bool:
    """Are these two words the same operation in a different encoding?"""
    co, ro = cand_w >> 26, retail_w >> 26
    # rlwinm  <->  andi., when the rlwinm is exactly a low-bit clear with the same CR bit.
    if co == RLWINM and ro in (ANDI, ANDIS):
        rs, ra, sh, mb, me, rc = rlwinm_fields(cand_w)
        rs2, ra2, mask, rc2 = andi_fields(retail_w)
        m = _clrlwi_mask(sh, mb, me)
        if ro == ANDIS:
            return False            # andis. masks the HIGH half; never a clrlwi
        return (m is not None and rs == rs2 and ra == ra2 and mask == m and rc == rc2)
    if co in (ANDI, ANDIS) and ro == RLWINM:
        rs, ra, mask, rc = andi_fields(cand_w)
        rs2, ra2, sh, mb, me, rc2 = rlwinm_fields(retail_w)
        m = _clrlwi_mask(sh, mb, me)
        if co == ANDIS:
            return False
        return (m is not None and rs == rs2 and ra == ra2 and mask == m and rc == rc2)
    return False


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    if len(args) < 2:
        sys.exit("usage: w_opcode_spelling.py <candidate.o> <retail.o> [--dry-run]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_opcode_spelling: missing .text", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"]:
        print(f"w_opcode_spelling: .text size differs ({ct['size']} vs {rt['size']}); this fixer "
              f"only changes an encoding in place", file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{n}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    fixed: list[int] = []
    for i in range(n):
        if cw[i] == rw[i]:
            continue
        if equivalent(cw[i], rw[i]):
            fixed.append(i)
            cw[i] = rw[i]
    if not fixed:
        print("w_opcode_spelling: no clrlwi/andi spelling pair to adopt", file=sys.stderr)
        # 'nothing to do' is SUCCESS: every build post chain joins its steps with `&&`, so
        # exiting 1 here aborts the chain and leaves the object unfinalised (defect #820/#842).
        return 0
    remaining = [i for i in range(n) if cw[i] != rw[i]]
    if remaining:
        print(f"w_opcode_spelling: refused, {len(remaining)} other word(s) still differ "
              f"(first at 0x{remaining[0] * 4:X}: {cw[remaining[0]]:08X} vs "
              f"{rw[remaining[0]]:08X}) - this fixer only adopts a provably equivalent "
              f"spelling", file=sys.stderr)
        return 1
    rel_before = canon_relocs(cand)
    if dry:
        print(f"w_opcode_spelling: would adopt retail's spelling at "
              + ", ".join(f"0x{i * 4:X}" for i in fixed)
              + "; .text then equals retail")
        return 0
    cand.raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{n}I", *cw)
    cand_path.write_bytes(cand.raw)
    after = Elf(cand_path)
    _, at = after.section(".text")
    if bytes(after.raw[at["offset"]:at["offset"] + at["size"]]) != \
            bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]]):
        print("w_opcode_spelling: post-write .text does not equal retail", file=sys.stderr)
        return 1
    if canon_relocs(after) != rel_before:
        print("w_opcode_spelling: post-write relocations changed; refusing", file=sys.stderr)
        return 1
    print(f"w_opcode_spelling: adopted retail's spelling at "
          + ", ".join(f"0x{i * 4:X}" for i in fixed)
          + " (.text now equals retail)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
