#!/usr/bin/env python3
"""Lease an explicit list of units (a slice decided by band, not by bytes-ascending order).

`tools/claim.py next` orders by words_off and then by size, which hands out the tiny
band first. A wave whose slice is a byte band (main units of 1,024-4,096 bytes) needs to
lease the units it selected from `wall_atlas_unit`, not the global cheap-first queue.
This writes the same `claim` rows claim.py writes, so `claim.py done/drop` and
`claim.py stats` keep working, and a unit leased here is protected from other agents
exactly like a queue lease.

    python3 tools/mid3_claim.py --agent w_mid3 fn_80172EF8 auto_fn_800F61B8_text
    python3 tools/mid3_claim.py --agent w_mid3 --band 1024 4096 --limit 8 --dry
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DB = ROOT / "scratch" / "data" / "project.db"
LEASE = 3 * 3600


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--agent", required=True)
    ap.add_argument("--module", default="main")
    ap.add_argument("--band", nargs=2, type=int, metavar=("MIN", "MAX"))
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--dry", action="store_true")
    ap.add_argument("units", nargs="*")
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    conn.execute("create table if not exists claim (unit text primary key, module text,"
                 " agent text, ts real, lease_until real, status text default 'working',"
                 " why text)")
    now = time.time()
    if a.units:
        rows = [(a.module, u) for u in a.units]
    elif a.band:
        q = ("select a.module, a.unit from wall_atlas_unit a join unit u"
             " on u.module=a.module and u.name=a.unit"
             " where u.status!='matched' and a.module=? and a.bytes between ? and ?"
             " order by case when a.words_off is null then 999 else a.words_off end, a.bytes")
        rows = list(conn.execute(q, (a.module, a.band[0], a.band[1])))
        if a.limit:
            rows = rows[: a.limit]
    else:
        print("give units or --band", file=sys.stderr)
        return 2
    out = []
    for module, unit in rows:
        held = conn.execute("select agent, lease_until, status from claim where unit=?",
                            (unit,)).fetchone()
        if held and held[0] != a.agent and held[2] == "working" and held[1] > now:
            out.append({"unit": unit, "held_by": held[0]})
            continue
        out.append({"unit": unit, "leased": True})
        if not a.dry:
            conn.execute("insert into claim(unit, module, agent, ts, lease_until, status)"
                         " values(?,?,?,?,?,'working') on conflict(unit) do update set"
                         " agent=excluded.agent, ts=excluded.ts,"
                         " lease_until=excluded.lease_until, status='working'",
                         (unit, module, a.agent, now, now + LEASE))
    if not a.dry:
        conn.commit()
    print(json.dumps(out, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
