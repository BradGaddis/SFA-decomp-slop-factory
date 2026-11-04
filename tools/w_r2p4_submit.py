#!/usr/bin/env python3
"""Submit one verified unit: write its manifest and hand it to the wave's queue.

    python3 tools/w_r2p4_submit.py main:fn_8017C99C /var/tmp/w_r2p4/v/x.cp GC/1.3 \
        --flags="-O4,p -Cpp_exceptions off"

The manifest carries the exact measured recipe because integrate.py refuses one that does
not, and the queue pins the source bytes at submit time.
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = Path("/var/tmp/w_r2p4/manifests")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("src")
    ap.add_argument("compiler")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--post", default="")
    ap.add_argument("--wave", default="w_r2p4")
    a = ap.parse_args(argv)
    raw = [t for chunk in re.split(r",(?=-)", a.flags) for t in chunk.split()]
    entry = {"unit": a.unit, "src": str(Path(a.src).resolve()), "compiler": a.compiler,
             "flags": raw}
    if a.post:
        entry["post"] = a.post
    OUT.mkdir(parents=True, exist_ok=True)
    name = OUT / (a.unit.replace(":", "__") + ".json")
    name.write_text(json.dumps([entry], indent=1) + "\n")
    # A concurrent drain holds the sqlite write lock for a few seconds at a time. The queue
    # file is already written by the time the insert fails, and re-submitting the same
    # (unit, source) pair is a no-op for the queue, so retrying is safe and cheap.
    import time
    last = ""
    for attempt in range(12):
        proc = subprocess.run([sys.executable, str(ROOT / "tools" / "integrate.py"),
                               "--submit", str(name), "--wave", a.wave],
                              capture_output=True, text=True, cwd=str(ROOT))
        if proc.returncode == 0:
            print((proc.stdout or "").strip() or (proc.stderr or "").strip())
            return 0
        last = (proc.stderr or proc.stdout or "").strip()
        if "locked" not in last:
            break
        time.sleep(5 + attempt * 5)
    print(last[-1200:])
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
