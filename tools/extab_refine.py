#!/usr/bin/env python3
"""Move the near-misses a compile sweep leaves: declaration and statement order.

A sweep that tries every compiler and flag stops at 90-99% on a specific residual class - the
instruction stream is right and a value sits in the wrong register, or two independent statements
are emitted in the other order. `tools/decl_permute.py` and `tools/stmt_permute.py` already own
those searches; this tool is the driver that points them at the best body of every near-miss
unit, then re-scores the winner against the whole object and records the result.

    python3 tools/extab_refine.py --db /var/tmp/w_extab3/sweep.db --min 90 --limit 40

Units whose search improves to 100% .text come out in the manifest the same way a sweep hit does
(`tools/extab_recall.py --from-sweep`), because the refined source is written back into the
sweep database as an ordinary row.
"""
from __future__ import annotations

import argparse
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

OUT = ROOT / "build" / "scratch" / "extab_refine"


def best_rows(db: str, lo: float, hi: float) -> list[tuple]:
    con = sqlite3.connect(db)
    rows = con.execute(
        "select unit, sha, path, compiler, flags, text_pct from score s"
        " where text_pct >= ? and text_pct < ?"
        "   and text_pct = (select max(text_pct) from score t where t.unit = s.unit)"
        " group by unit order by text_pct desc", (lo, hi)).fetchall()
    con.close()
    return rows


def run(tool: str, args: list[str]) -> dict:
    """Run one permutation search and return its JSON verdict."""
    import json

    p = subprocess.run([sys.executable, str(ROOT / "tools" / tool), *args],
                       capture_output=True, text=True, cwd=ROOT)
    try:
        return json.loads(p.stdout)
    except ValueError:
        return {"best": None, "stderr": p.stderr[-300:]}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--db", default="/var/tmp/w_extab3/sweep.db")
    ap.add_argument("--module", default="main")
    ap.add_argument("--min", type=float, default=90.0)
    ap.add_argument("--max", type=float, default=100.0)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--jobs", type=int, default=2)
    ap.add_argument("--tools", nargs="*", default=["decl_permute.py", "stmt_permute.py"])
    args = ap.parse_args(argv)

    rows = best_rows(args.db, args.min, args.max)
    if args.limit:
        rows = rows[: args.limit]
    print(f"{len(rows)} near-miss units to refine")
    OUT.mkdir(parents=True, exist_ok=True)
    con = sqlite3.connect(args.db)
    hits = 0
    for unit, sha, path, compiler, flags, pct in rows:
        src = Path(path)
        if not src.is_file():
            continue
        got = pct
        for tool in args.tools:
            best = OUT / (Path(tool).stem + f"_{unit}.best.c")
            res = run(tool, ["--unit", f"{args.module}:{unit}", "--source", str(src),
                             "--compiler", compiler, "--flags", *flags.split(),
                             "--jobs", str(args.jobs), "--out", str(best)])
            top = (res.get("best") or {})
            if top.get("pct") == 100.0 and best.is_file():
                # decl_permute writes the winning source; re-score it from scratch.
                obj = OUT / f"{unit}.o"
                if M.build(best, obj, compiler, flags.split())[0]:
                    r = M.score(args.module, unit, obj)
                    if r.get("pct") == 100.0:
                        con.execute("insert or replace into score values (?,?,?,?,?,?,?,?,?,?,?)",
                                    (unit, f"refined-{tool}", str(best), compiler, flags,
                                     100.0, 0, 0, 0, 9, time.time()))
                        con.commit()
                        print(f"  REFINED {unit} via {tool}", flush=True)
                        hits += 1
                        got = 100.0
                        break
        if got < 100.0:
            print(f"  stuck {unit} {got}%", flush=True)
    con.close()
    print(f"{hits} units refined to 100%")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
