#!/usr/bin/env python3
"""Compile one body to a path I name, without touching build/GF7E01/src.

Testing helper for lane109. Lives in scratch/tmp on purpose (outputs/testing only).
usage: probe.py <unit> <src> <compiler> <out.o> -- <flags...>
"""
import sys, subprocess
from pathlib import Path

ROOT = Path("/var/home/brad/Projects/starfox-decomp-v5")
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
import match as M  # noqa: E402

def main(argv):
    i = argv.index("--")
    unit, src, comp, out = argv[0], argv[1], argv[2], argv[3]
    flags = argv[i + 1:]
    module, _, name = unit.partition(":")
    if not name:
        module, name = "main", unit
    retail = M.unit_paths(module, name)["retail"]
    obj = Path(out)
    if not obj.is_absolute():
        obj = ROOT / obj
    ok, log, used = M.build_like_install(Path(src), obj, comp, flags, retail)
    print("ok=%s flags=%s obj=%s" % (ok, used, obj))
    if not ok:
        print(log[-3000:])
        return 1
    return 0

if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
