#!/usr/bin/env python3
"""Remember which (unit, source) rows the install gate already rejected.

WHY THIS EXISTS
---------------
Lane manifests are historical. A row that says `ok:true` was verified when it was written; the
file it points at can be a draft that later measures 0-7%, or one that no longer compiles. The
first sweep of the lane bank installed 30 units from 393 rows, and the second sweep collected
363 rows and installed NONE - the same manifests were re-read and the same rejected rows were
resubmitted, each paying a full build. Measured cost of one such wave: 363 rows, eight code=139
link failures, zero installs.

Every drain log already says exactly which rows are bad:

    drop mb01b:fn_15_577C: 0.5882352941176471% reloc_equal=False extra=[]

So parse that, keep it, and let the collector skip a (unit, source-sha1) pair it has already
seen rejected for a measured reason. A row whose SOURCE CHANGED has a new sha1 and is tried
again, which is the behaviour a lane needs after it fixes the body.

    python3 tools/install_attempts.py --ingest scratch/work/dispatch/submit33.log
    python3 tools/install_attempts.py --list
    python3 tools/install_attempts.py --rejected m4:fn_8_4843C
"""
from __future__ import annotations

import argparse
import hashlib
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
CREATE TABLE IF NOT EXISTS install_attempt (
    unit    TEXT NOT NULL,
    src_sha TEXT NOT NULL,
    outcome TEXT NOT NULL,        -- 'drop' | 'skip' | 'installed'
    pct     REAL,
    reason  TEXT,
    ts      REAL NOT NULL,
    PRIMARY KEY (unit, src_sha)
)
"""

_DROP = re.compile(r"^\s*drop\s+([\w:]+):\s*(.*)$")
_SKIP = re.compile(r"^\s*skipped\s+([\w:]+):\s*(.*)$")
_PCT = re.compile(r"([0-9]+(?:\.[0-9]+)?)%")


def connect() -> sqlite3.Connection:
    con = sqlite3.connect(DB)
    con.execute(SCHEMA)
    return con


_SRC_INDEX: dict[str, tuple[float, str]] = {}   # unit -> (mtime, path)
_SHA_CACHE: dict[str, str] = {}


def _build_index() -> None:
    """unit -> (mtime, path) of its most recently modified candidate source, in ONE pass.

    Paths only. The first version hashed every candidate source in the index, which is tens of
    thousands of files and took minutes before a single log line was recorded; the hash is only
    needed for the units a log actually mentions, so it is computed on demand in src_sha.
    """
    import json as _json  # noqa: PLC0415
    if _SRC_INDEX:
        return
    for path in (ROOT / "scratch" / "work").rglob("manifest*.json"):
        try:
            data = _json.loads(path.read_text())
        except Exception:  # noqa: BLE001
            continue
        rows = data.get("rows") if isinstance(data, dict) else data
        if not isinstance(rows, list):
            continue
        for row in rows:
            if not isinstance(row, dict):
                continue
            unit, src = row.get("unit"), row.get("src")
            if not unit or not src:
                continue
            p = Path(str(src))
            try:
                mtime = p.stat().st_mtime
            except OSError:
                continue
            prev = _SRC_INDEX.get(unit)
            if prev and prev[0] >= mtime:
                continue
            _SRC_INDEX[unit] = (mtime, str(p))


def src_sha(unit: str) -> str:
    """The candidate source's sha1, so a changed body is a new attempt."""
    if unit in _SHA_CACHE:
        return _SHA_CACHE[unit]
    _build_index()
    entry = _SRC_INDEX.get(unit)
    sha = ""
    if entry:
        try:
            import hashlib as _hashlib  # noqa: PLC0415
            sha = _hashlib.sha1(Path(entry[1]).read_bytes()).hexdigest()
        except OSError:
            sha = ""
    _SHA_CACHE[unit] = sha
    return sha


def ingest(log: Path) -> tuple[int, int]:
    con = connect()
    added = updated = 0
    for line in log.read_text(errors="replace").splitlines():
        m = _DROP.match(line) or _SKIP.match(line)
        if not m:
            continue
        unit, rest = m.group(1), m.group(2)
        outcome = "drop" if _DROP.match(line) else "skip"
        pm = _PCT.search(rest)
        pct = float(pm.group(1)) if pm else None
        sha = src_sha(unit)
        cur = con.execute(
            "INSERT INTO install_attempt(unit, src_sha, outcome, pct, reason, ts) "
            "VALUES(?,?,?,?,?,?) ON CONFLICT(unit, src_sha) DO UPDATE SET "
            "outcome=excluded.outcome, pct=excluded.pct, reason=excluded.reason, ts=excluded.ts",
            (unit, sha, outcome, pct, rest[:300], time.time()))
        if cur.rowcount:
            updated += 1
    # A unit installed since then must not stay on the rejected list.
    con.execute("UPDATE install_attempt SET outcome='installed' WHERE unit IN "
                "(SELECT module||':'||name FROM unit WHERE status='matched')")
    con.commit()
    con.close()
    return added, updated


def rejected(unit: str | None = None) -> set[tuple[str, str]]:
    """{(unit, src_sha)} rejected for a measured reason (a `skip` is not a rejection)."""
    if not DB.exists():
        return set()
    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    try:
        try:
            rows = list(con.execute(
                "SELECT unit, src_sha FROM install_attempt WHERE outcome='drop' "
                "AND (pct IS NULL OR pct < 50)" + (" AND unit=?" if unit else ""),
                ((unit,) if unit else ())))
        except sqlite3.OperationalError:
            return set()
    finally:
        con.close()
    return set(rows)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--ingest", help="a drain log to parse")
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--rejected", help="print the rejected (unit, src_sha) pairs for a unit")
    a = ap.parse_args(argv)
    if a.ingest:
        added, updated = ingest(Path(a.ingest))
        print(f"recorded {updated} attempt(s) from {a.ingest}")
        return 0
    if a.rejected:
        for unit, sha in sorted(rejected(a.rejected)):
            print(f"{unit} {sha[:12]}")
        return 0
    if a.list:
        con = connect()
        for unit, sha, outcome, pct, reason in con.execute(
                "SELECT unit, src_sha, outcome, pct, reason FROM install_attempt "
                "ORDER BY ts DESC LIMIT 40"):
            print(f"{unit:34s} {outcome:9s} {('%.2f%%' % pct) if pct is not None else '     -':>8s} "
                  f"{sha[:10]} {str(reason)[:70]}")
        con.close()
        return 0
    ap.print_help()
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
