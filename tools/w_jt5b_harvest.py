#!/usr/bin/env python3
"""w_jt5b: re-measure recorded candidates *with the compiler and flags the row recorded*.

Why this exists. Several waves stored `pct` rows in the project database and never installed the
units. tools/flag_rescan.py re-measures those rows, but it deliberately ignores the recorded
compiler and asks prepare_candidate for the *registered* recipe; for a unit whose registered
compiler is the default (GC/1.3 or a stale hint) that compiles the body under a toolchain it was
never measured with, so a 100 % row reads as a failure. Measured: main:auto_fn_80123D10_text is
registered as GC/3.0a3, scores 100 % under GC/2.6, and flag_rescan therefore misses it.

This tool takes the recorded (compiler, flags) pair, re-measures through
handlers.lanes.prepare_candidate - the installer's own preflight, including the post chain that
retargets private jump tables/pool constants - and writes a manifest of the rows that still hold
at pct == 100 with equal relocations and no non-ok section.

    python3 tools/w_jt5b_harvest.py --family /var/tmp/w_jt5b/family.json \
        --out /var/tmp/w_jt5b/manifest.json [--min-pct 90] [--jobs 4]
    python3 tools/w_jt5b_harvest.py --all      # every unmatched unit, not just the family
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path("/var/home/brad/Projects/starfox-decomp-v5")
DB = ROOT / "scratch" / "data" / "project.db"

# A couple of cheap extra probes per source, because a row's flags are often the only thing
# standing between a body and 100 % and `-opt noloop` was not a default when most rows were made.
EXTRA_FLAGS = [
    ["-O4,p", "-opt", "noloop"],
    ["-O4,p"],
]


def tables(conn) -> list[str]:
    out = []
    for (name,) in conn.execute("select name from sqlite_master where type='table'"):
        cols = {r[1] for r in conn.execute(f"pragma table_info({name})")}
        if {"module", "unit", "src", "pct"} <= cols:
            out.append(name)
    return out


def rows_for(conn, tab: str) -> list[tuple]:
    cols = {r[1] for r in conn.execute(f"pragma table_info({tab})")}
    comp = "compiler" if "compiler" in cols else "NULL"
    flags = "flags" if "flags" in cols else "NULL"
    return conn.execute(
        f"select module, unit, src, pct, {comp}, {flags} from {tab}").fetchall()


def pending_units() -> set[tuple[str, str]]:
    """Units already sitting in the submit queue - re-submitting them is noise, not delivery."""
    out = set()
    for f in (ROOT / "build" / "scratch" / "queue" / "pending").glob("*.json"):
        try:
            m = json.loads(f.read_text())
        except (OSError, json.JSONDecodeError):
            continue
        if not isinstance(m, list):
            continue
        for e in m:
            u = e.get("unit")
            if u:
                out.add((str(e.get("module") or ""), str(u).split(":")[-1]))
    return out


def collect(min_pct: float, only: set[tuple[str, str]] | None, max_src: int,
            skip_pending: bool = True) -> list[dict]:
    conn = sqlite3.connect(DB, timeout=60)
    queued = pending_units() if skip_pending else set()
    unmatched = {(m, n) for m, n in conn.execute(
        "select module, name from unit where status != 'matched'")}
    best: dict[tuple[str, str], list[dict]] = {}
    for tab in tables(conn):
        try:
            rows = rows_for(conn, tab)
        except sqlite3.Error:
            continue
        for module, unit, src, pct, comp, flags in rows:
            if not src or pct is None or float(pct) < min_pct:
                continue
            module = module or "main"
            stem = str(unit).split(":")[-1]
            if (module, stem) not in unmatched:
                continue
            if only is not None and (module, stem) not in only:
                continue
            if (module, stem) in queued:
                continue
            if not Path(src).is_file():
                continue
            try:
                fl = json.loads(flags) if flags else None
            except (TypeError, ValueError):
                fl = None
            best.setdefault((module, stem), []).append(
                {"src": src, "pct": float(pct), "compiler": comp or None,
                 "flags": fl if isinstance(fl, list) else None})
    conn.close()
    work = []
    for (module, stem), cands in sorted(best.items()):
        cands.sort(key=lambda c: -c["pct"])
        seen = []
        for c in cands:
            if c["src"] in seen:
                continue
            seen.append(c["src"])
            if len(seen) > max_src:
                break
        work.append({"module": module, "unit": stem, "cands": cands[:max_src]})
    return work


def measure(job: dict) -> dict | None:
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    module, stem = job["module"], job["unit"]
    for cand in job["cands"]:
        tries = []
        if cand["compiler"]:
            tries.append((cand["compiler"], cand["flags"]))
        for fl in EXTRA_FLAGS:
            tries.append((cand["compiler"], fl))
        for comp, fl in tries:
            try:
                out = prepare_candidate(f"{module}:{stem}", cand["src"], comp, fl, "")
            except Exception:  # noqa: BLE001
                continue
            if not out.get("built"):
                continue
            score = out.get("score") or {}
            if not (score.get("ok") and score.get("reloc_equal")):
                continue
            if any(v != "ok" for v in (score.get("sections") or {}).values()):
                continue
            return {"module": module, "unit": f"{module}:{stem}",
                    "src": cand["src"], "compiler": out.get("compiler"),
                    "flags": [f for f in (out.get("flags") or [])],
                    "pct": score.get("pct")}
    return None


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--family", default="")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--out", default="/var/tmp/w_jt5b/manifest.json")
    ap.add_argument("--min-pct", type=float, default=90.0)
    ap.add_argument("--max-src", type=int, default=3)
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--include-pending", action="store_true")
    a = ap.parse_args(argv)
    only = None
    if a.family and not a.all:
        fam = json.loads(Path(a.family).read_text())
        only = {(r["module"], r["unit"]) for r in fam}
    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_jt5b/tmp")
    work = collect(a.min_pct, only, a.max_src, not a.include_pending)
    print(f"w_jt5b_harvest: {len(work)} unmatched units with a recorded >= {a.min_pct:g}% row")
    hits = []
    done = 0
    with ProcessPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for got in pool.map(measure, work, chunksize=1):
            done += 1
            if got:
                hits.append(got)
                print(f"  HIT {got['unit']:28s} {got['compiler']:10s} "
                      f"{' '.join(got['flags'])[:46]:46s} {got['pct']}", flush=True)
            if done % 25 == 0:
                print(f"  {done}/{len(work)}, {len(hits)} exact", flush=True)
    Path(a.out).write_text(json.dumps(hits, indent=1) + "\n")
    print(f"w_jt5b_harvest: {len(hits)} exact -> {a.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
