#!/usr/bin/env python3
"""w_blob2_mk.py - assemble a candidate .cp from the shared prelude plus a body.

Every host in this family needs the same ~110 lines (types, blob globals, the
byte-exact inline lwfree); only the body is unit-specific.  Keeping the body in
a separate file means a unit is written once and the scaffold never drifts, and a
measured change to the scaffold (the declaration-order rules) applies to every
unit at once.

    python3 tools/w_blob2_mk.py fn_8_89BC              # body -> cand/fn_8_89BC.cp
    python3 tools/w_blob2_mk.py --all
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
WORK = Path("/var/tmp/w_blob2")
PRELUDE = WORK / "prelude.c"


def build(unit: str, body: Path, out: Path) -> Path:
    text = PRELUDE.read_text() + "\n" + body.read_text()
    out.write_text(text)
    return out


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("units", nargs="*")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--body", default=str(WORK / "body"))
    ap.add_argument("--out", default=str(WORK / "cand"))
    a = ap.parse_args()
    bodies = Path(a.body)
    outd = Path(a.out)
    outd.mkdir(parents=True, exist_ok=True)
    units = a.units
    if a.all or not units:
        units = sorted(p.stem for p in bodies.glob("*.c"))
    for u in units:
        b = bodies / f"{u}.c"
        if not b.is_file():
            print(f"{u}: no body")
            continue
        p = build(u, b, outd / f"{u}.cp")
        print(p)
    return 0


if __name__ == "__main__":
    sys.exit(main())
