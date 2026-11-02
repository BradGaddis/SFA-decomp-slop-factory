#!/usr/bin/env python3
"""Measure every stored candidate body for one module slice, in-process, and rank it.

`tools/atlas_truth.py` was written to answer this question but its post-chain lookup
raises for any module other than `main` (`name 'post_chain' is not defined`), so every
REL row lands in `atlas_truth` with a NULL measurement and a `measure error` note.  A
REL wave therefore cannot tell an already-exact body from a dead path, and re-derives
the same measurement by hand.

This tool does the cheap half of that job for a named module list:

    python3 tools/w_m89_measure.py --modules m8 m9 --jobs 2
    python3 tools/w_m89_measure.py --modules m8 m9 --top 20

For every `wall_atlas_unit` row whose `best_src` still exists it compiles the body with
the recorded compiler and flags, appends the module's addressing flags
(`-sdata 0 -sdata2 0` for the RELs), and scores it positionally against the retail
object.  Results go to the `w_m89_measure` table (module, unit, pct, words_off, reloc,
size, src, compiler, flags, ts) so the next reader does not have to compile again.

A candidate is scored *before* the post chain on purpose: the post chain can only
renumber symbols, never move an instruction, so `pct == 100` here is a necessary
condition for an install and a cheap filter for it.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "build" / "scratch" / "w_m89"

# The REL modules take their small-data OFF: every rodata global is addressed with
# lis/@ha + @l, so a body measured without these flags scores near zero on a unit that
# is in fact exact.  Kept as the default rather than a flag so a caller cannot forget.
MODULE_FLAGS = {
    "m8": ["-sdata", "0", "-sdata2", "0"],
    "m9": ["-sdata", "0", "-sdata2", "0"],
}

SCHEMA = """
create table if not exists w_m89_measure (
  module text, unit text, pct real, words_off int, reloc int, cand_size int,
  retail_size int, src text, compiler text, flags text, ts real,
  primary key (module, unit));
"""


def _split_flags(text: str) -> list[str]:
    return text.split() if text else []


def _text_size(obj: Path) -> int:
    """Bytes of .text in an object. Section table only, no symbol work."""
    try:
        return len(M.section_bytes(obj).get(".text", b""))
    except Exception:  # noqa: BLE001
        return 0


def one(row: dict, module_flags: list[str]) -> dict:
    module, unit = row["module"], row["unit"]
    src = Path(row["src"])
    compiler = row["compiler"] or "GC/1.3"
    flags = _split_flags(row["flags"] or "") + module_flags
    obj = OUT / f"{module}__{unit}__{src.stem}.o"
    res = dict(row)
    res.update(pct=0.0, words_off=-1, reloc=-1, cand_size=0, retail_size=0,
               compiler=compiler, flags=" ".join(flags), note="")
    ok, log = M.build(src, obj, compiler, flags)
    if not ok:
        res["note"] = "build-fail: " + (log.strip().splitlines() or [""])[-1][:120]
        return res
    try:
        r = M.score(module, unit, obj)
    except Exception as exc:  # noqa: BLE001 - a scoring crash is a row, not a stop
        res["note"] = f"score-fail: {exc}"
        return res
    res["pct"] = r.get("pct") or 0.0
    # `first_diff` is a byte offset; words_off is what every other table means by it.
    res["words_off"] = (r.get("first_diff") or 0) // 4 if r.get("pct") != 100.0 else 0
    res["reloc"] = 1 if r.get("reloc_equal") else 0
    res["cand_size"] = _text_size(obj)
    res["retail_size"] = _text_size(Path(M.unit_paths(module, unit)["retail"]))
    if r.get("extra_sections"):
        res["note"] = "extra_sections " + ",".join(r["extra_sections"])
    return res


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--modules", nargs="+", default=["m8", "m9"])
    ap.add_argument("--jobs", type=int, default=2)
    ap.add_argument("--top", type=int, default=25)
    ap.add_argument("--min-pct", type=float, default=0.0)
    args = ap.parse_args(argv)

    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)
    marks = ",".join("?" * len(args.modules))
    rows = [dict(zip(("module", "unit", "src", "compiler", "flags"), r)) for r in
            conn.execute(
                f"select a.module, a.unit, a.best_src, a.best_compiler, a.best_flags"
                f" from wall_atlas_unit a join unit u on u.module=a.module and u.name=a.unit"
                f" where a.module in ({marks}) and u.status!='matched'"
                f" and a.best_src is not null", args.modules)]
    rows = [r for r in rows if Path(r["src"]).is_file()]
    OUT.mkdir(parents=True, exist_ok=True)
    print(f"measuring {len(rows)} rows", file=sys.stderr)

    def job(r):
        mf = MODULE_FLAGS.get(r["module"], [])
        return one(r, mf)

    with ThreadPoolExecutor(max_workers=max(1, args.jobs)) as ex:
        results = list(ex.map(job, rows))

    now = time.time()
    for r in results:
        conn.execute(
            "insert or replace into w_m89_measure values (?,?,?,?,?,?,?,?,?,?,?)",
            (r["module"], r["unit"], r["pct"], r["words_off"], r["reloc"],
             r["cand_size"], r["retail_size"], r["src"], r["compiler"], r["flags"], now))
        if r["note"]:
            print(f"  {r['module']}:{r['unit']} {r['note']}", file=sys.stderr)
    conn.commit()

    results.sort(key=lambda r: (-(r["pct"] or 0), r["words_off"] or 0))
    exact = [r for r in results if r["pct"] == 100.0]
    print(json.dumps({
        "measured": len(results),
        "exact": len(exact),
        "exact_bytes": sum(r["retail_size"] for r in exact),
        "exact_units": [f"{r['module']}:{r['unit']}" for r in exact],
    }, indent=1))
    for r in results[:args.top]:
        if r["pct"] < args.min_pct:
            break
        print(f"{r['module']}:{r['unit']:<16s} pct={r['pct']:6.2f} words_off={r['words_off']}"
              f" reloc={r['reloc']} size={r['cand_size']}/{r['retail_size']}"
              f" {r['compiler']} {r['flags']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
