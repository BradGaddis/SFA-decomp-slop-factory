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
covered = []  # (start, end, unitname)
for u in units:
    for e in u["entries"]:
        m = RANGE_RE.match(e)
        if m and m.group(1) == "text":
            covered.append((int(m.group(2),16), int(m.group(3),16), u["name"]))
covered.sort()

lo = min(a for a,b,_ in covered)
hi = max(b for a,b,_ in covered)

# gaps
gaps = []
cur_end = lo
for a,b,n in covered:
    if a > cur_end:
        gaps.append((cur_end, a))
    if b > cur_end:
        cur_end = b

conn = sqlite3.connect(DB)
conn.row_factory = sqlite3.Row

# All main functions with real address+size
rows = conn.execute(
    "select name, address, size, unit from function where module='main' "
    "and address>0 and size>0 order by address").fetchall()

# Build covered interval check: a function is "covered" if its [address, address+size)
# is fully inside some covered range.
def is_covered(addr, end):
    for a,b,_ in covered:
        if a <= addr and end <= b:
            return True
    return False

uncovered_by_unit = {}
for r in rows:
    addr, end = r["address"], r["address"]+r["size"]
    if is_covered(addr, end):
        continue
    u = r["unit"]
    uncovered_by_unit.setdefault(u, []).append(r)

print(f"total main funcs: {len(rows)}")
print(f"uncovered funcs: {sum(len(v) for v in uncovered_by_unit.values())}")
print(f"uncovered units: {len(uncovered_by_unit)}")

# For each uncovered unit, compute min..max
unit_ranges = {}
for u, funcs in uncovered_by_unit.items():
    mn = min(f["address"] for f in funcs)
    mx = max(f["address"]+f["size"] for f in funcs)
    unit_ranges[u] = (mn, mx, funcs)

# Check: does any unit's range overlap a covered range (partial coverage problem)?
problems = []
for u, (mn, mx, funcs) in sorted(unit_ranges.items(), key=lambda kv: kv[1][0]):
    for a,b,n in covered:
        if mn < b and a < mx:
            problems.append((u, hex(mn), hex(mx), n, hex(a), hex(b)))

print(f"\nunits overlapping covered ranges: {len(problems)}")
for p in problems[:20]:
    print("  ", p)

# Check: gaps not covered by any function
# For each gap, check how many funcs fall inside it
print("\nGap -> func coverage:")
total_gap = 0
total_func_bytes = 0
for gs, ge in gaps:
    nfuncs = sum(1 for r in rows if gs <= r["address"] < ge)
    fbytes = sum(r["size"] for r in rows if gs <= r["address"] < ge)
    total_gap += (ge-gs)
    total_func_bytes += fbytes
    print(f"  {gs:08X}-{ge:08X} ({ge-gs:6d}B): {nfuncs:4d} funcs, {fbytes:6d}B")

print(f"\nTOTAL gap {total_gap}, func bytes {total_func_bytes}")

# Check functions with empty unit
empties = [r for r in rows if not r["unit"] and not is_covered(r["address"], r["address"]+r["size"])]
print(f"\nuncovered funcs with empty unit: {len(empties)}")
for r in empties[:20]:
    print("  ", dict(r))

conn.close()
