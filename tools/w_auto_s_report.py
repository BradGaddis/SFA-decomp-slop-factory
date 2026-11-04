#!/usr/bin/env python3
"""w_auto_s: running count, residual classes and the submit manifest for the small band.

Reads `w_auto_s_score` / `w_auto_s_ledger` and prints the count the wave is judged on:
how many units are exact, how many bytes that is, and what the rest are blocked by.
`exact` means all four acceptance facts at one recipe - text bytes, allocatable sections,
relocation targets and defined text symbols - which is what `unit_sections.py` checks.

Writes a submit-ready manifest of the exact units and a `w_auto_s_residual` table.

    python3 tools/w_auto_s_report.py [--manifest /var/tmp/w_auto_s/manifest.json]
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
create table if not exists w_auto_s_residual(
  ts real, module text, unit text, bytes int, verdict text, pct real, shape real,
  words_off int, retail_words int, cand_len int, retail_len int, compiler text,
  flags text, src text, section_diff text, note text, primary key (module, unit));
"""


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="/tmp/opencode/auto_small.json")
    ap.add_argument("--manifest", default="/var/tmp/w_auto_s/manifest.json")
    a = ap.parse_args(argv)
    units = json.loads(Path(a.units).read_text())["units"]
    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)
    rows = {}
    for r in conn.execute(
            "select unit,bytes,verdict,pct,compiler,flags,src,note from w_auto_s_ledger"):
        rows[r[0]] = r
    exact, counts, kbytes = [], {}, 0
    for unit in units:
        stem = unit.split(":")[-1]
        led = rows.get(stem)
        if not led:
            counts["unmeasured"] = counts.get("unmeasured", 0) + 1
            conn.execute("insert or replace into w_auto_s_residual values"
                         "(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                         (time.time(), "main", stem, 0, "unmeasured", 0, 0, 0, 0, 0, 0,
                          "", "", "", "", "not reached by the sweep"))
            continue
        _, blen, verdict, pct, comp, flags, src, note = led
        best = conn.execute(
            "select shape,words_off,retail_words,cand_len,retail_len,section_diff "
            "from w_auto_s_score where unit=? and compiler=? and flags=?",
            (stem, comp, flags)).fetchone() or (0, 0, 0, 0, 0, "")
        shape, woff, rwords, clen, rlen, sdiff = best
        counts[verdict] = counts.get(verdict, 0) + 1
        conn.execute("insert or replace into w_auto_s_residual values"
                     "(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                     (time.time(), "main", stem, blen, verdict, pct, shape, woff, rwords,
                      clen, rlen, comp, flags, src, (sdiff or "")[:300], (note or "")[:300]))
        if verdict == "exact":
            exact.append({"unit": unit, "src": src, "compiler": comp,
                          "flags": flags.split()})
            kbytes += blen
    Path(a.manifest).write_text(json.dumps(exact, indent=1))
    conn.commit()
    print(f"units reached      {len(rows)}/{len(units)}")
    for k in sorted(counts, key=lambda k: -counts[k]):
        print(f"  {k:14s} {counts[k]}")
    print(f"exact {len(exact)} unit(s) / {kbytes} B -> {a.manifest}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
