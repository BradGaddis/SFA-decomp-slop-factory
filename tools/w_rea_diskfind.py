#!/usr/bin/env python3
"""w_rea_diskfind: score candidate bodies that exist on disk but no database row points at.

Every wave has written bodies into its own scratch tree, and only the paths that wave chose to
record are in the project database.  A finished body that was never recorded (or whose row was
written before the body was finished) is free progress: the unit is open, the source exists.
This scans the scratch roots by filename against the open queue, then measures each hit through
the install chain.

    python3 tools/w_rea_diskfind.py --scan            # build the list
    python3 tools/w_rea_diskfind.py --score --jobs 3
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sqlite3
import sys
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PROJ = Path(os.environ.get("W_REA_DIR", "/var/tmp/w_rea"))
DB = PROJ / "w_rea.db"
ROOTS = ["/tmp/opencode", "/var/tmp"]
SKIP = ("/var/tmp/w_rea",)
SCHEMA = """
CREATE TABLE IF NOT EXISTS diskfind (
    unit TEXT, src TEXT, size INTEGER, mtime REAL, pct REAL, ok INTEGER, note TEXT,
    PRIMARY KEY (unit, src)
);
"""


def open_units() -> dict[str, str]:
    conn = sqlite3.connect(f"file:{ROOT / 'scratch'/'data'/'project.db'}?mode=ro", uri=True)
    out = {}
    matched = {(m, n) for m, n in
               conn.execute("SELECT module, name FROM unit WHERE status='matched'")}
    for module, unit in conn.execute("SELECT module, unit FROM queue"):
        if (module, unit) in matched:
            continue
        out[unit] = unit if module == "main" else f"{module}:{unit}"
    conn.close()
    return out


def scan() -> int:
    PROJ.mkdir(parents=True, exist_ok=True)
    units = open_units()
    known = set()
    db = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    try:
        known = {s for (s,) in db.execute("SELECT DISTINCT src FROM cand")}
    except sqlite3.Error:
        pass
    db.close()
    rows = []
    pattern = re.compile(r"^(.*?)(?:__|\.|_v\d+|$)")
    for root in ROOTS:
        for dirpath, dirnames, filenames in os.walk(root, topdown=True):
            if any(dirpath.startswith(s) for s in SKIP):
                dirnames[:] = []
                continue
            for fn in filenames:
                if not fn.endswith((".c", ".cp")):
                    continue
                stem = fn.rsplit(".", 1)[0]
                hit = None
                for cand in (stem, stem.split("__")[0], stem.split(".cur")[0],
                             re.sub(r"__(best|fixed|try\d*)$", "", stem)):
                    if cand in units:
                        hit = cand
                        break
                if hit is None:
                    # module-prefixed spellings: m4__fn_8_1AEA0
                    if "__" in stem:
                        head, _, tail = stem.partition("__")
                        if tail in units:
                            hit = tail
                if hit is None:
                    continue
                p = Path(dirpath) / fn
                if str(p) in known:
                    continue
                try:
                    st = p.stat()
                except OSError:
                    continue
                rows.append((units[hit], str(p), st.st_size, st.st_mtime))
    conn = sqlite3.connect(DB, timeout=60)
    conn.executescript(SCHEMA)
    conn.executemany(
        "INSERT OR IGNORE INTO diskfind(unit,src,size,mtime,pct,ok,note) VALUES (?,?,?,?,0,0,'')",
        rows)
    conn.commit()
    print(f"unrecorded candidate files: {len(rows)} over "
          f"{len({r[0] for r in rows})} open units")
    return 0


def score_one(job):
    unit, src, mode = job
    from w_rea_lean import score_one as lean  # noqa: PLC0415
    if mode == "fast":
        recipes = [("GC/1.3", ["-O4,p"]), ("GC/1.3.2", ["-O4,p"])]
    else:
        recipes = [(c, f) for c in ("GC/1.3", "GC/1.3.2", "GC/1.2.5n", "GC/2.6")
                   for f in (["-O4,p"], ["-O4,p", "-sdata", "0"],
                             ["-O4,p", "-sdata", "0", "-sdata2", "0"],
                             ["-O4,s", "-sdata", "0", "-sdata2", "0"])]
    best = (0.0, 0, "", "")
    import match as M  # noqa: PLC0415
    module, _, name = unit.partition(":")
    if not name:
        module, name = "main", unit
    if not M.unit_paths(module, name)["retail"].is_file():
        return (unit, src, "", "", 0.0, 0, "no-retail")
    for comp, flags in recipes:
        try:
            r = lean((unit, src, comp, flags))
        except Exception as exc:  # noqa: BLE001
            return (unit, src, "", "", 0.0, 0, f"error {str(exc)[:60]}")
        if r[5]:
            return (unit, src, r[2], " ".join(r[3]), 100.0, 1, "")
        if r[4] > best[0]:
            best = (r[4], 0, comp, r[3] + " | " + r[6])
    return (unit, src, best[2], best[3], best[0], 0, "")


def score(jobs_n: int, limit: int, per_unit: int, mode: str) -> int:
    conn = sqlite3.connect(DB, timeout=60)
    rows = conn.execute(
        """SELECT unit, src FROM (
               SELECT unit, src, mtime, size,
                      ROW_NUMBER() OVER (PARTITION BY unit ORDER BY mtime DESC) AS rn
               FROM diskfind WHERE ok=0 AND note='')
           WHERE rn <= ? AND size <= 60000 ORDER BY mtime DESC LIMIT ?""", (per_unit, limit)).fetchall()
    blocked = set()
    bl = PROJ / "backlog.json"
    if bl.is_file():
        blocked = {u.split(":")[-1] for u in json.loads(bl.read_text())}
    if blocked:
        before = len(rows)
        rows = [(u, s) for u, s in rows if u.split(":")[-1] not in blocked]
        print(f"dropped {before - len(rows)} files belonging to units already in the drain queue")
    print(f"scoring {len(rows)} files")
    hits = []
    t0 = time.time()
    with ProcessPoolExecutor(max_workers=jobs_n) as pool:
        for r in pool.map(score_one, [(u, s, mode) for u, s in rows], chunksize=2):
            conn.execute("UPDATE diskfind SET pct=?, ok=?, note=? WHERE unit=? AND src=?",
                         (r[4], r[5], r[6][:120] or "scored", r[0], r[1]))
            if r[5]:
                hits.append(r)
                print(f"EXACT {r[0]} {r[1]} {r[2]} [{r[3]}]")
            if r[4] >= 95:
                print(f"  near {r[0]} {r[4]:.2f}% {r[1]} [{r[2]} {r[3]}]")
    conn.commit()
    print(f"exact {len(hits)}/{len(rows)} in {time.time() - t0:.0f}s")
    all_hits = conn.execute(
        "SELECT unit, src, pct FROM diskfind WHERE ok=1 ORDER BY pct DESC").fetchall()
    conn.close()
    Path(PROJ / "diskfind_hits.json").write_text(json.dumps(
        [{"unit": u, "src": s, "compiler": "GC/1.3", "flags": ["-O4,p"]}
         for u, s, _p in all_hits], indent=1))
    print(f"cumulative exact units: {len(all_hits)}")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--scan", action="store_true")
    ap.add_argument("--score", action="store_true")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--limit", type=int, default=400)
    ap.add_argument("--per-unit", type=int, default=3)
    ap.add_argument("--mode", default="fast", choices=["fast", "full"])
    a = ap.parse_args(argv)
    if a.score:
        return score(a.jobs, a.limit, a.per_unit, a.mode)
    return scan()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
