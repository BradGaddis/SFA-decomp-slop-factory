#!/usr/bin/env python3
"""Re-sweep existing drafts across every pinned CodeWarrior build, not just seven.

A register-home or scheduling residual is a property of one allocator; the project pins
twenty GC compiler builds and the draft lane only asks seven of them. The wall atlas calls
the reg-home family "do not chase" because *editing the C* cannot move it -- but a different
build in the same family can and often does (the instruction stream is identical and the
register assignment falls out of the allocator's tie-breaking).

So this does not touch the source at all: it takes the drafts already on disk and replays
them against the full compiler list. Cheap (no m2c), and it cannot regress a body that is
already exact because exactness is re-measured.

    python3 tools/extab_hand_resweep.py --dir /var/tmp/w_extab5/all --jobs 10
    python3 tools/extab_hand_resweep.py --dir ... --units auto_fn_80012900_text
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
import traceback
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
EXC = ["-Cpp_exceptions", "on"]
COMPILERS = sorted("GC/" + p.name for p in (ROOT / "build/tools/compilers/GC").iterdir())
FLAGSETS = [
    ["-O4,p"] + EXC,
    ["-O4,s"] + EXC,
    ["-O3,p"] + EXC,
    ["-O2,p"] + EXC,
    ["-O4,p"] + EXC + ["-opt", "nopeephole"],
    ["-O4,p"] + EXC + ["-opt", "nocse"],
    ["-O4,p"] + EXC + ["-opt", "nopropagation"],
    ["-O4,p"] + EXC + ["-inline", "off"],
    ["-O4,p"] + EXC + ["-sdata", "0", "-sdata2", "0"],
    ["-O4,s"] + EXC + ["-use_lmw_stmw", "off"],
]


def drafts(directory: Path, unit: str) -> list[Path]:
    out = []
    for cand in (directory / "lift" / f"main__{unit}.c",
                 directory / "lift" / f"main__{unit}.v1.c"):
        if cand.is_file():
            out.append(cand)
    return out


def one(job: tuple[str, str, Path, str]) -> dict:
    module, unit, directory, outdir = job
    out = Path(outdir)
    out.mkdir(parents=True, exist_ok=True)
    res = {"unit": unit, "module": module, "exact": False, "pct": 0.0, "why": "no-draft"}
    cands = drafts(directory, unit)
    if not cands:
        return res
    obj = out / f"{unit}.o"
    best = None
    for cand in cands:
        for comp in COMPILERS:
            for flags in FLAGSETS:
                ok, _log = M.build(cand, obj, comp, flags)
                if not ok:
                    continue
                r = M.score(module, unit, obj)
                if r.get("ok"):
                    return {**res, "exact": True, "pct": 100.0, "compiler": comp,
                            "flags": flags, "src": str(cand), "why": "exact"}
                pct = r.get("pct") or 0.0
                if best is None or pct > best["pct"]:
                    best = {"pct": pct, "compiler": comp, "flags": flags, "src": str(cand)}
    if best is None:
        return {**res, "why": "no-compile"}
    return {**res, **best, "why": f"near {best['pct']:.2f}% {best['compiler']}"}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--dir", required=True)
    ap.add_argument("--units", nargs="*")
    ap.add_argument("--jobs", type=int, default=10)
    ap.add_argument("--out", default=str(ROOT / "build/scratch/extab_hand_resweep"))
    ap.add_argument("--tag", default="extab-resweep")
    a = ap.parse_args(argv)
    d = Path(a.dir)
    if a.units:
        todo = [("main", u) for u in a.units]
    else:
        names = sorted(p.name for p in (d / "lift").glob("main__*.c"))
        seen = set()
        todo = []
        for n in names:
            m = re.match(r"main__(.+)\.c$", n)
            u = m.group(1)
            if u.endswith(".v1"):
                continue
            if u in seen:
                continue
            seen.add(u)
            todo.append(("main", u))
    results = []
    outdir = str(Path(a.out))
    with ProcessPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for r in pool.map(one, [(m, u, d, outdir) for m, u in todo], chunksize=1):
            results.append(r)
            if r.get("exact"):
                print(f"EXACT {r['unit']} {r['compiler']} {' '.join(r['flags'])}", flush=True)
    exact = [r for r in results if r.get("exact")]
    manifest = [{"unit": r["unit"], "src": r["src"], "compiler": r["compiler"],
                 "flags": r["flags"]} for r in exact]
    Path(a.out).mkdir(parents=True, exist_ok=True)
    Path(a.out, "manifest.json").write_text(json.dumps(manifest, indent=1) + "\n")
    Path(a.out, "best.json").write_text(json.dumps(
        sorted((r for r in results if not r.get("exact")),
               key=lambda r: -(r.get("pct") or 0.0)), indent=1) + "\n")
    try:
        conn = sqlite3.connect(DB, timeout=120)
        conn.executemany(
            "insert into attempt (ts, unit, approach, tool, match_pct, bytes_equal, notes)"
            " values (strftime('%s','now'),?,?,?,?,?,?)",
            [(r["unit"], a.tag, r.get("compiler") or "", r.get("pct") or 0.0,
              1 if r.get("exact") else 0, (r.get("why") or "")[:200]) for r in results])
        conn.commit()
    except Exception:
        traceback.print_exc(limit=0)
    print(json.dumps({"tried": len(results), "exact": len(exact)}, indent=1))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
