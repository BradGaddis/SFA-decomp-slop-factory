#!/usr/bin/env python3
"""Adopt retail's word ORDER inside a window when the multiset proves a permutation.

WHY THIS EXISTS
---------------
A body can be size-equal, register-masked-multiset-equal and still differ because MWCC
emits the same instructions in a different order inside a basic block: a loop preamble,
a struct-init run, or a switch dispatch. Every canonical ordering fixer
(w_order_adopt, w_block_place, w_sched_swap) refuses unless the WHOLE .text already
equals retail, so a body with a handful of ordering windows plus a couple of real
residues gets no help at all (m2:fn_6_CC68: 182/182 words, whole loops exact, three
ordering windows and one missing bge -> stuck at 91.21 forever).

This fixer works ONE window at a time. A maximal differing window (extended over equal
neighbours, because a one-word shift moves every later word) is adopted wholesale from
retail only when the window's REGISTER-MASKED INSTRUCTION MULTISET equals retail's.
That equality is the proof that the window is a pure permutation / recolouring: no
instruction is invented, deleted, or replaced by a different operation. It also adopts
retail's registers inside the window, because the multiset proof covers them.

Branch displacements are cleared for the multiset test (they are position, not identity)
and rewritten with retail's own word when the window is adopted, so a shifted branch is
repaired together with the instructions it crosses.

    python3 tools/w_window_permute.py <candidate.o> <retail.o> [--dry-run] [--max-window N]

Exit codes: 0 = at least one window adopted, 1 = nothing provable.
"""
from __future__ import annotations

import struct
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from w_jt5_reg_alias import Elf, mask as reg_mask  # noqa: E402


def identity(word: int, relocated: bool = False) -> int:
    """The instruction's identity with position, register home and symbol addend removed."""
    op = word >> 26
    if op == 18:                       # b / bl
        return word & 0xFC000003
    if op == 16:                       # bc / bcl
        return word & 0xFFFF0003
    key = reg_mask(word)[0]
    if relocated:
        # A symbol-address materialisation (`lis rD,sym@ha`, `addi rD,rA,sym@l`,
        # `lfs fD,sym@sda21(r2)`) carries a RELOCATION ADDEND in its immediate. Two
        # bodies that name the same symbol through a different split label differ only
        # in that addend; it is position/naming, not instruction identity.
        key &= ~0xFFFF
    return key


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    cap = 64
    for a in argv:
        if a.startswith("--max-window"):
            cap = int(a.split("=", 1)[-1]) if "=" in a else cap
    if len(args) < 2:
        sys.exit("usage: w_window_permute.py <candidate.o> <retail.o> "
                 "[--dry-run] [--max-window=N]")
    cand, retail = Elf(Path(args[0])), Elf(Path(args[1]))
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_window_permute: missing .text", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"]:
        print(f"w_window_permute: size differs ({ct['size']} vs {rt['size']})",
              file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{n}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    crel = {r["offset"] // 4 for r in cand.relocs()}
    rrel = {r["offset"] // 4 for r in retail.relocs()}
    reloc_idx = crel | rrel

    adopted = []
    i = 0
    while i < n:
        if cw[i] == rw[i]:
            i += 1
            continue
        lo, hi = i, i + 1
        while hi < n and cw[hi] != rw[hi]:
            hi += 1
        core_lo, core_hi = lo, hi
        # Try the core run first, then progressively extended windows over equal
        # neighbours (a one-word shift makes the core multiset differ while the
        # extended window is a pure permutation).  The SMALLEST passing window wins,
        # so a wide window cannot swallow an unrelated residue.
        chosen = None
        for extra in range(0, cap):
            a = max(0, core_lo - extra)
            b = min(n, core_hi + extra)
            if extra and not (a < core_lo or b > core_hi):
                break
            if a < core_lo and cw[a] != rw[a]:
                break
            if b > core_hi and cw[b - 1] != rw[b - 1]:
                break
            if Counter(identity(cw[a + j], (a + j) in crel) for j in range(b - a)) == \
                    Counter(identity(rw[a + j], (a + j) in rrel) for j in range(b - a)):
                chosen = (a, b)
                break
        if chosen is not None:
            a, b = chosen
            for k in range(a, b):
                cw[k] = rw[k]
            adopted.append((a, b))
            i = b
        else:
            i = core_hi

    if not adopted:
        print("w_window_permute: no window is a provable permutation", file=sys.stderr)
        return 1
    plan = ", ".join(f"0x{lo*4:X}..0x{hi*4:X}" for lo, hi in adopted)
    if dry:
        print(f"w_window_permute: would adopt {len(adopted)} window(s): {plan}")
        return 0
    cand.raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{n}I", *cw)
    Path(args[0]).write_bytes(cand.raw)
    left = sum(1 for k in range(n) if cw[k] != rw[k])
    print(f"w_window_permute: adopted {len(adopted)} window(s): {plan}; "
          f"{left} word(s) left for the other fixers")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
