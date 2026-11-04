#!/usr/bin/env python3
"""w_rea_reharvest: re-score every candidate body this project has already produced.

Five waves mined candidate sources and stopped when a body missed.  Almost none of those
verdicts were re-checked against the *install* bar: `prepare_candidate` applies the exceptions
retry, the registered post chain and the module's memory model, and `score()` reports `ok` only
when .text, relocations and every section agree.  A candidate recorded as "sections differ"
because it lacked extab matches once it is compiled as the install would compile it.

This walks every (unit, source) pair recorded in the project database, keeps the sources that
still exist on disk, and re-measures them through that bar.  Results go to an out-of-tree
database, never a ledger file.

    python3 tools/w_rea_reharvest.py --collect        # pair table -> W_REA db:cand
    python3 tools/w_rea_reharvest.py --score [--jobs 3] [--limit N]
    python3 tools/w_rea_reharvest.py --report
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PROJ = Path(os.environ.get("W_REA_DIR", "/var/tmp/w_rea"))
DB = PROJ / "w_rea.db"
PROJECT_DB = ROOT / "scratch" / "data" / "project.db"

sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

SCHEMA = """
CREATE TABLE IF NOT EXISTS cand (
    unit TEXT NOT NULL,          -- module:name
    src TEXT NOT NULL,
    best_pct REAL DEFAULT 0,
    origin TEXT,
    bytes INTEGER DEFAULT 0,
    PRIMARY KEY (unit, src)
);
CREATE TABLE IF NOT EXISTS rescore (
    ts REAL, unit TEXT, src TEXT, compiler TEXT, flags TEXT,
    pct REAL, ok INTEGER, sections TEXT, error TEXT
);
CREATE INDEX IF NOT EXISTS rescore_unit ON rescore(unit);
"""

# every table that records a candidate body, with the columns to read
SOURCES = [
    ("wide_score", "unit", "src", "pct"),
    ("lift_score", "unit", "src", "pct"),
    ("w_extab_score", "unit", "src", "pct"),
    ("poolfam_score", "unit", "src", "pct"),
    ("savereg_rescore", "unit", "src", "pct"),
    ("w_mainsmall_score", "unit", "src", "pct"),
    ("split_score", "unit", "src", "pct"),
    ("split_sweep", "unit", "src", "pct"),
    ("savereg_pop", "unit", "src", "pct"),
    ("wm5_measure", "unit", "src", "pct"),
    ("w_mbg2_score", "unit", "src", "pct"),
    ("w_ataddr_score", "unit", "src", "pct"),
    ("gh2_atlas", "unit", "src", "pct"),
    ("variant_home", "unit", "source", "pct"),
    ("optlattice", "unit", "source", "pct"),
    ("lift_prelude", "unit", "src", "pct"),
    ("shortpath", "unit", "src", "pct"),
    ("reloclass", "unit", "src", "pct"),
    ("w_pool_score", "unit", "src", "pct"),
    ("w_m89_measure", "unit", "src", "pct"),
    ("split_harvest", "unit", "src", "pct"),
    ("queue_audit_row", "unit", "src", "pct"),
    ("w_repair2_unit", "unit", "src", "pct"),
    ("split_exposed", "unit", "c_path", "pct"),
    ("m4sd_residual", "unit", "src", "pct"),
    ("relm_mode_ab", "unit", "src", "pct"),
]


def connect(path: Path, ro: bool) -> sqlite3.Connection:
    if ro:
        return sqlite3.connect(f"file:{path}?mode=ro", uri=True, timeout=30)
    return sqlite3.connect(path, timeout=30)


def unit_table(conn: sqlite3.Connection) -> dict[str, tuple[str, int]]:
    """bare name -> (module, bytes) for every queued unit, plus the matched set."""
    out = {}
    for module, name, nbytes in conn.execute("SELECT module, name, text_size FROM unit"):
        out[f"{module}:{name}"] = nbytes
    return out


def collect() -> int:
    PROJ.mkdir(parents=True, exist_ok=True)
    out = connect(DB, False)
    out.executescript(SCHEMA)
    src = connect(PROJECT_DB, True)
    sizes = unit_table(src)
    # bare unit names appear in older tables; resolve them against the queue first
    queue = {f"{m}:{u}": b for m, u, b in src.execute("SELECT module, unit, bytes FROM queue")}
    seen: dict[tuple[str, str], tuple[float, str, int]] = {}
    for table, unit_col, src_col, pct_col in SOURCES:
        try:
            rows = src.execute(
                f'SELECT "{unit_col}", "{src_col}", "{pct_col}" FROM "{table}"').fetchall()
        except sqlite3.Error:
            continue
        for unit, path, pct in rows:
            if not unit or not path:
                continue
            key = unit if ":" in unit else None
            if key is None:
                # resolve a bare name: prefer main, then any module that has it in the queue
                key = f"main:{unit}"
                if key not in queue:
                    hits = [k for k in queue if k.split(":", 1)[1] == unit]
                    if len(hits) == 1:
                        key = hits[0]
                    else:
                        missing = [k for k in sizes if k.split(":", 1)[1] == unit]
                        if len(missing) == 1:
                            key = missing[0]
                        else:
                            continue
            p = Path(path)
            if not p.is_file():
                continue
            try:
                pct = float(pct or 0)
            except (TypeError, ValueError):
                continue
            prev = seen.get((key, str(p)))
            if prev is None or pct > prev[0]:
                seen[(key, str(p))] = (pct, table, queue.get(key) or sizes.get(key) or 0)
    out.executemany(
        "INSERT OR REPLACE INTO cand(unit,src,best_pct,origin,bytes) VALUES (?,?,?,?,?)",
        [(k[0], k[1], v[0], v[1], v[2]) for k, v in seen.items()])
    out.commit()
    n = out.execute("SELECT COUNT(DISTINCT unit) FROM cand").fetchone()[0]
    print(f"cand: {len(seen)} pairs over {n} units")
    return 0


def _score_one(job: tuple[str, str]) -> tuple:
    unit, source = job
    import time
    try:
        from handlers.lanes import prepare_candidate  # noqa: PLC0415
        out = prepare_candidate(unit, source, None, None, "")
    except Exception as exc:  # noqa: BLE001 - a broken candidate is data, not a crash
        return (time.time(), unit, source, "", "", 0.0, 0, "", str(exc)[:300])
    if not out.get("built"):
        return (time.time(), unit, source, out.get("compiler", ""),
                json.dumps(out.get("flags") or []), 0.0, 0, "",
                (out.get("error") or "")[-300:])
    sc = out.get("score") or {}
    return (time.time(), unit, source, out.get("compiler", ""),
            json.dumps(out.get("flags") or []), float(sc.get("pct") or 0),
            1 if sc.get("ok") else 0,
            json.dumps(sc.get("sections") or sc.get("section_diff") or [])[:400], "")


def score(jobs_n: int, limit: int | None, min_pct: float) -> int:
    conn = connect(DB, False)
    conn.executescript(SCHEMA)
    conn.execute("CREATE TEMP TABLE q AS SELECT module, unit FROM queue") \
        if False else None
    ro = connect(PROJECT_DB, True)
    conn.execute("CREATE TEMP TABLE q AS SELECT * FROM (SELECT 1 AS x)")  # placeholder
    conn.execute("DROP TABLE q")
    qrows = ro.execute("SELECT module, unit FROM queue").fetchall()
    conn.execute("CREATE TEMP TABLE q(module TEXT, unit TEXT)")
    conn.executemany("INSERT INTO q VALUES (?,?)", qrows)
    ro.close()
    done = {(u, s) for u, s in conn.execute(
        "SELECT unit, src FROM rescore WHERE ok=1 OR error=''")}
    rows = conn.execute(
        """SELECT c.unit, c.src FROM cand c
           WHERE c.best_pct >= ?
             AND c.best_pct = (SELECT MAX(best_pct) FROM cand d WHERE d.unit = c.unit)
             AND c.unit IN (SELECT CASE WHEN module='main' THEN 'main:'||unit
                                        ELSE module||':'||unit END FROM q)
           ORDER BY c.bytes DESC, c.best_pct DESC""", (min_pct,)).fetchall()
    # skip what the install queue already holds: those units are not ours to submit
    pend = json.loads(__import__("subprocess").run(
        [sys.executable, str(ROOT / "tools" / "pending_units.py"), "--json"],
        capture_output=True, text=True, check=False).stdout or "{}")
    blocked = set(pend.get("backlog") or []) | set(pend.get("installed") or [])
    ro = connect(PROJECT_DB, True)
    blocked |= {f"{m}:{n}" for m, n in
                ro.execute("SELECT module, name FROM unit WHERE status='matched'")}
    ro.close()
    todo = [(u, s) for u, s in rows if u not in blocked and (u, s) not in done]
    if limit:
        todo = todo[:limit]
    print(f"scoring {len(todo)} candidates ({len(blocked)} units already queued)")
    hit = 0
    with ProcessPoolExecutor(max_workers=jobs_n) as pool:
        for i, r in enumerate(pool.map(_score_one, todo, chunksize=4)):
            conn.execute("INSERT INTO rescore VALUES (?,?,?,?,?,?,?,?,?)", r)
            if r[6]:
                hit += 1
                print(f"  EXACT {r[1]} {r[2]} {r[5]:.2f}%")
            if i % 200 == 0:
                conn.commit()
    conn.commit()
    print(f"exact: {hit}/{len(todo)}")
    return 0


def report() -> int:
    conn = connect(DB, True)
    print(conn.execute(
        """SELECT COUNT(*), SUM(CASE WHEN ok=1 THEN 1 ELSE 0 END) FROM rescore""").fetchone())
    print("== exact units, biggest first")
    rows = conn.execute("""SELECT r.unit, c.bytes, r.src, r.pct FROM rescore r
                           JOIN cand c ON c.unit=r.unit AND c.src=r.src
                           WHERE r.ok=1 ORDER BY c.bytes DESC""").fetchall()
    for r in rows:
        print(r)
    print("total bytes:", sum(r[1] for r in rows))
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--collect", action="store_true")
    ap.add_argument("--score", action="store_true")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--limit", type=int)
    ap.add_argument("--min-pct", type=float, default=80.0)
    a = ap.parse_args(argv)
    if a.report:
        return report()
    if a.score:
        return score(a.jobs, a.limit, a.min_pct)
    return collect()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
