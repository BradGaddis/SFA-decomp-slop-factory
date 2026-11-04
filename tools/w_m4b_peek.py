#!/usr/bin/env python3
"""w_m4b_peek.py - host-only asm view with labels and blob extents elided.

The inlined lwalloc free is ~100 identical instructions in every host, so the
interesting code is what comes before its first error path and after its last
store.  Unlike w_blob_peek this keeps labels (control flow is the host's whole
shape) and prints relocation targets.

    python3 tools/w_m4b_peek.py fn_8_25E7C [more units ...]
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
INS = re.compile(r"/\* ([0-9A-F]{8}) ([0-9A-F]{8})  ([0-9A-F ]+) \*/\t(.*)")


def parse(unit: str, module: str = "m4"):
    p = ROOT / "build" / "GF7E01" / module / "asm" / f"{unit}.s"
    rows = []          # (kind, text) kind: insn | label
    for line in p.read_text().splitlines():
        m = INS.match(line)
        if m:
            rows.append(("insn", m.group(4).rstrip()))
        elif line.startswith(".L_") and line.endswith(":"):
            rows.append(("label", line[:-1]))
    return rows


def blob_ranges(rows):
    """Word-index ranges of every inlined lwalloc free."""
    idx = [i for i, (k, t) in enumerate(rows) if k == "insn"]
    ins = [rows[i][1] for i in idx]
    spans = []
    i = 0
    while i < len(ins):
        m = re.match(r"(subi|addi) (r\d+), (r\d+), 0x10$", ins[i])
        if m and i + 1 < len(ins) and re.match(
                rf"clrlwi\. r0, {m.group(2)}, 28$", ins[i + 1]):
            # end: last store into a free list / bump pointer within 150 words
            end = i
            win = range(i, min(i + 130, len(ins)))
            stwx = [j for j in win if ins[j].startswith("stwx")]
            if stwx:
                end = stwx[-1]
            else:
                lwzu = [j for j in win if ins[j].startswith("lwzu")]
                for j in win:
                    if j > (lwzu[0] if lwzu else i) and ins[j].startswith("stw "):
                        end = j
            spans.append((i, end))
            i = end + 1
        else:
            i += 1
    return idx, ins, spans


def main() -> int:
    argv = sys.argv[1:]
    raw = "--all" in argv
    units = [a for a in argv if a != "--all"]
    for unit in units:
        rows = parse(unit)
        idx, ins, spans = blob_ranges(rows)
        # map word index -> row index
        w2r = {w: r for w, r in enumerate(idx)}
        skip = set()
        if raw:
            spans = []
        for a, b in spans:
            for w in range(a, b + 1):
                skip.add(w)
        print(f"===== {unit}  ({len(ins)} words, {len(spans)} blob(s))")
        # walk rows, printing labels and kept insns
        wi = 0
        last_was_blob = False
        for kind, text in rows:
            if kind == "label":
                if last_was_blob:
                    print(f"        {text}:")
                else:
                    print(f"      {text}:")
                continue
            if wi in skip:
                if not last_was_blob:
                    for a, b in spans:
                        if a == wi:
                            print(f"      --- blob words {a}..{b} ({b - a + 1}) ---")
                last_was_blob = True
                wi += 1
                continue
            last_was_blob = False
            print(f"  {wi:4d} {text}")
            wi += 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
