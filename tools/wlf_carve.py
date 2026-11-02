#!/usr/bin/env python3
"""Carve a retail unit's body out of a translation unit already in the tree.

A large part of the unmatched small-main slice is the shipped Dolphin SDK: those
bodies are not a reconstruction target at all, they are functions of `src/sdk/**`
(and the generated `src/sdk_gen/**`) compiled with the right recipe. The unit list
is per-function, so the body has to be lifted out of its TU into a one-function
candidate before it can be measured.

This tool finds, for each unit, the TU that *defines* it (a prototype ending in `;`
is not a definition), extracts the balanced function body, and writes a candidate
that keeps the TU's prologue (includes, typedefs, macros, statics) and nothing else.
Grep for a name is not enough: the first pass of this idea matched 41 "bodies" of
which most were forward declarations.

    python3 tools/wlf_carve.py --units slice.psv --out /var/tmp/w_lenfirst/carved

Nothing is written to src/.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def defs_in(path: Path) -> dict[str, int]:
    """name -> line index of its definition (a body, not a prototype)."""
    lines = path.read_text(errors="replace").splitlines()
    out: dict[str, int] = {}
    for i, line in enumerate(lines):
        m = re.match(r"^[A-Za-z_][\w \t\*]*?([A-Za-z_]\w*)\s*\([^;]*\)\s*(\{)?\s*$", line)
        if not m:
            continue
        name = m.group(1)
        if m.group(2):
            out[name] = i
            continue
        # signature may wrap: the body's `{` is on a later line before any `;`
        for j in range(i + 1, min(i + 6, len(lines))):
            t = lines[j].strip()
            if t.startswith("{"):
                out[name] = i
                break
            if ";" in t or not t:
                break
    return out


def balanced(lines: list[str], start: int) -> str:
    depth = 0
    seen = False
    out = []
    for i in range(start, len(lines)):
        line = lines[i]
        out.append(line)
        for ch in line:
            if ch == "{":
                depth += 1
                seen = True
            elif ch == "}":
                depth -= 1
        if seen and depth <= 0:
            return "\n".join(out)
    return "\n".join(out)


def prologue(lines: list[str], upto: int) -> list[str]:
    """Everything before the first function body in the file: includes, types, globals."""
    keep = []
    for i in range(0, upto):
        line = lines[i]
        if re.match(r"^[A-Za-z_][\w \t\*]*\s*\(", line) and not line.rstrip().endswith(";"):
            break
        keep.append(line)
    return keep


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="/var/tmp/w_lenfirst/slice.psv")
    ap.add_argument("--out", default="/var/tmp/w_lenfirst/carved")
    ap.add_argument("--json", default="/var/tmp/w_lenfirst/carved.json")
    args = ap.parse_args(argv)

    units = [l.split("|")[0] for l in Path(args.units).read_text().splitlines()
             if l.strip()]
    order = [p for d in ("src/sdk", "src/sdk_gen") for p in sorted((ROOT / d).rglob("*.c"))]
    order += sorted((ROOT / "src" / "GF7E01").glob("*.c"))
    index: dict[str, list[Path]] = {}
    for p in order:
        for name in defs_in(p):
            index.setdefault(name, []).append(p)

    out = Path(args.out)
    out.mkdir(parents=True, exist_ok=True)
    found = {}
    for unit in units:
        paths = index.get(unit)
        if not paths:
            continue
        p = paths[0]
        lines = p.read_text(errors="replace").splitlines()
        start = defs_in(p)[unit]
        body = balanced(lines, start)
        pre = prologue(lines, start)
        text = "\n".join(pre + ["", body, ""])
        dst = out / f"{unit}.c"
        dst.write_text(text)
        found[unit] = {"src": str(p.relative_to(ROOT)), "lines": len(body.splitlines()),
                       "others": [str(q.relative_to(ROOT)) for q in paths[1:]]}
    Path(args.json).write_text(json.dumps(found, indent=1) + "\n")
    print(f"carved {len(found)} of {len(units)} units")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
