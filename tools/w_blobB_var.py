#!/usr/bin/env python3
"""w_blobB_var.py - score several spellings of one candidate body at once.

Iterating register colouring one edit at a time is the expensive part of a host
reconstruction.  This writes each variant of the body into `<unit>@@<tag>.cp` in
a scratch directory so one build pass scores them all, and prints the survivors
sorted by edit count.

    python3 tools/w_blobB_var.py <unit> <variants.json>

variants.json: {"tag": "<full body text from the function definition to EOF>", ...}
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

CAND = Path("/var/tmp/w_blobB/cand")
VAR = Path("/var/tmp/w_blobB/var")


def main(argv: list[str]) -> int:
    unit, spec = argv[0], Path(argv[1])
    base = (CAND / f"{unit}.cp").read_text()
    head = base[:base.index(f"void {unit}(")]
    vs = json.loads(spec.read_text())
    VAR.mkdir(parents=True, exist_ok=True)
    for old in VAR.glob(f"{unit}@@*.c*"):
        old.unlink()
    for tag, body in vs.items():
        (VAR / f"{unit}@@{tag}.cp").write_text(head + body)
    print(f"wrote {len(vs)} variants to {VAR}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
