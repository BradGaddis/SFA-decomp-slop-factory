#!/usr/bin/env python3
"""Group unmatched units by instruction-shape so one source can close a family.

retail contains the same routine many times with different constants or call targets: the
same opcode/operand-shape sequence at several addresses. A single reconstruction then closes
every member, which is the cheapest byte in the project. This normalises each function's
instruction stream (opcode, whether a register is the destination/source, whether an
immediate is small/large) and groups the unmatched units that share a shape.

    python3 tools/shape_families.py --min-members 3 --max-bytes 2048
    python3 tools/shape_families.py --json build/scratch/families.json
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
LOADS = {32, 34, 36, 38, 40, 44}


def shape(module: str, unit: str) -> tuple | None:
    data = M.section_bytes(M.unit_paths(module, unit)["retail"]).get(".text", b"")
    if not data or len(data) % 4:
        return None
    out = []
    for i in range(0, len(data), 4):
        w = int.from_bytes(data[i:i + 4], "big")
        op = w >> 26
        rt, ra, rb = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
        if op in (14, 15):
            out.append((op,))
        elif op in LOADS:
            out.append((op, ra == 3, rt == 0, rt == 3))
        elif op in (18, 16):
            out.append((op,))
        else:
            out.append((op, ra == rt, rb == ra, rt, rb))
    return tuple(out)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--min-members", type=int, default=3)
    ap.add_argument("--max-bytes", type=int, default=4096)
    ap.add_argument("--min-bytes", type=int, default=32)
    ap.add_argument("--json")
    args = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    rows = conn.execute(
        "SELECT module, unit, bytes FROM queue WHERE bytes BETWEEN ? AND ?",
        (args.min_bytes, args.max_bytes)).fetchall()
    groups: dict[tuple, list] = defaultdict(list)
    for module, unit, size in rows:
        s = shape(module, unit)
        if s:
            groups[s].append({"module": module, "unit": unit, "bytes": size})
    out = [{"members": v, "bytes": sum(m["bytes"] for m in v)}
           for v in groups.values() if len(v) >= args.min_members]
    out.sort(key=lambda g: -g["bytes"])
    total = sum(g["bytes"] for g in out)
    print(f"{len(out)} families of >={args.min_members} members, {total} bytes")
    for g in out[:20]:
        names = ", ".join(f"{m['module']}:{m['unit']}({m['bytes']}B)" for m in g["members"][:5])
        print(f"  {len(g['members']):2d} units {g['bytes']:5d}B  {names}")
    if args.json:
        Path(args.json).parent.mkdir(parents=True, exist_ok=True)
        Path(args.json).write_text(json.dumps(out, indent=1) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
