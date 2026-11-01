#!/usr/bin/env python3
"""Emit a reach.json for an arbitrary unit slice, so a wave can scope prior-harvest,
SDK sweeps and scoring to exactly the units it owns.

`tools/magic_double.py` only ever looked at `status='asm'` units of the REL modules,
which is right for that lane but wrong for any wave that works a size band of `main`
(including the `needs-tu` units a relane has since reclassified). This tool takes the
slice from the project database instead and reuses magic_double's screen verbatim, so
the reachable/blocked split means the same thing in both lanes.

    python3 tools/slice_reach.py --module main --min-size 2048 \\
        --json /var/tmp/w_big2/reach.json
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import magic_double as MD  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"


def rows(module: str, lo: int, hi: int, statuses: list[str]) -> list[tuple]:
    con = sqlite3.connect(DB)
    q = ("select name,status,text_size,data_size from unit where module=? and kind='code'"
         f" and status in ({','.join('?' * len(statuses))})"
         " and text_size between ? and ? order by text_size desc")
    out = con.execute(q, [module, *statuses, lo, hi]).fetchall()
    con.close()
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="main")
    ap.add_argument("--min-size", type=int, default=0)
    ap.add_argument("--max-size", type=int, default=1 << 30)
    ap.add_argument("--status", nargs="*", default=["asm", "needs-tu"])
    ap.add_argument("--json", default="")
    a = ap.parse_args(argv)

    reach, blocked, missing = [], [], []
    for name, status, text_size, data_size in rows(a.module, a.min_size, a.max_size,
                                                   a.status):
        p = MD.asm_path(a.module, name)
        if not p.is_file():
            missing.append(f"{a.module}:{name}")
            continue
        s = MD.scan(p.read_text())
        row = {"unit": f"{a.module}:{name}", "module": a.module, "name": name,
               "status": status, "text_size": text_size, "data_size": data_size, **s}
        (blocked if s["magic"] else reach).append(row)
    out = {"reachable": reach, "blocked": blocked, "missing": missing}
    if a.json:
        Path(a.json).write_text(json.dumps(out, indent=1) + "\n")
    for label, group in (("reachable", reach), ("blocked", blocked)):
        print(f"{label:9s} {len(group):4d} units {sum(r['text_size'] for r in group):8d} B")
    print(f"missing   {len(missing)}: {missing[:5]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
