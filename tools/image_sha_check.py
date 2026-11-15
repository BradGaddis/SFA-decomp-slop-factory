#!/usr/bin/env python3
"""Every artefact in config/<ver>/build.sha1 still hashes to the expected value.

WHY THIS EXISTS
---------------
`build_check.py` asks ninja what it WOULD rebuild; it never looks at the image. So a tree can
report "0 pending edges" while `build/GF7E01/main.dol` on disk is a stale or half-linked file
(the hash list is the project's own statement of what the build must produce). This is the cheap
end-to-end check: hash the artefacts and compare, no compiler, no link, ~10 files.

    python3 tools/image_sha_check.py            # compare, exit 1 on any mismatch
    python3 tools/image_sha_check.py --quiet    # exit code only
    python3 tools/image_sha_check.py --rebuild  # run ninja first, then compare

`--rebuild` is what the orchestrator runs before a promotion; it takes minutes and MWCC
serialises, so do not run it while lanes are compiling.
"""
from __future__ import annotations

import argparse
import hashlib
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
VERSION = "GF7E01"


def expected(version: str = VERSION) -> dict[str, str]:
    path = ROOT / "config" / version / "build.sha1"
    if not path.is_file():
        return {}
    out = {}
    for line in path.read_text().splitlines():
        parts = line.split()
        if len(parts) >= 2:
            out[parts[-1]] = parts[0].lower()
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--quiet", action="store_true")
    ap.add_argument("--rebuild", action="store_true")
    a = ap.parse_args(argv)
    if a.rebuild:
        proc = subprocess.run(["ninja"], cwd=ROOT, capture_output=True, text=True)
        if proc.returncode != 0:
            print("image_sha_check: ninja failed:", file=sys.stderr)
            print(((proc.stdout or "") + (proc.stderr or ""))[-2000:], file=sys.stderr)
            return 1
    want = expected()
    if not want:
        print("image_sha_check: config/<ver>/build.sha1 is missing or empty", file=sys.stderr)
        return 1
    bad, missing = [], []
    for rel, sha in sorted(want.items()):
        p = ROOT / rel
        if not p.is_file():
            missing.append(rel)
            continue
        got = hashlib.sha1(p.read_bytes()).hexdigest()
        if got != sha:
            bad.append((rel, sha, got))
    if not a.quiet:
        print(f"image_sha_check: {len(want) - len(bad) - len(missing)}/{len(want)} artefact(s) "
              f"match config/{VERSION}/build.sha1")
        for rel in missing[:5]:
            print(f"  MISSING {rel}")
        for rel, w, g in bad[:5]:
            print(f"  MISMATCH {rel}: expected {w[:12]} got {g[:12]}")
    return 1 if (bad or missing) else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
