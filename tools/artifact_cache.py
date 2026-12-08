#!/usr/bin/env python3
"""Keep the last known-good image, and put it back in seconds instead of rebuilding.

A failed batch rolls back by restoring sources and rebuilding every link target: measured at 217 s
on a warm tree, and a bisect does that once per split. The artifacts of the last green gate are
still valid for every unit that was not replaced, so they are snapshotted and restored.

Snapshots must own their inodes
-------------------------------
The first version hard-linked every artifact into the cache. mwcc, mwldeppc and objcopy write
their output *in place* (they truncate, they do not unlink), so the "green" copy and the live
file were the same inode: every later build overwrote the snapshot, and `--restore` re-linked
a file whose bytes were already the failed build's. Measured: the cached main.elf carried the
mtime of the *failed* relink (10:27:38) instead of the green one (09:51). Copies (or reflinks)
are therefore mandatory in both directions.

The ninja logs are artifacts too
--------------------------------
Ninja decides an edge is dirty when the deps record's mtime differs from the output's mtime,
so restoring bytes without restoring `.ninja_deps`/`.ninja_log` recompiles exactly the objects
the rollback was meant to bring back. Both logs are snapshotted and restored with the image, so
a rollback returns the build state that was green: zero dirty edges instead of ~230 s.

    python3 tools/artifact_cache.py --save      # after a green gate
    python3 tools/artifact_cache.py --restore   # on a failed batch, before dropping units
    python3 tools/artifact_cache.py --status
"""
from __future__ import annotations

import argparse
import json
import os
import shutil
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build" / "GF7E01"
CACHE = ROOT / "build" / "scratch" / "green"
MANIFEST = CACHE / "manifest.json"

GLOBS = ("*.o", "*.elf", "*.dol", "*.rel", "*.map", "*.lst")
# The build state ninja reads, not just the bytes it produced.
# The two files ninja decides dirtiness from. build.ninja is not here on purpose: a
# restore is always followed by configure.py, which regenerates it from the same inputs.
EXTRA = (ROOT / ".ninja_deps", ROOT / ".ninja_log")


def artifacts() -> list[Path]:
    out: list[Path] = []
    for pattern in GLOBS:
        out += [p for p in BUILD.rglob(pattern) if p.is_file() and p.stat().st_size]
    out += [p for p in EXTRA if p.is_file() and p.stat().st_size]
    # NEVER cache a post-processed source object (`build/GF7E01/**/src/*.o`).
    # The build's compile edge is `compile && post`, and the post tools rewrite the object
    # in place. Restoring such an object makes ninja consider the compile up to date and
    # then run the post AGAIN on an already-patched object; the result is a tree that
    # links differently from run to run (measured: the same 6-unit set produced the retail
    # hash on one rebuild and a different DOL on the next). Let the cache keep the link
    # products; the source objects must be recompiled and posted exactly once.
    out = [p for p in out if not (p.parent.name == "src" and p.suffix == ".o")]
    return sorted(p for p in out if CACHE not in p.parents)


def _snapshot(src: Path, dst: Path) -> None:
    """Give the cache its own inode. A hard link shares the inode, and the compilers write
    their outputs in place, so a hard-linked "snapshot" mutates with the next build."""
    dst.parent.mkdir(parents=True, exist_ok=True)
    if dst.exists() or dst.is_symlink():
        dst.unlink()
    try:
        # reflink where the filesystem supports it (btrfs/xfs): a copy, but instant
        subprocess.run(["cp", "--reflink=auto", "--preserve=timestamps", str(src), str(dst)],
                       check=True, capture_output=True)
    except Exception:
        shutil.copy2(src, dst)


def save(quiet: bool = False) -> int:
    if CACHE.exists():
        shutil.rmtree(CACHE)
    CACHE.mkdir(parents=True, exist_ok=True)
    files = artifacts()
    entries = []
    for p in files:
        rel = p.relative_to(ROOT)
        _snapshot(p, CACHE / rel)
        entries.append(str(rel))
    # A ROLLBACK NEEDS THE LINKED ELF, NOT JUST THE IMAGES. Every REL is built from
    # build/<ver>/main.elf, and a manifest with 7,663 entries but no *.elf cannot restore the one
    # file a failed relink corrupted: on 2026-12-07 a rollback re-ran `configure` and relinked from
    # a bad main.elf, so the tree stayed 23/23 red and every later chunk failed. Refuse to save a
    # cache that cannot be rolled back to.
    elves = [e for e in entries if e.endswith(".elf")]
    if not elves:
        print("artifact_cache: REFUSING to save - no build/*.elf in the manifest, so a failed "
              "relink could not be rolled back. Add the ELF to GLOBS/EXTRA.", file=sys.stderr)
        return 1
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
    skip = {str(p.relative_to(ROOT)) for p in EXTRA}
    for rel in data["files"]:
        # `.ninja_deps`/`.ninja_log` are saved for inspection but NOT restored: the log records
        # command hashes for the tree that was green, and configure.py regenerates build.ninja
        # afterwards. Restoring them let ninja treat a failed batch's outputs as up to date, and a
        # bisect then failed every single-unit round for the same reason and never converged.
        if rel in skip:
            continue
        src = CACHE / rel
        dst = ROOT / rel
        if not src.is_file():
            continue
        # Copy, never link: a link would hand the cache's inode to the live tree, and the
        # next in-place write by mwcc/objcopy would then re-dirty the snapshot.
        _snapshot(src, dst)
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
