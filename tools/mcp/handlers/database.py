#!/usr/bin/env python3
"""Read-only database access for the MCP server."""
from __future__ import annotations

import re

import db

READ_ONLY = re.compile(r"^\s*(select|with)\b", re.IGNORECASE)
FORBIDDEN = re.compile(
    r"\b(insert|update|delete|drop|alter|create|replace|attach|detach|vacuum|pragma)\b",
    re.IGNORECASE,
)


def db_query(sql: str, limit: int = 200) -> dict:
    """Run one SELECT/WITH statement. Writes are refused, not attempted."""
    statement = sql.strip().rstrip(";")
    if not READ_ONLY.match(statement):
        raise ValueError("read-only tool: the statement must start with SELECT or WITH")
    if FORBIDDEN.search(statement):
        raise ValueError("read-only tool: write/DDL keywords are not allowed")
    if limit < 1 or limit > 5000:
        raise ValueError("limit must be between 1 and 5000")
    conn = db.connect()
    db.init(conn)
    conn.execute("PRAGMA query_only=1")
    cur = conn.execute(statement)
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
