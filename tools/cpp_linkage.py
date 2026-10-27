#!/usr/bin/env python3
"""Give a C++ translation unit C linkage for its C declarations.

m2c output saved as `.cp` keeps the original C symbol names only if the
declarations and definitions have C linkage. Without this, references come out
mangled (`fn_800D6DB4(void*)`) and the link fails. The leading declaration block
of a lifted file is exactly the set of C prototypes/globals, so it is wrapped in
`extern "C" { ... }`; class definitions are left alone.

    python3 tools/cpp_linkage.py src/GF7E01/<unit>.cp [--write]
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path


def process(text: str) -> str:
    if 'extern "C" {' in text:
        return text
    lines = text.splitlines()
    start = None
    end = None
    for i, line in enumerate(lines):
        stripped = line.strip()
        if stripped.startswith(("class ", "struct ", "namespace ")):
            break
        if re.match(r"^(?:extern\s+)?[A-Za-z_][\w \*]*\([^;]*\)\s*;\s*(?:/\*.*\*/)?$", stripped) \
                or re.match(r"^(?:__declspec\([^)]*\)\s*)?extern\s+[A-Za-z_]", stripped):
            if start is None:
                start = i
            end = i + 1
        elif stripped and start is not None and not stripped.startswith("//"):
            break
    if start is None or end is None:
        return text
    wrapped = (lines[:start] + ['extern "C" {'] + lines[start:end] + ["}"]
               + lines[end:])
    return "\n".join(wrapped) + "\n"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("files", nargs="+")
    ap.add_argument("--write", action="store_true")
    args = ap.parse_args(argv)
    changed = 0
    for f in args.files:
        p = Path(f)
        new = process(p.read_text())
        if new != p.read_text():
            changed += 1
            if args.write:
                p.write_text(new)
    print(f"{changed} file(s) {'updated' if args.write else 'would change'}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
