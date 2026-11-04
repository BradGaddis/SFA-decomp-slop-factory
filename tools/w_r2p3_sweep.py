#!/usr/bin/env python3
"""Re-measure prior candidate sources across the compiler ladder and flag levers.

For every unit in `w_r2p3_unit` that already has a candidate source on disk, this compiles it
with the registered recipe first and then the ladder from the wave brief
(GC/2.6 -> GC/1.2.5n -> GC/1.3 -> GC/1.3.2), applying the cheap optimisation levers on the
best-scoring compiler only. Acceptance is exactly `unit_sections.py`'s contract: every section
equal, 100 % of .text words, relocations equal, and the same defined text symbols.

    python3 tools/w_r2p3_sweep.py --limit 40            # first 40 units, size-ascending
    python3 tools/w_r2p3_sweep.py --unit main:fn_801D87CC
    python3 tools/w_r2p3_sweep.py --min-pct 75 --jobs 3

Hits are copied to /var/tmp/w_r2p3/src/ and recorded in `w_r2p3_score`.
"""
from __future__ import annotations

import argparse
import json
import multiprocessing as mp
import os
import shutil
import sqlite3
import sys
import time
import traceback
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def _bt(conn):
    """A shared project database has several writers; a busy writer must wait, not fail."""
    conn.execute("PRAGMA busy_timeout=600000")
    return conn
DB = ROOT / "scratch" / "data" / "project.db"
CONF = ROOT / "config" / "GF7E01"
WORK = Path("/var/tmp/w_r2p3")
TMP = WORK / "tmp"
OUT = WORK / "src"

LADDER = ["GC/2.6", "GC/1.2.5n", "GC/1.3", "GC/1.3.2"]
LEVERS = [
    [],
    ["-opt", "nopropagation"],
    ["-opt", "nocse"],
    ["-opt", "nopropagation", "-opt", "nocse"],
]

SCHEMA = """
CREATE TABLE IF NOT EXISTS w_r2p3_score (
    unit TEXT, compiler TEXT, flags TEXT, pct REAL, sections_ok INTEGER,
    reloc_ok INTEGER, syms_ok INTEGER, accepted INTEGER, src TEXT, note TEXT, ts REAL,
    PRIMARY KEY (unit, compiler, flags)
)
"""


def _json(p: Path) -> dict:
    try:
        return json.loads(p.read_text())
    except (OSError, ValueError):
        return {}


def recipe(unit: str) -> tuple[str, list[str]]:
    module, _, stem = unit.partition(":")
    if not stem:
        module, stem = "main", unit
    mw = _json(CONF / "unit_mw.json").get(stem)
    fl = _json(CONF / "unit_flags.json").get(stem)
    flags = fl if isinstance(fl, list) and fl else ["-O4,p"]
    return (mw or "GC/2.6"), list(flags)


def attempt(job: tuple[str, str, str, list[str]]) -> dict:
    """Compile one (unit, source, compiler, flags) recipe and judge it."""
    unit, src, compiler, flags = job
    import sys as _sys
    _sys.path.insert(0, str(ROOT / "tools"))
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import match as M
    from unit_sections import compare, _defined_text
    from handlers.lanes import prepare_candidate

    res = {"unit": unit, "compiler": compiler, "flags": " ".join(flags),
           "pct": 0.0, "sections_ok": 0, "reloc_ok": 0, "syms_ok": 0,
           "accepted": 0, "note": "", "src": src}
    try:
        out = prepare_candidate(unit, src, compiler, flags, "")
    except Exception as exc:  # noqa: BLE001 - one bad candidate must not stop the sweep
        res["note"] = f"exception: {exc}"
        return res
    if not out.get("built"):
        res["note"] = ("compile: " + (out.get("error") or "")[-300:]).replace("\n", " ")
        return res
    module, _, stem = unit.partition(":")
    if not stem:
        module, stem = "main", unit
    retail = M.unit_paths(module, stem)["retail"]
    obj = Path(out["obj"])
    res["pct"] = round(float((out.get("score") or {}).get("pct") or 0.0), 2)
    res["reloc_ok"] = int(bool((out.get("score") or {}).get("reloc_equal")))
    try:
        diff = compare(module, stem, obj, retail)
    except Exception as exc:  # noqa: BLE001
        res["note"] = f"compare: {exc}"
        return res
    res["sections_ok"] = int(not diff)
    got = _defined_text(obj)
    want = _defined_text(retail)
    res["syms_ok"] = int(got == want)
    if diff:
        res["note"] = "; ".join(diff[:3])
    if not diff and got == want and res["pct"] >= 99.999:
        res["accepted"] = 1
    return res


def record(rows: list[dict]) -> None:
    conn = sqlite3.connect(DB, timeout=600)
    _bt(conn)
    conn.execute(SCHEMA)
    now = time.time()
    conn.executemany(
        "INSERT OR REPLACE INTO w_r2p3_score"
        "(unit,compiler,flags,pct,sections_ok,reloc_ok,syms_ok,accepted,src,note,ts)"
        " VALUES (?,?,?,?,?,?,?,?,?,?,?)",
        [(r["unit"], r["compiler"], r["flags"], r["pct"], r["sections_ok"],
          r["reloc_ok"], r["syms_ok"], r["accepted"], r["src"], r["note"], now)
         for r in rows])
    conn.commit()
    conn.close()


def best_known(unit: str) -> tuple[float, str | None]:
    conn = sqlite3.connect(DB, timeout=600)
    _bt(conn)
    try:
        row = conn.execute(
            "SELECT max(pct) FROM w_r2p3_score WHERE unit=?", (unit,)).fetchone()
    finally:
        conn.close()
    return (row[0] or 0.0) if row else 0.0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", nargs="*", default=[])
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--min-pct", type=float, default=0.0)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--only-missing-hit", action="store_true",
                    help="skip units already accepted in w_r2p3_score")
    ap.add_argument("--lever-only", action="store_true",
                    help="do not re-run the whole ladder, only the levers")
    a = ap.parse_args(argv)
    TMP.mkdir(parents=True, exist_ok=True)
    OUT.mkdir(parents=True, exist_ok=True)
    os.environ.setdefault("MWCC_TMP", str(WORK / "wibo"))
    os.environ.setdefault("TMPDIR", str(TMP))
    os.environ.setdefault("SFA_NO_RECORD", "1")

    conn = sqlite3.connect(DB, timeout=600)
    _bt(conn)
    conn.execute(SCHEMA)
    if a.unit:
        rows = [(u,) for u in a.unit]
    else:
        q = ("SELECT unit FROM w_r2p3_unit WHERE prior_src IS NOT NULL "
             "AND prior_pct >= ? ORDER BY ord")
        rows = list(conn.execute(q, (a.min_pct,)))
    done = {r[0] for r in conn.execute("SELECT unit FROM w_r2p3_score")}
    conn.close()

    todo = []
    for (unit,) in rows:
        if unit in done:
            continue
        src = conn_src(unit)
        if not src or not Path(src).is_file():
            continue
        todo.append((unit, src))
    if a.limit:
        todo = todo[:a.limit]
    print(f"sweep: {len(todo)} unit(s), jobs={a.jobs}", flush=True)

    stats = {"units": 0, "accepted": 0, "bytes": 0}
    hits: list[dict] = []
    with mp.Pool(a.jobs) as pool:
        for unit, src in todo:
            comp, flags = recipe(unit)
            jobs = [(unit, src, comp, flags)]
            if a.lever_only:
                jobs = [(unit, src, comp, flags + lev) for lev in LEVERS]
            results = [pool.apply(attempt, (j,)) for j in jobs]
            record(results)
            best = max(results, key=lambda r: (r["accepted"], r["pct"]))
            if not a.lever_only:
                # Second pass: the ladder, then the levers on the best compiler.
                ladder = [c for c in LADDER if c != comp]
                lat = [pool.apply(attempt, ((unit, src, c, flags),)) for c in ladder]
                record(lat)
                best = max(results + lat, key=lambda r: (r["accepted"], r["pct"]))
                lev = [pool.apply(attempt, ((unit, src, best["compiler"], flags + l),))
                       for l in LEVERS if l]
                record(lev)
                best = max([best] + lev, key=lambda r: (r["accepted"], r["pct"]))
            stats["units"] += 1
            if best["accepted"]:
                dest = save(unit, src)
                stats["accepted"] += 1
                s = sqlite3.connect(DB, timeout=600)
                _bt(s)
                b = s.execute("SELECT bytes FROM w_r2p3_unit WHERE unit=?",
                              (unit,)).fetchone()
                s.close()
                stats["bytes"] += (b[0] if b else 0)
                hits.append({"unit": unit, "src": str(dest),
                             "compiler": best["compiler"], "flags": best["flags"],
                             "bytes": b[0] if b else 0})
                print(f"HIT {unit} {best['compiler']} {best['flags']} "
                      f"({b[0] if b else 0} B)", flush=True)
            else:
                print(f"--- {unit} {best['pct']:.2f}% {best['compiler']} "
                      f"{best['flags']} :: {best['note'][:110]}", flush=True)
    Path(WORK / "hits.json").write_text(json.dumps(hits, indent=1))
    print(f"done: {stats['units']} attempted, {stats['accepted']} accepted, "
          f"{stats['bytes']} B", flush=True)
    return 0


_SRC_CACHE: dict[str, str] = {}


def conn_src(unit: str) -> str | None:
    if not _SRC_CACHE:
        c = sqlite3.connect(DB, timeout=600)
        _bt(c)
        for u, s in c.execute("SELECT unit, prior_src FROM w_r2p3_unit"):
            _SRC_CACHE[u] = s
        c.close()
    return _SRC_CACHE.get(unit)


def save(unit: str, src: str) -> Path:
    module, _, stem = unit.partition(":")
    if not stem:
        module, stem = "main", unit
    ext = Path(src).suffix or ".c"
    dest = OUT / f"{module}__{stem}{ext}"
    shutil.copyfile(src, dest)
    return dest


if __name__ == "__main__":
    if not Path.cwd().samefile(ROOT):
        os.chdir(ROOT)
    sys.exit(main(sys.argv[1:]))
