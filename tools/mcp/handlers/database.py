#!/usr/bin/env python3
"""Read-only database access for the MCP server."""
from __future__ import annotations

import re
import sqlite3

import db

READ_ONLY = re.compile(r"^\s*(select|with)\b", re.IGNORECASE)
FORBIDDEN = re.compile(
    r"\b(insert|update|delete|drop|alter|create|replace|attach|detach|vacuum|pragma)\b",
    re.IGNORECASE,
)


def _without_literals(sql: str) -> str:
    """Blank string literals and comments so a keyword inside them is not a write.

    `SELECT * FROM finding WHERE claim LIKE '%update%'` is a read, and refusing it made
    the tool answer wrongly for exactly the searches a wave runs over its own findings.
    `PRAGMA query_only` plus sqlite's one-statement-per-execute rule still stop the write.
    """
    out: list[str] = []
    i, n = 0, len(sql)
    while i < n:
        ch = sql[i]
        if ch in ("'", '"'):
            quote = ch
            i += 1
            while i < n:
                if sql[i] == quote:
                    if i + 1 < n and sql[i + 1] == quote:
                        i += 2
                        continue
                    i += 1
                    break
                i += 1
            out.append(" ")
        elif ch == "-" and i + 1 < n and sql[i + 1] == "-":
            end = sql.find("\n", i)
            i = n if end < 0 else end
            out.append(" ")
        elif ch == "/" and i + 1 < n and sql[i + 1] == "*":
            end = sql.find("*/", i + 2)
            i = n if end < 0 else end + 2
            out.append(" ")
        else:
            out.append(ch)
            i += 1
    return "".join(out)


def db_query(sql: str, limit: int = 200) -> dict:
    """Run one SELECT/WITH statement. Writes are refused, not attempted."""
    statement = sql.strip().rstrip(";")
    if not READ_ONLY.match(statement):
        raise ValueError("read-only tool: the statement must start with SELECT or WITH")
    # The scalar function replace(x, a, b) is a read. The statement has already been required
    # to start with SELECT/WITH, so a `replace` followed by `(` cannot be a write statement;
    # blanking it before the keyword scan is what lets a normal analysis query through.
    scanned = re.sub(r"\breplace\s*\(", " ", _without_literals(statement), flags=re.IGNORECASE)
    if FORBIDDEN.search(scanned):
        raise ValueError("read-only tool: write/DDL keywords are not allowed")
    if limit < 1 or limit > 5000:
        raise ValueError("limit must be between 1 and 5000")
    conn = db.connect()
    db.init(conn)
    conn.execute("PRAGMA query_only=1")
    try:
        cur = conn.execute(statement)
    except sqlite3.Error as exc:
        # A wrong column or table is a normal query mistake, not a server fault: raising it
        # as a bare sqlite3.OperationalError sent the whole Python traceback (with absolute
        # paths) back as the tool error, while every other bad argument is one clean line.
        tables = ", ".join(sorted(t[0] for t in conn.execute(
            "SELECT name FROM sqlite_master WHERE type='table'")))
        raise ValueError(f"{exc}; available tables: {tables}") from None
    if cur.description is None:
        raise ValueError("statement returned no columns")
    columns = [d[0] for d in cur.description]
    rows = [dict(zip(columns, row)) for row in cur.fetchmany(limit + 1)]
    truncated = len(rows) > limit
    return {
        "columns": columns,
        "rows": rows[:limit],
        "row_count": min(len(rows), limit),
        "truncated": truncated,
    }


def finding_add(claim: str, topic: str = "wave", evidence: str = "", confidence: str = "medium") -> dict:
    """Record a measured claim, so the next wave inherits it instead of rediscovering it."""
    import time

    conn = db.connect()
    db.init(conn)
    conn.execute(
        "INSERT INTO finding(ts, topic, claim, evidence, confidence) VALUES(?,?,?,?,?)",
        (time.strftime("%s"), topic, claim, evidence, confidence))
    conn.commit()
    row = conn.execute("SELECT COUNT(*) FROM finding").fetchone()[0]
    return {"recorded": True, "topic": topic, "findings_total": row}


def drain_status() -> dict:
    """What the install queue is doing right now, and what is left in it.

    One call instead of a shell pipeline: phase and last event from the watchdog's status file,
    how many manifests are pending, how many of their units are genuinely unmatched, and the
    current matched totals. A wave or an operator should never have to poll the filesystem to know
    whether the drain is working, stuck, or idle.
    """
    import json  # noqa: PLC0415
    import sqlite3  # noqa: PLC0415
    from pathlib import Path  # noqa: PLC0415
    queue = Path("build/scratch/queue")
    out: dict = {}
    try:
        out.update(json.loads((queue / "status.json").read_text()))
    except (OSError, ValueError):
        out["phase"] = "unknown"
    manifests = sorted(queue.glob("pending/*.json"))
    out["pending_manifests"] = len(manifests)
    try:
        conn = sqlite3.connect("file:scratch/data/project.db?mode=ro", uri=True)
        matched = {(m, n) for m, n in conn.execute(
            "SELECT module, name FROM unit WHERE status='matched'")}
        size = {(m, n): b for m, n, b in conn.execute(
            "SELECT module, name, text_size FROM unit")}
        total = conn.execute("SELECT count(*), coalesce(sum(text_size),0) FROM unit").fetchone()
        got = conn.execute(
            "SELECT count(*), coalesce(sum(text_size),0) FROM unit WHERE status='matched'").fetchone()
    except Exception as exc:  # noqa: BLE001
        return {**out, "error": str(exc)}
    seen: set[tuple[str, str]] = set()
    bytes_left = 0
    for path in manifests:
        try:
            entries = json.loads(path.read_text())
        except (OSError, ValueError):
            continue
        for e in entries:
            unit = e.get("unit", "")
            module, _, name = unit.rpartition(":")
            if not name:
                module, name = e.get("module", "main"), unit
            key = (module or "main", name)
            if key not in matched:
                seen.add(key)
    bytes_left = sum(size.get(k, 0) for k in seen)
    out.update({
        "units": total[0], "text_bytes": total[1],
        "matched_units": got[0], "matched_bytes": got[1],
        "pct": round(100.0 * got[1] / total[1], 2) if total[1] else 0.0,
        "queued_unmatched_units": len(seen), "queued_unmatched_bytes": bytes_left,
    })
    return out
