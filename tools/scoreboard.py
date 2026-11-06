#!/usr/bin/env python3
"""Measure the project against a wall-clock rate, with no notion of a session.

A rate is only meaningful against a defined measure, so this fixes three:

    code%    matched .text bytes / total .text bytes     (the primary, from the DB)
    data%    matched .data+.rodata+.sdata bytes / total  (the secondary)
    units    matched units / total units                 (the count, for sanity)

Every reading is stored in `progress`; the rate is computed over trailing
wall-clock windows (15 min, 1 h, 6 h, 24 h, all) and reported in both bytes and
percentage points per hour.

There is deliberately no "session" concept. A session was derived from gaps
between samples, so it could not be measured, only inferred - two people working
an hour apart were "one session", and a single long day was "one session" too.
The target is now the same intent in measurable units: TARGET_PCT of the
remaining unmatched text per TARGET_HOURS of wall clock.

    python3 tools/scoreboard.py --sample "installed CARD DoMount"
    python3 tools/scoreboard.py                 # dashboard + rate vs target
    python3 tools/scoreboard.py --history 20    # last N readings
"""
from __future__ import annotations

import argparse
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import db  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
# The target, in wall-clock units: TARGET_PCT percent of the text that was still unmatched
# at the start of the period, per TARGET_HOURS hours. It is a *rate*, so it can be compared
# against any trailing window and cannot be gamed by taking samples more often.
TARGET_PCT = 1.0        # percent of the remaining unmatched text
TARGET_HOURS = 8.0      # per this many hours of wall clock

SCHEMA = """
CREATE TABLE IF NOT EXISTS progress (
    ts        REAL NOT NULL,
    code_pct  REAL NOT NULL,
    data_pct  REAL NOT NULL,
    unit_pct  REAL NOT NULL,
    code_bytes INTEGER NOT NULL,
    total_code INTEGER NOT NULL,
    matched_units INTEGER NOT NULL,
    total_units   INTEGER NOT NULL,
    note      TEXT NOT NULL DEFAULT ''
)
"""


def connect() -> sqlite3.Connection:
    conn = sqlite3.connect(DB)
    conn.execute(SCHEMA)
    conn.commit()
    return conn


def measure(conn: sqlite3.Connection) -> dict:
    """Read the unit table; the DB is the record, not a build log."""
    row = conn.execute(
        "SELECT COALESCE(SUM(text_size),0),"
        "       COALESCE(SUM(CASE WHEN status='matched' THEN text_size END),0),"
        "       COALESCE(SUM(data_size),0),"
        "       COALESCE(SUM(CASE WHEN status='matched' THEN data_size END),0),"
        "       COUNT(*),"
        "       COALESCE(SUM(CASE WHEN status='matched' THEN 1 ELSE 0 END),0)"
        "  FROM unit").fetchone()
    total_code, matched_code, total_data, matched_data, total_units, matched_units = row
    return {
        "total_code": total_code,
        "code_bytes": matched_code,
        "code_pct": 100.0 * matched_code / total_code if total_code else 0.0,
        "total_data": total_data,
        "data_bytes": matched_data,
        "data_pct": 100.0 * matched_data / total_data if total_data else 0.0,
        "unit_pct": 100.0 * matched_units / total_units if total_units else 0.0,
        "matched_units": matched_units,
        "total_units": total_units,
    }


def sample(conn: sqlite3.Connection, note: str) -> dict:
    m = measure(conn)
    last = conn.execute(
        "SELECT ts, code_pct FROM progress ORDER BY ts DESC LIMIT 1").fetchone()
    # One row per real change, plus one row per quarter hour so idle time is visible
    # in the rate instead of being averaged away.
    if last and abs(last[1] - m["code_pct"]) < 1e-9 and time.time() - last[0] < 900:
        return m
    conn.execute(
        "INSERT INTO progress(ts,code_pct,data_pct,unit_pct,code_bytes,total_code,"
        "matched_units,total_units,note) VALUES(?,?,?,?,?,?,?,?,?)",
        (time.time(), m["code_pct"], m["data_pct"], m["unit_pct"], m["code_bytes"],
         m["total_code"], m["matched_units"], m["total_units"], note))
    conn.commit()
    return m


def rate(conn: sqlite3.Connection, minutes: float) -> dict | None:
    """Rate over the trailing window, in bytes and percentage points per hour."""
    now = time.time()
    rows = conn.execute(
        "SELECT ts, code_pct, code_bytes FROM progress WHERE ts >= ? ORDER BY ts",
        (now - minutes * 60,)).fetchall()
    if len(rows) < 2:
        return None
    first, last = rows[0], rows[-1]
    span_h = (last[0] - first[0]) / 3600.0
    if span_h <= 0:
        return None
    gained_pct = last[1] - first[1]
    gained_bytes = last[2] - first[2]
    return {
        "hours": span_h,
        "gained_pct": gained_pct,
        "gained_bytes": gained_bytes,
        "pct_per_hour": gained_pct / span_h,
        "bytes_per_hour": gained_bytes / span_h,
        "samples": len(rows),
    }


def target_rate(conn: sqlite3.Connection) -> dict:
    """The target as a rate, from the text that is still unmatched right now."""
    m = measure(conn)
    remaining_bytes = m["total_code"] - m["code_bytes"]
    remaining_pct = 100.0 - m["code_pct"]
    return {
        "bytes_per_hour": (TARGET_PCT / 100.0) * remaining_bytes / TARGET_HOURS,
        "pct_per_hour": (TARGET_PCT / 100.0) * remaining_pct / TARGET_HOURS,
        "remaining_bytes": remaining_bytes,
        "label": f"{TARGET_PCT:.1f}% of remaining per {TARGET_HOURS:.0f} h",
    }


def bar(pct: float, width: int = 40) -> str:
    filled = int(round(pct / 100.0 * width))
    return "[" + "#" * filled + "-" * (width - filled) + "]"


def spark(conn: sqlite3.Connection, n: int = 48) -> str:
    rows = conn.execute(
        "SELECT code_pct FROM progress ORDER BY ts DESC LIMIT ?", (n,)).fetchall()
    vals = [r[0] for r in reversed(rows)]
    if len(vals) < 2:
        return ""
    blocks = " .:-=+*#%@"
    lo, hi = min(vals), max(vals)
    if hi - lo < 1e-9:
        return blocks[-1] * len(vals)
    return "".join(blocks[int((v - lo) / (hi - lo) * (len(blocks) - 1))] for v in vals)


def dashboard(conn: sqlite3.Connection) -> int:
    # Record a reading before reporting. The MCP `scoreboard` tool samples on every call and
    # the CLI did not, so on the same database the two disagreed outright: the MCP reported
    # "+2,064 B, 93% of target" while this dashboard reported "+0 B, 0%" because its trailing
    # window contained no fresh sample. One measure, one sampling rule - `sample()` is
    # throttled internally (one row per real change, plus one per quarter hour) so this is
    # cheap, and it keeps the CLI and the server from telling different stories.
    sample(conn, "dashboard read")
    m = measure(conn)
    print(f"code  {bar(m['code_pct'])} {m['code_pct']:6.2f}%  "
          f"{m['code_bytes']:,}/{m['total_code']:,} B")
    print(f"data  {bar(m['data_pct'])} {m['data_pct']:6.2f}%  "
          f"{m['data_bytes']:,}/{m['total_data']:,} B")
    print(f"units {bar(m['unit_pct'])} {m['unit_pct']:6.2f}%  "
          f"{m['matched_units']}/{m['total_units']}")
    line = spark(conn)
    if line:
        print(f"trend {line}   (oldest .. newest)")
    print()
    rows = conn.execute("SELECT COUNT(*), MIN(ts) FROM progress").fetchone()
    if rows[0] < 2:
        print("(one reading so far - take another with --sample to start measuring)")
        return 0

    # Rate over trailing wall-clock windows. No session grouping: a window is measured,
    # not inferred, and every reader sees the same definition.
    tgt = target_rate(conn)
    print(f"\ntarget: {tgt['label']} = {tgt['bytes_per_hour']:,.0f} B/h "
          f"({tgt['pct_per_hour']:.3f} pts/h)")
    print(f"{'window':>8} {'samples':>7} {'hours':>7} {'gained':>10} {'B/h':>9} {'pts/h':>8}  vs target")
    best = 0.0
    for label, mins in (("15 min", 15), ("1 h", 60), ("6 h", 360), ("24 h", 1440), ("all", 1e9)):
        r = rate(conn, mins)
        if r is None:
            print(f"{label:>8} {'-':>7} {'-':>7} {'-':>10} {'-':>9} {'-':>8}  (needs 2 readings)")
            continue
        best = max(best, r["bytes_per_hour"])
        ratio = (r["bytes_per_hour"] / tgt["bytes_per_hour"]
                 if tgt["bytes_per_hour"] else 0.0)
        verdict = "at target" if ratio >= 1.0 else f"{ratio:.0%} of target"
        # `gained` is how many bytes were ADDED in the window, not how much of the project is
        # complete; the header says so because the old "all 13.51%" read like a completion figure.
        print(f"{label:>8} {r['samples']:>7} {r['hours']:>7.1f} "
              f"{r['gained_bytes']:+10,} {r['bytes_per_hour']:>9,.0f} "
              f"{r['pct_per_hour']:>8.3f}  {verdict}")
    print(f"\nCOMPLETE: {m['code_pct']:.2f}% of .text "
          f"({m['code_bytes']:,} / {m['total_code']:,} B), "
          f"{m['unit_pct']:.2f}% of units ({m['matched_units']} / {m['total_units']})")
    remaining = tgt["remaining_bytes"]
    if best > 0:
        print(f"remaining {remaining:,} B - at the best sustained rate "
              f"({best:,.0f} B/h) that is {remaining / best:,.1f} h of work")

    # Where the next point of progress actually is: the largest unmatched units.
    print("\nlargest unmatched units (next point of progress):")
    for name, size, funcs in conn.execute(
            "SELECT name, text_size, functions FROM unit"
            " WHERE status != 'matched' AND text_size > 0"
            " ORDER BY text_size DESC LIMIT 12"):
        print(f"  {size:7,} B  {funcs:4d} fn  {name}")

    # Structural measure: text that no tool can score because it is still one blob.
    blob, blob_n, unmatched = conn.execute(
        "SELECT COALESCE(SUM(CASE WHEN text_size > 20000 AND status != 'matched'"
        "                          THEN text_size END),0),"
        "       COALESCE(SUM(CASE WHEN text_size > 20000 AND status != 'matched'"
        "                          THEN 1 END),0),"
        "       COALESCE(SUM(CASE WHEN status != 'matched' THEN text_size END),0)"
        "  FROM unit").fetchone()
    if unmatched:
        print(f"\nunscoreable: {blob:,} B in {blob_n} blobs over 20 KB "
              f"- {100.0 * blob / unmatched:.1f}% of the unmatched text")
    return 0


def backfill(conn: sqlite3.Connection) -> int:
    """Seed history from the percentages recorded in commit messages.

    Each commit that states a measured code percentage is a real reading taken at
    that commit's timestamp, so it costs one `git log` instead of a checkout and
    rebuild per commit.
    """
    import re
    import subprocess
    out = subprocess.run(
        ["git", "log", "--reverse", "--format=%at%x1f%s%x1f%b%x1e"],
        cwd=ROOT, capture_output=True, text=True).stdout
    added = 0
    for record in out.split("\x1e"):
        if not record.strip():
            continue
        ts, subject, body = (record.split("\x1f") + ["", ""])[:3]
        m = re.search(r"(\d\.\d\d)%\.?\s*code|code[^0-9]{0,12}(\d\.\d\d)%|-> (\d\.\d\d)%",
                      subject + " " + body)
        if not m:
            continue
        pct = float(next(g for g in m.groups() if g))
        if not 0 < pct < 100:
            continue
        exists = conn.execute(
            "SELECT 1 FROM progress WHERE abs(ts - ?) < 1", (float(ts),)).fetchone()
        if exists:
            continue
        # code_bytes are not known for an old commit; store the percentage and let
        # the ratio columns be derived from it at this commit's total.
        total = conn.execute(
            "SELECT COALESCE(SUM(text_size),0) FROM unit").fetchone()[0]
        conn.execute(
            "INSERT INTO progress(ts,code_pct,data_pct,unit_pct,code_bytes,total_code,"
            "matched_units,total_units,note) VALUES(?,?,?,?,?,?,?,?,?)",
            (float(ts), pct, 0.0, 0.0, int(round(pct / 100.0 * total)), total,
             0, 0, "from commit: " + subject[:60]))
        added += 1
    conn.commit()
    return added


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--sample", metavar="NOTE", nargs="?", const="", default=None)
    ap.add_argument("--history", type=int, default=0)
    ap.add_argument("--backfill", action="store_true")
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)
    conn = connect()
    if args.backfill:
        print(f"backfilled {backfill(conn)} readings from commit messages")
        return 0
    if args.sample is not None:
        m = sample(conn, args.sample)
        print(f"sampled {m['code_pct']:.3f}% code / {m['data_pct']:.3f}% data")
        return 0
    if args.history:
        rows = conn.execute(
            "SELECT ts, code_pct, data_pct, note FROM progress ORDER BY ts DESC LIMIT ?",
            (args.history,)).fetchall()
        prev = None
        for ts, code, data, note in reversed(rows):
            d = f"{code - prev:+.3f}" if prev is not None else "   -  "
            print(f"{time.strftime('%m-%d %H:%M', time.localtime(ts))}  "
                  f"code {code:6.3f}% ({d})  data {data:6.3f}%  {note}")
            prev = code
        return 0
    if args.json:
        import json
        print(json.dumps(measure(conn), indent=1))
        return 0
    return dashboard(conn)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
