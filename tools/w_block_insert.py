#!/usr/bin/env python3
"""Insert a BLOCK of retail-only words at the alignment gap (N > 2).

WHY THIS EXISTS
---------------
`w_ins_word_fix.py` inserts 1-2 words and `w_insdel_word_fix.py` inserts at most one, both
with a proof about the inserted word. The near-miss set still contains bodies missing a
contiguous run of 3..60 words - a prologue save set, a whole branch arm, a block MWCC folded
away. This fixer is the N-word mode of the same gated planner: it places every retail-only
word at the gap the sequence alignment gives it, rebases relocations, section offsets and
symbol sizes, and writes ONLY when the remaining chain (reg_split) reproduces retail's .text
and canonical .rela.text exactly.

    python3 tools/w_block_insert.py <candidate.o> <retail.o> [--dry-run] [--max-ins N]
                                     [--no-chain-check]

Exit codes: 0 = the chain reproduces retail, 1 = refused (object untouched).
"""
from __future__ import annotations

import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from w_jt5_reg_alias import Elf  # noqa: E402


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
    cmd = [sys.executable, str(HERE / "w_ins_word_fix.py"), args[0], args[1],
           "--max-ins", str(max(2, delta)), "--max-sub", "0"]
    if dry:
        cmd.append("--dry-run")
    if no_chain:
        cmd.append("--no-chain-check")
    proc = subprocess.run(cmd, capture_output=True, text=True, check=False)
    out = ((proc.stdout or "") + (proc.stderr or "")).strip()
    for line in out.splitlines():
        line = line.replace("w_ins_word_fix:", "w_block_insert:")
        print(line, file=sys.stderr if proc.returncode else sys.stdout)
    return proc.returncode


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
