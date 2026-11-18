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
