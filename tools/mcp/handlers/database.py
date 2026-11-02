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
    if FORBIDDEN.search(_without_literals(statement)):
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
