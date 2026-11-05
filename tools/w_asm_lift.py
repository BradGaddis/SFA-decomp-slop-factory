#!/usr/bin/env python3
"""Lift, repair and score every asm-transcribed unit in the w_asm queue.

The 57 blocks this wave owns are full-function `asm void` transcriptions of
ordinary C. `match.lift` (m2c) gives a first body with the retail offsets and
load widths; `w_asm_fix` makes it compile; `w_auto_b_probe.measure` scores it
under the unit's registered recipe. One row per (unit, compiler, flags) lands in
`w_asm_score`, so the residual classes are queryable instead of prose.

    python3 tools/w_asm_lift.py --record --jobs 3
    python3 tools/w_asm_lift.py --units fn_18_3C94 --record
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
WORK = Path("/var/tmp/w_asm")
SRC = WORK / "src"

SCHEMA = """
create table if not exists w_asm_score(
  ts real, module text, unit text, src text, compiler text, flags text,
  built int, pct real, words_off int, retail_words int, cand_len int, retail_len int,
  sections_ok int, reloc_ok int, defined_ok int, shape real, error text,
  primary key (unit, compiler, flags));
create table if not exists w_asm_unit(
  unit text primary key, module text, bytes int, src text, compiler text, flags text,
  pct real, words_off int, retail_words int, built int, verdict text, note text, ts real);
"""


def registered(unit: str) -> tuple[str, list[str]]:
    mw, uf = {}, {}
    try:
        mw = json.loads((ROOT / "config" / "GF7E01" / "unit_mw.json").read_text())
    except (OSError, ValueError):
        pass
    try:
        uf = json.loads((ROOT / "config" / "GF7E01" / "unit_flags.json").read_text())
    except (OSError, ValueError):
        pass
    comp = mw.get(unit) or "GC/1.3"
    flags = uf.get(unit) or ["-O4,p", "-sdata", "0", "-sdata2", "0"]
    return comp, list(flags)


def queue(conn) -> list[tuple[str, str, int]]:
    """(module, unit, bytes) for every asm block still sitting in a matched unit."""
    rows = list(conn.execute(
        "select substr(unit, 1, instr(unit, ':') - 1) as module, "
        "       substr(unit, instr(unit, ':') + 1) as unit, text_size "
        "from asm_triage where verdict != 'legitimate'"))
    return [(m, u, b) for m, u, b in rows if m and u]


def lift_one(module: str, stem: str) -> tuple[str, str]:
    out = SRC / f"{module}_{stem}.c"
    out.parent.mkdir(parents=True, exist_ok=True)
    if not out.is_file():
        try:
            M.lift(module, stem, out)
        except SystemExit as exc:  # noqa: BLE001
            return stem, f"lift-failed: {exc}"
        except Exception as exc:  # noqa: BLE001
            return stem, f"lift-failed: {type(exc).__name__}: {exc}"
        subprocess.run([sys.executable, str(ROOT / "tools" / "m2c_clean.py"),
                        str(out), "--write"], capture_output=True, text=True, cwd=ROOT)
        subprocess.run([sys.executable, str(ROOT / "tools" / "w_asm_fix.py"),
                        str(out), "--write"], capture_output=True, text=True, cwd=ROOT)
    return stem, "ok" if out.is_file() else "no-source"


def score(module: str, stem: str) -> dict:
    from w_auto_b_probe import measure  # noqa: PLC0415
    unit = f"{module}:{stem}"
    src = SRC / f"{module}_{stem}.c"
    comp, flags = registered(unit)
    r = measure(unit, src, comp, flags)
    return {"unit": stem, "module": module, "src": str(src), "compiler": comp,
            "flags": " ".join(flags), "r": r}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", nargs="*")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--record", action="store_true")
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)
    q = queue(conn)
    if a.units:
        want = set(a.units)
        q = [t for t in q if t[1] in want]
    print(f"w_asm_lift: {len(q)} unit(s)", flush=True)
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        list(ex.map(lambda t: lift_one(t[0], t[1]), q))
    rows = []
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        rows = list(ex.map(lambda t: score(t[0], t[1]), q))
    ts = time.time()
    for row in rows:
        r = row["r"]
        print(f"{row['module']:<7} {row['unit']:<12} built={int(bool(r.get('built')))} "
              f"pct={r.get('pct')} off={r.get('words_off')}/{r.get('retail_words')} "
              f"size={r.get('cand_len')}/{r.get('retail_len')} "
              f"shape={r.get('shape')} reloc={int(bool(r.get('reloc_equal')))}",
              flush=True)
        if not a.record:
            continue
        conn.execute(
            "insert or replace into w_asm_score values(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
            (ts, row["module"], row["unit"], row["src"], row["compiler"], row["flags"],
             int(bool(r.get("built"))), r.get("pct") or 0.0, r.get("words_off") or 0,
             r.get("retail_words") or 0, r.get("cand_len") or 0, r.get("retail_len") or 0,
             int(bool(r.get("sections_ok"))), int(bool(r.get("reloc_equal"))),
             int(bool(r.get("defined_ok"))), r.get("shape") or 0.0,
             (r.get("error") or "")[:400]))
        conn.execute(
            "insert or replace into w_asm_unit values(?,?,?,?,?,?,?,?,?,?,?,?,?)",
            (row["unit"], row["module"], r.get("retail_len") or 0, row["src"],
             row["compiler"], row["flags"], r.get("pct") or 0.0, r.get("words_off") or 0,
             r.get("retail_words") or 0, int(bool(r.get("built"))),
             "exact" if (r.get("pct") == 100.0 and r.get("reloc_equal")
                         and r.get("sections_ok")) else "residual",
             "", ts))
    if a.record:
        conn.commit()
    conn.close()
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
