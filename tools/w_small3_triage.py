#!/usr/bin/env python3
"""Rank the wave's near misses by how much is actually left, not by a percentage.

`M.score`'s `pct` is matched words over *retail* words, so a body that is one instruction
longer scores lower than a body that is one instruction shorter, and a 40 % unit and an
80 % unit can both be "a few words". The number that decides the next edit is the residual
itself: how many words differ, whether the size even agrees, and which instructions they
are. This re-measures every unit's best stored candidate once, writes the full residual
list into `w_small3_residual`, and prints the units grouped by residual class so a wave
can spend its hand-authoring on the ones a shape change can actually close.

    python3 tools/w_small3_triage.py --jobs 12
    python3 tools/w_small3_triage.py --class shape        # size agrees, <= 8 words differ
    python3 tools/w_small3_triage.py --show main:fn_801CD4F8
"""
from __future__ import annotations

import argparse
import os
import sqlite3
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
os.environ.setdefault("SFA_NO_CAND", "1")
os.environ.setdefault("SFA_NO_RECORD", "1")

import insn_diff  # noqa: E402
import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"


def schema(c: sqlite3.Connection) -> None:
    c.execute("""CREATE TABLE IF NOT EXISTS w_small3_residual (
        unit TEXT PRIMARY KEY, bytes INTEGER, pct REAL, cand_bytes INTEGER,
        retail_bytes INTEGER, diff_words INTEGER, cls TEXT, compiler TEXT, flags TEXT,
        rows TEXT, ts REAL)""")


def measure(job: dict) -> dict:
    unit, src, comp, flags = job["unit"], job["src"], job["compiler"], job["flags"]
    module, _, stem = unit.rpartition(":")
    retail = Path(M.unit_paths(module, stem)["retail"])
    obj = Path(job["tmp"]) / f"{module}__{stem}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    out = {"unit": unit, "bytes": job["bytes"], "pct": 0.0, "cand_bytes": 0,
           "retail_bytes": 0, "diff_words": 10 ** 6, "cls": "nocompile",
           "compiler": comp, "flags": flags, "rows": ""}
    ok, log, used = M.build_like_install(Path(src), obj, comp, flags.split(), retail)
    if not ok:
        out["rows"] = " ".join(log.split())[-200:]
        return out
    from handlers.lanes import _apply_post  # noqa: PLC0415
    _apply_post(obj, retail, stem, module)
    d = insn_diff.diff(obj, retail, 40)
    pct = d["text_pct"]
    size_ok = d["candidate_bytes"] == d["retail_bytes"]
    n = d["difference_count"]
    if size_ok and n == 0:
        cls = "exact"
    elif size_ok and n <= 8:
        cls = "shape"
    elif size_ok:
        cls = "body"
    else:
        cls = "size"
    out.update({"pct": pct, "cand_bytes": d["candidate_bytes"],
                "retail_bytes": d["retail_bytes"], "diff_words": n, "cls": cls,
                "rows": " | ".join(f"{r['offset']}:{r['retail']}!={r['candidate']}"
                                   for r in d["first_differences"])[:2000]})
    return out


def best_candidates(c: sqlite3.Connection) -> list[dict]:
    rows = c.execute("""
        SELECT c.unit, c.path, c.compiler, c.flags, s.bytes
        FROM w_small3_cand c JOIN w_small3_set s ON s.unit=c.unit
        WHERE c.pct = (SELECT MAX(x.pct) FROM w_small3_cand x WHERE x.unit=c.unit)""").fetchall()
    return [{"unit": u, "src": p, "compiler": co, "flags": f, "bytes": b}
            for u, p, co, f, b in rows if p and Path(p).is_file()]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", nargs="*")
    ap.add_argument("--jobs", type=int, default=10)
    ap.add_argument("--class", dest="cls", default=None)
    ap.add_argument("--show", default=None)
    a = ap.parse_args(argv)
    import time  # noqa: PLC0415
    c = sqlite3.connect(DB, timeout=120)
    schema(c)
    if a.show:
        row = c.execute("SELECT * FROM w_small3_residual WHERE unit=?", (a.show,)).fetchone()
        if not row:
            print(f"{a.show}: not measured yet")
            return 1
        print(f"{row[0]}  {row[2]:.2f}%  {row[3]}/{row[4]} B  {row[5]} word(s)  [{row[6]}]"
              f"  {row[7]} {row[8]}")
        for part in row[9].split(" | "):
            print("   ", part)
        return 0
    jobs = best_candidates(c)
    if a.units:
        want = set(a.units)
        jobs = [j for j in jobs if j["unit"] in want]
    tmp = ROOT / "scratch" / "work" / "w_small3" / "triage"
    tmp.mkdir(parents=True, exist_ok=True)
    for j in jobs:
        j["tmp"] = str(tmp / f"p{os.getpid()}")
    print(f"measuring {len(jobs)} candidate(s)")
    results = []
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for r in pool.map(measure, jobs, chunksize=1):
            results.append(r)
    now = time.time()
    c.executemany("INSERT OR REPLACE INTO w_small3_residual VALUES(?,?,?,?,?,?,?,?,?,?,?)",
                  [(r["unit"], r["bytes"], r["pct"], r["cand_bytes"], r["retail_bytes"],
                    r["diff_words"], r["cls"], r["compiler"], r["flags"], r["rows"], now)
                   for r in results])
    c.commit()
    from collections import Counter
    print("classes:", dict(Counter(r["cls"] for r in results)))
    sel = [r for r in results if not a.cls or r["cls"] == a.cls]
    for r in sorted(sel, key=lambda r: (r["diff_words"], -r["pct"]))[:60]:
        print(f"  {r['cls']:9s} {r['unit']:34s} {r['pct']:6.2f}%  "
              f"{r['cand_bytes']:4d}/{r['retail_bytes']:4d}  {r['diff_words']:3d}w  "
              f"{r['compiler']} {r['flags']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
