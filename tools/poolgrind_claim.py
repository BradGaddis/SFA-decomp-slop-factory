#!/usr/bin/env python3
"""Lease the REL pool-allocator family in tag order for the w_poolgrind wave.

`claim.py next` orders the atlas by bytes and by words-off, which scatters the family
across its three shapes.  A shape is a template branch: every correction learned on one
`aligned-buffer` body transfers to the next `aligned-buffer` body and to nothing else.
So the lease order is (shape, bytes) inside `w_pool_family`, and a unit that another
agent already holds is skipped rather than stolen.

    python3 tools/poolgrind_claim.py claim --agent w_poolgrind --n 8 [--shape flat]
    python3 tools/poolgrind_claim.py peek [--shape flat]

Rows are written to the shared `claim` table, so the ordinary claim/release tools see
them and `claim.py done|drop` releases them.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DB = ROOT / "scratch" / "data" / "project.db"
LEASE = 3 * 3600
SHAPES = ("aligned-buffer", "flat", "loop")


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB)
    c.row_factory = sqlite3.Row
    return c


def rows(shape: str | None, agent: str, include_held: bool) -> list[dict]:
    c = conn()
    now = time.time()
    q = ("select f.module, f.unit, f.bytes, f.shape, f.status as fam_status,"
         " cl.agent, cl.status as claim_status, cl.lease_until"
         " from w_pool_family f"
         " join unit u on u.module=f.module and u.name=f.unit"
         " left join claim cl on cl.unit=f.unit"
         " where u.status!='matched'")
    params: list = []
    if shape:
        q += " and f.shape=?"
        params.append(shape)
    out = []
    for r in c.execute(q, params):
        live = (r["claim_status"] == "working" and (r["lease_until"] or 0) > now
                and r["agent"] != agent)
        if live and not include_held:
            continue
        if r["claim_status"] in ("done", "dropped") and not include_held:
            continue
        out.append(dict(r))
    out.sort(key=lambda r: (SHAPES.index(r["shape"]), r["bytes"]))
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    for name in ("claim", "peek"):
        p = sub.add_parser(name)
        p.add_argument("--shape", default=None, choices=list(SHAPES))
        if name == "claim":
            p.add_argument("--agent", required=True)
            p.add_argument("--n", type=int, default=8)
        else:
            p.add_argument("--agent", default="w_poolgrind")
    a = ap.parse_args(argv)

    picked = rows(a.shape, a.agent, include_held=False)
    if a.cmd == "peek":
        print(json.dumps(picked, indent=1))
        return 0
    picked = picked[: a.n]
    c = conn()
    now = time.time()
    for r in picked:
        c.execute("insert into claim(unit, module, agent, ts, lease_until, status)"
                  " values(?,?,?,?,?,'working')"
                  " on conflict(unit) do update set agent=excluded.agent, ts=excluded.ts,"
                  " lease_until=excluded.lease_until, status='working'",
                  (r["unit"], r["module"], a.agent, now, now + LEASE))
    c.commit()
    print(json.dumps({"agent": a.agent, "claimed": len(picked),
                      "units": [{k: r[k] for k in ("module", "unit", "bytes", "shape")}
                                for r in picked]}, indent=1))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))
