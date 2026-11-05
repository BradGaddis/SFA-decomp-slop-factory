#!/usr/bin/env python3
"""Rank every shipped-SDK gd function against each unmatched __GDCurrentDL unit.

`sdk_match` only reports exact hits, which tells you nothing when a candidate is one
instruction away.  This prints, for each family unit, the three gd functions whose code
is closest word-for-word, so the mapping (which constant block is which `GDSet*`) is a
lookup with a measured distance instead of a guess.

    python3 tools/w_gd_near.py                       # default recipe sweep
    python3 tools/w_gd_near.py --units fn_80182604 --top 5
"""
from __future__ import annotations

import argparse
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
from w_gd_scan import base_flags, compile_one, func_ranges, family  # noqa: E402

RECIPES = [("GC/2.6", "-O4,p"), ("GC/2.6", "-O3,p"), ("GC/1.3", "-O4,p"),
           ("GC/1.2.5n", "-O4,p"), ("GC/1.0", "-O4,p"), ("GC/1.3.2", "-O4,p")]


def words(b: bytes) -> list[int]:
    return [int.from_bytes(b[i:i + 4], "big") for i in range(0, len(b) - 3, 4)]


def similar(a: bytes, b: bytes) -> float:
    if not a or len(a) != len(b):
        return 0.0
    wa, wb = words(a), words(b)
    if not wa:
        return 0.0
    same = sum(1 for x, y in zip(wa, wb) if x == y)
    return same / len(wa)


def index_gd(recipes, variant, srcdir) -> list[dict]:
    entries = []
    for src in sorted(Path(srcdir).rglob("*.c")):
        for cc, fl in recipes:
            obj = Path("/var/tmp/w_gd/near") / f"{src.stem}-{cc.replace('/', '_')}-{fl.replace(',', '_')}.o"
            flags = base_flags(variant) + [fl]
            if not compile_one(src, obj, cc, flags):
                continue
            data = M.section_bytes(obj).get(".text", b"")
            for name, off, size in func_ranges(obj):
                entries.append({"func": name, "file": src.name, "size": size,
                                "compiler": cc, "flags": fl, "want": variant,
                                "body": data[off:off + size]})
    return entries


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", nargs="*", default=[])
    ap.add_argument("--top", type=int, default=3)
    ap.add_argument("--dirs", nargs="*", default=["src/sdk/gd"])
    ap.add_argument("--variant", default=None, choices=[None, "direct"])
    a = ap.parse_args(argv)
    entries = index_gd(RECIPES, a.variant, ROOT / "src/sdk/gd")
    print(f"{len(entries)} function builds indexed", file=sys.stderr)
    fam = family(ROOT / "scratch/data/project.db")
    for mod, unit, size in sorted(fam, key=lambda r: -r[2]):
        if a.units and unit not in a.units:
            continue
        retail = M.section_bytes(M.unit_paths(mod, unit)["retail"]).get(".text", b"")
        scored = []
        for e in entries:
            s = similar(retail, e["body"])
            if s > 0.60:
                scored.append((s, e))
        scored.sort(key=lambda x: -x[0])
        best = "  ".join(f"{s:.2f} {e['func']}" for s, e in scored[:a.top]) or "-"
        print(f"{size:6d} {unit:26s} {best}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
