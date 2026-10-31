#!/usr/bin/env python3
"""Accumulated matching knowledge: the playbook, unit screening, the work queue."""
from __future__ import annotations

import db
import knowledge
import paths
import workqueue


def knowledge_playbook(topic: str | None = None, limit: int = 40) -> dict:
    """Findings that were measured on this project, highest-yield lever first."""
    rows = knowledge.findings()
    if topic:
        rows = [r for r in rows if r["topic"] == topic]
    picked, seen = [], set()
    for row in rows:
        claim = row["claim"]
        if claim in seen:
            continue
        seen.add(claim)
        picked.append(row)
    return {
        "count": len(picked),
        "topic": topic,
        "entries": picked[:limit],
        "truncated": len(picked) > limit,
    }


def knowledge_screen(unit: str) -> dict:
    """Can this unit be attempted at all, and what blocks it."""
    resolved = paths.resolve_unit(unit)
    screened = knowledge.screen(resolved["unit"], resolved["module"])
    return {
        "unit": resolved["unit"],
        "module": resolved["module"],
        "blocked": [{"kind": k, "why": w} for k, w in screened["blocked"]],
        "notes": [{"kind": k, "why": w} for k, w in screened["notes"]],
        "hint": knowledge.hint_get(resolved["unit"]),
        "row": resolved["row"],
    }


def _queue_rows(conn, blocker, band, module, limit, band_min=None):
    conn.execute(workqueue.SCHEMA)
    query = "SELECT * FROM queue WHERE 1=1"
    params: list = []
    if band_min:
        query += " AND band > ?"
        params.append(band_min)
    if band:
        query += " AND band <= ?"
        params.append(band)
    if blocker:
        query += " AND blocker = ?"
        params.append(blocker)
    if module:
        query += " AND module = ?"
        params.append(module)
    query += " ORDER BY bytes ASC LIMIT ?"
    params.append(limit)
    return [dict(r) for r in conn.execute(query, params)]


def workqueue_pull(
    blocker: str | None = None,
    band: int | None = None,
    band_min: int | None = None,
    module: str | None = None,
    limit: int = 40,
) -> dict:
    """The next work items, smallest first, each with the blocker that decides its approach."""
    conn = db.connect()
    db.init(conn)
    rows = _queue_rows(conn, blocker, band, module, limit, band_min)
    total = conn.execute("SELECT COUNT(*) FROM queue").fetchone()[0]
    return {
        "count": len(rows),
        "queue_size": total,
        "filters": {"blocker": blocker, "band_max": band, "band_min": band_min,
                    "module": module, "limit": limit},
        "items": rows,
        "note": "" if total else "queue is empty; run python3 tools/workqueue.py --build",
    }


def workqueue_summary() -> dict:
    """Distribution of the queue by blocker and by size band."""
    conn = db.connect()
    db.init(conn)
    conn.execute(workqueue.SCHEMA)
    by_blocker = [
        {"blocker": b, "units": n, "bytes": size}
        for b, n, size in conn.execute(
            "SELECT blocker, COUNT(*), SUM(bytes) FROM queue "
            "GROUP BY blocker ORDER BY SUM(bytes) DESC"
        )
    ]
    by_band = [
        {"band_max": band, "units": n, "bytes": size}
        for band, n, size in conn.execute(
            "SELECT band, COUNT(*), SUM(bytes) FROM queue GROUP BY band ORDER BY band"
        )
    ]
    return {"by_blocker": by_blocker, "by_band": by_band,
            "total": sum(r["units"] for r in by_blocker)}


def resource_playbook() -> str:
    return knowledge.playbook()


def resource_queue() -> str:
    summary = workqueue_summary()
    lines = [f"queue {summary['total']} unmatched units"]
    for row in summary["by_blocker"]:
        lines.append(f"  {row['blocker']:12s} {row['units']:5d} units {row['bytes']:9d} bytes")
    return "\n".join(lines)
