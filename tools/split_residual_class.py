#!/usr/bin/env python3
"""Classify the relocation shape of units whose `.text` is already byte-exact.

`reloc_class` (the MCP lane) is the interactive version of this, but it records an
attempt in the project database on every call, and during a drain that write is the
one thing that fails (`database is locked`) after the compile has already succeeded.
This driver does the same measurement without touching `attempt`, so a lane can
classify a batch while an install holds the writer lock, and stores the result in
`split_residual` with a busy timeout instead of failing the whole run.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import reloclass  # noqa: E402
import split_prior_sweep as S  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"


def classify(unit: dict) -> dict:
    module, name = unit["module"], unit["unit"]
    paths = M.unit_paths(module, name)
    retail = Path(paths["retail"])
    src = Path(unit["src"])
    obj = Path("/var/tmp/w_new2/cls") / f"{module}__{name}" / f"{os_pid()}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log, used = M.build_like_install(src, obj, unit["compiler"],
                                         unit["flags"].split(), retail)
    if not ok or not obj.is_file():
        return {**unit, "pct": None, "classes": ["nobuild"],
                "notes": [(log or "").strip().splitlines()[-1:][0][:160]
                          if log else ""]}
    S.post_chain(obj, retail)
    sc = M.score(module, name, obj, retail)
    cl, notes = reloclass.classify(obj, retail)
    return {**unit, "pct": sc["pct"], "ok": bool(sc["ok"]),
            "reloc_equal": sc.get("reloc_equal"),
            "extra_sections": sc.get("extra_sections"),
            "classes": cl, "notes": notes}


def os_pid() -> int:
    import os  # noqa: PLC0415
    return os.getpid()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--min-pct", type=float, default=99.0)
    ap.add_argument("--out", default="")
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB, timeout=120)
    rows = conn.execute(
        "select module, unit, bytes, compiler, flags, src from split_sweep "
        "where ok=0 and pct>=? order by bytes desc", (a.min_pct,)).fetchall()
    conn.execute("create table if not exists split_residual("
                 "unit text, module text, bytes int, pct real, src text, "
                 "classes text, notes text, ts real, primary key(module,unit))")
    out = []
    for module, unit, nbytes, compiler, flags, src in rows:
        r = classify({"module": module, "unit": unit, "bytes": nbytes,
                      "compiler": compiler, "flags": flags, "src": src})
        out.append(r)
        print(f"{unit:22s} {nbytes:5d}B pct={r['pct']} extra={r.get('extra_sections')} "
              f"{r['classes']} {r['notes'][:2]}")
        conn.execute("insert or replace into split_residual values (?,?,?,?,?,?,?,?)",
                     (unit, module, nbytes, r["pct"], src, ";".join(r["classes"]),
                      " | ".join(r["notes"])[:400], time.time()))
        conn.commit()
    conn.close()
    if a.out:
        Path(a.out).write_text(json.dumps(out, indent=1, default=str) + "\n")
    print(json.dumps({"classified": len(out),
                      "classes": sorted({c for r in out for c in r["classes"]})}))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
