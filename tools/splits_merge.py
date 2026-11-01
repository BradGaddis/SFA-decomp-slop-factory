#!/usr/bin/env python3
"""Merge a unit's consecutive same-section split ranges into one entry, in place.

dtk emits one section per `start/end` line in splits.txt. When a unit's data is a run of
adjacent tables, the split lists one line per table, so the retail object ends up with
several sections *of the same name* - which no compiler can produce, and which every
comparison collapses (a dict keyed by name keeps the last one). Such a unit can never
audit clean even when its bytes are right.

The original object shipped one `.data` section holding all the tables. The ranges are
adjacent, so merging them reproduces that object exactly: the linked image is
byte-identical (the hash gate still decides), and the unit becomes comparable.

The edit is line-local: every other line of splits.txt, including its blank-line rhythm and
column alignment, is preserved byte for byte.

    python3 tools/splits_merge.py --unit main:fn_80114188
    python3 tools/splits_merge.py --unit main:fn_80114188 --apply
    python3 tools/splits_merge.py --all
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CONF = ROOT / "config" / "GF7E01"
UNIT_RE = re.compile(r"^(\S+):$")
RANGE_RE = re.compile(r"^\t\.(\w+)\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)\s*$")


def scan(lines: list[str]) -> list[dict]:
    """[{name, head_index, ranges: [(line_index, sec, start, end)]}]"""
    units: list[dict] = []
    cur = None
    for i, line in enumerate(lines):
        m = UNIT_RE.match(line)
        if m:
            cur = {"name": m.group(1), "at": i, "ranges": []}
            units.append(cur)
            continue
        r = RANGE_RE.match(line)
        if r and cur is not None:
            cur["ranges"].append((i, r.group(1), int(r.group(2), 16), int(r.group(3), 16)))
    return units


def plan(unit: dict) -> tuple[list[tuple[int, str, int, int]], list]:
    """(kept ranges with new ends, report) after merging adjacent same-section runs."""
    out = []
    merged_any = False
    for idx, sec, start, end in unit["ranges"]:
        if out and out[-1][1] == sec and out[-1][3] == start:
            out[-1] = (out[-1][0], sec, out[-1][2], end)
            merged_any = True
        else:
            out.append((idx, sec, start, end))
    return out, merged_any


def line_for(sec: str, start: int, end: int) -> str:
    # dtk's own column rhythm: name left-justified to 12 columns.
    return f"\t.{sec:<11}start:0x{start:08X} end:0x{end:08X}".rstrip()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--apply", action="store_true")
    args = ap.parse_args(argv)
    path = CONF / "splits.txt"
    lines = path.read_text().split("\n")
    units = scan(lines)
    if args.unit:
        want = (args.unit.rpartition(":")[2] or args.unit)
        units = [u for u in units if u["name"] == want]
    todo = []
    for u in units:
        kept, changed = plan(u)
        if changed:
            todo.append((u, kept))
    if not todo:
        print("splits_merge: nothing to merge")
        return 0
    for u, kept in todo:
        before = ", ".join(f".{s}[{a:#x}..{b:#x}]" for _i, s, a, b in u["ranges"])
        after = ", ".join(f".{s}[{a:#x}..{b:#x}]" for _i, s, a, b in kept)
        print(f"{u['name']}: {len(u['ranges'])} -> {len(kept)}\n  {before}\n  {after}")
    if not args.apply:
        return 0
    for u, kept in todo:
        drop = {i for i, _s, _a, _b in u["ranges"]} - {i for i, _s, _a, _b in kept}
        for i, sec, start, end in kept:
            lines[i] = line_for(sec, start, end)
        for i in sorted(drop, reverse=True):
            del lines[i]
    path.write_text("\n".join(lines))
    print(f"splits_merge: wrote {path.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
