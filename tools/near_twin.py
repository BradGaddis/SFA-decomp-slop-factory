#!/usr/bin/env python3
"""Near-twin families: open units whose whole `.text` has the same instruction SHAPE.

`twin_cluster` finds byte-identical `.text`; `open_text_family` finds identical bytes across
modules; `clone_group` groups at function granularity and finds only 4 groups with open
targets. None of them sees the family that keeps appearing by hand: units whose opcode
stream is identical but whose operands, immediates and symbols differ -- the AAB quartet
(`fn_801AAB54/AABE4/AAC74/AAD04`, two immediates apart) and the 8340 trio. One written body
installs for every member.

The shape is one byte per instruction (primary opcode, plus the extended opcode for the
forms that need it), so registers, immediates and branch targets are discarded. Ranking is
open bytes per written body: a 4-member family of 144-byte units is worth 576 B for one
reconstruction.

    python3 tools/near_twin.py                 # build/refresh and print the top
    python3 tools/near_twin.py --min-members 2 --limit 20
"""
from __future__ import annotations

import argparse
import hashlib
import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

DB = ROOT / "scratch" / "data" / "project.db"
SCHEMA = """CREATE TABLE IF NOT EXISTS near_twin (
    sig TEXT PRIMARY KEY, members TEXT NOT NULL, open_units INTEGER NOT NULL,
    open_bytes INTEGER NOT NULL, modules TEXT NOT NULL, insns INTEGER NOT NULL, ts REAL)"""


def _connect() -> sqlite3.Connection:
    con = sqlite3.connect(DB, timeout=60)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=60000")
    con.execute(SCHEMA)
    return con


def _shape(unit: str) -> tuple[str, int] | None:
    import clone_scan as C  # noqa: PLC0415
    import match as M  # noqa: PLC0415
    module, _, name = unit.partition(":")
    path = M.unit_paths(module or "main", name)["retail"]
    text = (M.section_bytes(path) or {}).get(".text") or b""
    if len(text) < 16:
        return None
    words = [int.from_bytes(text[i:i + 4], "big") for i in range(0, len(text) - 3, 4)]
    shape = C.shape(words)
    return hashlib.sha1(shape).hexdigest(), len(words)


def build() -> dict:
    con = _connect()
    try:
        rows = [dict(r) for r in con.execute(
            "SELECT module, name, text_size FROM unit WHERE status != 'matched' "
            "ORDER BY text_size DESC")]
        groups: dict[str, dict] = {}
        for row in rows:
            full = f"{row['module']}:{row['name']}"
            shaped = _shape(full)
            if shaped is None:
                continue
            sig, insns = shaped
            g = groups.setdefault(sig, {"members": [], "bytes": 0, "modules": set(),
                                        "insns": insns})
            g["members"].append(full)
            g["bytes"] += row["text_size"] or 0
            g["modules"].add(row["module"])
        now = time.time()
        con.execute("DELETE FROM near_twin")
        written = 0
        for sig, g in groups.items():
            if len(g["members"]) < 2:
                continue
            con.execute("INSERT OR REPLACE INTO near_twin(sig, members, open_units, "
                        "open_bytes, modules, insns, ts) VALUES (?,?,?,?,?,?,?)",
                        (sig, json.dumps(sorted(g["members"])), len(g["members"]),
                         g["bytes"], ",".join(sorted(g["modules"])), g["insns"], now))
            written += 1
        con.commit()
    finally:
        con.close()
    return {"families": written, "open_units": len(rows)}


def families(limit: int = 50, min_members: int = 2, module: str | None = None,
             unit: str | None = None) -> dict:
    con = _connect()
    try:
        if con.execute("SELECT COUNT(*) FROM near_twin").fetchone()[0] == 0:
            build()
        query = "SELECT * FROM near_twin WHERE open_units >= ?"
        params: list = [max(2, min_members)]
        if module:
            query += " AND (',' || modules || ',') LIKE ?"
            params.append(f"%,{module},%")
        total = con.execute("SELECT COUNT(*) FROM near_twin WHERE open_units >= ?"
                            + (" AND (',' || modules || ',') LIKE ?" if module else ""),
                            ([max(2, min_members)] + ([f"%,{module},%"] if module else []))
                            ).fetchone()[0]
        query += " ORDER BY open_bytes DESC, open_units DESC LIMIT ?"
        params.append(max(1, limit))
        out = []
        for r in con.execute(query, params):
            members = json.loads(r["members"])
            out.append({"signature": r["sig"], "members": members,
                        "open_units": r["open_units"], "open_bytes": r["open_bytes"],
                        "bodies_needed": 1,
                        "payoff_bytes": r["open_bytes"],
                        "modules": r["modules"].split(","), "insns": r["insns"]})
    finally:
        con.close()
    if unit:
        # `unit` used to be silently ignored, so a lane asking about ONE unit got the global
        # top-20 and had to filter client-side. Scope the answer.
        key = unit if ":" in unit else f"{module or 'main'}:{unit}"
        stem = key.rpartition(":")[2]
        scoped = [f for f in out
                  if any(m.rpartition(":")[2] == stem and
                         (m.partition(":")[0] or "main") == key.partition(":")[0]
                         for m in f["members"])]
        return {"unit": key, "families": scoped, "count": len(scoped),
                "note": (f"families containing {key}" if scoped else
                         f"{key} is in no indexed near-twin family"),
                "size_unit": "bytes (open_bytes/payoff_bytes)"}
    return {"families": out, "count": len(out), "total": total,
            "truncated": total > len(out),
            "limit": limit,
            "note": ("the same OPCODE stream with operands/immediates discarded: one "
                     "reconstruction, but members may differ in constants and need a "
                     "constant edit each (this pair did). 'truncated' means more families "
                     "exist than were returned - raise limit.")}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--limit", type=int, default=20)
    ap.add_argument("--min-members", type=int, default=2)
    ap.add_argument("--module")
    ap.add_argument("--refresh", action="store_true")
    a = ap.parse_args(argv)
    out = build() if a.refresh else families(a.limit, a.min_members, a.module)
    print(json.dumps(out, indent=1, default=str))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
