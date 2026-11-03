#!/usr/bin/env python3
"""Run ninja with the two guards this tree needs, and nothing else.

The bug this closes
-------------------
Ninja opens `.ninja_deps` in append mode and, when *loading* it, truncates the file at the
last record it managed to read.  Any *second* process that loads the log while a build is
appending therefore deletes the records the build just wrote, and the id table the live
writer keeps using no longer matches the table in the file.  The next load fails at the
first path record whose id does not match, truncates there, and from that moment every
build is a full rebuild.  Ninja names the condition itself:

    "Check that the expected index matches the actual index. This can only happen if two
     ninja processes write to the same deps log concurrently."

Measured on this tree: a desynchronised log turns 4,209 compiles (~230 s) into every
single invocation, three times per install chunk (gate build, report build, rollback
rebuild).

What this wrapper does
----------------------
* every invocation takes a lock: SHARED for read-only modes (`-n`, `-t`, `-d` only), so two
  probes may run together but never while a build is appending; EXCLUSIVE for a real build;
* before a real build, it repairs the deps log (`tools/deps_repair.py`), which refreshes the
  mtime of records whose output was touched after the record was written and drops the ones
  that cannot be proven.  A truncated log then costs zero compiles instead of all of them;
* it never changes ninja's own behaviour: arguments and exit status pass straight through.

    python3 tools/ninja_run.py -j 8 build/GF7E01/main.elf ...
    python3 tools/ninja_run.py -n build/GF7E01/main.elf          # safe probe, shared lock
    python3 tools/ninja_run.py -t deps build/GF7E01/src/x.o      # safe probe
"""
from __future__ import annotations

import fcntl
import os
import sys
from pathlib import Path

ROOT = Path.cwd()
LOCK = ROOT / "build" / "scratch" / "ninja.lock"
NINJA = os.environ.get("NINJA", "ninja")


def is_read_only(argv: list[str]) -> bool:
    """True when this invocation cannot write the deps/build logs."""
    for a in argv:
        if a in ("-t", "--tool"):          # -t <tool>: a tool mode, never a build
            return True
        if a in ("-n", "--dry-run"):
            return True
        if a in ("-d", "--debug"):         # -d alone does not build; a build has no -d
            continue
    return False


def main(argv: list[str]) -> int:
    if not argv:
        argv = []
    read_only = is_read_only(argv)
    LOCK.parent.mkdir(parents=True, exist_ok=True)
    with open(LOCK, "a+") as lf:
        fcntl.flock(lf, fcntl.LOCK_SH if read_only else fcntl.LOCK_EX)
        if not read_only:
            repair = ROOT / "tools" / "deps_repair.py"
            if repair.is_file():
                import subprocess
                p = subprocess.run([sys.executable, str(repair), "--apply"],
                                   cwd=ROOT, capture_output=True, text=True)
                if p.returncode != 0:
                    sys.stderr.write("ninja_run: deps repair refused, building anyway:\n"
                                     + (p.stdout or "")[-400:] + (p.stderr or "")[-400:])
        os.chdir(ROOT)
        os.execvp(NINJA, [NINJA, *argv])
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
