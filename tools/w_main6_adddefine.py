#!/usr/bin/env python3
"""Make a byte-exact body define the symbol the split names for the unit.

An SDK-derived body reproduces retail's instructions and relocations exactly but defines the
function under its shipped name (`DVDLowReadDiskID`) where the split's object says
`fn_8013BD5C`. The object then matches every section and is still refused, because the unit's
own symbol is missing (`integrate.preflight`: "defines none of the unit's symbols").

The repair is a name, not code: insert `#define <shipped> <split>` after the last `#include`,
so the definition and every reference in the same translation unit emit the split's symbol.

    python3 tools/w_main6_adddefine.py <src.c> <old> <new> <out.c>
"""
from __future__ import annotations

import re
import sys
from pathlib import Path


def main(argv: list[str]) -> int:
    if len(argv) < 5:
        print(__doc__)
        return 2
    src, old, new, out = Path(argv[1]), argv[2], argv[3], Path(argv[4])
    text = src.read_text()
    if not re.search(rf"\b{re.escape(old)}\b", text):
        print(f"w_main6_adddefine: {src.name} does not mention {old}")
        return 1
    lines = text.splitlines(keepends=True)
    last = -1
    for i, line in enumerate(lines):
        if re.match(r"\s*#\s*include\b", line):
            last = i
    directive = f"#define {old} {new}\n"
    if last < 0:
        lines.insert(0, directive)
    elif last + 1 < len(lines) and lines[last + 1].lstrip().startswith("#define"):
        j = last + 1
        while j < len(lines) and lines[j].lstrip().startswith("#define"):
            j += 1
        lines.insert(j, directive)
    else:
        lines.insert(last + 1, directive)
    out.write_text("".join(lines))
    print(f"w_main6_adddefine: {src.name}: {old} -> {new}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
