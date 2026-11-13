#!/usr/bin/env python3
import re, sqlite3, json
from pathlib import Path
from collections import Counter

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

# .text gaps (only .text)
lo = min(a for a,b,_ in covered)
hi = max(b for a,b,_ in covered)
gaps = []
cur_end = lo
for a,b,n in covered:
    if a > cur_end:
        gaps.append((cur_end, a))
    if b > cur_end:
        cur_end = b

# a function is in a .text gap if its [addr, end) lies fully within one gap
def gap_for(addr, end):
    for gs, ge in gaps:
        if gs <= addr and end <= ge:
            return (gs, ge)
    return None

conn = sqlite3.connect(DB)
conn.row_factory = sqlite3.Row
rows = conn.execute(
    "select name, address, size, unit from function where module='main' "
    "and address>0 and size>0 order by address").fetchall()

uncovered_by_unit = {}
for r in rows:
    addr, end = r["address"], r["address"]+r["size"]
    if gap_for(addr, end) is None:
        continue
    uncovered_by_unit.setdefault(r["unit"], []).append(r)

unit_ranges = []
for u, funcs in uncovered_by_unit.items():
    mn = min(f["address"] for f in funcs)
    mx = max(f["address"]+f["size"] for f in funcs)
    unit_ranges.append((u, mn, mx, funcs))
unit_ranges.sort(key=lambda x: x[1])

print(f"new units: {len(unit_ranges)}")
print(f"total funcs: {sum(len(f) for *_, f in unit_ranges)}")
print(f"carved bytes: {sum(b-a for _,a,b,_ in unit_ranges)}")

# overlaps among units
overlaps = 0
for i in range(len(unit_ranges)):
    u1, a1, b1, _ = unit_ranges[i]
    for j in range(i+1, len(unit_ranges)):
        u2, a2, b2, _ = unit_ranges[j]
        if a2 >= b1:
            break
        overlaps += 1
print(f"overlaps among units: {overlaps}")

misalign = sum(1 for u, a, b, _ in unit_ranges if a % 4)
print(f"misaligned starts: {misalign}")

collisions = [u for u, *_ in unit_ranges if u in existing_names]
print(f"collisions with existing: {len(collisions)}")
for c in collisions:
    print("   collides:", c)

# each unit fully within a gap (no crossing covered boundary)?
crossing = []
for u, a, b, _ in unit_ranges:
    g = gap_for(a, a+1)
    if g is None or b > g[1]:
        crossing.append((u, hex(a), hex(b), g))
print(f"units crossing gap boundary: {len(crossing)}")
for c in crossing[:20]:
    print("   ", c)

# gap coverage: sum of gap bytes vs carved bytes per gap
print("\nper-gap coverage check:")
total_gap = 0
total_carved = 0
for gs, ge in gaps:
    carved = sum(b-a for u,a,b,_ in unit_ranges if gs <= a and b <= ge)
    total_gap += (ge-gs)
    total_carved += carved
    flag = "" if carved == (ge-gs) else "  <-- MISMATCH"
    if carved != (ge-gs):
        print(f"  {gs:08X}-{ge:08X}: gap {ge-gs}, carved {carved}{flag}")
print(f"total gap {total_gap}, total carved {total_carved}")

prefix = Counter()
for u, *_ in unit_ranges:
    parts = u.split('_')
    prefix[parts[0]+'_'+parts[1] if len(parts)>=2 else u] += 1
print("\nprefix distribution:")
for k, v in prefix.most_common(20):
    print(f"  {k}: {v}")

# Save the units for the patch generator
out = []
for u, a, b, funcs in unit_ranges:
    out.append({"unit": u, "start": a, "end": b})
with open(ROOT / "scratch" / "tmp" / "carve_units.json", "w") as f:
    json.dump(out, f, indent=1)
print(f"\nsaved {len(out)} units to scratch/tmp/carve_units.json")
conn.close()
