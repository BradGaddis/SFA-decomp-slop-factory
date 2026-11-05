#!/usr/bin/env python3
"""One real lock for "an install is running", shared by every tool that compiles.

WHY THIS EXISTS
---------------
`install_units.py` and every measurement tool compile into the same
`build/GF7E01[/mN]/src/<stem>.o`. When they overlap mwcc is killed and the tool reports
`User break, cancelled...`, which reads exactly like a body defect. Two units were condemned
that way, and an earlier drain recorded a refusal whose printed reason was `sections match
(100.00%)`.

The first version of this file decided "installing" with `pgrep -f tools/install_units.py`.
That is wrong in a way that stops the whole project: `pgrep -f` matches any process whose
*command line text* contains the pattern, so

    while pgrep -f "tools/install_units.py" >/dev/null; do sleep 15; done

matched itself and never exited, and `install_lock.py` reported "installing" forever while no
installer ran. A wave waiting on that loop cannot make progress, and neither can a measurement.

So the answer is not a better process-name pattern. It is an advisory file lock, which is
atomic, has an owner, and cannot be forged by a command line:

    installer   ->  with install_section():        # exclusive, held for the whole install
    measurement ->  with wait_for_install():       # waits until no installer holds it

`flock` releases itself when the process dies, so a crashed installer cannot wedge the tree.

USAGE
    from install_lock import wait_for_install
    with wait_for_install():
        ...compile and compare...

    python3 tools/install_lock.py            # report free / installing
    python3 tools/install_lock.py --wait     # block until free (use this, never pgrep)
"""
from __future__ import annotations

import argparse
import contextlib
import fcntl
import os
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
LOCK = ROOT / "build" / "scratch" / "install.lock"


def _open() -> int:
    LOCK.parent.mkdir(parents=True, exist_ok=True)
    return os.open(LOCK, os.O_RDWR | os.O_CREAT, 0o666)


def installing() -> bool:
    """True only while an installer actually holds the exclusive lock.

    A shared lock is used for the test: it fails exactly when someone holds the exclusive
    lock, and taking it for an instant cannot block a real installer for longer than one
    syscall. No process names, no PIDs, nothing a shell command line can imitate.
    """
    fd = _open()
    try:
        try:
            fcntl.flock(fd, fcntl.LOCK_SH | fcntl.LOCK_NB)
        except BlockingIOError:
            return True
        fcntl.flock(fd, fcntl.LOCK_UN)
        return False
    finally:
        os.close(fd)


@contextlib.contextmanager
def install_section(timeout: float | None = None):
    """Exclusive: hold this for the whole of an install, in `install_units.py`."""
    fd = _open()
    deadline = None if timeout is None else time.time() + timeout
    while True:
        try:
            fcntl.flock(fd, fcntl.LOCK_EX | fcntl.LOCK_NB)
            break
        except BlockingIOError:
            if deadline is not None and time.time() > deadline:
                os.close(fd)
                raise TimeoutError("another install holds build/scratch/install.lock")
            time.sleep(2.0)
    try:
        yield
    finally:
        fcntl.flock(fd, fcntl.LOCK_UN)
        os.close(fd)


@contextlib.contextmanager
def wait_for_install(timeout: float = 3600.0, poll: float = 2.0):
    """Shared: wait until no installer holds the lock, then yield.

    A measurement is cheap and an installer is minutes, so the measurement waits. The lock is
    not held while the measurement runs: two measurements of *different* units are fine, and
    the caller is responsible for not compiling one unit twice.
    """
    deadline = time.time() + timeout
    fd = _open()
    try:
        while True:
            try:
                fcntl.flock(fd, fcntl.LOCK_SH | fcntl.LOCK_NB)
                break
            except BlockingIOError:
                if time.time() > deadline:
                    raise TimeoutError("an install has held build/scratch/install.lock for "
                                       f"{timeout:.0f}s") from None
                time.sleep(poll)
        fcntl.flock(fd, fcntl.LOCK_UN)
    finally:
        os.close(fd)
    yield


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--wait", action="store_true", help="block until no install is running")
    ap.add_argument("--timeout", type=float, default=3600.0)
    a = ap.parse_args(argv)
    if a.wait:
        with wait_for_install(timeout=a.timeout):
            print("free")
        return 0
    print("installing" if installing() else "free")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
