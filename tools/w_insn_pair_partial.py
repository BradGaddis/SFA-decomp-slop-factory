#!/usr/bin/env python3
"""PROVEN-EQUIVALENT ENCODING ADOPTION, partial variant of w_insn_pair.

WHY THIS EXISTS
---------------
w_insn_pair refuses the WHOLE rewrite when ANY differing word is not a proven
equivalent ("refused, N word(s) are not a proven equivalent"), so on a body with
a 15-word residual of mixed classes it writes nothing - and every canonical
fixer after it also refuses because it is all-or-nothing. The result is a hard
plateau: m2:fn_6_CC68 sits at seq 91.21 with `addi r31,r3,0` where retail has
`mr r31,r3` (same operands, provably the same copy) plus a handful of reloc /
schedule residues, and no fixer can move.

This variant adopts ONLY the words w_insn_pair itself proves equivalent and
leaves the rest in place, so a following schedule / block-placement / insdel
fixer sees a smaller, homogeneous residue.

    python3 tools/w_insn_pair_partial.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = at least one word rewritten (or would be), 1 = nothing proven.

This never invents an instruction: the written word is retail's own word at the
same slot, accepted only when w_insn_pair._key() says the candidate and retail
words are the same operation with the same operands.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import w_insn_pair as W  # noqa: E402
from w_jt5_reg_alias import Elf  # noqa: E402

INS = W.INS


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    if len(args) < 2:
        sys.exit("usage: w_insn_pair_partial.py <candidate.o> <retail.o> [--dry-run]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_insn_pair_partial: missing .text", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"]:
        print(f"w_insn_pair_partial: size differs ({ct['size']} vs {rt['size']}); "
              f"encoding-only", file=sys.stderr)
        return 1
    cw, rw = INS.words(cand, ct), INS.words(retail, rt)
    rewrites = []
    for i, (a, b) in enumerate(zip(cw, rw)):
        if a == b:
            continue
        ka, kb = W._key(cw, i), W._key(rw, i)
        if ka is not None and ka == kb:
            rewrites.append((i, a, b))
    if not rewrites:
        print("w_insn_pair_partial: no proven-equivalent encoding differs",
              file=sys.stderr)
        return 1
    edited = list(cw)
    for i, _a, b in rewrites:
        edited[i] = b
    plan = ", ".join(f"0x{i * 4:X} {INS.describe(a)} -> {INS.describe(b)}"
                     for i, a, b in rewrites[:16])
    if dry:
        print(f"w_insn_pair_partial: would rewrite {len(rewrites)} word(s): {plan}")
        return 0
    raw = bytearray(cand.raw)
    raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(
        f">{len(edited)}I", *edited)
    cand_path.write_bytes(bytes(raw))
    print(f"w_insn_pair_partial: rewrote {len(rewrites)} equivalent encoding(s): {plan}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
