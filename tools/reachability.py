#!/usr/bin/env python3
"""Find instruction ranges in a retail object that no branch reaches.

Retail objects sometimes contain a fully inlined helper with a constant-folded argument; every
branch in the live path skips it, so it can never execute — but it still occupies bytes, and any
reconstruction that drops it (as dead-store elimination and dead-code elimination will) scores
below 100% no matter how right the live path is. Knowing the dead range, and how large it is, is
what decides whether a unit is worth pursuing.

    python3 tools/reachability.py --unit m4:fn_8_40EC8
    python3 tools/reachability.py --object build/GF7E01/mbg0/obj/fn_19_8580.o --json

Retail split objects live at `build/GF7E01/[<module>/]obj/<unit>.o`; the bare
`build/GF7E01/obj/<unit>.o` spelling only exists for main.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402


def instructions(obj: Path) -> list[tuple[int, int, str]]:
    """[(offset, word, text)] for .text, in address order."""
    out = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text", str(obj)]).stdout
    rows = []
    for line in out.splitlines():
        m = re.match(r"\s*([0-9A-Fa-f]+):\t([0-9A-Fa-f ]+)\t(\S+.*)?$", line)
        if not m:
            continue
        off = int(m.group(1), 16)
        raw = bytes.fromhex(m.group(2).replace(" ", ""))
        if len(raw) < 4:
            continue
        word = int.from_bytes(raw[:4], "big")
        rows.append((off, word, (m.group(3) or "").strip()))
    return rows


def successors(off: int, word: int, known: dict[int, int]) -> tuple[list[int], bool]:
    """Branch targets plus whether execution falls through."""
    op = word >> 26
    if op == 18:  # b / bl
        li = word & 0x03FFFFFC
        if li & 0x02000000:
            li -= 1 << 26
        lk = word & 1  # AA is bit 1; a call (LK=1) returns and falls through
        aa = (word >> 1) & 1
        target = li if aa else off + li
        targets = [target] if target in known else []
        return targets, bool(lk)
    if op == 16:  # bc / bcl
        bd = word & 0x0000FFFC
        if bd & 0x00008000:
            bd -= 1 << 16
        target = bd if word & 1 else off + bd
        bo = (word >> 21) & 31
        falls = (bo & 0x14) != 0x14
        return ([target] if target in known else []), falls
    if op == 19:  # bclr / bcctr
        xo = (word >> 1) & 0x3FF
        if xo in (16, 528):  # bclr, bcctr
            # A *call* through CTR (bctrl, LK=1) returns and execution continues
            # with the next instruction; only the non-linking form (bcctr, LK=0)
            # leaves no fall-through. Treating bctrl like a terminator cut every
            # straight-line tail behind an inlined virtual call out of the
            # reachable set - that is what made m4:fn_8_2B138 look like it had
            # 700 words of dead code.
            return [], bool(word & 1)
    return [], True


def analyse(obj: Path) -> dict:
    rows = instructions(obj)
    if not rows:
        return {"object": str(obj), "instructions": 0, "reachable": 0, "unreachable": []}
    known = {off: i for i, (off, _w, _t) in enumerate(rows)}
    reachable: set[int] = set()
    stack = [rows[0][0]]
    while stack:
        off = stack.pop()
        if off in reachable or off not in known:
            continue
        reachable.add(off)
        targets, falls = successors(off, rows[known[off]][1], known)
        stack.extend(targets)
        if falls:
            nxt = off + 4
            if nxt in known:
                stack.append(nxt)
    # compress the unreachable set into ranges
    dead = [row[0] for row in rows if row[0] not in reachable]
    ranges: list[dict] = []
    for off in dead:
        if ranges and ranges[-1]["end"] == off:
            ranges[-1]["end"] = off + 4
            ranges[-1]["instructions"] += 1
        else:
            ranges.append({"start": off, "end": off + 4, "instructions": 1})
    for r in ranges:
        r["start_hex"] = f"0x{r['start']:X}"
        r["end_hex"] = f"0x{r['end']:X}"
        r["bytes"] = r["end"] - r["start"]
    return {
        "object": str(obj),
        "instructions": len(rows),
        "reachable": len(reachable),
        "unreachable_instructions": len(dead),
        "unreachable_bytes": sum(r["bytes"] for r in ranges),
        "unreachable": ranges,
    }


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", help="module:unit")
    ap.add_argument("--object")
    args = ap.parse_args(argv)
    if args.object:
        obj = Path(args.object)
    elif args.unit:
        module, _, stem = args.unit.rpartition(":")
        if not stem:
            module, stem = "main", args.unit
        obj = M.unit_paths(module, stem)["retail"]
    else:
        raise SystemExit("need --unit or --object")
    result = analyse(obj)
    print(json.dumps(result, indent=1))
    return 0 if result["unreachable_instructions"] == 0 else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
