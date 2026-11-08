#!/usr/bin/env python3
"""Rank open units by expected points per lane-hour, not by size alone.

WHY THIS EXISTS
---------------
Dispatch this session was hand-rolled SQL ("largest remaining", then "the 40-60% band"),
and it sent lanes at units that were already measured-exhausted or walled: m8:fn_11_13240
got three lanes, m8:fn_11_1FCEC four, main:tu_c13 three, main:fn_801DAABC two. That is
lane-time spent on units whose probability of closing was near zero, repeatedly.

The database already knows the ingredients: size, best stored body, how many attempts a
unit absorbed, and whether a finding calls it exhausted. This tool combines them into one
number a dispatcher can act on, and refuses exhausted units unless asked.

    python3 tools/frontier.py [--limit 25] [--include-exhausted] [--module m8] [--json]
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DB = ROOT / "scratch" / "data" / "project.db"

# P(close | best stored body) - the bands the lanes actually observed this session.
BANDS = ((99.0, 0.55), (90.0, 0.45), (75.0, 0.30), (60.0, 0.22),
         (40.0, 0.12), (20.0, 0.05), (0.0, 0.015))
EXHAUSTED = ("potentially exhausted", "exhausted", "wall", "measured-exhausted")


def _p_close(best: float | None) -> float:
    if best is None:
        return 0.01
    for floor, p in BANDS:
        if best >= floor:
            return p
    return 0.01


def _rows(module: str | None) -> list[dict]:
    con = sqlite3.connect(DB, timeout=60)
    con.row_factory = sqlite3.Row
    try:
        claims = {r["unit"] for r in con.execute(
            "SELECT unit FROM lane_claim WHERE (? - ts) < ttl", (time.time(),))}
        # findings are prose; the structured links are finding_unit and wall_atlas_unit
        walls = {f"{r['module']}:{r['unit']}" for r in con.execute(
            "SELECT module, unit FROM finding_unit")}
        exhausted_units = set()
        for r in con.execute(
                "SELECT unit, note FROM wall_atlas_unit "
                "WHERE lower(note) LIKE '%exhaust%' OR lower(note) LIKE '%wall%'"):
            exhausted_units.add(r["unit"])
        q = """
        SELECT u.module || ':' || u.name AS unit, u.module, u.name, u.text_size,
               (SELECT MAX(pct) FROM w_cand_src w WHERE w.unit = u.module || ':' || u.name)
                   AS best,
               (SELECT COUNT(*) FROM w_cand_src w WHERE w.unit = u.module || ':' || u.name)
                   AS bodies
        FROM unit u
        WHERE u.status != 'matched' AND u.text_size > 0
        """
        args: list = []
        if module:
            q += " AND u.module = ?"
            args.append(module)
        out = []
        for r in con.execute(q, args):
            d = dict(r)
            if d["unit"] in claims:
                continue
            p = _p_close(d["best"])
            flag = ""
            if d["unit"] in exhausted_units or d["unit"] in walls:
                p *= 0.2
                flag = "exhausted-marker"
            # An attempt budget that has already been spent is evidence, not progress.
            if (d["bodies"] or 0) > 40:
                p *= 0.6
                flag = flag or "many-attempts"
            if d["best"] is None:
                kind = "greenfield"      # no body at all: a full reconstruction
            elif d["best"] >= 60:
                kind = "near-miss"
            elif d["best"] >= 40:
                kind = "mid-band"
            else:
                kind = "cold"
            d["kind"] = kind
            d["p_close"] = round(p, 3)
            # Size matters, but a 9 KB greenfield is not 90x a 400 B near-miss: the exponent
            # keeps rank useful without letting the largest body win every slot.
            d["expected"] = round((d["text_size"] ** 0.75) * p * 10, 1)
            d["flag"] = flag
            out.append(d)
        return out
    finally:
        con.close()


def frontier(limit: int = 25, module: str | None = None,
             include_exhausted: bool = False) -> dict:
    rows = _rows(module)
    if not include_exhausted:
        rows = [r for r in rows if r["flag"] != "exhausted-marker"]
    rows.sort(key=lambda r: -r["expected"])
    for r in rows:
        r["why"] = (f"{r['text_size']} B x P(close)={r['p_close']}"
                    + (f" [{r['flag']}]" if r["flag"] else "")
                    + (f", best stored {round(r['best'], 2)}%" if r["best"] is not None
                       else ", no stored body"))
    return {"module": module, "count": len(rows[:limit]),
            "units": rows[:limit],
            "note": "expected = size x P(close | best stored body, attempts, wall markers). "
                    "Rank is a prior, not proof - probe before committing a lane."}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--limit", type=int, default=25)
    ap.add_argument("--module")
    ap.add_argument("--include-exhausted", action="store_true")
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)
    r = frontier(a.limit, a.module, a.include_exhausted)
    if a.json:
        print(json.dumps(r, indent=1))
    else:
        for u in r["units"]:
            print(f"{u['expected']:>8.1f}  {u['kind']:<10} {u['unit']:<38} {u['why']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
