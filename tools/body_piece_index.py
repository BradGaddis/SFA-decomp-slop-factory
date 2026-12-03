#!/usr/bin/env python3
"""body_piece_index.py -- build the word -> source-line corpus from MATCHED units.

`body_try_piece --glob` answers "which source line produced this instruction word?" and
that only works if the corpus is populated. A matched unit is by definition a body whose
words ARE retail's, so indexing it teaches the corpus the correct line for every word it
contains - including the words an open unit still gets wrong.

One compile per unit (with -g, which changes neither .text nor relocations), bounded and
resumable: a unit already in `body_piece` is skipped unless --refresh.

    python3 tools/body_piece_index.py --limit 400
    python3 tools/body_piece_index.py --limit 0 --workers 8      # everything matched
    python3 tools/body_piece_index.py --stats
"""
from __future__ import annotations

import argparse
import sqlite3
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(TOOLS / "mcp"))

import paths  # noqa: E402

ROOT = paths.ROOT
sys.path.insert(0, str(paths.TOOLS))
DB = ROOT / "scratch" / "data" / "project.db"

# DEFECT (throughput): match.build holds a GLOBAL flock on tools/.wibo.lock unless MWCC_TMP
# is set, because a shared TMPDIR lets two wibo compiles collide and write each other's
# object.  Without this the `--workers 8` pool above compiles at concurrency 1 AND blocks the
# running factory on the same lock - the index build would take hours and starve everything
# else that measures.  candidate_factory.py:64 sets it for the same reason.
import os  # noqa: E402
os.environ.setdefault("MWCC_TMP", str(ROOT / "build" / "scratch" / "cand" / "tmp"))


def _source(unit: str, root: Path | None = None,
            db: Path | None = None) -> Path | None:
    """The installed source file for a unit, from the census, not from a name guess.

    DEFECT #2263 (measured 2026-12-03): this looked only at `src/GF7E01/<name>.c`.  Every
    overlay body lives under `src/GF7E01/<module>/`, so the corpus never learned a single
    overlay word: it held 200 of the 5 170 indexable matched units, and the piece seeder
    answered "no compatible donor line" on exactly the open units whose only remaining
    lever is a cross-unit corpus donor.  `unit.c_path` is the census's own answer and is
    populated for all 6 532 matched units.

    `root`/`db` are injectable so a reproducer can use a fixture census and tree.
    """
    root = Path(root) if root is not None else ROOT
    db = Path(db) if db is not None else DB
    module, name = (unit.split(":", 1) if ":" in unit else ("main", unit))
    c_path = ""
    try:
        con = sqlite3.connect(str(db))
        try:
            row = con.execute("SELECT c_path FROM unit WHERE module=? AND name=?",
                              (module, name)).fetchone()
        finally:
            con.close()
        c_path = str(row[0] or "") if row else ""
    except sqlite3.Error:
        c_path = ""
    candidates: list[Path] = [Path(c_path)] if c_path else []
    candidates += [Path("src") / "GF7E01" / f"{name}{suffix}"
                   for suffix in (".c", ".cp")]
    if module != "main":
        candidates += [Path("src") / "GF7E01" / module / f"{name}{suffix}"
                       for suffix in (".c", ".cp")]
    for path in candidates:
        p = path if path.is_absolute() else root / path
        if p.is_file():
            return p
    return None


def index_one(unit: str) -> dict:
    import body_try_piece as BTP  # noqa: PLC0415
    src = _source(unit)
    if src is None:
        return {"unit": unit, "skipped": "no source"}
    try:
        try:
            rel = str(src.relative_to(ROOT))
        except ValueError:
            rel = str(src)
        return BTP.index(unit, rel)
    except Exception as exc:  # noqa: BLE001 - one bad unit is data
        return {"unit": unit, "error": f"{type(exc).__name__}: {exc}"[:200]}


def _stats() -> dict:
    con = sqlite3.connect(DB)
    try:
        rows, words, units = con.execute(
            "SELECT COUNT(*), COUNT(DISTINCT word), COUNT(DISTINCT unit) FROM body_piece"
        ).fetchone()
    except sqlite3.OperationalError:
        rows = words = units = 0
    finally:
        con.close()
    return {"rows": rows, "words": words, "units": units}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--limit", type=int, default=200,
                    help="how many matched units to index (0 = all)")
    ap.add_argument("--workers", type=int, default=8)
    ap.add_argument("--refresh", action="store_true",
                    help="re-index units already in the corpus")
    ap.add_argument("--stats", action="store_true")
    a = ap.parse_args(argv)
    if a.stats:
        print(_stats())
        return 0
    con = sqlite3.connect(DB)
    try:
        units = [r[0] for r in con.execute(
            "SELECT module || ':' || name FROM unit WHERE status='matched' "
            "AND text_size BETWEEN 40 AND 4000 ORDER BY text_size DESC")]
        if not a.refresh:
            try:
                done = {r[0] for r in con.execute("SELECT DISTINCT unit FROM body_piece")}
            except sqlite3.OperationalError:
                done = set()
            units = [u for u in units if u not in done]
    finally:
        con.close()
    if a.limit:
        units = units[:a.limit]
    print(f"indexing {len(units)} matched units with {a.workers} workers", flush=True)
    ok = err = skip = 0
    with ProcessPoolExecutor(max_workers=a.workers) as pool:
        for i, res in enumerate(pool.map(index_one, units), 1):
            if res.get("indexed"):
                ok += 1
            elif res.get("error"):
                err += 1
                print("ERR", res, flush=True)
            else:
                skip += 1
            if i % 50 == 0:
                print(f"  {i}/{len(units)} indexed={ok} errors={err} skipped={skip} "
                      f"corpus={_stats()}", flush=True)
    print(f"done indexed={ok} errors={err} skipped={skip} corpus={_stats()}", flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
