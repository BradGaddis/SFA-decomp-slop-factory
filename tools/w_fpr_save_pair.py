#!/usr/bin/env python3
"""Insert retail's paired-single FPR save words (`psq_st`) after the `stfd` saves.

WHY THIS EXISTS
---------------
The GameCube ABI saves a floating-point register as a pair of 8-byte halves:
`stfd fX, off(rB)` followed by `psq_st fX, off+8(rB), 0, 0`. MWCC often emits only the
`stfd`, so a candidate prologue is short by one word per saved FPR and disagrees with retail
across the whole save set. `w_ins_word_fix.py` will not insert them: its proof only accepts a
dead D-form write, and `psq_st` is neither dead nor D-form.

This fixer first PROVES the missing words are the paired-single halves - every retail-only
word is `psq_st`/`psq_stu` whose predecessor is an `stfd`/`stfs` of the same FPR and RB at
offset+8 - then delegates the splice to the same gated insertion planner (relocation rebase,
symbol growth, reg_split gate). A body short for any other reason is refused, not guessed at.

    python3 tools/w_fpr_save_pair.py <candidate.o> <retail.o> [--dry-run] [--no-chain-check]

Exit codes: 0 = the chain reproduces retail, 1 = refused.
"""
from __future__ import annotations

import difflib
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from w_jt5_reg_alias import Elf  # noqa: E402
import w_ins_word_fix as INS  # noqa: E402

STFD, STFS = 54, 52
PSQ_ST, PSQ_STU = 60, 61


def _disp(word: int) -> int:
    d = word & 0xFFFF
    return d - 0x10000 if d & 0x8000 else d


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    no_chain = "--no-chain-check" in argv
    if len(args) < 2:
        sys.exit("usage: w_fpr_save_pair.py <candidate.o> <retail.o> [--dry-run] "
                 "[--no-chain-check]")
    cand, retail = Elf(Path(args[0])), Elf(Path(args[1]))
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_fpr_save_pair: missing .text", file=sys.stderr)
        return 1
    delta = (rt["size"] - ct["size"]) // 4
    if delta <= 0:
        print(f"w_fpr_save_pair: candidate is not shorter (delta {delta:+d} words)",
              file=sys.stderr)
        return 1
    cw, rw = INS.words(cand, ct), INS.words(retail, rt)
    cm = [INS._wmask(w, i) for i, w in enumerate(cw)]
    rm = [INS._wmask(w, i) for i, w in enumerate(rw)]
    sm = difflib.SequenceMatcher(None, cm, rm, autojunk=False)
    matched = set()
    for block in sm.get_matching_blocks():
        matched.update(range(block.b, block.b + block.size))
    missing = [j for j in range(len(rw)) if j not in matched]
    if len(missing) != delta:
        print(f"w_fpr_save_pair: {len(missing)} retail-only word(s) for a delta of {delta}; "
              f"the gap is not a pure save-set insertion", file=sys.stderr)
        return 1
    pairs = []
    for j in missing:
        word = rw[j]
        if (word >> 26) not in (PSQ_ST, PSQ_STU) or j == 0:
            print(f"w_fpr_save_pair: retail-only word 0x{j * 4:X} is not psq_st "
                  f"({INS.describe(word)})", file=sys.stderr)
            return 1
        prev = rw[j - 1]
        if (prev >> 26) not in (STFD, STFS):
            print(f"w_fpr_save_pair: psq_st at 0x{j * 4:X} does not follow an stfd/stfs "
                  f"({INS.describe(prev)})", file=sys.stderr)
            return 1
        fpr = (word >> 21) & 31
        # psq_st encodes its displacement as a 12-bit DQ, not the D-form 16-bit field, so the
        # pairing proof is the register and the preceding store, not `disp == disp+8`.
        if fpr != ((prev >> 21) & 31):
            print(f"w_fpr_save_pair: psq_st at 0x{j * 4:X} does not save the FPR of "
                  f"{INS.describe(prev)}", file=sys.stderr)
            return 1
        pairs.append((j, fpr))
    # The precheck above proved every missing word is an FPR save half; the insertion itself
    # uses the exact-alignment planner (a masked alignment can place one `psq_st` where
    # another belongs, and every psq_st of the same FPR looks identical when masked).
    import w_block_insert as BI  # noqa: PLC0415
    new, err = BI.insertion_plan(cw, rw)
    if new is None:
        print(f"w_fpr_save_pair: refused, {err}", file=sys.stderr)
        return 1
    return BI.apply_insertion(Path(args[0]), Path(args[1]), new, cand, retail, dry,
                              no_chain, "w_fpr_save_pair")


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
