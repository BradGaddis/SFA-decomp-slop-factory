#!/usr/bin/env python3
"""w_blobB_seed.py - start a candidate from its nearest matched neighbour.

Copies the neighbour's installed source to the candidate directory and renames
the neighbour's unit symbol (and the per-unit class/struct/typedef names it
derives from that symbol) to the target's.  The renamed file is a compiling
starting point that already carries the family's solved lwfree blob and the
idiom that unit needs.

    python3 tools/w_blobB_seed.py <unit> [<unit> ...]
    python3 tools/w_blobB_seed.py --near fn_8_2EE4C     # print the neighbour used
"""
from __future__ import annotations

import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "src/GF7E01/m4"
CAND = Path("/var/tmp/w_blobB/cand")
NEAR = Path("/var/tmp/w_blobB/near.json")


def best_near() -> dict[str, str]:
    rows = json.loads(NEAR.read_text())
    best: dict[str, dict] = {}
    for r in rows:
        if r["unit"] not in best or r["words"] < best[r["unit"]]["words"]:
            best[r["unit"]] = r
    return {u: r["near"] for u, r in best.items()}


def seed(unit: str, near: str) -> Path:
    for ext in (".cp", ".c"):
        p = SRC / f"{near}{ext}"
        if p.exists():
            break
    else:
        raise SystemExit(f"no source for neighbour {near}")
    text = p.read_text()
    # unit name and every identifier that embeds it (class VA217DC, struct Sp217DC, ...)
    old, new = near, unit
    text = re.sub(rf"(?<![0-9A-Za-z_]){old}", new, text)
    CAND.mkdir(parents=True, exist_ok=True)
    out = CAND / f"{unit}{ext}"
    out.write_text(text)
    return out


def main(argv: list[str]) -> int:
    near = best_near()
    show = "--near" in argv
    units = [a for a in argv if not a.startswith("--")]
    if not units:
        units = list(near)
    for u in units:
        n = near.get(u)
        if not n:
            print(f"{u}: no neighbour recorded")
            continue
        if show:
            print(f"{u} <- {n}")
            continue
        print(f"{u} <- {n}  -> {seed(u, n)}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
