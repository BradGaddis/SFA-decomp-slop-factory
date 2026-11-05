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
like a wall when it was a tool nobody ran at scale.

THE FALSE POSITIVE THIS EXISTS TO PREVENT
-----------------------------------------
`tu_decls.py` builds one file from the members' sources and scores it. A member with **no
source** contributes the retail object instead, so a cluster whose members are `asm` (no
source, retail fallback) can print `joined TU: EXACT` when we wrote nothing at all. Measured:

    m9:fn_12_193FC   "closed"   members asm / matched / asm

Two of its three members are retail bytes. Scoring retail against retail is not a win, and an
earlier version of this tool counted any `joined TU: EXACT` as one — 21 clusters / 61,036 B of
phantom progress before the member statuses were checked.

So the verdict is graded by what was actually measured:

    closed        exact, no member is `asm`, and at least one member was `needs-tu`
    already       exact, but every member was already matched (nothing new)
    retail-only   exact, but a member has no source - retail compared with retail
    refused       tu_decls refused the merge
    not-exact     merged but the bodies differ

Only `closed` is a win. The rest are statements about the split or about the bodies.

It is the operator's batch, so it takes the install lock **per cluster** rather than for the
whole run: an install still gets the slot between clusters, and the object files tu_decls
compiles can never overlap an install's.

    python3 tools/tu_decls_sweep.py --check                  # what it would price
    python3 tools/tu_decls_sweep.py --run --limit 40         # price 40 clusters
    python3 tools/tu_decls_sweep.py --report                 # what closed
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


def member_states(c: sqlite3.Connection, cluster: str) -> list[tuple[str, str, int]]:
    """(unit, status, text_size) for every member, so a verdict knows what it measured."""
    row = c.execute("select units from tu_cluster where cluster=?", (cluster,)).fetchone()
    if not row:
        return []
    out = []
    try:
        units = json.loads(row[0])
    except Exception:
        return []
    for u in units:
        module, _, name = u.partition(":")
        r = c.execute("select status, text_size from unit where module=? and name=?",
                      (module or "main", name)).fetchone()
        if r:
            out.append((u, r[0], r[1]))
    return out


def targets(c: sqlite3.Connection, limit: int, redo: bool) -> list[tuple]:
    q = ("select cluster, module, bytes, klass, open_members from w_tu2_residual"
         " where " + " or ".join("klass like ?" for _ in CLASSES) +
         " order by bytes desc")
    rows = list(c.execute(q, [k + "%" for k in CLASSES]))
    if not redo:
        done = {r[0] for r in c.execute("select cluster from tu_decls_sweep")}
        rows = [r for r in rows if r[0] not in done]
    return rows[:limit] if limit else rows


def run_one(row: tuple, states: list[tuple[str, str, int]]) -> dict:
    cluster, module, size, klass, open_members = row
    with wait_for_install():
        r = subprocess.run(
            [sys.executable, str(ROOT / "tools" / "tu_decls.py"),
             "--cluster", cluster, "--score"],
            capture_output=True, text=True, cwd=str(ROOT))
    out = (r.stdout or "") + (r.stderr or "")
    exact = "joined TU: EXACT" in out
    no_source = [u for u, st, _ in states if st == "asm"]
    was_open = [u for u, st, _ in states if st == "needs-tu"]
    if exact and no_source:
        verdict = "retail-only"
    elif exact and not was_open:
        verdict = "already"
    elif exact:
        verdict = "closed"
    elif r.returncode == 3:
        verdict = "refused"
    else:
        verdict = "not-exact"

    detail = []
    for line in out.splitlines():
        s = line.strip()
        if not s or "joined TU" in s:
            continue
        if s.startswith(("m", "R1", "fn_", "auto_")) and "exact" in s:
            continue
        detail.append(s)
    unknown = ""
    if no_source:
        unknown = "no source: " + ", ".join(no_source)
    return {
        "cluster": cluster, "module": module, "bytes": size, "klass": klass,
        "open_members": open_members, "rc": r.returncode, "verdict": verdict,
        "known": str(out.count(" exact")), "unknown": unknown[:400],
        "recipe": "", "detail": (" | ".join(detail))[:600], "ts": time.time(),
    }


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--run", action="store_true")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--all", action="store_true", help="re-price clusters already measured")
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
            print(f"  {v:12s} {n:4d} clusters  {b or 0:9,d} B")
        wins = list(c.execute(
            "select cluster,module,bytes from tu_decls_sweep"
            " where verdict='closed' order by bytes desc"))
        print(f"\n  {len(wins)} real win(s):")
        for cl, m, b in wins[:20]:
            print(f"    {cl:32s} {m:6s} {b:6d} B")
        bad = list(c.execute(
            "select cluster,module,bytes,verdict,detail from tu_decls_sweep"
            " where verdict='not-exact' order by bytes desc limit 10"))
        if bad:
            print("\n  largest not-exact (these are body work, not declarations):")
            for cl, m, b, v, d in bad:
                print(f"    {cl:30s} {m:6s} {b:6d} B  {(d or '')[:80]}")
        return 0

    todo = targets(c, a.limit, a.all)
    total = sum(r[2] for r in todo)
    print(f"{len(todo)} cluster(s), {total:,} B to price", flush=True)
    if a.check or not todo:
        for cl, m, b, k, o in todo[:20]:
            print(f"  {cl:32s} {m:6s} {b:6d} B open {o}  {k}")
        return 0

    tally: dict[str, int] = {}
    for i, row in enumerate(todo, 1):
        res = run_one(row, member_states(c, row[0]))
        c.execute("insert or replace into tu_decls_sweep values"
                  " (:cluster,:module,:bytes,:klass,:open_members,:rc,:verdict,"
                  ":known,:unknown,:recipe,:detail,:ts)", res)
        c.commit()
        tally[res["verdict"]] = tally.get(res["verdict"], 0) + 1
        print(f"[{i}/{len(todo)}] {res['cluster']:30s} {res['bytes']:6d} B "
              f"{res['verdict']:11s} {res['unknown'][:50]}", flush=True)
    print("\n" + "  ".join(f"{k}={v}" for k, v in sorted(tally.items())), flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
