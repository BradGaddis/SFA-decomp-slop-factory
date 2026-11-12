#!/usr/bin/env python3
"""lane330: register the freshly-lifted/repaired bodies into cand_store.

The three lift_scaffold/lift_frame repairs unlocked ~48 no-lift units.  Their freshly
compiled bodies score far above the stored monkey mutations (e.g. m4:fn_8_93B4 73.8 folded
vs 36).  Persist them so the factory's acquire stage (and later lanes) start from the good
body instead of re-deriving it.
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
for p in (ROOT / "tools", ROOT / "tools" / "mcp"):
    if str(p) not in sys.path:
        sys.path.insert(0, str(p))

import cand_store  # noqa: E402


def main(argv):
    fresh = json.loads((ROOT / "scratch/work/w_lane330/fresh/fresh.json").read_text())
    saved = 0
    for r in fresh:
        if not r.get("built"):
            continue
        src = ROOT / r["src"]
        if not src.is_file():
            continue
        row = cand_store.save(
            r["unit"], src, r.get("compiler") or "GC/2.6",
            r.get("flags") or [], pct=round(r.get("folded_exact") or 0.0, 2))
        if row:
            saved += 1
    print(f"registered {saved} fresh bodies into cand_store")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
