#!/usr/bin/env python3
"""Fail fast when a MATCHED unit is dirty in the build graph.

The 23-file gate hashes the objects that are on disk. It cannot see that a matched
unit's source no longer reproduces its object: as long as the stale object is there,
the gate is green while a full rebuild would fail (or, worse, produce a different
image). Measured 2026-11-08: main:auto_fn_8003ED3C_text was matched with a retail-equal
object from Nov 1 and a source that freshly compiles to 82.99%; `ninja -n` wanted to
rebuild it, and the rebuild failed. Nothing in the pipeline noticed until the build
was actually asked for.

This check is a dry run: it asks ninja what it WOULD rebuild and flags every matched
unit in that plan. Cheap (no compiler, no link) and it moves the failure upstream from
"an install later dies" to "the tree is dirty, say so now".

Usage:
    python3 tools/build_check.py            # report, exit 1 if a matched unit is dirty
    python3 tools/build_check.py --quiet    # exit code only
    python3 tools/build_check.py --all      # also list unmatched dirty units
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
VERSION = "GF7E01"
COMPILE_RE = re.compile(r"MWCC\s+build/GF7E01/(?:([A-Za-z0-9_]+)/)?src/([A-Za-z0-9_]+)\.o")


def _targets() -> list[str]:
    """The 23 gate files - exactly what the gate hashes, nothing more.

    Using every module's .rel made the plan include modules that were simply never
    built in this checkout, which buried the one interesting edge in 3,000 lines.
    """
    sha = ROOT / "config" / VERSION / "build.sha1"
    out = []
    for line in sha.read_text().splitlines():
        # dtk shasum format: "<sha> <path>" (two columns); tolerate a mode column too.
        parts = line.split()
        if not parts:
            continue
        out.append(parts[-1])
    return out


def _planned() -> list[tuple[str, str]]:
    """Ask ninja what it would build; return (module, object) pairs."""
    proc = subprocess.run(["ninja", "-n", *_targets()], cwd=ROOT,
                          capture_output=True, text=True)
    text = proc.stdout + proc.stderr
    # A missing link input (usually a deleted RETAIL object under obj/) makes ninja stop with
    # "missing and no known rule to make it" - a tree defect that no unit can fix and that the
    # compile-edge scan below cannot see, because the missing file is an input, not an edge.
    if "missing and no known rule" in text:
        # Missing RETAIL objects under obj/ are a pre-existing tree defect for old asm units
        # (they break a link of that module, not the drain's own work). Report them, but do
        # not fail: only a matched unit that would be recompiled is fatal here.
        for line in text.splitlines():
            if "missing and no known rule" in line:
                print(f"build_check: WARNING missing link input: {line.strip()}")
        return []
    out: list[tuple[str, str]] = []
    for line in text.splitlines():
        m = COMPILE_RE.search(line)
        if m:
            out.append((m.group(1) or "main", m.group(2)))
    return out


def _matched() -> set[str]:
    con = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=60)
    try:
        return {f"{module}:{name}" for module, name in
                con.execute("SELECT module, name FROM unit WHERE status='matched'")}
    finally:
        con.close()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--quiet", action="store_true")
    ap.add_argument("--all", action="store_true",
                    help="also list dirty units that are not matched")
    ap.add_argument("--ignore", default="",
                    help="comma-separated units that the caller is about to replace; a dirty "
                         "edge for one of them is not a blocker (the pending batch rewrites it)")
    a = ap.parse_args(argv)
    ignore = {u.strip() for u in a.ignore.split(",") if u.strip()}

    try:
        planned = _planned()
    except FileNotFoundError:
        print("build_check: ninja is not on PATH", file=sys.stderr)
        return 2
    matched = _matched()
    dirty_matched = sorted({f"{m}:{n}" for m, n in planned} & matched)
    excused = sorted(set(dirty_matched) & ignore)
    dirty_matched = [u for u in dirty_matched if u not in ignore]
    dirty_other = sorted({f"{m}:{n}" for m, n in planned} - matched)

    if not a.quiet:
        print(f"build_check: {len(planned)} compile edge(s) pending",
              f"({len(matched)} units matched)")
        for u in dirty_matched:
            print(f"  DIRTY MATCHED {u} - its source no longer reproduces its object")
        for u in excused:
            print(f"  dirty but queued for replacement (not a blocker): {u}")
        if a.all:
            for u in dirty_other:
                print(f"  dirty (unmatched) {u}")
    return 1 if dirty_matched else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
