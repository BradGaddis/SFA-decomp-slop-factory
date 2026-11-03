#!/usr/bin/env python3
"""w_main5 bulk pass: score every distinct candidate body for a unit, cheap first.

The candidate corpus on this box is 34k distinct bodies over the 2,261 queued `main` units,
which is far more than the 3.6k the old index knew about. Measuring all of it with the full
20-compiler x 8-flagset grid is ~5.5M compiles; measuring it once with the compiler that has
actually closed this region (GC/1.2.5n) is 34k compiles, ~1 minute.

So: one probe compile per body, and the grid only for bodies the probe says are close (>=50 %
or an exact `.text` size). Everything is recorded, and results are committed per body so a
killed run keeps what it found.

    python3 tools/wm5_bulk.py --index /var/tmp/w_main5/idx2.db --module main --jobs 10
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import sys
import time
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import wm5_lib as L  # noqa: E402

PROBE = "GC/1.2.5n"
GRID = ["GC/1.2.5n", "GC/1.3", "GC/2.6", "GC/1.0", "GC/3.0a3", "GC/2.0"]


def probe(module: str, unit: str, src: Path) -> dict:
    """One compile at the probe recipe; returns a score dict."""
    retail = M.unit_paths(module, unit)["retail"]
    if not retail.is_file():
        return {"ok": False, "pct": 0.0, "why": "no retail"}
    work = L.WORK / "probe"
    work.mkdir(parents=True, exist_ok=True)
    sha = L.sha_of(src.read_bytes())
    obj = work / f"{unit}__{sha}.o"
    ok, log, used = M.build_like_install(src, obj, PROBE,
                                        M.with_module_flags(module, []), retail)
    if not ok:
        return {"ok": False, "pct": 0.0, "compiler": PROBE, "flags": [],
                "reloc_equal": False, "why": "compile"}
    r = M.score(module, unit, obj, retail)
    r["compiler"] = PROBE
    r["flags"] = []
    r["cand_size"] = len(M.section_bytes(obj).get(".text", b""))
    return r


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--index", default="/var/tmp/w_main5/idx2.db")
    ap.add_argument("--module", default="main")
    ap.add_argument("--db", default="/var/tmp/w_main5/bulk.db")
    ap.add_argument("--jobs", type=int, default=10)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--threshold", type=float, default=60.0)
    ap.add_argument("--manifest", default="/var/tmp/w_main5/bulk.json")
    ap.add_argument("--prefer", nargs="*", default=[],
                    help="directory prefixes whose bodies are measured first")
    a = ap.parse_args(argv)

    idx = sqlite3.connect(a.index)
    con = sqlite3.connect(L.DB)
    q = [u for m, u in con.execute("select module, unit from queue where module=?", (a.module,))]
    con.close()
    idx.execute("drop table if exists ku")
    idx.execute("create table ku(key text, module text, unit text)")
    idx.executemany("insert into ku values (?,?,?)", [(u, a.module, u) for u in q])
    idx.commit()
    rows = idx.execute(
        "select distinct ku.unit, cand.path, cand.sha from ku join cand on cand.key=ku.key"
    ).fetchall()
    out = sqlite3.connect(a.db)
    out.executescript(L.SCHEMA)
    done = set(out.execute("select unit, sha from wm5_measure").fetchall())
    todo, seen = [], set()
    for r in rows:
        k = (r[0], r[2])
        if k in done or k in seen:
            continue
        seen.add(k)
        todo.append(r)
    if a.prefer:
        def rank(r):
            return 0 if r[1].startswith(tuple(a.prefer)) else 1
        todo.sort(key=rank)
    if a.limit:
        todo = todo[: a.limit]
    print(f"{len(rows)} pairs, {len(todo)} to probe", flush=True)
    os.environ.setdefault("MWCC_TMP", str(L.WORK / "tmpb"))

    exact = []
    t0 = time.time()
    n = 0
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        futs = {ex.submit(probe, a.module, u, Path(p)): (u, p, s) for u, p, s in todo}
        for f in as_completed(futs):
            u, p, sha = futs[f]
            try:
                r = f.result()
            except Exception as exc:  # noqa: BLE001
                r = {"ok": False, "pct": 0.0, "why": f"exc {exc}"}
            if not r.get("ok") and r.get("pct", 0.0) >= a.threshold:
                try:
                    r2 = L.measure(a.module, u, Path(p), compilers=GRID, flagsets=L.FLAGSETS[:4])
                    if r2.get("pct", 0.0) > r.get("pct", 0.0):
                        r = r2
                except Exception:  # noqa: BLE001
                    pass
            L.record(out, a.module, u, sha, p, r)
            out.commit()
            n += 1
            if r.get("ok"):
                exact.append({"module": a.module, "unit": u, "src": p,
                              "compiler": r.get("compiler"), "flags": r.get("flags")})
                print(f"EXACT {u} {p} {r.get('compiler')} {r.get('flags')}", flush=True)
            if n % 100 == 0:
                print(f"  {n}/{len(todo)} {time.time()-t0:.0f}s exact={len(exact)}", flush=True)
    Path(a.manifest).write_text(json.dumps(exact, indent=1) + "\n")
    print(f"done {n} probed, {len(exact)} exact, {time.time()-t0:.0f}s")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
