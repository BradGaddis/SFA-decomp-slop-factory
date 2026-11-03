#!/usr/bin/env python3
"""Keep the last known-good image, and put it back in seconds instead of rebuilding.

A failed batch rolls back by restoring sources and rebuilding every link target: measured at 217 s
on a warm tree, and a bisect does that once per split. The artifacts of the last green gate are
still valid for every unit that was not replaced, so they are snapshotted as hard links and restored
by hard link - the same files, no compiles, no link.

    python3 tools/artifact_cache.py --save      # after a green gate
    python3 tools/artifact_cache.py --restore   # on a failed batch, before dropping units
    python3 tools/artifact_cache.py --status
"""
from __future__ import annotations

import argparse
import json
import os
import shutil
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build" / "GF7E01"
CACHE = ROOT / "build" / "scratch" / "green"
MANIFEST = CACHE / "manifest.json"

GLOBS = ("*.o", "*.elf", "*.dol", "*.rel", "*.map", "*.lst")


def artifacts() -> list[Path]:
    out: list[Path] = []
    for pattern in GLOBS:
        out += [p for p in BUILD.rglob(pattern) if p.is_file() and p.stat().st_size]
    return sorted(p for p in out if CACHE not in p.parents)


def save(quiet: bool = False) -> int:
    if CACHE.exists():
        shutil.rmtree(CACHE)
    CACHE.mkdir(parents=True, exist_ok=True)
    files = artifacts()
    entries = []
    for p in files:
        rel = p.relative_to(ROOT)
        dst = CACHE / rel
        dst.parent.mkdir(parents=True, exist_ok=True)
        try:
            os.link(p, dst)                 # hard link: no copy, no extra space
        except OSError:
            shutil.copy2(p, dst)
        entries.append(str(rel))
    MANIFEST.write_text(json.dumps({"ts": time.time(), "files": entries}, indent=0) + "\n")
    if not quiet:
        print(f"artifact_cache: saved {len(entries)} artifact(s) to {CACHE.relative_to(ROOT)}")
    return 0


def restore(quiet: bool = False) -> int:
    if not MANIFEST.is_file():
        print("artifact_cache: nothing saved")
        return 1
    data = json.loads(MANIFEST.read_text())
    restored = 0
    for rel in data["files"]:
        src = CACHE / rel
        dst = ROOT / rel
        if not src.is_file():
            continue
        dst.parent.mkdir(parents=True, exist_ok=True)
        if dst.exists() or dst.is_symlink():
            dst.unlink()
        try:
            os.link(src, dst)
        except OSError:
            shutil.copy2(src, dst)
        restored += 1
    if not quiet:
        print(f"artifact_cache: restored {restored} artifact(s) from the last green gate")
    return 0


def status() -> int:
    if not MANIFEST.is_file():
        print("artifact_cache: empty")
        return 1
    data = json.loads(MANIFEST.read_text())
    age = time.time() - data["ts"]
    print(f"artifact_cache: {len(data['files'])} artifact(s), saved {age/60:.1f} min ago")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--save", action="store_true")
    ap.add_argument("--restore", action="store_true")
    ap.add_argument("--status", action="store_true")
    a = ap.parse_args(argv)
    if a.save:
        return save()
    if a.restore:
        return restore()
    return status()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
