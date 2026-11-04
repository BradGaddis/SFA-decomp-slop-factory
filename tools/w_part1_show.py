#!/usr/bin/env python3
"""Compact view of one unit: size, recipe, wall, and the retail .text disassembly.

    python3 tools/w_part1_show.py <module>:<unit> [--db] [--wide]
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("--wide", action="store_true")
    a = ap.parse_args(argv)
    module, name = a.unit.split(":", 1)
    mw = json.loads((ROOT / "config/GF7E01/unit_mw.json").read_text())
    fl = json.loads((ROOT / "config/GF7E01/unit_flags.json").read_text())
    print("unit", a.unit, "compiler", mw.get(a.unit) or mw.get(name),
          "flags", fl.get(a.unit) or fl.get(name))
    axf = M.unit_paths(module, name)["asm"]
    if axf.is_file():
        print(axf.read_text())
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
