#!/usr/bin/env python3
"""Generate the known structural variants of a candidate source and score them.

The levers that close units on their own, applied mechanically:

  R   `__restrict` on every pointer parameter, and on each pointer parameter alone
      (an aliasing barrier is what lets mwcc keep a field load across a store, and that
      shows up as a register-number or reload difference in one instruction)
  Q   the function's parameter declaration order left alone, but the body's two-arm if
      inverted, because retail's arm is often the trailing block
  S   `__declspec(section ...)` untouched; the unit's own file copied verbatim first

    python3 tools/w_r2p4_levers.py --unit main:fn_X --src /var/tmp/x.c --out /var/tmp/w_r2p4/lev
    python3 tools/w_r2p4_try.py --unit main:fn_X --dir /var/tmp/w_r2p4/lev --compiler GC/2.6

Variants land as files so `w_r2p4_try` scores them like any other candidate, and the exact
winning file is what gets submitted.
"""
from __future__ import annotations

import argparse
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def split_params(params: str) -> list[str]:
    out, depth, cur = [], 0, ""
    for ch in params:
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur)
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur)
    return out


def find_definition(text: str) -> tuple[str, int, int, str] | None:
    """Return (name, start, end, params) of the function definition with the body in `text`."""
    for m in re.finditer(r"^([A-Za-z_][\w \t\*]*?)\b(\w+)\s*\(([^;{)]*)\)\s*\{", text, re.M):
        return m.group(2), m.start(), m.end(), m.group(3)
    return None


def param_name(param: str) -> str:
    p = param.strip()
    p = re.sub(r"^\s*(const|volatile|register|static)\s+", "", p)
    m = re.search(r"(\w+)\s*(\[[^\]]*\])?\s*$", p)
    return m.group(1) if m else ""


def variant_restrict(text: str, only: str | None) -> str | None:
    found = find_definition(text)
    if not found:
        return None
    name, start, end, params = found
    parts = split_params(params)
    changed = False
    new_parts = []
    for part in parts:
        is_ptr = "*" in part
        pname = param_name(part)
        if is_ptr and (only is None or pname == only) and "__restrict" not in part:
            new_parts.append(re.sub(r"(\w+)(\s*)$", r"\1 __restrict\2", part.rstrip(), count=1))
            changed = True
        else:
            new_parts.append(part)
    if not changed:
        return None
    sig_start = text.rfind("(", start, end)
    return text[:sig_start + 1] + ", ".join(new_parts) + text[end - 1:]


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--src", required=True)
    ap.add_argument("--out", required=True)
    a = ap.parse_args(argv)
    text = Path(a.src).read_text()
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    stem = a.unit.replace(":", "__")
    written = []
    (out / f"{stem}_base{Path(a.src).suffix}").write_text(text)
    written.append("base")
    allr = variant_restrict(text, None)
    if allr:
        (out / f"{stem}_Rall{Path(a.src).suffix}").write_text(allr)
        written.append("Rall")
        found = find_definition(text)
        for part in split_params(found[3]):
            if "*" in part:
                pname = param_name(part)
                one = variant_restrict(text, pname)
                if one and one != allr:
                    (out / f"{stem}_R_{pname}{Path(a.src).suffix}").write_text(one)
                    written.append(f"R_{pname}")
    print(f"{a.unit}: wrote {len(written)} variant(s): {', '.join(written)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))
