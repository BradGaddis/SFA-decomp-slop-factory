#!/usr/bin/env python3
"""Lift every unit in the slice with m2c once, score it, and store the distance.

The point is a single measured map: which units are already close (their lifted body only needs
a spelling fix) and which are far. Lifting is cacheable, so a unit already lifted and scored is
skipped on the next run.

    python3 tools/w_r2p3_lift_all.py --jobs 3
    python3 tools/w_r2p3_lift_all.py --top 30
"""
from __future__ import annotations

import argparse
import multiprocessing as mp
import os
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def _bt(conn):
    """A shared project database has several writers; a busy writer must wait, not fail."""
    conn.execute("PRAGMA busy_timeout=600000")
    return conn
DB = ROOT / "scratch" / "data" / "project.db"
LIFT = Path("/var/tmp/w_r2p3/lift")

SCHEMA = """
CREATE TABLE IF NOT EXISTS w_r2p3_lift (
    unit TEXT PRIMARY KEY, src TEXT, compiler TEXT, flags TEXT, pct REAL,
    size INTEGER, retail_size INTEGER, sections TEXT, note TEXT, ts REAL
)
"""


def work(unit: str) -> dict:
    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_r2p3/wibo")
    os.environ.setdefault("TMPDIR", "/var/tmp/w_r2p3/tmp")
    os.environ["SFA_NO_RECORD"] = "1"
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import match as M
    from handlers.lanes import prepare_candidate

    module, _, stem = unit.partition(":")
    if not stem:
        module, stem = "main", unit
    LIFT.mkdir(parents=True, exist_ok=True)
    src = LIFT / f"{module}__{stem}.c"
    res = {"unit": unit, "src": str(src), "pct": 0.0, "compiler": "", "flags": "",
           "size": 0, "retail_size": 0, "sections": "", "note": ""}
    try:
        if not src.exists():
            p = M.lift(module, stem, src)
            if not p.exists():
                res["note"] = "m2c failed"
                return res
    except SystemExit:
        res["note"] = "m2c exit"
        return res
    except Exception as exc:  # noqa: BLE001
        res["note"] = f"lift: {exc}"
        return res
    best = None
    for comp in ("GC/2.6", "GC/1.3"):
        out = prepare_candidate(unit, str(src), comp, ["-O4,p"], "")
        if not out.get("built"):
            res["note"] = ("compile: " + (out.get("error") or "")[-200:]).replace("\n", " ")
            continue
        sc = out.get("score") or {}
        tex = M.section_bytes(Path(out["obj"])).get(".text", b"")
        row = {"pct": sc.get("pct") or 0.0, "compiler": comp,
               "size": len(tex), "sections": json_sections(sc)}
        if best is None or row["pct"] > best["pct"]:
            best = row
    if best:
        res.update(best)
    res["retail_size"] = len(M.section_bytes(M.unit_paths(module, stem)["retail"]).get(".text", b""))
    return res


def json_sections(sc: dict) -> str:
    return " ".join(f"{k}={v}" for k, v in (sc.get("sections") or {}).items() if v != "ok")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--top", type=int, default=0)
    ap.add_argument("--min", type=float, default=-1.0, help="only units below this pct")
    ap.add_argument("--redo", action="store_true")
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB, timeout=600)
    _bt(conn)
    conn.execute(SCHEMA)
    done = {r[0] for r in conn.execute("SELECT unit FROM w_r2p3_lift")}
    units = [r[0] for r in conn.execute("SELECT unit FROM w_r2p3_unit ORDER BY ord")]
    if not a.redo:
        units = [u for u in units if u not in done]
    print(f"lifting {len(units)} unit(s)", flush=True)
    now = time.time()
    out = []
    if a.jobs > 1:
        with mp.Pool(a.jobs) as pool:
            for i, r in enumerate(pool.imap_unordered(work, units), 1):
                out.append(r)
                if i % 25 == 0:
                    print(f"  {i}/{len(units)}", flush=True)
    else:
        for i, u in enumerate(units, 1):
            out.append(work(u))
            if i % 25 == 0:
                print(f"  {i}/{len(units)}", flush=True)
    conn.executemany(
        "INSERT OR REPLACE INTO w_r2p3_lift VALUES (?,?,?,?,?,?,?,?,?,?)",
        [(r["unit"], r["src"], r["compiler"], r["flags"], r["pct"], r["size"],
          r["retail_size"], r["sections"], r["note"], time.time()) for r in out])
    event = "INSERT OR REPLACE INTO w_r2p3_lift VALUES (?,?,?,?,?,?,?,?,?,?)"
    conn.commit()
    conn.close()
    print(f"lifted {len(out)} in {time.time() - now:.0f}s")
    if a.top:
        c = sqlite3.connect(DB, timeout=600)
        _bt(c)
        for r in c.execute(
                "SELECT l.unit, l.pct, l.size, l.retail_size, u.bytes, l.sections "
                "FROM w_r2p3_lift l JOIN w_r2p3_unit u ON u.unit=l.unit "
                "WHERE l.pct >= ? ORDER BY l.pct DESC LIMIT ?", (a.min, a.top)):
            print(r)
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))
