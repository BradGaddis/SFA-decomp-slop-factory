#!/usr/bin/env python3
"""Recompile every installed source with the project's exact flags.

A unit can score under the sweep and still fail the project compile if the two
flag sets differ. This tool compiles each installed source the way configure.py
will, retries as C++ when C fails, and removes any source that cannot compile at
all, so the tree is always buildable.

    python3 tools/fix_sources.py [--apply]
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

SRCROOT = ROOT / "src" / "GF7E01"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true")
    args = ap.parse_args(argv)

    failures = []
    converted = []
    for src in sorted(SRCROOT.iterdir()):
        if src.suffix not in (".c", ".cp"):
            continue
        obj = ROOT / "build" / "scratch" / "fixsrc" / f"{src.stem}.o"
        extra = ["-Cpp_exceptions", "on"] if src.stem in _flagged() else []
        ok, _ = M.build(src, obj, "GC/2.6", extra)
        if ok:
            continue
        if src.suffix == ".c":
            cpp = src.with_suffix(".cp")
            cpp.write_text(src.read_text())
            ok2, _ = M.build(cpp, obj, "GC/2.6", extra)
            if ok2:
                converted.append(src.name)
                if args.apply:
                    src.unlink()
                else:
                    cpp.unlink()
                continue
        failures.append(src.name)
        if args.apply:
            src.unlink()
    print(f"converted to C++: {len(converted)}")
    for name in converted[:10]:
        print("  ", name)
    print(f"unbuildable removed: {len(failures)}")
    for name in failures[:10]:
        print("  ", name)
    return 0


def _flagged() -> set[str]:
    import json
    path = ROOT / "config" / "GF7E01" / "unit_flags.json"
    if not path.is_file():
        return set()
    return set(json.loads(path.read_text()))


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
