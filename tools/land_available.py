#!/usr/bin/env python3
"""Merge every currently-open, self-verified lane manifest row into one land manifest.

WHY THIS EXISTS
---------------
The first land wave (77 units) was assembled by a shell heredoc: scan
`scratch/work/w2_lane*/**/*manifest*.json`, keep `ok:true` rows whose `src` exists, dedupe by
unit (newest file wins), drop units already matched, write one JSON list. That works, and
then the shell command is gone and the next wave re-derives it (and the copy drifts, which is
how `lane_pick` grew three disagreeing implementations). This is the one place.

It never installs. Feed its output to the land tool:

    python3 tools/land_available.py --out scratch/work/dispatch/next.json
    python3 tools/land_manifest.py scratch/work/dispatch/next.json --lane orchestrator --force

A row is kept only when
  * the unit is still open in the unit table (status != 'matched'),
  * the row says `ok` truthy and its `src` file exists,
  * the manifest filename does not look like a probe/rejected/backup artefact,
  * the unit is not already claimed by a more recent manifest row.

`--since` restricts to manifests newer than an epoch (the last land), `--min` exits 3 when
fewer rows than that were found (so an unattended wave can skip a land that costs a full
rebuild for two units).
"""
from __future__ import annotations

import argparse
import glob
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
SKIP = ("probe", "rejected", "intruder", "backup", "drop", "superseded")


def rows_of(data):
    """A lane manifest is a list, or an object under rows/units/closed."""
    if isinstance(data, dict):
        data = data.get("units") or data.get("closed") or data.get("rows") or []
    if not isinstance(data, list):
        return []
    return [r for r in data if isinstance(r, dict)]


def open_units() -> set[str]:
    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    try:
        return {f"{m}:{n}" for m, n in con.execute(
            "select module, name from unit where status != 'matched'")}
    finally:
        con.close()


def collect(since: float = 0.0) -> tuple[list[dict], dict]:
    open_set = open_units()
    best: dict[str, tuple[float, dict, str]] = {}
    skipped = {"stale": 0, "not_open": 0, "no_src": 0, "bad": 0}
    for path in glob.glob(str(ROOT / "scratch" / "work" / "w2_lane*" / "**" / "*manifest*.json"),
                          recursive=True):
        low = path.lower()
        if any(tag in low for tag in SKIP):
            continue
        try:
            mtime = Path(path).stat().st_mtime
        except OSError:
            continue
        if mtime < since:
            skipped["stale"] += 1
            continue
        try:
            rows = rows_of(json.loads(Path(path).read_text()))
        except (OSError, ValueError):
            skipped["bad"] += 1
            continue
        for row in rows:
            if not row.get("ok") or not row.get("unit"):
                continue
            unit = row["unit"]
            if ":" not in unit:
                unit = f"{row.get('module') or 'main'}:{unit}"
            if unit not in open_set:
                skipped["not_open"] += 1
                continue
            src = row.get("src") or ""
            if not src or not Path(src).is_file():
                skipped["no_src"] += 1
                continue
            prev = best.get(unit)
            if prev is None or mtime > prev[0]:
                best[unit] = (mtime, dict(row, unit=unit), path)
    return [v[1] for v in best.values()], skipped


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--out", default="scratch/work/dispatch/land_next.json")
    ap.add_argument("--since", type=float, default=0.0,
                    help="only manifests modified after this epoch")
    ap.add_argument("--min", type=int, default=0,
                    help="exit 3 when fewer rows than this are found")
    args = ap.parse_args(argv)
    rows, skipped = collect(args.since)
    rows.sort(key=lambda r: r["unit"])
    out = Path(args.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(rows, indent=1) + "\n")
    print(json.dumps({"out": str(out), "rows": len(rows), "skipped": skipped,
                      "units": [r["unit"] for r in rows]}, indent=1))
    return 3 if len(rows) < args.min else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
