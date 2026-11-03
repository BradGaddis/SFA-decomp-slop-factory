#!/usr/bin/env python3
"""w_m89_5: harvest every prior candidate body from old wave workdirs and score it.

    python3 tools/w_m89_5_scan.py --dirs /var/tmp/w_m89b/s /var/tmp/w_poolgrind/src
    python3 tools/w_m89_5_scan.py --dirs ... --jobs 4 --min 90

Each file is attributed to a unit by the first `module:fn_XX_YYYY` it can produce:
a leading `m8__`/`m9__` in the name wins, else the filename's `fn_11_`/`fn_12_`
token, else the first definition in the file.  Rows land in `w_m89_5_scan` of
/var/tmp/w_m89_5/w.db.  Read-only against the tree.
"""
from __future__ import annotations

import argparse
import re
import sqlite3
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = Path("/var/tmp/w_m89_5/w.db")
UNITS = None


def unit_of(path: Path) -> str | None:
    m = re.search(r"m(8|9)__((?:fn|auto)_\w+)", path.name)
    if m:
        return f"m{m.group(1)}:{m.group(2)}"
    m = re.search(r"(fn_1[12]_[0-9A-Fa-f]+)", path.name)
    if m:
        return None if False else m.group(1)
    text = path.read_text(errors="replace")
    m = re.search(r"^(?:\w[\w \*]*\s+)?(fn_1[12]_[0-9A-Fa-f]+)\s*\(", text, re.M)
    return m.group(1) if m else None


def resolve(name: str) -> str | None:
    """fn_11_X -> m8:fn_11_X when the unit exists; resp. fn_12_X -> m9."""
    if ":" in name:
        return name
    mod = "m8" if name.startswith("fn_11_") else "m9"
    return f"{mod}:{name}"


def one(args):
    path, minpct = args
    if "|" in path:
        unit, path = path.split("|", 1)
    else:
        name = unit_of(Path(path))
        if not name:
            return None
        unit = resolve(name)
    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    try:
        out = prepare_candidate(unit, str(path), None, None, "")
    except Exception as e:  # noqa: BLE001
        return {"unit": unit, "src": str(path), "pct": -1.0, "err": str(e)[:80]}
    if not out.get("built"):
        return {"unit": unit, "src": str(path), "pct": -1.0,
                "err": (out.get("error") or "")[-120:]}
    sc = out["score"]
    return {"unit": unit, "src": str(path), "pct": round(sc.get("pct") or 0.0, 2),
            "reloc": sc.get("reloc_equal"), "extra": sc.get("extra_sections"),
            "size": sc.get("size") or sc.get("cand_size"), "err": ""}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--dirs", nargs="+", default=[])
    ap.add_argument("--list", default="")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--min", type=float, default=0.0)
    ap.add_argument("--ext", default=".c")
    a = ap.parse_args()
    files = []
    for d in a.dirs:
        files += sorted(str(p) for p in Path(d).rglob(f"*{a.ext}"))
    if a.list:
        files += [l.strip() for l in open(a.list) if l.strip()]
    db = sqlite3.connect(DB)
    db.execute("""create table if not exists scan(
        unit text, src text, pct real, reloc int, extra text, size int, err text,
        primary key(unit, src))""")
    rows = []
    with ProcessPoolExecutor(max_workers=a.jobs) as ex:
        for r in ex.map(one, [(f, a.min) for f in files], chunksize=4):
            if r:
                rows.append(r)
    db.executemany("insert or replace into scan values(?,?,?,?,?,?,?)",
                   [(r["unit"], r["src"], r["pct"], r.get("reloc") or 0,
                     str(r.get("extra")), r.get("size") or 0, r["err"]) for r in rows])
    db.commit()
    best = {}
    for r in rows:
        if r["pct"] > best.get(r["unit"], (None, -1))[1]:
            best[r["unit"]] = (r["src"], r["pct"])
    order = sorted(best.items(), key=lambda kv: -kv[1][1])
    for u, (s, p) in order:
        if p >= a.min:
            print(f"{p:7.2f}  {u:22s} {s}")
    print(f"-- {len(rows)} scored files, {len(best)} units, "
          f"{sum(1 for _, (_, p) in best.items() if p == 100.0)} at 100")


if __name__ == "__main__":
    main()
