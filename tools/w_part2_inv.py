#!/usr/bin/env python3
"""w_part2: inventory + ascending work queue for the part2 slice.

Reads /tmp/opencode/part2.json, measures each unit's retail .text size from the
split object, and stores the queue in the project database (w_part2_unit).
No writes outside /var/tmp/w_part2 and the database.

    python3 tools/w_part2_inv.py            # refresh the rows
    python3 tools/w_part2_inv.py --top 30   # print the smallest pending
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
SLICE = Path("/tmp/opencode/part2.json")


def retail_obj(module: str, stem: str) -> Path | None:
    try:
        return Path(M.unit_paths(module, stem)["retail"])
    except Exception:
        return None


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--top", type=int, default=0)
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)

    units = json.loads(SLICE.read_text())["units"]
    conn = sqlite3.connect(DB)
    conn.execute(
        "CREATE TABLE IF NOT EXISTS w_part2_unit ("
        " unit TEXT PRIMARY KEY, module TEXT, stem TEXT, text_size INTEGER,"
        " nfunc INTEGER, status TEXT, ts REAL)")
    rows = []
    for u in units:
        module, _, stem = u.rpartition(":")
        obj = retail_obj(module, stem)
        size = 0
        if obj is not None and obj.is_file():
            size = len(M.section_bytes(obj).get(".text") or b"")
        rows.append((u, module, stem, size))
    conn.executemany(
        "INSERT INTO w_part2_unit (unit, module, stem, text_size, status, ts)"
        " VALUES (?,?,?,?, 'todo', strftime('%s','now'))"
        " ON CONFLICT(unit) DO UPDATE SET text_size=excluded.text_size,"
        " module=excluded.module, stem=excluded.stem",
        rows)
    conn.commit()

    q = ("SELECT unit, text_size FROM w_part2_unit WHERE status!='done'"
         " ORDER BY text_size ASC, unit")
    pending = conn.execute(q).fetchall()
    total = sum(s for _, s in pending)
    if args.json:
        print(json.dumps([{"unit": u, "bytes": s} for u, s in pending]))
        return 0
    print(f"pending {len(pending)} units / {total} B")
    for u, s in pending[: args.top or 20]:
        print(f"{s:6d}  {u}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
