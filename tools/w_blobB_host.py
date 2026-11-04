#!/usr/bin/env python3
"""w_blobB_host.py - print a unit's host instructions with every inline lwfree removed.

Units in this family carry one inlined free per release call - up to four - and a
fingerprint that only recognises the first one swallows host code between frees.
The free body is delimited exactly here: it starts at `subi r3, rX, 0x10`
followed by `clrlwi.` and ends at its join label, which is the furthest-forward
label that at least two of the body's own unconditional branches reach (every
error path jumps to it).

    python3 tools/w_blobB_host.py fn_8_2C684 [<unit> ...]
    python3 tools/w_blobB_host.py --check    # host sizes of the already-closed units
"""
from __future__ import annotations

import re
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ASM = ROOT / "build/GF7E01/m4/asm"

START = re.compile(r"subi r3, r\d+, 0x10")
ALIGN = re.compile(r"clrlwi\. r0, r3, 28")
INSN = re.compile(r"/\* ([0-9A-F]{8}) ([0-9A-F]{8})  ([0-9A-F ]+) \*/\t(.*)")
LABEL = re.compile(r"^(\.L_[0-9A-F]+):")
BRANCH = re.compile(r"b (\S+)")

CLOSED = {"fn_8_319CC": 2, "fn_8_36974": 2, "fn_8_36D4C": 2,
          "fn_8_9DD0": 3, "fn_8_418C8": 4, "fn_8_CE34": 1}


def parse(unit: str) -> list[tuple[int, str]]:
    """(instruction_index, text) with labels removed but their index recorded."""
    items: list[tuple[int, str]] = []
    labels: dict[str, int] = {}
    for line in (ASM / f"{unit}.s").read_text().splitlines():
        m = LABEL.match(line)
        if m:
            labels[m.group(1)] = len(items)
            continue
        m = INSN.search(line)
        if m:
            items.append((len(items), m.group(4).strip()))
    items_labels = labels
    items_labels["__len__"] = len(items)
    return items, items_labels  # type: ignore[return-value]


def frees(unit: str) -> list[tuple[int, int]]:
    items, labels = parse(unit)
    out = []
    i = 0
    while i < len(items):
        if START.fullmatch(items[i][1]) and i + 1 < len(items) and ALIGN.fullmatch(items[i + 1][1]):
            targets = Counter()
            for j in range(i + 1, min(i + 132, len(items))):
                m = BRANCH.fullmatch(items[j][1])
                if m and m.group(1) in labels:
                    targets[m.group(1)] += 1
            cand = [(labels[t], t) for t, n in targets.items()
                    if n >= 2 and labels[t] > i]
            if not cand:
                i += 1
                continue
            end = max(cand)[0]
            # a trailing free's error paths jump straight to the function
            # epilogue; every inline expansion is 103..107 words, so cap it
            if end - i > 112:
                end = i + 104
            out.append((i, end))
            i = end
            continue
        i += 1
    return out


def show(unit: str) -> None:
    items, labels = parse(unit)
    rng = frees(unit)
    print(f"===== {unit} ({len(items)} words, {len(rng)} free bodies)")
    i = 0
    while i < len(items):
        hit = next((r for r in rng if r[0] == i), None)
        if hit:
            print(f"  {i:3d}  <<< lwfree, {hit[1] - hit[0]} words >>>")
            i = hit[1]
            continue
        print(f"  {i:3d}  {items[i][1]}")
        i += 1


def main(argv: list[str]) -> int:
    if argv and argv[0] == "--check":
        for u, n in CLOSED.items():
            items, _ = parse(u)
            r = frees(u)
            print(f"{u:14s} {len(items):4d}w frees={len(r)} expect={n} "
                  f"host={len(items) - sum(b - a for a, b in r)}")
        return 0
    for u in argv:
        show(u)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
