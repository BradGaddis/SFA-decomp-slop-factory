#!/usr/bin/env python3
"""The declaration-order rule, applied as one deterministic mutation.

m2c names a local after the retail register it lived in (`var_r29`, `temp_r31`). MWCC assigns
callee-saved registers in *reverse* declaration order, so the retail assignment is reproduced
by declaring the locals in the retail-register order its own names record - descending.

Measured first on main:auto_fn_8011BEB4_text: swapping the `var_r29` and `var_r31`
declarations (two lines apart, so no adjacent-swap search reaches it) turns the symmetric
r29/r31 swap into an exact match.

    python3 tools/w_tempreg_declsort.py --jobs 3
    python3 tools/w_tempreg_declsort.py --units "main:auto_fn_8011BEB4_text"

Rows: /var/tmp/w_tempreg/declsort.db.  Winners: /var/tmp/w_tempreg/declsort/<unit>.src.
"""
from __future__ import annotations

import argparse
import json
import re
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

DB = Path("/var/tmp/w_tempreg/declsort.db")
OUT = Path("/var/tmp/w_tempreg/declsort")
LOCK = threading.Lock()

DECL = re.compile(r"^(\s*)((?:s32|u32|s16|u16|s8|u8|f32|f64|void)\s*\*?\s*(?:var|temp)_r(\d+)\s*;\s*)$")


def runs_of_decls(lines: list[str]):
    runs, cur = [], []
    for i, line in enumerate(lines):
        m = DECL.match(line.rstrip("\n"))
        if m:
            cur.append((i, int(m.group(3))))
        else:
            if len(cur) >= 2:
                runs.append(cur)
            cur = []
    if len(cur) >= 2:
        runs.append(cur)
    return runs


def reorder(text: str, reverse: bool) -> str | None:
    lines = text.splitlines(keepends=True)
    runs = runs_of_decls(lines)
    if not runs:
        return None
    for run in runs:
        block = [lines[i] for i, _ in run]
        order = sorted(range(len(run)), key=lambda k: run[k][1], reverse=reverse)
        for slot, k in zip(run, order):
            lines[slot[0]] = block[k]
    return "".join(lines)


def main(argv) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="")
    ap.add_argument("--min-pct", type=float, default=0.0)
    ap.add_argument("--jobs", type=int, default=3)
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB, check_same_thread=False)
    conn.execute("pragma journal_mode=wal")
    conn.executescript("""
create table if not exists declsort (unit text primary key, bytes int, base real,
  best real, n int, ord text, src text);
""")
    OUT.mkdir(parents=True, exist_ok=True)
    src_db = sqlite3.connect("/var/tmp/w_tempreg/w.db")
    if a.units:
        want = [u for u in a.units.split(",") if u]
        q = ("select unit,src,compiler,flags,bytes from unit where unit in (%s)"
             % ",".join("?" * len(want)))
        rows = src_db.execute(q, want).fetchall()
    else:
        rows = src_db.execute(
            "select unit,src,compiler,flags,bytes from unit where built=1 and cand_pct>=? "
            "order by bytes desc", (a.min_pct,)).fetchall()
    hits: list = []

    def work(row):
        unit, src, comp, flags, nbytes = row
        module, _, stem = unit.rpartition(":")
        retail = M.unit_paths(module, stem)["retail"]
        text = Path(src).read_text()
        fl = flags.split()
        suffix = Path(src).suffix

        def score(t):
            d = Path(tempfile.mkdtemp(prefix="wtd-"))
            c = d / f"x{suffix}"
            c.write_text(t)
            obj = d / "x.o"
            try:
                ok, log, used = M.build_like_install(c, obj, comp, fl, retail)
            except Exception:  # noqa: BLE001
                return None
            if not ok:
                return None
            return insn_diff.diff(obj, retail, limit=400)

        b = score(text)
        if b is None:
            return
        best = (b["text_pct"], "", -1, text, b["difference_count"])
        for reverse in (True, False):
            alt = reorder(text, reverse)
            if not alt or alt == text:
                continue
            r = score(alt)
            if r and r["text_pct"] > best[0]:
                best = (r["text_pct"], "desc" if reverse else "asc", 0, alt,
                        r["difference_count"])
        with LOCK:
            conn.execute("insert or replace into declsort values (?,?,?,?,?,?,?)",
                         (unit, nbytes, b["text_pct"], best[0], best[4], best[1],
                          best[3] if best[2] >= 0 else ""))
            conn.commit()
        if best[2] >= 0:
            (OUT / (unit.replace(":", "_") + suffix)).write_text(best[3])
            print(f"DECL {unit} ({nbytes}B): {b['text_pct']:.2f} -> {best[0]:.2f} "
                  f"n={best[4]} order={best[1]}", file=sys.stderr)
        if best[0] >= 100.0:
            hits.append((unit, nbytes))

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        list(ex.map(work, rows))
    print(json.dumps(sorted(hits, key=lambda r: -r[1]), indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
