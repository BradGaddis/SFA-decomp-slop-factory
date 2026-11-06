#!/usr/bin/env python3
"""w_smallband: the <=256-byte band, worked smallest-first.

Three things this lane needs that the existing tools do not put in one place:

  lift    run `relift_unit` (call-site prototypes, struct layouts, extern typing) over the
          band in the lane's own directory and record the measured body percentage in
          `w_smallband_score`.  Every row carries the recipe relift used, because a
          percentage without a recipe is not reproducible.
  try     one candidate source -> installer bar + first differing instructions.
  asm     the retail listing for a unit, which is the evidence a hand author reads.
  report  the band's state: closed, near, and the residual class of everything else.

A body that relift could not lift is recorded with its class, not silently dropped: the
remaining band has to be *attempted*, and an attempt that produced no body is an attempt.

    python3 tools/w_smallband_lane.py lift --jobs 10
    python3 tools/w_smallband_lane.py asm main:fn_801D11A8
    python3 tools/w_smallband_lane.py try main:fn_801D11A8 scratch/work/w_smallband/auth/fn_801D11A8.c
    python3 tools/w_smallband_lane.py report
"""
from __future__ import annotations

import argparse
import io
import sqlite3
import sys
import time
from contextlib import redirect_stdout
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work" / "w_smallband"
LIFT = WORK / "lift"
AUTH = WORK / "auth"

SCHEMA = """
create table if not exists w_smallband_unit (
  unit text primary key, module text, bytes int, seq int);
create table if not exists w_smallband_score (
  unit text primary key, bytes int, pct real, exact int, compiler text, flags text,
  src text, residual_class text, note text, ts real);
create table if not exists w_smallband_residual (
  unit text primary key, bytes int, pct real, compiler text, flags text, src text,
  diff_count int, first_diff text, cls text, ts real);
create table if not exists w_smallband_tool (
  tool text, command_exactly_as_run text, input text, expected text, observed text,
  why_it_matters text, workaround_you_used text, severity text, ts real);
"""


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB)
    c.executescript(SCHEMA)
    return c


def band(limit: int, max_bytes: int) -> list[str]:
    c = conn()
    rows = list(c.execute(
        "select module, unit, bytes from queue where bytes<=? order by bytes asc, unit asc",
        (max_bytes,)))
    c.executemany("insert or replace into w_smallband_unit values (?,?,?,?)",
                  [(f"{m}:{u}", m, b, i) for i, (m, u, b) in enumerate(rows)])
    c.commit()
    c.close()
    return [f"{m}:{u}" for m, u, _ in rows[:limit]]


def _lift_one(unit: str) -> dict:
    import relift
    try:
        r = relift.relift_unit(unit, budget=8, keep=True)
    except Exception as exc:  # noqa: BLE001 - one crashing unit must not stop the band
        return {"unit": unit, "src": "", "pct": 0.0, "exact": False, "compiler": "",
                "flags": "", "residual_class": "error", "note": str(exc)[:300]}
    src = r.get("src") or ""
    path = ""
    if src:
        p = LIFT / (unit.replace(":", "__") + ".c")
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(src + "\n")
        path = str(p)
    r["src"] = path
    return r


def cmd_lift(a) -> int:
    units = band(a.limit, a.max_bytes)
    c = conn()
    done = {r[0] for r in c.execute("select unit from w_smallband_score")}
    c.close()
    if a.redo:
        units = units
    else:
        units = [u for u in units if u not in done]
    if not units:
        print("nothing to lift")
        return 0
    print(f"lifting {len(units)} unit(s), jobs={a.jobs}", flush=True)
    from concurrent.futures import ProcessPoolExecutor
    t0 = time.time()
    rows = []
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for i, r in enumerate(pool.map(_lift_one, units, chunksize=1), 1):
            rows.append(r)
            if i % 10 == 0 or i == len(units):
                print(f"  {i}/{len(units)} {time.time() - t0:.0f}s "
                      f"exact={sum(1 for x in rows if x.get('exact'))}", flush=True)
            if len(rows) >= 10:
                _store(rows)
                rows.clear()
    _store(rows)
    print(f"done {time.time() - t0:.0f}s")
    return 0


def _store(rows: list[dict]) -> None:
    c = conn()
    now = time.time()
    c.executemany(
        "insert or replace into w_smallband_score "
        "(unit,bytes,pct,exact,compiler,flags,src,residual_class,note,ts) "
        "values (?,?,?,?,?,?,?,?,?,?)",
        [(r["unit"], int(r.get("bytes") or 0), float(r.get("pct") or 0.0),
          int(bool(r.get("exact"))), r.get("compiler", ""), r.get("flags", ""),
          r.get("src", ""), r.get("residual_class", ""), (r.get("note") or "")[:400], now)
         for r in rows])
    c.commit()
    c.close()


def cmd_asm(a) -> int:
    import match as M
    module, _, stem = a.unit.rpartition(":")
    p = M.unit_paths(module, stem)["asm"]
    print(p.read_text())
    return 0


def cmd_try(a) -> int:
    import insn_diff
    import match as M
    import w_small2_registry as R
    from unit_sections import one, parse_flags
    comp, extras = R.home(a.unit)
    compiler = a.compiler or comp
    flags = parse_flags(a.flags) if a.flags else list(extras)
    flags = M.with_module_flags(a.unit.split(":", 1)[0], flags)
    buf = io.StringIO()
    with redirect_stdout(buf):
        rc = one(a.unit, a.source, compiler, flags, "")
    print(buf.getvalue().strip())
    module, _, stem = a.unit.rpartition(":")
    paths = M.unit_paths(module, stem)
    built = M.build(Path(a.source), Path(paths["obj"]), compiler, flags)
    if not built[0]:
        print(built[1][-800:])
        print(f"recipe: {compiler} {' '.join(flags)}")
        return 1
    d = insn_diff.diff(paths["obj"], paths["retail"], a.limit)
    print(f"text {d['text_pct']:.2f}%  size {d['candidate_bytes']}/{d['retail_bytes']}  "
          f"diff words {d['difference_count']}")
    for row in d["first_differences"]:
        print(f"  {row['offset']:>6}  retail: {row['retail']:<28} cand: {row['candidate']}")
    cls = _classify(d)
    print(f"class: {cls}")
    print(f"recipe: {compiler} {' '.join(flags)}")
    if rc == 0:
        return 0
    c = conn()
    c.execute("insert or replace into w_smallband_residual "
              "(unit,bytes,pct,compiler,flags,src,diff_count,first_diff,cls,ts) "
              "values (?,?,?,?,?,?,?,?,?,?)",
              (a.unit, int(d["retail_bytes"]), float(d["text_pct"]), compiler,
               " ".join(flags), str(a.source), int(d["difference_count"]),
               " | ".join(f"{x['offset']}: {x['retail']} != {x['candidate']}"
                          for x in d["first_differences"][:10]), cls, time.time()))
    c.commit()
    c.close()
    return 1


def _classify(d: dict) -> str:
    if d["candidate_bytes"] != d["retail_bytes"]:
        return "size"
    det = " | ".join(f"{x['retail']} != {x['candidate']}" for x in d["first_differences"])
    if not det:
        return "exact"
    regs = ("r3", "r4", "r5", "r6", "r7", "r8", "r9", "r10", "r11", "r12",
            "r31", "r30", "r29", "r28", "f0", "f1", "f2", "f3")
    import re
    def opnd(s):
        return [t for t in re.findall(r"[rRfF]\d+", s)]
    swapped = all(set(opnd(x["retail"])) - set(opnd(x["candidate"])) or True
                  for x in d["first_differences"])
    if len(d["first_differences"]) <= 3:
        if all(x["retail"].split()[0] == x["candidate"].split()[0]
               for x in d["first_differences"]):
            return "operand"
        return "mnemonic"
    if swapped:
        return "order"
    return "body"


PRIOR_TABLES = [
    # (table, unit expr, pct expr, source expr, extra where)
    ("w_cand_src", "unit", "pct", "src", ""),
    ("w_cgwall_sweep", "unit", "pct", "src_key", "and src_key not like '%%%'"),
    ("w_small3_cand", "unit", "pct", "path", ""),
    ("w_mbsmall_work", "unit", "pct", "src", ""),
    ("w_tool3_mutate", "unit", "pct", "", ""),
    ("w_small2_recipe", "unit", "pct", "", ""),
]


def cmd_prior(a) -> int:
    """Harvest the best body any lane already measured for a band unit.

    Every wave leaves its sources on disk and its score in a table. Re-lifting a unit a
    previous wave already lifted to 90 % throws that work away, so this joins the band to
    the measurement tables and keeps the best row per unit, materialising its source in
    this lane's directory so the hand author starts from the closest body.
    """
    c = conn()
    c.execute("create table if not exists w_smallband_prior "
              "(unit text primary key, bytes int, best_pct real, tbl text, recipe text, src text)")
    band = {r[0]: r[1] for r in c.execute("select unit, bytes from w_smallband_unit")}
    tables = {r[0] for r in c.execute("select name from sqlite_master where type='table'")}
    best: dict[str, tuple] = {}
    for tbl, ucol, pcol, scol, extra in PRIOR_TABLES:
        if tbl not in tables:
            continue
        cols = {d[1] for d in c.execute(f'pragma table_info("{tbl}")')}
        if not {ucol, pcol} <= cols:
            continue
        src_expr = scol if scol and scol in cols else "''"
        rec = "compiler || ' ' || flags" if {"compiler", "flags"} <= cols else "''"
        q = (f'select "{ucol}", "{pcol}", {src_expr}, {rec} from "{tbl}" '
             f'where "{ucol}" like \'%:%\' {extra}')
        for unit, pct, src, recipe in c.execute(q):
            if unit not in band or pct is None:
                continue
            if unit not in best or pct > best[unit][0]:
                best[unit] = (float(pct), tbl, src or "", recipe or "")
        # lift_score_best stores a bare stem; join on the suffix
        if tbl == "lift_score_best":
            continue
    if "lift_score_best" in tables:
        for stem, pct, src, recipe in c.execute(
                "select unit, best_pct, best_src, best_recipe from lift_score_best"):
            for unit in band:
                if unit.endswith(":" + stem) and (unit not in best or pct > best[unit][0]):
                    best[unit] = (float(pct), "lift_score_best", src or "", recipe or "")
    now = time.time()
    rows = []
    for unit, (pct, tbl, src, recipe) in best.items():
        path = ""
        if src and "\n" in src:                      # w_cand_src stores the text itself
            p = AUTH / "prior" / (unit.replace(":", "__") + ".c")
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text(src if src.endswith("\n") else src + "\n")
            path = str(p)
        elif src:
            path = src
        rows.append((unit, band[unit], pct, tbl, recipe, path, now))
    c.executemany("insert or replace into w_smallband_prior values (?,?,?,?,?,?)",
                  [r[:6] for r in rows])
    c.commit()
    print(f"prior rows: {len(rows)} of {len(band)} band units")
    for r in c.execute("select unit, bytes, round(best_pct,2), tbl, src from w_smallband_prior "
                       "where best_pct >= ? order by best_pct desc limit ?", (a.min_pct, a.limit)):
        print(f"  {r[0]:34s} {r[1]:4d} {r[2]:6.2f} {r[3]:18s} {r[4]}")
    c.close()
    return 0


def _try_one(arg) -> dict:
    """Measure one (unit, src) pair against the installer bar and report the residual."""
    unit, src, compiler, flags_json = arg
    import json
    import insn_diff
    import match as M
    from unit_sections import one, parse_flags
    flags = parse_flags(flags_json) if flags_json else []
    module = unit.split(":", 1)[0]
    flags = M.with_module_flags(module, flags)
    buf = io.StringIO()
    with redirect_stdout(buf):
        rc = one(unit, src, compiler, flags, "")
    out = {"unit": unit, "src": src, "compiler": compiler,
           "flags": " ".join(flags), "exact": rc == 0, "pct": 0.0, "size": 0,
           "diff": "", "cls": "", "note": buf.getvalue().strip()[:300]}
    if rc == 0:
        out["pct"] = 100.0
        return out
    mod, _, stem = unit.rpartition(":")
    paths = M.unit_paths(mod, stem)
    built = M.build(Path(src), Path(paths["obj"]), compiler, flags)
    if not built[0]:
        out["cls"] = "nocompile"
        out["note"] = built[1][-300:]
        return out
    d = insn_diff.diff(paths["obj"], paths["retail"], 10)
    out["pct"] = float(d["text_pct"])
    out["size"] = int(d["retail_bytes"])
    out["cls"] = _classify(d)
    out["diff"] = " | ".join(f"{x['offset']}: {x['retail']} != {x['candidate']}"
                             for x in d["first_differences"][:10])
    return out


def cmd_sweep(a) -> int:
    """Re-measure every prior body in the band under its own recipe, in parallel.

    A prior row's percentage was measured by another wave, possibly under a recipe the
    installer will not use.  This re-measures with the registry recipe and keeps the source,
    so a row that is exact here can be submitted as-is and a row that is one word away is
    the hand-authoring queue.
    """
    import os
    os.environ.setdefault("MWCC_TMP", "/tmp/opencode/mwcctmp")
    c = conn()
    q = ("select p.unit, p.src, p.recipe from w_smallband_prior p "
         "join w_smallband_unit u on u.unit=p.unit "
         "where p.src != '' and p.best_pct >= ? and p.unit not in "
         "(select unit from w_smallband_exact) and p.unit not in "
         "(select unit from w_smallband_score where exact=1) "
         "order by u.bytes asc")
    rows = list(c.execute(q, (a.min_pst,)))
    c.close()
    if not rows:
        print("nothing to sweep")
        return 0
    jobs = []
    for unit, src, recipe in rows:
        parts = (recipe or "").split()
        compiler = parts[0] if parts and parts[0].startswith("GC/") else ""
        if not compiler:
            import w_small2_registry as R
            compiler, _ = R.home(unit)
        jobs.append((unit, src, compiler, recipe))
    # a prior recipe column may hold "compiler flags"; strip the compiler token
    jobs = [(u, s, cc, " ".join(r.split()[1:]) if r.split() and r.split()[0] == cc else r)
            for u, s, cc, r in jobs]
    print(f"sweeping {len(jobs)} prior bodies, jobs={a.jobs}", flush=True)
    from concurrent.futures import ProcessPoolExecutor
    res = []
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for r in pool.map(_try_one, jobs, chunksize=1):
            res.append(r)
            mark = "EXACT" if r["exact"] else f"{r['pct']:6.2f}"
            print(f"  {mark} {r['unit']:34s} {r['cls']:8s} {r['diff'][:110]}", flush=True)
    c = conn()
    now = time.time()
    c.executemany(
        "insert or replace into w_smallband_score "
        "(unit,bytes,pct,exact,compiler,flags,src,residual_class,note,ts) "
        "values (?,?,?,?,?,?,?,?,?,?)",
        [(r["unit"], r["size"], r["pct"], int(r["exact"]), r["compiler"], r["flags"],
          r["src"], r["cls"], r["note"], now) for r in res])
    c.executemany(
        "insert or replace into w_smallband_residual "
        "(unit,bytes,pct,compiler,flags,src,diff_count,first_diff,cls,ts) "
        "values (?,?,?,?,?,?,?,?,?,?)",
        [(r["unit"], r["size"], r["pct"], r["compiler"], r["flags"], r["src"],
          0, r["diff"], r["cls"], now) for r in res if not r["exact"]])
    c.commit()
    c.close()
    print(f"exact {sum(1 for r in res if r['exact'])} / {len(res)}")
    return 0


def cmd_ship(a) -> int:
    """Write a manifest of the exact rows this lane has measured and submit it."""
    import json
    import subprocess
    c = conn()
    rows = list(c.execute(
        "select unit, src, compiler, flags from w_smallband_score where exact=1 "
        "and src != '' and unit not in (select unit from w_smallband_exact) "
        "order by bytes desc"))
    c.close()
    if not rows:
        print("no new exact rows")
        return 0
    man = [{"unit": u, "src": s, "compiler": cc, "flags": f.split()}
           for u, s, cc, f in rows]
    p = WORK / "manifest.json"
    p.write_text(json.dumps(man, indent=1))
    c = conn()
    now = time.time()
    c.executemany("insert or replace into w_smallband_exact values (?,?,?,?,?,?,?,?)",
                  [(u, 0, cc, f, s, "submitted", "measured exact by w_smallband", now)
                   for u, s, cc, f in rows])
    c.commit()
    c.close()
    print(f"submitting {len(man)} unit(s)")
    for u, s, cc, f in rows:
        print(f"  {u:34s} {cc} {f}")
    return subprocess.call([sys.executable, "tools/integrate.py", "--submit", str(p),
                            "--wave", "w_smallband"], cwd=str(ROOT))


def cmd_typefix(a) -> int:
    """Repair the declarations m2c left behind, so a unit that 'does not compile' still scores.

    A unit with no compiling body has no measurement at all, and this band was measured as
    'attempted' on bodies that never built.  `m2c_typefix` refuses when no diagnostic class
    matches, so a refusal here is a real statement about the lift, not a silent 0 %.
    """
    import subprocess
    c = conn()
    rows = list(c.execute("select unit, src from w_smallband_typefix where status is null"))
    for unit, src in rows:
        out = WORK / "typefix" / (unit.replace(":", "__") + ".c")
        p = subprocess.run([sys.executable, str(ROOT / "tools" / "m2c_typefix.py"),
                            "--unit", unit, "--src", src, "-o", str(out)],
                           capture_output=True, text=True, cwd=str(ROOT))
        ok = p.returncode == 0
        c.execute("update w_smallband_typefix set status=?, note=?, fixed_src=?, ts=? "
                  "where unit=?",
                  ("fixed" if ok else "refused", (p.stdout + p.stderr)[-300:],
                   str(out) if ok else "", time.time(), unit))
        c.commit()
        print(("OK   " if ok else "no   ") + unit, flush=True)
    print(f"{sum(1 for r in c.execute('select status from w_smallband_typefix') if r[0]=='fixed')}"
          f" of {len(rows) + 0} fixed")
    c.close()
    return 0


def cmd_trysweep(a) -> int:
    """Measure the typefixed bodies (`--table typefix`) or any table of (unit, src, recipe)."""
    import os
    os.environ.setdefault("MWCC_TMP", "/tmp/opencode/mwcctmp")
    c = conn()
    if a.table == "typefix":
        rows = [(u, s, "", "") for u, s in
                c.execute("select unit, fixed_src from w_smallband_typefix where status='fixed'")]
    else:
        rows = list(c.execute(f"select unit, src, '', '' from {a.table} where src != ''"))
    c.close()
    import w_small2_registry as R
    jobs = []
    for row in rows:
        unit, src = row[0], row[1]
        rec = row[2] if len(row) > 2 and row[2] else ""
        parts = rec.split()
        if parts and parts[0].startswith("GC/"):
            compiler, extras = parts[0], " ".join(parts[1:])
        else:
            compiler, e2 = R.home(unit)
            extras = " ".join(e2)
        jobs.append((unit, src, compiler, extras))
    print(f"measuring {len(jobs)} bodies, jobs={a.jobs}", flush=True)
    from concurrent.futures import ProcessPoolExecutor
    res = []
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for r in pool.map(_try_one, jobs, chunksize=1):
            res.append(r)
            mark = "EXACT" if r["exact"] else f"{r['pct']:6.2f}"
            print(f"  {mark} {r['unit']:34s} {r['cls']:8s} {r['diff'][:100]}", flush=True)
    c = conn()
    now = time.time()
    c.executemany(
        "insert or replace into w_smallband_score "
        "(unit,bytes,pct,exact,compiler,flags,src,residual_class,note,ts) "
        "values (?,?,?,?,?,?,?,?,?,?)",
        [(r["unit"], r["size"], r["pct"], int(r["exact"]), r["compiler"], r["flags"],
          r["src"], r["cls"], r["note"], now) for r in res])
    c.executemany(
        "insert or replace into w_smallband_residual "
        "(unit,bytes,pct,compiler,flags,src,diff_count,first_diff,cls,ts) "
        "values (?,?,?,?,?,?,?,?,?,?)",
        [(r["unit"], r["size"], r["pct"], r["compiler"], r["flags"], r["src"], 0,
          r["diff"], r["cls"], now) for r in res if not r["exact"]])
    c.commit()
    c.close()
    print(f"exact {sum(1 for r in res if r['exact'])} / {len(res)}")
    return 0


def cmd_report(a) -> int:
    c = conn()
    total = c.execute("select count(*), sum(bytes) from w_smallband_unit").fetchone()
    att = c.execute("select count(*) from w_smallband_score").fetchone()[0]
    ex = c.execute("select count(*), sum(bytes) from w_smallband_score where exact=1").fetchone()
    print(f"band {total[0]} units / {total[1]} B; attempted {att}; exact {ex[0]} "
          f"({ex[1] or 0} B)")
    print("-- by residual class")
    for r in c.execute("select residual_class, count(*), avg(pct), max(pct) "
                       "from w_smallband_score group by 1 order by 2 desc"):
        print(f"  {r[0]:24s} {r[1]:4d}  avg {r[2]:6.2f}  max {r[3]:6.2f}")
    print("-- best unclosed (pct desc, 40)")
    for r in c.execute("select unit, bytes, pct, residual_class, src from w_smallband_score "
                       "where exact=0 order by pct desc limit 40"):
        print(f"  {r[0]:34s} {r[1]:4d} {r[2]:6.2f} {r[3]:12s} {r[4]}")
    c.close()
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("lift")
    p.add_argument("--jobs", type=int, default=8)
    p.add_argument("--limit", type=int, default=100000)
    p.add_argument("--max-bytes", type=int, default=256)
    p.add_argument("--redo", action="store_true")
    p.set_defaults(fn=cmd_lift)
    p = sub.add_parser("asm")
    p.add_argument("unit")
    p.set_defaults(fn=cmd_asm)
    p = sub.add_parser("try")
    p.add_argument("unit")
    p.add_argument("source")
    p.add_argument("--compiler", default=None)
    p.add_argument("--flags", default="")
    p.add_argument("--limit", type=int, default=12)
    p.set_defaults(fn=cmd_try)
    sub.add_parser("report").set_defaults(fn=cmd_report)
    p = sub.add_parser("prior")
    p.add_argument("--min-pct", type=float, default=0.0)
    p.add_argument("--limit", type=int, default=60)
    p.set_defaults(fn=cmd_prior)
    p = sub.add_parser("sweep")
    p.add_argument("--min-pst", type=float, default=60.0,
                   help="only prior bodies at or above this percentage")
    p.add_argument("--jobs", type=int, default=6)
    p.set_defaults(fn=cmd_sweep)
    sub.add_parser("ship").set_defaults(fn=cmd_ship)
    sub.add_parser("typefix").set_defaults(fn=cmd_typefix)
    p = sub.add_parser("trysweep")
    p.add_argument("--table", default="typefix")
    p.add_argument("--jobs", type=int, default=6)
    p.set_defaults(fn=cmd_trysweep)
    a = ap.parse_args(argv)
    return a.fn(a)


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
