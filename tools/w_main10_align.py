#!/usr/bin/env python3
"""Alignment-based distance between a candidate body and retail, per unit.

`match.score.pct` is positional: one inserted instruction shifts every later word
and a body that is 99 % identical reads as 5 %. That makes the stored score corpus
useless for choosing work: it cannot distinguish "wrong shape" from "one missing
`li`". This tool compiles a candidate, disassembles both `.text` sections and
reports a sequence-alignment distance instead:

    insn_retail, insn_cand, matched (LCS), insn_ins, insn_del, insn_sub,
    distance = (ins + del + sub) / max(n), and the first alignment opcode run.

Rows go to sqlite. `--recipe` selects which stored body each unit is measured on.

    python3 tools/w_main10_align.py --module main --db /var/tmp/w_main10/align.db --jobs 4
    python3 tools/w_main10_align.py --units main:fn_800F61B8,main:auto_fn_800B8C50_text
"""
from __future__ import annotations

import argparse
import difflib
import json
import os
import sqlite3
import sys
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
create table if not exists align10(
  unit text primary key, module text, unit_name text, text_size int,
  src text, compiler text, flags text, built int, pct real,
  n_retail int, n_cand int, matched int, ins int, dele int, sub int,
  dist real, first_diff text, ts real);
"""


def _cap(code: bytes) -> list[str]:
    import insn_diff  # noqa: PLC0415
    return insn_diff._capstone(code)


def measure(job: dict) -> dict:
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import match as M  # noqa: PLC0415
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    unit, src = job["unit"], job["src"]
    rec = {**job, "built": 0, "pct": 0.0, "n_retail": 0, "n_cand": 0,
           "matched": 0, "ins": 0, "dele": 0, "sub": 0, "dist": 1.0,
           "first_diff": "", "ts": time.time()}
    if not src or not Path(src).is_file():
        rec["first_diff"] = "no-source"
        return rec
    try:
        out = prepare_candidate(unit, src, job.get("compiler"), job.get("flags"), "")
    except Exception as exc:  # noqa: BLE001
        rec["first_diff"] = f"{type(exc).__name__}: {exc}"[:160]
        return rec
    if not out.get("built"):
        tail = (out.get("error") or "").strip().splitlines()[-2:]
        rec["first_diff"] = "no-build: " + " ".join(tail)[:160]
        return rec
    rec["built"] = 1
    rec["compiler"] = out.get("compiler") or job.get("compiler")
    rec["flags"] = json.dumps(out.get("flags"))
    rec["pct"] = (out.get("score") or {}).get("pct") or 0.0
    a = _cap(M.section_bytes(Path(out["obj"])).get(".text", b""))
    b = _cap(M.section_bytes(Path(out["retail"])).get(".text", b""))
    rec["n_cand"], rec["n_retail"] = len(a), len(b)
    sm = difflib.SequenceMatcher(a=a, b=b, autojunk=False)
    ins = dele = sub = mat = 0
    first = ""
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            mat += i2 - i1
        elif tag == "insert":
            dele += j2 - j1          # in retail, not in candidate
        elif tag == "delete":
            ins += i2 - i1           # in candidate, not in retail
        else:
            ins += i2 - i1
            dele += j2 - j1
            sub += min(i2 - i1, j2 - j1)
    rec.update(matched=mat, ins=ins, dele=dele, sub=sub)
    n = max(1, max(len(a), len(b)))
    rec["dist"] = round((ins + dele) / n, 6)
    k = 0
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag != "equal":
            rec["first_diff"] = (f"@{j1} {tag} R:{b[j1:j1+2]} C:{a[i1:i1+2]}")
            break
        k += 1
    return rec


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="main")
    ap.add_argument("--db", default="/var/tmp/w_main10/align.db")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--units", default="")
    ap.add_argument("--min-bytes", type=int, default=0)
    ap.add_argument("--max-bytes", type=int, default=0)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--recipe", default="best",
                    help="best (lift_score_best) | hint | src")
    a = ap.parse_args(argv)
    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_main10/tmp")
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    where = ["module=?", "status!='matched'"]
    args: list = [a.module]
    if a.min_bytes:
        where.append("text_size>=?")
        args.append(a.min_bytes)
    if a.max_bytes:
        where.append("text_size<=?")
        args.append(a.max_bytes)
    rows = conn.execute(f"select name, text_size from unit where {' and '.join(where)}",
                        args).fetchall()
    best = {r[0]: r[1] for r in conn.execute(
        "select unit, best_src from lift_score_best where module=?", (a.module,))}
    hint = {r[0]: r[1] for r in conn.execute("select unit, source from hint")}
    conn.close()
    if a.units:
        want = {u.split(":")[-1] for u in a.units.split(",")}
        rows = [r for r in rows if r[0] in want]
    jobs = []
    for name, size in rows:
        if a.recipe == "best":
            src = best.get(name, "")
        elif a.recipe == "hint":
            src = hint.get(name, "")
        else:
            src = str(ROOT / "src" / "GF7E01" / f"{name}.c")
            if not Path(src).is_file():
                src = ""
        if not src:
            continue
        jobs.append({"unit": f"{a.module}:{name}", "unit_name": name, "module": a.module,
                     "text_size": size, "src": src})
    if a.limit:
        jobs = jobs[:a.limit]
    print(f"{len(jobs)} candidates to measure")
    conn = sqlite3.connect(a.db)
    conn.executescript(SCHEMA)
    t0 = time.time()
    got = []
    with ProcessPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for i, r in enumerate(pool.map(measure, jobs, chunksize=2), 1):
            got.append(r)
            if i % 100 == 0 or i == len(jobs):
                print(f"  {i}/{len(jobs)} {time.time()-t0:.0f}s", flush=True)
    conn.executemany(
        "insert or replace into align10 values (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
        [(r["unit"], r["module"], r["unit_name"], r["text_size"], r["src"],
          r.get("compiler"), r.get("flags"), r["built"], r["pct"], r["n_retail"],
          r["n_cand"], r["matched"], r["ins"], r["dele"], r["sub"], r["dist"],
          r["first_diff"], r["ts"]) for r in got])
    conn.commit()
    ok = sum(1 for r in got if r["built"])
    print(f"{ok}/{len(got)} built; wrote {a.db}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
