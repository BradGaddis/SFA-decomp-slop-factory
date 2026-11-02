#!/usr/bin/env python3
"""w_mod wave triage: score every recorded best_src for a module's open units.

The wall atlas already measured a best candidate per unit, but those
measurements were taken at different times, under different compilers, and with
different post chains. Before spending effort on a unit, re-measure the recorded
candidate with the unit's *registered* recipe and print the residual, so the work
list is sorted by what is actually left rather than by what was left then.

    python3 tools/w_mod_triage.py m0 m5
    python3 tools/w_mod_triage.py --unit m0:fn_4_34C8

Output rows are inserted into scratch/data/project.db (table w_mod_triage) so a
later pass can diff the list without re-running the compiler.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
create table if not exists w_mod_triage (
  ts real, module text, unit text, bytes int, src text, compiler text, flags text,
  built int, pct real, reloc int, size_match int, first_diff int,
  retail_insn text, cand_insn text, note text);
"""


def open_units(module: str) -> list[sqlite3.Row]:
    conn = sqlite3.connect(DB)
    conn.row_factory = sqlite3.Row
    return list(conn.execute(
        "select module,name,text_size from unit where module=? and status!='matched' "
        "order by text_size", (module,)))


def best(module: str, unit: str) -> dict:
    conn = sqlite3.connect(DB)
    conn.row_factory = sqlite3.Row
    row = conn.execute("select * from wall_atlas_unit where module=? and unit=?",
                       (module, unit)).fetchone()
    return dict(row) if row else {}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("modules", nargs="*")
    ap.add_argument("--unit", action="append", default=[])
    ap.add_argument("--limit", type=int, default=0)
    args = ap.parse_args(argv)
    from handlers.lanes import unit_score  # noqa: PLC0415

    jobs: list[tuple[str, str, int]] = []
    for unit in args.unit:
        mod, name = unit.split(":", 1)
        jobs.append((mod, name, 0))
    for mod in args.modules:
        for row in open_units(mod):
            jobs.append((row["module"], row["name"], row["text_size"]))
    if args.limit:
        jobs = jobs[: args.limit]

    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)
    out = []
    for mod, name, size in jobs:
        b = best(mod, name)
        src = b.get("best_src")
        rec = {"module": mod, "unit": name, "bytes": size or b.get("bytes"),
               "src": src, "compiler": b.get("best_compiler"),
               "flags": b.get("best_flags"), "built": 0, "pct": None,
               "reloc": None, "size_match": None, "first_diff": None,
               "retail_insn": None, "cand_insn": None, "note": ""}
        if not src or not Path(src).is_file():
            rec["note"] = "no best_src on disk"
            out.append(rec)
            continue
        flags = None
        if b.get("best_flags"):
            try:
                flags = json.loads(b["best_flags"])
            except json.JSONDecodeError:
                flags = b["best_flags"].split()
        try:
            r = unit_score(f"{mod}:{name}", src, b.get("best_compiler"), flags)
        except Exception as exc:  # noqa: BLE001 - a bad candidate is data
            rec["note"] = f"{type(exc).__name__}: {exc}"
            out.append(rec)
            continue
        if "pct" not in r:
            rec["note"] = "does not compile: " + (r.get("error") or "").strip()[-160:]
            out.append(rec)
            continue
        rec["built"] = 1
        rec["pct"] = r.get("pct")
        rec["reloc"] = 1 if r.get("reloc_equal") else 0
        rec["note"] = "post=" + ",".join(r.get("post") or [])
        out.append(rec)
        print(f"{mod}:{name} {rec['bytes']}B pct={rec['pct']:.2f} "
              f"reloc={rec['reloc']} {rec['note']}", flush=True)

    for rec in out:
        conn.execute(
            "insert into w_mod_triage values (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
            (__import__("time").time(), rec["module"], rec["unit"], rec["bytes"],
             rec["src"], rec["compiler"], rec["flags"], rec["built"], rec["pct"],
             rec["reloc"], rec["size_match"], rec["first_diff"],
             rec["retail_insn"], rec["cand_insn"], rec["note"]))
    conn.commit()
    print(json.dumps([r for r in out if not r["built"]], indent=1))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
