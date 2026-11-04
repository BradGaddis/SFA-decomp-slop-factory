#!/usr/bin/env python3
"""w_auto_b: baseline sweep of the whole slice under the corrected per-unit recipe.

Every recorded percentage for these units predates the `-Cpp_exceptions on` entry in
config/GF7E01/unit_flags.json, so the stored `best_pct` is not the number the installer
would see. This walks the slice, measures each stored scaffold under the compiler x
flag matrix, and prints the best recipe per unit. It only reads the tree.

    python3 tools/w_auto_b_baseline.py [--units /tmp/opencode/auto_b.json]
                                       [--jobs 3] [--limit N] [--out /var/tmp/w_auto_b]
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
OUT = Path("/var/tmp/w_auto_b")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="/tmp/opencode/auto_b.json")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--out", default=str(OUT))
    a = ap.parse_args(argv)
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    units = json.loads(Path(a.units).read_text())["units"]
    if a.limit:
        units = units[:a.limit]
    conn = sqlite3.connect(DB)
    best = {}
    for unit in units:
        stem = unit.rpartition(":")[2] or unit
        row = conn.execute("select best_src from wall_atlas_unit where unit=?", (stem,)).fetchone()
        src = Path(row[0]) if row and row[0] else None
        if not src or not src.is_file():
            print(f"{stem}\tNO-SOURCE", flush=True)
            continue
        js = out / f"{stem}.json"
        cmd = [sys.executable, str(ROOT / "tools" / "w_auto_b_probe.py"), unit, str(src),
               "--matrix", "--jobs", str(a.jobs), "--json", str(js), "--quiet"]
        env = dict(os.environ, SFA_NO_RECORD="1")
        subprocess.run(cmd, cwd=ROOT, env=env, check=False)
        rows = json.loads(js.read_text()) if js.is_file() else []
        rows = [r for r in rows if r.get("built")]
        if not rows:
            print(f"{stem}\tNO-BUILD", flush=True)
            continue
        rows.sort(key=lambda r: (-r["pct"], -int(r["sections_ok"])))
        b = rows[0]
        best[stem] = {"best": b, "rows": rows}
        print(f"{stem}\t{b['pct']:6.2f}\tshape {b.get('shape', 0):.3f}\t{b['compiler']}\t"
              f"{' '.join(b['flags'])}\tlen {b['cand_len']}/{b['retail_len']}\t"
              f"sec {b['sections_ok']} {','.join(b['section_diff'][:2])}\t"
              f"reloc {b['reloc_equal']}", flush=True)
    (out / "baseline.json").write_text(json.dumps(best, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
