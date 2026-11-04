#!/usr/bin/env python3
"""Rank w_slice10x units by how mechanical their retail body is.

A body with no branch, no call, no float and no memory-indirect operand is a pure
data transform: those converge in one or two authoring passes, while a body with a
frame and a call chain needs the register home reproduced before it can score. The
census exists so the wave spends its first hours on the units that close.
"""
from __future__ import annotations

import json
import re
import sys
from pathlib import Path

INV = Path("/var/tmp/w_s10x/inv.json")


def insns(path: Path) -> list[tuple[str, str]]:
    out = []
    for line in path.read_text(errors="replace").splitlines():
        m = re.match(r"\s*/\*[^*]*\*/\s+(\S+)(.*)$", line)
        if m:
            out.append((m.group(1), m.group(2).strip()))
    return out


def score(unit_rows: list[dict]) -> list[dict]:
    rows = []
    for r in unit_rows:
        body = insns(Path(r["asm"]))
        kinds = [k for k, _ in body]
        calls = sum(1 for k in kinds if k in ("bl", "bctrl", "blrl"))
        branches = sum(1 for k in kinds if k in ("b", "beq", "bne", "blt", "bgt", "ble", "bge",
                                                 "bdnz", "beqlr", "bnelr", "bgelr", "bltlr", "bgtlr"))
        floats = sum(1 for k in kinds if k.startswith(("lf", "stf", "fm", "fa", "fs", "fr", "fc")))
        frame = any(k in ("stwu", "mflr", "stmw") for k in kinds)
        rows.append({**r, "insns": len(body), "calls": calls, "branches": branches,
                     "floats": floats, "frame": frame})
    rows.sort(key=lambda r: (r["calls"] > 0, r["floats"] > 0, r["branches"] > 0,
                             r["frame"], r["insns"], r["text"]))
    return rows


def main() -> int:
    rows = [r for r in json.loads(INV.read_text()) if r["text"]]
    ranked = score(rows)
    Path("/var/tmp/w_s10x/ranked.json").write_text(json.dumps(ranked, indent=0))
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 40
    for r in ranked[:n]:
        print(f"{r['unit']:<28}{r['text']:>6}B insn={r['insns']:<4}calls={r['calls']:<3}"
              f"br={r['branches']:<3}flt={r['floats']:<3}frame={int(r['frame'])}")
    simple = [r for r in ranked if not r["calls"] and not r["floats"] and not r["branches"]]
    print(f"\nno call/float/branch: {len(simple)} units, {sum(r['text'] for r in simple)} B")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
