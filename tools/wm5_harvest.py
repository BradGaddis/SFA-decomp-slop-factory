#!/usr/bin/env python3
"""w_main5 harvest: score every reconstruction candidate on the box against its unit.

Input is a list of (module, unit, src) triples. The candidate corpus is large and mostly
stale, so the tool measures a candidate once per (compiler, flagset) and the *dedup key* is
the candidate's content hash: ten waves' copies of one body cost one compile.

    python3 tools/wm5_harvest.py --from-index /var/tmp/w_extab3/index.db --limit 0
    python3 tools/wm5_harvest.py --from-lift --module main
    python3 tools/wm5_harvest.py --triples /var/tmp/w_main5/triples.json --jobs 12

Exact results are written to `--manifest` in the integrate.py shape. Everything is also
recorded in `wm5_measure`, so a later pass can rank near misses without recompiling.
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

LIFT = ROOT / "build" / "scratch" / "lift"


def from_index(idx: str, module: str | None) -> list[tuple[str, str, str]]:
    """(module, unit, path) for every indexed candidate of every queued unit."""
    con = sqlite3.connect(idx)
    con.execute("drop table if exists ku")
    con.execute("create table ku (key text, module text, unit text)")
    q = sqlite3.connect(L.DB).execute("select module, unit from queue").fetchall()
    if module:
        q = [r for r in q if r[0] == module]
    con.executemany("insert into ku values (?,?,?)", [(u, m, u) for m, u in q])
    con.commit()
    rows = con.execute(
        "select distinct ku.module, ku.unit, cand.path from ku join cand on cand.key=ku.key"
    ).fetchall()
    con.close()
    return rows


def from_lift(module: str | None) -> list[tuple[str, str, str]]:
    con = sqlite3.connect(L.DB)
    q = con.execute("select module, unit from queue").fetchall()
    out = []
    for m, u in q:
        if module and m != module:
            continue
        p = LIFT / f"{m}__{u}.c"
        if p.is_file():
            out.append((m, u, str(p)))
    con.close()
    return out


def from_src(module: str | None) -> list[tuple[str, str, str]]:
    con = sqlite3.connect(L.DB)
    q = con.execute("select module, unit from queue").fetchall()
    out = []
    for m, u in q:
        if module and m != module:
            continue
        base = ROOT / "src" / "GF7E01" if m == "main" else ROOT / "src" / "GF7E01" / m
        p = base / f"{u}.c"
        if p.is_file():
            out.append((m, u, str(p)))
    con.close()
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--from-index")
    ap.add_argument("--from-lift", action="store_true")
    ap.add_argument("--from-src", action="store_true")
    ap.add_argument("--triples")
    ap.add_argument("--module")
    ap.add_argument("--jobs", type=int, default=10)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--manifest", default="/var/tmp/w_main5/harvest.json")
    ap.add_argument("--skip-measured", action="store_true", default=True)
    ap.add_argument("--tag", default="harvest")
    ap.add_argument("--db", default="", help="sqlite file for measurements (default: project.db)")
    ap.add_argument("--force", action="store_true", help="re-measure bodies already measured")
    args = ap.parse_args(argv)

    triples: list[tuple[str, str, str]] = []
    if args.from_index:
        triples += from_index(args.from_index, args.module)
    if args.from_lift:
        triples += from_lift(args.module)
    if args.from_src:
        triples += from_src(args.module)
    if args.triples:
        triples += [tuple(x) for x in json.loads(Path(args.triples).read_text())]

    if args.db:
        import sqlite3 as _s
        conn = _s.connect(args.db)
        conn.executescript(L.SCHEMA)
    else:
        conn = L.connect()
    seen = set() if args.force else set(conn.execute("select module, unit, sha from wm5_measure").fetchall())
    done = set() if args.force else set(conn.execute("select module, unit from wm5_ledger").fetchall())
    todo = []
    dup = set()
    for m, u, p in triples:
        if (m, u) in done:
            continue
        try:
            raw = Path(p).read_bytes()
        except OSError:
            continue
        sha = L.sha_of(raw)
        if (m, u, sha) in seen:
            continue
        k = (m, u, sha)
        if k in dup:
            continue
        dup.add(k)
        todo.append((m, u, p, sha))
    if args.limit:
        todo = todo[: args.limit]
    print(f"{len(triples)} triples, {len(todo)} to measure", flush=True)

    os.environ.setdefault("MWCC_TMP", str(L.WORK / "tmp"))
    exact = []
    t0 = time.time()
    rows = []
    with ThreadPoolExecutor(max_workers=args.jobs) as ex:
        futs = {ex.submit(L.measure, m, u, Path(p), L.WORK): (m, u, p, sha)
                for m, u, p, sha in todo}
        n = 0
        for f in as_completed(futs):
            m, u, p, sha = futs[f]
            try:
                r = f.result()
            except Exception as exc:  # noqa: BLE001 - one bad candidate must not stop the sweep
                r = {"ok": False, "pct": 0.0, "why": f"exception: {exc}"}
            rows.append((m, u, sha, p, r))
            n += 1
            if r.get("ok"):
                exact.append({"module": m, "unit": u, "src": p, "pct": r.get("pct")})
                print(f"EXACT {m}:{u} {p}", flush=True)
            if n % 100 == 0:
                print(f"  {n}/{len(todo)} {time.time()-t0:.0f}s exact={len(exact)}", flush=True)
    for m, u, sha, p, r in rows:
        L.record(conn, m, u, sha, p, r)
    conn.commit()
    Path(args.manifest).parent.mkdir(parents=True, exist_ok=True)
    Path(args.manifest).write_text(json.dumps(exact, indent=1) + "\n")
    print(f"done {len(rows)} measured, {len(exact)} exact, {time.time()-t0:.0f}s")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
