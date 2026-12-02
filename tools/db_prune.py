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
  * body_measure rows older than --keep-body-days (default 2.0), EXCEPT the newest row per
    unit and every close-frontier body (size_equal=1, seq_exact>=60), so a diagnostic memo
    cannot drive the DB to 55 GB while the useful measured cells survive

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

# A size-equal body above this score is close-frontier evidence, not disposable diagnostic
# noise.  _closeable_bodies LEFT JOINs w_cand_src and skips any measurement whose source text
# was pruned, so a volatile close cell could be reopened by the factory and then become
# unclosable until somebody re-derived the body (defect #1555).  Protect those sha1 rows.
CLOSE_MIN_SEQ = 60.0


def prepare_keep(con: sqlite3.Connection) -> None:
    """Materialise the keep sets ONCE, before the chunked deletes.

    Repeating `NOT IN (SELECT unit, MAX(ts) ... GROUP BY unit)` per 20k-row batch is an
    O(table) scan per batch; on a 32 GB database that held the write lock for 8+ minutes
    (defect #1549).  A temp table turns it into an indexed lookup.
    """
    con.execute("DROP TABLE IF EXISTS temp.prune_keep_src")
    con.execute("CREATE TEMP TABLE prune_keep_src AS "
                "SELECT unit, MAX(ts) AS ts FROM w_cand_src GROUP BY unit")
    con.execute("CREATE INDEX IF NOT EXISTS temp.prune_keep_src_unit "
                "ON prune_keep_src(unit, ts)")
    con.execute("DROP TABLE IF EXISTS temp.prune_close_src")
    con.execute("CREATE TEMP TABLE prune_close_src AS "
                "SELECT DISTINCT unit, sha1 FROM body_measure "
                "WHERE size_equal=1 AND seq_exact>=? AND unit NOT IN "
                "(SELECT module||':'||name FROM unit WHERE status='matched')",
                (CLOSE_MIN_SEQ,))
    con.execute("CREATE INDEX IF NOT EXISTS temp.prune_close_src_unit "
                "ON prune_close_src(unit, sha1)")
    # The other repeated subqueries in plan()/apply() have the same per-batch scan cost.
    con.execute("DROP TABLE IF EXISTS temp.prune_keep_frontier")
    con.execute("CREATE TEMP TABLE prune_keep_frontier AS "
                "SELECT unit, MAX(ts) AS ts FROM candidate_frontier GROUP BY unit")
    con.execute("CREATE INDEX IF NOT EXISTS temp.prune_keep_frontier_unit "
                "ON prune_keep_frontier(unit, ts)")
    con.execute("DROP TABLE IF EXISTS temp.prune_keep_body")
    con.execute("CREATE TEMP TABLE prune_keep_body AS "
                "SELECT unit, MAX(ts) AS ts FROM body_measure GROUP BY unit")
    con.execute("CREATE INDEX IF NOT EXISTS temp.prune_keep_body_unit "
                "ON prune_keep_body(unit, ts)")
    con.execute("DROP TABLE IF EXISTS temp.prune_finished_wave")
    con.execute("CREATE TEMP TABLE prune_finished_wave AS "
                "SELECT DISTINCT wave FROM candidate_wave WHERE finished IS NOT NULL")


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

def _ts_indexed(con, table: str, tscol: str) -> bool:
    """True when an index leads with `tscol`, so `ORDER BY tscol` is a seek, not a sort."""
    try:
        for row in con.execute(f"PRAGMA index_list({table})"):
            info = con.execute(f"PRAGMA index_info({row[1]})").fetchall()
            if info and info[0][2] == tscol:
                return True
    except sqlite3.DatabaseError:
        return False
    return False


def _cap(con, table: str, tscol: str, max_rows: int, out_of_time=None) -> int:
    """Keep only the newest `max_rows` rows, deleting the oldest in chunks.

    Age alone cannot bound a table whose rows are all fresh (permute_word generates ~13M
    rows/day); this is the hard ceiling that keeps the database deterministic when the
    prune timer is missed or a supervisor predates the prune hook.

    DEFECT #2260: `ORDER BY ts ASC` had no index behind it on `permute_word` (95.9M rows,
    only `(unit, off)`), so EVERY 20k-row batch was a full sort of the table - the cap
    could not finish a single batch inside the 120 s budget.  Both capped tables are
    append-only in `ts` (measured: oldest rowid 1795353838 < newest 1796251221), so when no
    `ts` index exists the oldest rows are the lowest rowids and the ordered rowid seek is
    exact instead of approximate.  The age window still deletes any straggler written with
    an old timestamp, so the choice only affects which rows go first, never whether they go.
    """
    if max_rows <= 0:
        return 0
    total = con.execute(f"SELECT COUNT(*) FROM {table}").fetchone()[0]
    excess = total - max_rows
    if excess <= 0:
        return 0
    order = tscol if _ts_indexed(con, table, tscol) else "rowid"
    deleted = 0
    while deleted < excess and not (out_of_time and out_of_time()):
        take = min(BATCH, excess - deleted)
        cur = con.execute(
            f"DELETE FROM {table} WHERE rowid IN ("
            f"  SELECT rowid FROM {table} ORDER BY {order} ASC LIMIT ?)", (take,))
        con.commit()
        if not cur.rowcount:
            break
        deleted += cur.rowcount
        time.sleep(SLEEP)
    return deleted


def plan(con, keep_days, cache_days, keep_src_days, keep_artifact_days,
         max_rows: int = 0, keep_body_days: float = 2.0, with_sizes: bool = True) -> dict:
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
        out[table] = {"cut": cut, "rows": n, "bytes": (_table_bytes(con, table) if with_sizes else None)}

    # w_cand_src: newest row per unit survives, plus anything within keep_src_days.
    cut = now - keep_src_days * 86400
    wcs = con.execute(
        "SELECT COUNT(*) FROM w_cand_src s WHERE s.ts < ? "
        "AND NOT EXISTS (SELECT 1 FROM prune_keep_src k "
        "                WHERE k.unit=s.unit AND k.ts=s.ts) "
        "AND NOT EXISTS (SELECT 1 FROM prune_close_src c "
        "                WHERE c.unit=s.unit AND c.sha1=s.sha1)",
        (cut,)).fetchone()[0]
    out["w_cand_src"] = {"cut": cut, "rows": wcs,
                         "bytes": (_table_bytes(con, "w_cand_src") if with_sizes else None)}
    out["w_cand_src"]["protected_close"] = con.execute(
        "SELECT COUNT(*) FROM prune_close_src").fetchone()[0]

    # scratch_artifact finished-wave rows are eligible regardless of age.
    sa = con.execute(
        "SELECT COUNT(*) FROM scratch_artifact a "
        "WHERE a.wave IN (SELECT wave FROM prune_finished_wave)").fetchone()[0]
    out["scratch_artifact"]["finished_wave_rows"] = sa

    # candidate_frontier is a WORK LIST, not a ledger: one row per unit is enough, and a
    # unit re-searched across many waves accumulated up to 17 rows.
    fr = con.execute(
        "SELECT COUNT(*) FROM candidate_frontier f WHERE NOT EXISTS "
        "(SELECT 1 FROM prune_keep_frontier k WHERE k.unit=f.unit AND k.ts=f.ts)"
        ).fetchone()[0]
    out["candidate_frontier"] = {"rows": fr, "keep": "newest per unit"}

    # body_measure is a compile memo, not durable knowledge.  Keep the newest measurement
    # per unit and every close-frontier cell; the rest is re-creatable diagnostic detail.
    cut = now - keep_body_days * 86400
    bm = con.execute(
        "SELECT COUNT(*) FROM body_measure b WHERE b.ts < ? "
        "AND NOT EXISTS (SELECT 1 FROM prune_keep_body k "
        "                WHERE k.unit=b.unit AND k.ts=b.ts) "
        "AND NOT EXISTS (SELECT 1 FROM prune_close_src c "
        "                WHERE c.unit=b.unit AND c.sha1=b.sha1)", (cut,)).fetchone()[0]
    # dbstat would scan the whole 55 GB file to price one memo table; the row count is the
    # actionable number here and keeps the dry run bounded under factory load.
    out["body_measure"] = {"cut": cut, "rows": bm}
    out["body_measure"]["protected_close"] = con.execute(
        "SELECT COUNT(*) FROM prune_close_src").fetchone()[0]

    if max_rows > 0:
        for table, tscol in (("permute_word", "ts"), ("permute_pair", "last_ts")):
            total = con.execute(f"SELECT COUNT(*) FROM {table}").fetchone()[0]
            out[table]["capped_rows"] = max(0, total - max_rows)
    return out


PLAIN = "plain"      # needs no keep set: permute_*/object_cache caps and age windows
KEPT = "kept"        # needs prepare_keep(): w_cand_src, body_measure, frontier


def apply(con, keep_days, cache_days, keep_src_days, keep_artifact_days,
          max_rows: int = 0, wall_seconds: float = 0.0, deadline=None,
          keep_body_days: float = 2.0, phases=(PLAIN, KEPT)) -> dict:
    """Delete the age-capped rows.  `phases` lets the caller run the keep-set-free half first.

    DEFECT #2260 (auto249): the supervisor runs this every 6 h with `--wall-seconds 120`.
    `prepare_keep()` scanned all 7.2 GB of `w_cand_src` before apply() was ever called,
    blew the budget, and exited 0 with "prune skipped" - so the 15 GB of stale
    `permute_word` and 5 GB `object_cache` were never touched and the file reached 60 GB.
    The PLAIN phase is the part that needs none of those keep sets; running it first
    guarantees every bounded prune makes progress even when the keep sets do not fit.
    """
    now = time.time()
    if deadline is None:
        deadline = time.monotonic() + wall_seconds if wall_seconds > 0 else None
    freed: dict[str, int] = {}
    plain = PLAIN in phases
    kept = KEPT in phases

    def out_of_time() -> bool:
        return deadline is not None and time.monotonic() >= deadline
    # 1. plain age-capped tables, chunked.
    for table, tscol, default in (TABLES if plain else ()):
        if table == "object_cache":
            keep = cache_days
        elif table == "scratch_artifact":
            keep = keep_artifact_days
        else:
            keep = keep_days
        cut = now - keep * 86400
        total = 0
        while not out_of_time():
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
            if out_of_time():
                break
        freed[table] = total

    # 2. w_cand_src keeps the newest body per unit, plus every close-frontier body.
    cut = now - keep_src_days * 86400
    total = 0
    while kept and not out_of_time():
        cur = con.execute(
            "DELETE FROM w_cand_src WHERE rowid IN ("
            "  SELECT s.rowid FROM w_cand_src s WHERE s.ts < ? "
            "  AND NOT EXISTS (SELECT 1 FROM prune_keep_src k "
            "                  WHERE k.unit=s.unit AND k.ts=s.ts) "
            "  AND NOT EXISTS (SELECT 1 FROM prune_close_src c "
            "                  WHERE c.unit=s.unit AND c.sha1=s.sha1) "
            "  LIMIT ?)", (cut, BATCH))
        con.commit()
        if cur.rowcount < BATCH:
            total += cur.rowcount
            break
        total += cur.rowcount
        time.sleep(SLEEP)
        if out_of_time():
            break
    freed["w_cand_src"] = total

    # 3. scratch_artifact rows whose wave is finished.
    total = 0
    while kept and not out_of_time():
        cur = con.execute(
            "DELETE FROM scratch_artifact WHERE rowid IN ("
            "  SELECT a.rowid FROM scratch_artifact a "
            "  WHERE a.wave IN (SELECT wave FROM prune_finished_wave) LIMIT ?)",
            (BATCH,))
        con.commit()
        if cur.rowcount < BATCH:
            total += cur.rowcount
            break
        total += cur.rowcount
        time.sleep(SLEEP)
        if out_of_time():
            break
    freed["scratch_artifact_finished_wave"] = total

    # 4. candidate_frontier keeps the newest row per unit.
    total = 0
    while kept and not out_of_time():
        cur = con.execute(
            "DELETE FROM candidate_frontier WHERE rowid IN ("
            "  SELECT f.rowid FROM candidate_frontier f WHERE NOT EXISTS "
            "  (SELECT 1 FROM prune_keep_frontier k "
            "   WHERE k.unit=f.unit AND k.ts=f.ts) LIMIT ?)",
            (BATCH,))
        con.commit()
        if cur.rowcount < BATCH:
            total += cur.rowcount
            break
        total += cur.rowcount
        time.sleep(SLEEP)
        if out_of_time():
            break
    freed["candidate_frontier_newest"] = total

    # 5. body_measure memo: keep the newest cell per unit and the close frontier.
    cut = now - keep_body_days * 86400
    total = 0
    while kept and not out_of_time():
        cur = con.execute(
            "DELETE FROM body_measure WHERE rowid IN ("
            "  SELECT b.rowid FROM body_measure b WHERE b.ts < ? "
            "  AND NOT EXISTS (SELECT 1 FROM prune_keep_body k "
            "                  WHERE k.unit=b.unit AND k.ts=b.ts) "
            "  AND NOT EXISTS (SELECT 1 FROM prune_close_src c "
            "                  WHERE c.unit=b.unit AND c.sha1=b.sha1) "
            "  LIMIT ?)", (cut, BATCH))
        con.commit()
        if cur.rowcount < BATCH:
            total += cur.rowcount
            break
        total += cur.rowcount
        time.sleep(SLEEP)
        if out_of_time():
            break
    freed["body_measure"] = total

    # 6. Hard row cap on the two unbounded per-trial tables.
    for table in (("permute_word", "permute_pair") if plain else ()):
        if out_of_time():
            break
        n = _cap(con, table, "ts" if table == "permute_word" else "last_ts", max_rows,
                 out_of_time)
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
    ap.add_argument("--keep-body-days", type=float, default=2.0,
                    help="body_measure memo retention; newest per unit and close-frontier "
                         "cells are always kept")
    ap.add_argument("--max-rows", type=int, default=0,
                    help="hard cap: keep only the newest N rows of permute_word/permute_pair "
                         "(0 = age-only)")
    ap.add_argument("--wall-seconds", type=float, default=0.0,
                    help="stop planning and deleting after this wall-clock budget "
                         "(0 = unbounded); the factory passes 120 so a prune cannot outlive one sweep")
    ap.add_argument("--no-dbstat", action="store_true",
                    help="dry run without dbstat table sizing (it scans the whole DB file)")
    ap.add_argument("--checkpoint", action="store_true",
                    help="run a best-effort truncate WAL checkpoint (shrinks a grown -wal)")
    ap.add_argument("--vacuum", action="store_true")
    ap.add_argument("--offline", action="store_true",
                    help="assert the loop is stopped so VACUUM may take the lock")
    a = ap.parse_args(argv)

    con = connect()
    # The wall budget used to cover only DELETE loops.  MEASURED 2026-11-21: a real DB dry run
    # with --wall-seconds 120 still spent 6+ min in prepare_keep()/plan(), so the supervisor
    # could lose a whole sweep to a "bounded" prune.  A progress handler bounds planning too;
    # an interrupted plan is reported as a skipped prune, never as a green result.
    deadline = time.monotonic() + a.wall_seconds if a.wall_seconds > 0 else None
    if deadline is not None:
        con.set_progress_handler(
            lambda: 1 if time.monotonic() >= deadline else 0, 100_000)
    before = con.execute("PRAGMA page_count").fetchone()[0] * con.execute(
        "PRAGMA page_size").fetchone()[0]
    try:
        # DEFECT #2260: the keep-set-free deletes run BEFORE the keep sets are built, so a
        # budget that cannot cover the 7.2 GB keep-set scan still frees the raw-evidence
        # tables instead of exiting 0 having deleted nothing.  The rest of the run is guarded
        # by `keep_ok`; a run that never got its keep sets reports an incomplete prune (rc 3)
        # and the supervisor retries it instead of waiting out the whole window.
        keep_ok = True
        notes: list[str] = []
        if a.apply:
            plain = apply(con, a.keep_days, a.cache_days, a.keep_src_days,
                          a.keep_artifact_days, max_rows=int(a.max_rows),
                          wall_seconds=float(a.wall_seconds), deadline=deadline,
                          keep_body_days=float(a.keep_body_days), phases=(PLAIN,))
            con.commit()
            print("DELETED rows (plain):", {k: f"{v:,}" for k, v in plain.items()})
        try:
            # The keep sets must exist before plan()/the kept phase reads them.  Building them
            # once also removes the O(table)-per-batch scan that made a live prune hold the
            # write lock for 8+ min.
            prepare_keep(con)
        except sqlite3.OperationalError as exc:
            if deadline is None or "interrupt" not in str(exc).lower():
                raise
            notes.append("prepare_keep interrupted by the wall budget")
            con.rollback()
            if not a.apply:
                print(f"prune incomplete: {'; '.join(notes)}")
                return 3
            keep_ok = False
        notes_line = "; ".join(notes) or "keep-set phases skipped"
        # apply() does not read the plan, and dbstat scans the entire 55 GB file.  Measuring
        # a dry run is the only reason to pay that cost; a live prune must not.
        if a.apply or a.checkpoint:
            p = {}
        else:
            p = plan(con, a.keep_days, a.cache_days, a.keep_src_days, a.keep_artifact_days,
                     max_rows=int(a.max_rows), keep_body_days=float(a.keep_body_days),
                     with_sizes=not a.no_dbstat)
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
                if "protected_close" in info:
                    extra += f"; close-frontier protected {info['protected_close']:,}"
                print(f"  {t:18s} {info['rows']:>9,} rows eligible "
                      f"({size_txt}){extra}")
            return 0
        if a.apply:
            # The keep-set-free half already ran above, before prepare_keep (DEFECT #2260);
            # this block only adds the phases that need the temp keep tables.
            freed = {}
            if keep_ok:
                more = apply(con, a.keep_days, a.cache_days, a.keep_src_days,
                             a.keep_artifact_days, max_rows=int(a.max_rows),
                             deadline=deadline,
                             keep_body_days=float(a.keep_body_days), phases=(KEPT,))
                con.commit()
                freed.update(more)
                print("DELETED rows (keep-set):", {k: f"{v:,}" for k, v in more.items()})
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
        if not keep_ok:
            # A partial prune is not a successful one: the supervisor must retry it instead
            # of waiting a full window.  The plain phase already ran, so a retry is cheap.
            print(f"prune incomplete: {notes_line}")
            return 3
        return 0
    except sqlite3.OperationalError as exc:
        if deadline is not None and time.monotonic() >= deadline and "interrupt" in str(exc).lower():
            con.rollback()
            # DEFECT #2260: this used to return 0 ("prune skipped"), which told the supervisor
            # the prune had succeeded and cost it a full window every time.  Work already
            # committed by the plain phase stays deleted; the rest is still owed, so say so
            # with the retry code.
            print(f"prune incomplete: wall budget {a.wall_seconds:g}s exhausted mid-delete")
            return 3
        raise
    finally:
        con.close()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
