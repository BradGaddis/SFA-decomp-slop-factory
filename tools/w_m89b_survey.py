#!/usr/bin/env python3
"""w_m89b: classify every unmatched m8/m9 unit by the shape of its retail .text.

The wave's question is not "what is unmatched" (that is the queue) but "which bodies can a
mechanical translation reproduce": a straight-line body with no interior branch yields to a
store-list translation, while a body with a loop or a switch does not.

Writes/refreshes table w_m89b_shape (module, unit, bytes, insns, branches, calls,
first_callee, has_alloc, epilogue_words, frame, kind).

    python3 tools/w_m89b_survey.py            # refresh the table and print the split
    python3 tools/w_m89b_survey.py --json     # machine-readable
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"

BRANCH = re.compile(r"^(b|ba|bl|blt|bgt|beq|bne|bge|ble|bso|bns|bf|bt|bdnz|bdz)\b")
COND_BRANCH = re.compile(
    r"^(beq|bne|blt|bgt|ble|bge|bso|bns|bf|bt|bdnz|bdz|beqlr|bnelr|bltlr|bgtlr|blelr|bgelr)\b")
LINE = re.compile(r"^/\* [0-9A-F]+ [0-9A-F]+ +[0-9A-F ]+ \*/\s+(\S+)\s*(.*)$")


def parse(path: Path) -> list[tuple[str, str]]:
    out = []
    for raw in path.read_text(errors="replace").splitlines():
        m = LINE.match(raw.strip())
        if not m:
            continue
        out.append((m.group(1), m.group(2).strip()))
    return out


def classify(module: str, unit: str, insns: list[tuple[str, str]]) -> dict:
    if not insns:
        return {}
    mnems = [m for m, _ in insns]
    ops = [o for _, o in insns]
    calls = [o.split(",")[0].strip() for (m, o) in insns if m == "bl"]
    # prologue: stwu or stwux in the first 6 insns
    frame = 0
    for m, o in insns[:8]:
        mm = re.match(r"^(?:stwu r1,-(0x[0-9A-Fa-f]+|\d+)|stwux)", m)
        if m == "stwu":
            try:
                frame = int(o.split(",")[1].split("(")[0], 0)
            except (IndexError, ValueError):
                frame = 0
            frame = -frame if frame < 0 else frame
    interior = 0
    for i, m in enumerate(mnems[1:-1], start=1):
        if COND_BRANCH.match(m) or m in ("bdnz", "bdz"):
            interior += 1
    tail = 0
    for i in range(len(mnems) - 1, -1, -1):
        if mnems[i] == "blr":
            tail += 1
            continue
        if re.match(r"^(lwz|mtlr|mr r1|addi r1|lha|ld)", mnems[i]) and i > len(mnems) - 12:
            tail += 1
            continue
        break
    return {
        "module": module, "unit": unit, "insns": len(insns),
        "bytes": len(insns) * 4, "branches": interior,
        "calls": len(calls), "first_callee": calls[0] if calls else "",
        "epilogue_words": tail, "frame": frame,
        "kind": ("straight" if interior == 0 else
                 "one-branch" if interior <= 2 else "branchy"),
    }


def collect() -> list[dict]:
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    rows = conn.execute(
        "SELECT module, name, text_size FROM unit WHERE module IN ('m8','m9') "
        "AND status!='matched'").fetchall()
    conn.close()
    out = []
    for module, name, size in rows:
        p = ROOT / "build" / "GF7E01" / module / "asm" / f"{name}.s"
        if not p.is_file():
            continue
        c = classify(module, name, parse(p))
        if c:
            c["size"] = size
            out.append(c)
    return out


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--write", action="store_true", default=True)
    a = ap.parse_args(argv)
    rows = collect()
    if a.json:
        print(json.dumps(rows, indent=1))
        return 0
    conn = sqlite3.connect(DB)
    conn.execute("""CREATE TABLE IF NOT EXISTS w_m89b_shape(
        module text, unit text, size int, insns int, branches int, calls int,
        first_callee text, epilogue_words int, frame int, kind text,
        primary key(module, unit))""")
    conn.execute("DELETE FROM w_m89b_shape")
    for r in rows:
        conn.execute("INSERT INTO w_m89b_shape VALUES(?,?,?,?,?,?,?,?,?,?)",
                     (r["module"], r["unit"], r["size"], r["insns"], r["branches"],
                      r["calls"], r["first_callee"], r["epilogue_words"], r["frame"],
                      r["kind"]))
    conn.commit()
    print("units", len(rows), "bytes", sum(r["size"] for r in rows))
    agg: dict[str, list] = {}
    for r in rows:
        a_ = agg.setdefault(r["kind"], [0, 0])
        a_[0] += 1
        a_[1] += r["size"]
    for k in sorted(agg, key=lambda x: -agg[x][1]):
        print(f"  {k:12s} {agg[k][0]:4d} units {agg[k][1]:8d} B")
    fam: dict[str, list] = {}
    for r in rows:
        a_ = fam.setdefault(r["first_callee"] or "(none)", [0, 0, 0])
        a_[0] += 1
        a_[1] += r["size"]
        if r["kind"] == "straight":
            a_[2] += 1
    print("families by first callee (top 25 by bytes):")
    for k in sorted(fam, key=lambda x: -fam[x][1])[:25]:
        print(f"  {k:22s} {fam[k][0]:4d} units {fam[k][1]:8d} B straight={fam[k][2]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
