#!/usr/bin/env python3
"""lane330: materialise the best candidate per claimed unit into an install manifest.

Reads the best (highest folded_exact, then size_equal) candidate row for every unit
claimed by lane330, and writes a manifest of {unit, src, compiler, flags, post:"all"} rows
for manifest_gate to re-measure through the full canonical fixer chain.

Post can be omitted (--no-post) to measure only the default install path.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"


def best_rows(conn, lane: str, only_wall: str | None) -> list[dict]:
    q = """
    SELECT c.unit, c.path, c.compiler, c.flags, c.post, c.suffix,
           c.folded_exact, c.size_equal, c.seq_exact
    FROM candidate c
    JOIN lane_claim l ON c.unit = l.unit
    WHERE l.lane = ?
    """
    args: list = [lane]
    if only_wall:
        q += " AND c.unit IN (SELECT module||':'||unit FROM wall_atlas_unit WHERE wall=?)"
        args.append(only_wall)
    rows = conn.execute(q, args).fetchall()
    best: dict[str, dict] = {}
    for unit, path, compiler, flags, post, suffix, fe, se, sq in rows:
        fe = fe if fe is not None else -1
        se = se if se is not None else 0
        sq = sq if sq is not None else -1
        key = (fe, se, sq)
        cur = best.get(unit)
        if cur is None or key > cur["_key"]:
            best[unit] = {"unit": unit, "path": path, "compiler": compiler,
                          "flags": flags, "post": post or "", "suffix": suffix,
                          "_key": key}
    out = []
    for unit, r in sorted(best.items()):
        try:
            fl = json.loads(r["flags"]) if r["flags"] else []
        except (ValueError, TypeError):
            fl = []
        if not isinstance(fl, list):
            fl = []
        row = {"unit": unit, "src": r["path"], "compiler": r["compiler"] or "GC/1.3",
               "flags": fl}
        if r["post"]:
            row["post"] = r["post"]
        out.append(row)
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--lane", default="lane330")
    ap.add_argument("--wall", default=None)
    ap.add_argument("--out", required=True)
    ap.add_argument("--no-post", action="store_true")
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    try:
        rows = best_rows(conn, a.lane, a.wall)
    finally:
        conn.close()
    if not a.no_post:
        for r in rows:
            r["post"] = "all"
    Path(a.out).write_text(json.dumps(rows, indent=1) + "\n")
    print(f"{len(rows)} rows -> {a.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
