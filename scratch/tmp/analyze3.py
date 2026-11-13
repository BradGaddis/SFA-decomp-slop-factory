#!/usr/bin/env python3
import re, sqlite3, json
from pathlib import Path

ROOT = Path("/var/home/brad/Projects/starfox-decomp-v5")
SPLITS = ROOT / "config" / "GF7E01" / "splits.txt"
DB = ROOT / "scratch" / "data" / "project.db"

UNIT_RE = re.compile(r"^(\S+):$")
RANGE_RE = re.compile(r"^\t\.(\w+)\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)")

def parse_splits(path):
    units = []
    cur = None
    for line in path.read_text().split("\n"):
        m = UNIT_RE.match(line)
        if m:
            cur = {"name": m.group(1), "entries": []}
            units.append(cur)
            continue
        if cur is not None and line.strip():
            cur["entries"].append(line)
    return units

units = parse_splits(SPLITS)
covered = []
existing_names = set()
for u in units:
    existing_names.add(u["name"])
    for e in u["entries"]:
        m = RANGE_RE.match(e)
        if m and m.group(1) == "text":
            covered.append((int(m.group(2),16), int(m.group(3),16), u["name"]))
covered.sort()

def is_covered(addr, end):
    for a,b,_ in covered:
        if a <= addr and end <= b:
            return True
    return False

conn = sqlite3.connect(DB)
conn.row_factory = sqlite3.Row
rows = conn.execute(
    "select name, address, size, unit from function where module='main' "
    "and address>0 and size>0 order by address").fetchall()

uncovered_by_unit = {}
for r in rows:
    addr, end = r["address"], r["address"]+r["size"]
    if is_covered(addr, end):
        continue
    uncovered_by_unit.setdefault(r["unit"], []).append(r)

# build unit ranges
unit_ranges = []
for u, funcs in uncovered_by_unit.items():
    mn = min(f["address"] for f in funcs)
    mx = max(f["address"]+f["size"] for f in funcs)
    unit_ranges.append((u, mn, mx, funcs))

unit_ranges.sort(key=lambda x: x[1])

# 1. overlaps among units
overlaps = []
for i in range(len(unit_ranges)):
    u1, a1, b1, _ = unit_ranges[i]
    for j in range(i+1, len(unit_ranges)):
        u2, a2, b2, _ = unit_ranges[j]
        if a2 >= b1:
            break
        # overlap
        overlaps.append((u1, hex(a1), hex(b1), u2, hex(a2), hex(b2)))
print(f"overlaps among new units: {len(overlaps)}")
for o in overlaps[:20]:
    print("  ", o)

# 2. alignment
misalign = [(u, hex(a)) for u, a, b, _ in unit_ranges if a % 4]
print(f"misaligned starts: {len(misalign)}")
for m in misalign[:20]:
    print("  ", m)

# 3. name collisions with existing
collisions = [u for u, *_ in unit_ranges if u in existing_names]
print(f"name collisions with existing units: {len(collisions)}")
for c in collisions[:20]:
    print("  ", c)

# 4. empty unit names
empty = [(u, hex(a), hex(b)) for u, a, b, _ in unit_ranges if not u]
print(f"empty unit names: {len(empty)}")

# 5. check each new unit range is fully within a gap (not overlapping covered)
bad = []
for u, a, b, _ in unit_ranges:
    for ca, cb, cn in covered:
        if a < cb and ca < b:
            bad.append((u, hex(a), hex(b), cn))
print(f"new units overlapping covered ranges: {len(bad)}")
for x in bad[:20]:
    print("  ", x)

# 6. Check the min/max of new units vs gap boundaries - any unit crossing a covered boundary
#   (already covered by #5)

# 7. Stats
print(f"\nnew units: {len(unit_ranges)}")
print(f"total funcs: {sum(len(f) for *_, f in unit_ranges)}")
total_bytes = sum(b-a for _,a,b,_ in unit_ranges)
print(f"total carved bytes: {total_bytes}")

# distribution of unit names by prefix
from collections import Counter
prefix = Counter()
for u, *_ in unit_ranges:
    prefix[u.split('_')[0]+'_'+u.split('_')[1] if u.count('_')>=2 else u] += 1
print("\nunit name prefix distribution:")
for k, v in prefix.most_common(20):
    print(f"  {k}: {v}")

conn.close()
