#!/usr/bin/env python3
"""The latency ledger: one row per MCP call, so throttling is a number, not a feeling.

Serialisation used to be invisible. The reader loop took a line, ran the handler to
completion and wrote the reply, so a slow call queued every other agent's call behind
it with no trace anywhere. `queued_ms` is the cost of that queue: time from the moment
the server read the request to the moment a worker started the handler. `ran_ms` is the
handler itself. A tool can be slow (ran_ms) and perfectly healthy; a tool that is fast
but waits (queued_ms) means the server is the bottleneck.

Recording never fails a call. A metrics write that raised would turn a broken ledger
into a broken tool, which is the wrong way round; it prints to stderr once instead.
"""
from __future__ import annotations

import json
import threading
import time

_LOCK = threading.Lock()
_READY = False
_BROKEN = False


def _connect():
    global _READY
    import db  # noqa: PLC0415 - sqlite is opened at call time, not at server boot

    conn = db.connect()
    if not _READY:
        db.ensure_schema(conn)  # creates mcp_call from _EXTRA_SCHEMA; idempotent
        _READY = True
    return conn


def effect(reply: dict | None) -> dict:
    """What the call produced: unit, body hash, progress tuple, install verdict.

    A call ledger without an effect measures traffic, not value. Only fields the handler
    actually returned are recorded - an empty dict is honest ("this tool produced no body"),
    never a zero tuple that would look like a measured regression.
    """
    if not isinstance(reply, dict):
        return {}
    result = reply.get("result")
    data = result.get("structuredContent") if isinstance(result, dict) else None
    if not isinstance(data, dict):
        return {}
    out: dict = {}
    unit = data.get("unit")
    if isinstance(unit, str) and unit:
        out["unit"] = unit[:200]
    sha = data.get("obj_sha") or data.get("sha1")
    if isinstance(sha, str) and sha:
        out["body_sha"] = sha[:64]
    summary = data.get("summary") if isinstance(data.get("summary"), dict) else {}
    tup = summary.get("tuple") if summary else None
    if tup is None and isinstance(summary.get("best"), dict):
        tup = summary["best"].get("tuple")
    if tup is None:
        tup = data.get("tuple")
    if isinstance(tup, (list, tuple)):
        out["objective"] = json.dumps(list(tup)[:4])
    verdict = data.get("ok")
    if verdict is None:
        verdict = summary.get("ok")
    if isinstance(verdict, bool):
        out["verdict"] = 1 if verdict else 0
    return out


def record(tool: str, side_effect: str, workers: int, queued_ms: float,
           ran_ms: float, ok: bool, error: str | None = None,
           call_effect: dict | None = None) -> None:
    global _BROKEN
    if _BROKEN:
        return
    try:
        with _LOCK:
            conn = _connect()
            try:
                fx = call_effect or {}
                conn.execute(
                    "INSERT INTO mcp_call (ts, tool, side_effect, workers, queued_ms,"
                    " ran_ms, ok, error, unit, body_sha, objective, verdict) "
                    "VALUES (?,?,?,?,?,?,?,?,?,?,?,?)",
                    (time.time(), tool, side_effect, workers, round(queued_ms, 1),
                     round(ran_ms, 1), 1 if ok else 0, (error or "")[:400] or None,
                     fx.get("unit"), fx.get("body_sha"), fx.get("objective"),
                     fx.get("verdict")),
                )
                conn.commit()
            finally:
                conn.close()
    except Exception as exc:  # noqa: BLE001 - the ledger must never break a tool
        _BROKEN = True
        import sys  # noqa: PLC0415

        print(f"sfa: latency ledger disabled ({type(exc).__name__}: {exc})",
              file=sys.stderr)


def _pct(values: list[float], fraction: float) -> float:
    if not values:
        return 0.0
    ordered = sorted(values)
    index = min(len(ordered) - 1, max(0, int(round(fraction * (len(ordered) - 1)))))
    return ordered[index]


def summary(minutes: float = 60.0, workers: int = 0) -> dict:
    """Per-tool queue wait and run time over the window; worst queue first."""
    with _LOCK:
        conn = _connect()
        try:
            rows = conn.execute(
                "SELECT tool, side_effect, queued_ms, ran_ms, ok "
                "FROM mcp_call WHERE ts >= ?", (time.time() - minutes * 60,)
            ).fetchall()
        finally:
            conn.close()
    buckets: dict[str, dict] = {}
    for tool, side_effect, queued, ran, ok in rows:
        entry = buckets.setdefault(tool, {"tool": tool, "side_effect": side_effect,
                                          "calls": 0, "errors": 0,
                                          "queued": [], "ran": []})
        entry["calls"] += 1
        entry["errors"] += 0 if ok else 1
        entry["queued"].append(queued or 0.0)
        entry["ran"].append(ran or 0.0)
    tools = []
    for entry in buckets.values():
        tools.append({
            "tool": entry["tool"],
            "side_effect": entry["side_effect"],
            "calls": entry["calls"],
            "errors": entry["errors"],
            "queue_p50_ms": round(_pct(entry["queued"], 0.50), 1),
            "queue_p95_ms": round(_pct(entry["queued"], 0.95), 1),
            "queue_max_ms": round(max(entry["queued"]), 1),
            "run_p50_ms": round(_pct(entry["ran"], 0.50), 1),
            "run_p95_ms": round(_pct(entry["ran"], 0.95), 1),
        })
    tools.sort(key=lambda row: row["queue_p95_ms"], reverse=True)
    every = [value for entry in buckets.values() for value in entry["queued"]]
    return {
        "window_minutes": minutes,
        "workers": workers,
        "calls": len(rows),
        "queue_p50_ms": round(_pct(every, 0.50), 1) if every else 0.0,
        "queue_p95_ms": round(_pct(every, 0.95), 1) if every else 0.0,
        "queue_max_ms": round(max(every), 1) if every else 0.0,
        "mean_calls_per_minute": round(len(rows) / minutes, 2) if minutes else 0.0,
        "verdict": ("throttled" if every and _pct(every, 0.95) > 1000 else "healthy"),
        "tools": tools[:40],
    }


def reset() -> int:
    with _LOCK:
        conn = _connect()
        try:
            count = conn.execute("SELECT COUNT(*) FROM mcp_call").fetchone()[0]
            conn.execute("DELETE FROM mcp_call")
            conn.commit()
        finally:
            conn.close()
    return count


def series(minutes: float = 60.0, buckets_: int = 12) -> dict:
    """Calls and p95 queue wait per equal time bucket, to see the shape of a stall."""
    now = time.time()
    width = minutes * 60 / max(1, buckets_)
    with _LOCK:
        conn = _connect()
        try:
            rows = conn.execute(
                "SELECT ts, queued_ms, ran_ms FROM mcp_call WHERE ts >= ?",
                (now - minutes * 60,)).fetchall()
        finally:
            conn.close()
    grid = []
    for index in range(buckets_):
        low = now - minutes * 60 + index * width
        window = [(q, r) for ts, q, r in rows if low <= ts < low + width]
        grid.append({
            "start": round(low, 0),
            "calls": len(window),
            "queue_p95_ms": round(_pct([q or 0.0 for q, _ in window], 0.95), 1),
            "run_max_ms": round(max([r or 0.0 for _, r in window], default=0.0), 1),
        })
    return {"window_minutes": minutes, "buckets": grid}
