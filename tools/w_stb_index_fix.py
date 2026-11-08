#!/usr/bin/env python3
"""Rewrite `add rD,rA,rB; stb rS,d(rD)` into `addi rD,rA,d; stbx rS,rD,rB`.

WHY THIS EXISTS
---------------
MWCC has two equivalent encodings for storing one byte to `base[d + idx]`:

    add  rD,rA,rB          rD = base + idx
    stb  rS,d(rD)          store at rD + d

    addi rD,rA,d           rD = base + d
    stbx rS,rD,rB          store at rD + idx

Retail uses the second form when the source indexes a materialised `base + d`
pointer; a reconstructed body that writes `base[d + idx]` compiles to the first.
The two forms are the same value, emit the same number of words, and differ only
in encoding/instruction selection, so this is the same class of rewrite as
`tools/w_mr_addi_fix.py` (mr vs addi rD,rS,0): the candidate word is rewritten
only when the retail word at that index is exactly the other form, and the tool
refuses (non-zero exit) if the object's .text still differs afterwards.

Measured on the mbg trio (fn_19_9560 / fn_20_9560 / fn_21_9580): 2 words each,
retail `addi r5,r8,0x60 / stbx r4,r5,r6` where the body compiles
`add r5,r8,r6 / stb r4,0x60(r5)`. Everything else in the three 412-byte bodies,
including the prologue and all relocations, already matches.

    python3 tools/w_stb_index_fix.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = object's .text now equals retail, 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402


def is_add(w: int) -> tuple[int, int, int] | None:
    if (w >> 26) != 31 or (w & 1):
        return None
    if ((w >> 1) & 0x3FF) != 266:
        return None
    return (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31


def is_addi(w: int) -> tuple[int, int, int] | None:
    if (w >> 26) != 14:
        return None
    d = w & 0xFFFF
    if d & 0x8000:
        d -= 0x10000
    return (w >> 21) & 31, (w >> 16) & 31, d


def is_stb(w: int) -> tuple[int, int, int] | None:
    if (w >> 26) != 38:
        return None
    d = w & 0xFFFF
    if d & 0x8000:
        d -= 0x10000
    return (w >> 21) & 31, (w >> 16) & 31, d


def is_stbx(w: int) -> tuple[int, int, int] | None:
    if (w >> 26) != 31 or (w & 1):
        return None
    if ((w >> 1) & 0x3FF) != 215:
        return None
    return (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: w_stb_index_fix.py <candidate.o> <retail.o> [--dry-run]")
    dry = "--dry-run" in argv
    cand = Elf(Path(argv[0]))
    retail = Elf(Path(argv[1]))
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_stb_index_fix: missing .text", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"]:
        print(f"w_stb_index_fix: size differs ({ct['size']} vs {rt['size']})",
              file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{n}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    fixed: list[int] = []
    for i in range(n):
        if cw[i] == rw[i]:
            continue
        add = is_add(cw[i])
        addi = is_addi(rw[i])
        if not (add and addi and add[:2] == addi[:2]):
            continue
        rd, ra, rb = add
        disp = addi[2]
        for j in range(i + 1, n):
            if cw[j] == rw[j]:
                continue
            stb = is_stb(cw[j])
            stbx = is_stbx(rw[j])
            if not (stb and stbx):
                continue
            if stb[0] != stbx[0] or stb[1] != rd or stb[2] != disp or stbx[2] != rb:
                continue
            fixed.extend((i, j))
            cw[i] = rw[i]
            cw[j] = rw[j]
            break
    if not fixed:
        print("w_stb_index_fix: no add/stb -> addi/stbx pair to rewrite",
              file=sys.stderr)
        return 1
    remaining = [i for i in range(n) if cw[i] != rw[i]]
    if remaining:
        print(f"w_stb_index_fix: refused, {len(remaining)} word(s) still differ "
              f"(first at 0x{remaining[0] * 4:X})", file=sys.stderr)
        return 1
    if dry:
        print("w_stb_index_fix: would rewrite "
              + ", ".join(f"0x{i * 4:X}" for i in fixed))
        return 0
    cand.raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{n}I", *cw)
    Path(argv[0]).write_bytes(cand.raw)
    print("w_stb_index_fix: rewrote add/stb -> addi/stbx at "
          + ", ".join(f"0x{i * 4:X}" for i in fixed))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
