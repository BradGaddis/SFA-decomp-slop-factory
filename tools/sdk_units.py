#!/usr/bin/env python3
"""Carve SDK translation units out of the split and describe their build.

The Dolphin SDK functions in this DOL were identified by name (dtk's symbol
analysis) and matched against public SDK sources. A source file can replace its
split only when every function in its retail range is accounted for by that
file, so this tool computes contiguous, fully-covered ranges and emits:

  * splits.txt entries: one unit per source file, covering exactly that range;
  * config/GF7E01/sdk_units.json: unit -> source, src_dir, mw_version, cflags.

The build flags come from the measured recipe: the prebuilt SDK libraries were
compiled with CodeWarrior 2.3.3 (GC/1.2.5n) and need -I- / -ir / -D__GEKKO__,
while the MSL/TRK/Runtime archives were rebuilt with 2.4.7 (GC/2.6).

    python3 tools/sdk_units.py --write
    python3 tools/sdk_units.py --dry-run
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MATCH_DB = ROOT / "scratch" / "data" / "sdk_match.db"
SYMBOLS = ROOT / "config" / "GF7E01" / "symbols.txt"
SPLITS = ROOT / "config" / "GF7E01" / "splits.txt"
OUT = ROOT / "config" / "GF7E01" / "sdk_units.json"

SDK_CFLAGS = [
    "-nodefaults", "-proc", "gekko", "-align", "powerpc", "-enum", "int",
    "-fp", "hardware", "-Cpp_exceptions", "off", "-maxerrors", "1",
    "-nosyspath", "-fp_contract", "on", "-str", "reuse", "-multibyte",
    "-O4,p", "-inline", "auto", "-D__GEKKO__", "-DSDK_REVISION=1",
    "-I-", "-Iinclude", "-Iinclude/libc", "-Isrc", "-ir", "src", "-cwd", "source",
]


def load_symbols() -> dict[str, tuple[int, int]]:
    out = {}
    for line in SYMBOLS.read_text().splitlines():
        m = re.match(r"^(\S+)\s*=\s*\.text:0x([0-9A-Fa-f]+);\s*//(.*)$", line.strip())
        if not m or "type:function" not in m.group(3):
            continue
        sz = re.search(r"size:0x([0-9A-Fa-f]+)", m.group(3))
        if sz:
            out[m.group(1)] = (int(m.group(2), 16), int(sz.group(1), 16))
    return out


def compiler_for(tag: str) -> str:
    if "125n" in tag:
        return "GC/1.2.5n"
    return "GC/2.6"


def build_plan() -> tuple[list[dict], list[str]]:
    if not MATCH_DB.is_file():
        sys.exit(f"missing {MATCH_DB}; import the SDK match database first")
    symbols = load_symbols()
    conn = sqlite3.connect(MATCH_DB)
    rows = conn.execute("SELECT name, source, compiler FROM sym WHERE matched=1").fetchall()
    by_file: dict[str, list[tuple[str, str]]] = defaultdict(list)
    for name, source, compiler in rows:
        if name not in symbols:
            continue  # .init functions are split into the .init section, not .text
        if source.startswith(("Runtime/", "MSL_C/", "TRK_")):
            continue  # different upstream trees, handled separately
        by_file[source].append((name, compiler))

    units: list[dict] = []
    entries: list[str] = []
    for source, members in sorted(by_file.items()):
        members.sort(key=lambda m: symbols[m[0]][0])
        lo = symbols[members[0][0]][0]
        hi = max(symbols[n][0] + symbols[n][1] for n, _ in members)
        inside = [n for n, (a, s) in symbols.items() if lo <= a < hi]
        covered = {n for n, _ in members}
        if any(n not in covered for n in inside):
            continue  # a gap would be dropped from the link
        compiler = compiler_for(members[0][1])
        # dtk treats '/' in a unit name as a directory and then cannot order the
        # carved range against the auto units, so flatten the name.
        unit = "sdk_" + source.replace("/", "_").replace(".", "_")
        units.append({
            "unit": unit,
            "source": source,
            "src_dir": "src/sdk",
            "mw_version": compiler,
            "cflags": SDK_CFLAGS,
            "start": lo,
            "end": hi,
        })
        entries.append(f"{unit}:\n\t.text       start:0x{lo:08X} end:0x{hi:08X}")
    return units, entries


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args(argv)
    units, entries = build_plan()
    total = sum(u["end"] - u["start"] for u in units)
    print(f"{len(units)} SDK units, {total} bytes")
    for u in units[:10]:
        print(f"  {u['unit']:36s} 0x{u['start']:08X}..0x{u['end']:08X} {u['mw_version']}")
    if args.dry_run or not args.write:
        return 0
    OUT.write_text(json.dumps(units, indent=1) + "\n")
    body = SPLITS.read_text()
    marker = "# --- SDK units (tools/sdk_units.py) ---"
    if marker in body:
        body = body.split(marker)[0].rstrip() + "\n"
    SPLITS.write_text(body.rstrip() + "\n\n" + marker + "\n" + "\n\n".join(entries) + "\n")
    print(f"wrote {OUT.relative_to(ROOT)} and splits entries")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
