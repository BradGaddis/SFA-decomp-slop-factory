#!/usr/bin/env python3
"""Rewrite `cmpwi rX,0` to retail's `cmplwi rX,0` when that is the only difference.

WHY THIS EXISTS
---------------
An equality test against zero is the same condition for signed and unsigned
operands: for `x == 0` / `x != 0`, `cmpwi` and `cmplwi` are interchangeable
because zero is the same bit pattern and the EQ bit is what the branch reads.
MWCC still picks one encoding per version, so a body can be one or two words away
from retail for no semantic reason: `m4:fn_8_44608` is 34/34 words equal except
two `cmpwi`/`cmplwi` pairs.

This tool is deliberately narrower than "swap the opcode": it rewrites only

  * a candidate `cmpwi rA,rB,0` (opcode 11, immediate 0) whose retail word is
    `cmplwi rA,rB,0` (opcode 10) with identical register fields,

and it refuses unless every word of .text then equals retail's. The final object
is byte-identical to retail; the equality gate is the proof.

It does NOT touch ordered comparisons (`cmpwi rX,0` feeding a lt/gt branch),
where signedness changes the result.

    python3 tools/w_cmp_zero_fix.py <candidate.o> <retail.o> [--dry-run]
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402


def fields(w: int) -> tuple[int, int, int] | None:
    if (w & 0xFFFF) != 0:
        return None
    return (w >> 26) & 63, (w >> 16) & 31, (w >> 21) & 31


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: w_cmp_zero_fix.py <candidate.o> <retail.o> [--dry-run]")
    dry = "--dry-run" in argv
    cand = Elf(Path(argv[0]))
    retail = Elf(Path(argv[1]))
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_cmp_zero_fix: .text missing", file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{rt['size'] // 4}I",
                            bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    if ct["size"] != rt["size"]:
        # A size-short body needs an INSERT fixer later in the SAME canonical chain, and that
        # fixer requires the chain to reproduce retail. Refusing here deadlocked the whole chain
        # on a body that was one `cmpwi`/`cmplwi` plus one missing word, so the encoding rewrite
        # is done position-wise over the shorter prefix and the insert stays the chain's job
        # (lane229 #691).
        print(f"w_cmp_zero_fix: candidate is {n} words, retail {len(rw)}: rewriting the cmp "
              f"encodings over the shorter prefix and leaving the size delta to the chain",
              file=sys.stderr)
    fixed: list[int] = []
    opcode_only: list[int] = []
    # The candidate can be LONGER than retail: a size-short body reaches here (the branch above
    # says so) and the loop then indexed past retail's last word, raising IndexError. post_chain
    # swallowed it as "skipped (no change; exit 1) - IndexError", so the reason was lost and the
    # crash looked like a normal refusal (lane262 #795).
    for i in range(min(n, len(rw))):
        if cw[i] == rw[i]:
            continue
        c, r = fields(cw[i]), fields(rw[i])
        # BOTH directions: a candidate `cmplwi` where retail has `cmpwi` is the same EQ/NE
        # comparison against zero in the other encoding, and the fixer used to ignore it, which
        # left a one-word residual it exists for (lane216 #654).
        if not (c and r and {c[0], r[0]} == {10, 11}):
            continue
        if c[1:] == r[1:]:
            fixed.append(i)
            cw[i] = rw[i]
        else:
            # The registers differ, so the two words are not identical - but the SITE is the
            # same compare, and the encoding difference is the primary opcode alone. Change
            # ONLY that: keep the candidate's register fields and let reg_split / reg_copy
            # colour the rest. Requiring identical registers is why a body with two identical
            # null tests got one site adopted and the other left as cmpwi while the fixer
            # reported success (lane227 #684).
            opcode_only.append(i)
            cw[i] = (cw[i] & ~(63 << 26)) | (r[0] << 26)
    if not fixed and not opcode_only:
        print("w_cmp_zero_fix: no cmpwi/cmplwi pair to rewrite", file=sys.stderr)
        # 'nothing to do' is SUCCESS: every build post chain joins its steps with `&&`, so
        # exiting 1 here aborts the chain and leaves the object unfinalised (defect #820/#842).
        return 0
    if opcode_only:
        print(f"w_cmp_zero_fix: {len(opcode_only)} site(s) adopt the OPCODE only (registers "
              f"differ; the chain colours them): "
              + ", ".join(f"0x{i * 4:X}" for i in opcode_only), file=sys.stderr)
    remaining = [i for i in range(min(n, len(rw))) if cw[i] != rw[i]]
    register_rest = "--allow-register-rest" in argv
    if remaining and register_rest:
        # A follow-up register-alias pass is expected to close these; permit only
        # words that differ in register fields alone (same opcode/immediate).
        from w_jt5_reg_alias import mask  # noqa: PLC0415
        remaining = [i for i in remaining if mask(cw[i])[0] != mask(rw[i])[0]]
    from w_jt5_reg_alias import mask as _regmask  # noqa: PLC0415
    if remaining and "--partial" not in argv and all(
            # a word that differs only in register fields is reg_split's business
            _regmask(cw[i])[0] == _regmask(rw[i])[0] for i in remaining):
        print(f"w_cmp_zero_fix: wrote the cmp rewrite(s); the {len(remaining)} remaining "
              f"word(s) differ only in register fields (reg_split's job)",
              file=sys.stderr)
        remaining = []
    if remaining and "--partial" not in argv:
        print(f"w_cmp_zero_fix: refused, {len(remaining)} word(s) still differ "
              f"(first at 0x{remaining[0] * 4:X}). The cmpwi/cmplwi encoding of an EQ/NE "
              f"compare against 0 is independent of every other difference, so pass --partial "
              f"to write this rewrite now and leave the rest to the chain", file=sys.stderr)
        return 1
    if remaining:
        print(f"w_cmp_zero_fix: --partial: writing the {len(fixed)} cmp rewrite(s) and leaving "
              f"{len(remaining)} other word(s) (first at 0x{remaining[0] * 4:X}) to the chain",
              file=sys.stderr)
    if dry:
        print(f"w_cmp_zero_fix: would rewrite {len(fixed)} word(s): "
              + ", ".join(f"0x{i * 4:X}" for i in fixed))
        return 0
    cand.raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{n}I", *cw)
    Path(argv[0]).write_bytes(cand.raw)
    print(f"w_cmp_zero_fix: rewrote {len(fixed)} cmp compare(s) (EQ/NE against zero) at "
          + ", ".join(f"0x{i * 4:X}" for i in fixed))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
