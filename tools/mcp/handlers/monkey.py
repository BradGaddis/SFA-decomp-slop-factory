#!/usr/bin/env python3
"""MCP surface for the monkey factory.

The candidate factory does not import this module and does not read any `monkey_*`
table.  These tools are for an operator or a lane that wants to see, run or audit
the co-evolution loop without shelling out.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
for _p in (ROOT / "tools", ROOT / "tools" / "mcp"):
    if str(_p) not in sys.path:
        sys.path.insert(0, str(_p))

import monkey_factory as MF  # noqa: E402


def monkey_status() -> dict:
    """Lock, heartbeat, last run, queue depth and adoption counts."""
    return MF.status()


def monkey_queue(limit: int = 20, module: str | None = None) -> dict:
    """The best bodies the monkey would attack, read-only (no queue write)."""
    con = MF.connect()
    try:
        rows = MF.peek_queue(con, limit=max(1, min(int(limit), 200)), module=module)
        return {"tool": "monkey_queue", "count": len(rows), "queue": rows,
                "next": ("run monkey_run with dry_run=true to persist the queue"
                         if not rows else "take queue[0]; monkey_run does it in one call")}
    finally:
        con.close()


def monkey_report(run_id: int | None = None, limit: int = 20) -> dict:
    """Run history, results, operator yield and the adopted/accepted precision."""
    return MF.report(run_id=run_id, limit=max(1, min(int(limit), 100)))


def monkey_reconcile(limit: int = 200) -> dict:
    """Delayed reward: did the independent factory adopt each accepted child?"""
    con = MF.connect()
    try:
        return {"tool": "monkey_reconcile", **MF.reconcile(con, limit=int(limit))}
    finally:
        con.close()


def monkey_run(units: int = 2, budget: int = 4, seed: int | None = None,
               module: str | None = None, dry_run: bool = False,
               strategies: list[str] | None = None,
               unit: str | None = None) -> dict:
    """Run one bounded monkey turn: select, mutate, compile, score, publish.

    Never installs, lands or builds the tree.  `dry_run=true` only shows the queue.
    """
    return MF.run_once(units=max(1, min(int(units), 20)),
                       budget=max(2, min(int(budget), 16)),
                       seed=seed, module=module, dry_run=bool(dry_run),
                       strategies=strategies, unit=unit)
