#!/usr/bin/env python3
"""w_blob2_show.py - read one family host: its non-free code, exactly.

Prints the retail asm of a unit with every inlined copy of the lwalloc free
collapsed.  A big member of the family is a prologue, then N repetitions of
(host chunk, inlined lwfree), then an epilogue, and mwcc tail-merges the blob's
shared exits, so a unit can hold 26 blob *entrances* but only a few full copies.
Elision is therefore done by matching the template instruction by instruction
from each entrance, which stops exactly where the blob's shared tail is left.

    python3 tools/w_blob2_show.py fn_8_2FA48 [--full] [--from 100 --to 200]
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

REF = "fn_8_10770"
REF_SPAN = (33, 136)     # template starts at the `subi rX,rY,0x10` anchor


def insns(unit: str):
    p = ROOT / "build/GF7E01/m4/asm" / f"{unit}.s"
    out = []
    label = None
    for line in p.read_text().splitlines():
        m = re.match(r"/\* ([0-9A-F]{8}) ([0-9A-F]{8})  ([0-9A-F ]+) \*/\t(.*)", line)
        if m:
            out.append([m.group(4).strip(), m.group(3).strip(), label])
            label = None
            continue
        if line.startswith(".L_"):
            label = line.rstrip(":")
    return out


def parts(line: str):
    line = re.sub(r"\.L_[0-9A-F]+", "@", line)
    toks = line.replace(",", " , ").split()
    return toks


def match(tpl, ins, at):
    """How many template words match ins[at:] under one consistent register map."""
    fwd: dict[str, str] = {}
    back: dict[str, str] = {}
    n = 0
    for t, x in zip(tpl, ins[at:]):
        tt, xx = parts(t), parts(x[0] if isinstance(x, (list, tuple)) else x)
        if len(tt) != len(xx):
            break
        ok = True
        for a, b in zip(tt, xx):
            if a == b:
                continue
            ra = re.fullmatch(r"[rf](\d+)", a)
            rb = re.fullmatch(r"[rf](\d+)", b)
            if ra and rb and a[0] == b[0]:
                if a in fwd and fwd[a] != b:
                    ok = False
                    break
                if b in back and back[b] != a:
                    ok = False
                    break
                fwd[a] = b
                back[b] = a
                continue
            ok = False
            break
        if not ok:
            break
        n += 1
    return n


def blob_spans(unit: str):
    tpl = [s for s, _, _ in insns(REF)[REF_SPAN[0]:REF_SPAN[1]]]
    ins = [s for s, _, _ in insns(unit)]
    spans = []
    for i in range(len(ins) - 2):
        if not (ins[i].startswith("subi r") and ins[i].endswith(", 0x10")):
            continue
        if not ins[i + 1].startswith("clrlwi."):
            continue
        n = match(tpl, ins, i)
        if n >= 40:
            spans.append((i, i + n))
    # merge overlapping
    spans.sort()
    merged = []
    for a, b in spans:
        if merged and a <= merged[-1][1]:
            merged[-1][1] = max(merged[-1][1], b)
        else:
            merged.append([a, b])
    return merged


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("units", nargs="+")
    ap.add_argument("--full", action="store_true")
    ap.add_argument("--from", dest="lo", type=int, default=0)
    ap.add_argument("--to", dest="hi", type=int, default=10 ** 9)
    a = ap.parse_args()
    for unit in a.units:
        ins = insns(unit)
        spans = [] if a.full else blob_spans(unit)
        print(f"===== {unit}  {len(ins)} words  "
              f"{len(spans)} blob span(s) {[(x, y - x) for x, y in spans]}")
        hidden = {}
        for x, y in spans:
            for i in range(x, y):
                hidden[i] = (x, y)
        i = 0
        while i < len(ins):
            if i in hidden and hidden[i][0] == i:
                x, y = hidden[i]
                if a.lo <= i <= a.hi:
                    print(f"  {i:4d} ---- inlined lwfree ({y - x} words) ----")
                i = y
                continue
            if i not in hidden and a.lo <= i <= a.hi:
                s, b, lab = ins[i]
                mark = f"{lab}:" if lab else ""
                print(f"  {i:4d} {b}  {s:44s} {mark}")
            i += 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
