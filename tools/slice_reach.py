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

`--queue` takes the slice from the `queue` table instead of `unit.status`, so a wave that
owns the whole unmatched queue (every module, every blocker) gets the same reachable/blocked
split without restating status filters that no longer describe the queue.
    python3 tools/slice_reach.py --queue --json /var/tmp/w_wide/reach.json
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


def queue_rows(module: str, lo: int, hi: int) -> list[tuple]:
    """The whole unmatched queue, which is what `unit.status` cannot express.

    `queue` is rebuilt by every install, so this is the authoritative list of what is
    still open; the status filter here only supplies the value the row is labelled with.
    """
    con = sqlite3.connect(DB)
    q = ("select q.module, q.unit, coalesce(u.status,'asm'), q.bytes, 0 from queue q"
         " left join unit u on u.module=q.module and u.name=q.unit")
    params: list = []
    if module:
        q += " where q.module=?"
        params.append(module)
    q += " and q.bytes between ? and ? order by q.bytes desc" if params else \
         " where q.bytes between ? and ? order by q.bytes desc"
    out = con.execute(q, [*params, lo, hi]).fetchall()
    con.close()
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="main")
    ap.add_argument("--min-size", type=int, default=0)
    ap.add_argument("--max-size", type=int, default=1 << 30)
    ap.add_argument("--status", nargs="*", default=["asm", "needs-tu"])
    ap.add_argument("--queue", action="store_true",
                    help="take rows from the queue table (all modules when --module ''), "
                         "not from unit.status")
    ap.add_argument("--json", default="")
    a = ap.parse_args(argv)

    reach, blocked, missing = [], [], []
    source = (queue_rows("" if a.queue and a.module == "main" else a.module,
                         a.min_size, a.max_size)
              if a.queue else rows(a.module, a.min_size, a.max_size, a.status))
    for *mod, name, status, text_size, data_size in source:
        module = mod[0] if mod else a.module
        p = MD.asm_path(module, name)
        if not p.is_file():
            missing.append(f"{module}:{name}")
            continue
        s = MD.scan(p.read_text())
        row = {"unit": f"{module}:{name}", "module": module, "name": name,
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
