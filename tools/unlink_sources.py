#!/usr/bin/env python3
"""Find sources whose objects cannot be linked, so the tree can fall back to the split.

A source can be byte-exact against its own retail object and still be unlinkable: it references a
private SDK symbol the split names differently (`__AXGetStackHead`), or a compiler runtime helper
that must be retargeted, or data that belongs to another unit. The hash gate never notices while
the artifact exists; a clean build fails.

This runs the build, reads every `undefined:` / `multiply-defined:` diagnostic together with the
object that raised it, and reports (or removes) the offending sources, so a broken wave cannot pin
the whole tree. Removing a source is safe: the unit reverts to its dtk split object, which is
byte-exact by construction, and the unit simply returns to the unmatched queue.

    python3 tools/unlink_sources.py --check
    python3 tools/unlink_sources.py --apply
"""
from __future__ import annotations

import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
VERSION = "GF7E01"
SRC = ROOT / "src" / VERSION
UNDEF = re.compile(r"#\s+undefined: '([^']+)'")
MULTI = re.compile(r"#\s+multiply-defined: '([^']+)' in (\S+)")
REFER = re.compile(r"#\s+Referenced from '([^']+)' in (\S+)")


def build() -> tuple[int, str]:
    proc = subprocess.run(["ninja", "-j", "12"], cwd=ROOT, capture_output=True, text=True)
    return proc.returncode, proc.stdout + proc.stderr


def offenders(log: str) -> dict[str, list[str]]:
    """unit stem -> the symbols that made its object unlinkable."""
    bad: dict[str, list[str]] = {}
    for m in UNDEF.finditer(log):
        bad.setdefault("", []).append(m.group(1))
    for m in MULTI.finditer(log):
        stem = Path(m.group(2)).stem
        bad.setdefault(stem, []).append(f"defines {m.group(1)} (already defined)")
    for m in REFER.finditer(log):
        stem = Path(m.group(2)).stem
        bad.setdefault(stem, [])
    return bad


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--rounds", type=int, default=6)
    args = ap.parse_args(argv)
    for rnd in range(args.rounds):
        rc, log = build()
        if rc == 0:
            print("clean build")
            return 0
        bad = offenders(log)
        names = sorted(n for n in bad if n)
        if not names:
            print("no attributable source; here is the failure:")
            print("\n".join(log.splitlines()[-12:]))
            return 1
        print(f"round {rnd + 1}: {len(names)} source(s) cannot link")
        for n in names:
            print(f"  {n}: {', '.join(sorted(set(bad[n])))[:160]}")
        if not args.apply:
            return 1
        removed = 0
        for n in names:
            for ext in (".c", ".cp"):
                p = SRC / f"{n}{ext}"
                if p.is_file():
                    p.unlink()
                    removed += 1
                    break
            for mod in [d for d in SRC.iterdir() if d.is_dir()]:
                for ext in (".c", ".cp"):
                    p = mod / f"{n}{ext}"
                    if p.is_file():
                        p.unlink()
                        removed += 1
                        break
        print(f"  removed {removed} source(s); they return to the unmatched queue")
        subprocess.run([sys.executable, "configure.py"], cwd=ROOT, capture_output=True)
    rc, log = build()
    print("clean build" if rc == 0 else "still failing")
    return 0 if rc == 0 else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
