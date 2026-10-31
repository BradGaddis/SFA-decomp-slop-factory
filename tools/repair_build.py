#!/usr/bin/env python3
"""Drive the tree back to a clean build, one attributable failure at a time.

A wipe-and-rebuild is the only honest test of the tree, but once a wave has installed many sources
the failures arrive in classes: a redundant local prototype that a header already declares, a
source referencing a symbol nothing defines, a source defining data another unit owns. Each class
has a mechanical fix, and the build itself names the file for every one of them.

This loops: build, classify the failure, apply the matching fix, repeat. It stops as soon as the
build is clean, and refuses to guess when a failure has no attributable source.

    python3 tools/repair_build.py --rounds 12
"""
from __future__ import annotations

import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
LOG = ROOT / "build" / "scratch" / "repair_build.log"


def build() -> tuple[int, str]:
    proc = subprocess.run(["ninja", "-j", "12"], cwd=ROOT, capture_output=True, text=True)
    out = proc.stdout + proc.stderr
    LOG.parent.mkdir(parents=True, exist_ok=True)
    LOG.write_text(out)
    return proc.returncode, out


def run(cmd: list[str]) -> str:
    proc = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    return proc.stdout + proc.stderr


def configure() -> None:
    subprocess.run([sys.executable, "configure.py"], cwd=ROOT, capture_output=True)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--rounds", type=int, default=12)
    args = ap.parse_args(argv)
    for rnd in range(args.rounds):
        rc, log = build()
        if rc == 0:
            print(f"clean build after {rnd} repair round(s)")
            return 0
        if "redeclared" in log:
            print(f"round {rnd + 1}: redundant prototype")
            print(run([sys.executable, "tools/fix_redeclared.py", "--apply"]).strip()[-400:])
            configure()
            continue
        if re.search(r"#\s+(undefined|multiply-defined):", log):
            print(f"round {rnd + 1}: unlinkable source")
            print(run([sys.executable, "tools/unlink_sources.py", "--apply",
                       "--rounds", "1"]).strip()[-600:])
            configure()
            continue
        print("no attributable repair; failing output:")
        print("\n".join(log.splitlines()[-20:]))
        return 1
    print("round limit reached")
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
