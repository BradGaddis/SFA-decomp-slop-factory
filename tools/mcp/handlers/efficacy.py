#!/usr/bin/env python3
"""Tool-efficacy loop: suggestions are recorded, outcomes are measured independently.

A tool that proposes an action records a `tool_suggestion` row and returns its id.  The
MEASUREMENT path (body_sweep.one, unit_sections, or a caller) records a `tool_outcome` for
that id.  `tool_effect` then scores every (tool, action) by how often its suggestions were
followed and improved the tuple, so the planners can fund the tools that work and retire the
ones that do not.

The rule that keeps this honest: a suggesting tool never writes its own outcome.  Only the
oracle writes `tool_outcome`, and only the install predicate decides `closed`.
"""
from __future__ import annotations

import json
import math
import time

import paths

ROOT = paths.ROOT


def _connect():
    import db  # noqa: PLC0415
    con = db.connect()
    con.row_factory = __import__("sqlite3").Row
    return con


def _delta_improved(delta) -> bool:
    """Lexicographic sign of a component delta, matching the objective's ordering.

    `any(v > 0)` called [-1, +5, +5, +5] an improvement although the size dimension dropped;
    the tuple is ordered, so the FIRST non-zero component decides.
    """
    for v in delta or []:
        if v:
            return v > 0
    return False


def _json_list(value) -> list:
    if value is None:
        return []
    if isinstance(value, (list, tuple)):
        return list(value)
    try:
        out = json.loads(value)
        return out if isinstance(out, list) else []
    except (TypeError, ValueError):
        return []


def suggestion_add(tool: str, unit: str | None = None, action: str | None = None,
                   payload: dict | None = None, expected_gain: float = 0.0,
                   cost: float = 1.0, wave: str | None = None) -> dict:
    """Record a proposal and return its id.  The proposing tool calls this; the outcome is
    written by the oracle, never here."""
    now = time.time()
    payload_json = json.dumps(payload or {}, default=str)
    con = _connect()
    try:
        # A suggestion on a unit that is then matched can never close; it would sit in the
        # ledger forever and make tool_effect's "followed" denominator lie.  An open
        # suggestion older than a week is stale knowledge: drop it before adding the new one.
        if unit:
            con.execute(
                "DELETE FROM tool_suggestion WHERE unit=? AND ts < ? AND NOT EXISTS ("
                "  SELECT 1 FROM tool_outcome o WHERE o.suggestion_id=tool_suggestion.id)",
                (unit, now - 7 * 86400))
        # Repeated planners (search_plan on every brief) would otherwise create the same
        # open suggestion over and over.  Reuse an identical unfollowed suggestion from the
        # last ten minutes; a followed/measured one is history and gets a new row.
        if unit and action:
            prev = con.execute(
                "SELECT id FROM tool_suggestion s WHERE s.tool=? AND s.unit=? AND s.action=? "
                "  AND s.payload=? AND s.ts>? AND NOT EXISTS ("
                "    SELECT 1 FROM tool_outcome o WHERE o.suggestion_id=s.id) "
                "ORDER BY s.ts DESC LIMIT 1",
                (str(tool), unit, action, payload_json, now - 600)).fetchone()
            if prev:
                return {"suggestion_id": prev[0], "deduped": True, "ts": now,
                        "tool": tool, "unit": unit, "action": action,
                        "expected_gain": expected_gain, "cost": cost,
                        "next": "reuse the open suggestion id"}
        cur = con.execute(
            "INSERT INTO tool_suggestion(ts, tool, unit, action, payload, expected_gain, "
            "cost, wave) VALUES (?,?,?,?,?,?,?,?)",
            (now, str(tool), unit, action, payload_json,
             float(expected_gain or 0), float(cost or 1), wave))
        con.commit()
        return {"suggestion_id": cur.lastrowid, "ts": now, "tool": tool, "unit": unit,
                "action": action, "expected_gain": expected_gain, "cost": cost,
                "next": "measure it and call outcome_record with this id"}
    finally:
        con.close()


def suggestion_list(unit: str | None = None, tool: str | None = None,
                    with_outcome: bool = False, limit: int = 50) -> dict:
    """Recent suggestions, optionally with their outcomes."""
    where, args = [], []
    if unit:
        where.append("s.unit=?")
        args.append(unit)
    if tool:
        where.append("s.tool=?")
        args.append(tool)
    con = _connect()
    try:
        rows = [dict(r) for r in con.execute(
            "SELECT s.* FROM tool_suggestion s"
            + (" WHERE " + " AND ".join(where) if where else "")
            + " ORDER BY s.ts DESC LIMIT ?", (*args, max(1, min(int(limit), 500))))]
        if with_outcome and rows:
            ids = [r["id"] for r in rows]
            outs = [dict(r) for r in con.execute(
                "SELECT * FROM tool_outcome WHERE suggestion_id IN (%s) ORDER BY ts"
                % ",".join("?" * len(ids)), ids)]
            by = {}
            for o in outs:
                by.setdefault(o["suggestion_id"], []).append(o)
            for r in rows:
                r["outcomes"] = by.get(r["id"], [])
    finally:
        con.close()
    return {"count": len(rows), "suggestions": rows,
            "next": ("record an outcome with outcome_record after measuring" if
                     any(not r.get("outcomes") for r in rows if with_outcome) else
                     "no suggestions for that filter" if not rows else
                     "read tool_effect for the aggregate")}


def outcome_record(suggestion_id: int, unit: str | None = None,
                   measured_by: str | None = None, objective: list | None = None,
                   delta: list | None = None, closed: bool = False,
                   path: str | None = None, improved: bool | None = None) -> dict:
    """Record what the ORACLE measured for a suggestion.

    `improved` is any positive component of `delta` when omitted; `closed` is the install
    verdict.  Refuses an unknown suggestion so a typo cannot create orphan efficacy.
    """
    sid = int(suggestion_id)
    con = _connect()
    try:
        row = con.execute("SELECT tool, unit FROM tool_suggestion WHERE id=?", (sid,)).fetchone()
        if row is None:
            return {"error": f"no suggestion with id {sid}"}
        obj = _json_list(objective)
        dlt = _json_list(delta) if delta is not None else None
        if improved is None:
            improved = _delta_improved(dlt) if dlt is not None else False
        con.execute(
            "INSERT INTO tool_outcome(suggestion_id, ts, measured_by, unit, objective, "
            "delta, improved, closed, path) VALUES (?,?,?,?,?,?,?,?,?)",
            (sid, time.time(), measured_by, unit or row["unit"], json.dumps(obj),
             json.dumps(dlt) if dlt is not None else None, 1 if improved else 0,
             1 if closed else 0, path))
        con.commit()
        return {"suggestion_id": sid, "tool": row["tool"], "improved": bool(improved),
                "closed": bool(closed), "next": "tool_effect shows the aggregate"}
    finally:
        con.close()


def tool_effect(tool: str | None = None, action: str | None = None,
                limit: int = 30) -> dict:
    """Per (tool, action): suggestions, how many were followed, improved, closed, and a UCB.

    UCB = improve_rate + sqrt(2 ln(total_followed) / max(followed,1)), so a tool with one
    lucky hit does not dominate a tool with a steady record.
    """
    where, args = [], []
    if tool:
        where.append("s.tool=?")
        args.append(tool)
    if action:
        where.append("s.action=?")
        args.append(action)
    con = _connect()
    try:
        # Aggregate the outcomes per suggestion FIRST: a suggestion measured three times is
        # still one suggestion, and COUNT(*) over the join made it three.
        rows = [dict(r) for r in con.execute(
            "WITH s AS (SELECT id, tool, action, expected_gain, cost FROM tool_suggestion), "
            "     o AS (SELECT suggestion_id, MAX(improved) improved, MAX(closed) closed "
            "           FROM tool_outcome GROUP BY suggestion_id) "
            "SELECT s.tool, s.action, COUNT(*) AS suggestions, "
            "  SUM(CASE WHEN o.suggestion_id IS NOT NULL THEN 1 ELSE 0 END) AS followed, "
            "  SUM(COALESCE(o.improved,0)) AS improved, "
            "  SUM(COALESCE(o.closed,0)) AS closed, "
            "  AVG(s.expected_gain) AS mean_expected, AVG(s.cost) AS mean_cost "
            "FROM s LEFT JOIN o ON o.suggestion_id=s.id "
            + (" WHERE " + " AND ".join(where) if where else "")
            + " GROUP BY s.tool, s.action ORDER BY improved DESC, suggestions DESC LIMIT ?",
            (*args, max(1, min(int(limit), 200))))]
        total_followed = sum(r["followed"] or 0 for r in rows)
    finally:
        con.close()
    out = []
    for r in rows:
        n = r["suggestions"] or 0
        f = r["followed"] or 0
        imp = r["improved"] or 0
        rate = 100.0 * imp / f if f else 0.0
        ucb = rate + (100.0 * math.sqrt(2.0 * math.log(max(total_followed, 2)) / max(f, 1))
                      if f else 0.0)
        out.append({**r, "improve_rate": round(rate, 2), "close_rate":
                    round(100.0 * (r["closed"] or 0) / f, 2) if f else 0.0,
                    "ucb": round(ucb, 2)})
    out.sort(key=lambda r: -r["ucb"])
    return {"tool": tool, "action": action, "cells": out[:max(1, min(int(limit), 200))],
            "total_followed": total_followed,
            "next": ("fund the highest-UCB (tool, action) first; retire a cell whose "
                     "followed>5 and improved=0" if out else
                     "no suggestions recorded yet: a tool must call suggestion_add")}

def efficacy_baseline(limit: int = 20) -> dict:
    """Retrospective efficacy: which provenance and tool actually produced progress.

    This is the association baseline, not a trial. It answers three questions from rows
    that already exist, so a tool has to beat a number instead of a feeling:

      * per source_kind  - bodies, units, improved units (first tuple -> best tuple), best
                           seq/folded, installable bodies, and units the tree now holds
      * per tool         - the same over body_measure.tool, which only started recording
                           when the dispatcher began tagging measurements
      * duplicate rate   - bodies measured more than once, i.e. work already paid for

    `improved` is lexicographic on (size_equal, multiset_equal, seq_exact, folded_exact),
    the project's own ordering, never "any component went up".
    """
    import db  # noqa: PLC0415
    con = db.connect()
    try:
        con.row_factory = __import__("sqlite3").Row
        rows = con.execute(
            "SELECT unit, source_kind, ts, size_equal, multiset_equal, seq_exact, "
            "       folded_exact, installable, sha1 "
            "FROM candidate WHERE source_kind IS NOT NULL AND source_kind != '' "
            "ORDER BY unit, ts").fetchall()
        tools = con.execute(
            "SELECT tool, COUNT(*) AS rows, COUNT(DISTINCT unit) AS units, "
            "       AVG(seq_exact) AS mean_seq, AVG(folded_exact) AS mean_folded "
            "FROM body_measure WHERE tool IS NOT NULL AND tool != '' "
            "GROUP BY tool ORDER BY rows DESC").fetchall()
        calls = con.execute(
            "SELECT tool, COUNT(*) AS calls, COUNT(unit) AS with_unit, "
            "       SUM(verdict = 1) AS ok_calls "
            "FROM mcp_call WHERE ts > ? GROUP BY tool ORDER BY calls DESC",
            (time.time() - 86400,)).fetchall()
    finally:
        con.close()

    def tup(row) -> tuple:
        return (row["size_equal"] or 0, row["multiset_equal"] or 0,
                round(row["seq_exact"] or 0.0, 4), round(row["folded_exact"] or 0.0, 4))

    per_unit: dict[str, dict] = {}
    for row in rows:
        entry = per_unit.setdefault(row["unit"], {
            "first": None, "best": None, "bodies": 0, "installable": False,
            "kinds": set(), "sha1": set()})
        entry["bodies"] += 1
        entry["kinds"].add(row["source_kind"])
        if row["sha1"]:
            entry["sha1"].add(row["sha1"])
        if entry["first"] is None:
            entry["first"] = tup(row)
        current = tup(row)
        if entry["best"] is None or current > entry["best"]:
            entry["best"] = current
        if row["installable"]:
            entry["installable"] = True

    buckets: dict[str, dict] = {}
    for unit, entry in per_unit.items():
        for kind in entry["kinds"]:
            bucket = buckets.setdefault(kind, {
                "source_kind": kind, "units": 0, "bodies": 0, "improved_units": 0,
                "installable_units": 0, "distinct_bodies": set(), "best_seq": [],
                "best_folded": [], "first_seq": []})
            bucket["units"] += 1
            bucket["bodies"] += entry["bodies"]
            bucket["distinct_bodies"].update(entry["sha1"])
            bucket["best_seq"].append(entry["best"][2])
            bucket["best_folded"].append(entry["best"][3])
            bucket["first_seq"].append(entry["first"][2])
            if entry["best"] > entry["first"]:
                bucket["improved_units"] += 1
            if entry["installable"]:
                bucket["installable_units"] += 1
    cells = []
    for bucket in buckets.values():
        units = bucket["units"] or 1
        cells.append({
            "source_kind": bucket["source_kind"],
            "units": bucket["units"], "bodies": bucket["bodies"],
            "improved_units": bucket["improved_units"],
            "improve_rate": round(100.0 * bucket["improved_units"] / units, 2),
            "installable_units": bucket["installable_units"],
            "solve_rate": round(100.0 * bucket["installable_units"] / units, 2),
            "mean_first_seq": round(sum(bucket["first_seq"]) / units, 2),
            "mean_best_seq": round(sum(bucket["best_seq"]) / units, 2),
            "lift_seq": round((sum(bucket["best_seq"]) - sum(bucket["first_seq"])) / units, 2),
            "distinct_bodies": len(bucket["distinct_bodies"]),
        })
    cells.sort(key=lambda c: (-c["units"], c["source_kind"]))
    # A duplicate is the SAME body measured twice for the same unit, not one body reused
    # across units (which is the reuse we want).
    con = db.connect()
    try:
        duplicate_bodies = con.execute(
            "SELECT COALESCE(SUM(n - 1), 0) FROM ("
            "  SELECT unit, sha1, COUNT(*) n FROM candidate"
            "  WHERE sha1 IS NOT NULL AND sha1 != '' GROUP BY unit, sha1 HAVING n > 1)"
        ).fetchone()[0]
    finally:
        con.close()
    measured = len(rows) or 1
    return {
        "tool": "efficacy_baseline",
        "summary": {
            "units_with_provenance": len(per_unit),
            "bodies": len(rows),
            "duplicate_bodies": duplicate_bodies,
            "duplicate_rate": round(100.0 * duplicate_bodies / measured, 2),
            "source_kinds": len(cells),
        },
        "diagnostics": {
            "measure": "improved_units = best tuple > first tuple, lexicographic",
            "bias": "retrospective association: a kind that was tried on easier units wins",
            "tool_attribution": ("body_measure.tool is only populated from the dispatcher "
                                 "tag onward; earlier rows cannot be attributed"),
        },
        "by_source_kind": cells[:max(1, min(int(limit), 200))],
        "by_measure_tool": [
            {"tool": row["tool"], "rows": row["rows"], "units": row["units"],
             "mean_seq": round(row["mean_seq"] or 0.0, 2),
             "mean_folded": round(row["mean_folded"] or 0.0, 2)} for row in tools
        ][:max(1, min(int(limit), 200))],
        "calls_24h": [
            {"tool": row["tool"], "calls": row["calls"], "with_unit": row["with_unit"],
             "ok_calls": row["ok_calls"] or 0} for row in calls
        ][:max(1, min(int(limit), 200))],
        "next": ("a tool must beat the best source_kind's solve_rate at equal cost; use "
                 "tool_effect for followed/improved per suggestion once outcomes exist"),
    }

def tool_value(window_days: float = 30.0, limit: int = 30) -> dict:
    """Per measuring tool: did the bodies it measured beat the incumbent they found?

    Unlike `efficacy_baseline` (provenance), this reads `body_measure.tool`, which the
    dispatcher now fills for every compile. For each unit, walk its measurements in time
    order; a tool's row that beats the best tuple measured BEFORE it is a lift over the
    incumbent. That is the closest honest measure to "this tool improved the unit", and it
    costs no compiles.

    Reported with cost, because a tool that lifts 3 units in 3,000 measurements is a worse
    buy than one that lifts 2 in 40: `lift_per_100` is the number to compare.
    """
    import db  # noqa: PLC0415
    cutoff = time.time() - max(1.0, float(window_days)) * 86400.0
    con = db.connect()
    try:
        con.row_factory = __import__("sqlite3").Row
        rows = con.execute(
            "SELECT unit, tool, ts, size_equal, multiset_equal, seq_exact, folded_exact "
            "FROM body_measure WHERE tool IS NOT NULL AND tool != '' AND ts >= ? "
            "ORDER BY unit, ts", (cutoff,)).fetchall()
        calls = {row["tool"]: dict(row) for row in con.execute(
            "SELECT tool, COUNT(*) AS calls, SUM(verdict = 1) AS ok_calls, "
            "       COUNT(DISTINCT unit) AS call_units "
            "FROM mcp_call WHERE ts >= ? AND tool IS NOT NULL GROUP BY tool", (cutoff,))}
    finally:
        con.close()

    def tup(row) -> tuple:
        return (row["size_equal"] or 0, row["multiset_equal"] or 0,
                round(row["seq_exact"] or 0.0, 4), round(row["folded_exact"] or 0.0, 4))

    stats: dict[str, dict] = {}
    current_unit = None
    incumbent = None
    seen_by_tool: dict[str, tuple] = {}
    for row in rows:
        tool = row["tool"]
        stat = stats.setdefault(tool, {
            "tool": tool, "measurements": 0, "units": set(), "lift_units": set(),
            "exact_bodies": 0, "seq": [], "folded": [], "improved_seq": []})
        stat["measurements"] += 1
        stat["units"].add(row["unit"])
        value = tup(row)
        if row["size_equal"] and row["multiset_equal"]:
            stat["exact_bodies"] += 1
        stat["seq"].append(value[2])
        stat["folded"].append(value[3])
        if row["unit"] != current_unit:
            current_unit = row["unit"]
            incumbent = None
            seen_by_tool = {}
        # The incumbent is the best tuple measured before this tool's row, by ANY tool.
        if incumbent is not None and value > incumbent:
            stat["lift_units"].add(row["unit"])
            stat["improved_seq"].append(round(value[2] - incumbent[2], 4))
        previous = seen_by_tool.get(tool)
        if previous is None or value > previous:
            seen_by_tool[tool] = value
        if incumbent is None or value > incumbent:
            incumbent = value

    job_tools: set[str] = set()
    try:
        import json as _json  # noqa: PLC0415
        manifest = _json.loads((paths.ROOT / "tools" / "mcp" / "tools.json").read_text())
        job_tools = {t["name"] for t in manifest["tools"] if t.get("job")}
    except Exception:  # noqa: BLE001
        job_tools = set()

    cells = []
    for stat in stats.values():
        measurements = stat["measurements"] or 1
        call = calls.get(stat["tool"]) or {}
        cells.append({
            "tool": stat["tool"],
            "measurements": stat["measurements"],
            "units": len(stat["units"]),
            "lift_units": len(stat["lift_units"]),
            # lift_rate is per UNIT (how often this tool moved a unit at all);
            # lift_per_100 is per MEASUREMENT (what each compile bought).
            "lift_rate": round(100.0 * len(stat["lift_units"]) / max(len(stat["units"]), 1), 2),
            "lift_per_100": round(100.0 * len(stat["lift_units"]) / measurements, 2),
            "mean_seq": round(sum(stat["seq"]) / measurements, 2),
            "mean_folded": round(sum(stat["folded"]) / measurements, 2),
            "mean_lift_seq": (round(sum(stat["improved_seq"]) / len(stat["improved_seq"]), 2)
                              if stat["improved_seq"] else 0.0),
            "exact_bodies": stat["exact_bodies"],
            "calls": call.get("calls") or 0,
            "call_units": call.get("call_units") or 0,
            "ok_calls": call.get("ok_calls") or 0,
            "job_tool": stat["tool"] in job_tools,
        })
    cells.sort(key=lambda c: (-c["lift_units"], -c["measurements"]))
    return {
        "tool": "tool_value",
        "summary": {
            "window_days": window_days,
            "tools": len(cells),
            "measured_bodies": len(rows),
            "tools_with_lift": sum(1 for c in cells if c["lift_units"]),
        },
        "diagnostics": {
            "incumbent": "best tuple measured before this row, by any tool, for the same unit",
            "attribution": ("body_measure.tool is the latest measurer of that (body, recipe); "
                            "a body measured twice is credited to the later tool"),
            "job_tool_note": ("job tools return a job handle, so mcp_call.unit is null by "
                              "design; their call_units reads 0 and their unit attribution "
                              "lives entirely in body_measure.tool"),
            "caveat": ("a tool can be credited for a body another tool authored; read "
                       "lift_per_100 beside mean_lift_seq, not alone"),
        },
        "tools": cells[:max(1, min(int(limit), 200))],
        "next": ("fund tools with lift_per_100 above 0 at a call cost the factory can pay; "
                 "retire a tool with 0 lift over many measurements"),
    }

def best_tuple(unit: str, con=None) -> list | None:
    """The best (size_equal, multiset_equal, seq_exact, folded_exact) recorded for a unit.

    Reads both ledgers because they are written at different moments: candidate rows are
    written by cand_store at measurement time, body_measure is buffered per process.
    """
    if not unit:
        return None
    own = con is None
    if own:
        con = _connect()
    best = None
    try:
        for table in ("candidate", "body_measure"):
            row = con.execute(
                "SELECT size_equal, multiset_equal, seq_exact, folded_exact FROM "
                + table + " WHERE unit=? ORDER BY size_equal DESC, multiset_equal DESC, "
                "seq_exact DESC, folded_exact DESC LIMIT 1", (unit,)).fetchone()
            if row is None:
                continue
            tup = (row[0] or 0, row[1] or 0, round(row[2] or 0.0, 4),
                   round(row[3] or 0.0, 4))
            if best is None or tup > best:
                best = tup
    finally:
        if own:
            con.close()
    return list(best) if best else None


def auto_outcome(unit: str, objective: list | None, measured_by: str,
                 previous: list | None = None, closed: bool = False,
                 path: str | None = None) -> dict | None:
    """Close the newest OPEN suggestion for a unit when a measurement moves its tuple.

    The suggesting tool never grades itself: this runs on the measurement path only, and it
    refuses to write when the unit has no open suggestion or no prior tuple to compare.
    `previous` is the incumbent captured BEFORE this measurement (a buffered memo row could
    otherwise be the comparison and hide the delta).
    """
    import json  # noqa: PLC0415
    if not unit or not isinstance(objective, (list, tuple)) or len(objective) != 4:
        return None
    con = _connect()
    try:
        if previous is None:
            previous = best_tuple(unit, con)
        if not previous or len(previous) != 4:
            return None
        row = con.execute(
            "SELECT s.id, s.tool, s.action FROM tool_suggestion s "
            "WHERE s.unit=? AND NOT EXISTS ("
            "  SELECT 1 FROM tool_outcome o WHERE o.suggestion_id=s.id) "
            "ORDER BY s.ts DESC LIMIT 1", (unit,)).fetchone()
        if row is None:
            return None
        delta = [round(float(a or 0) - float(b or 0), 4)
                 for a, b in zip(objective, previous)]
        improved = next((d > 0 for d in delta if d), False)
        con.execute(
            "INSERT INTO tool_outcome(suggestion_id, ts, measured_by, unit, objective, "
            "delta, improved, closed, path) VALUES (?,?,?,?,?,?,?,?,?)",
            (row["id"], time.time(), measured_by, unit, json.dumps(list(objective)),
             json.dumps(delta), 1 if improved else 0, 1 if closed else 0, path))
        con.commit()
        return {"suggestion_id": row["id"], "tool": row["tool"],
                "action": row["action"], "improved": bool(improved), "delta": delta}
    finally:
        con.close()
