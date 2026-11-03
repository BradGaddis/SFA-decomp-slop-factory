#!/usr/bin/env python3
"""w_blob_cmt.py - print the .comment version bytes mwcc stamps into an object.

The retail REL objects carry a `CodeWarrior` .comment whose payload starts with
three version bytes. That is a compiler fingerprint independent of codegen, so it
pins the toolchain instead of guessing it from match percentages.

usage: w_blob_cmt.py <compiler> [flags...]   # compiles a trivial TU and prints the stamp
       w_blob_cmt.py --retail m4/fn_8_31D7C  # prints the retail stamp
"""
import sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M

TMP = Path("/var/tmp/w_blob/tmp")
TMP.mkdir(parents=True, exist_ok=True)


def stamp(path):
    d = Path(path).read_bytes()
    i = d.find(b"CodeWarrior")
    return d[i:i + 32] if i >= 0 else None


def main():
    if sys.argv[1] == "--retail":
        mod, _, unit = sys.argv[2].partition("/")
        p = M.unit_paths(mod, unit)["retail"]
        print(mod, unit, stamp(p))
        return 0
    comp = sys.argv[1]
    flags = sys.argv[2:] or ["-O4,p"]
    src = TMP / "cmt.c"
    src.write_text("int f(int a){return a+1;}\n")
    obj = TMP / f"cmt_{comp.replace('/','_')}.o"
    ok, log = M.build(src, obj, comp, flags)
    print(comp, ok, stamp(obj) if obj.is_file() else None)
    return 0


if __name__ == "__main__":
    sys.exit(main())
