#!/usr/bin/env python3
"""Measure what `m2c_repair.py` actually buys on the units that never produced an object.

`w_extab_ledger` recorded 303 units as `compile-failed`: mwcc refused the body, so no
object existed to score.  A compile failure is not a fact about the unit - it is a fact about
the decompiler's declaration side - so this tool takes those bodies, runs the repair rules,
compiles the result and records the *shape* of what comes out.  The question is not "does it
compile now" alone; a repaired body that compiles and aligns 12 % of its mnemonics is still
not a body a lane can finish.

    before   compilable units, from w_extab_ledger's own verdict
    after    repaired units that produce an object
    shape    of the repaired objects: >=95, 75-95, <75 (insn_seq mnemonic LCS)
    wall     first compiler error for every unit the rules cannot repair

    python3 tools/m2c_repair_census.py --run --jobs 5
    python3 tools/m2c_repair_census.py --report

Writes `w_dissolve_repair` (one row per unit) and `w_dissolve_repair_class` (the rollup).
"""
from __future__ import annotations

import argparse
import os
import re
import sqlite3
import sys
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import insn_seq as S  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
HOME = ROOT / "scratch" / "work" / "w_dissolve" / "repair"

DDL = """
CREATE TABLE IF NOT EXISTS w_dissolve_repair (
  unit TEXT PRIMARY KEY,
  bytes INTEGER NOT NULL DEFAULT 0,
  compiled_before INTEGER NOT NULL DEFAULT 0,
  compiled_after INTEGER NOT NULL DEFAULT 0,
  shape REAL NOT NULL DEFAULT 0,
  pct_pos REAL NOT NULL DEFAULT 0,
  cls TEXT NOT NULL DEFAULT '',
  rules TEXT NOT NULL DEFAULT '',
  wall TEXT NOT NULL DEFAULT '',
  compiler TEXT NOT NULL DEFAULT '',
  flags TEXT NOT NULL DEFAULT '',
  ts REAL NOT NULL);
CREATE TABLE IF NOT EXISTS w_dissolve_repair_class (
  cls TEXT PRIMARY KEY, units INTEGER NOT NULL, bytes INTEGER NOT NULL, ts REAL NOT NULL);
"""


def db() -> sqlite3.Connection:
    return sqlite3.connect(DB, timeout=120)


def _flags(raw: str) -> list[str]:
    import unit_sections as U  # noqa: PLC0415
    return list(U.parse_flags(raw or "") or [])


def _boot(tmp: str) -> None:
    os.environ["MWCC_TMP"] = tmp


def _err_class(log: str) -> str:
    """Name the wall in the compiler's own words, collapsed to one stable token.

    mwcc prints `#    150: <source>`, then `#   Error:  ^^^` on the *next* line, and the
    actual diagnostic on the line after that.  Reading the `Error:` line itself returns the
    caret column, which is how an earlier version of this census labelled 294 units `^`.
    """
    lines = [(ln or "").replace("\t", " ").rstrip() for ln in (log or "").splitlines()]
    msg = ""
    for i, ln in enumerate(lines):
        if re.search(r"\bError:", ln):
            nxt = ""
            for cand in lines[i + 1:i + 4]:
                nxt = cand.lstrip("# ").strip()
                if nxt and set(nxt) - set("^ "):
                    break
            msg = nxt or ln.split("Error:", 1)[-1].strip()
            break
    if not msg:
        msg = (lines[-1] if lines else "").strip()
    msg = msg[:90]
    for name, pat in (
        ("undefined-identifier", r"undefined identifier"),
        ("pointer-array-required", r"pointer/array required"),
        ("implicit-conversion", r"illegal implicit conversion"),
        ("illegal-operand", r"illegal operand"),
        ("non-function-call", r"call of non-function"),
        ("unset-register", r"unset register"),
        ("type-mismatch", r"type mismatch"),
        ("syntax", r"syntax error|';' expected|expected"),
    ):
        if re.search(pat, msg):
            return name
    return msg or "unknown"


def _job(spec: dict) -> dict:
    import m2c_repair  # noqa: PLC0415
    unit = spec["unit"]
    work = HOME / unit.replace(":", "__")
    work.parent.mkdir(parents=True, exist_ok=True)
    text = spec["src"]
    compiler = spec["compiler"] or "GC/1.3"
    flags = M.with_module_flags(spec["module"], _flags(spec["flags"]))
    try:
        fixed, rules = m2c_repair.repair(text, compiler, flags, work)
    except Exception as exc:  # noqa: BLE001
        return {**spec, "compiled_after": 0, "shape": 0.0, "pct_pos": 0.0,
                "cls": "repair-exception", "rules": "", "wall": str(exc)[:180]}
    src = work.with_suffix(".fixed.c")
    src.write_text(fixed)
    obj = work.with_suffix(".fixed.o")
    ok, log, _used = M.build_like_install(src, obj, compiler, flags,
                                          M.unit_paths(spec["module"], spec["unit"])["retail"])
    if not ok:
        return {**spec, "compiled_after": 0, "shape": 0.0, "pct_pos": 0.0,
                "cls": "not-repaired", "rules": ",".join(rules),
                "wall": _err_class(log), "compiler": compiler, "flags": " ".join(flags)}
    score = M.score(spec["module"], spec["unit"], obj)
    try:
        seq = S.compare(obj, M.unit_paths(spec["module"], spec["unit"])["retail"])
    except Exception:  # noqa: BLE001
        seq = {"shape_ratio": 0.0}
    shape = float(seq.get("shape_ratio") or 0.0)
    cls = ("repaired shape>=95" if shape >= 95 else
           "repaired shape 75-95" if shape >= 75 else "repaired shape<75")
    return {**spec, "compiled_after": 1, "shape": shape,
            "pct_pos": float(score.get("pct") or 0.0), "cls": cls,
            "rules": ",".join(rules), "wall": "", "compiler": compiler,
            "flags": " ".join(flags)}


COLUMNS = ("unit", "bytes", "compiled_before", "compiled_after", "shape", "pct_pos",
           "cls", "rules", "wall", "compiler", "flags")


def store(rows: list[dict]) -> None:
    if not rows:
        return
    c = db()
    now = time.time()
    c.executemany(
        "INSERT OR REPLACE INTO w_dissolve_repair (" + ",".join(COLUMNS) + ",ts) VALUES ("
        + ",".join("?" for _ in COLUMNS) + ",?)",
        [tuple(r.get(k, 0) for k in COLUMNS) + (now,) for r in rows])
    c.commit()
    c.close()


def _rollup() -> list[tuple[str, int, int]]:
    c = db()
    rows = list(c.execute(
        "SELECT cls, COUNT(*), SUM(bytes) FROM w_dissolve_repair GROUP BY cls ORDER BY 2 DESC"))
    c.execute("DELETE FROM w_dissolve_repair_class")
    now = time.time()
    c.executemany("INSERT INTO w_dissolve_repair_class VALUES (?,?,?,?)",
                  [(a, b, d or 0, now) for a, b, d in rows])
    c.commit()
    c.close()
    return rows


def run(args) -> int:
    c = db()
    c.executescript(DDL)
    rows = list(c.execute(
        "SELECT e.unit, e.bytes, c.src, c.compiler, c.flags FROM w_extab_ledger e "
        "JOIN w_cand_src c ON c.unit=e.unit WHERE e.verdict='compile-failed' "
        "GROUP BY e.unit"))
    c.close()
    specs = []
    for unit, nbytes, src, compiler, flags in rows:
        module, _, stem = unit.partition(":")
        specs.append({"module": module, "unit": unit, "bytes": nbytes, "src": src,
                      "compiler": compiler, "flags": flags, "compiled_before": 0})
    if args.unit:
        specs = [s for s in specs if s["unit"] == args.unit]
    print(f"repairing {len(specs)} compile-failed unit(s)", file=sys.stderr)
    HOME.mkdir(parents=True, exist_ok=True)
    t0 = time.time()
    done = 0
    batch: list[dict] = []
    with ProcessPoolExecutor(max_workers=args.jobs, initializer=_boot,
                             initargs=(str(HOME / "tmp"),)) as pool:
        for r in pool.map(_job, specs, chunksize=1):
            batch.append(r)
            done += 1
            if len(batch) >= 15:
                store(batch)
                batch.clear()
            if done % 50 == 0 or done == len(specs):
                print(f"  {done}/{len(specs)}  {time.time() - t0:.0f}s", file=sys.stderr)
        store(batch)
    out = _rollup()
    total = sum(n for _, n, _ in out)
    print(f"before compilable: 0  after compilable: "
          f"{sum(n for cls, n, _ in out if cls.startswith('repaired'))} of {total}")
    print("class                     units     bytes")
    for cls, n, b in out:
        print(f"{cls:24s} {n:6d} {b:10d}")
    print("\nwalls (not repaired):")
    c = db()
    for wall, n, b in c.execute(
            "SELECT wall, COUNT(*), SUM(bytes) FROM w_dissolve_repair "
            "WHERE compiled_after=0 GROUP BY wall ORDER BY 2 DESC"):
        print(f"  {wall:26s} {n:4d} {b:8d}")
    c.close()
    return 0


def report() -> int:
    c = db()
    rows = list(c.execute("SELECT cls,units,bytes FROM w_dissolve_repair_class ORDER BY units DESC"))
    if not rows:
        print("no rows - run --run first")
        return 1
    for cls, n, b in rows:
        print(f"{cls:24s} {n:6d} {b:10d}")
    print("\nrules applied (top 12):")
    for rules, n in c.execute(
            "SELECT rules, COUNT(*) FROM w_dissolve_repair WHERE compiled_after=1 "
            "GROUP BY rules ORDER BY 2 DESC LIMIT 12"):
        print(f"  {n:4d}  {rules[:110]}")
    c.close()
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--run", action="store_true")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--unit", default=None)
    ap.add_argument("--jobs", type=int, default=max(2, (os.cpu_count() or 4) // 2))
    a = ap.parse_args(argv)
    if a.run:
        return run(a)
    if a.report:
        return report()
    ap.print_help()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
