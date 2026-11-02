#!/usr/bin/env python3
"""Cluster extab-blocked units by normalised .text shape so one solved body covers a group.

Reads build/GF7E01/asm/<unit>.s for every queue row with blocker='extab', strips
addresses/encodings, folds immediates and displacements to `I`, and groups. A group
whose members differ only in immediates is one source template with substituted
constants -- the multiplier this slice needs.
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ASM = ROOT / "build" / "GF7E01" / "asm"
DB = ROOT / "scratch" / "data" / "project.db"

LINE = re.compile(r"^/\*\s*([0-9A-F]{8})\s+[0-9A-F]{8}\s+[0-9A-F]{2}(?: [0-9A-F]{2}){3}\s*\*/\s*(.*)$")
IMM = re.compile(r"(?<![\w.])-?(?:0x[0-9A-Fa-f]+|\d+)(?![\w.])")


def body(unit: str, fold_regs: bool) -> list[str] | None:
    path = ASM / f"{unit}.s"
    if not path.is_file():
        return None
    out: list[str] = []
    for raw in path.read_text().splitlines():
        m = LINE.match(raw.strip())
        if not m:
            continue
        ins = m.group(2).strip().split("#")[0].strip()
        if not ins:
            continue
        ins = IMM.sub("I", ins)
        ins = re.sub(r"\b(lbl|@sda21|jump_table)[\w@.\-]*", "@", ins)
        if fold_regs:
            ins = re.sub(r"\b(r\d+|f\d+|cr\d)\b", "R", ins)
        out.append(ins)
    return out or None


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--fold-regs", action="store_true")
    ap.add_argument("--min", type=int, default=2)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--json", default="")
    a = ap.parse_args(argv)

    conn = sqlite3.connect(DB)
    rows = list(conn.execute(
        "select module, unit, bytes from queue where blocker='extab' order by bytes"))
    if a.limit:
        rows = rows[: a.limit]

    groups: dict[tuple, list] = defaultdict(list)
    for module, unit, size in rows:
        b = body(unit, a.fold_regs)
        if b is None:
            continue
        groups[tuple(b)].append([module, unit, size])

    out = []
    for skel, members in groups.items():
        if len(members) < a.min:
            continue
        out.append({"n": len(members), "bytes": sum(m[2] for m in members),
                    "unit_bytes": members[0][2], "members": members,
                    "skel": list(skel)})
    out.sort(key=lambda g: (-g["n"], -g["bytes"]))
    if a.json:
        Path(a.json).write_text(json.dumps(out, indent=1) + "\n")
    print(json.dumps({"groups": len(out), "units": sum(g["n"] for g in out),
                      "bytes": sum(g["bytes"] for g in out),
                      "top": [{"n": g["n"], "unit_bytes": g["unit_bytes"],
                               "bytes": g["bytes"],
                               "sample": [m[1] for m in g["members"][:4]]}
                              for g in out[:25]]}, indent=1))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))
