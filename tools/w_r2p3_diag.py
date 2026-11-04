#!/usr/bin/env python3
"""Classify the divergence of every near-miss body so the levers can be applied by cluster.

For each unit in `w_r2p3_nearmiss` this compiles the best known source and records, for the
first divergences, the pair of mnemonics and whether the difference is a register home, an
instruction placement, a size delta or a form change. A cluster that repeats across units is
worth one lever; a one-off is not.

    python3 tools/w_r2p3_diag.py --jobs 3
    python3 tools/w_r2p3_diag.py --cluster
"""
from __future__ import annotations

import argparse
import json
import multiprocessing as mp
import os
import re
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
NEAR = Path("/var/tmp/w_r2p3/nearmiss.json")

SCHEMA = """
CREATE TABLE IF NOT EXISTS w_r2p3_diag (
    unit TEXT PRIMARY KEY, src TEXT, compiler TEXT, pct REAL, ndiff INTEGER,
    size INTEGER, retail_size INTEGER, cluster TEXT, first TEXT, ts REAL
)
"""

OP = re.compile(r"^\s*([a-z0-9.]+)\s*(.*)$")


def dis(obj: Path) -> list[str]:
    import match as M
    out = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--no-show-raw-insn",
                 str(obj)]).stdout
    ins = []
    for line in out.splitlines():
        if ":\t" not in line:
            continue
        ins.append(line.split("\t")[-1].strip())
    return ins


def norm_ops(ins: list[str]) -> list[str]:
    return [i.split()[0] if i.split() else "" for i in ins]


def work(job: dict) -> dict:
    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_r2p3/wibo")
    os.environ.setdefault("TMPDIR", "/var/tmp/w_r2p3/tmp")
    os.environ["SFA_NO_RECORD"] = "1"
    sys.path.insert(0, str(ROOT / "tools"))
    import match as M
    unit, src = job["unit"], job["src"]
    module, _, stem = unit.partition(":")
    res = {"unit": unit, "src": src, "compiler": "", "pct": 0.0, "ndiff": 0,
           "size": 0, "retail_size": 0, "cluster": "", "first": ""}
    best = None
    for comp in ("GC/2.6", "GC/1.3"):
        obj = Path(f"/var/tmp/w_r2p3/diag/{stem}_{comp.replace('/', '_')}.o")
        obj.parent.mkdir(parents=True, exist_ok=True)
        ok, _ = M.build(Path(src), obj, comp, ["-O4,p"])
        if not ok:
            continue
        sc = M.score(module, stem, obj)
        if best is None or sc["pct"] > best[0]:
            best = (sc["pct"], comp, obj, sc)
    if best is None:
        res["cluster"] = "no-compile"
        return res
    pct, comp, obj, sc = best
    retail = M.unit_paths(module, stem)["retail"]
    a, b = dis(retail), dis(obj)
    res.update(pct=pct, compiler=comp, size=len(b) * 4, retail_size=len(a) * 4)
    nd = 0
    pairs = []
    for i in range(min(len(a), len(b))):
        if a[i] != b[i]:
            nd += 1
            if len(pairs) < 6:
                pairs.append((i, a[i], b[i]))
    nd += abs(len(a) - len(b))
    res["ndiff"] = nd
    kinds = []
    for _, ra, ca in pairs:
        oa, ob = (ra.split() or [""])[0], (ca.split() or [""])[0]
        if oa == ob:
            kinds.append("reg")
        elif oa.startswith("b") and ob.startswith("b"):
            kinds.append("branch")
        else:
            kinds.append("form")
    if len(a) != len(b):
        kinds.append("size")
    if kinds and all(k == "reg" for k in kinds):
        res["cluster"] = "register-home"
    elif kinds.count("branch") >= max(1, len(kinds) // 2):
        res["cluster"] = "branch-shape"
    elif "size" in kinds:
        res["cluster"] = "size-delta"
    else:
        res["cluster"] = "mixed:" + ",".join(sorted(set(kinds)))
    res["first"] = " | ".join(f"{i}: {ra} || {ca}" for i, ra, ca in pairs[:3])
    return res


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--cluster", action="store_true")
    a = ap.parse_args(argv)
    jobs = json.loads(NEAR.read_text())
    conn = sqlite3.connect(DB, timeout=600)
    _bt(conn)
    conn.execute(SCHEMA)
    done = {r[0] for r in conn.execute("SELECT unit FROM w_r2p3_diag")}
    jobs = [j for j in jobs if j["unit"] not in done]
    print(f"diagnosing {len(jobs)}", flush=True)
    out = []
    with mp.Pool(a.jobs) as pool:
        for i, r in enumerate(pool.imap_unordered(work, jobs), 1):
            out.append(r)
            if i % 20 == 0:
                print(f"  {i}/{len(jobs)}", flush=True)
    conn.executemany("INSERT OR REPLACE INTO w_r2p3_diag VALUES (?,?,?,?,?,?,?,?,?,?)",
                     [(r["unit"], r["src"], r["compiler"], r["pct"], r["ndiff"], r["size"],
                       r["retail_size"], r["cluster"], r["first"], time.time()) for r in out])
    conn.commit()
    if a.cluster:
        for r in conn.execute(
                "SELECT cluster, count(*), sum(u.bytes), min(pct), max(pct) FROM w_r2p3_diag d "
                "JOIN w_r2p3_unit u ON u.unit=d.unit GROUP BY cluster ORDER BY 3 DESC"):
            print(r)
    conn.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))
