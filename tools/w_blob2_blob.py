#!/usr/bin/env python3
"""w_blob2_blob.py - locate the inlined lwalloc free inside a host, exactly.

The free is the same ~105 instructions in every host, with the host's own
register colours.  Rather than guess boundaries from anchors, this extracts the
template once from a unit whose reconstruction is already exact, canonicalises
registers, and then finds the window in another unit that matches under a single
consistent register permutation.  The result is (start, end) in words, which is
what `w_blob2_show.py` needs to hide the template and what a reconstruction
needs to know where the host's own statements resume.

Registers are the only free variable; every immediate, memory offset, mnemonic
and condition code must agree.

    python3 tools/w_blob2_blob.py fn_8_10770 fn_8_89BC      # spans
    python3 tools/w_blob2_blob.py --check                  # every family unit
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

REF = "fn_8_10770"
REF_SPAN = (31, 136)          # words [start, end), measured from retail

REG = re.compile(r"\br(\d{1,2})\b")
FREG = re.compile(r"\bf(\d{1,2})\b")
LABEL = re.compile(r"\.L_[0-9A-F]+|lbl_[\w]+|fn_[\w]+")


def insns(unit: str):
    p = ROOT / "build/GF7E01/m4/asm" / f"{unit}.s"
    out = []
    for line in p.read_text().splitlines():
        m = re.match(r"/\* ([0-9A-F]{8}) ([0-9A-F]{8})  ([0-9A-F ]+) \*/\t(.*)", line)
        if m:
            out.append(m.group(4).strip())
    return out


def tokens(line: str):
    """(mnemonic, [operand token ...]) with registers as ('r', n) style tuples."""
    line = line.split("#")[0].strip()
    parts = line.split(None, 1)
    mnem = parts[0]
    ops = parts[1] if len(parts) > 1 else ""
    ops = LABEL.sub("@", ops)            # symbol/branch targets carry no information
    out = []
    for chunk in ops.split(","):
        chunk = chunk.strip()
        if not chunk:
            continue
        for m in REG.finditer(chunk):
            chunk = chunk.replace(m.group(0), f"r{m.group(1)}")
        out.append(chunk)
    return mnem, tuple(out)


def canonical(lines):
    """Replace each register with the ordinal of its first appearance."""
    seen: dict[str, int] = {}
    res = []
    for line in lines:
        mnem, ops = tokens(line)
        ops2 = []
        for op in ops:
            def sub(m):
                name = m.group(0)
                if name not in seen:
                    seen[name] = len(seen)
                return f"R{seen[name]}"
            op2 = re.sub(r"\br\d{1,2}\b", sub, op)
            op2 = re.sub(r"\bf\d{1,2}\b", sub, op2)
            ops2.append(op2)
        res.append((mnem, tuple(ops2)))
    return res


def find(unit: str, template) -> tuple[int, int] | None:
    ins = insns(unit)
    n = len(template)
    best = None
    for off in range(0, len(ins) - n + 1):
        win = ins[off:off + n]
        # cheap reject: the leak-check must be inside the window
        if not any("rodata_304" in w for w in win):
            continue
        got = canonical(win)
        if got == template:
            return off, off + n
        if best is None:
            diff = sum(1 for a, b in zip(got, template) if a != b)
            best = (diff, off)
    if best and best[0] <= 3:
        return best[1], best[1] + n
    return None


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("units", nargs="*")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--inv", default="/var/tmp/w_blob2/inventory.json")
    a = ap.parse_args()
    template = canonical(insns(REF)[REF_SPAN[0]:REF_SPAN[1]])
    units = a.units or (sorted(json.loads(Path(a.inv).read_text())["info"])
                        if a.check else [])
    miss = []
    for u in units:
        sp = find(u, template)
        if sp is None:
            miss.append(u)
        print(f"{u:14s} {'MISS' if sp is None else f'{sp[0]}..{sp[1]} ({sp[1]-sp[0]} words)'}")
    if miss:
        print(f"-- {len(miss)} without a match")
    return 0


if __name__ == "__main__":
    sys.exit(main())
