#!/usr/bin/env python3
"""Rank the wall's units by how *edit-shaped* their residual is.

A word-aligned score says "2 words wrong"; a sequence alignment says "one instruction is
missing" or "one operand differs". Those are different jobs: a missing instruction is a
missing statement (fixable), a substituted register is color (the wall).

    python3 tools/w_tempreg_editrank.py --jobs 3 --min 0
    python3 tools/w_tempreg_editrank.py --unit m4:fn_8_37AC

Rows go to /var/tmp/w_tempreg/edit.db: one row per unit plus the edit script itself.
"""
from __future__ import annotations

import argparse
import difflib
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

DB = Path("/var/tmp/w_tempreg/edit.db")
LOCK = threading.Lock()


def main(argv) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="")
    ap.add_argument("--min-pct", type=float, default=0.0)
    ap.add_argument("--jobs", type=int, default=3)
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB, check_same_thread=False)
    conn.execute("pragma journal_mode=wal")
    conn.executescript("""
create table if not exists edit (unit text primary key, bytes int, pct real,
  blocks int, edited int, script text);
""")
    src_db = sqlite3.connect("/var/tmp/w_tempreg/w.db")
    if a.units:
        want = [u for u in a.units.split(",") if u]
        q = "select unit,src,compiler,flags,bytes from unit where unit in (%s)" % ",".join("?" * len(want))
        rows = src_db.execute(q, want).fetchall()
    else:
        rows = src_db.execute(
            "select unit,src,compiler,flags,bytes from unit where built=1 and cand_pct>=? "
            "order by bytes desc", (a.min_pct,)).fetchall()

    def work(row):
        unit, src, comp, flags, nbytes = row
        module, _, stem = unit.rpartition(":")
        retail = M.unit_paths(module, stem)["retail"]
        d = Path(tempfile.mkdtemp(prefix="wtre-"))
        c = d / f"{stem}{Path(src).suffix}"
        c.write_text(Path(src).read_text())
        obj = d / f"{stem}.o"
        try:
            ok, log, used = M.build_like_install(c, obj, comp, flags.split(), retail)
        except Exception:  # noqa: BLE001
            ok = False
        if not ok:
            with LOCK:
                conn.execute("insert or replace into edit values (?,?,?,?,?,?)",
                             (unit, nbytes, 0.0, -1, 0, "compile fail"))
                conn.commit()
            return
        ia = insn_diff.instructions(obj)
        ib = insn_diff.instructions(retail)
        sm = difflib.SequenceMatcher(a=ia, b=ib, autojunk=False)
        blocks = [o for o in sm.get_opcodes() if o[0] != "equal"]
        edited = sum(max(o[2] - o[1], o[4] - o[3]) for o in blocks)
        pct = 100.0 * (len(ib) - edited) / max(1, len(ib))
        script = insn_diff.align(obj, retail)
        with LOCK:
            conn.execute("insert or replace into edit values (?,?,?,?,?,?)",
                         (unit, nbytes, round(pct, 2), len(blocks), edited, script[:60000]))
            conn.commit()
        print(f"{unit}: blocks={len(blocks)} edited={edited} {pct:.2f}%", file=sys.stderr)

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        list(ex.map(work, rows))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
