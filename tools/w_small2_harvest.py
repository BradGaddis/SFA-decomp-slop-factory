#!/usr/bin/env python3
"""Re-judge every candidate body previous waves left on disk, under the unit's own recipe.

Seven thousand `.c`/`.cp` files are scattered across `scratch/work/w_*` from earlier waves,
each with the score that wave recorded. Those scores were `.text`-only and were measured with
a compiler the wave guessed. Two facts make a second look worth the compile: `mw_version` is
per unit in build.ninja (GC/1.2.5n for the Dolphin SDK, GC/1.3 for m0, GC/2.6 for most game
code), and `-proc 604` closes units whose only residual is a scheduler swap. Neither was in
any wave's matrix.

    python3 tools/w_small2_harvest.py -j 12
    python3 tools/w_small2_harvest.py --module m4 --max-files 8 --variants 3

Bodies are copied into `scratch/work/w_small2/pool/<module>__<unit>/` before measurement so
the manifest never points at a wave directory that the next wave may overwrite.
"""
from __future__ import annotations

import argparse
import hashlib
import multiprocessing as mp
import os
import shutil
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import w_small2_sweep as S  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work"
POOL = WORK / "w_small2" / "pool"

SKIP_DIRS = {"w_small2", ".tmp"}

# Where previous waves left candidate bodies. `/var/tmp` and `/tmp/opencode` hold ~875,000
# `.c`/`.cp` files between them, and 2,816 of the 2,823 unmatched code units have at least one
# body there - but those scores were measured with a compiler the wave guessed, and none of
# them is in any table. Only `scratch/work` was being harvested, which covered 389 units.
DEFAULT_ROOTS = ["scratch/work", "/var/tmp", "/tmp/opencode"]

# A later wave had the earlier bodies to improve on, and a directory that says "final" or
# "pend" is a wave's kept answer rather than its working scratch.
DIR_BONUS = (("final", 3), ("pend", 2), ("best", 2), ("cand", 1), ("out", 1))


def unmatched() -> dict[str, list[str]]:
    c = sqlite3.connect(DB)
    out: dict[str, list[str]] = {}
    for module, name in c.execute(
            "SELECT module,name FROM unit WHERE status!='matched' AND kind='code'"):
        out.setdefault(name, []).append(module)
    return out


def harvest(max_files: int, module: str | None, roots: list[str] | None = None) -> list[dict]:
    """One entry per (unit, distinct body). Stem must equal the unit name exactly.

    A prefix match (`fn_X_v2`) is how the waves named their variants, and it is safe only if
    the prefix is followed by a separator - otherwise `fn_801D11A8` would collect
    `fn_801D11A80`. The stem is checked against the unit table, so an unrelated file cannot
    be attributed to a unit.
    """
    units = unmatched()
    found: dict[str, list[Path]] = {}
    for root in (roots or DEFAULT_ROOTS):
        base = ROOT / root if not os.path.isabs(root) else Path(root)
        if not base.is_dir():
            continue
        for dirpath, dirnames, filenames in os.walk(base):
            dirnames[:] = [d for d in dirnames if d not in SKIP_DIRS]
            for f in filenames:
                if not (f.endswith(".c") or f.endswith(".cp")):
                    continue
                p = Path(dirpath) / f
                stem = p.stem
                name = None
                for sep in ("", "_", "-", "__"):
                    if not sep:
                        if stem in units:
                            name = stem
                            break
                    elif sep in stem:
                        head, _, tail = stem.rpartition(sep)
                        if head in units and (tail.isdigit() or len(tail) <= 8):
                            name = head
                            break
                if name is None or (module and module not in units[name]):
                    continue
                found.setdefault(f"{units[name][0]}:{name}", []).append(p)
    rows = []
    for unit, paths in sorted(found.items()):
        def rank(q: Path) -> tuple[int, float]:
            bonus = 0
            low = str(q).lower()
            for word, value in DIR_BONUS:
                if word in low:
                    bonus = max(bonus, value)
            try:
                return (-bonus, -q.stat().st_mtime)
            except OSError:
                return (-bonus, 0.0)

        paths.sort(key=rank)
        seen: set[str] = set()
        keep = []
        for p in paths:
            try:
                digest = hashlib.sha1(p.read_bytes()).hexdigest()
            except OSError:
                continue
            if digest in seen:
                continue
            seen.add(digest)
            keep.append(p)
            if len(keep) >= max_files:
                break
        module_name, _, stem = unit.rpartition(":")
        d = POOL / f"{module_name}__{stem}"
        d.mkdir(parents=True, exist_ok=True)
        for i, p in enumerate(keep):
            dest = d / f"{stem}__h{i}{p.suffix}"
            if not dest.is_file():
                shutil.copyfile(p, dest)
            rows.append({"unit": unit, "src": str(dest)})
    return rows


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default=None)
    ap.add_argument("--max-files", type=int, default=4)
    ap.add_argument("--variants", type=int, default=3,
                    help="how many recipes from the unit's list to try (default 3)")
    ap.add_argument("-j", "--jobs", type=int, default=max(2, os.cpu_count() - 4))
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--roots", default="",
                    help="comma-separated roots to search (default: scratch/work,/var/tmp,"
                         "/tmp/opencode)")
    a = ap.parse_args(argv)
    roots = [r for r in a.roots.split(",") if r.strip()] or None
    rows = harvest(a.max_files, a.module, roots)
    if a.limit:
        rows = rows[:a.limit]
    if not rows:
        print("no harvestable candidate body for an unmatched unit")
        return 1
    jobs = []
    for r in rows:
        rs = S.recipes_for(r["unit"])[:a.variants]
        for comp, flags in rs:
            jobs.append({"unit": r["unit"], "src": r["src"], "compiler": comp,
                         "flags": flags})
    print(f"{len(rows)} body(ies) over {len({r['unit'] for r in rows})} unit(s); "
          f"{len(jobs)} compile(s)")
    tmp = WORK / "w_small2" / ".tmp"
    tmp.mkdir(parents=True, exist_ok=True)
    with mp.Pool(a.jobs, initializer=S._init, initargs=(str(tmp),)) as pool:
        results = pool.map(S.measure, jobs, chunksize=1)
    c = S.conn()
    best: dict[str, dict] = {}
    for r in results:
        c.execute("INSERT OR REPLACE INTO w_small2_recipe VALUES (?,?,?,?,?,?)",
                  (r["unit"], r["compiler"], r["flags"], r["pct"], r["verdict"], time.time()))
        if r["unit"] not in best or r["pct"] > best[r["unit"]]["pct"]:
            best[r["unit"]] = r
        if r["verdict"] == "exact":
            c.execute("INSERT OR REPLACE INTO w_small2_ledger "
                      "(unit, source, bytes, compiler, flags, verdict, pct, residual, ts) "
                      "VALUES (?,?,?,?,?,'exact',100.0,'',?)",
                      (r["unit"], r["src"], Path(r["src"]).stat().st_size,
                       r["compiler"], r["flags"], time.time()))
    c.commit()
    exact = {u: r for u, r in best.items() if r["verdict"] == "exact"}
    for u, r in sorted(exact.items()):
        print(f"EXACT {u:32s} {r['compiler']} {' '.join(r['flags'].split())}")
    near = [(r["pct"], u, r) for u, r in best.items() if r["verdict"] != "exact"]
    for pct, u, r in sorted(near, reverse=True)[:10]:
        print(f"  {pct:6.2f}% {u:32s} {r['verdict']:9s} {r['note'][:70]}")
    print(f"\n{len(exact)} exact of {len(best)} unit(s); {len(jobs)} compile(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
