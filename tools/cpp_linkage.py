#!/usr/bin/env python3
"""Give C declarations in a C++ translation unit C linkage.

m2c output compiled as `.cp` mangles every reference unless the declaration is
`extern "C"`. This rewrites only top-level prototypes (lines at column 0 that
end with `;` and contain a call), leaving definitions, classes and statements
untouched; `extern T f(...)` becomes `extern "C" T f(...)`.

    python3 tools/cpp_linkage.py src/GF7E01/<unit>.cp [--write]
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

PROTO = re.compile(r"^(?:extern\s+)?[A-Za-z_][\w \t\*]*?\b\w+\s*\([^;{}]*\)\s*;\s*(?:/\*.*\*/)?$")


def process(text: str) -> str:
    out = []
    for line in text.splitlines():
        if 'extern "C"' not in line and PROTO.match(line.strip()) and line == line.lstrip():
            if line.startswith("extern "):
                line = 'extern "C" ' + line[len("extern "):]
            else:
                line = 'extern "C" ' + line
        out.append(line)
    return "\n".join(out) + "\n"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("files", nargs="+")
    ap.add_argument("--write", action="store_true")
    args = ap.parse_args(argv)
    changed = 0
    for f in args.files:
        p = Path(f)
        before = p.read_text()
        after = process(before)
        if after != before:
            changed += 1
            if args.write:
                p.write_text(after)
    print(f"{changed} file(s) {'updated' if args.write else 'would change'}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
