#!/usr/bin/env python3
"""Keep candidate sources only while the full linked build stays byte-exact.

The link hash set is the only truth in this project, so this driver moves files
out of the tree and re-runs `configure.py && ninja && dtk shasum -c` for every
decision. Files whose presence breaks the hashes are parked in the quarantine
directory; the tree is always left green.

    python3 tools/promote_batch.py --quarantine build/scratch/newbak
    python3 tools/promote_batch.py --add build/scratch/newbak
"""
from __future__ import annotations

import argparse
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "src" / "GF7E01"
EXT = (".c", ".cp")


def run(cmd: list[str], timeout: int = 1800) -> bool:
    try:
        return subprocess.run(cmd, cwd=ROOT, capture_output=True, timeout=timeout).returncode == 0
    except subprocess.TimeoutExpired:
        subprocess.run(["pkill", "-x", "wibo"])
        return False


def faithful() -> bool:
    """Refuse to install a source that is not a reconstruction (see tools/faithful.py)."""
    return subprocess.run([sys.executable, "tools/faithful.py", "--strict"], cwd=ROOT,
                          capture_output=True).returncode == 0


def green() -> bool:
    for stale in ("main.elf", "main.dol"):
        (ROOT / "build" / "GF7E01" / stale).unlink(missing_ok=True)
    if not faithful():
        print("faithful check failed: a source contains an unallowlisted asm block", flush=True)
        return False
    return (run([sys.executable, "configure.py"]) and run(["ninja"])
            and run(["build/tools/bin/dtk", "shasum", "-q", "-c", "config/GF7E01/build.sha1"]))


def live_sources() -> list[str]:
    tracked = set(subprocess.run(["git", "ls-files", "src/GF7E01"], cwd=ROOT,
                                 capture_output=True, text=True).stdout.split())
    return sorted(f.name for f in SRC.iterdir()
                  if f.suffix in EXT and f"src/GF7E01/{f.name}" not in tracked)


def tracked() -> set[str]:
    """Sources that are already committed: never move these out of the tree."""
    out = subprocess.run(["git", "ls-files", "src/GF7E01"], cwd=ROOT,
                         capture_output=True, text=True).stdout.split()
    return {Path(p).name for p in out}


def park(names: list[str], q: Path) -> list[str]:
    kept: list[str] = []
    committed = tracked()
    for n in names:
        if not (SRC / n).exists():
            continue
        if n in committed:
            print(f"refuse to park committed source {n}", flush=True)
            kept.append(n)
            continue
        shutil.move(str(SRC / n), str(q / n))
    return kept


def restore(names: list[str], q: Path) -> None:
    for n in names:
        if (q / n).exists():
            shutil.move(str(q / n), str(SRC / n))


def minimise(q: Path, sizes=(8, 4, 2, 1)) -> int:
    """Park the smallest set of live sources that keeps the hashes red-free."""
    dropped = 0
    for size in sizes:
        names = live_sources()
        i = 0
        while i < len(names):
            group = names[i:i + size]
            i += size
            if not group:
                continue
            park(group, q)
            if green():
                print(f"park {len(group)} ({group[0]}...)", flush=True)
                dropped += len(group)
                # the group is bad as a whole; nothing to restore
                continue
            if len(group) == 1:
                restore(group, q)
                continue
            # narrow down inside the group
            for n in group:
                park([n], q)
                if green():
                    print(f"park {n}", flush=True)
                    dropped += 1
                else:
                    restore([n], q)
    return dropped


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--quarantine", default="build/scratch/newbak")
    ap.add_argument("--add", action="store_true", help="try to bring quarantined sources back")
    ap.add_argument("--batch", type=int, default=6)
    args = ap.parse_args(argv)
    q = ROOT / args.quarantine
    q.mkdir(parents=True, exist_ok=True)
    if green():
        print(f"baseline green, {len(live_sources())} live candidates", flush=True)
    else:
        print("baseline red", flush=True)
        if not args.add:
            n = minimise(q)
            print(f"parked {n}", flush=True)
            print("green after minimise:", green(), flush=True)
            return 0
    if args.add:
        committed = tracked()
        waiting = sorted(f.name for f in q.iterdir()
                         if f.suffix in EXT and not ((SRC / f.name).exists() and f.name in committed))
        skipped = [f.name for f in q.iterdir() if f.suffix in EXT] 
        print(f"waiting {len(waiting)} (skipping {len(skipped) - len(waiting)} already committed)", flush=True)

        def grow(group: list[str]) -> int:
            """Restore as many of `group` as keep the hashes green (best effort)."""
            if not group:
                return 0
            restore(group, q)
            if green():
                print(f"KEEP {len(group)} ({group[0]})", flush=True)
                return len(group)
            if len(group) == 1:
                park(group, q)
                print(f"park {group[0]}", flush=True)
                return 0
            mid = len(group) // 2
            park(group[mid:], q)
            return grow(group[:mid]) + grow(group[mid:])

        kept = 0
        for i in range(0, len(waiting), args.batch):
            kept += grow(waiting[i:i + args.batch])
        print(f"added {kept} of {len(waiting)} quarantined sources", flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
