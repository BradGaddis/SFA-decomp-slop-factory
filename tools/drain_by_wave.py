#!/usr/bin/env python3
"""Install the queue one submission at a time instead of merging it into one batch.

The merged drain mixes every pending manifest into a few large chunks, so one poisonous unit costs a
build plus a gate and the bisect has to isolate it - repeatedly, because the queue carries months of
historical submissions. Measured: a merged drain installed 0 of 873 queued entries across several
passes, while installing one wave's own 16 entries directly landed 7 with a clean gate.

This walks the pending manifests oldest first, installs each manifest's unmatched entries on its own,
and moves on. A manifest that fails costs one bisect inside its own units, never the whole queue.

    python3 tools/drain_by_wave.py [--limit N] [--newest-first]
"""
from __future__ import annotations

import argparse
import json
import os
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
QUEUE = ROOT / "build" / "scratch" / "queue"
TOKEN = QUEUE / "token"


def matched_units() -> set[tuple[str, str]]:
    import sqlite3
    try:
        conn = sqlite3.connect(f"file:{ROOT / 'scratch/data/project.db'}?mode=ro", uri=True)
        out = {(m, n) for m, n in conn.execute(
            "SELECT module, name FROM unit WHERE status='matched'")}
        conn.close()
        return out
    except sqlite3.Error:
        return set()


def install(entries: list[dict], tag: str) -> tuple[int, int]:
    batch = Path("/tmp/opencode/by_wave.json")
    batch.write_text(json.dumps(entries, indent=1) + "\n")
    token = os.urandom(12).hex()
    TOKEN.write_text(token)
    proc = subprocess.run(
        [sys.executable, "tools/install_units.py", "--manifest", str(batch), "--apply",
         "--token", token],
        cwd=ROOT, capture_output=True, text=True)
    out = (proc.stdout or "") + (proc.stderr or "")
    installed = 0
    for line in out.splitlines():
        if line.startswith("installed ") and "unit(s)" in line:
            try:
                installed = int(line.split()[1])
            except (IndexError, ValueError):
                pass
    return installed, proc.returncode


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--newest-first", action="store_true")
    a = ap.parse_args(argv)
    total_units = 0
    total_in = 0
    files = sorted(QUEUE.glob("pending/*.json"), key=lambda p: p.stat().st_mtime,
                   reverse=a.newest_first)
    if a.limit:
        files = files[:a.limit]
    for path in files:
        try:
            entries = json.loads(path.read_text())
        except (OSError, ValueError):
            continue
        matched = matched_units()
        keep = []
        for e in entries:
            unit = e.get("unit", "")
            module, _, name = unit.rpartition(":")
            if not name:
                module, name = e.get("module", "main"), unit
            if (module or "main", name) in matched:
                continue
            keep.append(e)
        if not keep:
            continue
        total_units += len(keep)
        got, rc = install(keep, path.stem)
        total_in += got
        print(f"{path.name}: {len(keep)} unit(s) -> installed {got} (rc={rc})", flush=True)
        if got:
            subprocess.run(["python3", "tools/db.py", "sync"], cwd=ROOT,
                           capture_output=True)
    print(f"drain_by_wave: {total_in} installed of {total_units} attempted")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
