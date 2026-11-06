#!/usr/bin/env python3
"""The drain queue is single-writer.

Measured: two `integrate.py --drain` runs were started together by the orchestrator. They share
one build tree, one pending queue and one gate image; the second build raced the first, the
gate reported four failed images, and one run installed 4 units while the other rolled back -
so the record and the tree disagreed for the length of both runs.

The lock is an O_EXCL file holding the owner pid. A lock whose owner is dead is reclaimed, so a
killed drain cannot block the queue for ever.
"""
from __future__ import annotations

import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

import integrate  # noqa: E402

TMP = ROOT / "scratch" / "tmp" / "tests" / "drain_lock"


def _queue() -> Path:
    if TMP.exists():
        for p in sorted(TMP.rglob("*"), reverse=True):
            p.unlink() if p.is_file() else p.rmdir()
    TMP.mkdir(parents=True, exist_ok=True)
    integrate.QUEUE = TMP
    return TMP


def check_a_second_live_drain_is_refused():
    q = _queue()
    (q / "drain.lock").write_text("1")  # init is always alive
    try:
        integrate._drain_lock()
    except SystemExit as exc:
        assert "already running" in str(exc), exc
    else:
        raise AssertionError("a live owner must refuse the second drain")


def check_a_stale_lock_is_reclaimed():
    q = _queue()
    (q / "drain.lock").write_text("999999")
    path = integrate._drain_lock()
    assert path == q / "drain.lock"
    assert path.read_text().strip() == str(os.getpid()), path.read_text()


def check_the_lock_can_be_taken_and_released():
    # NOT via drain(): `pending()` uses the module-level PENDING, not QUEUE, so calling the real
    # drain from a test would install the live queue. This checks the lock primitive only.
    q = _queue()
    path = integrate._drain_lock()
    assert path == q / "drain.lock"
    assert path.exists()
    path.unlink()
    assert not path.exists(), "releasing the lock must remove the file"
