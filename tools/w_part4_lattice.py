#!/usr/bin/env python3
"""Find, for one unit, the compiler/flag pair that reproduces retail — the recipe is per unit.

Tries every installed GC compiler against the unit's registered flags plus the two measured
levers (`-opt nopropagation`, `-opt nocse`) and the size arm, and keeps the best in
`w_part4_score`. A unit that is exact under any of them is an install, not a research problem.

    python3 tools/w_part4_lattice.py main:fn_801D87CC --src /path/cand.c
    python3 tools/w_part4_lattice.py --units 87 --json
"""
from __future__ import annotations

import argparse
import concurrent.futures as cf
import itertools
import json
import os
import sqlite3
import sys
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
os.environ.setdefault("SFA_NO_RECORD", "1")
os.environ.setdefault("MWCC_TMP", "/var/tmp/w_part4/tmp")

import match as M  # noqa: E402
from w_part4_sweep import candidates, ensure_schema, is_asm_block, recipe  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
SLICE = Path("/tmp/opencode/part4.json")
COMPILERS = sorted("GC/" + p.name for p in (ROOT / "build" / "tools" / "compilers" / "GC").iterdir()
                   if p.is_dir())


def extra_flagsets(base: list[str]) -> list[list[str]]:
    """The registered recipe plus the measured levers, deduplicated."""
    seeds = [list(base)]
    # the two flags with measured effect, and the size arm of the same level
    lvl = next((f for f in base if f.startswith("-O")), "-O4,p")
    seeds.append([lvl.replace(",p", ",s") if f == lvl else f for f in base])
    for opt in ("nopropagation", "nocse"):
        seeds.append(list(base) + ["-opt", opt])
    if not any(f.startswith("-Cpp_exceptions") for f in base):
        seeds.append(list(base) + ["-Cpp_exceptions", "on"])
    out, seen = [], set()
    for s in seeds:
        k = tuple(s)
        if k not in seen:
            seen.add(k)
            out.append(s)
    return out


def measure(unit: str, src: str, comp: str, flags: list[str]) -> dict:
    module, name = unit.split(":", 1)
    retail = M.unit_paths(module, name)["retail"]
    obj = Path(tempfile.mkdtemp(prefix="p4l-", dir="/var/tmp/w_part4")) / f"{name}.o"
    ok, log, used = M.build_like_install(Path(src), obj, comp, flags, retail)
    if not ok:
        return {"unit": unit, "built": False, "compiler": comp, "flags": ",".join(flags)}
    s = M.score(module, name, obj)
    return {"unit": unit, "built": True, "compiler": comp, "flags": ",".join(used),
            "pct": s["pct"], "ok": s["ok"], "reloc_ok": s.get("reloc_equal")}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit", nargs="?")
    ap.add_argument("--src")
    ap.add_argument("--units", type=int, default=0, help="sweep the first N slice units with src")
    ap.add_argument("--min-pct", type=float, default=70.0)
    ap.add_argument("--compilers", nargs="*", default=None)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)
    con = sqlite3.connect(DB, timeout=120)
    con.row_factory = sqlite3.Row
    ensure_schema(con)
    comps = a.compilers or COMPILERS
    if a.unit:
        pairs = [(a.unit, a.src)]
    else:
        want = json.loads(SLICE.read_text())["units"]
        srcs = candidates(want)
        w = {f"{r['module']}:{r['unit']}": dict(r) for r in con.execute(
            "select unit, module, best_pct from wall_atlas_unit")}
        keep = [u for u in want
                if u in srcs and (w.get(u, {}).get("best_pct") or 0) >= a.min_pct]
        keep.sort(key=lambda u: (w.get(u, {}).get("bytes") or 0, u))
        if a.units:
            keep = keep[:a.units]
        pairs = [(u, srcs[u]) for u in keep]
        print(f"sweeping {len(pairs)} unit(s) x {len(comps)} compiler(s)", flush=True)
    grid = []
    for unit, src in pairs:
        if not src or not Path(src).is_file():
            continue
        module, name = unit.split(":", 1)
        _, base = recipe(module, name)
        for comp, fl in itertools.product(comps, extra_flagsets(base)):
            grid.append((unit, src, comp, fl))
    print(f"{len(grid)} build(s)", flush=True)
    rows: list[dict] = []
    with cf.ThreadPoolExecutor(max_workers=a.jobs) as ex:
        futs = [ex.submit(measure, u, s, c, f) for u, s, c, f in grid]
        for i, fut in enumerate(cf.as_completed(futs), 1):
            rows.append(fut.result())
            if i % 200 == 0:
                print(f"  [{i}/{len(grid)}] exact {sum(1 for r in rows if r.get('ok'))}",
                      flush=True)
    best: dict[str, dict] = {}
    for r in rows:
        if not r.get("built"):
            continue
        cur = best.get(r["unit"])
        if cur is None or (r["ok"], r["pct"]) > (cur["ok"], cur["pct"]):
            best[r["unit"]] = r
    ts = int(time.time())
    for unit, r in best.items():
        module, name = unit.split(":", 1)
        con.execute("insert or replace into w_part4_score values "
                    "(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                    (unit, module, name, 0, "", r["compiler"], r["flags"], r["pct"],
                     1 if r["ok"] else 0, 1 if r["reloc_ok"] else 0, "",
                     None, None, None, ts, "lattice"))
    con.commit()
    order = {u: i for i, (u, _) in enumerate(pairs)}
    out = sorted(best.values(), key=lambda r: (-(r["ok"]), -r["pct"], order.get(r["unit"], 0)))
    if a.json:
        print(json.dumps(out, indent=1))
        return 0
    for r in out:
        print(f"{r['pct']:6.2f} ok={int(r['ok'])} reloc={int(bool(r.get('reloc_ok')))} "
              f"{r['unit']:<40} {r['compiler']:<9} {r['flags']}")
    exact = [r for r in out if r["ok"]]
    print(f"EXACT: {len(exact)} of {len(out)}")
    for r in exact:
        print(f"  {r['unit']} {r['compiler']} {r['flags']}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
