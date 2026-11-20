#!/usr/bin/env python3
"""Reproducers for tools/factory_ops.py (operator-facing factory state)."""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))


def check_idle_lease_installable_is_named_not_silently_unlandable():
    """An installable body behind a stale-beat lease must surface as actionable.

    auto123 closed main:auto_fn_800E3DEC_text at 14:11:50 at 100 %/100 % while
    orch_score_c had last beaten its lease at 13:49:14 (22 min idle) and the lease did
    not expire until 15:19:14.  selection/guard treat that lease as idle (15 min beat
    window) so the factory worked the unit, but submit refuses any non-expired lease,
    and the heartbeat reported 'nothing for the orchestrator to land'.  Classify the
    three lease states with the factory's own stale window and name the idle one.
    """
    import factory_ops as OPS

    now = 1_795_202_510.0  # 2026-11-20 14:11:50 local
    rows = [
        {"unit": "a:free", "leased_by": None, "lease_beat": None},
        {"unit": "b:idle", "leased_by": "orch_score_c", "lease_beat": now - 22 * 60},
        {"unit": "c:live", "leased_by": "orch_score_a", "lease_beat": now - 9 * 60},
    ]
    unleased, idle, live = OPS._classify_installable([dict(r) for r in rows], now=now)
    assert [r["unit"] for r in unleased] == ["a:free"]
    assert [r["unit"] for r in idle] == ["b:idle"]
    assert [r["unit"] for r in live] == ["c:live"]
    assert all(r["lease_idle"] is False for r in unleased + live)
    assert idle[0]["lease_idle"] is True

    src = (ROOT / "tools" / "factory_ops.py").read_text()
    assert "idle_leased_installable" in src
    assert "behind IDLE lease(s)" in src
