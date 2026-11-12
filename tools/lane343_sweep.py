#!/usr/bin/env python3
"""Iterate m2c_repair + m2c_typefix over lane343 units, recording compile status.

Re-runs the sweep after tool edits so a rule change can be checked against the real
bodies. Writes to `w_lane343_sweep`. Reads candidate bodies via cand_store; resolves the
recipe from wall_atlas_unit (best_compiler/best_flags) then the candidate row.

    python3 tools/lane343_sweep.py [--only m4:fn_8_16BE0 ...] [--jobs N]
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"
HOME = ROOT / "scratch" / "work" / "w_lane343" / "sweep_out"

DDL = """
CREATE TABLE IF NOT EXISTS w_lane343_sweep (
  unit TEXT PRIMARY KEY,
  compiled INTEGER NOT NULL DEFAULT 0,
  rules TEXT NOT NULL DEFAULT '',
  typefix TEXT NOT NULL DEFAULT '',
  wall TEXT NOT NULL DEFAULT '',
  errline INTEGER,
  compiler TEXT NOT NULL DEFAULT '',
  flags TEXT NOT NULL DEFAULT '',
  src TEXT NOT NULL DEFAULT '',
  ts REAL NOT NULL);
"""


def db() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=120)
    c.execute("PRAGMA busy_timeout=120000")
    return c


def _parse_flags(raw) -> list[str]:
    if raw is None:
        return []
    if isinstance(raw, list):
        return [str(x) for x in raw]
    s = str(raw)
    if not s.strip():
        return []
    try:
        p = json.loads(s)
        if isinstance(p, list):
            return [str(x) for x in p]
    except Exception:
        pass
    import shlex
    return shlex.split(s)


def _units(only) -> list[str]:
    c = db()
    if only:
        rows = [(u,) for u in only]
    else:
        rows = c.execute(
            "SELECT unit FROM lane_claim WHERE lane='lane343' ORDER BY unit").fetchall()
    c.close()
    return [r[0] for r in rows]


def _recipe(unit: str, row: dict) -> tuple[str, list[str]]:
    c = db()
    full = unit
    wa = c.execute(
        "SELECT best_compiler, best_flags FROM wall_atlas_unit WHERE module||':'||unit=?",
        (full,)).fetchone()
    c.close()
    comp = None
    flags = None
    if wa and wa[0]:
        comp = wa[0]
        flags = _parse_flags(wa[1])
    if not comp:
        comp = row.get("compiler")
        flags = _parse_flags(row.get("flags"))
    if not comp:
        mod, _, nm = unit.partition(":")
        import match as M
        comp = "GC/1.3"
        flags = M.default_flags(mod)
    return comp or "GC/1.3", list(flags or [])


def _job(spec: dict) -> dict:
    import m2c_repair
    import m2c_typefix
    unit = spec["unit"]
    text = spec["src"]
    compiler = spec["compiler"]
    flags = spec["flags"]
    work = HOME / unit.replace(":", "__")
    work.parent.mkdir(parents=True, exist_ok=True)
    suffix = spec.get("suffix") or ".c"
    if suffix not in (".c", ".cp", ".cpp", ".cc"):
        suffix = ".c"
    out = {"unit": unit, "compiler": compiler, "flags": " ".join(flags)}
    try:
        repaired, rules = m2c_repair.repair(text, compiler, flags, work / f"repair{suffix}")
    except Exception as exc:
        out.update(compiled=0, rules="", typefix="", wall=f"repair-exception: {exc}"[:200])
        return out
    try:
        fixed, applied, why = m2c_typefix.fix(repaired, unit, work,
                                              compiler=compiler, flags=flags, suffix=suffix)
    except Exception as exc:
        out.update(compiled=0, rules=",".join(rules), typefix="",
                   wall=f"typefix-exception: {exc}"[:200])
        return out
    if not why:
        src = work / f"fixed{suffix}"
        src.write_text(fixed)
        out.update(compiled=1, rules=",".join(rules),
                   typefix=",".join(a.split("@")[0] for a in applied),
                   wall="", src=str(src))
        return out
    errs = m2c_typefix.compile_errors(fixed, unit, work, compiler, flags, suffix)
    line, msg = errs[0] if errs else (None, why)
    out.update(compiled=0, rules=",".join(rules),
               typefix=",".join(a.split("@")[0] for a in applied),
               wall=f"{line}: {msg.strip()[:160]}", errline=line)
    src = work / f"broken{suffix}"
    src.write_text(fixed)
    out["src"] = str(src)
    return out


def run(args) -> int:
    c = db()
    c.executescript(DDL)
    units = _units(args.only)
    c.close()
    import cand_store
    specs = []
    missing = []
    for unit in units:
        rows = cand_store.get(unit, min_pct=0.0)
        if not rows:
            missing.append(unit)
            continue

        def key(r):
            return ((r.get("size_equal") is True), (r.get("folded_exact") is not None),
                    (r.get("folded_exact") or -1), (r.get("pct") or -1))
        rows.sort(key=key, reverse=True)
        row = rows[0]
        comp, flags = _recipe(unit, row)
        specs.append({"unit": unit, "src": row["src"], "compiler": comp, "flags": flags,
                      "suffix": row.get("suffix") or ".c"})
    HOME.mkdir(parents=True, exist_ok=True)
    from concurrent.futures import ProcessPoolExecutor
    results = []
    t0 = time.time()
    with ProcessPoolExecutor(max_workers=args.jobs) as pool:
        for i, r in enumerate(pool.map(_job, specs, chunksize=1)):
            results.append(r)
            done = sum(1 for x in results if x.get("compiled"))
            print(f"  {i+1}/{len(specs)} compiled={done} {time.time()-t0:.0f}s",
                  file=sys.stderr)
    c = db()
    now = time.time()
    for r in results:
        c.execute(
            "INSERT OR REPLACE INTO w_lane343_sweep "
            "(unit,compiled,rules,typefix,wall,errline,compiler,flags,src,ts) "
            "VALUES (?,?,?,?,?,?,?,?,?,?)",
            (r["unit"], r.get("compiled", 0), r.get("rules", ""), r.get("typefix", ""),
             r.get("wall", ""), r.get("errline"), r.get("compiler", ""),
             r.get("flags", ""), r.get("src", ""), now))
    for u in missing:
        c.execute(
            "INSERT OR REPLACE INTO w_lane343_sweep "
            "(unit,compiled,rules,typefix,wall,errline,compiler,flags,src,ts) "
            "VALUES (?,0,'','','no stored body','','','','',?)", (u, now))
    c.commit()
    c.close()
    print(f"\ncompiled {sum(1 for r in results if r.get('compiled'))}/{len(specs)}")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--only", nargs="*", default=[])
    ap.add_argument("--jobs", type=int, default=max(2, (os.cpu_count() or 4) // 2))
    return run(ap.parse_args(argv))


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
