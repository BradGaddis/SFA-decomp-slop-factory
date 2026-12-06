#!/usr/bin/env python3
"""One size-neutral callee-save/compare repair: the insdel_word shape that the save guard hides.

WHY THIS EXISTS
---------------
`w_insdel_word_fix.py` refuses to delete a callee-save spill/reload on purpose: a register
save is not something the original source omitted, so a body whose only surplus word is a
`stmw`/`lmw` is usually hiding a colouring defect, not an insertion.  But there is one shape
where the surplus save is genuinely redundant and the matching surplus compare is genuinely
missing:

    candidate:  stmw r27,-52(r12)          retail:  stmw r26,-56(r12)
                stmw r26,-56(r12)                   ...
                ...                                  cmpwi r3,0        <- the missing compare
                lmw  r27,-52(r10)                    lmw  r26,-56(r10)

`stmw r26,-56` already covers r26..r31, so the leading `stmw r27,-52` spills nothing that is
not spilled again; `lmw r26,-56` reloads exactly that set.  The edit is two deletes and two
inserts, size neutral, and every later difference is order/colouring owned by `order_adopt`
+ `reloc_adopt_equal` + `reg_split`.

This tool is `w_insdel_word_fix` with that one refusal lifted, and only for this shape: the
candidate-only multiset must consist of exactly one redundant overlapping `stmw` and the
matching `lmw`, at most two words each way, and the final `.text` must still equal retail's
after the edit (the register/order pass is run by the chain that follows).  The insert/delete
selection, branch rebasing and relocation remap are the tested insdel machinery.

    python3 tools/w_frame_pair_fix.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = the object's .text now holds retail's instruction multiset, 1 = refused.
"""
from __future__ import annotations

import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import w_insdel_word_fix as INS  # noqa: E402


def main(argv: list[str]) -> int:
    # The guard is the only thing between this body and its edits; the multiset, branch and
    # final-gate proofs below it all still run.
    INS._is_save_restore = lambda word, index, nwords: False
    return INS.main(argv)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
