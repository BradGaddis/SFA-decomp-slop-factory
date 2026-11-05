#!/usr/bin/env python3
"""Price every declaration-blocked TU cluster with the tool that already solves it.

WHY
---
62 % of the 697,488 B in the 2-3 member TU slice is a **compile** error, not a body error:
`prototype-conflict between members` 197,116 B and `type-cast (m2c int/pointer)` 196,076 B,
plus `illegal type` 33,216 B and `pointer/array required` 17,472 B.

`tools/tu_decls.py` already reconciles exactly that — one winner per symbol, losers dropped,
then it *proves* the merge by scoring each member against retail. On the largest
prototype-conflict cluster it now returns:

    m2:fn_6_65FC: GC/1.3 -O4,p -sdata 0 -sdata2 0
    fn_6_65FC   796B  exact
    joined TU: INCOMPLETE - 1 member(s) not measured: m2:fn_6_6918 12348 B

That cluster was previously reported `joined TU: EXACT` with 94 % of its bytes never
compiled. Waves were instead hand-fixing `identifier 'fn_8_4144(...)' redeclared`, so the
class looked like a wall when it was a tool nobody ran at scale.

THE FALSE POSITIVE THIS EXISTS TO PREVENT
-----------------------------------------
`tu_decls.py` builds one file from the members' sources and scores it. A member with **no
source** contributes the retail object instead, so a cluster whose members are `asm` (no
source, retail fallback) can print `joined TU: EXACT` when we wrote nothing at all. Measured:

    m9:fn_12_193FC   "closed"   members asm / matched / asm

Two of its three members are retail bytes. Scoring retail against retail is not a win, and an
earlier version of this tool counted any `joined TU: EXACT` as one — 21 clusters / 61,036 B of
phantom progress before the member statuses were checked.

So the verdict is graded by what was actually measured. "Has a source" means the source
FILE exists, not `unit.status == 'asm'` - a `needs-tu` unit can also have lost its source,
and grading on status printed 103 clusters / 330,788 B of unmeasured work as body work:

    closed        exact, every member had a source, and at least one member was `needs-tu`
    already       exact, but every member was already matched (nothing new)
    retail-only   exact, but a member has no source - retail compared with retail
    no-source     no member has a source: nothing was compiled, so nothing was measured
    unmeasured    some members had no source, so the body verdict is not attributable
    refused       tu_decls refused the merge
    not-exact     every member had a source and the bodies differ - real body work

Only `closed` is a win. The rest are statements about the split or about the bodies.
`--regrade` re-grades the stored rows by the same rule without running a compiler.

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
SRC = ROOT / "src" / "GF7E01"
sys.path.insert(0, str(ROOT / "tools"))
from install_lock import wait_for_install  # noqa: E402

SCHEMA = """create table if not exists tu_decls_sweep(
    cluster text primary key, module text, bytes integer, klass text,
    open_members integer, rc integer, verdict text, known text, unknown text,
    recipe text, detail text, ts real)"""

CLASSES = (
    "prototype-conflict between members",
    "type-cast (m2c int/pointer)",
    "illegal type",
    "pointer/array required",
)


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB)
    c.execute(SCHEMA)
    c.commit()
    return c


def has_source(module: str, stem: str) -> bool:
    """Is there a source file for this member? The only definition of "no source".

    It is deliberately not `unit.status == 'asm'`: a `needs-tu` unit can also have lost its
    source, so the old test graded 103 clusters as body work that had nothing to compile.
    """
    d = SRC if module in ("", "main") else SRC / module
    return (d / f"{stem}.c").is_file() or (d / f"{stem}.cp").is_file()


def member_states(c: sqlite3.Connection, cluster: str) -> list[tuple[str, str, int, bool]]:
    """(unit, status, text_size, has_source) for every member, so a verdict knows what it measured."""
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
            out.append((u, r[0], r[1], has_source(module or "main", name)))
    return out


def grade(states: list[tuple[str, str, int, bool]], exact: bool, rc: int) -> str:
    """What was actually established, in one word.

    closed       exact, every member had a source, and at least one was `needs-tu`
    already      exact, but every member was already matched (nothing new)
    retail-only  exact, but a member has no source: retail was compared with retail
    no-source    no member has a source: nothing was compiled, so nothing was measured
    unmeasured   some members had no source, so the body verdict cannot be attributed
    refused      tu_decls refused the merge
    not-exact    every member had a source and the bodies differ - real body work
    """
    if rc == 3:
        return "refused"
    if not states:
        return "unmeasured"
    have = [s for s in states if s[3]]
    if not have:
        return "no-source"
    if len(have) != len(states):
        return "retail-only" if exact else "unmeasured"
    if not exact:
        return "not-exact"
    return "closed" if any(st == "needs-tu" for _, st, _, _ in states) else "already"


def targets(c: sqlite3.Connection, limit: int, redo: bool) -> list[tuple]:
    q = ("select cluster, module, bytes, klass, open_members from w_tu2_residual"
         " where " + " or ".join("klass like ?" for _ in CLASSES) +
         " order by bytes desc")
    rows = list(c.execute(q, [k + "%" for k in CLASSES]))
    if not redo:
        done = {r[0] for r in c.execute("select cluster from tu_decls_sweep")}
        rows = [r for r in rows if r[0] not in done]
    return rows[:limit] if limit else rows


def run_one(row: tuple, states: list[tuple[str, str, int, bool]]) -> dict:
    cluster, module, size, klass, open_members = row
    with wait_for_install():
        r = subprocess.run(
            [sys.executable, str(ROOT / "tools" / "tu_decls.py"),
             "--cluster", cluster, "--score"],
            capture_output=True, text=True, cwd=str(ROOT))
    out = (r.stdout or "") + (r.stderr or "")
    exact = "joined TU: EXACT" in out
    no_source = [u for u, _st, _b, ok in states if not ok]
    verdict = grade(states, exact, r.returncode)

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


def report_text(db_path: Path | str = DB) -> str:
    """The `--report` body, as text, so the sentence over a row can be tested.

    A row whose members have no source was printed under "these are body work, not
    declarations": 103 clusters / 330,788 B sent a wave to fix bodies that do not exist.
    """
    c = sqlite3.connect(db_path)
    lines: list[str] = []
    rows = list(c.execute(
        "select verdict, count(*), sum(bytes) from tu_decls_sweep"
        " group by verdict order by 3 desc"))
    if not rows:
        return "nothing priced yet"
    for v, n, b in rows:
        lines.append(f"  {v:12s} {n:4d} clusters  {b or 0:9,d} B")
    wins = list(c.execute(
        "select cluster,module,bytes from tu_decls_sweep"
        " where verdict='closed' order by bytes desc"))
    lines.append(f"\n  {len(wins)} real win(s):")
    for cl, m, b in wins[:20]:
        lines.append(f"    {cl:32s} {m:6s} {b:6d} B")
    missing = list(c.execute(
        "select cluster,module,bytes,verdict,unknown from tu_decls_sweep"
        " where verdict in ('no-source','unmeasured') order by bytes desc limit 10"))
    if missing:
        lines.append("\n  NOT MEASURED - nothing was compiled, so there is no body to fix; "
                     "these need sources (or a lift) first:")
        for cl, m, b, v, u in missing:
            lines.append(f"    {cl:30s} {m:6s} {b:6d} B  {v:10s} {(u or '')[:64]}")
    bad = list(c.execute(
        "select cluster,module,bytes,verdict,detail from tu_decls_sweep"
        " where verdict='not-exact' order by bytes desc limit 10"))
    if bad:
        lines.append("\n  largest not-exact (every member had a source: these are body work, "
                     "not declarations):")
        for cl, m, b, v, d in bad:
            lines.append(f"    {cl:30s} {m:6s} {b:6d} B  {(d or '')[:80]}")
    return "\n".join(lines)


def regrade(c: sqlite3.Connection) -> dict[str, int]:
    """Re-grade the stored rows without re-running the sweep.

    `exact` is recoverable from the old verdict (`closed`/`already`/`retail-only` all meant
    the joined TU scored exact), so the only thing that needs recomputing is what "has a
    source" means. No compiler is run.
    """
    tally: dict[str, int] = {}
    for cluster, old, rc in list(c.execute(
            "select cluster, verdict, rc from tu_decls_sweep")):
        states = member_states(c, cluster)
        exact = old in ("closed", "already", "retail-only")
        new = grade(states, exact, rc)
        unknown = ""
        missing = [u for u, _st, _b, ok in states if not ok]
        if missing:
            unknown = "no source: " + ", ".join(missing)
        c.execute("update tu_decls_sweep set verdict=?, unknown=? where cluster=?",
                  (new, unknown[:400], cluster))
        tally[new] = tally.get(new, 0) + 1
    c.commit()
    return tally


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--run", action="store_true")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--regrade", action="store_true",
                    help="re-grade stored rows by source existence; runs no compiler")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--all", action="store_true", help="re-price clusters already measured")
    a = ap.parse_args(argv)
    c = conn()

    if a.regrade:
        tally = regrade(c)
        print("regraded: " + "  ".join(f"{k}={v}" for k, v in sorted(tally.items())))
        return 0

    if a.report:
        print(report_text())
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
