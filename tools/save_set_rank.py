#!/usr/bin/env python3
"""Rank OPEN units by the one progress measure the tuple cannot see: the callee-saved set.

WHY THIS EXISTS
---------------
`body_report.metrics` computes `save_set` (the callee-saved GPRs/FPRs the prologue
saves) and says so in its docstring: a body at 744/744 words and 100 % folded can
still be wrong because its prologue saves r22-r31 where retail saves r25-r31. Every
other metric - size_equal, multiset, seq_exact, folded_exact - is blind to it because
the live ranges are simply over-extended, so the factory ranks such a body as done and
the lane that picks it up has no signal telling it WHICH wall it is on.

`tools/savereg_census.py` measures the population, but it compiles each body and its
`savereg_pop` rows cover units that have since been installed (0 overlap with the
current queue). This tool is the routing half: it compares the candidate objects the
project ALREADY built (scratch/cand/**) against each open unit's retail object and
records the best body per unit in `save_set_rank`, with no compile at all.

Only size-equal objects are scored (a different .text size already has a size fixer,
and the prologue comparison is meaningless across a frame change), and the scan is
cached on (path, mtime, size), so a rerun after one lane's work is seconds instead of
minutes - the first full scan is ~2.5 minutes.

    python3 tools/save_set_rank.py                  # rescan, rebuild save_set_rank
    python3 tools/save_set_rank.py --report 20      # show the best open rows
    python3 tools/save_set_rank.py --module main --min-folded 95
    python3 tools/save_set_rank.py --offline        # report from the table, no scan

Exit codes: 0 = at least one row, 1 = none (a clean queue, not an error).
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import body_report as BR  # noqa: E402
import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
CREATE TABLE IF NOT EXISTS save_set_rank (
    unit TEXT PRIMARY KEY, module TEXT NOT NULL, bytes INTEGER,
    blocker TEXT, path TEXT NOT NULL, folded_exact REAL, seq_exact REAL,
    delta INTEGER NOT NULL, cand_gprs TEXT, retail_gprs TEXT,
    cand_fprs TEXT, retail_fprs TEXT, ts REAL NOT NULL
);
CREATE TABLE IF NOT EXISTS save_set_rank_cache (
    path TEXT PRIMARY KEY, mtime REAL NOT NULL, size INTEGER NOT NULL,
    module TEXT, unit TEXT NOT NULL, text_size INTEGER NOT NULL,
    retail_size INTEGER NOT NULL, folded_exact REAL, seq_exact REAL,
    delta INTEGER NOT NULL, cand_gprs TEXT, retail_gprs TEXT,
    cand_fprs TEXT, retail_fprs TEXT, ts REAL NOT NULL
);
"""


def retail_text(module: str, unit: str, cache: dict) -> tuple[bytes | None, Path | None]:
    key = (module, unit)
    if key in cache:
        return cache[key]
    try:
        p = M.unit_paths(module, unit)["retail"]
    except Exception:  # noqa: BLE001 - an unknown unit is just not scorable
        cache[key] = (None, None)
        return cache[key]
    data = (M.section_bytes(p) or {}).get(".text") if p.is_file() else None
    cache[key] = (data, p)
    return cache[key]


def scan(con: sqlite3.Connection, only_module: str | None, min_folded: float) -> int:
    open_units: dict[str, set[str]] = {}
    meta: dict[tuple[str, str], tuple[int, str]] = {}
    for m, u, b, blk in con.execute("select module, unit, bytes, blocker from queue"):
        open_units.setdefault(m, set()).add(u)
        meta[(m, u)] = (b, blk or "")
    cache_rows = {(p, mt, sz): row for p, mt, sz, row in (
        (r[0], r[1], r[2],
         (r[3], r[4], r[5], r[6], r[7], r[8], r[9], r[10], r[11], r[12]))
        for r in con.execute(
            "select path, mtime, size, module, unit, text_size, retail_size, folded_exact,"
            " seq_exact, delta, cand_gprs, retail_gprs from save_set_rank_cache"))}
    text_cache: dict[tuple[str, str], tuple[bytes | None, Path | None]] = {}
    best: dict[str, tuple] = {}
    scanned = cached = 0
    now = time.time()
    for root, _dirs, files in os.walk(ROOT / "scratch" / "cand"):
        mod = os.path.basename(root)
        if mod not in open_units or (only_module and mod != only_module):
            continue
        for f in files:
            if not f.endswith(".o"):
                continue
            stem = f.split(".")[0]
            if stem not in open_units[mod]:
                continue
            p = Path(root) / f
            try:
                st = p.stat()
            except OSError:
                continue
            key = (str(p), st.st_mtime, st.st_size)
            row = cache_rows.get(key)
            if row is not None:
                (rmod, runit, tsz, rsz, folded, seq, delta, cg, rg) = row
                cached += 1
            else:
                rtext, _ = retail_text(mod, stem, text_cache)
                if rtext is None:
                    continue
                ctext = (M.section_bytes(p) or {}).get(".text")
                if ctext is None:
                    continue
                if len(ctext) != len(rtext):
                    # record the miss so a rerun does not re-parse the header
                    con.execute(
                        "insert or replace into save_set_rank_cache values"
                        " (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                        (str(p), st.st_mtime, st.st_size, mod, stem, len(ctext),
                         len(rtext), None, None, 0, "", "", "", "", now))
                    continue
                met = BR.metrics(p, M.unit_paths(mod, stem)["retail"])
                ss = met["save_set"]
                con.execute(
                    "insert or replace into save_set_rank_cache values"
                    " (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                    (str(p), st.st_mtime, st.st_size, mod, stem, len(ctext), len(rtext),
                     met["folded_exact"], met["seq_exact"], ss["delta"],
                     json.dumps(ss["cand_gprs"]), json.dumps(ss["retail_gprs"]),
                     json.dumps(ss["cand_fprs"]), json.dumps(ss["retail_fprs"]), now))
                scanned += 1
                folded, seq, delta, cg, rg = (met["folded_exact"], met["seq_exact"],
                                              ss["delta"], ss["cand_gprs"],
                                              ss["retail_gprs"])
                cf, rf = ss["cand_fprs"], ss["retail_fprs"]
                unit_key = f"{mod}:{stem}"
                cand = (folded, seq, -abs(delta), delta, str(p), cg, rg, cf, rf)
                if unit_key not in best or cand > best[unit_key]:
                    best[unit_key] = cand
                continue
            unit_key = f"{rmod}:{runit}"
            if folded is None:
                continue
            try:
                cg = tuple(json.loads(cg or "[]"))
                rg = tuple(json.loads(rg or "[]"))
            except ValueError:
                continue
            cand = (folded, seq, -abs(delta), delta, str(p), cg, rg, (), ())
            if unit_key not in best or cand > best[unit_key]:
                best[unit_key] = cand
    # units whose cache row already exists but whose file was not walked (moved away) keep
    # their old ranking: a deleted object cannot outrank a live one, so drop them.
    con.execute("delete from save_set_rank")
    for unit_key, cand in best.items():
        folded, seq, _neg, delta, path, cg, rg, cf, rf = cand
        if folded < min_folded:
            continue
        mod, _, name = unit_key.partition(":")
        b, blk = meta.get((mod, name), (None, ""))
        con.execute("insert or replace into save_set_rank values"
                    " (?,?,?,?,?,?,?,?,?,?,?,?,?)",
                    (unit_key, mod, b, blk, path, folded, seq, delta,
                     json.dumps(list(cg)), json.dumps(list(rg)),
                     json.dumps(list(cf)), json.dumps(list(rf)), now))
    con.commit()
    print(f"save_set_rank: scanned {scanned}, cached {cached}, ranked {len(best)} "
          f"unit(s) at folded>={min_folded:g}")
    return len(best)


def report(con: sqlite3.Connection, limit: int, min_folded: float,
           only_module: str | None) -> int:
    sql = ("select unit, blocker, bytes, folded_exact, seq_exact, delta,"
           " cand_gprs, retail_gprs, path from save_set_rank where folded_exact>=?")
    args: list = [min_folded]
    if only_module:
        sql += " and module=?"
        args.append(only_module)
    sql += " order by (delta=0), folded_exact desc, abs(delta) desc limit ?"
    args.append(limit)
    rows = list(con.execute(sql, args))
    if not rows:
        print("save_set_rank: no open unit with a size-equal candidate object")
        return 1
    for unit, blk, b, folded, seq, delta, cg, rg, path in rows:
        print(f"{folded:6.2f}% folded  {seq:6.2f}% seq  delta {delta:+d}  {unit}  "
              f"{b}B {blk or '-'}\n    cand {cg} retail {rg}\n    {path}")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--report", type=int, default=0, metavar="N")
    ap.add_argument("--offline", action="store_true")
    ap.add_argument("--module", default=None)
    ap.add_argument("--min-folded", type=float, default=0.0)
    a = ap.parse_args(argv)
    con = sqlite3.connect(DB)
    con.executescript(SCHEMA)
    if not a.offline:
        scan(con, a.module, a.min_folded)
    if a.report:
        return report(con, a.report, a.min_folded, a.module)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
