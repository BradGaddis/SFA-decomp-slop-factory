#!/usr/bin/env python3
"""Find every retail function that schedules a body load inside its callee-save prologue.

The residual class this answers: MWCC emits `stwu; mflr; stw r0,..(r1); stmw; mr..` and then
the body, while some retail objects put the function's first operand load *between* the LR save
and the `stmw`.  Whether that is reachable from C is a corpus question, not an opinion: if a
matched unit (whose source is in `src/`) shows the hoist, its source is the recipe; if only
unmatched units show it, the hoist is a compiler-side decision.

The scan reads the split `.s` files (one per unit, matched or not), classifies the first
`--window` instructions, and joins `unit.status` from the project database.

    python3 tools/w_cgwall_prologue_scan.py
    python3 tools/w_cgwall_prologue_scan.py --window 16 --module mb10a --show
"""
from __future__ import annotations

import argparse
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
BUILD = ROOT / "build" / "GF7E01"

LOAD = re.compile(r"^(lbz|lwz|lfs|lfd|lha|lhz|lhzx|lwzx|lmw)\b")
SAVE = re.compile(r"^(stmw|stw|stfd)\s+r\d+,\s*-?\w+\(r1\)$")
PROLOGUE = re.compile(r"^(stwu|mflr|stw\s+r0|stfd|stmw|mr|addi\s+r1|lis|addi)")


def instructions(path: Path) -> list[str]:
    rows = []
    for line in path.read_text(errors="replace").splitlines():
        m = re.match(r"^/\*[^*]+\*/\s+(.*)$", line.strip())
        if m:
            rows.append(re.sub(r"\s+", " ", m.group(1).strip()))
    return rows


def hoist_kind(insns: list[str], window: int) -> str | None:
    """'load-in-prologue' when a load sits before the last callee-save store."""
    head = insns[:window]
    if not head or not head[0].startswith(("stwu", "mr", "lis", "addi", "lwz", "lbz")):
        return None
    # The last callee-save store in the head: stmw or the final stw rX,off(r1) with rX>=14.
    last_save = -1
    for i, text in enumerate(head):
        if text.startswith("stmw"):
            last_save = max(last_save, i)
            break
        m = re.match(r"^stw\s+r(\d+),\s*(-?\w+)\(r1\)$", text)
        if m and int(m.group(1)) >= 13 and int(m.group(1)) != 0:
            last_save = i
    if last_save <= 0:
        return None
    for i in range(1, last_save):
        if LOAD.match(head[i]):
            return "load-in-prologue"
    return None


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--window", type=int, default=14)
    ap.add_argument("--module", default=None)
    ap.add_argument("--show", action="store_true")
    args = ap.parse_args(argv)
    status = {}
    try:
        conn = sqlite3.connect(DB)
        for module, name, st in conn.execute("SELECT module, name, status FROM unit"):
            status[(module, name)] = st
    except sqlite3.Error:
        pass
    hits = []
    total = 0
    for module_dir in sorted(BUILD.iterdir()):
        if not module_dir.is_dir():
            continue
        module = module_dir.name
        if module == "obj":
            module = "main"
        elif not (module_dir / "asm").is_dir():
            continue
        if args.module and module != args.module:
            continue
        for s in sorted((module_dir / "asm").glob("*.s")):
            total += 1
            kind = hoist_kind(instructions(s), args.window)
            if kind:
                hits.append((module, s.stem, status.get((module, s.stem), "?")))
    from collections import Counter
    print(f"{total} split .s scanned, {len(hits)} with a load inside the prologue")
    for name, count in Counter(st for _, _, st in hits).most_common():
        print(f"  status {name}: {count}")
    if args.show:
        for module, stem, st in hits:
            print(f"  {st:10s} {module}:{stem}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
