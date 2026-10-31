#!/usr/bin/env python3
"""Project-wide state: the database summary, the rate scoreboard, the gate."""
from __future__ import annotations

import subprocess
import sys

import db
import paths
import scoreboard as SB


def project_status() -> dict:
    """Split-wide counts straight from the database (the record, not a build log)."""
    conn = db.connect()
    db.init(conn)
    summary = db.summary(conn)
    pending = conn.execute(
        "SELECT status, COUNT(*) n FROM unit GROUP BY status ORDER BY n DESC"
    ).fetchall()
    return {
        **summary,
        "status_counts": {r["status"]: r["n"] for r in pending},
        "db": paths.relative(db.DB_PATH),
    }


def scoreboard(minutes: float = 60.0) -> dict:
    """Matched bytes plus the measured rate over the trailing window."""
    conn = SB.connect()
    measured = SB.measure(conn)
    rate = SB.rate(conn, minutes)
    return {
        "measure": measured,
        "window_minutes": minutes,
        "gained_pct": rate[0] if rate else None,
        "pct_per_minute": rate[1] if rate else None,
        "target_pct_per_minute": SB.TARGET,
        "note": "" if rate else "fewer than two progress samples in the window",
    }


def verify(quick: bool = False) -> dict:
    """Run tools/verify.py - the project's single deterministic gate."""
    cmd = [sys.executable, "tools/verify.py"]
    if quick:
        cmd.append("--quick")
    proc = subprocess.run(cmd, cwd=str(paths.ROOT), capture_output=True, text=True)
    tail = (proc.stdout or "") + (proc.stderr or "")
    return {
        "ok": proc.returncode == 0,
        "exit": proc.returncode,
        "quick": quick,
        "tail": tail[-4000:],
    }


def resource_status() -> str:
    """Text form of project_status for an MCP resource read."""
    s = project_status()
    lines = [
        f"units {s['units']}  functions {s['functions']}  text {s['total_text']} bytes",
        f"matched text {s['matched_text']} ({s['matched_pct']:.2f}%)",
        f"total data {s['total_data']} bytes",
    ]
    for row in s["by_module"]:
        lines.append(
            f"  {row['module']:8s} units {row['units']:5d} funcs {row['functions']:6d} "
            f"text {row['text_bytes']:9d}"
        )
    for status, count in s["status_counts"].items():
        lines.append(f"  status {status:10s} {count:5d}")
    return "\n".join(lines)
