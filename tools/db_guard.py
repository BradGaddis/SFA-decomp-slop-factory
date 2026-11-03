#!/usr/bin/env python3
"""Name whoever is holding the project database, and clear a stopped holder.

`sweep2.py --jobs 3` was SIGSTOPped mid-run and kept its connection's write lock for 53 minutes.
Every other writer then failed with "database is locked" while /proc/locks showed nothing on the
file: the lock is held on `project.db-wal`/`-shm` by an open connection, and sqlite reports BUSY
without naming the owner. A stopped process writes nothing and will never release the lock by
itself, so it is the one class this tool is allowed to kill.

    python3 tools/db_guard.py              # who has the database open, and in what state
    python3 tools/db_guard.py --kill-stopped
"""
from __future__ import annotations

import os
import signal
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"


def holders() -> list[dict]:
    """Processes with any part of the database open, with their scheduler state."""
    out = []
    targets = {str(DB), str(DB) + "-wal", str(DB) + "-shm"}
    for proc in Path("/proc").iterdir():
        if not proc.name.isdigit():
            continue
        fds = proc / "fd"
        if not fds.is_dir():
            continue
        try:
            hit = any(os.readlink(fd) in targets for fd in fds.iterdir())
        except OSError:
            continue
        if not hit:
            continue
        try:
            stat = (proc / "stat").read_text()
            # state is field 3, after the parenthesised command name
            state = stat[stat.rindex(")") + 2:].split()[0]
            cmd = (proc / "cmdline").read_bytes().replace(b"\0", b" ").decode(
                errors="replace").strip()
        except OSError:
            continue
        out.append({"pid": int(proc.name), "state": state, "cmd": cmd})
    return sorted(out, key=lambda h: h["pid"])


def main(argv: list[str]) -> int:
    kill = "--kill-stopped" in argv
    rows = holders()
    if not rows:
        print("db_guard: nobody has the database open")
        return 0
    stopped = []
    for h in rows:
        tag = ""
        if h["state"] in ("T", "t"):
            tag = "  <- stopped, cannot release its lock"
            stopped.append(h)
        print(f"db_guard: {h['pid']:>8} {h['state']} {h['cmd'][:100]}{tag}")
    if not kill:
        return 1 if stopped else 0
    for h in stopped:
        if h["pid"] == os.getpid():
            continue
        try:
            os.kill(h["pid"], signal.SIGKILL)
            print(f"db_guard: killed stopped holder {h['pid']}")
        except OSError as exc:
            print(f"db_guard: could not kill {h['pid']}: {exc}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
