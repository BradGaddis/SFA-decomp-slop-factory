#!/usr/bin/env python3
"""w_m89b: compact reading listing for one retail unit.

Addresses and hex are noise when the job is to recover the source; label *targets resolved to
listing indices* are not, because branch layout is what the source has to reproduce.

    python3 tools/w_m89b_dis.py m8:fn_11_2FB50
    python3 tools/w_m89b_dis.py m8:fn_11_2FB50 --calls   # callee argument registers
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
LINE = re.compile(r"^/\* [0-9A-F]+ [0-9A-F]+ +[0-9A-F ]+ \*/\s+(\S+)\s*(.*)$")
LABEL = re.compile(r"^(\.L_[0-9A-Fa-f]+|\.L_\w+):$")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("--calls", action="store_true")
    a = ap.parse_args(argv)
    module, _, name = a.unit.partition(":")
    if not name:
        module, name = "main", a.unit
    base = ROOT / "build" / "GF7E01"
    p = (base / module / "asm" / f"{name}.s") if module != "main" else (base / "asm" / f"{name}.s")
    if not p.is_file():
        print(f"no such unit: {a.unit}", file=sys.stderr)
        return 1
    items: list[tuple[str, str, str]] = []
    for raw in p.read_text(errors="replace").splitlines():
        s = raw.strip()
        m = LABEL.match(s)
        if m:
            items.append(("label", m.group(1), ""))
            continue
        m = LINE.match(s)
        if m:
            items.append(("insn", m.group(1), m.group(2).strip()))
    index = {}
    n = 0
    for kind, x, _ in items:
        if kind == "label":
            index[x] = n
        else:
            n += 1
    i = 0
    for kind, x, ops in items:
        if kind == "label":
            print(f"      {x}:")
            continue
        show = ops
        m = re.match(r"^(b\w*|bdnz\w*|bdz\w*)\s+(\.L_[0-9A-Fa-f]+)$", show)
        if m and m.group(2) in index:
            show = f"{m.group(1)} -> {index[m.group(2)]}"
        print(f"{i:4d}  {x:10s} {show}")
        i += 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
