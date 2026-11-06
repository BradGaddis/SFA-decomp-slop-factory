#!/usr/bin/env python3
"""The scoreboard must be able to measure its own rate.

Measured defect: `tools/scoreboard.py` had a correct `sample()` - one row per real change,
plus one per quarter hour - but nothing ever called it. The `progress` table stayed empty,
so `scoreboard()` could only answer

    fewer than two progress samples in the window

while the project had 4,489 matched units. A dashboard that cannot measure its own rate
cannot say whether the work is moving, which is exactly the question it exists to answer.

Two hooks now take a reading: `tools/db.py sync` (runs after every drain) and the
`scoreboard()` MCP handler (throttled). These checks pin the sampler itself.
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
    conn.execute("CREATE TABLE unit (text_size INTEGER, data_size INTEGER, status TEXT)")
    conn.execute("INSERT INTO unit VALUES (?,0,'matched')", (pct_bytes,))
    conn.execute("INSERT INTO unit VALUES (?,0,'asm')", (total - pct_bytes,))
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


def check_two_readings_produce_a_rate():
    conn = _db(100)
    SB.sample(conn, "before")
    conn.execute("UPDATE unit SET status='matched' WHERE status='asm'")
    conn.commit()
    SB.sample(conn, "after")
    assert conn.execute("SELECT COUNT(*) FROM progress").fetchone()[0] == 2
    rate = SB.rate(conn, 60.0)
    assert rate is not None, "two readings in the window must produce a rate"
    # A rate is reported in wall-clock units; there is no session concept.
    assert rate["gained_bytes"] > 0, rate
    assert rate["bytes_per_hour"] > 0, rate
    assert rate["pct_per_hour"] > 0, rate
    assert "session" not in rate


def check_the_target_is_a_rate_not_a_session():
    conn = _db(100)
    tgt = SB.target_rate(conn)
    assert tgt["bytes_per_hour"] > 0, tgt
    assert tgt["pct_per_hour"] > 0, tgt
    assert "h" in tgt["label"], tgt["label"]
    # 1% of the remaining 900 B over 8 h = 1.125 B/h
    assert abs(tgt["bytes_per_hour"] - 900 * 0.01 / 8.0) < 1e-9, tgt


def check_a_single_reading_reports_no_rate():
    conn = _db(100)
    SB.sample(conn, "only")
    assert SB.rate(conn, 60.0) is None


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
