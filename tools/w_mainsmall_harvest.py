#!/usr/bin/env python3
"""Harvest already-written candidate sources for the main <1 KB band.

Prior waves left sources in score tables (split_score, split_harvest, wide_score,
wm5_measure, clone_member, lift_score, ...) that reached text pct 100 but were never
installed, or whose `src` path has since been cleaned up. A row is only worth keeping
if the file still exists AND the object matches retail in *every* section - the exact
check `unit_sections` makes - so this tool re-verifies and reports the verdict rather
than trusting the recorded pct.

    python3 tools/w_mainsmall_harvest.py --list     # candidates with a live src
    python3 tools/w_mainsmall_harvest.py --verify --jobs 4
    python3 tools/w_mainsmall_harvest.py --verify --json /var/tmp/w_mainsmall/harvest.json
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"
OUT = Path("/var/tmp/w_mainsmall")


def candidates(band: dict[str, int]) -> list[dict]:
    c = sqlite3.connect(DB)
    tabs = [t for (t,) in c.execute("select name from sqlite_master where type='table'")]
    best: dict[str, dict] = {}
    for t in tabs:
        cols = {r[1] for r in c.execute(f'pragma table_info("{t}")')}
        if not {"unit", "pct", "src"} <= cols:
            continue
        flag = "compiler" if "compiler" in cols else "NULL"
        flg = "flags" if "flags" in cols else "NULL"
        mo = "module" if "module" in cols else "'main'"
        try:
            rows = c.execute(
                f'select unit,pct,src,{flag},{flg},{mo} from "{t}" where {mo}="main" and pct>=95'
            ).fetchall()
        except sqlite3.Error:
            continue
        for unit, pct, src, comp, flags, module in rows:
            if unit not in band or pct < 95:
                continue
            p = Path(src) if src else None
            if not p or not p.is_file():
                continue
            cur = best.get(unit)
            if cur is None or pct > cur["pct"]:
                best[unit] = {"unit": unit, "bytes": band[unit], "pct": pct, "src": str(p),
                              "compiler": comp, "flags": flags, "table": t}
    return sorted(best.values(), key=lambda r: -r["bytes"])


def verify(row: dict) -> dict:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    import match as M  # noqa: PLC0415
    flags = row.get("flags")
    if isinstance(flags, str):
        try:
            flags = json.loads(flags)
        except json.JSONDecodeError:
            flags = flags.split()
    out = prepare_candidate(f"main:{row['unit']}", row["src"], row.get("compiler"),
                            flags or None, "")
    row = dict(row)
    row["built"] = bool(out.get("built"))
    if not out.get("built"):
        row["verdict"] = "no-build"
        row["error"] = (out.get("error") or "")[-300:]
        return row
    retail = M.unit_paths("main", row["unit"])["retail"]
    a = M.section_bytes(Path(out["obj"]))
    b = M.section_bytes(retail)
    diffs = [k for k in set(a) | set(b) if a.get(k) != b.get(k)]
    row["pct"] = (out.get("score") or {}).get("pct")
    row["sections"] = diffs
    row["verdict"] = "exact" if not diffs and row["pct"] == 100.0 else "drop"
    return row


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--verify", action="store_true")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--json")
    a = ap.parse_args(argv)
    c = sqlite3.connect(DB)
    band = {u: b for u, b in c.execute(
        "select unit,bytes from queue where module='main' and bytes<1024")}
    rows = candidates(band)
    if not a.verify:
        for r in rows:
            print(f"{r['unit']:<24} {r['bytes']:>5} {r['pct']:>6.2f}% {r['table']:<14} {r['src']}")
        print(f"# {len(rows)} live candidates, {sum(r['bytes'] for r in rows)} B")
        return 0
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        rows = list(ex.map(verify, rows))
    ok = [r for r in rows if r["verdict"] == "exact"]
    for r in rows:
        if r["verdict"] != "exact":
            print(f"DROP {r['unit']:<22} {r['pct']} sections={r['sections']}")
    for r in ok:
        print(f"EXACT {r['unit']:<22} {r['bytes']:>5} {r['compiler']} {r['flags']}")
    print(f"# exact {len(ok)} / {len(rows)}, {sum(r['bytes'] for r in ok)} B")
    if a.json:
        Path(a.json).write_text(json.dumps(ok, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
