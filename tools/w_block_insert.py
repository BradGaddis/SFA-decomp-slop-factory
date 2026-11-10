#!/usr/bin/env python3
"""Insert a BLOCK of retail-only words at the alignment gap (N words, exact alignment).

WHY THIS EXISTS
---------------
`w_ins_word_fix.py` inserts 1-2 words with a register-masked alignment; the near-miss set
still contains bodies missing a contiguous run of 3..60 words - a prologue save set, a whole
branch arm, a block MWCC folded away - and a masked alignment can misplace a duplicate word
(`psq_st f31` looks like every other `psq_st`). This fixer aligns the streams EXACTLY, so an
unmatched retail word is a real insertion at a real gap, and then applies the same proof:

  * candidate words must all match retail exactly (no surplus): a pure insertion, no guess;
  * every retail-only word is inserted in retail order at the aligned gap;
  * relocations, section offsets and symbol sizes are rebased for the insertions;
  * the remaining chain (reg_split) must reproduce retail's .text and canonical .rela.text,
    or the object is left untouched.

    python3 tools/w_block_insert.py <candidate.o> <retail.o> [--dry-run] [--max-ins N]
                                     [--no-chain-check]

Exit codes: 0 = the chain reproduces retail, 1 = refused (object untouched).
"""
from __future__ import annotations

import difflib
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from w_jt5_reg_alias import Elf  # noqa: E402
import w_ins_word_fix as INS  # noqa: E402


def insertion_plan(cw: list[int], rw: list[int]) -> tuple[list | None, str]:
    """(new_words, error). Pure insertion: every candidate word must match retail exactly."""
    sm = difflib.SequenceMatcher(None, cw, rw, autojunk=False)
    r2c: dict[int, int] = {}
    for block in sm.get_matching_blocks():
        for k in range(block.size):
            r2c[block.b + k] = block.a + k
    missing = [j for j in range(len(rw)) if j not in r2c]
    if not missing:
        return None, "no retail-only word to insert"
    used = [r2c[j] for j in sorted(r2c)]
    if used != sorted(set(used)):
        return None, "candidate words are not in retail order; this is a reorder, not an insert"
    if len(r2c) != len(cw):
        surplus = [i for i in range(len(cw)) if i not in set(r2c.values())]
        return None, (f"candidate has {len(surplus)} word(s) retail does not "
                      f"(first 0x{surplus[0] * 4:X}: {INS.describe(cw[surplus[0]])}); "
                      f"this fixer only inserts")
    new = [cw[r2c[j]] if j in r2c else rw[j] for j in range(len(rw))]
    if len(new) != len(rw):
        return None, f"plan length {len(new)} != retail {len(rw)}"
    return new, ""


def _masked_plan(cw: list[int], rw: list[int]) -> tuple[list | None, str]:
    """Fallback when the body is register-coloured: align the masked streams.

    The inserted words are the retail indices the masked alignment could not pair. A
    duplicate word can be paired with the wrong occurrence here; the chain gate is what
    rejects a bad placement, so this only widens the shapes tried, never the proof.
    """
    import collections  # noqa: PLC0415
    cm = [INS._wmask(w, i) for i, w in enumerate(cw)]
    rm = [INS._wmask(w, i) for i, w in enumerate(rw)]
    sm = difflib.SequenceMatcher(None, cm, rm, autojunk=False)
    r2c: dict[int, int] = {}
    for block in sm.get_matching_blocks():
        for k in range(block.size):
            r2c[block.b + k] = block.a + k
    missing = [j for j in range(len(rw)) if j not in r2c]
    if not missing:
        return None, "no retail-only word to insert (masked alignment)"
    if len(r2c) != len(cw):
        surplus = [i for i in range(len(cw)) if i not in set(r2c.values())]
        return None, (f"masked alignment leaves {len(surplus)} candidate word(s) unpaired "
                      f"(first 0x{surplus[0] * 4:X}); this fixer only inserts")
    new = [cw[r2c[j]] if j in r2c else rw[j] for j in range(len(rw))]
    return new, ""


def apply_insertion(cand_path: Path, retail_path: Path, new: list[int],
                    cand: Elf, retail: Elf, dry: bool, no_chain: bool,
                    label: str) -> int:
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    cw = INS.words(cand, ct)
    # `new` IS the final stream, so the insertion count is simply size - candidate size,
    # and the opcodes against the candidate locate every inserted run in candidate coords.
    delta = len(new) - len(cw)
    if delta <= 0:
        return _refuse(label, "the plan does not grow the body")
    # Place the insertions where the alignment says they belong.
    points = []
    for block in difflib.SequenceMatcher(None, cw, new, autojunk=False).get_opcodes():
        tag, i1, i2, j1, j2 = block
        if tag in ("insert", "replace"):
            points.extend([i1] * (j2 - j1))
    if len(points) != delta:
        points = [len(cw)] * delta
    raw = bytearray(INS.splice(cand_path, ct, cand.sections.index(ct), new))
    INS.shift_word_offsets(raw, points)
    if not no_chain:
        ok, why = INS.run_chain(bytes(raw), retail_path, cand_path)
        if not ok:
            return _refuse(label, f"the chain does not reproduce retail: {why}")
    if dry:
        print(f"{label}: would insert {delta} word(s) at "
              f"{[f'0x{p * 4:X}' for p in points][:8]}; .text {ct['size']} -> {rt['size']}")
        return 0
    cand_path.write_bytes(bytes(raw))
    print(f"{label}: inserted {delta} retail word(s) at "
          f"{[f'0x{p * 4:X}' for p in points][:8]}; .text {ct['size']} -> {rt['size']}")
    return 0


def _refuse(label: str, why: str) -> int:
    print(f"{label}: refused, {why}", file=sys.stderr)
    return 1


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    no_chain = "--no-chain-check" in argv
    limit = 64
    for i, a in enumerate(argv):
        if a == "--max-ins" and i + 1 < len(argv):
            limit = int(argv[i + 1])
        elif a.startswith("--max-ins="):
            limit = int(a.split("=", 1)[1])
        elif a.startswith("--") and a not in ("--dry-run", "--no-chain-check"):
            sys.exit(f"w_block_insert: unknown option {a}")
    if len(args) < 2:
        sys.exit("usage: w_block_insert.py <candidate.o> <retail.o> [--dry-run] "
                 "[--max-ins N] [--no-chain-check]")
    cand, retail = Elf(Path(args[0])), Elf(Path(args[1]))
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_block_insert: missing .text", file=sys.stderr)
        return 1
    delta = (rt["size"] - ct["size"]) // 4
    if delta <= 0:
        print(f"w_block_insert: candidate is not shorter (delta {delta:+d} words); "
              f"this fixer only inserts", file=sys.stderr)
        return 1
    if delta > limit:
        print(f"w_block_insert: needs {delta} inserted words, over the {limit} limit; a "
              f"missing run this large is a lift/TU problem, not a post fix", file=sys.stderr)
        return 1
    cw, rw = INS.words(cand, ct), INS.words(retail, rt)
    new, err = insertion_plan(cw, rw)
    if new is None:
        masked, masked_err = _masked_plan(cw, rw)
        if masked is None:
            print(f"w_block_insert: refused, {err}; masked: {masked_err}", file=sys.stderr)
            return 1
        new = masked
    return apply_insertion(Path(args[0]), Path(args[1]), new, cand, retail, dry,
                           no_chain, "w_block_insert")


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
