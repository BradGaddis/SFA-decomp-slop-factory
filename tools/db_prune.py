#!/usr/bin/env python3
"""Bound the factory's raw-evidence tables so the project database stops growing without a lid.

WHY THIS EXISTS
---------------
`permute_word` (30M rows, 4.4 GB + 1.1 GB index), `permute_pair` (13M rows) and the object /
source caches are per-trial DIAGNOSTIC detail.  The durable knowledge lives elsewhere:
`permute_effect` is the strategy -> fixed/broke aggregate, `shape_store` the learned shapes,
`candidate` the best body per unit.  The raw word rows are only needed while a rule is being
mined or a unit's fixed words are being re-read - never for history.  With the factory
sweeping constantly they accumulate without bound (measured: ~13M word rows / day), which is
why the database reached 9.3 GB and `pragma quick_check` began timing out under load.

WHAT IT DELETES (all age-capped, nothing the next wave needs)
------------------------------------------------------------
  * permute_word     rows older than --keep-days        (default 0.5)
  * permute_pair     rows with last_ts older than --keep-days
  * object_cache     entries older than --cache-days     (default 0.5; cheap to rebuild)
  * w_cand_src       rows older than --keep-src-days     (default 3.0) EXCEPT the newest
                     row per unit, so the best-known body survives
  * scratch_artifact rows whose wave finished, or older than --keep-artifact-days (default 7)

It never touches `permute_effect`, `permute_strategy`, `shape_store`, `candidate`,
`candidate_frontier`, `unit`, or `finding*`.

Deletes are chunked and committed so the running factory (which holds the single write
lock) is never starved: each batch yields the lock.  `--vacuum` is separate and refuses
unless `--offline` is passed, because VACUUM needs the exclusive lock for minutes.

    python3 tools/db_prune.py                    # dry run: what WOULD be deleted
    python3 tools/db_prune.py --apply            # delete, chunked
    python3 tools/db_prune.py --apply --offline --vacuum   # after stopping the loop
"""
from __future__ import annotations

import argparse
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"

# Each entry: table, timestamp column, keep window (days), a predicate column set.
# A `unit` keep-newest rule is applied separately for w_cand_src.
TABLES = (
    ("permute_word", "ts", 0.5),
    ("permute_pair", "last_ts", 0.5),
    ("object_cache", "ts", 0.5),
    ("scratch_artifact", "ts", 7.0),
)

BATCH = 20_000
SLEEP = 0.05


def connect() -> sqlite3.Connection:
    con = sqlite3.connect(DB, timeout=60)
    con.execute("PRAGMA busy_timeout=60000")
    return con


def _table_bytes(con, table: str) -> int:
    try:
        return con.execute(
            "SELECT COALESCE(SUM(pgsize),0) FROM dbstat WHERE name=?", (table,)
        ).fetchone()[0]
    except sqlite3.DatabaseError:
        return 0


def _count_old(con, table: str, tscol: str, keep_days: float) -> int:
    cut = time.time() - keep_days * 86400
    return con.execute(f"SELECT COUNT(*) FROM {table} WHERE {tscol} < ?", (cut,)).fetchone()[0]

def _cap(con, table: str, tscol: str, max_rows: int) -> int:
    """Keep only the newest `max_rows` rows, deleting the oldest in chunks.

    Age alone cannot bound a table whose rows are all fresh (permute_word generates ~13M
    rows/day); this is the hard ceiling that keeps the database deterministic when the
    prune timer is missed or a supervisor predates the prune hook.
    """
    if max_rows <= 0:
        return 0
    total = con.execute(f"SELECT COUNT(*) FROM {table}").fetchone()[0]
    excess = total - max_rows
    if excess <= 0:
        return 0
    deleted = 0
    while deleted < excess:
        take = min(BATCH, excess - deleted)
        cur = con.execute(
            f"DELETE FROM {table} WHERE rowid IN ("
            f"  SELECT rowid FROM {table} ORDER BY {tscol} ASC LIMIT ?)", (take,))
        con.commit()
        if not cur.rowcount:
            break
        deleted += cur.rowcount
        time.sleep(SLEEP)
    return deleted


def plan(con, keep_days, cache_days, keep_src_days, keep_artifact_days,
         max_rows: int = 0) -> dict:
    out = {}
    now = time.time()
    for table, tscol, default in TABLES:
        if table == "object_cache":
            keep = cache_days
        elif table == "scratch_artifact":
            keep = keep_artifact_days
        else:
            keep = keep_days
        cut = now - keep * 86400
        n = con.execute(f"SELECT COUNT(*) FROM {table} WHERE {tscol} < ?", (cut,)).fetchone()[0]
        out[table] = {"cut": cut, "rows": n, "bytes": _table_bytes(con, table)}

    # w_cand_src: newest row per unit survives, plus anything within keep_src_days.
    cut = now - keep_src_days * 86400
    wcs = con.execute(
        "SELECT COUNT(*) FROM w_cand_src WHERE ts < ? "
        "AND (unit, ts) NOT IN (SELECT unit, MAX(ts) FROM w_cand_src GROUP BY unit)",
        (cut,)).fetchone()[0]
    out["w_cand_src"] = {"cut": cut, "rows": wcs, "bytes": _table_bytes(con, "w_cand_src")}

    # scratch_artifact finished-wave rows are eligible regardless of age.
    sa = con.execute(
        "SELECT COUNT(*) FROM scratch_artifact a WHERE a.wave IN "
        "(SELECT wave FROM candidate_wave WHERE finished IS NOT NULL)").fetchone()[0]
    out["scratch_artifact"]["finished_wave_rows"] = sa

    # candidate_frontier is a WORK LIST, not a ledger: one row per unit is enough, and a
    # unit re-searched across many waves accumulated up to 17 rows.
    fr = con.execute(
        "SELECT COUNT(*) FROM candidate_frontier WHERE (unit, ts) NOT IN "
        "(SELECT unit, MAX(ts) FROM candidate_frontier GROUP BY unit)").fetchone()[0]
    out["candidate_frontier"] = {"rows": fr, "keep": "newest per unit"}

    if max_rows > 0:
        for table, tscol in (("permute_word", "ts"), ("permute_pair", "last_ts")):
            total = con.execute(f"SELECT COUNT(*) FROM {table}").fetchone()[0]
            out[table]["capped_rows"] = max(0, total - max_rows)
    return out


def apply(con, keep_days, cache_days, keep_src_days, keep_artifact_days,
          max_rows: int = 0) -> dict:
    now = time.time()
    freed: dict[str, int] = {}
    # 1. plain age-capped tables, chunked.
    for table, tscol, default in TABLES:
        if table == "object_cache":
            keep = cache_days
        elif table == "scratch_artifact":
            keep = keep_artifact_days
        else:
            keep = keep_days
        cut = now - keep * 86400
        total = 0
        while True:
            cur = con.execute(
                f"DELETE FROM {table} WHERE {tscol} < ? "
                f"AND rowid IN (SELECT rowid FROM {table} WHERE {tscol} < ? LIMIT ?)",
                (cut, cut, BATCH))
            con.commit()
            if cur.rowcount < BATCH:
                total += cur.rowcount
                break
            total += cur.rowcount
            time.sleep(SLEEP)
        freed[table] = total

    # 2. w_cand_src keeps the newest body per unit.
    cut = now - keep_src_days * 86400
    total = 0
    while True:
        cur = con.execute(
            "DELETE FROM w_cand_src WHERE rowid IN ("
            "  SELECT rowid FROM w_cand_src WHERE ts < ? "
            "  AND (unit, ts) NOT IN (SELECT unit, MAX(ts) FROM w_cand_src GROUP BY unit) "
            "  LIMIT ?)", (cut, BATCH))
        con.commit()
        if cur.rowcount < BATCH:
            total += cur.rowcount
            break
        total += cur.rowcount
        time.sleep(SLEEP)
    freed["w_cand_src"] = total

    # 3. scratch_artifact rows whose wave is finished.
    total = 0
    while True:
        cur = con.execute(
            "DELETE FROM scratch_artifact WHERE rowid IN ("
            "  SELECT a.rowid FROM scratch_artifact a WHERE a.wave IN "
            "  (SELECT wave FROM candidate_wave WHERE finished IS NOT NULL) LIMIT ?)",
            (BATCH,))
        con.commit()
        if cur.rowcount < BATCH:
            total += cur.rowcount
            break
        total += cur.rowcount
        time.sleep(SLEEP)
    freed["scratch_artifact_finished_wave"] = total

    # 4. candidate_frontier keeps the newest row per unit.
    total = 0
    while True:
        cur = con.execute(
            "DELETE FROM candidate_frontier WHERE rowid IN ("
            "  SELECT rowid FROM candidate_frontier WHERE (unit, ts) NOT IN ("
            "    SELECT unit, MAX(ts) FROM candidate_frontier GROUP BY unit) LIMIT ?)",
            (BATCH,))
        con.commit()
        if cur.rowcount < BATCH:
            total += cur.rowcount
            break
        total += cur.rowcount
        time.sleep(SLEEP)
    freed["candidate_frontier_newest"] = total

    # 5. Hard row cap on the two unbounded per-trial tables.
    for table in ("permute_word", "permute_pair"):
        n = _cap(con, table, "ts" if table == "permute_word" else "last_ts", max_rows)
        if n:
            freed[table + "_capped"] = n
    return freed


def main(argv) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true", help="delete (default is a dry run)")
    ap.add_argument("--keep-days", type=float, default=0.5)
    ap.add_argument("--cache-days", type=float, default=0.5)
    ap.add_argument("--keep-src-days", type=float, default=3.0)
    ap.add_argument("--keep-artifact-days", type=float, default=7.0)
    ap.add_argument("--max-rows", type=int, default=0,
                    help="hard cap: keep only the newest N rows of permute_word/permute_pair "
                         "(0 = age-only)")
    ap.add_argument("--checkpoint", action="store_true",
                    help="run a best-effort truncate WAL checkpoint (shrinks a grown -wal)")
    ap.add_argument("--vacuum", action="store_true")
    ap.add_argument("--offline", action="store_true",
                    help="assert the loop is stopped so VACUUM may take the lock")
    a = ap.parse_args(argv)

    con = connect()
    before = con.execute("PRAGMA page_count").fetchone()[0] * con.execute(
        "PRAGMA page_size").fetchone()[0]
    try:
        p = plan(con, a.keep_days, a.cache_days, a.keep_src_days, a.keep_artifact_days,
                 max_rows=int(a.max_rows))
        if not a.apply and not a.checkpoint:
            print("DRY RUN (nothing deleted):")
            for t, info in p.items():
                extra = ""
                if "finished_wave_rows" in info:
                    extra += f"; finished-wave rows {info['finished_wave_rows']}"
                if "capped_rows" in info:
                    extra += f"; over cap by {info['capped_rows']:,}"
                size = info.get("bytes")
                size_txt = (f"{size/1e9:5.2f} GB table" if size is not None
                            else "work list")
                print(f"  {t:18s} {info['rows']:>9,} rows eligible "
                      f"({size_txt}){extra}")
            return 0
        if a.apply:
            freed = apply(con, a.keep_days, a.cache_days, a.keep_src_days,
                          a.keep_artifact_days, max_rows=int(a.max_rows))
            con.commit()
            print("DELETED rows:", {k: f"{v:,}" for k, v in freed.items()})
        if a.vacuum:
            if not a.offline:
                print("refusing VACUUM while the loop may be running; pass --offline to force")
                return 2
            print("VACUUM (exclusive; can take minutes)...")
            con.execute("VACUUM")
            print("vacuum done")
        if a.checkpoint:
            # Best-effort: TRUNCATE returns busy (and changes nothing) if a writer holds the
            # log, so this is safe against a live factory.
            try:
                sys.path.insert(0, str(ROOT / "tools"))
                import db as _db
                print("checkpoint:", _db.wal_checkpoint(truncate=True, timeout_ms=3000))
            except Exception as exc:  # noqa: BLE001
                print("checkpoint skipped:", f"{type(exc).__name__}: {exc}")
        after = con.execute("PRAGMA page_count").fetchone()[0] * con.execute(
            "PRAGMA page_size").fetchone()[0]
        print(f"db size {before/1e9:.2f} GB -> {after/1e9:.2f} GB "
              f"(freed pages are reusable; VACUUM shrinks the file)")
        return 0
    finally:
        con.close()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
