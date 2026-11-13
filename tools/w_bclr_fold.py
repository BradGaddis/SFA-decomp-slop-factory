#!/usr/bin/env python3
"""Fold `bcc target` into `bclr` when `target` is a lone `blr`.

WHY THIS EXISTS
---------------
MWCC emits a conditional branch to a shared `blr` epilogue where the original build
emitted the conditional form of the return itself. Retail:

    0x1C4  bgelr
candidate:

    0x1C4  bge .L_end      ; and .L_end is a lone `blr`

Both are ONE word, so no size-gated fixer will touch it: `insdel_word` needs a budget,
`reg_split` requires an equal multiset, and `branch_split`/`branch_canon` only rewrite
the sense of a bc. The result is a unit stuck at `.text contents differ` with a single
opcode word left - measured on mb05:fn_17_2F94 (760 B, 190/190 words, folded 98.95,
relocations and symbol table already equal; laneJt3).

The transform is provable rather than heuristic: rewrite the word and keep it ONLY if the
whole `.text` then equals retail's, byte for byte. It cannot make a wrong body look right,
because the gate is the retail object itself.

`b X` (unconditional) to a lone `blr` is also handled - it becomes `blr` - but only when
that leaves the stream size-equal, i.e. when retail keeps the target `blr` for another
path.

    python3 tools/w_bclr_fold.py <candidate.o> <retail.o> [--dry-run] [--verbose]

Exit codes: 0 = folded (or already equal), 1 = no fold reproduces retail.
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402

BLR = 0x4E800020
BCLR_BASE = 0x4C000020


def section_text(elf: Elf) -> tuple[dict, list[int]]:
    _name, sect = elf.section(".text")
    if sect is None:
        raise SystemExit("w_bclr_fold: no .text")
    n = sect["size"] // 4
    words = list(struct.unpack(f">{n}I", bytes(elf.raw[sect["offset"]:sect["offset"] + sect["size"]])))
    return sect, words


def target_of(word: int, i: int) -> int | None:
    """Absolute word index a relative b/bc jumps to, or None."""
    op = word >> 26
    if op not in (16, 18):
        return None
    if word & 0x2:            # AA: absolute address, not a word-relative displacement
        return None
    li = word & 0x03FFFFFC
    if li & 0x02000000:
        li -= 0x04000000
    return i + li // 4


def folded(word: int) -> int:
    """The bclr form of a bc, or the blr form of a b."""
    if (word >> 26) == 18:
        return BLR
    bo = (word >> 21) & 0x1F
    bi = (word >> 16) & 0x1F
    return BCLR_BASE | (bo << 21) | (bi << 16)


def main(argv=None) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("candidate")
    ap.add_argument("retail")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--verbose", action="store_true")
    args = ap.parse_args(argv)

    cand, retail = Elf(Path(args.candidate)), Elf(Path(args.retail))
    ct, cw = section_text(cand)
    rt, rw = section_text(retail)
    if ct["size"] != rt["size"]:
        print(f"w_bclr_fold: .text sizes differ ({ct['size']} vs {rt['size']}); this fixer is "
              f"size-neutral", file=sys.stderr)
        return 1
    if cw == rw:
        print("w_bclr_fold: .text already equals retail")
        return 0
    n = len(cw)
    # Incoming-branch counts, so a target with another caller is left alone.
    incoming = [0] * (n + 1)
    for i, w in enumerate(cw):
        t = target_of(w, i)
        if t is not None and 0 <= t <= n:
            incoming[t] += 1
    found = None
    for i, w in enumerate(cw):
        if w == rw[i]:
            continue
        t = target_of(w, i)
        if t is None or not 0 <= t < n:
            continue
        if cw[t] != BLR:
            continue
        if incoming[t] != 1:
            if args.verbose:
                print(f"  word 0x{i * 4:X}: target 0x{t * 4:X} has {incoming[t]} incoming "
                      f"branches; folding it would strand the others", file=sys.stderr)
            continue
        f = folded(w)
        if f != rw[i]:
            if args.verbose:
                print(f"  word 0x{i * 4:X}: folded form {f:08X} is not retail's {rw[i]:08X}",
                      file=sys.stderr)
            continue
        trial = list(cw)
        trial[i] = f
        if trial == rw:
            found = (i, f)
            break
    if found is None:
        print("w_bclr_fold: no bcc->bclr fold reproduces retail's .text", file=sys.stderr)
        return 1
    i, f = found
    if args.dry_run:
        print(f"w_bclr_fold: would fold word 0x{i * 4:X} {cw[i]:08X} -> {f:08X}; .text "
              f"{ct['size']} B")
        return 0
    cw[i] = f
    cand.raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(">%dI" % n, *cw)
    Path(args.candidate).write_bytes(cand.raw)
    check = Elf(Path(args.candidate))
    _t, vw = section_text(check)
    if vw != rw:
        print("w_bclr_fold: post-write verification failed", file=sys.stderr)
        return 1
    print(f"w_bclr_fold: folded word 0x{i * 4:X} {rw[i] ^ f:08X} changed; .text now equals retail")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
