#!/usr/bin/env python3
"""Every manifest location, not just the pending queue.

`integrate --prune` keeps `pending/` honest. It does not look at the other three places a
manifest ends up, and that is where a unit can go quiet rather than go away:

    pending/    waiting for the next drain            (the only place prune reads)
    partial/    a submission that only partly installed - the remainder was rewritten into
                pending/, but the original stays here as the record of what was submitted
    hold/       set aside on purpose
    installed/  filed when every unit in it landed

Measured: `main:gap_8012F0C4` (1,124 B) had been reproducible at 100.00% .text since
2026-11-03 and sat in `partial/` for two days while every "pending installs" answer said the
queue was empty. It needed two object-level repairs (two missing function symbols and one
pool-symbol name), which nobody had reason to look for because the unit was not pending.

    python3 tools/pending_audit.py            # open units hiding in any archive
    python3 tools/pending_audit.py --all      # also list units whose name no longer exists
    python3 tools/pending_audit.py --json
"""
from __future__ import annotations

import argparse
import glob
import json
import os
import sqlite3
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
QUEUE = ROOT / "build" / "scratch" / "queue"

SCAN = {
    "pending": "build/scratch/queue/pending/*.json",
    "partial": "build/scratch/queue/partial/*.json",
    "hold": "build/scratch/queue/hold/*.json",
    "installed": "build/scratch/queue/installed/*.json",
    "work": "scratch/work/*/*manifest*.json",
}


def unit_key(entry: dict) -> tuple[str, str]:
    module = (entry.get("module") or "").strip()
    name = entry.get("unit") or entry.get("name") or ""
    if ":" in name:
        prefix, _, rest = name.partition(":")
        module = prefix  # a qualified name wins over the separate field, as integrate does
        name = rest
    return module or "main", name


def scan(include_work: bool = True) -> dict[tuple[str, str], list[dict]]:
    found: dict[tuple[str, str], list[dict]] = defaultdict(list)
    for label, pattern in SCAN.items():
        if label == "work" and not include_work:
            continue
        for path in sorted(glob.glob(str(ROOT / pattern))):
            try:
                data = json.loads(Path(path).read_text())
            except (OSError, ValueError):
                continue
            entries = data if isinstance(data, list) else (data.get("units") or [])
            for e in entries:
                if not isinstance(e, dict):
                    continue
                found[unit_key(e)].append({
                    "where": label,
                    "manifest": os.path.basename(path),
                    "mtime": os.path.getmtime(path),
                    "src": e.get("src") or e.get("source") or "",
                    "compiler": e.get("compiler", ""),
                    "flags": e.get("flags"),
                    "post": bool(e.get("post") or e.get("post_after")),
                })
    return found


def audit(include_work: bool = True, *, status: dict | None = None,
          found: dict | None = None) -> dict:
    if status is None:
        conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
        status = {(m, n): s for m, n, s in
                  conn.execute("SELECT module, name, status FROM unit")}
        conn.close()
    if found is None:
        found = scan(include_work)
    open_units, dead, matched = [], 0, 0
    for key, entries in found.items():
        st = status.get(key)
        if st == "matched":
            matched += 1
            continue
        newest = max(entries, key=lambda e: e["mtime"])
        if st is None:
            dead += 1
            continue
        open_units.append({
            "unit": f"{key[0]}:{key[1]}",
            "status": st,
            "appears_in": sorted({e["where"] for e in entries}),
            "newest_manifest": f'{newest["where"]}/{newest["manifest"]}',
            "src": newest["src"],
            "src_exists": bool(newest["src"]) and Path(newest["src"]).is_file(),
            "compiler": newest["compiler"],
            "has_post": newest["post"],
        })
    open_units.sort(key=lambda r: (r["appears_in"], r["unit"]))
    return {"open": open_units, "dead_names": dead, "matched": matched,
            "distinct": len(found),
            "note": "open = still unmatched in `unit` and named by some manifest; "
                    "'dead_names' are manifests for units the split no longer defines."}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--all", action="store_true",
                    help="include scratch/work manifests (waves in flight)")
    a = ap.parse_args(argv[1:])
    out = audit(include_work=a.all)
    if a.json:
        print(json.dumps(out, indent=1))
        return 0
    print(f"{out['distinct']} distinct units named by a manifest; "
          f"{out['matched']} matched, {out['dead_names']} dead names, "
          f"{len(out['open'])} still open")
    for row in out["open"]:
        src = "src-ok" if row["src_exists"] else ("NO-SRC" if row["src"] else "no-src")
        print(f"  {row['unit']:<28} status={row['status']:<8} {src:<7} "
              f"in={','.join(row['appears_in'])}  {row['newest_manifest']}  {row['compiler']}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
