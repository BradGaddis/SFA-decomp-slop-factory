#!/usr/bin/env python3
"""Reproducers for tools/factory_loop.py (the factory supervisor)."""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))


def check_lane_scope_can_be_switched_off():
    """`--no-lane-scope` must make a pass exactly the requested sweep.

    An operator asking for `--limit 50` saw the watch report 6/6 first: `lane_scope_pass`
    runs before `one_pass` on every pass, so the newest wave_plan row was the small lane
    wave and the 50-unit sweep had not started. The default keeps the original behaviour.
    """
    import factory_loop as FL

    assert FL.lane_scope_enabled(argparse.Namespace(no_lane_scope=True)) is False
    assert FL.lane_scope_enabled(argparse.Namespace(no_lane_scope=False)) is True
    assert FL.lane_scope_enabled(argparse.Namespace()) is True


def check_prune_runs_in_background_without_blocking_the_pass():
    """A due prune must never hold the supervisor between passes.

    auto123 pass 1 finished 13:46:31; pass 2 could not start until 13:52:45 because the
    synchronous subprocess.run(db_prune --max-rows 8000000 --checkpoint) took 329 s on the
    32.3 GB DB. The heartbeat went 'stalled' with no wave row while the child worked, even
    though the prune itself is chunked and yields the write lock. Launch it, mark it due at
    launch so the next pass cannot spawn a duplicate, and reap only when it has exited.
    """
    import factory_loop as FL

    class _FakeProc:
        pid = 424242
        rc = None

        def poll(self):
            return self.rc

        def wait(self, timeout=None):
            raise AssertionError("the pass loop must never wait for a prune")

    saved = (FL._PRUNE_PROC, FL.subprocess.Popen, FL._prune_due,
             FL._prune_mark, FL.beat)
    launched = {}
    try:
        FL._PRUNE_PROC = None
        FL.subprocess.Popen = lambda *a, **kw: _FakeProc()
        FL._prune_due = lambda hours: True
        FL._prune_mark = lambda: launched.update(marked=True)
        FL.beat = lambda phase, index, wave, note: launched.update(
            phase=phase, note=note)
        args = argparse.Namespace(keep_days=0.5, max_rows=8_000_000, prune_hours=6.0)
        assert FL._prune_start(args, 2) is True
        assert launched["marked"] is True
        assert launched["phase"] == "pruning"
        # One prune at a time, even when the due timer still says yes.
        assert FL._prune_start(args, 3) is False
        # Reaping a live prune is a no-op; after it exits the slot is free again.
        FL._prune_reap()
        assert FL._PRUNE_PROC is not None
        FL._PRUNE_PROC.rc = 0
        FL._prune_reap()
        assert FL._PRUNE_PROC is None
    finally:
        (FL._PRUNE_PROC, FL.subprocess.Popen, FL._prune_due,
         FL._prune_mark, FL.beat) = saved

    import re

    src = (ROOT / "tools" / "factory_loop.py").read_text()
    assert not re.search(r"subprocess\.run\(.{0,400}db_prune\.py", src, re.S), \
        "the synchronous prune invocation must be gone"
    assert "subprocess.Popen(" in src and "factory_prune.log" in src
    assert "_prune_start(a, index)" in src


def check_watch_does_not_call_a_dead_factory_live():
    """A sweep with no factory process must never read as live.

    Measured 2026-11-18: the factory heartbeat pid was dead (age 5,002 s) while the watch
    reported sweep 'cf06' live=True from unrelated rows written 440 s earlier - an abandoned
    wave with 1,023 selected units looked like a running pass.
    """
    src = (ROOT / "tools" / "factory_watch.py").read_text()
    assert "NO PROCESS, NO SWEEP" in src, "the liveness gate on sweep.live was removed"
    assert '_sweep_now["live"] = False' in src
    i = src.index("NO PROCESS, NO SWEEP")
    j = src.index("_sweep_now = _sweep(con, now)")
    assert j < i, "the gate must run after _sweep() computes live"
