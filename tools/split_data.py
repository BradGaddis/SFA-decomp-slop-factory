#!/usr/bin/env python3
"""Give a unit ownership of the data its function actually references.

Every retail `.text` unit that touches a jump table, a string or the shared
2^52 int->float pool currently points at a symbol that lives inside one of the
two giant `.data` blob units, so its C reconstruction can never be promoted: a
standalone TU emits its own copy of the table instead of referencing the one the
linker already places.

This tool assigns those object ranges to the unit that references them, in
`splits.txt`, so dtk splits the blob and the C source can define the table
itself. The linked bytes do not change (the same data still occupies the same
address), which the hash gate then proves.

    python3 tools/split_data.py --unit fn_8013FE14            # report only
    python3 tools/split_data.py --unit fn_8013FE14 --write    # edit splits.txt
"""
from __future__ import annotations

import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CFG = ROOT / "config" / "GF7E01"
READELF = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-readelf"
DATA_SECTIONS = (".data", ".rodata", ".sdata", ".sdata2", ".bss", ".sbss", ".sbss2")


def load_symbols() -> dict[str, tuple[str, int, int]]:
    """name -> (section, address, size) for every data object in symbols.txt."""
    out: dict[str, tuple[str, int, int]] = {}
    pat = re.compile(r"^(\S+)\s*=\s*(\S+):0x([0-9A-Fa-f]+);\s*//\s*type:(\w+)\s+size:0x([0-9A-Fa-f]+)")
    for line in (CFG / "symbols.txt").read_text().splitlines():
        m = pat.match(line)
        if not m:
            continue
        name, sec, addr, typ, size = m.groups()
        if typ != "object" or sec not in DATA_SECTIONS:
            continue
        out[name] = (sec, int(addr, 16), int(size, 16))
    return out


def unit_object(module: str, unit: str) -> Path:
    return ROOT / "build" / "GF7E01" / "obj" / f"{unit}.o"


def referenced_data(obj: Path, symbols: dict[str, tuple[str, int, int]]) -> dict[str, tuple[str, int, int]]:
    rel = subprocess.run([str(READELF), "-rW", str(obj)], capture_output=True, text=True).stdout
    out: dict[str, tuple[str, int, int]] = {}
    for line in rel.splitlines():
        parts = line.split()
        if len(parts) < 5 or not parts[0].startswith("0"):
            continue
        name = parts[4]
        if name in symbols and symbols[name][2]:
            out[name] = symbols[name]
    return out


def assigned_ranges(text: str) -> list[tuple[str, int, int]]:
    out = []
    for line in text.splitlines():
        m = re.search(r"^\s*(\.\w+)\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)", line)
        if m:
            out.append((m.group(1), int(m.group(2), 16), int(m.group(3), 16)))
    return out


def insert_lines(text: str, unit: str, lines: list[str]) -> str:
    out: list[str] = []
    inside = False
    for line in text.splitlines():
        if line and not line.startswith(("\t", " ")) and line.endswith(":"):
            inside = line[:-1] == unit
            out.append(line)
            continue
        out.append(line)
        if inside and line.strip().startswith(".text"):
            out.extend(lines)
            inside = False  # only inject once
    return "\n".join(out) + "\n"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", nargs="+", required=True)
    ap.add_argument("--write", action="store_true")
    args = ap.parse_args(argv)
    symbols = load_symbols()
    path = CFG / "splits.txt"
    text = path.read_text()
    taken = assigned_ranges(text)
    added = 0
    for unit in args.unit:
        obj = unit_object("main", unit)
        if not obj.is_file():
            print(f"{unit}: no retail object")
            continue
        want = referenced_data(obj, symbols)
        if not want:
            print(f"{unit}: no data references")
            continue
        lines = []
        for name, (sec, addr, size) in sorted(want.items(), key=lambda kv: kv[1][1]):
            end = addr + size
            if any(s == sec and a <= addr and end <= e for s, a, e in taken):
                continue
            lines.append(f"\t{sec}\tstart:0x{addr:08X} end:0x{end:08X}")
            taken.append((sec, addr, end))
            print(f"{unit}: claim {name} {sec} 0x{addr:08X}-0x{end:08X}")
        if not lines:
            continue
        text = insert_lines(text, unit, lines)
        added += len(lines)
    if args.write and added:
        path.write_text(text)
        print(f"wrote {added} section range(s) into {path.relative_to(ROOT)}")
    else:
        print(f"{added} section range(s) would be added")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
