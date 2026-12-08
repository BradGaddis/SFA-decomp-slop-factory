#!/usr/bin/env python3
"""Collect every manifest row that is actually ready to land, then verify it.

WHY THIS EXISTS
---------------
Lanes write manifests into their own directories, and a lane's own count is not the ready
queue: it is cumulative (rows that landed hours ago are still listed), it can name bodies
that no longer exist, and it can overclaim. Sweeping by hand found 3 landable rows out of
29 manifests in one pass, and of those 3 only ONE verified - the other two were labelled
`klass: source-proven` while their `.text` differed (one by 44 bytes).

So: a row is "ready" only if

  * its unit is currently `asm` in project.db (already-matched rows are not work),
  * its `post` is the no-op `true` (a chain-rewriting row is an adoption, not a close),
  * its `src` exists on disk, and
  * `lane_verify_manifest` accepts it (which re-measures with a true no-op post and refuses
    any row whose effective chain rewrites instruction words).

    python3 tools/ready_manifest.py                          # report
    python3 tools/ready_manifest.py --out /tmp/opencode/ready.json
    python3 tools/ready_manifest.py --hours 24 --verify

The output is a manifest the orchestrator can hand straight to `land_manifest.py`.
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def open_units() -> set[str]:
    con = sqlite3.connect(f"file:{ROOT / 'scratch/data/project.db'}?mode=ro", uri=True)
    try:
        return {f"{m}:{n}" for m, n in con.execute("SELECT module,name FROM unit WHERE status='asm'")}
    finally:
        con.close()


def _rows(data) -> list[dict]:
    if isinstance(data, list):
        return data
    if isinstance(data, dict):
        for key in ("rows", "units", "closed", "clean"):
            if isinstance(data.get(key), list):
                return data[key]
    return []


def collect(hours: float, root: Path = ROOT) -> tuple[list[dict], dict]:
    live = open_units()
    cutoff = time.time() - hours * 3600
    stats = {"manifests": 0, "rows": 0, "already_matched": 0, "no_source": 0,
             "not_noop": 0, "duplicate": 0, "accepted": 0}
    seen: dict[str, dict] = {}
    for path in sorted((root / "scratch/work").glob("**/manifest*.json")):
        try:
            if path.stat().st_mtime < cutoff:
                continue
        except OSError:
            continue
        try:
            data = json.loads(path.read_text())
        except (OSError, ValueError):
            continue
        rows = _rows(data)
        stats["manifests"] += 1
        for row in rows:
            if not isinstance(row, dict) or not row.get("unit"):
                continue
            stats["rows"] += 1
            unit = row["unit"]
            if ":" not in unit:
                unit = f"{row.get('module') or 'main'}:{unit}"
                row = dict(row, unit=unit)
            if unit not in live:
                stats["already_matched"] += 1
                continue
            if str(row.get("post", "")).strip() not in ("true", "post=true"):
                stats["not_noop"] += 1
                continue
            src = row.get("src")
            if not src or not (root / src).is_file():
                stats["no_source"] += 1
                continue
            if unit in seen:
                stats["duplicate"] += 1
                continue
            seen[unit] = dict(row, _from=str(path.relative_to(root)))
            stats["accepted"] += 1
    return list(seen.values()), stats


def verify(rows: list[dict], out: Path) -> tuple[list[dict], dict]:
    """Run the same gate the orchestrator uses; return the rows that survive it."""
    src = out.with_name(out.stem + ".raw.json")
    clean = out.with_name(out.stem + ".clean.json")
    src.write_text(json.dumps(rows, indent=1))
    proc = subprocess.run([sys.executable, "tools/lane_verify_manifest.py", str(src), str(clean)],
                          cwd=str(ROOT), capture_output=True, text=True, timeout=7200)
    verdict = {"rc": proc.returncode, "checked": 0, "clean": 0, "bad": 0,
               "refused": []}
    try:
        data = json.loads(clean.read_text())
    except (OSError, ValueError):
        verdict["error"] = ((proc.stdout or "") + (proc.stderr or ""))[-1500:]
        return [], verdict
    good = _rows(data)
    verdict["checked"] = len(rows)
    verdict["clean"] = len(good)
    verdict["bad"] = len(rows) - len(good)
    accepted = {r["unit"] for r in good if r.get("unit")}
    for r in data.get("refused", []) if isinstance(data, dict) else []:
        verdict["refused"].append({"unit": r.get("unit"), "reasons": r.get("reasons")})
    return [r for r in rows if r["unit"] in accepted], verdict


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--hours", type=float, default=12.0,
                    help="only manifests modified within this many hours (default 12)")
    ap.add_argument("--out", default="/tmp/opencode/ready.json")
    ap.add_argument("--verify", action="store_true",
                    help="also run lane_verify_manifest and keep only accepted rows")
    ap.add_argument("--campaign", action="store_true",
                    help="with --verify: take the exclusive build window (CAMPAIGN) while "
                         "verifying, so verification cannot deadlock behind the lanes")
    ap.add_argument("--json", action="store_true", help="print the report as JSON")
    a = ap.parse_args(argv)

    rows, stats = collect(a.hours)
    out = Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    report = {"stats": stats, "rows": len(rows)}
    if a.verify and rows:
        # Verification COMPILES every row, so it must not compete with the lanes for the
        # compile turn: a first attempt sat 11 minutes inside body_sweep while twelve lanes
        # held the machine, and the orchestrator's own intake deadlocked behind its workers.
        # Take the same exclusive window a land takes, verify in it, then release.
        campaign = None
        if a.campaign:
            sys.path.insert(0, str(ROOT / "tools"))
            import land_manifest as LM  # noqa: PLC0415
            campaign = LM
            report["campaign"] = LM._campaign_acquire("ready_manifest verify")
        try:
            good, verdict = verify(rows, out)
        finally:
            if campaign is not None:
                campaign._campaign_release()
        report["verify"] = verdict
        report["verified"] = len(good)
        out.write_text(json.dumps(good, indent=1))
        rows = good
    else:
        out.write_text(json.dumps(rows, indent=1))
    report["out"] = str(out)
    if a.json:
        print(json.dumps(report, indent=1, default=str))
    else:
        print(f"ready_manifest: {stats['accepted']} ready row(s) from {stats['manifests']} "
              f"manifest(s); skipped {stats['already_matched']} already matched, "
              f"{stats['not_noop']} not no-op post, {stats['no_source']} missing source, "
              f"{stats['duplicate']} duplicate -> {out}")
        if "verify" in report:
            v = report["verify"]
            print(f"verified: {v['clean']} clean / {v['bad']} refused")
            for r in v["refused"][:8]:
                print(f"  REFUSED {r['unit']}: {str(r['reasons'])[:120]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
