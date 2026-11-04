#!/usr/bin/env python3
"""Score every prior source in w_auto_a's slice under the registered recipe.

The slice's prior bodies were measured before `-Cpp_exceptions on` was registered, so
their recorded pct is the pre-fix number. Re-measuring them all (0.5 s each) gives one
fresh ranking and one place to look: `scratch/data/project.db:w_auto_a_score`.
"""
from __future__ import annotations

import json
import os
import sqlite3
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
os.environ["SFA_NO_RECORD"] = "1"

DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
create table if not exists w_auto_a_score (
  unit text primary key, src text, pct real, reloc int, sections text, ts real);
"""


def main(argv: list[str]) -> int:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    from unit_sections import compare  # noqa: PLC0415

    units = [u.split(":", 1)[1] for u in json.load(open("/tmp/opencode/auto_a.json"))["units"]]
    conn = sqlite3.connect(DB)
    conn.execute(SCHEMA)
    rows = {r[0]: r[1] for r in conn.execute(
        "select unit, best_src from wall_atlas_unit")}
    if len(argv) > 1:
        units = [u for u in units if u in argv[1:]]

    def one(unit: str) -> tuple:
        src = rows.get(unit)
        if not src or not Path(src).is_file():
            return (unit, "", 0.0, 0, "no source", 0.0)
        import time
        try:
            out = prepare_candidate(f"main:{unit}", src, None, None, "")
        except Exception as e:  # noqa: BLE001
            return (unit, src, 0.0, 0, f"error {e}", time.time())
        if not out.get("built"):
            return (unit, src, 0.0, 0, "compile fail", time.time())
        sc = out["score"]
        diff = compare("main", unit, Path(out["obj"]), Path(out["retail"]))
        return (unit, src, sc.get("pct") or 0.0, int(bool(sc.get("reloc_equal"))),
                "; ".join(diff), time.time())

    with ThreadPoolExecutor(max_workers=3) as ex:
        res = list(ex.map(one, units))
    conn.executemany("insert or replace into w_auto_a_score values (?,?,?,?,?,?)", res)
    conn.commit()
    res.sort(key=lambda r: -r[2])
    for r in res:
        print(f"{r[2]:7.2f} reloc={r[3]} {r[0]:32} {'OK' if not r[4] else r[4][:80]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
