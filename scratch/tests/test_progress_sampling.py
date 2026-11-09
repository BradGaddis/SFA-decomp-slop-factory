#!/usr/bin/env python3
"""The scoreboard must take a reading when it is asked for one.

Measured defect: `tools/scoreboard.py` had a correct `sample()` - one row per real change,
plus one per quarter hour - but nothing ever called it. The `progress` table stayed empty
while the project had 4,489 matched units, and the CLI dashboard and the MCP tool disagreed
because only one of them sampled.

Two hooks take a reading: `tools/db.py sync` (runs after every drain) and the `scoreboard()`
MCP handler (throttled). These checks pin the sampler and the CLI hook.

The rate/target projection these checks used to assert was REMOVED at the operator's request
(`handlers/project.scoreboard` says so). The three checks that asserted `SB.rate` /
`SB.target_rate` were left behind and errored on every run; a stale test for a deleted
feature hides the real regressions in the same file, so they are gone with this note.
"""
from __future__ import annotations

import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

import scoreboard as SB  # noqa: E402


def _db(pct_bytes: int, total: int = 1000) -> sqlite3.Connection:
    conn = sqlite3.connect(":memory:")
    conn.execute("CREATE TABLE unit (text_size INTEGER, data_size INTEGER, status TEXT, "
                 "name TEXT, functions INTEGER)")
    conn.execute("INSERT INTO unit VALUES (?,0,'matched','probe_a',1)", (pct_bytes,))
    conn.execute("INSERT INTO unit VALUES (?,0,'asm','probe_b',1)", (total - pct_bytes,))
    conn.execute(SB.SCHEMA)
    conn.commit()
    return conn


def check_a_sample_is_recorded_on_a_change():
    conn = _db(100)
    SB.sample(conn, "first")
    rows = conn.execute("SELECT code_pct, note FROM progress").fetchall()
    assert len(rows) == 1, rows
    assert abs(rows[0][0] - 10.0) < 1e-9, rows
    assert rows[0][1] == "first"


def check_repeat_without_change_is_throttled():
    conn = _db(100)
    SB.sample(conn, "first")
    SB.sample(conn, "again")
    assert conn.execute("SELECT COUNT(*) FROM progress").fetchone()[0] == 1


def check_the_cli_dashboard_takes_a_reading():
    # The MCP scoreboard sampled on every read and the CLI dashboard did not, so on the same
    # database they disagreed outright: MCP "+2,064 B, 93% of target", CLI "+0 B, 0%".
    conn = _db(100)
    calls = []
    real = SB.sample

    def spy(c, note):
        calls.append(note)
        return real(c, note)

    SB.sample = spy
    try:
        SB.dashboard(conn)
    finally:
        SB.sample = real
    assert calls, "dashboard must take a reading like the MCP tool does"
