#!/usr/bin/env python3
"""Turn a unit's global data definitions into extern declarations.

When a source file is compiled to replace its split object, any global object it
defines collides with the data the auto data units still emit. The shipped data
bytes already exist in those units, so the C unit only needs to *reference*
them. This tool rewrites only those top-level definitions that are already
named in symbols.txt, leaving local statics (which have no symbol) untouched.

    python3 tools/externize.py src/sdk/os/OSMemory.c --module main [--write]
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DATA_SECTIONS = {"data", "bss", "sbss", "sdata", "sdata2", "sbss2", "rodata"}


def top_level_statements(text: str):
    """Yield (start, end, statement) for top-level C statements."""
    depth = 0
    start = 0
    i = 0
    in_str = None
    while i < len(text):
        c = text[i]
        if in_str:
            if c == "\\":
                i += 2
                continue
            if c == in_str:
                in_str = None
        elif c in "\"'":
            in_str = c
        elif c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
        elif c == ";" and depth == 0:
            yield start, i + 1, text[start:i + 1]
            start = i + 1
        i += 1


def externize(path: Path, module: str, write: bool) -> tuple[int, int]:
    text = path.read_text()
    table = M.symbol_table(module)
    changed = kept = 0
    out = list(text)
    pieces = []
    last = 0
    for start, end, stmt in top_level_statements(text):
        stripped = stmt.strip()
        if stripped.startswith(("typedef", "#", "extern", "//", "/*")):
            continue
        m = re.match(
            r"(?P<type>[A-Za-z_][\w \t\*]*?)\b(?P<name>[A-Za-z_]\w*)\s*"
            r"(?P<arr>\[[^\]]*\])?\s*(?:=[^;]*)?;$", stripped, re.S)
        if not m:
            continue
        name = m.group("name")
        if "static" in m.group("type"):
            continue  # TU-local storage: it has no named symbol to reference
        info = table.get(name)
        if not info or info[2] != "object" or info[0] not in DATA_SECTIONS:
            continue
        repl = f"extern {m.group('type').strip()} {name}{m.group('arr') or ''};"
        pieces.append(text[last:start])
        pieces.append(repl)
        last = end
        changed += 1
    pieces.append(text[last:])
    result = "".join(pieces) if changed else text
    if write and changed:
        path.write_text(result)
    return changed, kept


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("files", nargs="+")
    ap.add_argument("--module", default="main")
    ap.add_argument("--write", action="store_true")
    args = ap.parse_args(argv)
    total = 0
    for f in args.files:
        n, _ = externize(Path(f), args.module, args.write)
        total += n
        print(f"{f}: {n} definitions externized")
    return 0 if total else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
