#!/usr/bin/env python3
"""Cluster the wave's units by machine-code shape.

"Same shape" means the same mnemonic sequence with every immediate, branch target and
symbol folded to a placeholder: two units in a cluster differ only in constants and callee
names, so one body closes all of them. This is the family lever — a wave's throughput is
one body per cluster, not one body per unit.

    python3 tools/w_m8b_shape.py            # print clusters
"""
from __future__ import annotations

import json
import re
import sqlite3
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ASM = ROOT / "build" / "GF7E01" / "m8" / "asm"
DB = Path("/var/tmp/w_m8b/w_m8b.db")
INS = re.compile(r"^/\* [0-9A-F]{8} [0-9A-F]{8} [0-9A-F ]+\*/\t(.+)$", re.M)


def shape(unit: str) -> str:
    out = []
    for line in INS.findall((ASM / f"{unit}.s").read_text()):
        parts = line.split()
        if not parts:
            continue
        op = parts[0]
        rest = []
        for tok in parts[1:]:
            tok = re.sub(r"^\.L_[0-9A-F]+$", "L", tok)
            tok = re.sub(r"^fn_[0-9A-F]+$", "F", tok)
            tok = re.sub(r"^lbl_\w+$", "D", tok)
            tok = re.sub(r"^-?0x[0-9A-Fa-f]+$", "I", tok)
            tok = re.sub(r"^-?\d+$", "I", tok)
            tok = re.sub(r"^r\d+$", "r", tok)
            tok = re.sub(r"^f\d+$", "f", tok)
            rest.append(tok)
        out.append(op + " " + ",".join(rest))
    return "\n".join(out)


def main() -> int:
    units = json.load(open("/tmp/opencode/m8_b.json"))
    con = sqlite3.connect(DB)
    size = {u: t for u, t in con.execute("select unit, text from u")}
    fam: dict[str, list[str]] = defaultdict(list)
    for u in units:
        if (ASM / f"{u}.s").is_file():
            fam[shape(u)].append(u)
    rows = sorted(fam.items(), key=lambda kv: -sum(size.get(u, 0) for u in kv[1]))
    tot = 0
    for i, (k, us) in enumerate(rows):
        if len(us) < 2:
            continue
        byt = sum(size.get(u, 0) for u in us)
        tot += byt
        print(f"cluster {i:3d} n={len(us):2d} bytes={byt:5d} " + " ".join(us))
    singles = [u for k, us in rows if len(us) == 1 for u in us]
    print(f"\n{len(rows)} shapes, {sum(1 for k, us in rows if len(us) > 1)} with n>1, "
          f"{tot} bytes in families, {len(singles)} singleton units "
          f"({sum(size.get(u, 0) for u in singles)} bytes)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
