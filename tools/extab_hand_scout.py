#!/usr/bin/env python3
"""Rank the extab queue by how mechanical the body is, for hand reconstruction.

A unit is cheap to hand-write when it has few instructions, no internal branches, and at
most one call: those bodies are a straight line of loads/stores/fpu ops that the levers in
PLAYBOOK cover. A unit with several internal branches is a switch, and a unit with a
long call sequence is argument-setup scheduling, which is a measured wall.

    python3 tools/extab_hand_scout.py --limit 40
    python3 tools/extab_hand_scout.py --max-insn 20 --max-branch 0 --limit 100
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ASM = ROOT / "build" / "GF7E01" / "asm"
DB = ROOT / "scratch" / "data" / "project.db"

LINE = re.compile(r"^/\*\s*[0-9A-F]{8}\s+[0-9A-F]{8}\s+[0-9A-F]{2}(?: [0-9A-F]{2}){3}\s*\*/\s*(.*)$")


def stats(unit: str) -> dict | None:
    path = ASM / f"{unit}.s"
    if not path.is_file():
        return None
    n = 0
    branches = 0
    calls = 0
    fpu = 0
    loads = 0
    stores = 0
    for raw in path.read_text(errors="replace").splitlines():
        m = LINE.match(raw.strip())
        if not m:
            continue
        ins = m.group(1).split("#")[0].strip()
        if not ins:
            continue
        op = ins.split()[0]
        n += 1
        if op in ("bl", "bctrl"):
            calls += 1
        elif op in ("blr", "bctr", "bctrl"):
            pass
        elif op.startswith("b"):
            branches += 1
        if op.startswith("f"):
            fpu += 1
        if op.startswith("l"):
            loads += 1
        if op.startswith("st"):
            stores += 1
    return {"insn": n, "branch": branches, "call": calls, "fpu": fpu,
            "load": loads, "store": stores}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--max-insn", type=int, default=24)
    ap.add_argument("--max-branch", type=int, default=0)
    ap.add_argument("--max-call", type=int, default=1)
    ap.add_argument("--limit", type=int, default=40)
    ap.add_argument("--json", default="")
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    rows = list(conn.execute("select module, unit, bytes from queue where blocker='extab'"))
    out = []
    for module, unit, size in rows:
        s = stats(unit)
        if not s:
            continue
        if s["insn"] > a.max_insn or s["branch"] > a.max_branch or s["call"] > a.max_call:
            continue
        out.append({"module": module, "unit": unit, "bytes": size, **s})
    out.sort(key=lambda r: (r["call"], r["insn"], r["bytes"]))
    if a.json:
        Path(a.json).write_text(json.dumps(out, indent=1) + "\n")
    print(json.dumps({"n": len(out), "rows": out[: a.limit]}, indent=1))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))
