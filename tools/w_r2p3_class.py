#!/usr/bin/env python3
"""Classify every unit in the slice by *why* its best body still differs.

The distinction that matters for planning is between a body that is semantically right and one
that is not. A candidate whose instruction multiset (mnemonic plus operand count) and text size
equal retail's has the right operations in the wrong order — a code-generator difference, not a
missing reconstruction. A candidate that differs in the multiset needs the body rewritten.

    python3 tools/w_r2p3_class.py --jobs 3
    python3 tools/w_r2p3_class.py --show order-class
"""
from __future__ import annotations

import argparse
import collections
import multiprocessing as mp
import os
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
LIFT = Path("/var/tmp/w_r2p3/lift")

SCHEMA = """
CREATE TABLE IF NOT EXISTS w_r2p3_class (
    unit TEXT PRIMARY KEY, cls TEXT, pct REAL, size INTEGER, retail_size INTEGER,
    multiset_ok INTEGER, unsupported TEXT, src TEXT, ts REAL
)
"""

# Instructions a C compiler in this tree cannot emit at all.
# lmw/stmw are mwcc's own idiom under -use_lmw_stmw on, and psq_* is reachable at
# GC/1.3.2 (the wave brief already records that), so neither belongs in this set.
ASM_ONLY = {"mftb", "mftbu", "mttb", "dcbi", "dcbz", "dcbf", "dcbst", "dcbt", "dcbtst",
            "mtsprg", "mfsprg", "mtmsr", "mfmsr", "mtspr", "mfspr", "mtcrf", "mfcr",
            "sync", "eieio", "isync", "rfi", "sc", "tlbie", "tlbsync", "mttbl", "mttbu"}


def insns(obj: Path) -> tuple[list[str], int]:
    sys.path.insert(0, str(ROOT / "tools"))
    import match as M
    out = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--no-show-raw-insn",
                 str(obj)]).stdout
    got = []
    for line in out.splitlines():
        if ":\t" not in line:
            continue
        got.append(line.split("\t")[-1].strip())
    return got, len(got) * 4


def multiset(ins: list[str]) -> collections.Counter:
    c = collections.Counter()
    for i in ins:
        parts = i.split(None, 1)
        op = parts[0] if parts else ""
        n = len(parts[1].split(",")) if len(parts) > 1 else 0
        c[(op, n)] += 1
    return c


PRIOR: dict[str, str] = {}


def work(job) -> dict:
    unit, prior = job
    os.environ["SFA_NO_RECORD"] = "1"
    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_r2p3/wibo")
    os.environ.setdefault("TMPDIR", "/var/tmp/w_r2p3/tmp")
    sys.path.insert(0, str(ROOT / "tools"))
    import match as M

    module, _, stem = unit.partition(":")
    res = {"unit": unit, "cls": "", "pct": 0.0, "size": 0, "retail_size": 0,
           "multiset_ok": 0, "unsupported": "", "src": ""}
    retail = M.unit_paths(module, stem)["retail"]
    r_ins, r_size = insns(retail)
    res["retail_size"] = r_size
    unsupported = sorted({i.split()[0] for i in r_ins if i.split() and
                          i.split()[0] in ASM_ONLY})
    res["unsupported"] = ",".join(unsupported)
    srcs = []
    if prior:
        srcs.append(Path(prior))
    mine = Path(f"/var/tmp/w_r2p3/src/{module}__{stem}.c")
    if mine.exists():
        srcs.append(mine)
    srcs.append(LIFT / f"{module}__{stem}.c")
    best = None
    for src in srcs:
        if not src.is_file():
            continue
        for comp in ("GC/2.6", "GC/1.3"):
            obj = Path(f"/var/tmp/w_r2p3/cls/{stem}_{comp.replace('/', '_')}.o")
            obj.parent.mkdir(parents=True, exist_ok=True)
            ok, _ = M.build(src, obj, comp, M.with_module_flags(module, ["-O4,p"]))
            if not ok:
                continue
            sc = M.score(module, stem, obj)
            c_ins, c_size = insns(obj)
            row = (sc["pct"], src, c_ins, c_size, sc)
            if best is None or row[0] > best[0]:
                best = row
    if best is None:
        res["cls"] = "no-compiling-body"
        return res
    pct, src, c_ins, c_size, sc = best
    res.update(pct=pct, size=c_size, src=str(src))
    same = multiset(c_ins) == multiset(r_ins) and c_size == r_size
    res["multiset_ok"] = int(same)
    if pct >= 99.999:
        res["cls"] = "accepted"
    elif unsupported:
        res["cls"] = "asm-only-insn"
    elif same:
        res["cls"] = "order-class"
    elif abs(c_size - r_size) <= 4:
        res["cls"] = "near-size"
    else:
        res["cls"] = "needs-body"
    return res


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--show", default="")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--redo", default="")
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB, timeout=600)
    conn.execute("PRAGMA busy_timeout=600000")
    conn.execute(SCHEMA)
    for u, s in conn.execute("SELECT unit, prior_src FROM w_r2p3_unit "
                             "WHERE prior_src IS NOT NULL AND prior_src != ''"):
        if Path(s).is_file():
            PRIOR[u] = s
    units = [r[0] for r in conn.execute("SELECT unit FROM w_r2p3_unit ORDER BY ord")]
    done = {r[0] for r in conn.execute("SELECT unit FROM w_r2p3_class")}
    if a.redo:
        conn.execute("DELETE FROM w_r2p3_class WHERE cls=?", (a.redo,))
        conn.commit()
        done = {r[0] for r in conn.execute("SELECT unit FROM w_r2p3_class")}
    units = [u for u in units if u not in done]
    if a.limit:
        units = units[: a.limit]
    print(f"classifying {len(units)}", flush=True)
    rows = []
    with mp.Pool(a.jobs) as pool:
        for i, r in enumerate(pool.imap_unordered(
                work, [(u, PRIOR.get(u, "")) for u in units]), 1):
            rows.append(r)
            if i % 25 == 0:
                print(f"  {i}/{len(units)}", flush=True)
            if i % 20 == 0:
                conn.executemany(
                    "INSERT OR REPLACE INTO w_r2p3_class VALUES (?,?,?,?,?,?,?,?,?)",
                    [(x["unit"], x["cls"], x["pct"], x["size"], x["retail_size"],
                      x["multiset_ok"], x["unsupported"], x["src"], time.time())
                     for x in rows])
                conn.commit()
                rows = []
    conn.executemany(
        "INSERT OR REPLACE INTO w_r2p3_class VALUES (?,?,?,?,?,?,?,?,?)",
        [(x["unit"], x["cls"], x["pct"], x["size"], x["retail_size"],
          x["multiset_ok"], x["unsupported"], x["src"], time.time()) for x in rows])
    conn.commit()
    for r in conn.execute(
            "SELECT cls, count(*), sum(u.bytes), count(DISTINCT unsupported) "
            "FROM w_r2p3_class c JOIN w_r2p3_unit u ON u.unit=c.unit "
            "GROUP BY cls ORDER BY 3 DESC"):
        print(r)
    if a.show:
        for r in conn.execute(
                "SELECT c.unit, u.bytes, c.pct, c.size, c.retail_size, c.multiset_ok "
                "FROM w_r2p3_class c JOIN w_r2p3_unit u ON u.unit=c.unit "
                "WHERE c.cls=? ORDER BY u.bytes LIMIT 40", (a.show,)):
            print(r)
    conn.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))
