#!/usr/bin/env python3
"""Normalize the `stwux` (dynamically aligned) frame prologue into a canonical
`stwu` frame so m2c can model the stack.

Retail shape (mwcc emits this when a local needs 16-byte alignment):

    clrlwi r11, r1, 28
    mr     r12, r1
    subfic r11, r11, -N
    stwux  r1, r1, r11
    <saves via r12>
    ...
    lwz    r10, 0(r1)          (back chain = old r1)
    <restores via r10>
    mr     r1, r10
    blr

Rewritten: `stwu r1,-N(r1)`, saves/restores rebased to r1 with offset+N,
`mr r1,r10` -> `addi r1,r1,N`. Instruction addresses are preserved.

Usage: python3 tools/normalize_stwux.py <unit> [<unit> ...]
"""
from __future__ import annotations
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
ASM = REPO / "build" / "GF7E01" / "asm"
NORM = REPO / "build" / "scratch" / "norm_asm"
LINE = re.compile(r"^(/\* .*\*/\t)([A-Za-z_.][\w.]*)(?:\s+(.*))?$")
MEM = re.compile(r"(-?0x[0-9A-Fa-f]+)\((r\d+)\)")
SAVE_MN = ("stw", "stfd", "psq_st", "stmw", "stb", "sth", "stwu")
LOAD_MN = ("lwz", "lfd", "psq_l", "lmw", "lbz", "lhz")


def parse(line):
    m = LINE.match(line)
    if not m:
        return None
    return m.group(1), m.group(2).lower(), (m.group(3) or "").strip(), m.group(2)


def shift(ops, delta):
    m = MEM.search(ops)
    if not m:
        return ops
    off = int(m.group(1), 16)
    return ops[:m.start()] + f"{hex(off + delta)}({m.group(2)})" + ops[m.end():]


def rebase(ops, base, delta):
    m = MEM.search(ops)
    if not m or m.group(2) != base:
        return ops
    off = int(m.group(1), 16)
    return ops[:m.start()] + f"{hex(off + delta)}(r1)" + ops[m.end():]


def normalize(text):
    if "stwux r1, r1" not in text:
        return None
    lines = text.splitlines()
    N = None
    out = []
    i = 0
    while i < len(lines):
        p = parse(lines[i])
        if p and p[1] == "clrlwi" and p[2].replace(" ", "") == "r11,r1,28":
            j, sub = i, None
            while j < i + 8:
                q = parse(lines[j])
                if q and q[1] == "subfic":
                    mm = re.search(r"-0x([0-9A-Fa-f]+)$", q[2])
                    if mm:
                        sub = int(mm.group(1), 16)
                if q and q[1] == "stwux":
                    break
                j += 1
            if sub is None:
                return None
            N = sub
            out.append(f"/* frame: {N:#x} dynamically aligned */")
            out.append(f"/* 00000000 00000000  94 21 00 00 */\tstwu r1, -{N:#x}(r1)")
            i = j + 1
            continue
        out.append(lines[i])
        i += 1
    if N is None:
        return None
    # locate the frame boundaries: the save run at the top and the back-chain
    # load that starts the restore run. r10/r12 are also scratch registers, so
    # only these two runs may be rebased.
    pro_end = 0
    for k, line in enumerate(out):
        p = parse(line)
        if not p:
            continue
        if p[1] in ("stw", "stfd", "psq_st", "stmw", "mflr"):
            pro_end = k
            continue
        break
    back = None
    for k, line in enumerate(out):
        p = parse(line)
        if p and p[1] == "lwz" and p[2].replace(" ", "") == "r10,0x0(r1)":
            back = k
            break
    if back is None:
        return None
    for k, line in enumerate(out):
        p = parse(line)
        if not p or k == back:
            continue
        pref, mnem, ops, raw = p
        if k < pro_end and "(r12)" in ops and mnem in SAVE_MN:
            out[k] = f"{pref}\t{raw} {rebase(ops, 'r12', N)}"
        elif k > back and "(r10)" in ops and mnem in LOAD_MN:
            out[k] = f"{pref}\t{raw} {rebase(ops, 'r10', N)}"
        elif k > back and mnem == "mr" and ops.replace(" ", "") == "r1,r10":
            out[k] = f"{pref}\taddi r1, r1, {N:#x}"
    out = [l for k, l in enumerate(out) if k != back]
    return "\n".join(out) + "\n"


if __name__ == "__main__":
    NORM.mkdir(parents=True, exist_ok=True)
    for unit in sys.argv[1:]:
        text = (ASM / f"{unit}.s").read_text()
        norm = normalize(text)
        if norm is None:
            print(unit, "unchanged")
            continue
        (NORM / f"{unit}.s").write_text(norm)
        print(unit, "normalized")
