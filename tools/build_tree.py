#!/usr/bin/env python3
"""Build the tree while holding the SAME lock a drain / image proof takes.

WHY THIS EXISTS
---------------
`ninja` is not safe to run twice against one tree: the two processes write `.ninja_deps` and
the same objects. The observed failure is a truncated deps log, after which ninja prints
"premature end of file; recovering" and reports EVERY edge dirty - so every image proof
refuses with `SFA_SCREEN_MAX_PENDING` on a tree that was green a minute earlier (measured:
5,332 pending edges, three times in one afternoon).

`land_manifest`, `link_screen` and `integrate --drain` all serialise on
`build/scratch/queue/drain.lock`. Any manual build must take that lock too:

    python3 tools/build_tree.py            # ninja -j3
    python3 tools/build_tree.py -j6        # extra args go to ninja

If another screen/drain holds the lock this waits (SFA_LOCK_WAIT_S, default 3600 s) instead of
racing it, then releases the lock even when the build fails.
"""
from __future__ import annotations

import os
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
LOCK = ROOT / "build" / "scratch" / "queue" / "drain.lock"


def _acquire(deadline: float):
    LOCK.parent.mkdir(parents=True, exist_ok=True)
    while True:
        try:
            fd = os.open(LOCK, os.O_CREAT | os.O_EXCL | os.O_WRONLY, 0o644)
        except FileExistsError:
            try:
                owner = int(LOCK.read_text().strip() or 0)
            except (OSError, ValueError):
                owner = 0
            alive = bool(owner) and Path(f"/proc/{owner}").exists()
            if not alive:
                LOCK.unlink(missing_ok=True)
                continue
            if time.time() > deadline:
                raise SystemExit(
                    f"build_tree: {LOCK.name} is held by live pid {owner} and the wait expired; "
                    f"run this after that drain/screen finishes")
            print(f"build_tree: waiting for {LOCK.name} (pid {owner})", file=sys.stderr,
                  flush=True)
            time.sleep(10)
            continue
        os.write(fd, str(os.getpid()).encode())
        os.close(fd)
        return


def main(argv: list[str]) -> int:
    args = argv or ["-j3"]
    budget = float(os.environ.get("SFA_LOCK_WAIT_S", 3600))
    _acquire(time.time() + budget)
    try:
        proc = subprocess.run(["ninja", *args], cwd=str(ROOT))
        rc = proc.returncode
        dol = ROOT / "build" / "GF7E01" / "main.dol"
        if dol.is_file():
            import hashlib  # noqa: PLC0415
            got = hashlib.sha1(dol.read_bytes()).hexdigest()
            want = ""
            try:
                want_file = ROOT / "config" / "GF7E01" / "build.sha1"
                first = want_file.read_text().split()[0]
                want = first
            except OSError:
                pass
            print(f"build_tree: ninja rc={rc} main.dol {got[:12]}"
                  + (f" ({'retail' if got == want else 'NOT retail'})" if want else ""))
        return rc
    finally:
        LOCK.unlink(missing_ok=True)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
