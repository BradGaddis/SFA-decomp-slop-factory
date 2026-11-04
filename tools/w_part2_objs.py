#!/usr/bin/env python3
"""w_part2_objs: score the object files prior waves left behind, no compiling.

Compiling is the expensive half of the search; /var/tmp holds tens of thousands
of objects already built from already-written bodies. Scoring an ELF against the
retail split is pure parsing, so the whole corpus can be swept in minutes. A
section-exact object whose sibling source still exists is a candidate the gate
then confirms by recompiling.

    python3 tools/w_part2_objs.py --jobs 8
    python3 tools/w_part2_objs.py --report
"""
from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import sqlite3
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
WORK = Path("/var/tmp/w_part2")
PASS = WORK / "pass"
OIDX = WORK / "objindex.json"
SKIP = ("/var/tmp/w_part2", "/var/tmp/opencode")


def build_index() -> dict[str, list[str]]:
    if OIDX.is_file() and time.time() - OIDX.stat().st_mtime < 6 * 3600:
        return json.loads(OIDX.read_text())
    idx: dict[str, list[str]] = {}
    for dirpath, dirs, files in os.walk("/var/tmp"):
        if any(dirpath.startswith(s) for s in SKIP):
            dirs[:] = []
            continue
        for f in files:
            if not f.endswith(".o"):
                continue
            for m in re.finditer(r"(?:auto_)?fn_[0-9A-Fa-f]{6,8}", f):
                idx.setdefault(m.group(0), []).append(os.path.join(dirpath, f))
    OIDX.write_text(json.dumps(idx))
    return idx


def sibling(obj: str) -> str | None:
    base = obj[:-2]
    for ext in (".c", ".cp", ".cpp"):
        if os.path.isfile(base + ext):
            return base + ext
    return None


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--report", action="store_true")
    args = ap.parse_args(argv)

    conn = sqlite3.connect(DB, check_same_thread=False, timeout=120)
    conn.executescript(
        "CREATE TABLE IF NOT EXISTS w_part2_obj (unit TEXT, obj TEXT, src TEXT,"
        " pct REAL, ok INTEGER, problems TEXT, ts REAL,"
        " PRIMARY KEY (unit, obj));")
    if args.report:
        for row in conn.execute("SELECT unit, src FROM w_part2_obj WHERE ok=1"
                                " ORDER BY unit"):
            print(f"exact {row[0]} {row[1]}")
        return 0

    idx = build_index()
    units = conn.execute("SELECT unit, module, stem, text_size FROM w_part2_unit"
                         " ORDER BY text_size").fetchall()
    jobs = []
    for unit, module, stem, size in units:
        m = re.search(r"fn_[0-9A-Fa-f]{6,8}", stem)
        if not m:
            continue
        objs = [o for o in idx.get(m.group(0), []) if os.path.isfile(o)]
        if objs:
            jobs.append((unit, module, stem, objs))
    print(f"{len(jobs)} units with prior objects", flush=True)
    if args.limit:
        jobs = jobs[: args.limit]

    lock = __import__("threading").Lock()
    hits = []

    def run(job):
        unit, module, stem, objs = job
        retail = Path(M.unit_paths(module, stem)["retail"])
        best = None
        for obj in objs:
            try:
                sc = M.score(module, stem, obj=Path(obj))
            except Exception:
                continue
            if not sc.get("ok"):
                if best is None or sc["pct"] > best[0]:
                    best = (sc["pct"], obj, None)
                continue
            src = sibling(obj)
            from w_part2_try import is_reconstruction  # noqa: PLC0415
            if src is not None and not is_reconstruction(src):
                src = None
            if src is None:
                best = (100.0, obj, None)
                continue
            return unit, module, stem, sc["pct"], obj, src, []
        return unit, module, stem, (best[0] if best else 0.0), (best[1] if best else ""), None, None

    with ThreadPoolExecutor(args.jobs) as ex:
        for unit, module, stem, pct, obj, src, _ in ex.map(run, jobs):
            with lock:
                conn.execute("INSERT OR REPLACE INTO w_part2_obj (unit,obj,src,pct,ok,"
                             "problems,ts) VALUES (?,?,?,?,?,?,?)",
                             (unit, obj, src or "", pct, 1 if src else 0, "", time.time()))
                conn.commit()
            if src:
                PASS.mkdir(parents=True, exist_ok=True)
                dst = PASS / f"{module}__{stem}{Path(src).suffix}"
                shutil.copyfile(src, dst)
                hits.append((unit, dst, obj))
                print(f"  OBJ-EXACT {unit} <- {src}", flush=True)
    print(f"\nobject-exact {len(hits)}")
    for h in hits:
        print("  ", h[0], h[1])
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
