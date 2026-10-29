#!/usr/bin/env python3
"""Check every committed source still reproduces its retail object's sections.

A failed promotion can leave a source in the tree (the gate rejected it, but a
`git add -A` committed it anyway), and the link then fails far from the cause:
one unit 8 bytes short shifts 350 symbols. This audit reads only section headers,
so it costs a few seconds, and it names the offending file.

    python3 tools/audit_sources.py            # report
    python3 tools/audit_sources.py --strict   # non-zero exit on any mismatch
"""
from __future__ import annotations

import argparse
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

SECTIONS = (".text", ".data", ".rodata", ".sdata", ".sdata2", ".extab", ".extabindex")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--strict", action="store_true")
    args = ap.parse_args(argv)
    tracked = [Path(p) for p in subprocess.run(
        ["git", "ls-files", "src/GF7E01"], cwd=ROOT, capture_output=True, text=True
    ).stdout.split()]
    bad = []
    for src in tracked:
        if src.suffix not in (".c", ".cp"):
            continue
        obj = ROOT / "build" / "GF7E01" / "src" / f"{src.stem}.o"
        retail = M.unit_paths("main", src.stem)["retail"]
        if not obj.is_file() or not retail.is_file():
            continue
        built, want = M.section_bytes(obj), M.section_bytes(retail)
        for sec in SECTIONS:
            a, b = len(built.get(sec, b"")), len(want.get(sec, b""))
            if a != b:
                bad.append((src.name, sec, a, b))
                break
    print(f"audited {len(tracked)} committed sources: {len(bad)} mismatch")
    for name, sec, a, b in bad:
        print(f"  {name:44s} {sec:12s} built 0x{a:X} retail 0x{b:X}")
    return 1 if (bad and args.strict) else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
