#!/usr/bin/env python3
"""MCP handlers for the candidate factory: the repair hand-off in one call."""
from __future__ import annotations

import json
import sqlite3
from pathlib import Path

import paths


def _connect():
    import db  # noqa: PLC0415
    con = db.connect()
    db.init(con)
    # One-time, idempotent DDL so a read before the first wave still answers
    # "no candidate yet" instead of "no such table".
    db.ensure_schema(con)
    return con


def candidate_brief(unit: str, wave: str | None = None, trails: int = 20) -> dict:
    """Everything a repair agent needs about one factory candidate, in one call.

    Returns the best body on disk, its recipe, the progress tuple, the residual
    classes, the trail of search stages (what was tried and what moved the
    tuple), the named next lever, the blocker, the TU cluster if the unit needs a
    join, and the unit's own ledger row.  This replaces opening a lane with
    "read the asm and start typing": the body is already compiled and measured.
    """
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    full = f"{module}:{name}"
    con = _connect()
    try:
        where, args = "unit=?", [full]
        if wave:
            where += " AND wave=?"
            args.append(wave)
        row = con.execute(
            f"SELECT * FROM candidate WHERE {where} ORDER BY ts DESC LIMIT 1",
            args).fetchone()
        if row is None:
            # Fall back to the newest wave for this unit before saying "none".
            row = con.execute(
                "SELECT * FROM candidate WHERE unit=? ORDER BY ts DESC LIMIT 1",
                (full,)).fetchone()
        out: dict = {"unit": full, "module": module, "name": name,
                     "unit_row": resolved.get("row")}
        if row is None:
            out["candidate"] = None
            out["next"] = ("no factory candidate yet: run candidate_factory for this unit, "
                           "or use close_kit/unit_triage for the manual path")
            return out
        cand = dict(row)
        for key in ("not_installable", "residual_json"):
            try:
                cand[key] = json.loads(cand.get(key) or "[]")
            except (ValueError, TypeError):
                pass
        try:
            cand["flags"] = json.loads(cand.get("flags") or "[]")
        except (ValueError, TypeError):
            pass
        out["candidate"] = cand
        trail = [dict(r) for r in con.execute(
            "SELECT stage, strategy, built, objective, improved, installable, verdict, ts "
            "FROM candidate_try WHERE wave=? AND unit=? ORDER BY ts, rowid LIMIT ?",
            (cand["wave"], full, max(1, min(int(trails), 100))))]
        for t in trail:
            try:
                t["objective"] = json.loads(t.get("objective") or "[]")
            except (ValueError, TypeError):
                pass
        out["trail"] = trail
        frontier = con.execute(
            "SELECT * FROM candidate_frontier WHERE wave=? AND unit=?",
            (cand["wave"], full)).fetchone()
        out["frontier"] = dict(frontier) if frontier else None
        claim = con.execute(
            "SELECT lane, expires_at FROM lane_claim WHERE unit=? AND expires_at>?",
            (full, __import__("time").time())).fetchone()
        out["claim"] = dict(claim) if claim else None
        if cand.get("installable"):
            out["next"] = ("installable: submit through land_manifest (or re-run the "
                           "factory with --land); do not rewrite the body")
        elif cand.get("asm_block"):
            out["next"] = ("asm transcription: not installable whatever the sections say - "
                           "write the real C body before repairing packaging")
        elif cand.get("next_lever"):
            out["next"] = f"repair lever: {cand['next_lever']} (blocker: {cand['blocker']})"
        else:
            out["next"] = "inspect the residual with word_repair_propose"
        out["body_path"] = cand.get("path")
        out["body_exists"] = bool(cand.get("path")
                                  and (paths.ROOT / cand["path"]).is_file())
        # The hand-off must not need a second query for the two numbers that decide
        # whether to repair this body or join its translation unit.
        out["rank"] = [cand.get("size_equal") or 0, cand.get("multiset_equal") or 0,
                       cand.get("seq_exact"), cand.get("folded_exact")]
        out["rank_means"] = ("(size_equal, multiset_equal, seq_exact, folded_exact); "
                             "positional_pct is NOT the rank - it falls when a fix "
                             "relocates a block")
        out["tu"] = {"cluster": cand.get("tu_cluster"),
                     "members": cand.get("tu_members") or 0,
                     "ready": cand.get("tu_ready") or 0,
                     "note": (cand.get("next_lever")
                              if cand.get("unit_status") == "needs-tu" else None)}
        return out
    finally:
        con.close()


def candidate_frontier(wave: str | None = None, blocker: str | None = None,
                       limit: int = 25, tu_complete: bool = False,
                       tu_near: int = 0) -> dict:
    """The factory's work list, ranked by the progress tuple, not by positional pct.

    A repair agent needs the units that are CLOSEST first: size-equal before size
    mismatch, bag-equal before a different instruction bag, then sequence.  Filtering
    by blocker turns the same call into "give me the packaging cases", "the compile
    failures", or "the TU joins that are one member short".
    """
    con = _connect()
    try:
        if not wave:
            row = con.execute(
                "SELECT wave FROM candidate_wave WHERE finished IS NOT NULL "
                "ORDER BY finished DESC LIMIT 1").fetchone()
            wave = row["wave"] if row else None
        if not wave:
            return {"wave": None, "rows": [], "note": "no completed wave yet"}
        where, args = "f.wave=?", [wave]
        if blocker:
            where += " AND f.blocker=?"
            args.append(blocker)
        if tu_complete:
            where += (" AND c.unit_status='needs-tu' AND f.tu_members>0 "
                      "AND f.tu_ready>=f.tu_members")
        rows = [dict(r) for r in con.execute(
            "SELECT f.unit, c.unit_status, c.sha1, c.compiler, c.flags, c.post, "
            "       c.size_equal, c.multiset_equal, c.seq_exact, c.folded_exact, "
            "       c.positional_pct, c.installable, f.blocker, f.residual_class, "
            "       f.next_lever, f.tu_cluster, f.tu_members, f.tu_ready, "
            "       f.best_path AS path, c.source_kind "
            "FROM candidate_frontier f LEFT JOIN candidate c "
            "  ON c.wave=f.wave AND c.unit=f.unit "
            f"WHERE {where} "
            "ORDER BY c.size_equal DESC, c.multiset_equal DESC, c.seq_exact DESC LIMIT ?",
            (*args, max(1, min(int(limit), 500))))]
        near = []
        if tu_near:
            # Closing ONE member closes its whole translation unit: a cluster with
            # 1-3 open members is worth more than any single function repair.
            near = [dict(r) for r in con.execute(
                """SELECT m.tu AS tu, COUNT(DISTINCT m.member) AS members,
                          SUM(CASE WHEN u.status='matched' THEN 1
                                   WHEN c.size_equal=1 AND c.seq_exact>=99.99 THEN 1
                                   ELSE 0 END) AS ready
                   FROM w_tujoin_tu_member m
                   LEFT JOIN unit u ON u.module||':'||u.name = m.member
                   LEFT JOIN candidate c ON c.wave=? AND c.unit = m.member
                   GROUP BY m.tu
                   HAVING members - ready BETWEEN 1 AND ?
                   ORDER BY members - ready, members DESC
                   LIMIT ?""",
                (wave, max(1, int(tu_near)), max(1, min(int(limit), 500))))]
            near = [r for r in near if (r["members"] - r["ready"]) <= max(1, int(tu_near))]
        counts = [dict(r) for r in con.execute(
            "SELECT blocker, COUNT(*) n FROM candidate_frontier WHERE wave=? "
            "GROUP BY blocker ORDER BY n DESC", (wave,))]
        return {"wave": wave, "counts_by_blocker": counts, "rows": rows,
                "tu_near": near,
                "rank_means": "(size_equal, multiset_equal, seq_exact, folded_exact); "
                              "positional_pct is reported but is not the order"}
    finally:
        con.close()
