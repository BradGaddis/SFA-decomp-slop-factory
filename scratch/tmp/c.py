#!/usr/bin/env python3
"""temp compile helper for lane127 - compiles one body to a fixed object path."""
import sys, pathlib
ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import match as M

src = pathlib.Path(sys.argv[1]).resolve()
obj = pathlib.Path(sys.argv[2]).resolve()
compiler = sys.argv[3] if len(sys.argv) > 3 else "GC/2.6"
flags = sys.argv[4].split() if len(sys.argv) > 4 and sys.argv[4] else ["-O4,p"]
r = M.build(src, obj, mw_version=compiler, extra=flags)
print(r[0], r[1][-500:] if not r[0] else "")
