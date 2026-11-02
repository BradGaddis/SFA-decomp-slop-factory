#!/usr/bin/env python3
"""Dump the retail asm of a list of units in a compact form for hand reconstruction."""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ASM = ROOT / "build" / "GF7E01" / "asm"
DB = ROOT / "scratch" / "data" / "project.db"


def show(units: list[str], module: str = "main", full: bool = False) -> None:
    for unit in units:
        path = ASM / f"{unit}.s"
        print(f"===== {module}:{unit} =====")
        if not path.is_file():
            print("  MISSING")
            continue
        txt = path.read_text().splitlines()
        for raw in txt:
            s = raw.strip()
            if s.startswith(".include") or not s:
                continue
            print("  " + s)
        print()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("units", nargs="*")
    ap.add_argument("--module", default="main")
    ap.add_argument("--from-db", action="store_true")
    ap.add_argument("--limit", type=int, default=10)
    a = ap.parse_args(argv)
    if a.from_db:
        conn = sqlite3.connect(DB)
        rows = list(conn.execute(
            "select module, unit from queue where blocker='extab' order by bytes"))
        show([u for m, u in rows][: a.limit], a.module)
    else:
        show(a.units, a.module)
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))
