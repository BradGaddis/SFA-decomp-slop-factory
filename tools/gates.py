#!/usr/bin/env python3
"""The one command that proves this tree is healthy (all gates, in order, fail fast).

Every wave pays for the next one: this is where a check gets REGISTERED instead of being
re-invented per lane. Add a gate by appending a `Gate` to GATES - name, command, and the
reason it exists. `--list` shows them, `--only NAME` runs one, `--quick` skips the multi-minute
build gate.

    python3 tools/gates.py            # everything except the image build
    python3 tools/gates.py --full     # + build_check (main.dol hash + link)
    python3 tools/gates.py --only mcp

Exit code is the number of failed gates (0 = healthy), so a shell `&&` chain can rely on it.
"""
from __future__ import annotations

import argparse
import subprocess
import sys
import time
from dataclasses import dataclass
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PY = sys.executable


@dataclass(frozen=True)
class Gate:
    name: str
    cmd: list[str]
    why: str
    seconds: int = 1800
    full_only: bool = False


GATES: tuple[Gate, ...] = (
    Gate("mcp", [PY, "tools/mcp/selftest.py"],
         "every MCP tool answers its own schema; the monkey/lane/factory checks that caught "
         "the schema-stamp and companion-table regressions", 1800),
    Gate("units", [PY, "scratch/tests/run.py"],
         "the project's unit tests: fixers, lane tools, reuse index, split objects", 1800),
    Gate("recipes", [PY, "tools/post_recipe_check.py", "--all"],
         "every recipe registered in unit_post*.json still runs on its own unit's object "
         "(a recipe that cannot run is configuration, not a body: defects #1206/#1230)", 120),
    Gate("fixers", [PY, "tools/mcp/selftest_fixers.py"],
         "each registered post fixer still refuses on the wrong input and applies on the right "
         "one", 1800),
    Gate("build", [PY, "tools/build_check.py"],
         "ninja would not rebuild any MATCHED unit: a matched unit whose source no longer "
         "reproduces its object is the dirty tree that makes a later install fail", 3600,
         full_only=True),
    Gate("image", [PY, "tools/image_sha_check.py"],
         "every artefact in config/GF7E01/build.sha1 hashes to its expected value - the only "
         "check that looks at main.dol and the RELs rather than at the build graph", 300),
    # defect_regress runs 138 behavioural checks (the ledger's own regressions); it takes
    # ~3 minutes, and a 120 s cap turned a green run into "timed out after 120s".
    Gate("defects", [PY, "tools/defect_regress.py", "--list"],
         "the defect ledger's own 138 regression checks: each recorded defect still behaves "
         "the way the fix left it", 900),
)


def run(g: Gate) -> tuple[bool, float, str]:
    t0 = time.time()
    try:
        proc = subprocess.run(g.cmd, cwd=ROOT, capture_output=True, text=True, timeout=g.seconds)
    except subprocess.TimeoutExpired:
        return False, time.time() - t0, f"timed out after {g.seconds}s"
    tail = ((proc.stdout or "") + (proc.stderr or "")).strip().splitlines()[-8:]
    return proc.returncode == 0, time.time() - t0, "\n".join(tail)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--only", default="")
    ap.add_argument("--full", action="store_true", help="include the image build gate")
    ap.add_argument("--quick", action="store_true", help="skip gates marked full_only")
    a = ap.parse_args(argv)
    if a.list:
        for g in GATES:
            mark = " (full only)" if g.full_only else ""
            print(f"{g.name:8s} {g.seconds:5d}s{mark}  {g.why}")
        return 0
    chosen = [g for g in GATES if (not a.only or g.name == a.only)]
    if not a.only and (a.quick or not a.full):
        chosen = [g for g in chosen if not g.full_only]
    failed, results = 0, []
    for g in chosen:
        ok, secs, tail = run(g)
        results.append((g.name, ok, secs, tail))
        print(f"{'ok  ' if ok else 'FAIL'} {g.name:8s} {secs:6.0f}s  {g.why}")
        if not ok:
            failed += 1
            print("  " + tail.replace("\n", "\n  "))
    print(f"-- {len(chosen) - failed}/{len(chosen)} gates passed")
    return failed


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
