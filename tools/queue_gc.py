#!/usr/bin/env python3
"""Archive pending manifests that can never install.

Ten stale manifests from Nov 2-3 sat in build/scratch/queue/pending and were merged into
every drain: each drain reported "5 dropped in preflight, 5 conflicts" for units that had
been matched days earlier or whose pinned source was gone. The cost is not the drop itself,
it is that a drain's own failures hide in the same counters, and one stale entry can fail a
batch that would otherwise install.

    python3 tools/queue_gc.py              # report only
    python3 tools/queue_gc.py --apply      # move them to hold/archived/
"""
from __future__ import annotations

import argparse
import json
import shutil
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
QUEUE = ROOT / "build" / "scratch" / "queue"
PENDING = QUEUE / "pending"
DEST = QUEUE / "hold" / "archived"


def _matched() -> set[str]:
    con = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=60)
    try:
        return {f"{m}:{n}" for m, n in con.execute(
            "SELECT module, name FROM unit WHERE status='matched'")}
    finally:
        con.close()


def classify() -> list[dict]:
    out = []
    matched = _matched()
    for path in sorted(PENDING.glob("*.json")) if PENDING.is_dir() else []:
        try:
            rows = json.loads(path.read_text())
        except (OSError, ValueError):
            out.append({"file": path.name, "reason": "unreadable manifest"})
            continue
        units = [r.get("unit") or f"{r.get('module','main')}:{r.get('unit','?')}"
                 for r in rows]
        missing = [r.get("unit") for r in rows
                   if not Path(r.get("src") or "").is_file()]
        done = [u for u in units if u in matched]
        age_h = (time.time() - path.stat().st_mtime) / 3600
        reason = None
        if len(done) == len(units) and units:
            reason = "every unit is already matched"
        elif missing:
            reason = f"{len(missing)} pinned source(s) missing"
        elif age_h > 24 * 7:
            reason = f"{age_h/24:.0f} days old"
        if reason:
            out.append({"file": path.name, "reason": reason, "units": units[:6]})
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true")
    a = ap.parse_args(argv)
    rows = classify()
    if not rows:
        print("queue_gc: nothing stale")
        return 0
    for r in rows:
        print(f"  archive {r['file']}: {r['reason']}")
    if a.apply:
        DEST.mkdir(parents=True, exist_ok=True)
        for r in rows:
            src = PENDING / r["file"]
            if src.is_file():
                shutil.move(str(src), str(DEST / r["file"]))
        print(f"queue_gc: archived {len(rows)} manifest(s) -> {DEST.relative_to(ROOT)}")
    else:
        print(f"queue_gc: {len(rows)} stale (re-run with --apply)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
