#!/usr/bin/env python3
"""Run `dtk dol split` (+ configure) without dirtying the link edges it did not change.

`dtk dol split` rewrites 7,367 files in build/<ver> on every run - every retail split object,
every .s, all 23 linker scripts - whether or not their bytes changed. Only 24 of them actually
differ on a repeat split (measured with a before/after inode+mtime+sha snapshot). The rest get
a new mtime, and an mtime is a rebuild: main.elf, the 22 .plf/.preplf partial links, the 21
RELs and the DOL.

This tool snapshots (size, mtime, sha1) of build/<ver> before the split, and after the split
(and the configure.py pass that re-applies FORCEACTIVE/ALIGN/strip_comment) puts the old mtime
back on every file whose bytes are identical. A split that changed nothing then costs nothing;
a split that changed one unit dirties only that unit's link.

    python3 tools/stable_split.py --split      # dtk dol split + configure, mtimes normalised
    python3 tools/stable_split.py --take       # snapshot only
    python3 tools/stable_split.py --normalise  # restore mtimes for unchanged bytes
    python3 tools/stable_split.py --stats      # what the last snapshot would change (dry run)

Exit status is the split's.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path.cwd()
VERSION = "GF7E01"
BUILD = ROOT / "build" / VERSION
SNAP = ROOT / "build" / "scratch" / "split_mtimes.json"


def digest(path: Path) -> str:
    h = hashlib.sha1()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def snapshot() -> dict[str, list]:
    out: dict[str, list] = {}
    for dirpath, _dirs, files in os.walk(BUILD):
        for name in files:
            p = Path(dirpath) / name
            try:
                st = p.stat()
            except OSError:
                continue
            if not st.st_size:
                out[str(p.relative_to(ROOT))] = [0, st.st_mtime_ns, ""]
                continue
            try:
                out[str(p.relative_to(ROOT))] = [st.st_size, st.st_mtime_ns, digest(p)]
            except OSError:
                continue
    return out


def take() -> int:
    SNAP.parent.mkdir(parents=True, exist_ok=True)
    data = {"ts": time.time(), "files": snapshot()}
    SNAP.write_text(json.dumps(data) + "\n")
    print(f"stable_split: snapshotted {len(data['files'])} file(s)")
    return 0


def normalise(dry: bool = False) -> int:
    if not SNAP.is_file():
        print("stable_split: no snapshot; run --take first")
        return 1
    old = json.loads(SNAP.read_text())["files"]
    restored = changed = gone = 0
    for rel, (size, mtime, sha) in old.items():
        p = ROOT / rel
        try:
            st = p.stat()
        except OSError:
            gone += 1
            continue
        if st.st_size != size:
            changed += 1
            continue
        if size and digest(p) != sha:
            changed += 1
            continue
        if st.st_mtime_ns != mtime:
            if not dry:
                os.utime(p, ns=(st.st_atime_ns, mtime))
            restored += 1
    print(f"stable_split: {restored} mtime(s) restored, {changed} file(s) really changed, "
          f"{gone} gone" + (" (dry run)" if dry else ""))
    return 0


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--take", action="store_true")
    ap.add_argument("--normalise", action="store_true")
    ap.add_argument("--stats", action="store_true")
    ap.add_argument("--split", action="store_true",
                    help="take, run dtk dol split then configure.py, normalise")
    a = ap.parse_args(argv)
    if a.take:
        return take()
    if a.normalise:
        return normalise()
    if a.stats:
        return normalise(dry=True)
    if a.split:
        take()
        dtk = ROOT / "build" / "tools" / "bin" / "dtk"
        p = subprocess.run([str(dtk), "dol", "split", f"config/{VERSION}/config.yml",
                            f"build/{VERSION}"], cwd=ROOT)
        if p.returncode != 0:
            return p.returncode
        p = subprocess.run([sys.executable, "configure.py"], cwd=ROOT)
        if p.returncode != 0:
            return p.returncode
        return normalise()
    ap.print_help()
    return 2


if __name__ == "__main__":
    sys.exit(main())
