#!/usr/bin/env python3
import re, sys
from pathlib import Path

ROOT = Path("/var/home/brad/Projects/starfox-decomp-v5")
SPLITS = ROOT / "config" / "GF7E01" / "splits.txt"

UNIT_RE = re.compile(r"^(\S+):$")
RANGE_RE = re.compile(r"^\t\.(\w+)\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)")

def parse(path):
    lines = path.read_text().split("\n")
    units = []
    cur = None
    for line in lines:
        m = UNIT_RE.match(line)
        if m:
            cur = {"name": m.group(1), "entries": []}
            units.append(cur)
            continue
        if cur is not None and line.strip():
            cur["entries"].append(line)
    return units

units = parse(SPLITS)
text_ranges = []
for u in units:
    for e in u["entries"]:
        m = RANGE_RE.match(e)
        if m and m.group(1) == "text":
            text_ranges.append((int(m.group(2),16), int(m.group(3),16), u["name"]))

text_ranges.sort()
print(f"total .text ranges: {len(text_ranges)}")
lo = min(a for a,b,_ in text_ranges)
hi = max(b for a,b,_ in text_ranges)
print(f".text extent: 0x{lo:08X} .. 0x{hi:08X}")

# find gaps
gaps = []
cur_end = lo
for a,b,n in text_ranges:
    if a > cur_end:
        gaps.append((cur_end, a))
    if b > cur_end:
        cur_end = b
if cur_end < hi:
    gaps.append((cur_end, hi))

print(f"gaps: {len(gaps)}")
total_gap = sum(b-a for a,b in gaps)
print(f"total gap bytes: {total_gap}")
for a,b in gaps:
    print(f"  0x{a:08X} .. 0x{b:08X}  ({b-a} bytes)")
