#!/usr/bin/env python3
"""Submit every accepted, not-yet-submitted unit in the slice as one wave manifest.

The measurement that accepted a unit is the recipe that goes into the manifest: a submission
without `compiler`/`flags` is refused by integrate.py, and a submission with a recipe different
from the one that was measured installs something the wave never validated.

    python3 tools/w_r2p3_submit.py --wave w_r2p3
    python3 tools/w_r2p3_submit.py --wave w_r2p3 --dry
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


def _bt(conn):
    """A shared project database has several writers; a busy writer must wait, not fail."""
    conn.execute("PRAGMA busy_timeout=600000")
    return conn
DB = ROOT / "scratch" / "data" / "project.db"
MANIFEST = Path("/tmp/opencode")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--wave", default="w_r2p3")
    ap.add_argument("--dry", action="store_true")
    ap.add_argument("--limit", type=int, default=0)
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB, timeout=600)
    _bt(conn)
    cols = [r[1] for r in conn.execute("PRAGMA table_info(w_r2p3_score)")]
    if "submitted" not in cols:
        conn.execute("ALTER TABLE w_r2p3_score ADD COLUMN submitted INTEGER DEFAULT 0")
        conn.commit()
    rows = list(conn.execute(
        "SELECT unit, compiler, flags, src FROM w_r2p3_score "
        "WHERE accepted=1 AND (submitted IS NULL OR submitted=0) ORDER BY unit"))
    if a.limit:
        rows = rows[: a.limit]
    if not rows:
        print("nothing to submit")
        return 0
    # One entry per unit: two accepted recipes for the same unit (a lever that made no
    # difference) would queue the unit twice and the drain would verify it twice.
    entries, seen = [], set()
    for unit, comp, flags, src in rows:
        if unit in seen:
            continue
        seen.add(unit)
        entries.append({"unit": unit, "src": src, "compiler": comp,
                        "flags": flags.split(), "wave": a.wave})
    MANIFEST.mkdir(parents=True, exist_ok=True)
    path = MANIFEST / f"{a.wave}_manifest.json"
    path.write_text(json.dumps(entries, indent=1))
    print(f"manifest: {len(entries)} entry(ies) -> {path}")
    if a.dry:
        print(json.dumps(entries, indent=1)[:1500])
        return 0
    proc = subprocess.run([sys.executable, str(ROOT / "tools" / "integrate.py"),
                           "--submit", str(path), "--wave", a.wave],
                          capture_output=True, text=True, cwd=str(ROOT))
    print(proc.stdout[-3000:])
    if proc.returncode != 0:
        print(proc.stderr[-3000:], file=sys.stderr)
        return proc.returncode
    now = time.time()
    conn.executemany("UPDATE w_r2p3_score SET submitted=1 WHERE unit=? AND compiler=? "
                     "AND flags=?", [(u, c, f) for u, c, f, _ in rows])
    conn.commit()
    conn.close()
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
