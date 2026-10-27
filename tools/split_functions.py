#!/usr/bin/env python3
"""Split a multi-function unit into one unit per function.

Auto splits sometimes keep several functions in one unit. Matching is
all-or-nothing at unit granularity, so one stubborn function blocks the rest.
This tool rewrites splits.txt, replacing the unit's range with one explicit unit
per function (taken from symbols.txt), then validates by split+link+hash and
restores splits.txt if the reconstruction does not verify.

    python3 tools/split_functions.py --unit auto_03_8000DE20_text
    python3 tools/split_functions.py --unit auto_03_8000DE20_text --write
"""
from __future__ import annotations

import argparse
import re
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import tu_groups as T  # noqa: E402
import promote_tus as P  # noqa: E402

SPLITS = ROOT / "config" / "GF7E01" / "splits.txt"
SYMBOLS = ROOT / "config" / "GF7E01" / "symbols.txt"


def functions_in(start: int, end: int) -> list[tuple[str, int, int]]:
    """(name, start, end) for every function symbol inside a text range."""
    out = []
    for line in SYMBOLS.read_text().splitlines():
        m = re.match(r"^(\S+)\s*=\s*\.text:0x([0-9A-Fa-f]+);\s*//(.*)$", line.strip())
        if not m or "type:function" not in m.group(3):
            continue
        addr = int(m.group(2), 16)
        size = re.search(r"size:0x([0-9A-Fa-f]+)", m.group(3))
        if not size:
            continue
        n = int(size.group(1), 16)
        if start <= addr and addr + n <= end:
            out.append((m.group(1), addr, addr + n))
    out.sort(key=lambda f: f[1])
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--min-functions", type=int, default=2)
    args = ap.parse_args(argv)

    units = T.load_units()
    if args.unit not in units:
        sys.exit(f"unknown unit {args.unit}")
    u = units[args.unit]
    funcs = functions_in(u["start"], u["end"])
    if len(funcs) < args.min_functions:
        sys.exit(f"{args.unit} has {len(funcs)} function(s)")
    print(f"{args.unit}: {len(funcs)} functions")
    for name, s, e in funcs:
        print(f"  {name} 0x{s:08X}..0x{e:08X}")
    if not args.write:
        return 0

    backup = SPLITS.with_suffix(".txt.bak")
    shutil.copyfile(SPLITS, backup)
    text = SPLITS.read_text()
    # Replace the unit's block (name + .text range) with per-function units.
    pattern = re.compile(
        rf"^{re.escape(args.unit)}:\n(?:\t.*\n)*", re.M)
    replacement = []
    for name, s, e in funcs:
        replacement.append(f"{name}:\n\t.text       start:0x{s:08X} end:0x{e:08X}\n")
    text = pattern.sub("".join(replacement), text, count=1)
    SPLITS.write_text(text)
    if not P.link_ok():
        shutil.copyfile(backup, SPLITS)
        P.link_ok()
        print("validation failed; splits.txt restored", file=sys.stderr)
        return 1
    backup.unlink()
    print("splits.txt updated")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
