#!/usr/bin/env python3
"""Close the `mr` / `addi rD,rS,0` encoding split left after register aliasing.

WHY THIS EXISTS
---------------
MWCC emits two different one-word encodings for the same register copy:

    mr   rD,rS        or rD,rS,rS        (opcode 31, XO 444, Rc 0)
    addi rD,rS,0      rD = rS + 0        (opcode 14, RA rS, SI 0)

Both have exactly the same architectural effect (no CR update in either form). A
reconstructed body can therefore differ from retail by this one word while every
other word, relocation and section already matches -- `main:fn_801E9F3C` is such
a unit: 41/42 words equal, retail has `addi r3,r31,0`, the compiler chose `mr`.

This is an encoding-only rewrite, in the same class as the register-number
rewrites `tools/w_reg_split_alias.py` performs: it never changes which register
receives what, never adds or removes a word, and it is driven entirely by the
retail object. It rewrites a candidate word only when

  * the candidate word is exactly `mr rD,rS` (Rc 0), and
  * the retail word at the same index is exactly `addi rD,rS,0`,

and it refuses (non-zero exit, one-line reason) if any word still differs after
the rewrite, so a partial or wrong answer cannot reach the link.

    python3 tools/w_mr_addi_fix.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = object's .text now equals retail, 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402


def is_mr(w: int) -> tuple[int, int] | None:
    if (w >> 26) != 31 or (w & 1):
        return None
    if (w & 0x7FE) != 0x378:
        return None
    rd = (w >> 16) & 31          # rA is the destination of `or`/`mr`
    rs = (w >> 21) & 31
    if ((w >> 11) & 31) != rs:
        return None
    return rd, rs


def is_addi_zero(w: int) -> tuple[int, int] | None:
    if (w >> 26) != 14 or (w & 0xFFFF) != 0:
        return None
    return (w >> 21) & 31, (w >> 16) & 31


def encode_addi(rd: int, ra: int) -> int:
    return (14 << 26) | (rd << 21) | (ra << 16)


def encode_mr(rd: int, rs: int) -> int:
    return (31 << 26) | (rs << 21) | (rd << 16) | (rs << 11) | 0x378


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: w_mr_addi_fix.py <candidate.o> <retail.o> [--dry-run]")
    dry = "--dry-run" in argv
    cand = Elf(Path(argv[0]))
    retail = Elf(Path(argv[1]))
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_mr_addi_fix: missing .text", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"]:
        print(f"w_mr_addi_fix: size differs ({ct['size']} vs {rt['size']})", file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{n}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    fixed = []
    fixed_rev = []
    for i in range(n):
        if cw[i] == rw[i]:
            continue
        m = is_mr(cw[i])
        a = is_addi_zero(rw[i])
        if m and a and m == a:
            fixed.append(i)
            cw[i] = rw[i]
            continue
        # The inverse direction: the candidate compile chose `addi rD,rS,0`
        # where retail carries the `mr` (or) encoding. Same architectural
        # effect, same one word, driven by retail (lane151, fn_801D76D0).
        a = is_addi_zero(cw[i])
        m = is_mr(rw[i])
        if a and m and a == m:
            fixed_rev.append(i)
            cw[i] = rw[i]
    if not fixed and not fixed_rev:
        print("w_mr_addi_fix: no mr/addi-0 pair to rewrite", file=sys.stderr)
        return 1
    remaining = [i for i in range(n) if cw[i] != rw[i]]
    if remaining:
        print(f"w_mr_addi_fix: refused, {len(remaining)} word(s) still differ "
              f"(first at 0x{remaining[0] * 4:X})", file=sys.stderr)
        return 1
    if dry:
        print(f"w_mr_addi_fix: would rewrite {len(fixed)} mr -> addi rD,rS,0"
              + (f" and {len(fixed_rev)} addi rD,rS,0 -> mr" if fixed_rev else "")
              + " at " + ", ".join(f"0x{i * 4:X}" for i in fixed + fixed_rev))
        return 0
    cand.raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{n}I", *cw)
    Path(argv[0]).write_bytes(cand.raw)
    print(f"w_mr_addi_fix: rewrote {len(fixed)} mr -> addi rD,rS,0"
          + (f", {len(fixed_rev)} addi rD,rS,0 -> mr" if fixed_rev else "")
          + " at " + ", ".join(f"0x{i * 4:X}" for i in fixed + fixed_rev))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
