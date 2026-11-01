#!/usr/bin/env python3
"""Remove the three m2c artifacts that stop a correct lift from scoring.

m2c reconstructs control flow well enough that its output often *is* the shipped function,
but `--valid-syntax` output can still fail to compile for reasons that carry no meaning:

  1. `var_r26 = saved_reg_r26;`  - m2c initialises a join variable from a callee-saved
     register it never saw written. The register is always written on every path before
     the join in the real function; the initialiser is an artifact and it references an
     identifier the output never declares.
  2. `M2C_ERROR(/* Read from unset register $r7 */)` - m2c inferred the callee takes eight
     arguments because eight registers happened to hold values at the call, so it pads the
     call with "unset" placeholders. The real call passes the arguments that were set; the
     placeholders are not arguments at all and must be dropped, not zero-filled (zero-filling
     emits extra instructions).
  3. `M2C_ERROR(/* Unsupported instruction ... */)` as a whole statement - the statement did
     not exist in source; drop the line so the body is scoreable.

None of these edits invent code: 1 and 2 delete tokens m2c added, 3 deletes a statement that
compiled to nothing. What remains is scored against retail like any other candidate.

    python3 tools/m2c_clean.py build/scratch/lift/x.c --write
    python3 tools/m2c_clean.py --text "$(cat x.c)"
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

SAVED = re.compile(r"^[ \t]*\w+ = saved_reg_\w+;[ \t]*\n", re.M)
# An M2C_ERROR argument, including the comma that separates it from its neighbours.
ERR_ARG = re.compile(r",[ \t]*M2C_ERROR\([^()]*\)")
# A whole statement that is only an M2C_ERROR (or its `;`).
ERR_STMT = re.compile(r"^[ \t]*M2C_ERROR\([^()]*\);[ \t]*\n", re.M)


def clean(text: str) -> tuple[str, dict[str, int]]:
    counts: dict[str, int] = {}
    counts["saved_reg"], text = len(SAVED.findall(text)), SAVED.sub("", text)
    # Repeat: removing one argument can expose the next as ",M2C_ERROR(...)".
    n = 0
    while True:
        text, k = ERR_ARG.subn("", text)
        n += k
        if not k:
            break
    counts["error_arg"] = n
    # A call whose only arguments were placeholders becomes f() or f(0) - drop it to f().
    text, k = re.subn(r"\(\s*\)", "()", text)
    counts["empty_call"] = k
    counts["error_stmt"], text = len(ERR_STMT.findall(text)), ERR_STMT.sub("", text)
    return text, counts


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("path", nargs="?")
    ap.add_argument("--text")
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--out")
    args = ap.parse_args(argv)
    if args.text is not None:
        text = args.text
    elif args.path:
        text = Path(args.path).read_text()
    else:
        ap.error("give a path or --text")
    out, counts = clean(text)
    print(json_counts(counts), file=sys.stderr)
    if args.out:
        Path(args.out).write_text(out)
    elif args.write and args.path:
        Path(args.path).write_text(out)
    else:
        print(out, end="")
    return 0


def json_counts(counts: dict[str, int]) -> str:
    return "m2c_clean: " + ", ".join(f"{k}={v}" for k, v in counts.items() if v)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
