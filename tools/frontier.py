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


def _p_close_measured(folded: float | None, size_equal: bool) -> float:
    """P(close) from the measured progress tuple.

    A size-equal body is a different job from a body that still needs words: the fixers
    (reg_split, sched_swap, addr_form, zero_copy) only run once the word budget matches, so
    size-equal units are worth more at the same folded score.
    """
    if folded is None:
        return 0.01
    for floor, p in BANDS:
        if folded >= floor:
            return p * (1.6 if size_equal else 1.0)
    return 0.015


def _why(r: dict) -> str:
    """One line a dispatcher can read: which measure decided the rank, and its value."""
    head = f"{r['text_size']} B x P(close)={r['p_close']}"
    if r["flag"]:
        head += f" [{r['flag']}]"
    if r.get("folded") is not None:
        tail = f"measured folded {round(r['folded'], 2)}%"
        if r.get("size_equal"):
            tail += f", size-equal, seq {round(r['seq'] or 0, 2)}%"
        return head + ", " + tail
    if r["best"] is not None:
        return head + f", best stored {round(r['best'], 2)}% (unmeasured - stored pct is fixed-offset)"
    return head + ", no stored body"


def _rows(module: str | None) -> list[dict]:
    con = sqlite3.connect(DB, timeout=60)
    con.row_factory = sqlite3.Row
    try:
        claims = {r["unit"] for r in con.execute(
            "SELECT unit FROM lane_claim WHERE (? - ts) < ttl", (time.time(),))}
        # Only a WALL finding marks a unit exhausted. Every finding used to count, so a single
        # `semantic` note parked a unit: 129 units were hidden from the default frontier, some
        # of them size-equal near misses (m2:fn_6_11184, folded 82.78), because a lane had
        # written one paragraph about them.
        walls = {f"{r['module']}:{r['unit']}" for r in con.execute(
            "SELECT module, unit FROM finding_unit WHERE lower(klass) IN "
            "('wall','exhausted','prologue') OR lower(claim) LIKE 'wall %'")}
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
                   AS bodies,
               (SELECT MAX(folded_exact) FROM body_measure bm
                 WHERE bm.unit = u.module || ':' || u.name) AS folded,
               (SELECT MAX(seq_exact) FROM body_measure bm
                 WHERE bm.unit = u.module || ':' || u.name) AS seq,
               (SELECT MAX(size_equal) FROM body_measure bm
                 WHERE bm.unit = u.module || ':' || u.name) AS size_equal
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
            # A MEASURED body outranks a stored percentage: the stored pct is fixed-offset
            # equality and falls when a correction relocates a block, while folded_exact is
            # the share of words whose operands survive register folding - the thing a
            # colouring fixer actually closes. 1,609 units were measured by the fleet sweep.
            if d["folded"] is not None:
                p = _p_close_measured(d["folded"], bool(d["size_equal"]))
            else:
                p = _p_close(d["best"])
            flag = ""
            if d["unit"] in exhausted_units or d["unit"] in walls:
                p *= 0.2
                flag = "exhausted-marker"
            # An attempt budget that has already been spent is evidence, not progress.
            if (d["bodies"] or 0) > 40:
                p *= 0.6
                flag = flag or "many-attempts"
            if d["folded"] is not None and d["size_equal"]:
                kind = "measured-close"  # size-exact body: fixers can act
            elif d["folded"] is not None:
                kind = "measured"
            elif d["best"] is None:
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
        r["why"] = _why(r)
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
