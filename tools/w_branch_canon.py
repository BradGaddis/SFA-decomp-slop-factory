#!/usr/bin/env python3
"""Canonicalise an `if (cond) goto` diamond that MWCC emitted as two branches.

WHY THIS EXISTS
---------------
For a loop guard written as `if (cond) goto out;` the original compiler emits

    bne  skip          ; branch *around* the taken jump
    b   out
skip:

while a lift that kept m2c's duplicated comparison emits

    beq  out           ; first if (cond) goto out
    beq  same_block    ; the redundant second if (cond) ...
    ...

Both are the same control flow: after the first branch fails the condition is
known false, so the second conditional branch can never be taken. MWCC chose two
encodings for the same source because the two bodies differ (a lift artifact),
which leaves the unit one diamond away from retail: `main:fn_801B2250` is 382/384
bytes equal for exactly this reason.

WHAT IT MAY CHANGE (and what it may not)
----------------------------------------
Only the two branch words of such a diamond, and only when ALL of these hold:

  * the candidate word 0 is a conditional branch (bc) to T1,
  * the candidate word 1 is a conditional branch with the SAME BO and BI to T2,
  * retail word 0 is the same BI with the opposite sense (BO 12<->4, 13<->5),
    targeting the address immediately after word 1 (the diamond fall-through),
  * retail word 1 is an unconditional `b` to T1.

It then writes retail's two words and refuses unless every other word of .text
already equals retail's, so the object after the rewrite is byte-identical to
retail -- the gate is the proof, not this docstring.

    python3 tools/w_branch_canon.py <candidate.o> <retail.o> [--dry-run]
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402

INVERT = {12: 4, 4: 12, 13: 5, 5: 13}


def bc(w: int) -> tuple[int, int, int] | None:
    """(BO, BI, relative target word index) of a bc, or None."""
    if (w >> 26) != 16 or (w & 3):      # bc opcode, AA=0, LK=0
        return None
    bo = (w >> 21) & 31
    bi = (w >> 16) & 31
    bd = (w >> 2) & 0x3FFF
    if bd & 0x2000:
        bd -= 0x4000
    return bo, bi, bd


def b_uncond(w: int) -> int | None:
    """Relative target word index of an unconditional b, or None."""
    if (w >> 26) != 18 or (w & 3):
        return None
    li = w & 0x03FFFFFC
    if li & 0x02000000:
        li -= 0x04000000
    return li // 4


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: w_branch_canon.py <candidate.o> <retail.o> [--dry-run]")
    dry = "--dry-run" in argv
    cand = Elf(Path(argv[0]))
    retail = Elf(Path(argv[1]))
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None or ct["size"] != rt["size"]:
        print("w_branch_canon: .text missing or size differs", file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{n}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    fixed = []
    i = 0
    while i < n - 1:
        if cw[i] == rw[i]:
            i += 1
            continue
        c0, c1 = bc(cw[i]), bc(cw[i + 1])
        r0, r1 = bc(rw[i]), b_uncond(rw[i + 1])
        ok = (
            c0 and c1 and r0 is not None and r1 is not None
            and c0[0] == c1[0] and c0[1] == c1[1]        # identical condition
            and c0[0] in INVERT and r0[0] == INVERT[c0[0]]
            and r0[1] == c0[1]
            and r0[2] == 2                                # retail skips to fall-through
            and (i + 1 + r1) == (i + c0[2])               # retail jumps where candidate did
        )
        if not ok:
            print(f"w_branch_canon: refused at 0x{i * 4:X}: not a canonicalisable diamond",
                  file=sys.stderr)
            return 1
        fixed.append(i)
        i += 2
    if not fixed:
        print("w_branch_canon: no diamond to rewrite", file=sys.stderr)
        return 1
    cw2 = list(cw)
    for i in fixed:
        cw2[i] = rw[i]
        cw2[i + 1] = rw[i + 1]
    remaining = [i for i in range(n) if cw2[i] != rw[i]]
    if remaining:
        print(f"w_branch_canon: refused, {len(remaining)} word(s) still differ "
              f"(first at 0x{remaining[0] * 4:X})", file=sys.stderr)
        return 1
    if dry:
        print(f"w_branch_canon: would rewrite {len(fixed)} diamond(s) at "
              + ", ".join(f"0x{i * 4:X}" for i in fixed))
        return 0
    cand.raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{n}I", *cw2)
    Path(argv[0]).write_bytes(cand.raw)
    print(f"w_branch_canon: rewrote {len(fixed)} diamond(s) at "
          + ", ".join(f"0x{i * 4:X}" for i in fixed))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
