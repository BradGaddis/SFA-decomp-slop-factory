#!/usr/bin/env python3
"""Sweep a range of units through the lift/compile/score loop.

    python3 tools/sweep.py --module main --max-size 256 --limit 200
    python3 tools/sweep.py --module main --all --limit 0
    python3 tools/sweep.py --module m4 --min-funcs 1 --max-funcs 1

Every attempt is recorded in the project database. Units that score 100% are
promoted to src/GF7E01/<unit>.c (or src/GF7E01/<module>/<unit>.c), which is what
configure.py discovers; the build then links the C object in place of the split
assembly. Everything else stays in build/scratch/lift for repair.
"""
from __future__ import annotations

import argparse
import json
import shutil
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
from db import connect, init  # noqa: E402

LIFT = ROOT / "build" / "scratch" / "lift"


def select(conn, args) -> list[sqlite3.Row]:
    q = ("SELECT name, module, text_size, functions FROM unit "
         "WHERE module=? AND status!='matched'")
    params: list = [args.module]
    if not args.all:
        q += " AND text_size<=? AND text_size>=?"
        params += [args.max_size, args.min_size]
    q += " AND functions>=? AND functions<=?"
    params += [args.min_funcs, args.max_funcs]
    q += " ORDER BY text_size ASC"
    if args.limit:
        q += f" LIMIT {args.limit}"
    return conn.execute(q, params).fetchall()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="main")
    ap.add_argument("--max-size", type=int, default=512)
    ap.add_argument("--min-size", type=int, default=1)
    ap.add_argument("--min-funcs", type=int, default=1)
    ap.add_argument("--max-funcs", type=int, default=1000)
    ap.add_argument("--limit", type=int, default=100)
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--compiler", default="GC/2.6")
    ap.add_argument("--compiler-sweep", action="store_true",
                    help="try the other pinned compilers when a unit compiles but does not match")
    ap.add_argument("--promote", action="store_true", default=True)
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args(argv)

    conn = connect()
    init(conn)
    units = select(conn, args)
    print(f"{len(units)} units selected ({args.module})")
    LIFT.mkdir(parents=True, exist_ok=True)

    matched = 0
    failed_compile = 0
    matched_bytes = 0
    t0 = time.time()
    for i, row in enumerate(units, 1):
        unit, module = row["name"], row["module"]
        cpath = LIFT / f"{module}__{unit}.c"
        try:
            M.lift(module, unit, cpath)
        except SystemExit:
            conn.execute("UPDATE unit SET notes='m2c failed' WHERE module=? AND name=?",
                         (module, unit))
            conn.commit()
            continue
        if not cpath.is_file():
            continue
        obj = LIFT / f"{module}__{unit}.o"
        ok, log = M.build(cpath, obj, args.compiler)
        if not ok:
            failed_compile += 1
            M.record({"unit": unit, "module": module, "pct": 0.0, "ok": False,
                      "why": "compile: " + log.strip().splitlines()[-1][:120]
                      if log.strip() else "compile failed"}, "sweep", args.compiler,
                     source=cpath, compiler=args.compiler)
            continue
        r = M.score(module, unit, obj)
        M.record(r, "sweep", args.compiler, source=cpath, compiler=args.compiler)
        used_compiler = args.compiler
        if not r["ok"] and args.compiler_sweep:
            # The source compiled; the remaining difference may be a toolchain
            # difference rather than a source difference. Try the other pinned
            # CodeWarrior versions before parking the unit.
            for ver in M.MW_VERSIONS:
                if ver == args.compiler:
                    continue
                alt = LIFT / f"{module}__{unit}.{ver.replace('/', '_')}.o"
                ok2, _ = M.build(cpath, alt, ver)
                if not ok2:
                    continue
                r2 = M.score(module, unit, alt)
                if r2["pct"] > r["pct"]:
                    r = r2
                    obj = alt
                    used_compiler = ver
                if r2["ok"]:
                    break
            M.record(r, "sweep-compiler", used_compiler, source=cpath,
                     compiler=used_compiler)
        if r["ok"]:
            matched += 1
            matched_bytes += row["text_size"]
            if args.promote and not args.dry_run:
                dest = M.SRC / "GF7E01" / (unit + ".c") if module == "main" else M.SRC / "GF7E01" / module / (unit + ".c")
                dest.parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(cpath, dest)
                if used_compiler != "GC/2.6":
                    # The unit only matches with a non-default compiler: record
                    # it so configure.py can register the right mw_version.
                    versions = LIFT / "compilers.json"
                    data = json.loads(versions.read_text()) if versions.is_file() else {}
                    data[f"{module}/{unit}"] = used_compiler
                    versions.write_text(json.dumps(data, indent=2, sort_keys=True) + "\n")
        if i % 25 == 0:
            print(f"[{i}/{len(units)}] matched={matched} "
                  f"({time.time()-t0:.1f}s)", flush=True)
    print(f"done: {len(units)} tried, {matched} matched, "
          f"{failed_compile} compile failures, {matched_bytes} text bytes, "
          f"{time.time()-t0:.1f}s")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
