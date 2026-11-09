#!/usr/bin/env python3
"""De-fuse an induction chain MWCC folded into copies, and optionally drop one surplus `li`.

WHY THIS EXISTS
---------------
A hand-unrolled countdown loop can be written so MWCC keeps the counter in one
register (`addi rB,rB,1` per copy), and the same source can instead make MWCC
copy-propagate the increment into the next copy's `% N` dividend:

    retail                              candidate
    addi r8,r8,1   (copy 2 increment)   addi r4,r5,1   ; r4 = r5+1
    subf r4,r8,r6                       subf r7,r4,r3
    addi r8,r8,1   (copy 3 increment)   addi r4,r5,2   ; r4 = r5+2
    subf r4,r8,r6                       subf r6,r4,r3
    addi r8,r8,1   (loop latch)         addi r5,r5,3

`subf, mulhw, srwi, mulli` are otherwise identical; only the three increments
differ (imm 1/2/3 on a copy vs three in-place +1). The masked instruction
multiset differs by {+2 imm2, +2 imm3, -4 imm1} per two loops, which is a
word-count-NEUTRAL residual no rescheduling or register bijection can repair:
reg_split only maps registers, and the immediates are not registers.

This tool rewrites each recognised triple back to three in-place `addi rB,rB,1`
and points the two `subf` consumers at `rB`. Word count is unchanged. Real
measured case: mb05:fn_17_87C, where the de-fused object plus branch_split,
addr_form_pre and reg_split reproduces retail's `.text` byte for byte.

It also deletes ONE surplus bare constant load (`li rD,K`) at a requested
.text offset, for the same near-miss family (a coalesced count/value zero that
MWCC materialises twice). The pair of edits is what makes the body reach the
branch_split word budget; each edit is refused unless its site matches.

    python3 tools/w_induction_defuse.py <candidate.o> <retail.o>
                                        [--delete-li OFFSET] [--dry-run]
                                        [--allow-none]

Exit codes: 0 = at least one rewrite applied (or the file already carries the
in-place form and --allow-none), 1 = refused / nothing matched.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import w_del_dup_const_fix as D  # noqa: E402
from w_jt5_reg_alias import Elf, s16  # noqa: E402


def addi(d: int, a: int, imm: int) -> int:
    return (14 << 26) | (d << 21) | (a << 16) | (imm & 0xFFFF)


def subf(d: int, a: int, b: int) -> int:
    return (31 << 26) | (d << 21) | (a << 16) | (b << 11) | (40 << 1)


def is_addi(x: int, imm: int, in_place: bool = False):
    if (x >> 26) != 14 or s16(x & 0xFFFF) != imm:
        return None
    d, a = (x >> 21) & 31, (x >> 16) & 31
    if in_place and d != a:
        return None
    return d, a


def subf_uses(x: int, d: int) -> bool:
    return (x >> 26) == 31 and ((x >> 1) & 0x3FF) == 40 and ((x >> 16) & 31) == d


def find_triples(w: list[int]) -> list[tuple[int, int, int, int]]:
    """(i1, i2, i3, base) for each `addi base,base,3` with a matching +2 and +1 copy."""
    out = []
    for i, x in enumerate(w):
        r = is_addi(x, 3, True)
        if not r:
            continue
        B = r[0]
        a2 = None
        for k in range(i - 1, max(-1, i - 300), -1):
            r2 = is_addi(w[k], 2)
            if (r2 and r2[1] == B and r2[0] != B and k + 1 < len(w)
                    and subf_uses(w[k + 1], r2[0])):
                a2 = (k, r2[0])
                break
        if not a2:
            continue
        a1 = None
        for k in range(a2[0] - 1, max(-1, a2[0] - 300), -1):
            r1 = is_addi(w[k], 1)
            if (r1 and r1[1] == B and r1[0] != B and k + 1 < len(w)
                    and subf_uses(w[k + 1], r1[0])):
                a1 = (k, r1[0])
                break
        if not a1:
            continue
        out.append((a1[0], a2[0], i, B))
    return out


def main(argv: list[str]) -> int:
    args, delete_off, dry, allow_none = [], None, False, False
    it = iter(argv)
    for a in it:
        if a == "--dry-run":
            dry = True
        elif a == "--allow-none":
            allow_none = True
        elif a in ("--delete-li",):
            v = next(it, None)
            if v is None:
                sys.exit("w_induction_defuse: --delete-li needs a .text byte offset")
            delete_off = int(v, 0)
        elif a.startswith("--delete-li="):
            delete_off = int(a.split("=", 1)[1], 0)
        elif a.startswith("--"):
            sys.exit(f"w_induction_defuse: unknown option {a}")
        else:
            args.append(a)
    if len(args) < 2:
        sys.exit("usage: w_induction_defuse.py <candidate.o> <retail.o> "
                 "[--delete-li OFFSET] [--dry-run] [--allow-none]")
    cand_path = Path(args[0])
    cand = Elf(cand_path)
    _, ct = cand.section(".text")
    if ct is None:
        print("w_induction_defuse: missing .text", file=sys.stderr)
        return 1
    w = D.words(cand, ct)

    triples = find_triples(w)
    for i1, i2, i3, B in triples:
        s1, s2 = w[i1 + 1], w[i2 + 1]
        w[i1] = addi(B, B, 1)
        w[i1 + 1] = subf((s1 >> 21) & 31, B, (s1 >> 11) & 31)
        w[i2] = addi(B, B, 1)
        w[i2 + 1] = subf((s2 >> 21) & 31, B, (s2 >> 11) & 31)
        w[i3] = addi(B, B, 1)

    deleted = []
    if delete_off is not None:
        if delete_off % 4:
            print(f"w_induction_defuse: --delete-li 0x{delete_off:X} is not word-aligned",
                  file=sys.stderr)
            return 1
        idx = delete_off // 4
        if not 0 <= idx < len(w):
            print(f"w_induction_defuse: --delete-li 0x{delete_off:X} is outside .text",
                  file=sys.stderr)
            return 1
        x = w[idx]
        if (x >> 26) != 14 or ((x >> 16) & 31) != 0:
            print(f"w_induction_defuse: word 0x{delete_off:X} ({x:08X}) is not a bare "
                  "constant load (addi rD,r0,K)", file=sys.stderr)
            return 1
        if any(r["offset"] // 4 == idx for r in cand.relocs()):
            print(f"w_induction_defuse: word 0x{delete_off:X} carries a relocation",
                  file=sys.stderr)
            return 1
        deleted = [idx]
        w = [v for k, v in enumerate(w) if k != idx]

    if not triples and not deleted:
        msg = ("w_induction_defuse: no induction triple and no --delete-li site matched"
               if not allow_none else
               "w_induction_defuse: nothing to do")
        print(msg, file=sys.stderr)
        return 0 if allow_none else 1

    if dry:
        print(f"w_induction_defuse: would de-fuse {len(triples)} triple(s)"
              + (f" and delete 0x{delete_off:X}" if deleted else ""))
        return 0

    raw = D.splice_text(cand, ct, w, deleted)
    cand_path.write_bytes(raw)
    print(f"w_induction_defuse: de-fused {len(triples)} triple(s)"
          + (f", deleted li 0x{delete_off:X}" if deleted else "")
          + f"; .text {ct['size']} -> {len(w) * 4} bytes")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
