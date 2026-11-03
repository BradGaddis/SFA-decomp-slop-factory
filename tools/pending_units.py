#!/usr/bin/env python3
"""Which units the install queue already holds, split by whether they are already installed.

A wave that starts a unit the queue already contains wastes its whole effort: 60 % of the pending
entries at one point were re-submissions of units that were already matched, and the rest are real
work waiting for the drain. This prints the authoritative list so an agent can skip both.

    python3 tools/pending_units.py            # summary
    python3 tools/pending_units.py --json     # {"backlog": [...], "installed": [...], ...}
    python3 tools/pending_units.py --check main:fn_80148D18 main:fn_801400C0
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
QUEUE = ROOT / "build" / "scratch" / "queue"
DB = ROOT / "scratch" / "data" / "project.db"


def collect() -> dict:
    import sqlite3
    matched = set()
    try:
        conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
        matched = {(m, n) for m, n in conn.execute(
            "SELECT module, name FROM unit WHERE status='matched'")}
        conn.close()
    except sqlite3.Error:
        pass
    seen: dict[str, str] = {}
    for path in sorted(QUEUE.glob("pending/*.json")):
        try:
            entries = json.loads(path.read_text())
        except (OSError, ValueError):
            continue
        for e in entries:
            unit = e.get("unit", "")
            module, _, name = unit.rpartition(":")
            if not name:
                module, name = e.get("module", "main"), unit
            seen[f"{module or 'main'}:{name}"] = path.stem
    backlog = sorted(u for u in seen if (tuple(u.split(":", 1)) not in matched))
    installed = sorted(u for u in seen if tuple(u.split(":", 1)) in matched)
    return {"backlog": backlog, "installed": installed, "manifests": len(
        list(QUEUE.glob("pending/*.json")))}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--check", nargs="*", default=[])
    a = ap.parse_args(argv)
    data = collect()
    if a.check:
        backlog, installed = set(data["backlog"]), set(data["installed"])
        for unit in a.check:
            state = ("already installed" if unit in installed
                     else "queued, waiting for the drain" if unit in backlog
                     else "free")
            print(f"{unit}: {state}")
        return 0
    if a.json:
        print(json.dumps(data, indent=1))
        return 0
    print(f"pending manifests: {data['manifests']}")
    print(f"backlog (queued, not installed): {len(data['backlog'])}")
    print(f"stale (queued, already installed): {len(data['installed'])}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
