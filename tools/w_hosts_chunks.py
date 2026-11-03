#!/usr/bin/env python3
"""w_hosts_chunks.py - split a family unit into its per-blob host chunks.

A big member of the family is a prologue, then N repetitions of
(host chunk, inlined lwfree), then an epilogue.  Printing how long each chunk is
and a shape-normalised signature shows whether the repetitions are the same
statement with different offsets -- in which case one template writes all of
them -- or genuinely different code.

    python3 tools/w_hosts_chunks.py fn_8_11534 [--words]
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ASM = ROOT / "build/GF7E01/m4/asm"


def insns(unit):
    t = (ASM / f"{unit}.s").read_text()
    out = []
    for m in re.finditer(r"/\* ([0-9A-F]{8}) ([0-9A-F]{8})  ([0-9A-F ]+) \*/\t(.*)", t):
        out.append(m.group(4).strip())
    return out


def normalise(s):
    s = re.sub(r"\br\d+\b", "r", s)
    s = re.sub(r"0x[0-9A-Fa-f]+", "I", s)
    s = re.sub(r"-?\d+\((r)\)", "N(r)", s)
    s = re.sub(r"\.L_[0-9A-F]+", "L", s)
    s = re.sub(r"lbl_8_\w+", "SYM", s)
    s = re.sub(r"fn_[0-9A-Fa-f]+", "CALLEE", s)
    return s


def main():
    unit = sys.argv[1]
    show = "--words" in sys.argv
    ins = insns(unit)
    starts = [i for i, s in enumerate(ins) if "lbl_8_rodata_304" in s]
    # each blob entry is 3 words before the lis: subi / clrlwi. / beq
    entries = []
    for s in starts:
        e = s
        while e > 0 and not ins[e].startswith("subi"):
            e -= 1
        entries.append(e - 0)
    chunks = []
    prev = 0
    for e in entries:
        chunks.append((prev, e))
        # the blob body ends at its last store; find the next `lwz r3,0(` style
        prev = e + 99
    chunks.append((prev, len(ins)))
    print(f"{unit}: {len(ins)} words, {len(entries)} blob entries")
    for n, (a, b) in enumerate(chunks):
        sig = "|".join(normalise(x) for x in ins[a:b])
        print(f"  chunk {n:2d} words {a}..{b} ({b - a:3d})  {sig[:120]}")
        if show:
            for i in range(a, min(b, a + 20)):
                print(f"      {i:4d} {ins[i]}")


if __name__ == "__main__":
    main()
