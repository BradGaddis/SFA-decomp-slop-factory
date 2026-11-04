#!/usr/bin/env python3
"""w_r2p2_convnode: run the conversion-node home search over the closest units.

`tools/convnode.py` moves one value's register home by inserting/deleting a cast at
one expression site - the measured rule being that Metrowerks hands r6/r7/r8 out in
front-end creation order and a conversion node defers a value to the end of it. A
unit whose instruction stream is identical but whose temps sit one register off is
exactly what it closes, and several r2-part2 units are in that state.

This driver only does what the lane cannot do per unit: pick the best recorded body,
hand convnode the unit's *registered* recipe (convnode itself builds with
match.build, which drops a REL's `-sdata 0 -sdata2 0`), and record a diff=0 result.

    python3 tools/w_r2p2_convnode.py --min-pct 60 --jobs 4
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import w_r2p2_lane as L  # noqa: E402

FLAGS = ROOT / "config" / "GF7E01" / "unit_flags.json"
MW = ROOT / "config" / "GF7E01" / "unit_mw.json"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--min-pct", type=float, default=60.0)
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--limit", type=int, default=0)
    args = ap.parse_args(argv)
    flags_db = json.loads(FLAGS.read_text()) if FLAGS.is_file() else {}
    mw_db = json.loads(MW.read_text()) if MW.is_file() else {}
    conn = sqlite3.connect(L.DB, timeout=300)
    conn.execute("PRAGMA busy_timeout=300000")
    units = [r[0] for r in conn.execute(
        "SELECT unit FROM w_r2p2_unit WHERE status NOT IN ('exact','installed')"
        " AND pct>=? ORDER BY bytes ASC", (args.min_pct,)).fetchall()]
    if args.limit:
        units = units[: args.limit]
    print(f"convnode: {len(units)} units", flush=True)
    hits = 0
    for u in units:
        row = conn.execute(
            "SELECT src,compiler,flags,pct FROM w_r2p2_score WHERE unit=? AND exact=0"
            " ORDER BY pct DESC LIMIT 1", (u,)).fetchone()
        if not row:
            continue
        src, comp, fl, pct = row
        module, _, stem = u.rpartition(":")
        mw = mw_db.get(f"{module}:{stem}") or mw_db.get(stem) or comp
        flags = flags_db.get(f"{module}:{stem}") or flags_db.get(stem)
        if flags is None:
            flags = [f for f in (fl or "").split() if f] or ["-O4,p"]
        cmd = [sys.executable, "tools/convnode.py", "--unit", u, "--source", src,
               "--compiler", mw, "--json"]
        for f in flags:
            cmd.append(f"--flag={f}")
        try:
            out = subprocess.run(cmd, capture_output=True, text=True, timeout=900,
                                 cwd=ROOT)
        except subprocess.TimeoutExpired:
            print(f"  {u}: timeout", flush=True)
            continue
        txt = out.stdout
        # convnode prints one "diff=N" per candidate and a trailing JSON list; the
        # baseline diff is the smallest number any candidate reached.
        diffs = [int(x) for x in re.findall(r"diff=(\d+)", txt)]
        best = min(diffs) if diffs else None
        zero = best == 0
        if zero:
            hits += 1
            print(f"  EXACT {u}", flush=True)
        else:
            print(f"  {u} best_diff={best}", flush=True)
    print(f"\n{hits} exact of {len(units)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
