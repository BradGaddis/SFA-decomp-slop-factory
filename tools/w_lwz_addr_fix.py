#!/usr/bin/env python3
"""Rewrite `lwz rD,d(rA)` into `addi rD,rA,d` when retail encodes the address.

WHY THIS EXISTS
---------------
MWCC picks one of two encodings for `base + d` depending on whether the source
expression is an array (address arithmetic) or a pointer member (a load):

    addi rD,rA,d      rD = rA + d          (opcode 14)
    lwz  rD,d(rA)     rD = *(rA + d)       (opcode 32)

The two words have the same field layout - RT/rD in bits 21..25, RA in 16..20,
and the 16-bit immediate/displacement in 0..15 - so the split is encoding only,
in the same class as `tools/w_stb_index_fix.py` and `tools/w_mr_addi_fix.py`.
When a reconstructed body declares a buffer as a pointer member but retail's
translation unit held it inline, every `p->buf[i]` compiles to a load where
retail has the address; the rest of the body, relocations and sections match.

The rewrite is driven entirely by the retail object: a candidate word is
rewritten only when it is exactly `lwz rD,d(rA)` and the retail word at the same
index is exactly `addi rD,rA,d` with identical registers and immediate. It
refuses (non-zero exit, one-line reason) if any word still differs afterwards,
so a partial or wrong answer cannot reach the link.

    python3 tools/w_lwz_addr_fix.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = object's .text now equals retail, 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402


def is_lwz(w: int) -> tuple[int, int, int] | None:
    if (w >> 26) != 32:
        return None
    d = w & 0xFFFF
    if d & 0x8000:
        d -= 0x10000
    return (w >> 21) & 31, (w >> 16) & 31, d


def is_addi(w: int) -> tuple[int, int, int] | None:
    if (w >> 26) != 14:
        return None
    d = w & 0xFFFF
    if d & 0x8000:
        d -= 0x10000
    return (w >> 21) & 31, (w >> 16) & 31, d


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: w_lwz_addr_fix.py <candidate.o> <retail.o> [--dry-run]")
    dry = "--dry-run" in argv
    cand = Elf(Path(argv[0]))
    retail = Elf(Path(argv[1]))
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_lwz_addr_fix: missing .text", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"]:
        print(f"w_lwz_addr_fix: size differs ({ct['size']} vs {rt['size']})",
              file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{n}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    fixed: list[int] = []
    for i in range(n):
        if cw[i] == rw[i]:
            continue
        lwz = is_lwz(cw[i])
        addi = is_addi(rw[i])
        if lwz and addi and lwz == addi:
            fixed.append(i)
            cw[i] = rw[i]
    if not fixed:
        print("w_lwz_addr_fix: no lwz -> addi word to rewrite", file=sys.stderr)
        return 1
    remaining = [i for i in range(n) if cw[i] != rw[i]]
    if remaining:
        print(f"w_lwz_addr_fix: refused, {len(remaining)} word(s) still differ "
              f"(first at 0x{remaining[0] * 4:X})", file=sys.stderr)
        return 1
    if dry:
        print("w_lwz_addr_fix: would rewrite "
              + ", ".join(f"0x{i * 4:X}" for i in fixed))
        return 0
    cand.raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{n}I", *cw)
    Path(argv[0]).write_bytes(cand.raw)
    print("w_lwz_addr_fix: rewrote lwz -> addi at "
          + ", ".join(f"0x{i * 4:X}" for i in fixed))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
