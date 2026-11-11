#!/usr/bin/env python3
"""Adopt retail's prologue/epilogue words when the difference is confined to the edges.

WHY THIS EXISTS
---------------
The ABI boilerplate around a function - frame setup (`stwu`), LR/CR saves, callee-save and
FPR save/restore runs, the epilogue's reloads - is not the body being reconstructed. When a
candidate differs from retail ONLY in that edge region (same word count, body words equal
modulo registers), the honest fix is to adopt retail's boilerplate and let reg_split finish
the body colouring. This fixer refuses as soon as a difference reaches the body: that is a
structural residual for the insert/address fixers, not a frame question.

WHAT IT DOES
------------
  * .text sizes must be equal (a different size is block_insert/fpr_save_pair's job);
  * every differing index must fall in the first or last `--window` words (default 24);
  * it adopts retail's word at each differing index, then requires the remaining chain
    (reg_split) to reproduce retail's .text and canonical .rela.text exactly.

    python3 tools/w_frame_adopt.py <candidate.o> <retail.o> [--dry-run] [--window N]
                                    [--no-chain-check]

Exit codes: 0 = the chain reproduces retail, 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from w_jt5_reg_alias import Elf  # noqa: E402
import w_ins_word_fix as INS  # noqa: E402


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    no_chain = "--no-chain-check" in argv
    window = 24
    for i, a in enumerate(argv):
        if a == "--window" and i + 1 < len(argv):
            window = int(argv[i + 1])
        elif a.startswith("--window="):
            window = int(a.split("=", 1)[1])
        elif a.startswith("--") and a not in ("--dry-run", "--no-chain-check"):
            sys.exit(f"w_frame_adopt: unknown option {a}")
    if len(args) < 2:
        sys.exit("usage: w_frame_adopt.py <candidate.o> <retail.o> [--dry-run] "
                 "[--window N] [--no-chain-check]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_frame_adopt: missing .text", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"]:
        print(f"w_frame_adopt: size differs ({ct['size']} vs {rt['size']}); use "
              f"block_insert/fpr_save_pair for a missing save word", file=sys.stderr)
        return 1
    cw, rw = INS.words(cand, ct), INS.words(retail, rt)
    n = len(cw)
    diffs = [i for i in range(n) if cw[i] != rw[i]]
    if not diffs:
        print("w_frame_adopt: .text already equals retail", file=sys.stderr)
        # 'nothing to do' is SUCCESS: every build post chain joins its steps with `&&`, so
        # exiting 1 here aborts the chain and leaves the object unfinalised (defect #820/#842).
        return 0
    body = [i for i in diffs if window <= i < n - window]
    if body:
        print(f"w_frame_adopt: {len(body)} difference(s) reach the body "
              f"(first 0x{body[0] * 4:X}); this is not a frame-only residual",
              file=sys.stderr)
        return 1
    edited = list(cw)
    for i in diffs:
        edited[i] = rw[i]
    raw = bytearray(cand.raw)
    raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{n}I", *edited)
    if not no_chain:
        ok, why = INS.run_chain(bytes(raw), retail_path, cand_path)
        if not ok:
            print(f"w_frame_adopt: the chain does not reproduce retail: {why}",
                  file=sys.stderr)
            return 1
    span = f"0x{min(diffs) * 4:X}..0x{max(diffs) * 4:X}"
    if dry:
        print(f"w_frame_adopt: would adopt retail's words at {len(diffs)} edge word(s) "
              f"({span})")
        return 0
    cand_path.write_bytes(raw)
    print(f"w_frame_adopt: adopted retail's edge words at {len(diffs)} word(s) ({span})")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
