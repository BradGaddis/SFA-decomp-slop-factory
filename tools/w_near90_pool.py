#!/usr/bin/env python3
"""Build the w_near90 working pool: every unmatched unit with a recorded near-miss.

The wave's mandate is two bands:

  A  best-ever recorded score >= 90 %   -- the body already exists, the residual is small
  B  50 % <= best < 90 % with a wall in the measured-lever set  -- a known move applies

Sources, in priority order, are merged so a unit appears once with its *best* record:

  wall_atlas_unit.best_pct    (measured through the install chain; carries best_src)
  unit.match_pct              (the split's own last measurement)
  max(attempt.match_pct)      (every scored candidate ever)

The pool is written to a private database so the project database is never touched.

    python3 tools/w_near90_pool.py --build
    python3 tools/w_near90_pool.py --list --band a
"""
from __future__ import annotations

import argparse
import os
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PROJ = ROOT / "scratch" / "data" / "project.db"
OUT = Path("/var/tmp/w_near90/work/w_near90.db")

# Walls whose closing move is known and measured. Everything else in 50-90 is out of scope
# for this wave: those need a new body, which is a different, much more expensive lane.
LEVER_WALLS = {
    "allocator-temp-reg", "instruction-placement", "form-other",
    "reloc-addend-folding", "empty-then-branch-layout", "folded-base",
    "constant-propagation", "prologue-save-order", "compare-form",
    "arg-setup-scheduling", "text+reloc-exact", "asm-block",
    "sdata2-section", "section-extra", "binding-t", "sbss-static",
    "rename-dtk-local", "rename-sdk-name", "cse-global-reload",
}

SCHEMA = """
create table if not exists pool (
  module text, unit text, bytes int, band text,
  best_pct real, best_src text, src_exists int,
  best_flags text, best_compiler text, wall text, wall_basis text,
  first_diff_off int, retail_insn text, cand_insn text,
  check_state text, status text, note text,
  primary key (module, unit)
);
create table if not exists closed (
  module text, unit text, bytes int, pct real, lever text,
  src text, flags text, compiler text, ts real
);
create table if not exists dropped (
  module text, unit text, bytes int, pct real, cls text,
  diff_off int, retail_word text, cand_word text, note text, ts real
);
"""


def conn(path: Path, ro: bool = True):
    return sqlite3.connect(f"file:{path}?mode={'ro' if ro else 'rwc'}", uri=True)


def build() -> int:
    OUT.parent.mkdir(parents=True, exist_ok=True)
    if OUT.exists():
        OUT.unlink()
    out = conn(OUT, ro=False)
    out.executescript(SCHEMA)
    p = conn(PROJ)
    unmatched = {f"{m}:{n}": (m, n, s) for m, n, s in p.execute(
        "select module, name, status from unit where status!='matched'")}
    best: dict[str, dict] = {}

    def put(module, unit, pct, **kw):
        if pct is None:
            return
        key = f"{module}:{unit}"
        cur = best.get(key)
        if cur is None or pct > cur["best_pct"]:
            row = {"module": module, "unit": unit, "best_pct": float(pct),
                   "best_src": None, "best_flags": None, "best_compiler": None,
                   "wall": None, "wall_basis": None, "first_diff_off": None,
                   "retail_insn": None, "cand_insn": None, "bytes": 0}
            row.update(kw)
            best[key] = row
        elif pct == cur["best_pct"]:
            for k, v in kw.items():
                if v and not cur.get(k):
                    cur[k] = v

    for (module, unit, status) in unmatched.values():
        pass
    for row in p.execute(
            "select module, unit, bytes, best_pct, best_src, best_flags, best_compiler,"
            " wall, wall_basis, first_diff_off, retail_insn, cand_insn"
            " from wall_atlas_unit"):
        module, unit, sb, pct, src, fl, cc, wall, basis, off, ri, ci = row
        if f"{module}:{unit}" not in unmatched:
            continue
        put(module, unit, pct, bytes=sb or 0, best_src=src, best_flags=fl,
            best_compiler=cc, wall=wall, wall_basis=basis, first_diff_off=off,
            retail_insn=ri, cand_insn=ci)
    for module, unit, pct, sb in p.execute(
            "select module, name, match_pct, text_size from unit where status!='matched'"):
        put(module, unit, pct, bytes=sb or 0)
    for unit, pct in p.execute(
            "select unit, max(match_pct) from attempt group by unit"):
        module, _, name = unit.rpartition(":")
        if not name:
            module, name = "main", unit
        if f"{module}:{name}" in unmatched:
            put(module, name, pct)
    rows = 0
    for key, r in best.items():
        status = unmatched[key][2]
        band = ""
        if r["best_pct"] >= 90:
            band = "a"
        elif r["best_pct"] >= 50 and (r["wall"] in LEVER_WALLS):
            band = "b"
        if not band:
            continue
        src = r["best_src"]
        out.execute(
            "insert or replace into pool values (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
            (r["module"], r["unit"], r["bytes"], band, r["best_pct"], src,
             1 if src and os.path.isfile(src) else 0, r["best_flags"],
             r["best_compiler"], r["wall"], r["wall_basis"], r["first_diff_off"],
             r["retail_insn"], r["cand_insn"], "", status, ""))
        rows += 1
    out.commit()
    for b in ("a", "b"):
        n, by = out.execute(
            "select count(*), coalesce(sum(bytes),0) from pool where band=?", (b,)).fetchone()
        print(f"band {b}: {n} units, {by} bytes")
    ex, = out.execute("select count(*) from pool where band='a' and src_exists=1").fetchone()
    print(f"band a bodies on disk: {ex}")
    return 0


def listing(band: str | None, limit: int) -> int:
    c = conn(OUT)
    q = "select module, unit, bytes, best_pct, wall, src_exists, best_src from pool"
    args: list = []
    if band:
        q += " where band=?"
        args.append(band)
    q += " order by best_pct desc, bytes"
    for i, r in enumerate(c.execute(q, args)):
        if limit and i >= limit:
            break
        print("\t".join(str(x) for x in r))
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--build", action="store_true")
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--band", choices=["a", "b"])
    ap.add_argument("--limit", type=int, default=0)
    a = ap.parse_args(argv)
    if a.build:
        return build()
    if a.list:
        return listing(a.band, a.limit)
    ap.print_help()
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
