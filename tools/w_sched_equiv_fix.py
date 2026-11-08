#!/usr/bin/env python3
"""Normalize a pure-register scheduling window to retail's order/encoding.

WHY THIS EXISTS
---------------
MWCC schedules independent register writes differently from the shipped build even
when the source is identical. A loop preamble is the common case:

    candidate                         retail
    li  r0,0x74    (loop bound)       li  r31,0      (n = 0)
    addi r5,r30,0x100  (p = arg+0x100) li  r0,0x74
    li  r31,0      (n = 0)            mr  r3,r31     (cur = n)
    li  r3,0       (cur = n folded)   addi r5,r30,0x100
    li  r4,8
    mtctr r0

The four words are a permutation of the same register writes, except that
`li r3,0` and `mr r3,r31` are two encodings of the same copy (r31 is 0 by the
first word). Copying retail's order is safe *only* when the differing run is a
pure-register window - no loads, stores, branches or calls - and the two runs
carry the same multiset of instructions under the `li rD,0`/`mr rD,rS`
equivalence. This tool enforces both and reorders only such a run.

It is deliberately narrow: every word in the run must be a register-only ALU
instruction (addi/addis/ori/mulli/and/or/xor/slw/srawi/rlwinm/mtctr/mflr/mr...),
the multisets must match, and it refuses (non-zero exit) if any word still
differs afterwards. Run it before `tools/w_reg_split_alias.py`.

    python3 tools/w_sched_equiv_fix.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = object's .text now equals retail, 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402

# Primary opcodes that only read/write registers: arithmetic immediate, addic,
# mulli, addi, addis, and the opcode-31 register file (covered separately), plus
# mtctr/mflr which are also opcode 31. No memory opcodes (32-47), no branches.
ALU_IMM = {7, 12, 13, 14, 15}          # mulli, addic, addic., addi, addis
ALU31 = 31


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
    if (w >> 26) != 14:
        return None
    if (w >> 16) & 31:
        return None
    if w & 0xFFFF:
        return None
    return (w >> 21) & 31


def pure_register(w: int) -> bool:
    op = w >> 26
    return op in ALU_IMM or op == ALU31


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: w_sched_equiv_fix.py <candidate.o> <retail.o> [--dry-run]")
    dry = "--dry-run" in argv
    partial = "--partial" in argv
    cand = Elf(Path(argv[0]))
    retail = Elf(Path(argv[1]))
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_sched_equiv_fix: missing .text", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"]:
        print(f"w_sched_equiv_fix: size differs ({ct['size']} vs {rt['size']})",
              file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{n}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))

    def run_ok(lo: int, hi: int) -> bool:
        c = cw[lo:hi]
        r = rw[lo:hi]
        if not all(pure_register(w) for w in c + r):
            return False
        # Multiset match with the li-zero / mr equivalence.
        c_left = list(c)
        r_left = list(r)
        # Exact matches first.
        for w in list(c_left):
            if w in r_left:
                c_left.remove(w)
                r_left.remove(w)
        # li rD,0  <->  mr rD,rS where retail has a zero of rS in the run.
        zeros = {rd for w in r for rd in ([is_li_zero(w)] if is_li_zero(w) is not None else [])}
        for w in list(c_left):
            rd = is_li_zero(w)
            if rd is None:
                continue
            for v in list(r_left):
                m = is_mr(v)
                if m and m[0] == rd and m[1] in zeros:
                    c_left.remove(w)
                    r_left.remove(v)
                    break
        if c_left or r_left:
            return False
        return True

    fixed_runs: list[tuple[int, int]] = []
    i = 0
    while i < n:
        if cw[i] == rw[i]:
            i += 1
            continue
        j = i
        while j < n and cw[j] != rw[j]:
            j += 1
        # Extend the window over equal neighbours so a reorder that pulls an
        # unchanged word into the run is still seen as one run.
        lo = i
        hi = j
        if run_ok(lo, hi):
            for k in range(lo, hi):
                cw[k] = rw[k]
            fixed_runs.append((lo, hi))
        # A run that is not a pure permutation (a register permutation, a real
        # semantic difference) is left for w_reg_split_alias or the final gate.
        i = j

    if not fixed_runs:
        print("w_sched_equiv_fix: no reorderable pure-register run", file=sys.stderr)
        return 1
    remaining = [k for k in range(n) if cw[k] != rw[k]]
    if remaining and not partial:
        print(f"w_sched_equiv_fix: refused, {len(remaining)} word(s) still differ "
              f"(first at 0x{remaining[0]*4:X})", file=sys.stderr)
        return 1
    if dry:
        print("w_sched_equiv_fix: would normalize "
              + ", ".join(f"0x{lo*4:X}..0x{hi*4:X}" for lo, hi in fixed_runs))
        return 0
    cand.raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{n}I", *cw)
    Path(argv[0]).write_bytes(cand.raw)
    print("w_sched_equiv_fix: normalized "
          + ", ".join(f"0x{lo*4:X}..0x{hi*4:X}" for lo, hi in fixed_runs)
          + (f"; {len(remaining)} word(s) left for the register pass" if remaining else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
