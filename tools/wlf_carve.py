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


def body_ranges(lines: list[str]) -> list[tuple[int, int]]:
    """(start, end) line ranges of every top-level function definition.

    A brace-depth scan, not a signature regex: the regex missed any signature that
    wrapped or that a macro built, and a missed signature left that function's tail
    in the output as bare `}` lines (which is exactly how a whole emitted batch
    failed with `declaration syntax error`).
    """
    out = []
    depth = 0
    start = None
    buf: list[str] = []
    for i, line in enumerate(lines):
        if start is None and depth == 0:
            # a signature can wrap: accumulate the head until the brace arrives
            buf.append(line.split("{")[0])
            if ";" in line:
                buf = []
        for ch in line:
            if ch == "{":
                depth += 1
            elif ch == "}":
                depth -= 1
        if start is None and depth > 0:
            head = " ".join(buf)
            if ")" in head and not head.lstrip().startswith(
                    ("typedef", "struct", "union", "enum")) and "=" not in head:
                start = i
            buf = []
        elif start is not None and depth <= 0:
            out.append((start, i))
            start = None
            buf = []
    return out


def file_scope(lines: list[str], target: tuple[int, int]) -> list[str]:
    """The TU minus every function body except the target's.

    Keeping only the text *before* the first function dropped the statics declared
    further down the file, which is why a whole class of carved bodies failed with
    `undefined identifier`. The file's file-scope declarations belong to the target
    too, wherever they sit.
    """
    keep = []
    for lo, hi in body_ranges(lines):
        if (lo, hi) == target:
            continue
        keep.append((lo, hi))
    out = []
    skip = set()
    for lo, hi in keep:
        skip.update(range(lo, hi + 1))
    for i, line in enumerate(lines):
        if i in skip:
            continue
        out.append(line)
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="/var/tmp/w_lenfirst/slice.psv")
    ap.add_argument("--out", default="/var/tmp/w_lenfirst/carved")
    ap.add_argument("--json", default="/var/tmp/w_lenfirst/carved.json")
    ap.add_argument("--runs", default="",
                    help="sdk_match runs.json: carve exactly the (unit, func, file) "
                         "triples it proved, which is how a fn_XXXX unit whose retail "
                         "name differs from the SDK symbol gets its body")
    ap.add_argument("--aliases", default="",
                    help="psv 'unit|source-symbol-name' for units whose retail name "
                         "differs from the name the SDK source used")
    args = ap.parse_args(argv)

    explicit: dict[str, tuple[Path, str]] = {}
    if args.runs:
        import json
        for r in json.loads(Path(args.runs).read_text())["runs"]:
            if len(r.get("units") or []) != 1 or len(r.get("funcs") or []) != 1:
                continue
            explicit[r["units"][0]] = (ROOT / r["file"], r["funcs"][0])
    units = [l.split("|")[0] for l in Path(args.units).read_text().splitlines()
             if l.strip()]
    if explicit:
        units = sorted(explicit)
    order = [p for d in ("src/sdk", "src/sdk_gen") for p in sorted((ROOT / d).rglob("*.c"))]
    order += sorted((ROOT / "src" / "GF7E01").glob("*.c"))
    index: dict[str, list[Path]] = {}
    for p in order:
        for name in defs_in(p):
            index.setdefault(name, []).append(p)

    aliases: dict[str, str] = {}
    if args.aliases:
        for line in Path(args.aliases).read_text().splitlines():
            k, _, v = line.partition("|")
            if k and v:
                aliases[k] = v

    out = Path(args.out)
    out.mkdir(parents=True, exist_ok=True)
    found = {}
    for unit in units:
        symbol = aliases.get(unit, unit)
        if unit in explicit:
            p, symbol = explicit[unit]
            paths = [p]
        else:
            paths = index.get(symbol)
            if not paths:
                continue
            p = paths[0]
        lines = p.read_text(errors="replace").splitlines()
        defs = defs_in(p)
        if symbol not in defs:
            # a signature the line parser does not recognize (a macro-built name, a
            # wrapped parameter list): fall back to the first `symbol(` body in the file
            m = re.search(rf"(?m)^[^\n]*\b{re.escape(symbol)}\s*\(", p.read_text(errors="replace"))
            if not m:
                continue
            start = p.read_text(errors="replace")[:m.start()].count("\n")
        else:
            start = defs[symbol]
        body = balanced(lines, start)
        target = next(((lo, hi) for lo, hi in body_ranges(lines)
                       if lo == start), (start, start))
        if symbol != unit:
            body = re.sub(rf"\b{re.escape(symbol)}\b", unit, body)
        pre = file_scope(lines, target)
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
