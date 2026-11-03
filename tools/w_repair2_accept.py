#!/usr/bin/env python3
"""w_repair2: run the operator's acceptance command over a manifest, in parallel.

The acceptance is `tools/unit_sections.py <module>:<unit> <src> [--compiler] [--flags]
[--post]` printing "sections match" with pct==100 and reloc_equal. This drives exactly
that command (the same `prepare_candidate` path) and records each unit's line so the
report can quote real output instead of a summary.

    python3 tools/w_repair2_accept.py <manifest.json> [--jobs 4]
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
WORK = Path("/var/tmp/w_repair2")
DB = WORK / "repair2.db"


def one(entry: dict) -> tuple[str, str, bool]:
    unit = entry["unit"]
    cmd = [sys.executable, str(ROOT / "tools" / "unit_sections.py"), unit, entry["src"]]
    if entry.get("compiler"):
        cmd += ["--compiler", entry["compiler"]]
    if entry.get("flags"):
        # unit_sections takes --flags as ONE whitespace-separated string
        cmd += ["--flags", " ".join(entry["flags"])]
    if entry.get("post"):
        cmd += ["--post", entry["post"]]
    env = dict(os.environ)
    env["MWCC_TMP"] = str(WORK / "tmp")
    proc = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT, env=env)
    line = (proc.stdout or proc.stderr).strip().splitlines()[-1]
    return unit, line, proc.returncode == 0 and "sections match" in line


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("manifest")
    ap.add_argument("--jobs", type=int, default=4)
    a = ap.parse_args(argv)
    entries = json.loads(Path(a.manifest).read_text())
    (WORK / "lanes").mkdir(parents=True, exist_ok=True)
    with ThreadPoolExecutor(max_workers=a.jobs) as pool:
        results = list(pool.map(one, entries))
    conn = sqlite3.connect(DB)
    conn.execute("create table if not exists accept (unit text primary key, ok int, line text, ts real)")
    good = 0
    for unit, line, ok in results:
        good += ok
        conn.execute("insert or replace into accept values (?,?,?,?)", (unit, int(ok), line, time.time()))
        print(f"{'OK  ' if ok else 'FAIL'} {unit}: {line}")
    conn.commit()
    print(f"accept: {good}/{len(results)} print 'sections match'")
    return 0 if good == len(results) else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
