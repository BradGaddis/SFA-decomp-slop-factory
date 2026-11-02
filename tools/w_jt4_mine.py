#!/usr/bin/env python3
"""Score every fn_<addr>.c left in /var/tmp against its queued split unit.

Waves leave cleaned and near-cleaned sources behind in their scratch directories. This
tool indexes those filenames once, pairs each with a queued unit in the project database,
and runs the same build/retarget/score chain the installer does. A unit that already has a
100% object somewhere on disk is submitted instead of being re-derived.

    python3 tools/w_jt4_mine.py --blocker jumptable --out /var/tmp/w_jt4/mined.json
    python3 tools/w_jt4_mine.py --all --blocker jumptable --jobs 6
"""
from __future__ import annotations

import argparse
import concurrent.futures
import json
import os
import sqlite3
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
SCAN = ["/var/tmp"]
COMPILERS = ["GC/1.2.5n", "GC/1.0", "GC/1.1", "GC/1.3", "GC/2.6"]
OPTSETS = [
    ["-O4,p"],
    ["-O4,p", "-sdata", "0", "-sdata2", "0"],
    ["-O4,p", "-opt", "nocse"],
]
PREFER = ("result", "final", "fixed", "submit", "clean")


def targets(blocker: str | None) -> list[dict]:
    conn = sqlite3.connect(DB)
    where = ["u.status != 'matched'"]
    args: list[str] = []
    if blocker:
        where.append("a.blocker = ?")
        args.append(blocker)
    now = __import__("time").time()
    q = ("select a.module, a.unit, u.status from wall_atlas_unit a "
         "join unit u on u.module=a.module and u.name=a.unit "
         "where " + " and ".join(where))
    rows = [dict(zip(("module", "unit", "status"), r)) for r in conn.execute(q, args)]
    held = {(r[0], r[1]) for r in conn.execute(
        "select unit, module from claim where status='working' and lease_until > ? "
        "and agent != 'w_jt4'", (now,))}
    return [r for r in rows if (r["unit"], r["module"]) not in held]


def index_sources() -> dict[str, list[Path]]:
    idx: dict[str, list[Path]] = {}
    for root in SCAN:
        for dirpath, _dirs, files in os.walk(root):
            for name in files:
                if not name.endswith(".c") or "fn_" not in name:
                    continue
                idx.setdefault(name, []).append(Path(dirpath) / name)
    return idx


def candidates(unit: str, module: str, idx: dict[str, list[Path]]) -> list[Path]:
    out: list[Path] = []
    for name, paths in idx.items():
        stem = name[:-2]
        if stem == unit or stem.endswith("_" + unit) or stem.endswith("__" + unit) \
                or stem == f"{module}__{unit}" or stem == f"{module}_{unit}":
            out.extend(paths)
    def rank(p: Path):
        low = str(p).lower()
        return (0 if any(k in low for k in PREFER) else 1, len(low))
    return sorted(set(out), key=rank)[:8]


def post(obj: Path, retail: Path) -> None:
    for tool in ("link_alias.py", "reloc_offset_alias.py", "autopost.py",
                 "jumptable_sym.py", "pool_sym.py"):
        t = ROOT / "tools" / tool
        if t.is_file():
            subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                           capture_output=True, check=False)


def try_unit(row: dict, paths: list[Path], work: Path) -> dict | None:
    unit, module = row["unit"], row["module"]
    retail = M.unit_paths(module, unit)["retail"]
    if not retail.is_file():
        return None
    for src in paths:
        for compiler in COMPILERS:
            for opt in OPTSETS:
                obj = work / f"{module}__{unit}.o"
                ok, _log = M.build(src, obj, compiler, list(opt))
                if not ok:
                    continue
                post(obj, retail)
                r = M.score(module, unit, obj)
                if (r.get("pct") == 100.0 and r.get("ok") and r.get("reloc_equal")
                        and not r.get("extra_sections")):
                    return {"module": module, "unit": unit, "src": str(src),
                            "compiler": compiler, "flags": list(opt),
                            "pct": r["pct"]}
    return None


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--blocker", default="jumptable")
    ap.add_argument("--all", action="store_true", help="enumerate every source, not just queued units")
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--out", default="/var/tmp/w_jt4/mined.json")
    args = ap.parse_args(argv)
    idx = index_sources()
    rows = targets(args.blocker)
    work = Path("/var/tmp/w_jt4/mine")
    work.mkdir(parents=True, exist_ok=True)
    print(f"{len(rows)} queued units, {sum(len(v) for v in idx.values())} candidate sources",
          flush=True)
    hits: list[dict] = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
        fut = {pool.submit(try_unit, r, candidates(r["unit"], r["module"], idx), work): r
               for r in rows}
        for f in concurrent.futures.as_completed(fut):
            row = fut[f]
            try:
                hit = f.result()
            except Exception as exc:  # noqa: BLE001
                print(f"  error {row['module']}:{row['unit']}: {exc}", flush=True)
                continue
            if hit:
                hits.append(hit)
                print(f"  HIT {hit['module']}:{hit['unit']} {hit['compiler']} "
                      f"{' '.join(hit['flags'])} <- {hit['src']}", flush=True)
            else:
                print(f"  miss {row['module']}:{row['unit']}", flush=True)
    Path(args.out).write_text(json.dumps(hits, indent=1) + "\n")
    print(f"{len(hits)} hits -> {args.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
