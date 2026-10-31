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
