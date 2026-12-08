#!/usr/bin/env python3
"""Materialise a constant base, trying both plans in order.

WHY THIS WRAPPER EXISTS
-----------------------
Two generations of the planner live in this directory and neither is a superset of the other:

  w_base_materialise_copy0.py   the newer planner (commit 22a2c08e43). It gained the `--copy0`
                                plan - retail's `addi r4,r5,0` feeding `lfd`/`lfdx` - which is the
                                only thing that closes main:fn_801FF244 (`.text` 0x200 vs 0x218).
                                But its block/plan rewrite REFUSES main:auto_fn_800D6254_text
                                ("after the edits the body has 49 words; retail has 50") even
                                though the older planner reaches retail there exactly.
  w_base_materialise_legacy.py  the planner as it stood before that commit. It materialises
                                auto_fn_800D6254_text (0xC0 -> 0xC8) and, with `extab_len` and
                                `local_sym_alias` after it, produces an object byte-equal to
                                retail. It cannot do the `--copy0` shape at all.

Reverting to either one alone regresses the other: reverting to legacy broke fn_801FF244 (caught
by tools/post_verify.py on the compile edge, `.text` 0x200 vs 0x218), and keeping only the new
planner left auto_fn_800D6254_text stuck at 0xC0 forever, which is what silently poisoned the tree
on 2026-12-07 (see post_verify.py's header).

So this file is the stable name every unit's registered chain already points at, and it dispatches:
try the copy0 planner first (it is the newer logic and wins wherever it succeeds), and on refusal
put the object back byte-for-byte and try the legacy planner. Nothing is retried on a partially
edited object - the restore is from an in-memory snapshot taken before the first attempt.

`--copy0` is forwarded as-is; the legacy planner does not take it and is only reached when the
copy0 planner has already declined, at which point the flag is dropped.

Exit code is the last planner's, so `post_step` and `post_verify` see an honest failure.
"""
from __future__ import annotations

import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
COPY0 = HERE / "w_base_materialise_copy0.py"
LEGACY = HERE / "w_base_materialise_legacy.py"


def run(tool: Path, args: list[str]) -> int:
    proc = subprocess.run([sys.executable, str(tool), *args])
    return proc.returncode


def main(argv: list[str]) -> int:
    if not argv:
        print("w_base_materialise_fix: usage: <candidate.o> <retail.o> [--dry-run] "
              "[--no-chain-check] [--copy0]", file=sys.stderr)
        return 2

    cand = Path(argv[0])
    if not cand.is_file():
        print(f"w_base_materialise_fix: {cand} does not exist", file=sys.stderr)
        return 2
    snapshot = cand.read_bytes()

    rc = run(COPY0, argv)
    if rc == 0:
        return 0

    # The copy0 planner declined (or wrote a partial edit - it restores internally, but do not
    # trust that across a version bump). Put the object back and try the older plan.
    if cand.read_bytes() != snapshot:
        cand.write_bytes(snapshot)
    legacy_args = [a for a in argv if a != "--copy0"]
    rc = run(LEGACY, legacy_args)
    if rc == 0:
        return 0
    # Neither plan reached retail. Leave the object as the caller had it, so the failure is the
    # planner's refusal and not a silently half-edited object.
    if cand.read_bytes() != snapshot:
        cand.write_bytes(snapshot)
    print("w_base_materialise_fix: both planners refused; object left unchanged", file=sys.stderr)
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
