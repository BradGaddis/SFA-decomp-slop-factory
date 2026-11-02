#!/usr/bin/env python3
"""Lease units to agents so several can work at once without colliding.

Every wave so far was handed a slice by hand and every wave re-derived what to work on.
That is the coordination cost the project pays per unit, and it is why ten agents produced
less than their sum: two would pick the same unit, one would find the other's partial
answer and stop, and the operator had to re-brief between rounds.

A lease fixes the interface: an agent asks for work, gets N units nobody else holds, and
reports back. Expired leases are reclaimable, so a dead agent does not pin a unit forever.

    python3 tools/claim.py next --agent w_x --n 5 --module main --max-bytes 800
    python3 tools/claim.py done --agent w_x --unit main:fn_8012345
    python3 tools/claim.py drop --agent w_x --unit main:fn_8012345 --why "wall: folded-base"
    python3 tools/claim.py stats

Units come from `wall_atlas_unit` when it exists (it carries the wall, the best body, the
recipe and the first differing instruction), otherwise from `queue`. A claim answers with
everything the agent needs to start, so a unit is never begun without its evidence.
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

SCHEMA = """
create table if not exists claim (
  unit text primary key, module text, agent text, ts real, lease_until real,
  status text default 'working', why text);
create index if not exists claim_agent on claim(agent, status);
"""


def _conn() -> sqlite3.Connection:
    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)
    return conn


def _has(conn, table: str) -> bool:
    return bool(conn.execute(
        "select 1 from sqlite_master where type='table' and name=?", (table,)).fetchone())


def _eligible(conn, module: str | None, max_bytes: int, wall: str | None,
              blocker: str | None, limit: int) -> list[dict]:
    now = time.time()
    if _has(conn, "wall_atlas_unit"):
        q = ("select a.module, a.unit, a.bytes, a.wall, a.words_off, a.best_pct, a.best_src,"
             " a.best_compiler, a.best_flags, a.first_diff_off, a.retail_insn, a.cand_insn"
             " from wall_atlas_unit a join unit u on u.module=a.module and u.name=a.unit"
             " where u.status!='matched' and a.bytes<=?")
        params: list = [max_bytes]
        # queue_audit.py marks atlas rows that the current split cannot install (unit gone,
        # recorded body defines the wrong symbol). Leasing one of those is a wasted session,
        # so the lease path must honour the mark rather than re-deriving the check.
        if _has(conn, "queue_audit_stale"):
            q += (" and not exists (select 1 from queue_audit_stale s"
                  " where s.source='wall_atlas_unit' and s.module=a.module and s.unit=a.unit)")
        if module:
            q += " and a.module=?"
            params.append(module)
        if wall:
            q += " and a.wall=?"
            params.append(wall)
        if blocker:
            q += " and a.blocker=?"
            params.append(blocker)
        # Cheapest and closest first: a unit within a few words of exact is worth more per
        # minute than a 2 KB body nobody has written, and the atlas already knows which.
        q += " order by case when a.words_off is null then 1 else 0 end, a.words_off, a.bytes"
        q += " limit ?"
        params.append(limit * 60)
    else:
        q = ("select q.module, q.unit, q.bytes, q.blocker as wall, null, null, null, null,"
             " null, null, null, null from queue q join unit u"
             " on u.module=q.module and u.name=q.unit where u.status!='matched' and q.bytes<=?")
        params = [max_bytes]
        if module:
            q += " and q.module=?"
            params.append(module)
        q += " order by q.bytes limit ?"
        params.append(limit * 60)
    rows = []
    for r in conn.execute(q, params):
        held = conn.execute("select agent, lease_until, status from claim where unit=?",
                            (r[1],)).fetchone()
        if held and held[2] == 'working' and held[1] > now:
            continue
        if held and held[2] in ('done', 'dropped'):
            continue
        row = ''
        # The atlas records a score against a path, and paths rot: a wave's scratch
        # directory is cleaned, or the same unit was re-worked somewhere else. Handing an
        # agent a unit whose best_src no longer exists wastes the claim, and three such
        # rows were measured in one lease (91% recorded, 68% actual). A cheap existence
        # check removes the worst of it; --verify also re-scores.
        src = dict(zip(("m", "u", "b", "w", "o", "p", "s", "c", "f", "d", "r", "ci"), r))["s"]
        if src and not Path(src).is_file():
            # The unit is still work; only the recorded body is gone. Hand it over with the
            # dead path cleared so the agent does not chase a file that no longer exists.
            src = None
        row = dict(zip(("module", "unit", "bytes", "wall", "words_off", "best_pct",
                        "best_src", "best_compiler", "best_flags", "first_diff_off",
                        "retail_insn", "cand_insn"), r))
        if src is None:
            row["best_src"] = None
        rows.append(row)
        if len(rows) >= limit:
            break
    return rows


def next_work(agent: str, n: int, module: str | None, max_bytes: int, wall: str | None,
              blocker: str | None) -> dict:
    conn = _conn()
    rows = _eligible(conn, module, max_bytes, wall, blocker, n)
    now = time.time()
    for row in rows:
        conn.execute(
            "insert into claim(unit, module, agent, ts, lease_until, status)"
            " values(?,?,?,?,?,'working')"
            " on conflict(unit) do update set agent=excluded.agent, ts=excluded.ts,"
            " lease_until=excluded.lease_until, status='working'",
            (row["unit"], row["module"], agent, now, now + LEASE))
    conn.commit()
    open_now = conn.execute(
        "select count(*) from claim where agent=? and status='working'", (agent,)).fetchone()[0]
    return {"agent": agent, "claimed": len(rows), "open": open_now, "units": rows}


def release(agent: str, unit: str, status: str, why: str) -> dict:
    conn = _conn()
    held = conn.execute("select agent from claim where unit=?", (unit,)).fetchone()
    if held and held[0] != agent:
        raise SystemExit(f"{unit} is leased to {held[0]}, not {agent}")
    conn.execute("update claim set status=?, why=?, lease_until=0 where unit=?",
                 (status, why, unit))
    conn.commit()
    return {"unit": unit, "status": status, "why": why}


def stats() -> dict:
    conn = _conn()
    by_status = [dict(zip(("status", "n"), r)) for r in conn.execute(
        "select status, count(*) from claim group by status")]
    by_agent = [dict(zip(("agent", "working", "done", "dropped"), r)) for r in conn.execute(
        "select agent,"
        " sum(status='working'), sum(status='done'), sum(status='dropped')"
        " from claim group by agent order by 2 desc")]
    expired = conn.execute(
        "select count(*) from claim where status='working' and lease_until < ?",
        (time.time(),)).fetchone()[0]
    return {"by_status": by_status, "by_agent": by_agent, "expired_leases": expired}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    n = sub.add_parser("next")
    n.add_argument("--agent", required=True)
    n.add_argument("--n", type=int, default=5)
    n.add_argument("--module", default=None)
    n.add_argument("--max-bytes", type=int, default=4096)
    n.add_argument("--wall", default=None)
    n.add_argument("--blocker", default=None)
    for name in ("done", "drop"):
        p = sub.add_parser(name)
        p.add_argument("--agent", required=True)
        p.add_argument("--unit", required=True)
        p.add_argument("--why", default="")
    sub.add_parser("stats")
    a = ap.parse_args(argv)
    if a.cmd == "next":
        print(json.dumps(next_work(a.agent, a.n, a.module, a.max_bytes, a.wall, a.blocker),
                         indent=1))
        return 0
    if a.cmd in ("done", "drop"):
        status = "done" if a.cmd == "done" else "dropped"
        print(json.dumps(release(a.agent, a.unit, status, a.why), indent=1))
        return 0
    print(json.dumps(stats(), indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
