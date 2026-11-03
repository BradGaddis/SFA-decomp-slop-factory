#!/usr/bin/env python3
"""Carve one function out of a whole-TU reconstruction into its own translation unit.

A wave that reconstructs an entire original translation unit ends up with one source that
defines every split unit's function (w_tudecl's sweep is full of them, and `tu_decl` proves all
members exact). Such a source cannot be installed: a manifest entry replaces exactly one split
object, and the TU object defines six.

Carving at *source* level is exact and safe, unlike carving the object: MWCC compiles each C
function independently, so `prefix + one definition` produces the same instructions for that
function as the whole TU did, and the object then defines only the unit's symbol. The prefix
(everything before the first definition: includes, typedefs, externs, pragmas) is copied
verbatim, so declarations and section pragmas are unchanged.

A function that uses a `static` helper defined elsewhere in the TU is refused rather than
carved: the helper would be emitted into `.text` and the unit would no longer match (an
inlined-away helper is fine, but that has to be proven by the measurement, not assumed).

    python3 tools/w_main6_carve_src.py <tu.c> <symbol> <out.c>
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

TPAT = r"(?:void|u8|u16|u32|u64|s8|s16|s32|s64|int|char|short|long|unsigned|float|f32|f64|BOOL|M2C_UNK)"
DEF = re.compile(rf"^({TPAT}[\s\*]+)([A-Za-z_]\w*)\s*\([^;]*$")


def definitions(lines: list[str]) -> list[tuple[int, int, str]]:
    """(start, end, name) for every top-level function definition."""
    starts = []
    for i, line in enumerate(lines):
        m = DEF.match(line)
        if not m:
            continue
        # a definition's signature line ends without ';' and is at column 0
        if line.rstrip().endswith(";"):
            continue
        starts.append((i, m.group(2)))
    out = []
    for k, (i, name) in enumerate(starts):
        end = starts[k + 1][0] if k + 1 < len(starts) else len(lines)
        out.append((i, end, name))
    return out


def main(argv: list[str]) -> int:
    if len(argv) < 4:
        print(__doc__)
        return 2
    src, sym, out = Path(argv[1]), argv[2], Path(argv[3])
    lines = src.read_text().splitlines(keepends=True)
    defs = definitions(lines)
    target = next((d for d in defs if d[2] == sym), None)
    if target is None:
        print(f"w_main6_carve_src: {src.name} has no definition of {sym}")
        return 1
    first = min(d[0] for d in defs)
    prefix = lines[:first]
    start, end, _ = target
    body = lines[start:end]
    # trim trailing blank lines of the extracted block
    while body and not body[-1].strip():
        body.pop()
    text = "".join(prefix) + "\n" + "".join(body) + "\n"
    # refuse a carve that drags a static helper's code into the unit
    statics = re.findall(rf"^\s*static\s+{TPAT}[\s\*]+([A-Za-z_]\w*)\s*\(", "".join(prefix))
    for name in statics:
        if re.search(rf"\b{re.escape(name)}\b", "".join(body)):
            print(f"w_main6_carve_src: {sym} uses static helper {name}; not carved")
            return 3
    out.write_text(text)
    print(f"w_main6_carve_src: {src.name}: {sym} ({len(body)} lines) -> {out.name}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
