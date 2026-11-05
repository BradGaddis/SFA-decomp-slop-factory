#!/usr/bin/env python3
"""Find retail functions that contain a branch over exactly one instruction.

That layout (a unconditional `b` that skips a single-instruction block) is the
signature of a conditional whose failing paths share one block that the vendor's
compiler placed before the join. It is the residual that stops a whole family of
`mb*` reconstructions from matching under every compiler in the tree, so the
question "does any matched C unit in this tree reproduce it, and with what source
spelling?" is worth answering by scan instead of by guess.

    python3 tools/w_asm_branchscan.py --limit 40
    python3 tools/w_asm_branchscan.py --show main:fn_8015B0F4
"""
from __future__ import annotations

import argparse
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build" / "GF7E01"
DB = ROOT / "scratch" / "data" / "project.db"

LABEL = re.compile(r"^([A-Za-z0-9_.$]+):")
BR = re.compile(r"^\s*(b|beq|bne|blt|bgt|ble|bge|bdnz)\s+([A-Za-z0-9_.$]+)")
INSN = re.compile(r"^/\*.*?\*/\s*[a-z]")


def arm_files():
    for p in BUILD.glob("*/asm/*.s"):
        yield p.parent.parent.name, p.stem, p
    for p in BUILD.glob("asm/*.s"):
        yield "main", p.stem, p


def scan(text: str) -> list[str]:
    """Offsets of `b L` where label L is exactly one instruction after the branch."""
    lines = text.splitlines()
    # index -> label at that line
    at: dict[int, str] = {}
    for i, ln in enumerate(lines):
        m = LABEL.match(ln.strip())
        if m:
            at.setdefault(i, m.group(1))
    hits = []
    for i, ln in enumerate(lines):
        m = BR.match(re.sub(r"^/\*.*?\*/\s*", "", ln.strip()))
        if not m or m.group(1) != "b":
            continue
        target = m.group(2)
        # walk forward to the label; count real instructions between
        j = i + 1
        n = 0
        while j < len(lines) and j < i + 12:
            s = re.sub(r"^/\*.*?\*/\s*", "", lines[j].strip())
            m2 = LABEL.match(s)
            if m2:
                if m2.group(1) == target:
                    if n == 1:
                        hits.append(f"line {i + 1}")
                    break
                j += 1
                continue
            if INSN.match(lines[j].strip()):
                n += 1
            j += 1
    return hits


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--limit", type=int, default=40)
    ap.add_argument("--show")
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    status = {(m, n): s for m, n, s in conn.execute(
        "select module, name, status from unit")}
    rows = []
    for module, stem, p in arm_files():
        try:
            text = p.read_text(errors="replace")
        except OSError:
            continue
        if not re.search(r"\bb\s+\.L", text):
            continue
        hits = scan(text)
        if hits:
            rows.append((module, stem, len(hits), status.get((module, stem), "?")))
    if a.show:
        module, _, stem = a.show.partition(":")
        p = next(x for m, s, x in arm_files() if m == module and s == stem)
        text = p.read_text()
        print("\n".join(re.sub(r"^/\*.*?\*/\s*", "", ln) for ln in text.splitlines()))
        return 0
    rows.sort(key=lambda r: (r[3] != "matched", -r[2]))
    print(f"{len(rows)} unit(s) contain a branch over one instruction")
    for module, stem, n, st in rows[: a.limit]:
        print(f"  {module:<7} {stem:<16} hits={n:<3} status={st}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
