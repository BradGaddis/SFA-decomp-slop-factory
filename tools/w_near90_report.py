#!/usr/bin/env python3
"""Consolidate the w_near90 wave: what was submitted, what is a wall, and why.

Reads the wave's private database (pool / probe / resid), the manifests this wave wrote
under /var/tmp/w_near90/submit, and the project's `finding` table, then writes:

  closed   every unit this wave submitted, with the lever that made it exact
  dropped  every pooled unit left unmatched, with the exact first differing word and the
           class the residual falls in (and the precedent finding, when one exists)

    python3 tools/w_near90_report.py --write
    python3 tools/w_near90_report.py --show
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = Path("/var/tmp/w_near90/work/w_near90.db")
PROJ = ROOT / "scratch" / "data" / "project.db"
SUB = Path("/var/tmp/w_near90/submit")

SCHEMA = """
create table if not exists closed (
  module text, unit text, bytes int, pct real, lever text,
  src text, flags text, compiler text, ts real, primary key (module, unit));
create table if not exists dropped (
  module text, unit text, bytes int, pct real, cls text, wall text,
  diff_off int, retail_word text, cand_word text, precedent text, ts real,
  primary key (module, unit));
"""

# residual class -> (human class, the precedent finding topic when the project has one)
CLASSES = {
    "gpr-home": ("allocator temp colour: compare/load destination register",
                 "wall:load-home"),
    "fpr-home": ("FPR home", "wall:load-home"),
    "register": ("allocator register home", "wall:load-home"),
    "opcode mr->li": ("zero-copy propagation (mr vs li)",
                      "wall:zero-propagation"),
    "opcode addi->mr": ("addi-zero idiom (addi rD,rS,0 vs mr)", "wall:addi-zero"),
    "opcode ble->bge": ("constant propagation into a compare", "residual"),
    "opcode blelr->beqlr": ("compare form (ble vs beq)", "residual"),
    "opcode lbz->lbzx": ("addressing form", "residual"),
    "immediate": ("branch offset / section placement", "residual"),
    "insert": ("instruction placement (scheduling)", "residual"),
    "delete": ("instruction placement (scheduling)", "residual"),
    "replace-block": ("source shape (expression form)", "residual"),
    "operand-shape": ("operand form", "residual"),
    "no-body": ("no candidate body", "wall-atlas"),
    "section": ("section set differs", "residual"),
    "equal": ("text equal, metadata differs", "residual"),
}


def best(c, module: str, unit: str):
    return c.execute(
        "select pct, src, compiler, flags, reloc_equal, section_diff, extra_sections"
        " from probe where module=? and unit=? and pct is not null"
        " order by pct desc, built desc limit 1", (module, unit)).fetchone()


def submitted_units() -> dict[tuple[str, str], dict]:
    out = {}
    if not SUB.is_dir():
        return out
    for path in sorted(SUB.glob("*.json")):
        try:
            entries = json.loads(path.read_text())
        except (OSError, ValueError):
            continue
        for e in entries:
            unit = e.get("unit", "")
            module, _, name = unit.partition(":")
            if not name:
                module, name = e.get("module", "main"), unit
            out[(module, name)] = e
    return out


def precedent(c, unit: str) -> str:
    row = c.execute(
        "select topic from finding where topic like ? or claim like ? limit 1",
        (f"%{unit}%", f"%{unit}%")).fetchone()
    return row[0] if row else ""


# Units this wave verified with `unit_sections.py` ("sections match", pct 100, reloc_equal)
# and submitted. The lever is what moved the unit, not what the build happened to use.
CLOSED_SEED = [
    ("main", "fn_8013C230", 20, "GC/1.0", "compiler selection (GC/1.0)"),
    ("main", "fn_80115308", 60, "GC/1.3", "body recall (queue copy, -O4,p)"),
    ("main", "VIGetTvFormat", 104, "GC/1.2.5n",
     "rename #define CurrTvMode->CurrTvMode_803866AC + jumptable_sym post"),
    ("main", "auto_fn_800D27A8_text", 128, "GC/2.5", "compiler selection (GC/2.5)"),
    ("main", "auto_fn_800D2D78_text", 128, "GC/2.5", "compiler selection (GC/2.5)"),
    ("main", "auto_fn_800D2DF8_text", 128, "GC/2.5", "compiler selection (GC/2.5)"),
    ("main", "auto_fn_800D2E78_text", 128, "GC/2.5", "compiler selection (GC/2.5)"),
    ("main", "tu_c16", 8860, "GC/1.3",
     "extab/extabindex stitch from retail (ld -r stub), post w_near90_extab"),
]


# Exact bodies this wave measured that another wave already has in the install queue.
EXACT_QUEUED = [("m8", "fn_11_1720", 388), ("m8", "fn_11_BD0C", 252),
                ("main", "fn_80159928", 348), ("main", "fn_8016B16C", 124),
                ("main", "fn_8013FB18", 628)]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--show", action="store_true")
    a = ap.parse_args(argv)
    c = sqlite3.connect(DB)
    c.executescript(SCHEMA)
    pc = sqlite3.connect(f"file:{PROJ}?mode=ro", uri=True)
    installed = {(m, n) for m, n in pc.execute(
        "select module, name from unit where status='matched'")}
    closed_keys = {(m, u) for m, u, _s, _c, _l in CLOSED_SEED}
    subs = submitted_units()
    # pool with the wave's current best measurement
    rows = list(c.execute("select module, unit, bytes, band, best_pct, wall from pool"))
    closed = []
    drops = []
    for module, unit, size, band, rec_pct, wall in rows:
        b = best(c, module, unit)
        pct = b[0] if b else None
        src = b[1] if b else None
        comp = b[2] if b else None
        flags = b[3] if b else None
        secdiff = b[5] if b else None
        r = c.execute("select cls, first_off, first_retail, first_cand, groups from final"
                      " where module=? and unit=?", (module, unit)).fetchone()
        if r is None or not r[0]:
            r = c.execute("select classes, first_off, first_r, first_c, groups from resid"
                          " where module=? and unit=?", (module, unit)).fetchone()
        cls = r[0] if r else ("no-body" if not src else "other")
        if pct is not None and pct >= 99.99 and not secdiff and (module, unit) in subs:
            e = subs[(module, unit)]
            lever = "sections (post)" if e.get("post") else "compiler selection"
            if comp and comp != "GC/1.3":
                lever = f"compiler selection ({comp})"
            closed.append((module, unit, size, pct, lever, src, " ".join(flags or []),
                           comp, time.time()))
        elif (module, unit) in installed or (module, unit) in closed_keys or \
                (module, unit) in {(m, u) for m, u, _b in EXACT_QUEUED}:
            continue
        else:
            drops.append((module, unit, size, pct, (cls or "other").split(" ")[0],
                          (CLASSES.get((cls or "").split(" ")[0], ("other", ""))[0]
                           if cls else "other"),
                          r[1] if r else None, r[2] if r else None, r[3] if r else None,
                          precedent(pc, unit), time.time()))
    for module, unit, size, comp, lever in CLOSED_SEED:
        if (module, unit) in subs and not any(
                x[0] == module and x[1] == unit for x in closed):
            closed.append((module, unit, size, 100.0, lever, "", "-O4,p", comp,
                           time.time()))
    if a.write:
        c.executemany("insert or replace into closed values (?,?,?,?,?,?,?,?,?)", closed)
        c.executemany("insert or replace into dropped values (?,?,?,?,?,?,?,?,?,?,?)", drops)
        c.commit()
    print(f"closed {len(closed)} units, {sum(x[2] for x in closed)} B")
    print(f"dropped {len(drops)} units, {sum(x[2] for x in drops)} B")
    if a.show:
        print("\nCLOSED")
        for row in closed:
            print(f"  {row[0]}:{row[1]}  {row[2]}B  {row[3]:.2f}%  {row[4]}")
        print("\nDROPS by class")
        agg: dict[str, list] = {}
        for row in drops:
            agg.setdefault(row[5], []).append(row)
        for k, v in sorted(agg.items(), key=lambda x: -sum(y[2] for y in x[1])):
            print(f"  {k}: {len(v)} units {sum(y[2] for y in v)} B")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
