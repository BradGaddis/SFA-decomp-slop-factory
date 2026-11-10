#!/usr/bin/env python3
"""Job control: the only way to inspect or stop work that outlived its call."""
from __future__ import annotations

import jobs


def job_status(id: str, log_tail: int = 0) -> dict:
    """State of one job, with its measured result summary and an optional log tail."""
    return jobs.status(id, log_tail)


def job_log(id: str, tail: int = 40) -> dict:
    """Last lines of a job's combined stdout/stderr."""
    return jobs.log(id, tail)


def job_cancel(id: str) -> dict:
    """Stop a running job's whole process group; the record keeps the outcome."""
    return jobs.cancel(id)


def job_list(limit: int = 20) -> dict:
    """Recent jobs, newest first, with their state."""
    return jobs.list_jobs(limit)


def mcp_latency(minutes: float = 60, reset: bool = False, series: bool = False) -> dict:
    """Measured MCP queue wait and handler time per tool, over the last N minutes.

    `queued_ms` is time spent waiting for a worker: a fast tool with a high queue p95 is
    the server throttling, not a slow tool. Writes a row per call, so this answers
    "is one agent blocking the others" with numbers instead of a hunch.
    """
    import metrics  # noqa: PLC0415
    import os  # noqa: PLC0415

    if reset:
        dropped = metrics.reset()
        return {"reset": dropped, "minutes": minutes}
    # Never import server.py from here: its module body redirects fd 1 and would build a
    # second, import-time copy of the server inside a handler.
    workers = max(1, int(os.environ.get("SFA_MCP_WORKERS") or 8))
    out = metrics.summary(minutes, workers=workers)
    if series:
        out["series"] = metrics.series(minutes)["buckets"]
    return out

