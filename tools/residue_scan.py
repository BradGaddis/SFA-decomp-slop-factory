#!/usr/bin/env python3
"""Measure, for every open unit, the ACTUAL distance from retail after the canonical chain.

WHY THIS EXISTS
---------------
The ledger's ranking terms are `size_equal`, `multiset_equal`, `seq_exact`, `folded_exact`
and `residual_blocks`, and none of them is a distance. `seq_exact` is an order-alignment
percentage over the SHORTER side, `pct` is a text percentage that a one-instruction stub can
score 100 on (insn_diff's docstring records the 4-byte `blr` scoring 100.00 % against a
164-byte function), and `residual_blocks` is a count, not a size. So "which unit is closest
to being closed" has never been answerable, and every sweep has ranked on a proxy.

This tool answers it directly. For each open unit it compiles the unit's own best stored body,
runs the canonical chain `all`, and reports the residue `idiom_mine` already defined:

    words  = sum over non-equal sequence-aligned blocks of max(len(cand), len(retail))
    blocks = how many such blocks there are

`words` is the best available proxy for "how far from byte-exact is this body", it falls for
every repaired instruction, and it is cheap: one compile plus one chain (~8 s) per unit.

It also records the FIRST differing block's shape (`first_mn`, `first_kind`). That is the
"where does this body first leave retail" question, and it is what selects a fixer family:
1,011 units were mined and 444 of them differ first at `stwu` - the prologue frame word.

    python3 tools/residue_scan.py --workers 12              # whole open corpus
    python3 tools/residue_scan.py --limit 40 --workers 4    # sample
    python3 tools/residue_scan.py --report                  # ranked frontier

It never installs anything and never edits a source.
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import sys
import time
from collections import Counter
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"

# DEFECT (throughput, not correctness): match.build serialises every compile on a global
# flock UNLESS MWCC_TMP is set, so a worker pool without it measures at concurrency 1 and
# the wall clock is N times the real cost. candidate_factory already sets this; a new tool
# that measures in a pool has to set it too or it silently loses its parallelism.
os.environ.setdefault("MWCC_TMP", str(ROOT / "build" / "scratch" / "cand" / "tmp"))

SCHEMA = """
CREATE TABLE IF NOT EXISTS residue_scan (
    unit      TEXT PRIMARY KEY,
    base_words INTEGER,          -- raw compile (post='')
    words     INTEGER,           -- after the canonical chain `all`
    blocks    INTEGER,
    kinds     TEXT,              -- json class histogram after `all`
    first_mn  TEXT,              -- mnemonic of the first differing candidate block
    first_kind TEXT,
    seq       REAL,              -- the unit's best stored seq_exact, for comparison
    compiler  TEXT,
    ts        REAL
);
"""


def _flags(raw) -> list[str]:
    try:
        if isinstance(raw, str) and raw.strip().startswith("["):
            return [str(t) for t in json.loads(raw)]
    except ValueError:
        pass
    if isinstance(raw, (list, tuple)):
        return [str(t) for t in raw]
    return str(raw or "").split()


def open_units(limit: int) -> list[str]:
    con = sqlite3.connect(str(DB), timeout=120)
    try:
        done = {r[0] for r in con.execute("SELECT unit FROM residue_scan")}
        rows = [f"{m}:{n}" for m, n in con.execute(
            "SELECT module, name FROM unit WHERE status='asm' ORDER BY module, name")]
    finally:
        con.close()
    rows = [u for u in rows if u not in done]
    return rows[:limit] if limit else rows


def scan_one(unit: str) -> dict:
    import fixer_climb as FC  # noqa: PLC0415
    import db as _db  # noqa: PLC0415

    body = FC.best_body(unit)
    if not body:
        return {"unit": unit, "skipped": "no stored body / source not found"}
    cache: dict = {}
    base = FC.measure(unit, body, [], cache)
    if base is None:
        return {"unit": unit, "skipped": "body does not compile"}
    after = FC.measure(unit, body, ["all"], cache)
    if after is None:
        return {"unit": unit, "skipped": "canonical chain failed"}

    # first differing block, from the chain's output
    import idiom_mine as IM  # noqa: PLC0415
    import insn_diff  # noqa: PLC0415
    import match as M  # noqa: PLC0415
    module, _, stem = unit.partition(":")
    retail = M.unit_paths(module, stem)["retail"]
    ca = insn_diff.instructions(Path(after["obj"]))
    re_ = insn_diff.instructions(retail)
    blocks = IM._blocks(ca, re_)
    first_mn = first_kind = ""
    if blocks:
        tag, c, r = blocks[0]
        first_kind = "one-sided" if tag != "replace" else IM._classify(c, r)
        first_mn = (c[0].split()[0] if c else (r[0].split()[0] if r else ""))

    con = sqlite3.connect(str(DB), timeout=180)
    try:
        seq = con.execute(
            "SELECT max(coalesce(seq_exact,-1)) FROM body_measure WHERE unit=?",
            (unit,)).fetchone()[0]
    finally:
        con.close()
    return {"unit": unit, "base_words": base["words"], "words": after["words"],
            "blocks": after["blocks"], "kinds": json.dumps(after["kinds"]),
            "first_mn": first_mn, "first_kind": first_kind, "seq": seq,
            "compiler": body["compiler"], "ts": time.time()}


def _worker(unit: str) -> dict:
    try:
        return scan_one(unit)
    except Exception as exc:  # noqa: BLE001 - one unit must never stop the corpus
        return {"unit": unit, "skipped": f"{type(exc).__name__}: {exc}"}


def report(top: int) -> int:
    con = sqlite3.connect(str(DB), timeout=120)
    try:
        n, skipped = con.execute("SELECT count(*), 0 FROM residue_scan").fetchone()
        print(f"units scanned {n}")
        print("\n--- first differing block after `all`, by mnemonic (units)")
        for r in con.execute("SELECT first_mn, count(*) n FROM residue_scan "
                             "GROUP BY first_mn ORDER BY n DESC LIMIT 12"):
            print(f"  {r[1]:5d}  {r[0]}")
        print("\n--- first differing block by class (units)")
        for r in con.execute("SELECT first_kind, count(*) n FROM residue_scan "
                             "GROUP BY first_kind ORDER BY n DESC LIMIT 10"):
            print(f"  {r[1]:5d}  {r[0]}")
        print("\n--- residue distribution (words)")
        for lo, hi in ((0, 4), (5, 16), (17, 32), (33, 64), (65, 128), (129, 256),
                       (257, 10 ** 9)):
            c = con.execute("SELECT count(*) FROM residue_scan WHERE words BETWEEN ? AND ?",
                            (lo, hi)).fetchone()[0]
            print(f"  {lo:5d}-{hi if hi < 10 ** 9 else 'inf':>5}  {c:5d} units")
        print(f"\n--- closest {top} by residue after `all`")
        for r in con.execute("SELECT unit, base_words, words, blocks, first_mn, seq "
                             "FROM residue_scan ORDER BY words ASC, blocks ASC LIMIT ?", (top,)):
            print(f"  {r[0]:36s} raw {r[1]:5d} -> {r[2]:5d} words / {r[3]:4d} blocks  "
                  f"first={r[4]:<10s} seq={r[5]}")
    finally:
        con.close()
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--workers", type=int, default=1)
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--top", type=int, default=30)
    a = ap.parse_args(argv)

    con = sqlite3.connect(str(DB), timeout=120)
    con.executescript(SCHEMA)
    con.commit()
    con.close()

    if a.report:
        return report(a.top)

    units = [u.strip() for u in a.units.split(",") if u.strip()] or open_units(a.limit)
    if not units:
        print("nothing to scan", file=sys.stderr)
        return 0
    t0 = time.time()
    done = skipped = 0
    # Autocommit, deliberately: holding one implicit transaction across 25 rows keeps the
    # write lock for minutes, and every other writer in the project (findings, memo rows,
    # cand_store) then fails with "database is locked".  A per-row commit in WAL is cheap.
    writer = sqlite3.connect(str(DB), timeout=300)
    writer.isolation_level = None
    writer.execute("PRAGMA busy_timeout=120000")
    writer.execute("PRAGMA synchronous=NORMAL")
    try:
        it = None
        if a.workers > 1:
            pool = ProcessPoolExecutor(max_workers=a.workers)
            it = pool.map(_worker, units)
        for i, row in enumerate((it or map(_worker, units)), 1):
            if row.get("skipped"):
                skipped += 1
                if skipped <= 20:
                    print(f"  skip {row['unit']}: {row['skipped']}", file=sys.stderr)
            else:
                done += 1
                writer.execute(
                    "INSERT OR REPLACE INTO residue_scan (unit, base_words, words, blocks, "
                    "kinds, first_mn, first_kind, seq, compiler, ts) "
                    "VALUES (?,?,?,?,?,?,?,?,?,?)",
                    (row["unit"], row["base_words"], row["words"], row["blocks"],
                     row["kinds"], row["first_mn"], row["first_kind"], row["seq"],
                     row["compiler"], row["ts"]))
            if i % 25 == 0:
                print(f"[{i}/{len(units)}] {done} scanned, {skipped} skipped, "
                      f"{time.time() - t0:.0f}s", file=sys.stderr)
    finally:
        writer.close()
    print(json.dumps({"units": len(units), "scanned": done, "skipped": skipped,
                      "seconds": round(time.time() - t0)}, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
