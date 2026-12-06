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


# A stated percentage is the atlas's *alignment* score, which credits a word that moved
# to a different offset. measured_pct in atlas_truth is what an install sees. The two
# routinely differ by tens of points on bodies with any length delta, so a lease that
# only carries best_pct sells a unit as a near-miss that is really an authoring job.
OVERSTATED_TOLERANCE = 20.0


def _truth(conn) -> dict[tuple[str, str], dict]:
    if not _has(conn, "atlas_truth"):
        return {}
    return {(r[0], r[1]): dict(measured_pct=r[2], measured_words_off=r[3],
                               truth_ok=r[4], ts=r[5])
            for r in conn.execute(
                "select module,unit,measured_pct,measured_words_off,ok,ts from atlas_truth")}


def _superseding_candidate(conn) -> dict[str, dict]:
    """Newest factory-measured body per unit, for the stale-atlas repair (#1930).

    DEFECT #1930 (auto173_010226): atlas_truth was measured 2026-11-02..11-11, while the
    factory keeps writing candidate rows into 2026-11-25.  Of the 298 open units the lease
    gate refuses as "overstated", 290 have a newest candidate row that is BOTH newer than
    the truth row AND scores above the atlas's own stated_pct - e.g.
    main:auto_fn_80058A14_text: stated 66.45, truth 0.65, candidate 82.82 at ts 1795665196
    versus truth ts 1793657234.  That is not the near-miss trap the refusal was written for;
    it is the factory's real best body, and a lane must be able to lease it.  A row that is
    older than the truth measurement or no better than the atlas claim changes nothing.
    """
    if not _has(conn, "candidate"):
        return {}
    try:
        rows = conn.execute(
            "select c.unit, c.seq_exact, c.ts, c.path, c.sha1 from candidate c "
            "join (select unit, max(ts) mt from candidate where ts is not null "
            "      group by unit) m on m.unit=c.unit and m.mt=c.ts "
            "where c.seq_exact is not null").fetchall()
    except sqlite3.Error:
        return {}
    return {str(r[0]): dict(seq=float(r[1] or 0.0), ts=float(r[2] or 0.0),
                            path=str(r[3] or ""), sha1=str(r[4] or "")) for r in rows}


def _eligible(conn, module: str | None, max_bytes: int, wall: str | None,
              blocker: str | None, limit: int,
              allow_overstated: bool = False, min_bytes: int = 0) -> tuple[list[dict], int]:
    now = time.time()
    if _has(conn, "wall_atlas_unit"):
        q = ("select a.module, a.unit, a.bytes, a.wall, a.words_off, a.best_pct, a.best_src,"
             " a.best_compiler, a.best_flags, a.first_diff_off, a.retail_insn, a.cand_insn"
             " from wall_atlas_unit a join unit u on u.module=a.module and u.name=a.unit"
             " where u.status!='matched' and a.bytes between ? and ?"
             # A row the atlas flagged, or whose only body is a Metrowerks asm block, is not
             # work: the assembler reproduced retail and install_units rejects the block. tu_c16
             # (8860 B, "100%") topped the queue this way once already.
             " and coalesce(a.mislabel,'')='' and coalesce(a.wall,'')!='asm-block'")
        params: list = [min_bytes, max_bytes]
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
             " on u.module=q.module and u.name=q.unit where u.status!='matched' and q.bytes between ? and ?")
        params = [max_bytes]
        if module:
            q += " and q.module=?"
            params.append(module)
        q += " order by q.bytes limit ?"
        params.append(limit * 60)
    rows = []
    # A unit with no atlas row was invisible to the lease path, because the atlas query is the
    # only source. Sixteen mbg0 units (21,121 B) were unworkable for that reason, and the `queue`
    # fallback below is dead code whenever wall_atlas_unit exists. Give the atlas a moment, then
    # add unmatched units the atlas does not describe.
    if _has(conn, "wall_atlas_unit"):
        seen = {(r[0], r[1]) for r in conn.execute(q, params)}
        extra_q = ("select u.module, u.name, u.text_size, coalesce(q.blocker,'text'), null, null,"
                   " null, null, null, null, null, null from unit u"
                   " left join queue q on q.module=u.module and q.unit=u.name"
                   " where u.status!='matched' and u.text_size between ? and ?"
                   " and not exists (select 1 from wall_atlas_unit a"
                   "   where a.module=u.module and a.unit=u.name)"
                   " order by u.text_size limit ?")
        if module:
            extra_q = extra_q.replace(" order by", " and u.module=? order by")
            rows_extra = conn.execute(extra_q, (min_bytes, max_bytes, module, limit * 10)).fetchall()
        else:
            rows_extra = conn.execute(extra_q, (min_bytes, max_bytes, limit * 10)).fetchall()
        keys = ("module", "unit", "bytes", "wall", "words_off", "best_pct",
                "best_src", "best_compiler", "best_flags", "first_diff_off",
                "retail_insn", "cand_insn")
        rows = []
        for r in rows_extra:
            if (r[0], r[1]) in seen:
                continue
            d = dict(zip(keys, r))
            d["measured_words_off"] = None
            d["measured_pct"] = None
            rows.append(d)
    truth = _truth(conn)
    superseding = _superseding_candidate(conn)
    refused = 0
    for r in conn.execute(q, params):
        held = conn.execute("select agent, lease_until, status from claim where unit=?",
                            (r[1],)).fetchone()
        if held and held[2] == 'working' and held[1] > now:
            continue
        # 'done' means the unit was closed. 'dropped' does NOT: it is a report about one
        # attempt, and a unit released without being started is still work. Skipping both
        # stranded six pristine m4 units (fn_8_4711C/473A0/473D0 - three units from one body)
        # where an earlier wave had released them before writing anything. A dropped unit that
        # is still unmatched is offered again; the measured dead ends are demoted by the atlas
        # priors and recorded in `finding`, not by hiding the unit for ever.
        if held and held[2] == 'done':
            continue
        key = (r[0], r[1])
        t = truth.get(key) or {}
        stated = r[5]
        measured = t.get("measured_pct")
        # Refuse the lease unless the caller insists: a unit the atlas advertises at 60%
        # and the install chain measures at 5% is a from-scratch body, and handing it out
        # as a near-miss is exactly the trap that burned two waves.  DEFECT #1930: that
        # comparison is only honest while the atlas row is still the newest measurement.
        # A newer factory body that already beats the atlas's stated score supersedes it,
        # so refusing the lease would hide the factory's own gain from the lane.
        sup = superseding.get(f"{r[0]}:{r[1]}")
        superseded = bool(sup and float(t.get("ts") or 0.0) < sup["ts"]
                          and sup["seq"] > float(stated or 0.0))
        if (not allow_overstated and measured is not None and stated is not None
                and stated - measured > OVERSTATED_TOLERANCE and not superseded):
            refused += 1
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
        # Carry the measurement beside the claim: proximity to close is measured_words_off,
        # not the alignment words_off the atlas sorts on.
        row["stated_pct"] = stated
        row["measured_pct"] = measured
        row["measured_words_off"] = t.get("measured_words_off")
        # Carry the factory's current body beside the stale atlas body so the lane starts
        # from what the factory actually measured, not from a three-week-old claim.
        row["current_pct"] = sup["seq"] if superseded else None
        row["current_ts"] = sup["ts"] if superseded else None
        row["current_path"] = (sup["path"] or None) if superseded else None
        rows.append(row)
        if len(rows) >= limit:
            break
    if not allow_overstated:
        rows.sort(key=lambda x: (x["measured_words_off"] if x["measured_words_off"]
                                 is not None else x["words_off"]
                                 if x["words_off"] is not None else 1 << 30,
                                 x["bytes"] or 0))
    return rows, refused


def next_work(agent: str, n: int, module: str | None, max_bytes: int, wall: str | None,
              blocker: str | None, allow_overstated: bool = False,
              min_bytes: int = 0) -> dict:
    conn = _conn()
    rows, refused = _eligible(conn, module, max_bytes, wall, blocker, n,
                              allow_overstated, min_bytes)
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
    return {"agent": agent, "claimed": len(rows), "open": open_now,
            "refused_overstated": refused, "units": rows}


def release(agent: str, unit: str, status: str, why: str) -> dict:
    """Release a lease, accepting either `stem` or `module:stem`.

    The claim table keys on the bare unit name, so the documented `--unit main:fn_...` form
    updated no rows and silently left the lease at 'working' - one wave reported nine drops
    that changed nothing. Resolve the module-qualified form to the row it names, and refuse
    loudly when neither spelling matches rather than reporting a release that did not happen.
    """
    conn = _conn()
    module, _, stem = unit.partition(":")
    rows = conn.execute("select unit, module, agent from claim where unit=? or unit=?",
                        (unit, stem or unit)).fetchall()
    if not rows:
        raise SystemExit(f"no claim for {unit!r} (tried {unit!r} and {stem or unit!r})")
    if module and len(rows) > 1:
        rows = [r for r in rows if r[1] == module] or rows
    held_unit, held_module, held_agent = rows[0]
    if held_agent and held_agent != agent:
        raise SystemExit(f"{held_unit} is leased to {held_agent}, not {agent}")
    conn.execute("update claim set status=?, why=?, lease_until=0 where unit=? and module=?",
                 (status, why, held_unit, held_module))
    conn.commit()
    return {"unit": f"{held_module}:{held_unit}" if held_module else held_unit,
            "status": status, "why": why}


def truth(unit: str | None, top: int) -> dict:
    """What the install chain measures, beside what the atlas claims."""
    conn = _conn()
    if not _has(conn, "atlas_truth"):
        return {"error": "no atlas_truth table: run tools/atlas_truth.py --measure"}
    sql = ("select module,unit,bytes,stated_pct,measured_pct,stated_words_off,"
           "measured_words_off,ok,recipe,note from atlas_truth")
    if unit:
        m, _, u = unit.rpartition(":")
        if not u:
            m, u = "main", unit
        rows = [dict(zip(("module", "unit", "bytes", "stated_pct", "measured_pct",
                          "stated_words_off", "measured_words_off", "ok", "recipe", "note"),
                         r)) for r in conn.execute(sql + " where module=? and unit=?", (m, u))]
        return {"rows": rows}
    rows = [dict(zip(("module", "unit", "bytes", "stated_pct", "measured_pct",
                      "stated_words_off", "measured_words_off", "ok", "recipe", "note"), r))
            for r in conn.execute(
                sql + " where measured_pct is not null and stated_pct is not null"
                " order by (stated_pct - measured_pct) desc limit ?", (top,))]
    return {"worst_overstated": rows}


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
    # A slice is a band, not just a ceiling: a wave told to work 1,025-2,048 B was handed six
    # units of 136-440 B that another wave owned, because there was no floor to express.
    n.add_argument("--min-bytes", type=int, default=0)
    n.add_argument("--wall", default=None)
    n.add_argument("--blocker", default=None)
    n.add_argument("--allow-overstated", action="store_true",
                   help="lease units whose measured pct is >20 points below the atlas")
    t = sub.add_parser("truth")
    t.add_argument("--unit", default=None, help="module:unit, or omit for the worst rows")
    t.add_argument("--top", type=int, default=20)
    for name in ("done", "drop"):
        p = sub.add_parser(name)
        p.add_argument("--agent", required=True)
        p.add_argument("--unit", required=True)
        p.add_argument("--why", default="")
    sub.add_parser("stats")
    a = ap.parse_args(argv)
    if a.cmd == "next":
        print(json.dumps(next_work(a.agent, a.n, a.module, a.max_bytes, a.wall, a.blocker,
                                   a.allow_overstated, a.min_bytes), indent=1))
        return 0
    if a.cmd == "truth":
        print(json.dumps(truth(a.unit, a.top), indent=1))
        return 0
    if a.cmd in ("done", "drop"):
        status = "done" if a.cmd == "done" else "dropped"
        print(json.dumps(release(a.agent, a.unit, status, a.why), indent=1))
        return 0
    print(json.dumps(stats(), indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
