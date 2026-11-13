#!/usr/bin/env python3
"""Gated lander (D2): the supervisor-owned path from installable_handoff to the tree.

WHY
---
The factory never drives the build (d13): it only writes `installable_handoff`
rows.  This tool is the single place that reads that queue, writes a manifest,
and calls `install_units.py` (check by default, --apply to land).  One landing
at a time, gated, with rollback handled by install_units itself.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"


def _con() -> sqlite3.Connection:
    con = sqlite3.connect(DB, timeout=30)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=30000")
    return con


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--apply", action="store_true",
                    help="actually land (default: --check only)")
    ap.add_argument("--wave", default="", help="label for the manifest filename")
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)
    con = _con()
    try:
        rows = con.execute(
            "SELECT unit, src, compiler, flags, folded FROM installable_handoff").fetchall()
    finally:
        con.close()
    if not rows:
        print(json.dumps({"landed": 0, "reason": "no hand-off rows"}))
        return 0
    entries = []
    for r in rows:
        src = r["src"] or ""
        if src and not Path(src).is_absolute():
            src = str(ROOT / src)
        entries.append({"unit": r["unit"], "src": src,
                        "compiler": r["compiler"] or "",
                        "flags": (r["flags"] or "").split()})
    label = a.wave or time.strftime("%H%M%S")
    manifest = ROOT / "scratch" / "manifests" / f"land_{label}.json"
    manifest.parent.mkdir(parents=True, exist_ok=True)
    manifest.write_text(json.dumps(entries, indent=2))
    cmd = [sys.executable, str(ROOT / "tools" / "install_units.py"),
           "--manifest", str(manifest)]
    cmd.append("--apply" if a.apply else "--check")
    proc = subprocess.run(cmd, cwd=str(ROOT), capture_output=True, text=True, timeout=1800)
    out = {"manifest": str(manifest), "rc": proc.returncode,
           "units": len(entries),
           "tail": (proc.stdout + proc.stderr)[-1500:]}
    print(json.dumps(out))
    return 0 if proc.returncode == 0 else 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))