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
    if limit < 1:
        # SQLite reads LIMIT -1 as unlimited: a wave that computed a negative limit got the
        # whole 2,757-row queue in one answer instead of the 40 (or zero) it asked for.
        raise ValueError(f"limit must be at least 1, got {limit} (the default is 40)")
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
    """Distribution of the queue by data-reference label, size band, and measured class.

    `blocker` is deliberately kept - waves still slice on it and the numbers are correct -
    but it is not a work classification and the output says so. A measured sweep of all 2,804
    open units found every label spread across every class: `extab` 1,033 broke down as 388
    lift-fails / 310 shape 75-95 / 306 shape<75 / 28 shape>=95, and 1,026 of those units own
    nothing but the automatic 8-byte `.extab` + 12-byte `.extabindex` pair mwcc emits for any
    function containing a call. Choosing a lane off `blocker` therefore mixes four different
    kinds of work, which is how two waves were dispatched at a block that could not be closed.
    `by_measured_class` is the taxonomy a lane should be chosen from when it is present.
    """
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
    total = sum(r["units"] for r in by_blocker)

    # The measured taxonomy is produced by tools/queue_measure.py. It is optional: a fresh
    # tree has no such table, and a summary must not fail because a lane has not run yet.
    # The rollup is a snapshot, so the classes are computed by joining the census against the
    # live queue: units that installed since the census ran are no longer open and must not
    # inflate a class a lane is about to be pointed at.
    by_measured: list[dict] = []
    measured_rows = 0
    measured_ts = None
    try:
        by_measured = [
            {"cls": c, "units": n, "bytes": size}
            for c, n, size in conn.execute(
                "SELECT m.cls, COUNT(*), SUM(m.bytes)"
                "  FROM queue_measured m"
                "  JOIN queue q ON q.module = m.module AND q.unit = m.unit"
                " GROUP BY m.cls ORDER BY SUM(m.bytes) DESC")
        ]
        measured_rows, measured_ts = conn.execute(
            "SELECT COUNT(*), MAX(ts) FROM queue_measured").fetchone()
    except Exception:  # noqa: BLE001 - no measured census is a state, not an error
        pass

    note = ("blocker is a data-reference label (owns extab / pool / jumptable), not a "
            "work classification, and the two do not line up: measured over all open units, "
            "each label spans lift-fails, shape 75-95, shape<75 and shape>=95. Choose a lane "
            "from by_measured_class when it is present.")
    covered = sum(r["units"] for r in by_measured)
    if not by_measured:
        note += " No measured census yet: run python3 tools/queue_measure.py."
    elif covered < total:
        note += (f" The measured census covers {covered} of {total} open units; the rest are "
                 f"unmeasured, not blocked.")
    # The rollup is a snapshot: it still holds rows for units that installed since it ran.
    # Reporting that raw count as `measured_units` next to class totals that join the live
    # queue is an unexplained gap (2,804 vs 2,757), so the covered count is `measured_units`
    # and the raw snapshot size is named for what it is.
    if by_measured and measured_rows > covered:
        note += (f" The snapshot holds {measured_rows} rows; {measured_rows - covered} of them "
                 f"belong to units that are no longer open and are not counted here.")
    return {"by_blocker": by_blocker, "by_band": by_band,
            "by_measured_class": by_measured,
            "total": total,
            "measured_units": covered,
            "measured_snapshot_rows": measured_rows,
            "measured_ts": measured_ts,
            "note": note}


def resource_playbook() -> str:
    return knowledge.playbook()


def resource_queue() -> str:
    summary = workqueue_summary()
    lines = [f"queue {summary['total']} unmatched units"]
    for row in summary["by_blocker"]:
        lines.append(f"  {row['blocker']:12s} {row['units']:5d} units {row['bytes']:9d} bytes")
    if summary["by_measured_class"]:
        lines.append(f"measured class ({summary['measured_units']} units scored):")
        for row in summary["by_measured_class"]:
            lines.append(f"  {row['cls']:16s} {row['units']:5d} units {row['bytes']:9d} bytes")
    lines.append(summary["note"])
    return "\n".join(lines)
