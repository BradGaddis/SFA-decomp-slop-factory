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
    """Matched state only: bytes, percent, units and the trend.

    The rate/target projection was removed at the operator's request; keeping a call to the
    deleted `SB.rate` made the whole tool raise AttributeError (caught by the MCP selftest).
    `minutes` is accepted for schema compatibility and ignored.
    """
    # Reload the module: this server is long-lived and imported `scoreboard` at startup, so a
    # definition added on disk (e.g. target_rate, or the rate dict that replaced the old tuple)
    # is invisible until restart - the handler then fails with AttributeError while the CLI
    # works. Reloading a small pure module per read is cheaper than a stale answer.
    global SB
    try:
        import importlib

        SB = importlib.reload(SB)
    except Exception:  # noqa: BLE001 - keep the already-imported module
        pass
    conn = SB.connect()
    # Record a reading on every call. `sample()` is throttled (one row per real change, plus
    # one per quarter hour), so this is cheap - but without it the `progress` table stays
    # empty and `rate()` can only ever answer "fewer than two progress samples in the window".
    # A dashboard that cannot measure its own rate is a dashboard that cannot say whether the
    # work is moving.
    try:
        SB.sample(conn, "scoreboard read")
    except Exception as exc:  # noqa: BLE001 - a read must not fail because sampling did
        print(f"scoreboard sample skipped: {exc}", file=sys.stderr)
    measured = SB.measure(conn)
    return {"measure": measured,
            "note": "matched state only; rate/target reporting was removed"}


def verify(quick: bool = False, owner: str | None = None) -> dict:
    """Run tools/verify.py - the project's single deterministic gate."""
    from handlers import buildgate as _BG  # noqa: PLC0415
    _BG.refuse("verify", owner)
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
