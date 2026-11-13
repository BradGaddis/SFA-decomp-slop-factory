#!/usr/bin/env python3
"""Align two .text sections on OPCODE only, report inserts/deletes and
per-word register/operand differences inside matched blocks."""
import sys, difflib
sys.path.insert(0, "tools")
import match as M
import insn_diff as ID
from pathlib import Path

def op(tok):
    # mnemonic is the first field of the capstone text
    return tok.split()[0].rstrip(".") if tok and tok != "-" else "-"

def main(cand, retail):
    a = ID.instructions(Path(cand))
    b = ID.instructions(Path(retail))
    ma = [op(x) for x in a]
    mb = [op(x) for x in b]
    sm = difflib.SequenceMatcher(a=ma, b=mb, autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            for k in range(i2 - i1):
                if a[i1 + k] != b[j1 + k]:
                    print(f"  REG  cand@{i1+k:4d} {a[i1+k]:32s} | R@{j1+k:4d} {b[j1+k]}")
        else:
            print(f"  {tag.upper()} cand[{i1}:{i2}] {a[i1:i2]}  ->  R[{j1}:{j2}] {b[j1:j2]}")

if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
