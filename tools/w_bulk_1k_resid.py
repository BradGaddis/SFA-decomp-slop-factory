#!/usr/bin/env python3
"""Classify the residual of every triaged unit at or above a score floor.

A percentage alone cannot say whether a unit is one statement away from exact or behind a
measured wall. The first differing words can: three substitutions with the same mnemonic and
different registers are a register home; a mnemonic change (`lbz`->`lwz`, `cmpwi`->`cmplw`)
is a wrong field width or signedness and therefore a body error; an inserted/deleted
instruction is a scheduling or statement-order residual.

    python3 tools/w_bulk_1k_resid.py --min-pct 30
    python3 tools/w_bulk_1k_resid.py --unit main:fn_8019870C

Rows land in `w_bulk_1k_resid`, keyed by unit, with the class, the differing-word count and
the first six divergence pairs quoted, so the next wave reads a number and a reason rather
than re-measuring.
"""
from __future__ import annotations

import argparse
import os
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
create table if not exists w_bulk_1k_resid (
  module text, unit text, pct real, ndiff int, cls text, detail text,
  compiler text, flags text, note text, ts real,
  primary key (module, unit)
);
"""

MNEM = re.compile(r"^\s*([a-z0-9.]+)")


def mnemonic(text: str) -> str:
    m = MNEM.match(text or "")
    return m.group(1) if m else ""


def classify(diffs, reloc_deltas, pct, retail_bytes, cand_bytes) -> tuple[str, str]:
    if not diffs:
        return ("relocation-only" if reloc_deltas else "exact", "")
    if retail_bytes != cand_bytes:
        return "size", f"candidate {cand_bytes} B, retail {retail_bytes} B"
    subs = []
    for d in diffs:
        r, c = d.get("retail", ""), d.get("candidate", "")
        mr, mc = mnemonic(r), mnemonic(c)
        if mr and mr == mc:
            subs.append((r, c))
    quoted = " | ".join(f"R:{r} C:{c}" for r, c in subs[:6])
    if len(subs) == len(diffs):
        # same mnemonic everywhere: registers/offsets only
        regs_only = all(
            re.sub(r"r\d+|f\d+|-?\d+", "#", r) == re.sub(r"r\d+|f\d+|-?\d+", "#", c)
            for r, c in subs)
        if regs_only:
            return "register-home", quoted
        return "operand", quoted
    if len(subs) >= len(diffs) - 2:
        return "operand+sched", quoted
    return "scheduling", quoted


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--min-pct", type=float, default=30.0)
    ap.add_argument("--unit", default="")
    ap.add_argument("--limit", type=int, default=0)
    args = ap.parse_args(argv)
    os.environ.setdefault("SFA_NO_RECORD", "1")

    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import insn_diff as D  # noqa: PLC0415
    import match as M  # noqa: PLC0415
    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    con = sqlite3.connect(DB, timeout=60)
    con.executescript(SCHEMA)
    if args.unit:
        module, _, unit = args.unit.rpartition(":")
        rows = [(module or "main", unit)]
    else:
        rows = con.execute(
            "select module, unit from w_bulk_1k_unit where best_pct >= ? "
            "and best_src != '' order by best_pct desc", (args.min_pct,)).fetchall()
    if args.limit:
        rows = rows[:args.limit]
    print(f"{len(rows)} units to classify")

    out = []
    for module, unit in rows:
        src = con.execute("select best_src, best_compiler, best_flags from w_bulk_1k_unit "
                          "where module=? and unit=?", (module, unit)).fetchone()
        if not src or not src[0] or not Path(src[0]).is_file():
            continue
        try:
            res = prepare_candidate(f"{module}:{unit}", src[0], src[1] or None,
                                    src[2].split() if src[2] else None)
        except Exception as exc:  # noqa: BLE001
            out.append((module, unit, 0.0, -1, "exception", str(exc)[:180], "", "", ""))
            continue
        if not res.get("built"):
            err = (res.get("error") or "").strip().splitlines()
            out.append((module, unit, 0.0, -1, "compile-fail",
                        err[-1][:180] if err else "", src[1] or "", src[2] or "", ""))
            continue
        sc = res["score"]
        retail = M.unit_paths(module, unit)["retail"]
        obj = Path(res["obj"])
        d = D.diff(obj, retail, 24)
        cls, detail = classify(d["first_differences"], d["relocation_deltas"],
                               sc.get("pct") or 0.0, d["retail_bytes"], d["candidate_bytes"])
        out.append((module, unit, sc.get("pct") or 0.0, d["difference_count"], cls, detail,
                    res.get("compiler") or "", " ".join(res.get("flags") or []),
                    ",".join(sc.get("extra_sections") or [])))
        con.execute("insert or replace into w_bulk_1k_resid values (?,?,?,?,?,?,?,?,?,?)",
                    (module, unit, out[-1][2], out[-1][3], cls, detail[:1200],
                     out[-1][6], out[-1][7], out[-1][8], time.time()))
        con.commit()
        print(f"  {module}:{unit:<24} {out[-1][2]:6.2f}%  {d['difference_count']:3d}  {cls}"
              f"  {detail[:110]}")

    print("\nclass counts:")
    for cls, n in con.execute("select cls, count(*) from w_bulk_1k_resid group by cls "
                              "order by 2 desc"):
        print(f"  {cls:<18} {n}")
    con.close()
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
