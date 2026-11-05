#!/usr/bin/env python3
"""Price every declaration-blocked TU cluster with the tool that already solves it.

WHY
---
62 % of the 697,488 B in the 2-3 member TU slice is a **compile** error, not a body error:
`prototype-conflict between members` 197,116 B and `type-cast (m2c int/pointer)` 196,076 B,
plus `illegal type` 33,216 B and `pointer/array required` 17,472 B.

`tools/tu_decls.py` already reconciles exactly that — one winner per symbol, losers dropped,
then it *proves* the merge by scoring each member against retail. On the largest
prototype-conflict cluster it returns:

    m2:fn_6_65FC: GC/1.3 -O4,p -sdata 0 -sdata2 0
    fn_6_65FC   796B  exact
    joined TU: EXACT

Waves were instead hand-fixing `identifier 'fn_8_4144(...)' redeclared`, so the class looked
like a wall when it was a tool nobody ran at scale. This driver runs it once over the whole
class and writes down, per cluster, whether it already closes — so the answer stops being a
per-wave opinion.

It is the operator's batch, so it takes the install lock **per cluster** rather than for the
whole run: an install still gets the slot between clusters, and the object files tu_decls
compiles can never overlap an install's.

    python3 tools/tu_decls_sweep.py --check                  # what it would price
    python3 tools/tu_decls_sweep.py --run --limit 40         # price 40 clusters
    python3 tools/tu_decls_sweep.py --report                 # what closed

Results go to `tu_decls_sweep` in scratch/data/project.db.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
sys.path.insert(0, str(ROOT / "tools"))
from install_lock import wait_for_install  # noqa: E402

CLASSES = (
    "prototype-conflict between members",
    "type-cast (m2c int/pointer)",
    "illegal type",
    "pointer/array required",
)


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB)
    c.execute("""create table if not exists tu_decls_sweep(
        cluster text primary key, module text, bytes integer, klass text,
        open_members integer, rc integer, verdict text, known text, unknown text,
        recipe text, detail text, ts real)""")
    c.commit()
    return c


def targets(c: sqlite3.Connection, limit: int, only_new: bool) -> list[tuple]:
    q = ("select cluster, module, bytes, klass, open_members from w_tu2_residual"
         " where " + " or ".join("klass like ?" for _ in CLASSES) +
         " order by bytes desc")
    rows = list(c.execute(q, [k + "%" for k in CLASSES]))
    if only_new:
        done = {r[0] for r in c.execute("select cluster from tu_decls_sweep")}
        rows = [r for r in rows if r[0] not in done]
    return rows[:limit] if limit else rows


def run_one(row: tuple) -> dict:
    cluster, module, size, klass, open_members = row
    with wait_for_install():
        r = subprocess.run(
            [sys.executable, str(ROOT / "tools" / "tu_decls.py"),
             "--cluster", cluster, "--score"],
            capture_output=True, text=True, cwd=str(ROOT))
    out = (r.stdout or "") + (r.stderr or "")
    verdict = "closed" if "joined TU: EXACT" in out else (
        "refused" if r.returncode == 3 else "not-exact")
    known = unknown = ""
    for line in out.splitlines():
        s = line.strip()
        if s.startswith("no source:"):
            unknown += s + " "
        if "recipe disagreement" in s:
            recipe_note = s
    # The per-member verdict lines are the proof; keep the ones that are not exact.
    bad = [s.strip() for s in out.splitlines()
           if s.strip() and not s.strip().startswith(("m", "R1", "joined", "fn_", "auto_"))
           and "exact" not in s and len(s.strip()) < 120]
    return {
        "cluster": cluster, "module": module, "bytes": size, "klass": klass,
        "open_members": open_members, "rc": r.returncode, "verdict": verdict,
        "known": out.count(" exact"), "unknown": unknown[:400],
        "recipe": "", "detail": (" | ".join(bad))[:600], "ts": time.time(),
    }


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--run", action="store_true")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--all", action="store_true",
                    help="re-price clusters already measured")
    a = ap.parse_args(argv)
    c = conn()

    if a.report:
        rows = list(c.execute(
            "select verdict, count(*), sum(bytes) from tu_decls_sweep"
            " group by verdict order by 3 desc"))
        if not rows:
            print("nothing priced yet")
            return 0
        for v, n, b in rows:
            print(f"  {v:10s} {n:4d} clusters  {b or 0:9,d} B")
        print("\n  closed clusters are installable TUs; 'not-exact' kept its residual:")
        for cl, m, b, v, d in c.execute(
                "select cluster,module,bytes,verdict,detail from tu_decls_sweep"
                " where verdict!='closed' order by bytes desc limit 12"):
            print(f"    {cl:30s} {m:6s} {b:6d} B  {v:9s} {(d or '')[:90]}")
        return 0

    todo = targets(c, a.limit, not a.all)
    total = sum(r[2] for r in todo)
    print(f"{len(todo)} cluster(s), {total:,} B to price")
    if a.check or not todo:
        for cl, m, b, k, o in todo[:20]:
            print(f"  {cl:32s} {m:6s} {b:6d} B open {o}  {k}")
        return 0

    closed = 0
    for i, row in enumerate(todo, 1):
        res = run_one(row)
        c.execute("insert or replace into tu_decls_sweep values"
                  " (:cluster,:module,:bytes,:klass,:open_members,:rc,:verdict,"
                  ":known,:unknown,:recipe,:detail,:ts)", res)
        c.commit()
        closed += res["verdict"] == "closed"
        print(f"[{i}/{len(todo)}] {res['cluster']:30s} {res['bytes']:6d} B "
              f"{res['verdict']:9s} {res['detail'][:60]}", flush=True)
    print(f"\nclosed {closed}/{len(todo)}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
