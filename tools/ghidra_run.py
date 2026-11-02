#!/usr/bin/env python3
"""Run Ghidra over the retail image and export its C, ready for ghidra_lift.

Two imports are possible and they are not equivalent:

* the linked ELF (`build/GF7E01/main.elf`) carries our symbol names but only exists when
  the tree builds, and a broken link currently blocks it;
* the retail DOL (`orig/GF7E01/sys/main.dol`) always exists and imports as a raw binary at
  its load address, but has no symbols — Ghidra names everything `FUN_xxxxxxxx`.

The second is the one that works while the build is being repaired, and it is not a
downgrade: function boundaries come from the project's own split (matched by entry
address), so `ghidra_lift --by-address` pairs every decompiled body to its unit.

    python3 tools/ghidra_run.py                 # DOL -> /tmp/opencode/ghidra_main.c
    python3 tools/ghidra_run.py --elf           # linked ELF instead

Analysis takes tens of minutes on this image; run it as a job, not in a shell call.
"""
from __future__ import annotations

import argparse
import os
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
GHIDRA = ROOT / "tools" / "ghidra_12.1.4_PUBLIC" / "support" / "analyzeHeadless"
PROJECT = Path("/tmp/opencode/ghidra_project")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--elf", action="store_true", help="import build/<ver>/main.elf")
    ap.add_argument("--out", default="/tmp/opencode/ghidra_main.c")
    ap.add_argument("--timeout", type=int, default=5400, help="per-call ceiling, seconds")
    ap.add_argument("--analysis-timeout", type=int, default=3600)
    a = ap.parse_args(argv)
    if not GHIDRA.is_file():
        print(f"ghidra_run: no analyzeHeadless at {GHIDRA}", file=sys.stderr)
        return 2
    PROJECT.mkdir(parents=True, exist_ok=True)
    if a.elf:
        target = ROOT / "build" / "GF7E01" / "main.elf"
        loader = ["-loader", "ElfLoader"]
    else:
        target = ROOT / "orig" / "GF7E01" / "sys" / "main.dol"
        loader = ["-loader", "BinaryLoader", "-loader-base", "0x80003100"]
    if not target.is_file():
        print(f"ghidra_run: missing {target}", file=sys.stderr)
        return 2
    env = dict(os.environ, GHIDRA_OUT=a.out)
    cmd = [str(GHIDRA), str(PROJECT), "gc",
           "-import", str(target),
           "-processor", "PowerPC:BE:32:Gekko", *loader,
           "-scriptPath", str(ROOT / "tools"),
           "-postScript", "ghidra_export.java",
           "-analysisTimeoutPerFile", str(a.analysis_timeout),
           "-deleteProject"]
    print(f"ghidra_run: {target.name} -> {a.out}", flush=True)
    proc = subprocess.run(cmd, cwd=ROOT, env=env, capture_output=True, text=True,
                          timeout=a.timeout)
    out = Path(a.out)
    size = out.stat().st_size if out.is_file() else 0
    print(proc.stdout[-1500:])
    if proc.returncode != 0:
        print(proc.stderr[-1500:], file=sys.stderr)
    print(f"ghidra_run: exit {proc.returncode}, {size} bytes of C", flush=True)
    return 0 if size else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
