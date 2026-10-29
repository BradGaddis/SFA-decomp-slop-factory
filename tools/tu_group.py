#!/usr/bin/env python3
"""Infer original translation-unit boundaries from file-scope symbol ownership.

A file-scope (scope:local) static belongs to exactly one object file, so two
functions that reference the same local object were compiled in the same TU.
Grouping the unmatched units by that relation recovers the object boundaries the
per-function carve destroyed - which is what makes register allocation and shared
pools reproducible (expanding to the true boundary closed the VI library and the
pad/ai library completely).

    python3 tools/tu_group.py            # print candidate TUs, largest first
    python3 tools/tu_group.py --min 2    # only groups with at least 2 units
"""
from __future__ import annotations

import argparse
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import db  # noqa: E402
import match as M  # noqa: E402
import split_data as SD  # noqa: E402


def local_symbols() -> set[str]:
    out = set()
    for line in (ROOT / "config" / "GF7E01" / "symbols.txt").read_text().splitlines():
        m = re.match(r"^(\S+)\s*=.*scope:local", line)
        if m:
            out.add(m.group(1))
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--min", type=int, default=2)
    ap.add_argument("--limit", type=int, default=20)
    args = ap.parse_args(argv)
    conn = db.connect()
    db.init(conn)
    matched = {r[0] for r in conn.execute(
        "select name from unit where module='main' and status='matched'")}
    sizes = {r[0]: r[1] for r in conn.execute(
        "select name, text_size from unit where module='main'")}
    local = local_symbols()
    syms = SD.load_symbols()

    # union-find over units, joined when they reference a shared local symbol
    parent: dict[str, str] = {}

    def find(x: str) -> str:
        parent.setdefault(x, x)
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    def union(a: str, b: str) -> None:
        ra, rb = find(a), find(b)
        if ra != rb:
            parent[rb] = ra

    owner: dict[str, str] = {}
    units = [u for u in sizes if u not in matched
             and (u.startswith(("fn_", "auto_", "sdk_")))]
    for unit in units:
        obj = M.unit_paths("main", unit)["retail"]
        if not obj.is_file():
            continue
        find(unit)
        for name in SD.referenced_data(obj, syms):
            if name not in local:
                continue
            if name in owner:
                union(owner[name], unit)
            else:
                owner[name] = unit
    groups: dict[str, list[str]] = {}
    for unit in units:
        groups.setdefault(find(unit), []).append(unit)
    rows = [(sum(sizes.get(u, 0) for u in g), g) for g in groups.values() if len(g) >= args.min]
    rows.sort(reverse=True, key=lambda r: r[0])
    print(f"{len(rows)} candidate TUs (shared file-scope statics)")
    for size, g in rows[:args.limit]:
        g.sort()
        print(f"{size:6d}B {len(g):3d} units  {g[0]} .. {g[-1]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
