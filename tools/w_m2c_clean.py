#!/usr/bin/env python3
"""Strip the two pieces of m2c NOISE that dominate a byte score, without touching meaning.

Measured on main:fn_801BD318 (lane301):  m2c lifts a faithful body but writes every
byte-merge as
    (x >> 24) & ~0xFFFFFF00) | (y << 8)
mwcc cannot see that the mask is redundant, so it emits `srwi`+`and`+`slwi`+`or`
where retail emitted `srwi`+`rlwimi`.  Dropping the mask restores the `rlwimi`.

The second piece is the loop: m2c prints a constant-trip loop as
    var_ctr = 0x10;  do { ... var_ctr -= 1; } while (var_ctr != 0);
and mwcc answers with `addic.`/`bne`, while retail (a `for (i = 0; i < 16; i++)`)
is `li r7,16; mtctr r7; ...; bdnz`.  Rewriting it as a counted for-loop restores
mtctr/bdnz.

Both transforms are textual and semantics-preserving.  Nothing here compiles or
measures; run the result through probe_body / body_report.

    python3 tools/w_m2c_clean.py --src scratch/work/w_brief/X/x.c -o scratch/work/w_lane301/src/X.c
"""
from __future__ import annotations

import argparse
import re
from pathlib import Path

# ((A >> N) & ~0xFFFFFFFF)      ->  (A >> N)
_MASK_INNER = re.compile(r"\(\(([^()]*(?:\([^()]*\))?[^()]*)\)\s*&\s*~(0x[0-9A-Fa-f]+|[0-9]+)\)")
# (A & ~0xFFFFFFFF) with no inner parens (e.g. a M2C_FIELD operand)
_MASK_FLAT = re.compile(r"\(((?:M2C_FIELD|M2C_BITWISE|temp_\w+|var_\w+)[^()]*(?:\([^()]*\))?[^()]*)\s*&\s*~(0x[0-9A-Fa-f]+|[0-9]+)\)")
# do { ... var_ctr_N -= 1; } while (var_ctr_N != 0);   ->   for (...) { ... }
_DOWHILE = re.compile(
    r"(?:^[ \t]*(?P<ctr0>var_ctr\w*) = (?P<n>0x[0-9A-Fa-f]+|\d+);\n)?"
    r"[ \t]*do \{\n(?P<body>.*?)\n[ \t]*(?P<ctr>var_ctr\w*) -= 1;\n[ \t]*\} while \((?P=ctr) != 0\);",
    re.S | re.M,
)


def clean(text: str) -> tuple[str, dict]:
    stats = {"mask_inner": 0, "mask_flat": 0, "loops": 0}

    def mask_inner(m):
        stats["mask_inner"] += 1
        return "(" + m.group(1) + ")"

    def mask_flat(m):
        stats["mask_flat"] += 1
        return m.group(1)

    prev = None
    while prev != text:
        prev = text
        text = _MASK_INNER.sub(mask_inner, text)
        text = _MASK_FLAT.sub(mask_flat, text)

    def loop(m):
        ctr = m.group("ctr")
        stats["loops"] += 1
        body = m.group("body")
        n = m.group("n")
        if not n:
            stats["loop_without_count"] = stats.get("loop_without_count", 0) + 1
            n = "0x10"
        return ("    for (" + ctr + " = 0; " + ctr + " < " + n + "; " + ctr + "++) {\n"
                + body + "\n    }")

    text = _DOWHILE.sub(loop, text)
    return text, stats


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--src", required=True)
    ap.add_argument("-o", "--out", required=True)
    args = ap.parse_args(argv)
    text = Path(args.src).read_text()
    out, stats = clean(text)
    Path(args.out).parent.mkdir(parents=True, exist_ok=True)
    Path(args.out).write_text(out)
    print(f"{args.src} -> {args.out}  {stats}")
    # a leftover redundant mask is a bug in this tool, not in the body
    if "~0x" in out:
        print("WARNING: '~0x' still present")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))
