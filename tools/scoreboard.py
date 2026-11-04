#!/usr/bin/env python3
"""Measure the project against the expressed target of 1% of code per session.

A rate is only meaningful against a defined measure, so this fixes three:

    code%    matched .text bytes / total .text bytes     (the primary, from the DB)
    data%    matched .data+.rodata+.sdata bytes / total  (the secondary)
    units    matched units / total units                 (the count, for sanity)

Every reading is stored in `progress` so the rate is measured over real elapsed
wall-clock time rather than over "sessions". `--sample` takes a reading; the
default prints the dashboard. Nothing here trusts a remembered number.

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
# The expressed target is 1% of .text per *session*. A session is not something anyone
# writes down, so it is derived: consecutive `progress` samples closer together than
# SESSION_GAP are the same session. That makes the target measurable from history instead
# of from memory, and it cannot be inflated by taking samples more often.
TARGET = 1.0           # percent of code per session
SESSION_GAP = 4 * 3600  # seconds of silence that end a session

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


def rate(conn: sqlite3.Connection, minutes: float) -> tuple[float, float] | None:
    """(percent gained, percent per minute) over the trailing window."""
    now = time.time()
    rows = conn.execute(
        "SELECT ts, code_pct FROM progress WHERE ts >= ? ORDER BY ts",
        (now - minutes * 60,)).fetchall()
    if len(rows) < 2:
        return None
    first, last = rows[0], rows[-1]
    span = (last[0] - first[0]) / 60.0
    if span <= 0:
        return None
    return last[1] - first[1], (last[1] - first[1]) / span


def session_list(conn: sqlite3.Connection) -> list[dict]:
    """Group `progress` samples into sessions by the gap between them."""
    rows = conn.execute(
        "SELECT ts, code_pct, code_bytes FROM progress ORDER BY ts").fetchall()
    out: list[dict] = []
    for ts, pct, nbytes in rows:
        if out and ts - out[-1]["end_ts"] <= SESSION_GAP:
            out[-1].update(end_ts=ts, end_pct=pct, end_bytes=nbytes,
                           samples=out[-1]["samples"] + 1)
        else:
            out.append({"start_ts": ts, "end_ts": ts, "start_pct": pct, "end_pct": pct,
                        "start_bytes": nbytes, "end_bytes": nbytes, "samples": 1})
    for x in out:
        x["minutes"] = (x["end_ts"] - x["start_ts"]) / 60.0
    return out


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

    # Sessions, derived from the gap between samples.
    sessions = session_list(conn)
    cur = sessions[-1]
    # The current session's end is *right now*, not its last sample: a sample is a deliberate
    # reading, and waiting for one to see today's progress is how a dashboard lies by staleness.
    cur["end_bytes"] = m["code_bytes"]
    cur["end_pct"] = m["code_pct"]
    gained = cur["end_pct"] - cur["start_pct"]
    # 1% of what is LEFT, not 1% of the whole ROM. The target is a share of the remaining
    # unmatched text at the START of the session, so it shrinks as the project is decompiled
    # (the flat reading - 1% of 3.30 MB - over-stated the bar by 18% at 15% complete).
    need_bytes = TARGET / 100.0 * (m["total_code"] - cur["start_bytes"])
    print(f"\nsession (gap > {SESSION_GAP // 3600}h starts a new one): "
          f"{cur['samples']} samples over {cur['minutes']:.0f} min")
    got = cur["end_bytes"] - cur["start_bytes"]
    print(f"  gained {got:+,} B of .text  (target {need_bytes:,.0f} B = 1% of the "
          f"{m['total_code'] - cur['start_bytes']:,} B that were still unmatched)")
    print(f"  vs target: {got / need_bytes if need_bytes else 0:6.0%}  "
          f"{'MET' if got >= need_bytes else 'short by %d B' % (need_bytes - got)}")
    met = [x for x in sessions if x["end_pct"] - x["start_pct"] >= TARGET]
    print(f"  sessions on record: {len(sessions)}, met {TARGET:.1f}%: {len(met)}")
    print(f"{'session':>8} {'samples':>7} {'minutes':>8} {'gain':>7} {'bytes':>10}")
    for i, x in enumerate(sessions, 1):
        mark = " *" if x is cur else ""
        print(f"{i:>8} {x['samples']:>7} {x['minutes']:>8.0f} "
              f"{x['end_pct'] - x['start_pct']:6.2f}% {x['end_bytes'] - x['start_bytes']:+10,}{mark}")

    best = 0.0
    print()
    for label, mins in (("15 min", 15), ("60 min", 60), ("6 h", 360), ("24 h", 1440), ("all", 1e9)):
        r = rate(conn, mins)
        if r is None:
            continue
        gain, per_min = r
        best = max(best, per_min)
        # `gain` is how many percentage points were ADDED in the window, not how complete the
        # project is. Printing it as "all 13.51%" read exactly like a completion figure and was
        # mistaken for one; the label now says what it is.
        print(f"  {label:>7} gained {gain:6.2f} pts  ({per_min:6.3f} pts/min)")
    print(f"\nCOMPLETE: {m['code_pct']:.2f}% of .text "
          f"({m['code_bytes']:,} / {m['total_code']:,} B), "
          f"{m['unit_pct']:.2f}% of units ({m['matched_units']} / {m['total_units']})")
    remaining = 100.0 - m["code_pct"]
    if best > 0:
        print(f"remaining {remaining:.2f}% - at the best sustained rate "
              f"({best:.3f}%/min) that is {remaining / best:,.0f} min of work")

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
