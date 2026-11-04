#!/usr/bin/env python3
"""Mechanical lever sweep over the units a wall already has compiling sources for.

For every unit it tries a fixed lattice of *cheap* levers - inline `#pragma optimization_level`
values and mwcc `-opt` tokens - and records the text percent each one reaches. The point is
not to guess: a wall that survives the pragma axis is a wall about the body, and one that
falls to a token is a delivery.

    python3 tools/w_tempreg_levers.py --units "a,b" --jobs 3
    python3 tools/w_tempreg_levers.py --min-pct 86 --jobs 3

Results go to /var/tmp/w_tempreg/levers.db; the repository is only read.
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

DB = Path("/var/tmp/w_tempreg/levers.db")
LOCK = threading.Lock()

LEVERS: list[tuple[str, str, list[str]]] = []
for tok in ("nopeephole", "nocse", "nopropagation", "nolifetimes", "nodeadcode",
            "nodeadstore", "noloop", "nostrength", "dead", "lifetimes",
            "nodead", "cse", "level=0", "level=1", "level=2", "level=3"):
    LEVERS.append((f"opt_{tok}", "", ["-opt", tok]))
LEVERS.append(("opt_nocse_nolife", "", ["-opt", "nocse,nolifetimes"]))
LEVERS.append(("opt_nolife_nopeep", "", ["-opt", "nolifetimes,nopeephole"]))
LEVERS.append(("sched_off", "", ["-schedule", "off"]))
LEVERS.append(("o3p", "", []))
LEVERS.append(("o2p", "", []))


def schema(conn):
    conn.executescript("""
create table if not exists lever (
  unit text, lever text, pct real, n int, built int, note text,
  primary key (unit, lever));
""")


def run(unit: str, src: Path, compiler: str, flags: list[str], rows_out, conn):
    module, _, stem = unit.rpartition(":")
    retail = M.unit_paths(module, stem)["retail"]
    base = src.read_text()
    for name, prefix, extra in LEVERS:
        text = (prefix + base) if prefix else base
        if name == "o3p":
            extra = ["-O3,p"] + [f for f in flags if f != "-O4,p"]
        elif name == "o2p":
            extra = ["-O2,p"] + [f for f in flags if f != "-O4,p"]
        d = Path(tempfile.mkdtemp(prefix="wtrl-"))
        c = d / f"{stem}{src.suffix}"
        c.write_text(text)
        obj = d / f"{stem}.o"
        allflags = extra if name in ("o3p", "o2p") else flags + extra
        ok, log, used = M.build_like_install(c, obj, compiler, allflags, retail)
        rec = (unit, name, 0.0, 0, 0, "")
        if not ok:
            rec = (unit, name, 0.0, 0, 0, log[-200:].replace("\n", " "))
        else:
            diff = insn_diff.diff(obj, retail, limit=400)
            rec = (unit, name, diff["text_pct"], diff["difference_count"], 1, "")
        with LOCK:
            conn.execute("insert or replace into lever values (?,?,?,?,?,?)", rec)
            conn.commit()
        if rec[2] >= 100.0:
            print(f"HIT {unit} {name}", file=sys.stderr)
        if rec[2] >= 99.0:
            rows_out.append((unit, name, rec[2], rec[3]))


def main(argv) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="")
    ap.add_argument("--min-pct", type=float, default=86.0)
    ap.add_argument("--jobs", type=int, default=3)
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB, check_same_thread=False)
    conn.execute("pragma journal_mode=wal")
    schema(conn)
    src_db = sqlite3.connect("/var/tmp/w_tempreg/w.db")
    if a.units:
        want = [u for u in a.units.split(",") if u]
        q = "select unit,src,compiler,flags from unit where unit in (%s)" % ",".join("?" * len(want))
        rows = src_db.execute(q, want).fetchall()
    else:
        rows = src_db.execute(
            "select unit,src,compiler,flags from unit where built=1 and cand_pct>=? "
            "order by bytes desc", (a.min_pct,)).fetchall()
    out: list = []
    def work(row):
        unit, src, comp, flags = row
        try:
            run(unit, Path(src), comp, flags.split(), out, conn)
        except Exception as exc:  # noqa: BLE001
            print(f"{unit}: {exc}", file=sys.stderr)
        print(f"{unit} done", file=sys.stderr)
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        list(ex.map(work, rows))
    print(json.dumps(sorted(out, key=lambda r: -r[2])[:40], indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
