#!/usr/bin/env python3
"""Generate spelling variants of a cleaned m2c body and score them in one call.

Three levers, all measured on main:fn_801BD318 (lane301):
  swap   - operand order of a commutative `|` decides which side mwcc uses as the
           rlwimi base register; retail's `srwi; mr; rlwimi ...,0,23` form only
           appears when the right-shift term is the FIRST operand.
  u32    - m2c types an `lwz`-loaded temp `s32`; the shift/or chain then takes the
           signed path.  All-u32 is what the retail codegen shows.
  cast   - `M2C_FIELD(..., s32 *, k)` -> `u32 *`.

    python3 tools/w_m2c_variants.py --src BODY.c --out DIR [--label base]
"""
from __future__ import annotations

import argparse
import re
from pathlib import Path

_OR = re.compile(r"\(([^()|]*(?:\([^()]*\))?[^()|]*?)\) \| \(([^()|]*(?:\([^()]*\))?[^()|]*?)\)")


def swap_or(text: str) -> str:
    def sub(m):
        a, b = m.group(1), m.group(2)
        # only swap when exactly one side is a shift-right (the rlwimi base choice)
        if ">>" in a and "<<" in b:
            return "(" + b + ") | (" + a + ")"
        return m.group(0)
    return _OR.sub(sub, text)


def to_u32(text: str) -> str:
    text = re.sub(r"\bs32 (temp_|var_|case_)", r"u32 \1", text)
    text = text.replace(", s32 *,", ", u32 *,")
    return text


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--src", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--label", default="base")
    a = ap.parse_args(argv)
    text = Path(a.src).read_text()
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    variants = {"base": text, "swap": swap_or(text)}
    variants["u32"] = to_u32(text)
    variants["swap_u32"] = to_u32(swap_or(text))
    made = []
    for name, body in variants.items():
        p = out / f"{a.label}_{name}.c"
        p.write_text(body)
        made.append(str(p))
    print("\n".join(made))


if __name__ == "__main__":
    main(__import__("sys").argv[1:])
