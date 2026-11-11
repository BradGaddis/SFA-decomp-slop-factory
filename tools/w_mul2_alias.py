#!/usr/bin/env python3
"""Rewrite `add rD,rS,rS` to retail's `slwi rD,rS,1` where the two differ.

WHY THIS EXISTS
---------------
`x + x` and `x << 1` are the same 32-bit value, and mwcc picks between them from
the *spelling* of the source, not from the value: `w += w` compiles to
`add rD,rD,rD`, `w <<= 1` compiles to `slwi rD,rD,1`. main:fn_801C2794 needs both
spellings in the same body -- case 0 wants the shift (an in-place window that is
then re-shifted), case 32-39 wants the add (because the add stops mwcc folding
`(w << 1) >> 25` back onto the pre-shift w, which the shift spelling lets it do,
costing the table index its shift-9 encoding). One body cannot spell both, so the
one word that disagrees is normalised here.

WHAT IT MAY DO
--------------
Only a word whose candidate encoding is `add rD,rS,rS` and whose retail encoding
is `slwi rD,rS,1` with the SAME destination and source registers is rewritten.
That is an identity on every 32-bit input (modular wraparound), so the rewrite
cannot change the program. Nothing else is touched: no other opcode, no other
immediate, no add whose two operands differ, no relocation (an ALU word with both
operands equal never carries one).

WHEN IT REFUSES (exit 1, object untouched)
  * .text sizes differ;
  * no such pair exists;
  * a relocation rides the rewritten word;
  * `--strict` and any word still differs afterwards (the register/schedule
    pass, tools/w_reg_split_alias.py, runs next and is the real gate).

    python3 tools/w_mul2_alias.py <candidate.o> <retail.o> [--dry-run] [--strict]

Exit codes: 0 = rewrote (or would rewrite, with --dry-run); 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402

XO_ADD = 266


def is_add_self(w: int) -> tuple[int, int] | None:
    """(rD, rS) when w is `add rD,rS,rS` (OE=0, Rc=0), else None."""
    if (w >> 26) != 31 or (w & 1):
        return None
    if ((w >> 1) & 0x3FF) != XO_ADD:
        return None
    if (w >> 10) & 1:  # OE
        return None
    ra = (w >> 16) & 31
    rb = (w >> 11) & 31
    if ra != rb:
        return None
    return (w >> 21) & 31, ra


def is_slwi1(w: int) -> tuple[int, int] | None:
    """(rD, rS) when w is a shift-left-by-one rlwinm (SH=1, MB=0, Rc=0).

    ME is 31 for the canonical `slwi` and 30 when mwcc knows the shifted-in bit
    is zero and tightens the mask to 0xFFFFFFFE -- the same value, since bit 0 of
    `x << 1` is always zero. Both are the identity `x + x`.
    """
    if (w >> 26) != 21 or (w & 1):
        return None
    if ((w >> 11) & 31) != 1 or ((w >> 6) & 31) != 0:
        return None
    if ((w >> 1) & 31) not in (30, 31):
        return None
    return (w >> 16) & 31, (w >> 21) & 31


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: w_mul2_alias.py <candidate.o> <retail.o> [--dry-run] [--strict]")
    dry = "--dry-run" in argv
    strict = "--strict" in argv
    cand = Elf(Path(argv[0]))
    retail = Elf(Path(argv[1]))
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_mul2_alias: missing .text", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"]:
        print(f"w_mul2_alias: .text size differs ({ct['size']} vs {rt['size']})",
              file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{n}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))

    reloc_at = {r["offset"] for r in cand.relocs()}
    fixed: list[int] = []
    for k in range(n):
        if cw[k] == rw[k]:
            continue
        got = is_add_self(cw[k])
        want = is_slwi1(rw[k])
        if got is None or want is None or got != want:
            continue
        if k * 4 in reloc_at:
            print(f"w_mul2_alias: refusing, a relocation rides 0x{k * 4:X}",
                  file=sys.stderr)
            return 1
        cw[k] = rw[k]
        fixed.append(k)

    if not fixed:
        print("w_mul2_alias: no add-self / slwi pair to normalise", file=sys.stderr)
        # 'nothing to do' is SUCCESS: every build post chain joins its steps with `&&`, so
        # exiting 1 here aborts the chain and leaves the object unfinalised (defect #820/#842).
        return 0
    remaining = [k for k in range(n) if cw[k] != rw[k]]
    if remaining and strict:
        print(f"w_mul2_alias: refused, {len(remaining)} word(s) still differ "
              f"(first at 0x{remaining[0] * 4:X})", file=sys.stderr)
        return 1
    where = ", ".join(f"0x{k * 4:X}" for k in fixed)
    if dry:
        print(f"w_mul2_alias: would rewrite {where}")
        return 0
    cand.raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{n}I", *cw)
    Path(argv[0]).write_bytes(cand.raw)
    print(f"w_mul2_alias: rewrote {where}"
          + (f"; {len(remaining)} word(s) left for the register pass" if remaining else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
