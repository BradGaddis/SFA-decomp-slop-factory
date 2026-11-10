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
