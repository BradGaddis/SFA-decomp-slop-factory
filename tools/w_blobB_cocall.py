#!/usr/bin/env python3
"""w_blobB_cocall.py - group the lwfree host family by the helpers it calls.

Two units that call the same three or four out-of-line helpers are in the same
subsystem, share struct layouts, and are best reconstructed together even when
their instruction streams differ.  This prints the call/global-reference graph of
each unit in the family, then the largest groups under several thresholds.

    python3 tools/w_blobB_cocall.py                 # census
    python3 tools/w_blobB_cocall.py fn_8_89BC ...   # detail for units
"""
from __future__ import annotations

import json
import re
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ASM = ROOT / "build/GF7E01/m4/asm"
DEFAULT_LIST = Path("/tmp/opencode/m4_half_b.json")

CALL = re.compile(r"\tbl (\S+)")
SYM = re.compile(r"(?:lbl_8_\w+|__files|abort)")


def refs(unit: str) -> tuple[set[str], set[str]]:
    t = (ASM / f"{unit}.s").read_text()
    calls = {m.group(1) for m in CALL.finditer(t)}
    glbl = set(SYM.findall(t)) - {"lbl_8_rodata_304", "lbl_8_rodata_330",
                                 "lbl_8_rodata_364", "__files", "abort"}
    return calls, glbl


def main(argv: list[str]) -> int:
    units = json.loads(DEFAULT_LIST.read_text())
    if argv:
        units = argv
    g: dict[str, set[str]] = {}
    for u in units:
        c, d = refs(u)
        g[u] = c | d
        print(f"{u:14s} calls={sorted(c)} globals={len(d)}")
    if argv:
        return 0
    # greedy group by overlap
    for thr in (4, 3, 2):
        groups = defaultdict(list)
        for u, s in g.items():
            for sym in s:
                if not sym.startswith(("lbl_8_", "fn_8_")) or sym.startswith("lbl_8_"):
                    continue
                groups[sym].append(u)
        multi = {k: v for k, v in groups.items()
                 if len(v) >= 3 and not k.startswith("lbl_8_")}
        print(f"\n== helpers called by >=3 units (core {thr}):")
        for k, v in sorted(multi.items(), key=lambda kv: -len(kv[1])):
            print(f"  {k:14s} {len(v):2d}  {' '.join(v)}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
