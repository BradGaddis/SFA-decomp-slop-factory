#!/usr/bin/env python3
"""Verify every open unit whose stored best body is already at the top of the tuple.

A unit can sit at folded/seq 100 and size_equal in `body_measure` and still be open, because
the install predicate also compares the sections, relocations and symbol table. This walks that
set, re-measures each unit's best body through the install path, and writes a manifest of the
ones that actually pass - so "the tuple is maxed" is turned into "the unit is closed" or into a
named refusal, instead of being re-measured forever.

    python3 tools/verify_maxed.py --out scratch/manifests/maxed.json [--limit N]
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import db  # noqa: E402
import handlers.lanes as L  # noqa: E402
import unit_sections as US  # noqa: E402


def candidates(limit: int) -> list[dict]:
    con = db.connect()
    con.row_factory = sqlite3.Row
    rows = con.execute("""
        select b.unit, b.compiler, b.flags, b.post, b.sha1, c.path
        from body_measure b
        join unit u on u.module||':'||u.name = b.unit
        left join candidate c on c.unit = b.unit and c.sha1 = b.sha1
        where u.status != 'matched' and b.size_equal = 1 and b.folded_exact >= 99.9
          and c.path is not null
        order by b.folded_exact desc, b.ts desc
    """).fetchall()
    out, seen = [], set()
    for r in rows:
        if r["unit"] in seen:
            continue
        p = Path(r["path"])
        if not p.is_file():
            continue
        seen.add(r["unit"])
        flags = r["flags"]
        if isinstance(flags, str):
            try:
                flags = json.loads(flags)
            except ValueError:
                flags = flags.split()
        out.append({"unit": r["unit"], "src": str(p), "compiler": r["compiler"],
                    "flags": list(flags or []), "post": r["post"]})
        if limit and len(out) >= limit:
            break
    con.close()
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", required=True)
    ap.add_argument("--limit", type=int, default=0)
    a = ap.parse_args(argv)
    rows = candidates(a.limit)
    good, refused = [], []
    for r in rows:
        try:
            posts = [r.get("post") or ""]
            if "all" not in posts:
                posts.append("all")
            out = None
            for post in posts:
                out = L.prepare_candidate(r["unit"], r["src"], r["compiler"], r["flags"], post)
                if out.get("built"):
                    ok, why = US.verdict(r["unit"], r["src"], out, post)
                    if ok:
                        break
                else:
                    ok, why = False, ["does not compile"]
        except Exception as exc:  # noqa: BLE001 - one bad unit must not stop the sweep
            refused.append({"unit": r["unit"], "why": f"{type(exc).__name__}: {exc}"})
            continue
        if ok:
            good.append({**r, "post": post})
            print(f"PASS {r['unit']} (post={'recorded' if post != 'all' else 'all'})",
                  file=sys.stderr)
        else:
            refused.append({"unit": r["unit"], "why": why[:3]})
            print(f"FAIL {r['unit']}: {why[0][:100] if why else ''}", file=sys.stderr)
    Path(a.out).write_text(json.dumps(good, indent=1) + "\n")
    print(json.dumps({"checked": len(rows), "pass": len(good), "refused": len(refused),
                      "manifest": a.out,
                      "refused_examples": refused[:8]}, indent=1))
    return 0 if good else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
