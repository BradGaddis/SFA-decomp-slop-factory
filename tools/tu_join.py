#!/usr/bin/env python3
"""Merge adjacent split units back into one translation unit.

The DOL was split per function, but the original build compiled translation
units: many functions share one `.sdata2` constant pool, one jump table and one
string blob. A per-function unit can never own those, which is why so many
near-exact reconstructions cannot be promoted.

Joining units does not change a single byte of the image - the same code and data
occupy the same addresses - so the hash gate proves the edit is safe before any
source is written. The joined unit then compiles as one C/C++ file, which is also
much cheaper per byte than reconstructing each function separately.

    python3 tools/tu_join.py --units fn_A fn_B fn_C --name tu_80015A00
    python3 tools/tu_join.py --units ... --name ... --write --data
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import split_data as SD  # noqa: E402

SPLITS = ROOT / "config" / "GF7E01" / "splits.txt"
HEADER = re.compile(r"^(\S+):$")
SECTION = re.compile(r"^\t\.(\w+)\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)")


def parse(text: str) -> list[tuple[str, list[str]]]:
    blocks: list[tuple[str, list[str]]] = []
    cur: tuple[str, list[str]] | None = None
    for line in text.splitlines():
        m = HEADER.match(line)
        if m:
            cur = (m.group(1), [])
            blocks.append(cur)
        elif cur is not None:
            cur[1].append(line)
    return blocks


def render(blocks: list[tuple[str, list[str]]]) -> str:
    out = []
    for name, body in blocks:
        out.append(f"{name}:")
        out.extend(l for l in body if l.strip() or True)
    text = "\n".join(out)
    return text.rstrip("\n") + "\n"


def run_batch(path: Path, write: bool, data: bool) -> int:
    """Join many clusters in one pass, so the byte-neutrality check is one build."""
    text = SPLITS.read_text()
    joined = 0
    for line in path.read_text().splitlines():
        line = line.strip()
        if not line or line.startswith("#"):
            continue
        name, _, units = line.partition(":")
        args = ["--units", *units.split(","), "--name", name]
        if data:
            args.append("--data")
        if write:
            args.append("--write")
        joined += main(args)
    print(f"joined {joined} cluster(s)")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", nargs="+")
    ap.add_argument("--name")
    ap.add_argument("--data", action="store_true", help="also merge the referenced data ranges")
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--batch", help="file with one cluster per line: name:unit1,unit2,...")
    args = ap.parse_args(argv)
    if args.batch:
        return run_batch(Path(args.batch), args.write, args.data)
    if not args.units or not args.name:
        ap.error("--units and --name are required unless --batch is used")
    text = SPLITS.read_text()
    blocks = parse(text)
    names = [n for n, _ in blocks]
    missing = [u for u in args.units if u not in names]
    if missing:
        print(f"not in splits.txt: {missing}")
        return 1
    code: list[tuple[int, int]] = []
    body_out: list[str] = []
    for unit in args.units:
        body = blocks[names.index(unit)][1]
        for line in body:
            m = SECTION.match(line)
            if m and m.group(1) == "text":
                code.append((int(m.group(2), 16), int(m.group(3), 16)))
            elif m and args.data:
                pass
        if not any(SECTION.match(l) and SECTION.match(l).group(1) == "text" for l in body):
            rng = SD.unit_code_range(unit)
            if rng:
                code.append(rng)
    if not code:
        print("no code ranges found")
        return 1
    lo, hi = min(a for a, _ in code), max(e for _, e in code)
    lines = [f"\t.text       start:0x{lo:08X} end:0x{hi:08X}"]
    if args.data:
        syms = SD.load_symbols()
        ranges: set[tuple[str, int, int]] = set()
        for unit in args.units:
            obj = SD.unit_object("main", unit)
            if not obj.is_file():
                continue
            for _n, (sec, addr, size) in SD.referenced_data(obj, syms).items():
                if sec in (".data", ".rodata", ".sdata", ".sdata2") and size:
                    ranges.add((sec, addr, addr + size))
        for sec, a, e in sorted(ranges):
            lines.append(f"\t{sec:11s} start:0x{a:08X} end:0x{e:08X}")
    kept = [(n, b) for n, b in blocks if n not in args.units]
    kept.append((args.name, lines + [""]))
    print(f"{args.name}: .text 0x{lo:08X}-0x{hi:08X} from {len(args.units)} units"
          + (f", {len(lines) - 1} data ranges" if args.data else ""))
    if args.write:
        SPLITS.write_text(render(kept))
        print("wrote splits.txt")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
