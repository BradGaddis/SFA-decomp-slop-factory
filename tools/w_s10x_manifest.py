#!/usr/bin/env python3
"""Build a w_slice10x submission manifest from verified units.

The recipe is copied from the registered config, never retyped: an entry whose flags
differ from the ones the installer will use is refused by `integrate --submit`, and a
hand-typed list is how that happens.

    python3 tools/w_s10x_manifest.py /var/tmp/w_s10x/sub1.json main:fn_801DFC70=...
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

INV = Path("/var/tmp/w_s10x/inv.json")


def main() -> int:
    if len(sys.argv) < 3:
        raise SystemExit("usage: w_s10x_manifest.py OUT.json unit=src [unit=src ...]")
    out = Path(sys.argv[1])
    reg = {r["unit"]: r for r in json.loads(INV.read_text())}
    entries = []
    for spec in sys.argv[2:]:
        unit, _, src = spec.partition("=")
        r = reg[unit]
        entries.append({"unit": unit, "src": src,
                        "compiler": r["compiler"], "flags": list(r["flags"])})
    out.write_text(json.dumps(entries, indent=1) + "\n")
    print(f"{out}: {len(entries)} entries")
    for e in entries:
        print(f"  {e['unit']:<28} {e['compiler']:<10} {' '.join(e['flags'])}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
