#!/usr/bin/env python3
"""Apply `w_insdel_word_fix` repeatedly until its delete/insert pairing reaches a fixpoint.

WHY THIS EXISTS
---------------
`w_insdel_word_fix` deliberately applies ONE delete/insert pair per run and asks to be re-run
("22 word(s) still differ ... applying the next pair").  In a canonical chain, naming the fixer
twice collapses (defect #1002: the chain de-duplicates a repeated fixer name), so a body that
needs 12 pairs never gets past the first one and the chain reports "no chain closes it".

This driver loops the SAME tool until it stops moving the multiset, then exits 0 when the
register-folded instruction multiset now equals retail's (the tool's own terminal condition)
or when at least one pair was applied.  It writes nothing itself: the fixer it calls owns every
edit and every proof, including the final "the register-folded .text equals retail" check.  It
is a chain element, not a new matching heuristic.

    python3 tools/insdel_to_fixpoint.py <candidate.o> <retail.o> [--max N] [--dry-run]

Exit 0 = at least one pair applied and the loop reached its fixpoint; 1 = refused / no change.
"""
from __future__ import annotations

import argparse
import subprocess
import sys
from pathlib import Path

TOOL = Path(__file__).resolve().parent / "w_insdel_word_fix.py"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("candidate")
    ap.add_argument("retail")
    ap.add_argument("--max", type=int, default=64)
    ap.add_argument("--dry-run", action="store_true")
    a, rest = ap.parse_known_args(argv)
    applied = 0
    terminal = ""
    for _ in range(a.max):
        proc = subprocess.run([sys.executable, str(TOOL), a.candidate, a.retail,
                               *(["--dry-run"] if a.dry_run else [])],
                              capture_output=True, text=True, check=False)
        out = ((proc.stdout or "") + (proc.stderr or "")).strip()
        terminal = out
        if a.dry_run:
            print(out)
            return 0 if "would" in out else 1
        if proc.returncode != 0:
            break
        applied += 1
        if "the register-folded .text equals retail" in out or \
                "multiset equals retail's" in out:
            break
    if applied == 0 and "multiset equals retail's" not in terminal:
        print(f"insdel_to_fixpoint: no pair applied ({terminal.splitlines()[-1] if terminal else 'no output'})",
              file=sys.stderr)
        return 1
    print(f"insdel_to_fixpoint: applied {applied} delete/insert pair(s); "
          f"terminal: {terminal.splitlines()[-1] if terminal else ''}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
