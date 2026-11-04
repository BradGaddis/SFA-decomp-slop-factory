#!/usr/bin/env python3
"""Print a unit's retail asm as bare `insn operands` lines, for authoring and for reading.

The dtk .s carries addresses and byte columns that are noise when the question is "what does
this body do"; this also annotates each `bl` with the callee name so a call chain is readable
in one screen.

    python3 tools/w_s10x_view.py main:fn_801D11A8 [more units...]
"""
from __future__ import annotations

import json
import re
import sys
from pathlib import Path

INV = Path("/var/tmp/w_s10x/inv.json")


def lines(path: Path) -> list[str]:
    out = []
    for line in path.read_text(errors="replace").splitlines():
        m = re.match(r"\s*/\*[^*]*\*/\s+(.*)$", line)
        if not m:
            lab = re.match(r"^(\.L_\w+):", line)
            if lab:
                out.append(f"{lab.group(1)}:")
            continue
        body = m.group(1).strip()
        if body.startswith("."):
            continue
        out.append("  " + body)
    return out


def main() -> int:
    reg = {r["unit"]: r for r in json.loads(INV.read_text())}
    for u in sys.argv[1:]:
        r = reg.get(u)
        if not r:
            print(f"{u}: not in slice")
            continue
        print(f"===== {u}  {r['text']} B  {r['compiler']} {' '.join(r['flags'])}")
        for ln in lines(Path(r["asm"])):
            print(ln)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
