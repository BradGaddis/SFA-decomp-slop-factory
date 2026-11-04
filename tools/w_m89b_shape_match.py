#!/usr/bin/env python3
"""w_m89b: shape-match every unmatched m8/m9 unit against every matched unit in the image.

A clone at *shape* level (mnemonic + operand kinds, all register numbers and immediates
masked) means the two functions are the same written routine with different constants and
a different allocator run. Such a pair is not an exact twin -- the registers differ -- but
it names the source family, and for a mechanical routine the source that matched the
matched side reproduces the other side once its constants are moved.

Registers are deliberately masked here and the instruction *count* must agree, so a match
is a strong statement about control flow and not about "both are loops".

    python3 tools/w_m89b_shape_match.py                 # report
    python3 tools/w_m89b_shape_match.py --min-bytes 200
    python3 tools/w_m89b_shape_match.py --unit m8:fn_11_35DFC   # who is my twin
"""
from __future__ import annotations

import argparse
import hashlib
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"

LINE = re.compile(r"^/\* [0-9A-F]+ [0-9A-F]+ +[0-9A-F ]+ \*/\s+(\S+)\s*(.*)$")
REG = re.compile(r"\b(r\d+|f\d+|cr\d|qr\d|vs\d+)\b")
NUM = re.compile(r"(-?0x[0-9A-Fa-f]+|-?\d+)$")
BRTGT = re.compile(r"^\.L_[0-9A-Fa-f]+$")
SYM = re.compile(r"^([A-Za-z_]\w*)(@[hl]|@ha|@l)?$")


def asm_path(module: str, unit: str) -> Path:
    base = ROOT / "build" / "GF7E01"
    p = (base / module / "asm" / f"{unit}.s") if module != "main" else (base / "asm" / f"{unit}.s")
    return p


def norm(module: str, unit: str) -> str | None:
    p = asm_path(module, unit)
    if not p.is_file():
        return None
    out = []
    for raw in p.read_text(errors="replace").splitlines():
        m = LINE.match(raw.strip())
        if not m:
            continue
        mn, ops = m.group(1), m.group(2)
        if mn in ("blr", "nop", "bctr", "sync", "isync", "rfi", "crand", "cror"):
            out.append(mn)
            continue
        toks = []
        for op in ops.split(","):
            op = op.strip()
            if not op:
                continue
            if BRTGT.match(op) or NUM.match(op):
                toks.append("i")
                continue
            if "(" in op:
                # displacement(base) -- keep the displacement kind, mask the register
                disp, _, rest = op.partition("(")
                base = rest.rstrip(")")
                toks.append(("i" if disp else "") + "m" + ("f" if base.startswith("f") else "r"))
                continue
            if REG.match(op):
                toks.append("f" if op.startswith("f") else "r")
                continue
            if SYM.match(op):
                toks.append("s")
                continue
            if op in ("cr0", "cr1", "cr2", "cr3", "cr4", "cr5", "cr6", "cr7"):
                toks.append("cr")
                continue
            toks.append("?")
        out.append(mn + " " + ",".join(toks))
    if not out:
        return None
    return hashlib.sha1("\n".join(out).encode()).hexdigest()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--min-bytes", type=int, default=0)
    ap.add_argument("--unit")
    a = ap.parse_args(argv)
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    todo = conn.execute(
        "SELECT module, name, text_size FROM unit WHERE module IN ('m8','m9') "
        "AND status!='matched' AND text_size>=?", (a.min_bytes,)).fetchall()
    conn.close()
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    matched = conn.execute(
        "SELECT module, name, text_size FROM unit WHERE status='matched'").fetchall()
    conn.close()
    targets = set((m, n) for m, n, _ in matched)
    if a.unit:
        mod, _, nm = a.unit.partition(":")
        mine = [(mod, nm, 0)]
    else:
        mine = [t for t in todo if t[2] >= a.min_bytes]
    index: dict[str, list[tuple[str, str, int]]] = {}
    for m, n, s in matched:
        h = norm(m, n)
        if h:
            index.setdefault(h, []).append((m, n, s))
    hits = 0
    hit_bytes = 0
    for m, n, s in sorted(mine, key=lambda x: -x[2]):
        h = norm(m, n)
        if not h or h not in index:
            continue
        donors = index[h]
        hits += 1
        hit_bytes += s
        best = sorted(donors, key=lambda d: -d[2])[:3]
        print(f"{m}:{n} {s:5d} B  <- " +
              "  ".join(f"{d[0]}:{d[1]}({d[2]}B)" for d in best))
    print(f"shape matches: {hits} units, {hit_bytes} B (of {len(mine)} scanned)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
