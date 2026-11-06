#!/usr/bin/env python3
"""Census queries: what a unit is made of, and which units were compiled together.

Two snapshots answer questions that waves were re-deriving from the retail objects:

  unit_class.db  scratch/data/unit_class.db, written by tools/unit_classify.py: one row per
                 unit with its extab ownership, memory model, psq class, asm-only mnemonics,
                 translation-unit membership, registered compiler/flags and the verdict.
  tu_cluster     a table in project.db, written by `tools/tu_join.py --rebuild`: one row per
                 address cluster, with its member list and how many members are still open.

Both are read-only here. Every connection is opened with `mode=ro`, so a query can never
write the census or the project, and the staleness flag makes an old snapshot visible
instead of answering from it silently.
"""
from __future__ import annotations

import json
import sqlite3
from datetime import datetime
from pathlib import Path

import paths

UNIT_CLASS_DB = paths.SCRATCH / "unit_class.db"
PROJECT_DB = paths.SCRATCH / "project.db"


def _ro(path: Path) -> sqlite3.Connection:
    """Open one database read-only: `mode=ro` is the guarantee, not a convention."""
    if not path.is_file():
        raise ValueError(f"missing database {paths.relative(path)}")
    conn = sqlite3.connect(f"file:{path}?mode=ro", uri=True, timeout=60)
    conn.row_factory = sqlite3.Row
    return conn


def _mtime(path: Path) -> float | None:
    try:
        return path.stat().st_mtime
    except OSError:
        return None


def _iso(stamp: float | None) -> str | None:
    return datetime.fromtimestamp(stamp).isoformat(timespec="seconds") if stamp else None


def _census_freshness() -> dict:
    """Is the census still a snapshot of the project it claims to describe?

    project.db is written whenever a unit is installed or measured, and its WAL carries the
    newest write (the main file's mtime only moves on a checkpoint), so the comparison uses
    whichever is later.
    """
    census = _mtime(UNIT_CLASS_DB)
    project = _mtime(PROJECT_DB)
    wal = _mtime(PROJECT_DB.with_name(PROJECT_DB.name + "-wal"))
    if wal is not None:
        project = max(project or 0.0, wal)
    if census is None:
        return {
            "census_db": paths.relative(UNIT_CLASS_DB),
            "census_mtime": None,
            "project_mtime": _iso(project),
            "behind_s": None,
            "stale": True,
            "reason": "the census database is missing; run tools/unit_classify.py",
        }
    behind = None if project is None else round(max(0.0, project - census), 1)
    stale = project is not None and project > census
    out = {
        "census_db": paths.relative(UNIT_CLASS_DB),
        "census_mtime": _iso(census),
        "project_mtime": _iso(project),
        "behind_s": behind,
        "stale": stale,
    }
    if stale:
        out["reason"] = (
            f"the census is {behind:.0f}s older than project.db "
            f"({out['census_mtime']} vs {out['project_mtime']}); "
            f"run tools/unit_classify.py to refresh it"
        )
    return out


def _row_dict(row: sqlite3.Row) -> dict:
    """Type the stored text columns: JSON flags, CSV mnemonics, integer extab."""
    data = dict(row)
    try:
        data["flags"] = json.loads(data.get("flags") or "[]")
    except (TypeError, ValueError):
        data["flags"] = []
    data["asm_only"] = [m for m in (data.get("asm_only") or "").split(",") if m]
    data["qr"] = [q for q in (data.get("qr") or "").split(",") if q]
    data["extab"] = bool(data.get("extab"))
    return data


def unit_class_row(unit: str) -> dict:
    """The census row for one unit, with a staleness flag instead of a silent answer.

    This is the `unit_class` census from tools/unit_classify.py. It is distinct from the
    existing `unit_class` tool, which screens one unit live (magic double, queue blocker,
    prior bodies); this one answers from the snapshot and never touches the retail objects.
    """
    module, name = paths.split_unit(unit)
    freshness = _census_freshness()
    if not UNIT_CLASS_DB.is_file():
        return {**freshness, "unit": name, "module": module, "classified": False,
                "row": None, "reason": "not classified: " + freshness["reason"]}
    conn = _ro(UNIT_CLASS_DB)
    try:
        row = conn.execute(
            "SELECT * FROM unit_class WHERE module=? AND name=?", (module, name)
        ).fetchone()
    finally:
        conn.close()
    if row is None:
        near = []
        try:
            conn = _ro(UNIT_CLASS_DB)
            near = [r[0] for r in conn.execute(
                "SELECT name FROM unit_class WHERE module=? AND name LIKE ? LIMIT 5",
                (module, f"%{name[:6]}%"))]
            conn.close()
        except sqlite3.Error:
            pass
        hint = f"; similar: {', '.join(near)}" if near else ""
        out = {"unit": name, "module": module, "classified": False, "row": None,
               **freshness,
               "reason": f"not classified: no census row for {module}:{name}{hint}"}
        return out
    return {"unit": name, "module": module, "classified": True, "row": _row_dict(row),
            **freshness}


def unit_class_summary(module: str = "") -> dict:
    """Verdict counts and bytes for the unmatched units, from the census snapshot."""
    module = (module or "").strip()
    freshness = _census_freshness()
    if not UNIT_CLASS_DB.is_file():
        return {**freshness, "module": module or None, "units": 0, "bytes": 0,
                "by_verdict": [], "reason": freshness["reason"]}
    where = "status!='matched'"
    params: list[str] = []
    if module:
        where += " AND module=?"
        params.append(module)
    conn = _ro(UNIT_CLASS_DB)
    try:
        rows = list(conn.execute(
            "SELECT verdict, COUNT(*) AS units, COALESCE(SUM(text_size), 0) AS bytes "
            f"FROM unit_class WHERE {where} GROUP BY verdict ORDER BY bytes DESC",
            params,
        ))
    finally:
        conn.close()
    total_units = sum(r["units"] for r in rows)
    total_bytes = sum(r["bytes"] for r in rows)
    by_verdict = [
        {"verdict": r["verdict"] or "unknown", "units": r["units"], "bytes": r["bytes"],
         "share_pct": round(100.0 * r["bytes"] / total_bytes, 2) if total_bytes else 0.0}
        for r in rows
    ]
    out = {
        "module": module or None,
        "units": total_units,
        "bytes": total_bytes,
        "by_verdict": by_verdict,
        "note": "unmatched units only; bytes are the split's text_size",
        **freshness,
    }
    return out


def _cluster_members(units_json: str) -> list[str]:
    try:
        members = json.loads(units_json or "[]")
    except (TypeError, ValueError):
        return []
    return [m for m in members if isinstance(m, str)]


def tu_census(module: str = "") -> dict:
    """Multi-member translation-unit clusters that still have open members.

    One row per cluster answers the two questions a join has to price: how many members are
    open and how many bytes they carry, and whether the cluster owns exception tables (an
    extab edge means `-Cpp_exceptions on` is part of the recipe).
    """
    module = (module or "").strip()
    conn = _ro(PROJECT_DB)
    try:
        rows = list(conn.execute(
            "SELECT cluster, module, units, unmatched, unmatched_bytes, text_bytes, "
            "extab_edges, pool_edges, jt_edges FROM tu_cluster"
        ))
        # tu_cluster is a snapshot (`tu_join.py --rebuild`). Returning its `unmatched`
        # answered with work that had already installed, so the same cluster could appear
        # here as open and in tu_members as matched. Recompute from the live unit table.
        live = {f"{r['module']}:{r['name']}": (r["status"], r["text_size"])
                for r in conn.execute("SELECT module, name, status, text_size FROM unit")}
    finally:
        conn.close()
    clusters = []
    for row in rows:
        if module and row["module"] != module:
            continue
        members = _cluster_members(row["units"])
        if len(members) < 2:
            continue
        open_members = [m for m in members
                        if m in live and live[m][0] != "matched"]
        if not open_members:
            continue
        clusters.append({
            "cluster": row["cluster"],
            "module": row["module"],
            "members": len(members),
            "open_members": len(open_members),
            "bytes": sum(live[m][1] or 0 for m in open_members),
            "text_bytes": row["text_bytes"],
            "extab": row["extab_edges"] > 0,
            "extab_edges": row["extab_edges"],
            "pool_edges": row["pool_edges"],
            "jt_edges": row["jt_edges"],
        })
    clusters.sort(key=lambda c: (-c["bytes"], c["cluster"]))
    return {
        "module": module or None,
        "clusters": len(clusters),
        "open_members": sum(c["open_members"] for c in clusters),
        "bytes": sum(c["bytes"] for c in clusters),
        "with_extab": sum(1 for c in clusters if c["extab"]),
        "rows": clusters,
        "note": "clusters with more than one member and at least one unmatched member; "
                "open counts and bytes are recomputed from the live unit table, not the "
                "tu_cluster snapshot",
    }


def tu_members(unit: str) -> dict:
    """The member list of the cluster containing a unit, each member's status and size."""
    module, name = paths.split_unit(unit)
    label = f"{module}:{name}"
    conn = _ro(PROJECT_DB)
    try:
        rows = list(conn.execute(
            "SELECT cluster, module, units, unmatched, unmatched_bytes, text_bytes, "
            "extab_edges FROM tu_cluster"
        ))
        status = {f"{r['module']}:{r['name']}": {"status": r["status"],
                                                 "text_size": r["text_size"]}
                  for r in conn.execute("SELECT module, name, status, text_size FROM unit")}
    finally:
        conn.close()
    found = None
    for row in rows:
        members = _cluster_members(row["units"])
        if label in members:
            found = (row, members)
            break
    if found is None:
        return {"unit": label, "module": module, "found": False, "member_count": 0,
                "members": [],
                "reason": f"{label} is not a member of any cluster in tu_cluster "
                          f"(run tools/tu_join.py --index --rebuild)"}
    row, members = found
    out_members = []
    for member in members:
        mem_module, _, mem_name = member.rpartition(":")
        info = status.get(member)
        known = info is not None
        out_members.append({
            "unit": member,
            "module": mem_module or "main",
            "name": mem_name,
            "status": info.get("status") if info else None,
            "text_size": info.get("text_size") if info else None,
            "known": known,
            # A cluster lists address ranges, so a member need not be a split unit at all.
            # Treating an unknown member as open (`status or 'asm'`) invented work: one
            # cluster reported open_members 2 while its only unit was matched and the other
            # member was not a unit. Unknown is not open.
            "open": bool(known and info.get("status") != "matched"),
        })
    live_open = sum(1 for m in out_members if m["open"])
    return {
        "unit": label,
        "module": module,
        "found": True,
        "cluster": row["cluster"],
        "member_count": len(members),
        "open_members": live_open,
        "snapshot_open_members": row["unmatched"],
        "text_bytes": row["text_bytes"],
        "extab": row["extab_edges"] > 0,
        "members": out_members,
        "note": "the cluster may contain only this unit; member_count==1 means no join "
                "is available" if len(members) < 2 else "",
    }
