#!/usr/bin/env python3
"""Find units whose retail body IS a routine the tree already ships as `asm`.

Every `asm ... { }` body in src/ is a transcription of source the original authors
wrote by hand. If a unit's retail instruction stream matches one of those bodies, the
unit's SOURCE already exists on disk: no lifting, no guessing, and the strongest
provenance the project can have (the shipped text, not a re-derivation).

Usage:
  python3 tools/w_asm_identify.py                      # scan all unmatched units
  python3 tools/w_asm_identify.py --units u1,u2        # named units only
  python3 tools/w_asm_identify.py --min-ratio 0.97 --json out.json

Prefilter: a candidate body is compared only when its instruction count is within
--slack of the unit's (default 2), which is what makes a 2800-unit scan cheap.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from difflib import SequenceMatcher
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import w_asm_match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="")
    ap.add_argument("--min-ratio", type=float, default=0.97)
    ap.add_argument("--slack", type=int, default=2)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--json", default="")
    a = ap.parse_args()

    corpus = [c for c in M.build_corpus() if c["len"] >= 8]
    by_len: dict[int, list[dict]] = {}
    for c in corpus:
        by_len.setdefault(c["len"], []).append(c)

    if a.units:
        units = [u for u in a.units.split(",") if u]
    else:
        con = sqlite3.connect(DB)
        rows = con.execute(
            "select module || ':' || name from unit where status != 'matched' "
            "and kind='code' and text_size > 0 order by text_size"
        ).fetchall()
        con.close()
        units = [r[0] for r in rows]
    if a.limit:
        units = units[: a.limit]

    hits = []
    scanned = 0
    for unit in units:
        try:
            mns = M.unit_mnemonics(unit)
        except SystemExit:
            continue
        if not mns:
            continue
        scanned += 1
        n = len(mns)
        cands = []
        for k in range(n - a.slack, n + a.slack + 1):
            cands.extend(by_len.get(k, ()))
        if not cands:
            continue
        best = max(cands, key=lambda c: SequenceMatcher(a=mns, b=c["mns"], autojunk=False).ratio())
        r = SequenceMatcher(a=mns, b=best["mns"], autojunk=False).ratio()
        if r >= a.min_ratio:
            hits.append({"unit": unit, "ratio": round(r, 4), "sym": best["sym"],
                         "file": best["file"], "unit_insn": n, "body_insn": best["len"]})
            print(f"{r:6.3f}  {unit:34s} == {best['sym']}  ({best['file']}, {best['len']} insn)")

    print(f"\nscanned {scanned} units against {len(corpus)} shipped asm bodies; {len(hits)} identity hit(s)")
    if a.json:
        Path(a.json).write_text(json.dumps(hits, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
