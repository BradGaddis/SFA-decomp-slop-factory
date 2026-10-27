#!/usr/bin/env python3
"""Cluster the remaining unmatched units by the *shape* of their first diff.

Per-unit repair treats every failure as unique. Quality engineering treats it as
a population: measure the distribution of defect signatures, then fix the
largest cluster with one intervention.

For every unit that compiles, this tool compiles it, compares the instruction
words against the retail split object, and records:
  * how many words differ, and whether the candidate is longer or shorter;
  * the first differing instruction pair (mnemonic + operands);
  * a coarse signature: same opcode (register/immediate difference), different
    opcode, shifted instruction stream, or extra/missing instructions.

    python3 tools/sig_census.py --module main [--limit N]
    python3 tools/sig_census.py --report
"""
from __future__ import annotations

import argparse
import subprocess
import sys
import time
from collections import Counter
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import sweep_par as S  # noqa: E402
from db import connect, init  # noqa: E402


def disasm(obj: Path) -> list[str]:
    out = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--no-show-raw-insn",
                 str(obj)]).stdout
    return [line.split("\t")[-1].strip() for line in out.splitlines()
            if "\t" in line and line.split("\t")[0].strip().endswith(":")]


def work(task: tuple[str, str]) -> dict:
    module, unit = task
    r = S.work((module, unit, "GC/2.6"))
    if r.get("stage"):
        return {"unit": unit, "module": module, "stage": r["stage"]}
    paths = M.unit_paths(module, unit)
    tb = M.section_bytes(paths["retail"]).get(".text", b"")
    cb = M.section_bytes(Path(r["candidate"])).get(".text", b"")
    n = min(len(tb), len(cb)) // 4
    diffs = [i for i in range(n) if tb[i * 4:i * 4 + 4] != cb[i * 4:i * 4 + 4]]
    dr = disasm(paths["retail"])
    dc = disasm(Path(r["candidate"]))
    first = diffs[0] if diffs else n
    ri = dr[first] if first < len(dr) else "?"
    ci = dc[first] if first < len(dc) else "?"
    rt = int.from_bytes(tb[first * 4:first * 4 + 4], "big") if first < n else 0
    ct = int.from_bytes(cb[first * 4:first * 4 + 4], "big") if first < n else 0
    if len(cb) != len(tb):
        sig = "length"
    elif not diffs:
        sig = "sections"  # text equal, other sections differ
    elif rt >> 26 == ct >> 26:
        sig = f"same-op {ri.split()[0] if ri else '?'}"
    else:
        sig = f"op {ri.split()[0] if ri else '?'}->{ci.split()[0] if ci else '?'}"
    return {"unit": unit, "module": module, "words": len(tb) // 4,
            "diff_words": len(diffs), "extra": (len(cb) - len(tb)) // 4,
            "first_off": first * 4, "retail_insn": ri, "cand_insn": ci,
            "sig": sig}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="main")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--workers", type=int, default=12)
    ap.add_argument("--report", action="store_true")
    args = ap.parse_args(argv)
    conn = connect()
    init(conn)

    if args.report:
        rows = conn.execute(
            "SELECT sig, COUNT(*) n, SUM(diff_words) dw, SUM(words) w "
            "FROM diff_sig GROUP BY sig ORDER BY n DESC").fetchall()
        for r in rows:
            print(f"{r['n']:5d} units {r['dw']:7d}/{r['w']:8d} words  {r['sig']}")
        return 0

    q = ("SELECT name FROM unit WHERE module=? AND status!='matched' "
         "AND name NOT LIKE 'sdk_%'")
    if args.limit:
        q += f" LIMIT {args.limit}"
    units = [r["name"] for r in conn.execute(q, (args.module,))]
    print(f"{len(units)} units")
    now = time.time()
    with ProcessPoolExecutor(max_workers=args.workers) as pool:
        futures = {pool.submit(work, (args.module, u)): u for u in units}
        for i, fut in enumerate(futures, 1):
            r = fut.result()
            if r.get("stage"):
                continue
            conn.execute(
                "INSERT OR REPLACE INTO diff_sig(unit,module,words,diff_words,"
                "extra_words,first_off,retail_insn,cand_insn,sig,ts) "
                "VALUES (?,?,?,?,?,?,?,?,?,?)",
                (r["unit"], r["module"], r["words"], r["diff_words"], r["extra"],
                 r["first_off"], r["retail_insn"], r["cand_insn"], r["sig"], now))
            if i % 200 == 0:
                conn.commit()
                print(f"[{i}/{len(units)}]", flush=True)
    conn.commit()
    print("done")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
