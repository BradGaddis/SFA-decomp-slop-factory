#!/usr/bin/env python3
"""Triage every open unit whose `.text` is 513..1024 bytes: best stored body, scored install-shaped.

The 257..512 and <=256 bands already proved that a clustering pipeline over residual
signatures is a waste in this project: 89,520 builds and 6,720 recipe cells produced zero
exact bodies, because those bands are un-reconstructed functions, not variations of one
defect. This tool therefore does the cheap thing first and only the cheap thing:

    select    every unit the database still calls open with 513 <= text_size <= 1024,
              intersected with `unit.status` (snapshots are stale; the unit table is not)
    collect   up to --cand-per-unit distinct stored bodies from `w_cand_src` (best pct
              first) plus `lift_score_best.best_src`, materialised into a project-local
              directory so a `/var/tmp` clean cannot lose the body again
    score     each body through `prepare_candidate` - the installer's own path: unit
              suffix, module memory model, `-Cpp_exceptions` retry, post chain
    record    one row per unit in `w_bulk_1k_unit`, and print the distribution

    python3 tools/w_bulk_1k_triage.py --jobs 12
    python3 tools/w_bulk_1k_triage.py --dist        # reprint, no compile

The output is the band's decision: how many units are near misses a human can finish and how
many are reconstructions that need authoring from the object.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import shutil
import sqlite3
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work" / "w_bulk_1k"
SRC = WORK / "src"
WAVE = "w_bulk_1k"
LO, HI = 513, 1024

SCHEMA = """
create table if not exists w_bulk_1k_unit (
  module text, unit text, text_size int, status text,
  n_cand int default 0, best_pct real default 0, best_ok int default 0,
  best_reloc int default 0, best_extra text default '', best_diff int default -1,
  best_src text default '', best_compiler text default '', best_flags text default '',
  origin text default '', first_diff int default -1, note text default '',
  ts real default 0,
  primary key (module, unit)
);
"""


def sha1(text: str) -> str:
    return hashlib.sha1(text.encode("utf-8", "replace")).hexdigest()


def open_units(con: sqlite3.Connection) -> list[tuple[str, str, int, str]]:
    return con.execute(
        "select module, name, text_size, status from unit "
        "where text_size between ? and ? and status != 'matched' order by text_size",
        (LO, HI)).fetchall()


def materialise(module: str, unit: str, idx: int, text: str, suffix: str) -> Path:
    SRC.mkdir(parents=True, exist_ok=True)
    p = SRC / f"{module}__{unit}__{idx}{suffix or '.c'}"
    if not p.is_file() or p.read_text(errors="replace") != text:
        p.write_text(text)
    return p


def candidates(con: sqlite3.Connection, module: str, unit: str, limit: int) -> list[dict]:
    """Distinct stored bodies for one unit, best measured pct first, deduped by content."""
    key = f"{module}:{unit}"
    seen: dict[str, dict] = {}
    rows = con.execute(
        "select src, compiler, flags, pct, suffix from w_cand_src where unit=? "
        "order by pct desc, ts desc", (key,)).fetchall()
    for src, comp, flags, pct, suffix in rows:
        h = sha1(src)
        if h in seen:
            continue
        seen[h] = {"text": src, "compiler": comp or "", "flags": flags or "",
                   "pct": pct or 0.0, "suffix": suffix or ".c", "origin": "w_cand_src"}
        if len(seen) >= limit:
            break
    lift = con.execute(
        "select best_src, best_pct, best_recipe from lift_score_best where module=? and unit=?",
        (module, unit)).fetchone()
    if lift and lift[0]:
        p = Path(lift[0])
        if p.is_file():
            text = p.read_text(errors="replace")
            h = sha1(text)
            if h not in seen and len(seen) < limit:
                try:
                    recipe = json.loads(lift[2] or "[]")
                except json.JSONDecodeError:
                    recipe = []
                seen[h] = {"text": text, "compiler": "", "flags": " ".join(recipe),
                           "pct": lift[1] or 0.0, "suffix": p.suffix or ".c",
                           "origin": "lift_score_best"}
    return sorted(seen.values(), key=lambda c: -c["pct"])


def score_unit(job: dict) -> list[dict]:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    module, unit, size, status, cands = (job["module"], job["unit"], job["text_size"],
                                         job["status"], job["cands"])
    out = []
    for i, c in enumerate(cands):
        path = materialise(module, unit, i, c["text"], c["suffix"])
        row = {"module": module, "unit": unit, "text_size": size, "status": status,
               "src": str(path), "origin": c["origin"], "compiler": c["compiler"],
               "flags": c["flags"], "pct": 0.0, "ok": 0, "reloc": 0, "extra": "",
               "diff": -1, "first_diff": -1, "note": ""}
        try:
            res = prepare_candidate(f"{module}:{unit}", str(path),
                                    c["compiler"] or None,
                                    c["flags"].split() if c["flags"] else None)
        except Exception as exc:  # noqa: BLE001 - one bad unit must not stop the triage
            row["note"] = f"exception: {exc}"[:200]
            out.append(row)
            continue
        if not res.get("built"):
            row["note"] = "does not compile: " + (
                (res.get("error") or "").strip().splitlines()[-1][:160] if res.get("error") else "")
            out.append(row)
            continue
        sc = res["score"]
        row.update(pct=sc.get("pct") or 0.0, ok=int(bool(sc.get("ok"))),
                   reloc=int(bool(sc.get("reloc_equal"))),
                   extra=",".join(sc.get("extra_sections") or []),
                   diff=sc.get("first_diff", -1), first_diff=sc.get("first_diff", -1),
                   compiler=res.get("compiler") or row["compiler"],
                   flags=" ".join(res.get("flags") or []))
        out.append(row)
    return out


def pick(rows: list[dict]) -> dict:
    ok = [r for r in rows if r["ok"]]
    if ok:
        return ok[0]
    ranked = sorted(rows, key=lambda r: (-r["pct"], len(r["extra"]), not r["reloc"]))
    return ranked[0] if ranked else {}


def record(con: sqlite3.Connection, job: dict, rows: list[dict]) -> None:
    con.executescript(SCHEMA)
    b = pick(rows)
    con.execute(
        "insert or replace into w_bulk_1k_unit values (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
        (job["module"], job["unit"], job["text_size"], job["status"], len(rows),
         b.get("pct", 0.0), b.get("ok", 0), b.get("reloc", 0), b.get("extra", ""),
         b.get("diff", -1), b.get("src", ""), b.get("compiler", ""), b.get("flags", ""),
         b.get("origin", ""), b.get("first_diff", -1), b.get("note", ""), time.time()))
    con.commit()


def distribution(con: sqlite3.Connection) -> None:
    con.executescript(SCHEMA)
    tot = con.execute("select count(*) from unit where text_size between ? and ? "
                      "and status != 'matched'", (LO, HI)).fetchone()[0]
    n = con.execute("select count(*) from w_bulk_1k_unit").fetchone()[0]
    print(f"band {LO}..{HI}: {tot} open units, {n} triaged")
    buckets = [("100%", 100.0, 101.0), ("99-100", 99.0, 100.0), ("97-99", 97.0, 99.0),
               ("90-97", 90.0, 97.0), ("85-90", 85.0, 90.0), ("70-85", 70.0, 85.0),
               ("50-70", 50.0, 70.0), ("30-50", 30.0, 50.0), ("0-30", 0.0001, 30.0),
               ("no body / fail", -1.0, 0.0001)]
    for label, a, b in buckets:
        c = con.execute("select count(*) from w_bulk_1k_unit where best_pct >= ? and best_pct < ?",
                        (a, b)).fetchone()[0]
        ok = con.execute("select count(*) from w_bulk_1k_unit where best_pct >= ? and best_pct < ? "
                         "and best_ok=1", (a, b)).fetchone()[0]
        print(f"  {label:>15}: {c:4d} units  ({ok} installable)")
    ex = con.execute("select count(*) from w_bulk_1k_unit where best_ok=1").fetchone()[0]
    rel = con.execute("select count(*) from w_bulk_1k_unit where best_pct>=97 and best_ok=0 "
                      "and best_reloc=0").fetchone()[0]
    print(f"  installable now: {ex};  97%+ but relocations differ: {rel}")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--cand-per-unit", type=int, default=2)
    ap.add_argument("--only", default="")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--dist", action="store_true")
    ap.add_argument("--top", type=int, default=0)
    args = ap.parse_args(argv)
    os.environ.setdefault("SFA_NO_RECORD", "1")

    con = sqlite3.connect(DB, timeout=60)
    con.executescript(SCHEMA)
    if args.dist:
        distribution(con)
        return 0

    units = open_units(con)
    only = {x for x in args.only.split(",") if x}
    done = {f"{m}:{u}" for m, u in con.execute("select module, unit from w_bulk_1k_unit")}
    jobs = []
    for module, unit, size, status in units:
        key = f"{module}:{unit}"
        if only and key not in only and unit not in only:
            continue
        if not only and key in done:
            continue
        cands = candidates(con, module, unit, args.cand_per_unit)
        jobs.append({"module": module, "unit": unit, "text_size": size,
                     "status": status, "cands": cands})
    if args.limit:
        jobs = jobs[:args.limit]
    empty = sum(1 for j in jobs if not j["cands"])
    print(f"{len(jobs)} units to triage ({empty} have no stored body)", flush=True)

    t0 = time.time()
    buf = []
    with ThreadPoolExecutor(args.jobs) as ex:
        for rows, job in zip(ex.map(score_unit, jobs), jobs):
            record(con, job, rows)
            buf.append(job)
            if len(buf) % 100 == 0:
                print(f"  {len(buf)}/{len(jobs)} {time.time()-t0:.0f}s", flush=True)
    print(f"done in {time.time()-t0:.0f}s", flush=True)
    distribution(con)
    if args.top:
        print(f"\ntop {args.top} by best_pct:")
        for r in con.execute(
                "select module, unit, text_size, best_pct, best_reloc, best_extra, best_diff, "
                "best_src from w_bulk_1k_unit order by best_pct desc, text_size limit ?",
                (args.top,)):
            print(f"  {r[0]}:{r[1]:<22} {r[2]:5d}B  {r[3]:6.2f}%  reloc={r[4]} "
                  f"extra={r[5] or '-'} diff@{r[6]}  {r[7]}")
    con.close()
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
