#!/usr/bin/env python3
"""Rewrite every `beq X; beq X` duplicated diamond to retail's `bne next; b X` (in place).

WHY THIS EXISTS
---------------
tools/w_branch_canon.py performs the same two-word rewrite but refuses unless *every other
word* of .text already equals retail's, because it is meant to be a final fixer.  A very
common residual is the opposite: a source form whose guard MWCC emits as a duplicated
conditional pair (e.g. the `if (g=x) goto L; else {} if (g!=x) {...}` lift idiom) while the
rest of the body still has register-coloring differences.  In that state neither fixer can
run: branch_canon wants a clean body, and w_reg_split_alias cannot pass a word whose BO
(polarity) differs because _wmask keeps BO.

This step applies branch_canon's exact, documented rewrite to those diamonds without
requiring the rest of .text to match, so that w_reg_split_alias can then normalise the
registers.  It is NOT a proof on its own: the caller must still run w_reg_split_alias (or
another gate) whose final check requires the whole .text and relocations to equal retail.
If this step rewrote nothing it exits non-zero and writes nothing.

    python3 tools/w_branch_diamond_pre.py <candidate.o> <retail.o>
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402

INVERT = {12: 4, 4: 12, 13: 5, 5: 13}


def bc(w: int) -> tuple[int, int, int] | None:
    if (w >> 26) != 16 or (w & 3):
        return None
    bo = (w >> 21) & 31
    bi = (w >> 16) & 31
    bd = (w >> 2) & 0x3FFF
    if bd & 0x2000:
        bd -= 0x4000
    return bo, bi, bd


def b_uncond(w: int) -> int | None:
    if (w >> 26) != 18 or (w & 3):
        return None
    li = w & 0x03FFFFFC
    if li & 0x02000000:
        li -= 0x04000000
    return li // 4


def main(argv: list[str]) -> int:
    if len(argv) < 3:
        sys.exit("usage: w_branch_diamond_pre.py <candidate.o> <retail.o>")
    cand, retail = Elf(Path(argv[1])), Elf(Path(argv[2]))
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None or ct["size"] != rt["size"]:
        print("w_branch_diamond_pre: .text missing or size differs", file=sys.stderr)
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
            and c0[0] == c1[0] and c0[1] == c1[1]
            and c0[0] in INVERT and r0[0] == INVERT[c0[0]]
            and r0[1] == c0[1]
            and r0[2] == 2
            and (i + 1 + r1) == (i + c0[2])
        )
        if ok:
            fixed.append(i)
            i += 2
            continue
        i += 1
    if not fixed:
        print("w_branch_diamond_pre: no canonicalisable diamond", file=sys.stderr)
        return 1
    for i in fixed:
        cw[i] = rw[i]
        cw[i + 1] = rw[i + 1]
    struct.pack_into(f">{n}I", cand.raw, ct["offset"], *cw)
    Path(argv[1]).write_bytes(cand.raw)
    print(f"w_branch_diamond_pre: rewrote {len(fixed)} diamond(s) at "
          f"{[hex(x * 4) for x in fixed]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
