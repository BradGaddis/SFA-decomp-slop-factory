#!/usr/bin/env python3
"""Build a candidate TU source for a cluster from a shipped SDK source file.

The DOL was split per function; the original build compiled translation units.
Where a cluster of adjacent split units corresponds to a shipped SDK source in
`src/sdk/`, we already own the original text. This tool extracts, from that file,
the file prelude (includes, macros, types, statics) plus the function definitions
that belong to the cluster, in file order, and writes one candidate TU source.

    python3 tools/tu_sdk.py --start 0x80137460 --end 0x80138A4C \
        --source src/sdk/exi/EXIBios.c --out /tmp/opencode/tu_exi.c
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEF = re.compile(r"^[A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)\s*\([^;]*$")


def cluster_units(start: int, end: int) -> list[str]:
    cur = None
    out = []
    for line in (ROOT / "config" / "GF7E01" / "splits.txt").read_text().splitlines():
        m = re.match(r"^(\S+):$", line)
        if m:
            cur = m.group(1)
            continue
        m = re.match(r"^\t\.text\s+start:0x([0-9A-Fa-f]+)", line)
        if m and cur:
            a = int(m.group(1), 16)
            if start <= a < end:
                out.append(cur)
    return out


def split_functions(text: str) -> tuple[str, list[tuple[str, str]]]:
    """Return (prelude, [(name, block)]) preserving file order."""
    lines = text.splitlines(keepends=True)
    funcs: list[tuple[str, str]] = []
    i = 0
    prelude_end = len(lines)
    while i < len(lines):
        line = lines[i]
        if line and not line[0].isspace() and not line.startswith(("#", "}", "/*", "//")):
            m = DEF.match(line.rstrip("\n"))
            if m and ";" not in line:
                # collect until brace depth returns to zero
                block = []
                depth = 0
                started = False
                j = i
                while j < len(lines):
                    cur = lines[j]
                    block.append(cur)
                    depth += cur.count("{") - cur.count("}")
                    if "{" in cur:
                        started = True
                    if started and depth <= 0:
                        break
                    j += 1
                if started and depth <= 0:
                    funcs.append((m.group(1), "".join(block)))
                    if prelude_end == len(lines):
                        prelude_end = i
                    i = j + 1
                    continue
        i += 1
    return "".join(lines[:prelude_end]), funcs


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--start", type=lambda s: int(s, 0), required=True)
    ap.add_argument("--end", type=lambda s: int(s, 0), required=True)
    ap.add_argument("--source", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--all", action="store_true", help="keep every function in the file")
    args = ap.parse_args(argv)
    units = cluster_units(args.start, args.end)
    src = (ROOT / args.source).read_text()
    prelude, funcs = split_functions(src)
    wanted = set(units)
    keep = [name for name, _ in funcs if args.all or name in wanted]
    missing = [u for u in units if u not in {n for n, _ in funcs}]
    out = [prelude.rstrip() + "\n\n"]
    for name, block in funcs:
        if name in keep:
            out.append(block.rstrip() + "\n\n")
    Path(args.out).write_text("".join(out))
    print(f"cluster units: {len(units)}  matched in source: {len(keep)}  "
          f"missing: {', '.join(missing[:6])}{' ...' if len(missing) > 6 else ''}")
    print(f"wrote {args.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
