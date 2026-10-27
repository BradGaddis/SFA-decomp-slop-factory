#!/usr/bin/env python3
"""Group dtk auto units into likely original translation units.

Auto splits cut a section wherever dtk finds a boundary, which fragments one
original source file into many units. That matters for matching: the compiler
emits one shared constant pool per TU, so every function that loads the same
`.sdata2` double was compiled in the same TU. Splitting them apart forces each
fragment to emit its own pool copy and the link no longer reproduces the DOL.

This tool unions units that reference the same `.sdata2`/`.rodata` object and
reports each group with its text range and data range, which is exactly what a
splits.txt entry for the reconstructed TU needs.

    python3 tools/tu_groups.py                 # summary
    python3 tools/tu_groups.py --group <unit>  # members of one unit's group
    python3 tools/tu_groups.py --splits        # emit suggested splits.txt text
"""
from __future__ import annotations

import argparse
import re
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build" / "GF7E01"
SYMBOLS = ROOT / "config" / "GF7E01" / "symbols.txt"
BIN = ROOT / "build" / "tools" / "binutils"
SYMBOL_RE = re.compile(
    r"^(?P<name>\S+)\s*=\s*\.(?P<section>\w+):(?P<addr>0x[0-9A-Fa-f]+);"
    r"\s*//\s*(?P<attrs>.*)$"
)
RANGE_RE = re.compile(r"# 0x([0-9A-Fa-f]+)\.\.0x([0-9A-Fa-f]+)")
RELOC_RE = re.compile(r"([0-9A-Fa-f]{8}) +([0-9A-Fa-f]{8}) +(\S+) +([0-9A-Fa-f]+) +(\S+)")


def load_symbols() -> dict[str, dict]:
    out = {}
    for line in SYMBOLS.read_text().splitlines():
        m = SYMBOL_RE.match(line.strip())
        if not m:
            continue
        attrs = m.group("attrs")
        sm = re.search(r"size:0x([0-9A-Fa-f]+)", attrs)
        out[m.group("name")] = {
            "section": m.group("section"),
            "addr": int(m.group("addr"), 16),
            "size": int(sm.group(1), 16) if sm else 0,
        }
    return out


def current_unit_names() -> set[str]:
    """Unit names from the last dtk split (config.json is authoritative)."""
    import json
    cfg = BUILD / "config.json"
    if not cfg.is_file():
        return set()
    data = json.loads(cfg.read_text())
    return {u["name"] for u in data["units"]}


def load_units() -> dict[str, dict]:
    units = {}
    wanted = current_unit_names()
    for asm in sorted((BUILD / "asm").glob("*.s")):
        if wanted and asm.stem not in wanted:
            continue
        text = asm.read_text(errors="replace")
        start = end = None
        pending = None
        code = False
        for line in text.splitlines():
            m = RANGE_RE.search(line)
            if m:
                pending = (int(m.group(1), 16), int(m.group(2), 16))
                continue
            stripped = line.strip()
            if stripped.startswith(".text"):
                code = True
                if pending:
                    start, end = pending
                    break
        if not code or start is None:
            continue
        units[asm.stem] = {"start": start, "end": end, "refs": set(), "code": True}
    return units


def load_refs(units: dict[str, dict]) -> None:
    for name, unit in units.items():
        obj = BUILD / "obj" / f"{name}.o"
        if not obj.is_file():
            continue
        proc = subprocess_run([str(BIN / "powerpc-eabi-readelf"), "-rW", str(obj)])
        for line in proc.splitlines():
            m = RELOC_RE.match(line.strip())
            if m:
                unit["refs"].add(m.group(5))


def subprocess_run(cmd: list[str]) -> str:
    import subprocess
    return subprocess.run(cmd, capture_output=True, text=True).stdout


class UnionFind:
    def __init__(self) -> None:
        self.parent: dict[str, str] = {}

    def find(self, x: str) -> str:
        self.parent.setdefault(x, x)
        while self.parent[x] != x:
            self.parent[x] = self.parent[self.parent[x]]
            x = self.parent[x]
        return x

    def union(self, a: str, b: str) -> None:
        ra, rb = self.find(a), self.find(b)
        if ra != rb:
            self.parent[rb] = ra


# Only per-TU data is a group marker. `.sdata2` is the compiler's literal pool;
# `.rodata` here is dominated by per-TU strings and jump tables. Globals in
# `.sdata`/`.data`/`.bss` are shared across TUs and are deliberately excluded.
MARKER_SECTIONS = {"sdata2"}


def build_groups() -> tuple[dict[str, dict], dict[str, list[str]]]:
    symbols = load_symbols()
    units = load_units()
    load_refs(units)

    uf = UnionFind()
    by_symbol: dict[str, list[str]] = defaultdict(list)
    for unit_name, unit in units.items():
        for ref in unit["refs"]:
            info = symbols.get(ref)
            if info and info["section"] in MARKER_SECTIONS:
                by_symbol[ref].append(unit_name)

    for ref, users in by_symbol.items():
        # Only code units are grouped. Data units reference other data (pointer
        # tables) and would pull unrelated units together.
        users = [u for u in users if u in units and units[u]["code"]]
        for other in users[1:]:
            uf.union(users[0], other)

    groups: dict[str, list[str]] = defaultdict(list)
    for unit_name in units:
        groups[uf.find(unit_name)].append(unit_name)

    out = {}
    for root, members in groups.items():
        members.sort(key=lambda n: units[n]["start"])
        ranges = [(units[m]["start"], units[m]["end"]) for m in members]
        # Merge adjacent ranges.
        merged: list[list[int]] = []
        for start, end in ranges:
            if merged and merged[-1][1] == start:
                merged[-1][1] = end
            else:
                merged.append([start, end])
        data_syms = set()
        for member in members:
            if not units[member]["code"]:
                continue
            for ref in units[member]["refs"]:
                info = symbols.get(ref)
                if info and info["section"] in MARKER_SECTIONS:
                    data_syms.add((info["section"], info["addr"], info["size"]))
        out[root] = {"members": members, "ranges": merged,
                     "data": sorted(data_syms)}
    return out, units


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--group", help="print the group containing this unit")
    ap.add_argument("--splits", action="store_true")
    ap.add_argument("--min-members", type=int, default=2)
    args = ap.parse_args(argv)

    groups, units = build_groups()
    total = sum(len(g["members"]) for g in groups.values())
    multi = [g for g in groups.values() if len(g["members"]) >= args.min_members]
    print(f"units={total} groups={len(groups)} multi-unit groups={len(multi)} "
          f"largest={max((len(g['members']) for g in groups.values()), default=0)}")

    if args.group:
        for g in groups.values():
            if args.group in g["members"]:
                print("members:", ", ".join(g["members"]))
                print("ranges:", ", ".join(f"0x{a:X}..0x{b:X}" for a, b in g["ranges"]))
                return 0
        print("not found")
        return 1

    if args.splits:
        for g in sorted(multi, key=lambda g: units[g["members"][0]]["start"]):
            first = g["members"][0]
            print(f"{first}:")
            for a, b in g["ranges"]:
                if b > a:
                    print(f"\t.text       start:0x{a:08X} end:0x{b:08X}")
            # Merge data symbol ranges into one range per section.
            for section in ("sdata2", "rodata"):
                items = sorted(x for x in g["data"] if x[0] == section)
                if not items:
                    continue
                start = items[0][1]
                end = items[0][1] + max(items[0][2], 1)
                for _, addr, size in items[1:]:
                    if addr <= end:
                        end = max(end, addr + max(size, 1))
                    else:
                        print(f"\t.{section:<10s} start:0x{start:08X} end:0x{end:08X}")
                        start, end = addr, addr + max(size, 1)
                print(f"\t.{section:<10s} start:0x{start:08X} end:0x{end:08X}")
        return 0

    for g in sorted(multi, key=lambda g: -len(g["members"]))[:20]:
        print(f"{len(g['members']):3d} units  "
              f"0x{units[g['members'][0]]['start']:08X}  "
              f"{g['members'][0]} .. {g['members'][-1]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
