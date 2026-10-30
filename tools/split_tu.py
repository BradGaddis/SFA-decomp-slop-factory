#!/usr/bin/env python3
"""Split a multi-function translation unit into one unit per function.

dtk's split is grain, not history: a retail object that holds sixteen functions can be
declared as sixteen units, and each one is then matched, verified and counted on its own.
That matters for the large game TUs (tu_c00..tu_c19, 12-51 KB each) - a TU that has to be
reconstructed in one piece makes no progress until its last byte matches, while its sixteen
functions can be worked independently and each one that closes is real progress.

The function boundaries are already in the split asm (`# .text:0x0 | 0xADDR | size:0xN`),
so this is a pure config rewrite. Sections other than .text stay with a companion unit
named `<unit>_data`, because a function unit should own only its code.

    python3 tools/split_tu.py --check --unit main:tu_c02
    python3 tools/split_tu.py --apply --unit main:tu_c02
    python3 tools/split_tu.py --apply --all-unmatched --min-functions 2
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
VERSION = "GF7E01"
CONF = ROOT / "config" / VERSION
DB = ROOT / "scratch" / "data" / "project.db"

FUNC_RE = re.compile(r"^#\s*\.text:0x[0-9A-Fa-f]+\s*\|\s*0x([0-9A-Fa-f]+)\s*\|\s*size:\s*0x([0-9A-Fa-f]+)")
BLOCK_RE = re.compile(r"^([A-Za-z_][\w]*):\s*$")


def split_path(module: str) -> Path:
    return CONF / module / "splits.txt" if module != "main" else CONF / "splits.txt"


def symbols_path(module: str) -> Path:
    return CONF / module / "symbols.txt" if module != "main" else CONF / "symbols.txt"


def asm_path(module: str, unit: str) -> Path:
    d = ROOT / "build" / VERSION / ("asm" if module == "main" else f"{module}/asm")
    return d / f"{unit}.s"


def functions(module: str, unit: str) -> list[tuple[int, int, str]]:
    """(address, size, name) for every function in the unit's split asm."""
    path = asm_path(module, unit)
    if not path.is_file():
        return []
    out: list[tuple[int, int, str]] = []
    addr = size = None
    for line in path.read_text(errors="replace").splitlines():
        m = FUNC_RE.match(line)
        if m:
            addr, size = int(m.group(1), 16), int(m.group(2), 16)
            continue
        m = re.match(r"^\.fn\s+([^,\s]+)", line)
        if m and addr is not None:
            out.append((addr, size, m.group(1)))
            addr = None
    return out


def blocks(text: str) -> list[tuple[str, list[str]]]:
    out: list[tuple[str, list[str]]] = []
    name = None
    body: list[str] = []
    for line in text.splitlines():
        m = BLOCK_RE.match(line)
        if m:
            if name is not None:
                out.append((name, body))
            name, body = m.group(1), []
        elif name is not None:
            body.append(line)
    if name is not None:
        out.append((name, body))
    return out


def build_block(name: str, lines: list[str]) -> str:
    return name + ":\n" + "\n".join(lines)


def rewrite(module: str, unit: str, apply: bool) -> tuple[int, str]:
    path = split_path(module)
    text = path.read_text()
    parts = text.split("\n\n")
    funcs = functions(module, unit)
    if len(funcs) < 2:
        return 0, "fewer than two functions"
    new: list[str] = []
    replaced = False
    for part in parts:
        blk = blocks(part)
        if blk and blk[0][0] == unit:
            replaced = True
            body = [l for l in blk[0][1] if l.strip()]
            other = [l for l in body if not l.strip().startswith(".text")]
            for addr, size, name in funcs:
                new.append(f"{name}:\n\t.text       start:0x{addr:08X} end:0x{addr+size:08X}")
            if other:
                new.append(f"{unit}_data:\n" + "\n".join(other))
        else:
            new.append(part)
    if not replaced:
        return 0, "unit not found in splits"
    if apply:
        path.write_text("\n\n".join(new))
    return len(funcs), path.name


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit")
    ap.add_argument("--all-unmatched", action="store_true")
    ap.add_argument("--min-functions", type=int, default=2)
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--check", action="store_true")
    args = ap.parse_args(argv)
    targets: list[tuple[str, str]] = []
    if args.unit:
        module, _, name = args.unit.rpartition(":")
        targets.append((module or "main", name))
    elif args.all_unmatched:
        conn = sqlite3.connect(DB)
        unmatched = {
            (m, u) for m, u in conn.execute(
                "SELECT module, unit FROM queue")
        }
        for module, unit in sorted(unmatched):
            if len(functions(module, unit)) >= args.min_functions:
                targets.append((module, unit))
    if not targets:
        print("no targets")
        return 0
    total = 0
    for module, unit in targets:
        n, where = rewrite(module, unit, args.apply)
        total += n
        print(f"{module}:{unit}: {n} functions -> {where}")
    print(f"{total} function unit(s) {'written' if args.apply else 'would be written'}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
