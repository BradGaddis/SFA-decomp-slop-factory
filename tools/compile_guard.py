#!/usr/bin/env python3
"""Run one compile only inside a stable, unlocked window and one turn at a time.

WHY THIS EXISTS
---------------
The orchestrator lands in chunks: each land builds the whole image and holds
`build/scratch/queue/drain.lock`. A compile that starts in the ~7 s gap between two
chunks makes the next land's image proof read a half-written object, and the row is
dropped as a FALSE failure ("something else was building at the same time"). Two
separate hazards therefore have to be closed at the moment of every compile:

  1. the lock must be ABSENT and STILL ABSENT after a settle interval, not merely
     absent once (the measured gap is under 8 s);
  2. at most one lane may compile at a time. The cross-lane turn is an exclusive
     `flock` on scratch/work/.compile_turn, which every lane shares, so a queue of
     lanes serialises instead of racing.

Both checks are re-made AFTER the turn is taken, because waiting for a turn can
itself span a land.

    python3 tools/compile_guard.py -- <command ...>
    python3 tools/compile_guard.py --settle 8 --wait 1800 -- <command ...>

Exit status is the command's own; 75 means the guard gave up waiting (never run a
compile outside the window on purpose).
"""
from __future__ import annotations

import argparse
import fcntl
import os
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DRAIN = ROOT / "build" / "scratch" / "queue" / "drain.lock"
CAMPAIGN = ROOT / "build" / "scratch" / "queue" / "CAMPAIGN"
TURN = ROOT / "scratch" / "work" / ".compile_turn"
ELECT = 75


def locked() -> bool:
    """The CAMPAIGN file vetoes absolutely: it spans the gaps between chunks, which
    the drain lock does not, so a compile in a gap still poisons the next chunk."""
    return DRAIN.exists() or CAMPAIGN.exists()


def wait_stable(settle: float, wait: float) -> bool:
    """True once DRAIN has been absent for `settle` seconds, within `wait`."""
    end = time.monotonic() + wait
    while time.monotonic() < end:
        if not locked():
            time.sleep(settle)
            if not locked():
                return True
        else:
            time.sleep(10)
    return False


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--settle", type=float, default=8.0)
    ap.add_argument("--wait", type=float, default=1800.0)
    ap.add_argument("--turn", default=str(TURN))
    ap.add_argument("command", nargs=argparse.REMAINDER)
    a = ap.parse_args(argv)
    cmd = a.command
    if cmd and cmd[0] == "--":
        cmd = cmd[1:]
    if not cmd:
        ap.error("need `-- <command ...>`")

    if not wait_stable(a.settle, a.wait):
        print(f"compile_guard: drain.lock/CAMPAIGN still present after {a.wait:.0f}s - "
              f"not compiling (refusal, not a failure of the command)", file=sys.stderr)
        return ELECT
    turn = Path(a.turn)
    turn.parent.mkdir(parents=True, exist_ok=True)
    with open(turn, "a+b") as fh:
        fcntl.flock(fh.fileno(), fcntl.LOCK_EX)
        if not wait_stable(a.settle, a.wait):
            print("compile_guard: drain.lock/CAMPAIGN re-appeared while waiting for "
                  "the compile turn - not compiling", file=sys.stderr)
            return ELECT
        print(f"compile_guard: CLEAR_STABLE (absent, {a.settle:.0f}s, absent); "
              f"turn held; running: {' '.join(cmd)}", file=sys.stderr)
        sys.stderr.flush()
        rc = subprocess.call(cmd)
        fcntl.flock(fh.fileno(), fcntl.LOCK_UN)
    return rc


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
