#!/usr/bin/env python3
"""Which compiler family built a retail object, read from its `.comment` header.

WHY THIS EXISTS
---------------
Every retail split object starts its `.comment` with the same bytes:

    CodeWarrior\\x08\\x02\\x03\\x00\\x01\\x01\\x02\\x00\\x16

A lane decoded that as "Compiler version 2.3.0.1" and filed "install GC/2.3" as the next lever
(defect #354). Measured, that is wrong: compiling the same one-liner with every installed
compiler shows the header is the *compiler family*, and `\\x08\\x02\\x03` is emitted by
GC/1.0, 1.1, 1.1p1, 1.2.5 and 1.2.5n - the 1.x CodeWarrior family - while GC/1.3-2.7 emit
`\\x0a\\x02\\x04\\x07` and the 3.0 family `\\x0e`/`\\x0f`.

So the retail image was built with a 1.x compiler for every unit, and a unit stuck behind an
inlining/LICM wall should be tried on 1.2.5n before any `-opt noloop` workaround is invented.

    python3 tools/comment_version.py build/GF7E01/obj/fn_80171A34.o
    python3 tools/comment_version.py --unit main:fn_80171A34
    python3 tools/comment_version.py --glob 'build/GF7E01/obj/*.o' --summary
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MAGIC = b"CodeWarrior"

# (header bytes after "CodeWarrior", family, the installed versions that emit them). Measured by
# compiling `int f(int a){return a+1;}` with every compiler in build/tools/compilers/GC.
FAMILIES = [
    (b"\x08\x02\x03\x00", "gc-1.x", ["GC/1.0", "GC/1.1", "GC/1.1p1", "GC/1.2.5", "GC/1.2.5n"]),
    (b"\x0a\x02\x04\x02", "gc-1.3", ["GC/1.3", "GC/1.3.2", "GC/1.3.2r"]),
    (b"\x0a\x02\x04\x07", "gc-2.x", ["GC/2.0", "GC/2.0p1", "GC/2.5", "GC/2.6"]),
    (b"\x0b\x02\x04\x07", "gc-2.7", ["GC/2.7"]),
    (b"\x0e\x04\x00\x00", "gc-3.0a3", ["GC/3.0a3", "GC/3.0a3.2", "GC/3.0a3.3", "GC/3.0a3.4"]),
    (b"\x0f\x04\x00\x00", "gc-3.0a5", ["GC/3.0a5", "GC/3.0a5.2"]),
]


def header_of(obj: Path) -> bytes:
    blob = obj.read_bytes()
    i = blob.find(MAGIC)
    return blob[i:i + 0x2C] if i >= 0 else b""


def classify(obj: Path) -> dict:
    hdr = header_of(obj)
    if not hdr:
        return {"object": str(obj), "family": None, "candidates": [],
                "note": "no CodeWarrior .comment in this object"}
    key = hdr[len(MAGIC):len(MAGIC) + 4]
    for pat, family, versions in FAMILIES:
        if key.startswith(pat[:len(key)]) or key == pat:
            return {"object": str(obj), "family": family, "candidates": versions,
                    "header": hdr[:0x20].hex(),
                    "note": ("retail was built by this family; try these versions BEFORE "
                             "inventing an -opt workaround")}
    return {"object": str(obj), "family": "unknown", "candidates": [],
            "header": hdr[:0x20].hex(),
            "note": "header does not match any installed compiler family"}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("obj", nargs="?")
    ap.add_argument("--unit")
    ap.add_argument("--glob")
    ap.add_argument("--summary", action="store_true")
    a = ap.parse_args(argv)
    import json

    if a.unit:
        module, _, name = a.unit.partition(":")
        module = module if ":" in a.unit else "main"
        base = ROOT / "build" / "GF7E01" / ("obj" if module in ("", "main") else f"{module}/obj")
        a.obj = str(base / f"{name}.o")
    if a.glob:
        rows = [classify(p) for p in sorted(ROOT.glob(a.glob))]
        if a.summary:
            import collections
            fam = collections.Counter(r["family"] for r in rows)
            print(json.dumps({"objects": len(rows), "families": dict(fam)}, indent=1))
            return 0
        print(json.dumps(rows, indent=1))
        return 0
    if not a.obj:
        ap.error("need an object path, --unit or --glob")
    print(json.dumps(classify(Path(a.obj)), indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
