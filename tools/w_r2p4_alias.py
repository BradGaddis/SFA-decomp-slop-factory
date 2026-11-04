#!/usr/bin/env python3
"""Parameter-alias variants: copy a parameter into a local and use the local everywhere.

Retail's bodies often keep a parameter alive in its home register and read it there rather
than from the incoming argument register. mwcc does that when the source copies the parameter
into a local, so the alias is a source-level fact, not a flag: the measured effect on this
project is 72 % -> 100 % and 71 % -> 100 % on two units.

    python3 tools/w_r2p4_alias.py --unit main:fn_X --src /var/tmp/x.c --out /var/tmp/w_r2p4/alias

Writes one variant per parameter (and one that aliases every parameter) so w_r2p4_try can
score them. Uses of the parameter inside the body are rewritten as whole words only.
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "w_r2p4_levers.py"))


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


def find_body(text: str):
    m = re.search(r"^[\w \t\*]*?\b(\w+)\s*\(([^;{)]*)\)\s*\{", text, re.M)
    if not m:
        return None
    start = m.end()
    depth = 1
    i = start
    while i < len(text) and depth:
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
        i += 1
    return m, start, i - 1


def param_type_and_name(part: str) -> tuple[str, str] | None:
    p = part.strip()
    if not p or p == "void":
        return None
    m = re.match(r"^(.*?)(\w+)\s*(\[[^\]]*\])?$", p)
    if not m:
        return None
    return (m.group(1).strip() or "int"), m.group(2)


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--src", required=True)
    ap.add_argument("--out", required=True)
    a = ap.parse_args(argv)
    text = Path(a.src).read_text()
    found = find_body(text)
    if not found:
        print("no definition found")
        return 1
    m, body_start, body_end = found
    params = [param_type_and_name(p) for p in split_params(m.group(2))]
    params = [p for p in params if p]
    if not params:
        print("no parameters")
        return 1
    body = text[body_start:body_end]
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    stem = a.unit.replace(":", "__")
    suffix = Path(a.src).suffix

    def alias(names, label):
        new_body = body
        decls = []
        for typ, name in names:
            local = f"{name}_a"
            decls.append(f"    {typ} {local} = {name};")
            new_body = re.sub(r"\b%s\b" % re.escape(name), local, new_body)
        # the declarations must go in front of the body
        lead = "\n".join(decls) + "\n"
        new_text = (text[:body_start] + "\n" + lead + new_body.lstrip("\n") + text[body_end:])
        (out / f"{stem}_{label}{suffix}").write_text(new_text)

    if len(params) > 1:
        alias(params, "Aall")
    for p in params:
        alias([p], f"A_{p[1]}")
    print(f"{a.unit}: wrote alias variants for {[p[1] for p in params]}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
