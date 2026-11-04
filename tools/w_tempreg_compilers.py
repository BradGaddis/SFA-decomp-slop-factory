#!/usr/bin/env python3
"""Compiler-order sweep: every installed GC build against one candidate, same body.

The wall's recorded `compiler` is a hint from an earlier wave, not a measurement of the
unit. A one-register residual is exactly the kind of difference that changes between two
adjacent GC builds (1.3 vs 1.3.2 vs 1.3.2r are three distinct allocators), so the honest
first question about a near-miss is "was this body ever measured under every compiler".

    python3 tools/w_tempreg_compilers.py --min-pct 86 --jobs 3
    python3 tools/w_tempreg_compilers.py --units "m4:fn_8_37AC" --jobs 3

Rows land in /var/tmp/w_tempreg/cc.db as (unit, compiler, pct, n_diff, size_ok).
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import tempfile
import threading
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff  # noqa: E402

DB = Path("/var/tmp/w_tempreg/cc.db")
LOCK = threading.Lock()


def compilers() -> list[str]:
    out = []
    for fam in ("GC", "Wii"):
        d = M.COMPILERS / fam
        if not d.is_dir():
            continue
        for sub in sorted(d.iterdir()):
            if (sub / "mwcceppc.exe").is_file():
                out.append(f"{fam}/{sub.name}")
    return out


def main(argv) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="")
    ap.add_argument("--min-pct", type=float, default=86.0)
    ap.add_argument("--jobs", type=int, default=3)
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB, check_same_thread=False)
    conn.execute("pragma journal_mode=wal")
    conn.executescript("""
create table if not exists cc (
  unit text, compiler text, pct real, n_diff int, size_ok int, built int,
  primary key (unit, compiler));
""")
    src_db = sqlite3.connect("/var/tmp/w_tempreg/w.db")
    if a.units:
        want = [u for u in a.units.split(",") if u]
        q = "select unit,src,flags from unit where unit in (%s)" % ",".join("?" * len(want))
        rows = src_db.execute(q, want).fetchall()
    else:
        rows = src_db.execute(
            "select unit,src,flags from unit where built=1 and cand_pct>=? "
            "order by bytes desc", (a.min_pct,)).fetchall()
    comps = compilers()
    best: list = []

    def work(row):
        unit, src, flags = row
        module, _, stem = unit.rpartition(":")
        retail = M.unit_paths(module, stem)["retail"]
        text = Path(src).read_text()
        for comp in comps:
            d = Path(tempfile.mkdtemp(prefix="wtrc-"))
            c = d / f"{stem}{Path(src).suffix}"
            c.write_text(text)
            obj = d / f"{stem}.o"
            try:
                ok, log, used = M.build_like_install(c, obj, comp, flags.split(), retail)
            except Exception:  # noqa: BLE001 - a missing/broken build is not a result
                ok = False
            rec = (unit, comp, 0.0, 0, 0, 0)
            if ok:
                diff = insn_diff.diff(obj, retail, limit=400)
                rec = (unit, comp, diff["text_pct"], diff["difference_count"],
                       int(diff["size_match"]), 1)
                if rec[2] >= 99.0:
                    with LOCK:
                        best.append((unit, comp, rec[2], rec[3]))
                        print(f"BEST {unit} {comp} {rec[2]:.2f} n={rec[3]}", file=sys.stderr)
            with LOCK:
                conn.execute("insert or replace into cc values (?,?,?,?,?,?)", rec)
                conn.commit()
        print(f"{unit} done", file=sys.stderr)

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        list(ex.map(work, rows))
    print(json.dumps(sorted(best, key=lambda r: -r[2])[:60], indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
