#!/usr/bin/env python3
"""w_probe: find retail sites that home a store-only address temp in a GPR, and the
matched source that produces them.

The blocker-1 residual is `addi r0,r31,X; stw r0,K(r1)` where retail has a general
register. Instead of guessing which C form selects the GPR, this scans every retail
object for exactly that pair, then reports which of those units already have a
100 %-matched source in src/ - the matched source is the witness for the construct.

    python3 tools/w_probe_homescan.py --module m4 --limit 40
    python3 tools/w_probe_homescan.py --module m4 --unit fn_8_XXXX --context 8
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as ID  # noqa: E402
import db as DB  # noqa: E402

ADD = re.compile(r"^addi (r\d+), (r\d+), (-?0x[0-9a-f]+|-?\d+)$")
STW = re.compile(r"^stw (r\d+), ([^,]+)\((r\d+)\)$")


def objects(module: str):
    d = ROOT / "build" / "GF7E01" / ("" if module == "main" else module) / "obj"
    if not d.is_dir():
        d = ROOT / "build" / "GF7E01" / "obj"
    return sorted(d.glob("*.o")) if d.is_dir() else []


def scan(module: str, context: int, want_unit: str | None):
    conn = DB.connect()
    matched = {}
    for r in conn.execute("select name, module, match_pct from unit"):
        matched[(r["module"], r["name"])] = r["match_pct"]
    found = []
    for obj in objects(module):
        stem = obj.stem
        if want_unit and stem != want_unit:
            continue
        try:
            ins = ID.instructions(obj)
        except Exception:  # noqa: BLE001 - a concurrent gate may be rewriting an object
            continue
        for i in range(len(ins) - 2):
            a = ADD.match(ins[i])
            if not a:
                continue
            reg, base, imm = a.groups()
            if reg == "r0" or base == "r1" or base == "r0":
                continue
            for j in range(i + 1, min(len(ins), i + 5)):
                s = STW.match(ins[j])
                if s and s.group(1) == reg and s.group(3) == "r1":
                    found.append((stem, i, ins[i], ins[j]))
                    break
    for stem, i, a, s in found:
        pct = matched.get((module, stem), 0)
        src = ROOT / "src" / "GF7E01" / ("" if module == "main" else module) / f"{stem}.c"
        srcp = ROOT / "src" / "GF7E01" / ("" if module == "main" else module) / f"{stem}.cp"
        have = src if src.is_file() else (srcp if srcp.is_file() else None)
        mark = "MATCHED" if (pct or 0) >= 100 else f"{pct:6.2f}"
        print(f"{stem:32s} {mark:8s} @{i:5d} {a:28s} {s:22s} "
              f"{'src:' + str(have.relative_to(ROOT)) if have else ''}")
        if context and want_unit:
            ins = ID.instructions(ROOT / "build" / "GF7E01" / module / "obj" / f"{stem}.o")
            for k in range(max(0, i - context), min(len(ins), i + context)):
                print(f"      {k:5d} {ins[k]}")
    print(f"{len(found)} site(s)")


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", required=True)
    ap.add_argument("--unit", default=None)
    ap.add_argument("--context", type=int, default=0)
    return scan(ap.parse_args(argv).module, ap.parse_args(argv).context, ap.parse_args(argv).unit) or 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
