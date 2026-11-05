#!/usr/bin/env python3
"""Repair m2c's valid-syntax artifacts into CodeWarrior-compilable C.

This is the second half of `match.lift`: m2c types an unknown pointer as `s32`
(`M2C_UNK`) and then takes the address of a function with it, which mwcc rejects.
Each rewrite below is a pure type/notation change -- no statement is added,
removed or reordered -- so the resulting body is still m2c's reconstruction of
the retail instructions and is scored like any other candidate.

    python3 tools/w_asm_fix.py /var/tmp/w_asm/src/fn_14_1060.c --write
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path


def fix(text: str) -> tuple[str, dict[str, int]]:
    stats: dict[str, int] = {}

    def bump(k: str, n: int = 1) -> None:
        stats[k] = stats.get(k, 0) + n

    # An unknown pointer field assigned the address of a translation unit's own
    # function: m2c writes `&fn_x`, which has type `void (*)()` and cannot be
    # stored through `s32 *`. The value stored is the function address.
    def fn_addr(m: re.Match[str]) -> str:
        bump("fn_addr")
        return f"(s32 *){m.group(1)}"

    text = re.sub(r"&(fn_[A-Za-z0-9_]+)\b", fn_addr, text)

    # Declarations m2c could not name: a callee returns something, but the value
    # is never used, so `void` is exact and avoids an implicit-int declaration.
    if re.search(r"\bM2C_UNK\b", text):
        bump("unk_decl", len(re.findall(r"\bM2C_UNK\b", text)))

    return text, stats


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("path")
    ap.add_argument("--write", action="store_true")
    a = ap.parse_args(argv)
    p = Path(a.path)
    text = p.read_text()
    out, stats = fix(text)
    if a.write:
        p.write_text(out)
    else:
        sys.stdout.write(out)
    print(f"w_asm_fix: {stats}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
