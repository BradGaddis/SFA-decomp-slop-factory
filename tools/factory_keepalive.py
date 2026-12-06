#!/usr/bin/env python3
"""Keep a `--while-progress` factory supervisor running indefinitely.

The factory loop is intentionally fail-fast: it stops and reports the first pass that neither
improves an objective tuple nor closes a unit.  The operator's standing instruction is that
the factory must always be improving or closing, so this runner relaunches it after any exit,
recording every stop in `factory_keepalive` for later diagnosis.  It never installs, lands or
edits the tree; it only re-invokes the supervisor with the same arguments.

Usage:
    python3 -u tools/factory_keepalive.py --delay 10 -- \\
        tools/factory_loop.py --prefix auto147 ... --while-progress --revive-on-dry
"""
from __future__ import annotations

import argparse
import json
import signal
import sqlite3
import subprocess
import sys
import time
from datetime import datetime
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
PY = sys.executable

DDL = ("CREATE TABLE IF NOT EXISTS factory_keepalive ("
       "ts REAL, iso TEXT, rc INTEGER, restarts INTEGER, cmd TEXT, note TEXT)")


def _record(rc: int, restarts: int, cmd: list[str], note: str) -> None:
    now = time.time()
    try:
        con = sqlite3.connect(DB, timeout=60)
        try:
            con.execute(DDL)
            con.execute("INSERT INTO factory_keepalive VALUES (?,?,?,?,?,?)",
                        (now, datetime.now().astimezone().isoformat(timespec="seconds"),
                         rc, restarts, " ".join(cmd)[:1000], note[:500]))
            con.commit()
        finally:
            con.close()
    except sqlite3.Error:
        pass


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--delay", type=float, default=10.0,
                    help="seconds to wait between a factory exit and the next launch")
    ap.add_argument("--max-restarts", type=int, default=0,
                    help="0 = restart forever")
    ap.add_argument("cmd", nargs=argparse.REMAINDER)
    a = ap.parse_args(argv)
    cmd = list(a.cmd)
    if cmd and cmd[0] == "--":
        cmd.pop(0)
    if not cmd:
        print("no factory command supplied", file=sys.stderr)
        return 2
    if cmd[0].endswith(".py"):
        cmd = [PY, str(ROOT / cmd[0]), *cmd[1:]]

    proc: subprocess.Popen | None = None

    def on_term(_signum, _frame):  # noqa: ANN001
        if proc is not None and proc.poll() is None:
            try:
                proc.terminate()
                proc.wait(timeout=20)
            except Exception:  # noqa: BLE001
                pass
        raise SystemExit(0)

    for sig in (signal.SIGTERM, signal.SIGINT):
        try:
            signal.signal(sig, on_term)
        except (ValueError, OSError):
            pass

    restarts = 0
    while True:
        json_line = json.dumps(
            {"launch": restarts, "cmd": cmd[:8],
             "at": datetime.now().astimezone().isoformat(timespec="seconds")})
        print(json_line, flush=True)
        proc = subprocess.Popen(cmd, cwd=str(ROOT))
        rc = proc.wait()
        proc = None
        restarts += 1
        _record(rc, restarts, cmd, json_line)
        print(json.dumps({"exited": rc, "restarts": restarts,
                          "at": datetime.now().astimezone().isoformat(timespec="seconds")}),
              flush=True)
        if a.max_restarts and restarts >= a.max_restarts:
            return 0
        time.sleep(max(0.0, a.delay))


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
