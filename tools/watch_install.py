#!/usr/bin/env python3
"""Install wave manifests as they appear, so agent output never waits for a human.

Waves write `/var/tmp/<wave>/manifest.json` and stop. Between waves the parent session was
the bottleneck: manifests sat idle until someone ran the installer. This watches those paths
and runs the normal promotion gate on any manifest it has not seen at its current size and
mtime, recording each attempt so a re-run does not repeat it.

    python3 tools/watch_install.py --interval 120 --once
"""
from __future__ import annotations

import argparse
import glob
import hashlib
import json
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
STATE = ROOT / "build" / "scratch" / "watch_install.json"


def signature(path: Path) -> str:
    stat = path.stat()
    return hashlib.md5(f"{path}|{stat.st_size}|{int(stat.st_mtime)}".encode()).hexdigest()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--interval", type=int, default=120)
    ap.add_argument("--once", action="store_true")
    ap.add_argument("--max-age", type=int, default=180,
                    help="only consider manifests modified in the last N minutes")
    args = ap.parse_args(argv)
    STATE.parent.mkdir(parents=True, exist_ok=True)
    # Manifests whose units are known to break the link cost a full bisection (~20 gates)
    # every time they are retried; a blocklist keeps them out of the loop.
    blocklist_path = ROOT / "build" / "scratch" / "install_blocklist.json"
    blocklist: list[str] = []
    if blocklist_path.is_file():
        try:
            blocklist = json.loads(blocklist_path.read_text())
        except Exception:
            blocklist = []
    seen: dict[str, str] = {}
    if STATE.is_file():
        try:
            seen = json.loads(STATE.read_text())
        except Exception:
            seen = {}
    while True:
        for name in sorted(glob.glob("/var/tmp/*/manifest*.json")):
            path = Path(name)
            try:
                st = path.stat()
                if not path.is_file() or st.st_size < 5:
                    continue
                if time.time() - st.st_mtime > args.max_age * 60:
                    continue
                sig = signature(path)
            except OSError:
                continue
            if name in blocklist or seen.get(name) == sig:
                continue
            try:
                units = json.loads(path.read_text())
            except Exception:
                continue
            if not isinstance(units, list) or not units:
                seen[name] = sig
                continue
            # Drop units that already have a source: re-installing them costs a full gate
            # each and a stale manifest would otherwise be bisected every poll.
            pending = []
            for u in units:
                module, _, stem = str(u.get("unit", "")).rpartition(":")
                if not stem:
                    module, stem = "main", str(u.get("unit", ""))
                d = ROOT / "src" / "GF7E01" / ("" if module in ("main", "") else module)
                if (d / f"{stem}.c").exists() or (d / f"{stem}.cp").exists():
                    continue
                pending.append(u)
            if not pending:
                seen[name] = sig
                continue
            units = pending
            print(f"[watch] {name}: {len(units)} unit(s)", flush=True)
            subprocess.run([sys.executable, str(ROOT / "tools" / "install_units.py"),
                            "--manifest", name, "--apply"], cwd=ROOT, check=False)
            seen[name] = sig
            STATE.write_text(json.dumps(seen, indent=1) + "\n")
        if args.once:
            return 0
        time.sleep(args.interval)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
