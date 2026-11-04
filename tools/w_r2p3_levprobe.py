#!/usr/bin/env python3
"""Probe the optimisation-suboption levers on every unit with a near-complete body.

`-opt nopeephole` is registered for one SDK unit and moved a 75 % candidate to 83 % with the
size already exact, so the peephole pass is a live lever in this tree and not part of the
exhausted `-opt` space. This runs the suboptions that change instruction *placement* (not
propagation, which the wave brief already covers) across the ladder on the near-miss set and
records anything that reaches the install contract.

    python3 tools/w_r2p3_levprobe.py --jobs 3
"""
from __future__ import annotations

import argparse
import json
import multiprocessing as mp
import os
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
NEAR = Path("/var/tmp/w_r2p3/nearmiss.json")

LEVERS = [
    ["-sdata", "0", "-sdata2", "0"],
    ["-sdata", "0", "-sdata2", "0", "-opt", "nocse"],
    ["-opt", "nopeephole"],
    ["-opt", "nopeephole", "-opt", "nolifetimes"],
    ["-opt", "nopeephole", "-opt", "noschedule"],
    ["-opt", "nodeadstore"],
    ["-opt", "nocommonsubs"],
    ["-opt", "nostrength"],
    ["-opt", "noloop"],
    ["-opt", "nodeadcode"],
]

SCHEMA = """
CREATE TABLE IF NOT EXISTS w_r2p3_levprobe (
    unit TEXT, compiler TEXT, flags TEXT, pct REAL, accepted INTEGER, src TEXT, ts REAL,
    PRIMARY KEY (unit, compiler, flags)
)
"""


def work(job: dict) -> list[dict]:
    os.environ["SFA_NO_RECORD"] = "1"
    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_r2p3/wibo")
    os.environ.setdefault("TMPDIR", "/var/tmp/w_r2p3/tmp")
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import match as M
    from unit_sections import compare, _defined_text
    from handlers.lanes import prepare_candidate

    unit, src = job["unit"], job["src"]
    module, _, stem = unit.partition(":")
    retail = M.unit_paths(module, stem)["retail"]
    rows = []
    for lever in LEVERS:
        for comp in ("GC/2.6", "GC/1.3"):  # ladder head; -sdata lever is the new axis
            flags = ["-O4,p"] + lever
            out = prepare_candidate(unit, src, comp, flags, "")
            if not out.get("built"):
                continue
            sc = out.get("score") or {}
            pct = sc.get("pct") or 0.0
            obj = Path(out["obj"])
            acc = 0
            if pct >= 99.999:
                try:
                    diff = compare(module, stem, obj, retail)
                except Exception:  # noqa: BLE001
                    diff = ["compare failed"]
                if not diff and _defined_text(obj) == _defined_text(retail):
                    acc = 1
            rows.append({"unit": unit, "compiler": comp, "flags": " ".join(flags),
                         "pct": pct, "accepted": acc, "src": src})
    return rows


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--limit", type=int, default=0)
    a = ap.parse_args(argv)
    jobs = json.loads(NEAR.read_text())
    conn = sqlite3.connect(DB, timeout=600)
    conn.execute("PRAGMA busy_timeout=600000")
    conn.execute(SCHEMA)
    done = {r[0] for r in conn.execute("SELECT unit FROM w_r2p3_levprobe")}
    jobs = [j for j in jobs if j["unit"] not in done]
    if a.limit:
        jobs = jobs[: a.limit]
    print(f"probing {len(jobs)} unit(s)", flush=True)
    rows = []
    with mp.Pool(a.jobs) as pool:
        for i, r in enumerate(pool.imap_unordered(work, jobs), 1):
            rows.extend(r)
            hit = [x for x in r if x["accepted"]]
            best = max(r, key=lambda x: x["pct"], default=None)
            print(f"  {i}/{len(jobs)} {r[0]['unit'] if r else '?'} "
                  f"{'HIT ' + hit[0]['compiler'] + ' ' + hit[0]['flags'] if hit else (f'{best['pct']:.2f}% ' + best['flags'] if best else 'none')}",
                  flush=True)
    conn.executemany(
        "INSERT OR REPLACE INTO w_r2p3_levprobe VALUES (?,?,?,?,?,?,?)",
        [(x["unit"], x["compiler"], x["flags"], x["pct"], x["accepted"], x["src"],
          time.time()) for x in rows])
    for x in rows:
        if x["accepted"]:
            conn.execute(
                "INSERT OR REPLACE INTO w_r2p3_score"
                "(unit,compiler,flags,pct,sections_ok,reloc_ok,syms_ok,accepted,src,note,ts)"
                " VALUES (?,?,?,100,1,1,1,1,?,?,?)",
                (x["unit"], x["compiler"], x["flags"], x["src"], "levprobe", time.time()))
    conn.commit()
    conn.close()
    print(f"accepted {sum(x['accepted'] for x in rows)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))
