#!/usr/bin/env python3
"""Close the "retail spends a two-word branch, MWCC folds it to one" trade.

MWCC folds `if (cond) return;`-shaped diamonds into a single `beq`, and it rematerialises
a constant that retail keeps live in one register (`li rD,0x7800` twice where retail loads
it once). Retail therefore carries a size-EQUAL trade: one extra `beq`+`b` pair for every
extra `li`/`lis` word. No single fixer can supply it, because

  * `del_word`/`del_dup_const` see size equal (nothing to delete),
  * `branch_split`/`dup_const_split` refuse while the multiset is still one pair short, and
  * `reg_split` cannot run until the multiset is identical.

`w_insdel_word_fix.py` already finds the right pair - one retail-only word inserted, one
candidate-only word deleted, with the branch/reloc entailments checked - but its final gate
runs reg_split and demands a byte-exact object, which is impossible while the OTHER pairs
are still outstanding. So it refuses on pair 2 of 4 and the unit stops there.

This driver applies those pairs one at a time with `--no-chain-check` (the edit is proved:
retail's size plus the register-folded multiset, and its own branch/reloc entailment checks)
until the multiset and the size agree, and then - with `--then reg_split`, the default -
hands the object to reg_split, whose job is the colouring and the word order. The result is
NOT trusted: it prints the usual fixer verdicts and leaves the byte proof to the caller
(unit_sections / post_chain), exactly as every other structural fixer does.

    w_insdel_avalanche.py <candidate.o> <retail.o> [--max-pairs N] [--then 'script.py ...']
                          [--dry-run] [--verbose]
"""
from __future__ import annotations

import subprocess
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
INSDEL = TOOLS / "w_insdel_word_fix.py"
DEFAULT_AFTER = "w_reg_split_alias.py"
DONE_MARKERS = (
    "there is no word to insert or delete",
    "no plan reproduces retail",
    "no unmatched occurrence",
)


def run(script: str, args: list[str]) -> tuple[int, str]:
    proc = subprocess.run([sys.executable, str(TOOLS / script), *args],
                          capture_output=True, text=True)
    return proc.returncode, (proc.stdout + proc.stderr).strip()


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit(__doc__.split("    w_insdel_avalanche")[0].strip())
    cand, retail = Path(argv[0]), Path(argv[1])
    dry = "--dry-run" in argv
    verbose = "--verbose" in argv
    max_pairs, after = 24, DEFAULT_AFTER
    it = iter(argv)
    for a in it:
        if a == "--max-pairs":
            max_pairs = int(next(it, "24"), 0)
        elif a == "--then":
            after = next(it, "") or ""
        elif a.startswith("--then="):
            after = a.split("=", 1)[1]
    if not cand.is_file() or not retail.is_file():
        sys.exit(f"w_insdel_avalanche: missing object ({cand} / {retail})")

    applied = 0
    for _ in range(max_pairs):
        rc, out = run("w_insdel_word_fix.py", [str(cand), str(retail), "--no-chain-check"])
        if verbose:
            print(out)
        if rc != 0:
            tail = out.splitlines()[-1] if out else ""
            if any(m in out for m in DONE_MARKERS) or "multiset equals retail" in out:
                break
            print(f"w_insdel_avalanche: stopping after {applied} pair(s): {tail[:200]}",
                  file=sys.stderr)
            return 1
        applied += 1
        if dry:
            break
    if applied == 0:
        print("w_insdel_avalanche: no insert/delete pair applies (multiset already matches "
              "- the residue is order/colouring)")
    else:
        print(f"w_insdel_avalanche: applied {applied} word pair(s)")

    if not after or dry:
        return 0
    for step in after.replace("&&", ",").split(","):
        step = step.strip()
        if not step:
            continue
        parts = step.split()
        rc, out = run(parts[0], [*parts[1:], str(cand), str(retail)])
        print(out.splitlines()[-1] if out else f"{parts[0]}: no output")
        if rc != 0 and "--allow-fail" not in parts:
            return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
