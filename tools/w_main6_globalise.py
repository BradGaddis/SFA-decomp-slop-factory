#!/usr/bin/env python3
"""Make a unit's own symbol global when retail defines it as global.

A carved SDK body keeps the original TU's `static` on the function it was renamed onto. The
object then defines the split's symbol as a local (`t`) where retail's has it global (`T`), and
`install_units` drops the unit after the whole compile with "symbol binding 't' but retail has
'T'". `match.score` cannot see the difference, so the unit measures 100 % and is still refused.

This rewrites only the definition of the named symbol (and a matching prototype if the source
declares one), leaving every other `static` alone - a local helper must stay local.

    python3 tools/w_main6_globalise.py <src.c> <symbol> <out.c>
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

TYPES = r"(?:void|u8|u16|u32|u64|s8|s16|s32|s64|int|char|short|long|unsigned|float|f32|f64|BOOL)"


def main(argv: list[str]) -> int:
    if len(argv) < 4:
        print(__doc__)
        return 2
    src, sym, out = Path(argv[1]), argv[2], Path(argv[3])
    text = src.read_text()
    pat = re.compile(rf"(^|\n)([ \t]*)static[ \t]+({TYPES}[\s\*]+){re.escape(sym)}[ \t]*\(")
    new, n = pat.subn(rf"\1\2\3{sym}(", text)
    if n == 0:
        # a prototype-only declaration is not enough: the definition must carry the change
        print(f"w_main6_globalise: no static definition of {sym} in {src.name}")
        return 1
    out.write_text(new)
    print(f"w_main6_globalise: {src.name}: {n} occurrence(s) of static {sym} -> global")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
