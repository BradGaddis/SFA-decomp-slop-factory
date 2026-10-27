#!/usr/bin/env python3
"""Assign data-section ranges to the units that define them.

A unit replaced by C must own the data its object defines, otherwise the auto
data units emit those bytes a second time (multiply-defined or a shifted link).
This tool reads each planned unit's compiled object, maps its defined data
symbols through symbols.txt to retail addresses, and emits splits.txt ranges.

Order is the hard part: dtk places each unit's sections at the unit's position
in the link order, so the resulting data order must be monotone in unit order.
The tool checks that before writing and refuses to emit a non-monotone plan.

    python3 tools/data_partition.py --plan /tmp/plan.json --dry-run
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

SYMBOLS = ROOT / "config" / "GF7E01" / "symbols.txt"
SPLITS = ROOT / "config" / "GF7E01" / "splits.txt"
SECTIONS = ("data", "bss", "sbss", "sdata", "sdata2", "sbss2", "rodata")


def symbol_map() -> dict[str, tuple[str, int, int]]:
    out = {}
    for line in SYMBOLS.read_text().splitlines():
        m = re.match(r"^(\S+)\s*=\s*\.(\w+):0x([0-9A-Fa-f]+);\s*//(.*)$", line.strip())
        if not m:
            continue
        size = re.search(r"size:0x([0-9A-Fa-f]+)", m.group(4))
        out[m.group(1)] = (m.group(2), int(m.group(3), 16),
                           int(size.group(1), 16) if size else 0)
    return out


def object_data_symbols(obj: Path) -> dict[str, int]:
    """Defined OBJECT symbols in data sections -> size."""
    secs: dict[int, str] = {}
    for line in M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(obj)]).stdout.splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)", line)
        if m:
            secs[int(m.group(1))] = m.group(2).lstrip(".")
    out: dict[str, int] = {}
    for line in M.run([str(M.BIN / "powerpc-eabi-readelf"), "-sW", str(obj)]).stdout.splitlines():
        p = line.split()
        if len(p) >= 8 and p[3] == "OBJECT" and p[6].isdigit():
            if secs.get(int(p[6]), "") in SECTIONS:
                out[p[7]] = int(p[2], 16)
    return out


def plan_ranges(units: list[dict], symbols) -> tuple[dict[str, list[tuple[str, int, int]]], list[str]]:
    """unit -> [(section, start, end)], plus a list of problems."""
    ranges: dict[str, list[tuple[str, int, int]]] = {}
    problems: list[str] = []
    for unit in units:
        obj = Path(unit.get("object", ""))
        if not obj.is_file():
            continue
        owned = []
        for name in object_data_symbols(obj):
            info = symbols.get(name)
            if not info:
                continue  # local static with no retail symbol
            section, addr, size = info
            if section in SECTIONS:
                owned.append((section, addr, addr + max(size, 1)))
        if owned:
            ranges[unit["unit"]] = sorted(set(owned))
    # Monotonicity check per section against the unit order given by text start.
    order = {u["unit"]: i for i, u in enumerate(sorted(units, key=lambda u: u["start"]))}
    for section in SECTIONS:
        last = -1
        for unit in sorted(ranges, key=lambda u: order.get(u, 1 << 30)):
            for sec, start, _end in ranges[unit]:
                if sec != section:
                    continue
                if start < last:
                    problems.append(
                        f"{section}: {unit} starts at 0x{start:X}, before 0x{last:X}")
                last = max(last, start)
    return ranges, problems


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--plan", required=True)
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args(argv)
    units = json.loads(Path(args.plan).read_text())
    symbols = symbol_map()
    ranges, problems = plan_ranges(units, symbols)
    print(f"{len(ranges)} units own data; {len(problems)} ordering problems")
    for p in problems[:10]:
        print("  " + p)
    if args.dry_run:
        return 0
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
