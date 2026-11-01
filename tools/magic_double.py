#!/usr/bin/env python3
"""Screen unmatched REL units for mwcc's int->float magic double.

Metrowerks converts a 32-bit integer to double through the constant
0x4330000080000000 (lis 0x4330 / xoris 0x8000 / lfd from .rodata). Retail keeps
that constant inside a named .rodata blob owned by the whole translation unit,
so an isolated one-function TU can never emit a byte-identical `.rodata` symbol
layout. Units whose split asm loads that constant are therefore unreachable
without a TU join; everything else is fair game for a single-function match.

    python3 tools/magic_double.py --modules m4,m8,m9 --json /var/tmp/w_rel5/reach.json
    python3 tools/magic_double.py --unit m4:fn_8_16C
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build" / "GF7E01"
DB = ROOT / "scratch" / "data" / "project.db"

REL_MODULES = ("m4", "m8", "m9", "m2", "m3", "m10", "mb05", "mb02",
               "mb01b", "mb10a", "mbg0", "mbg1", "mbg2")

XORIS_8000 = re.compile(r"\bxoris\b[^#\n]*,\s*0x8000")
LIS_4330 = re.compile(r"\blis\b[^#\n]*,\s*0x4330")
LIS_4330_ANY = re.compile(r",\s*0x4330\b")
LFD = re.compile(r"\blfd\b")


def asm_path(module: str, unit: str) -> Path:
    mod_asm = BUILD / module / "asm" / f"{unit}.s"
    if mod_asm.is_file():
        return mod_asm
    return BUILD / "asm" / f"{unit}.s"


LFD_SYM = re.compile(r"\blfd\b[^#\n]*(?:@l|@ha|@sda21|\blbl_|\b[0-9A-Fa-f]{4}_?rodata)")


def scan(text: str) -> dict:
    """Return the evidence that decides reachability of one split asm file.

    Two spellings of mwcc's int/double helper exist in retail: the register-built
    form (`lis 0x4330` + `xoris ...,0x8000`) and the form where the same 8-byte
    constant sits in a named .rodata symbol and is loaded with `lfd` from a
    section-relative address. Either one pins the constant to the whole TU's
    .rodata blob, which a one-function TU cannot reproduce.
    """
    xoris = len(XORIS_8000.findall(text))
    lis4330 = len(LIS_4330.findall(text))
    lfd_sym = len([1 for line in text.splitlines() if LFD_SYM.search(line)])
    magic = (xoris > 0 and lis4330 > 0) or lfd_sym > 0
    return {"xoris": xoris, "lis4330": lis4330, "lfd_sym": lfd_sym,
            "magic": magic}


def units(modules: list[str]) -> list[tuple[str, str, str, int, int]]:
    con = sqlite3.connect(DB)
    q = ("select module,name,status,text_size,data_size from unit "
         f"where status='asm' and module in ({','.join('?' * len(modules))}) "
         "order by text_size desc")
    return con.execute(q, modules).fetchall()


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--modules", default=",".join(REL_MODULES))
    ap.add_argument("--unit")
    ap.add_argument("--json")
    ap.add_argument("--quiet", action="store_true")
    a = ap.parse_args()

    if a.unit:
        module, _, name = a.unit.partition(":")
        p = asm_path(module, name)
        print(json.dumps({"path": str(p), **scan(p.read_text())}, indent=1))
        return 0

    mods = a.modules.split(",")
    reach, blocked, missing = [], [], []
    for module, name, status, text_size, data_size in units(mods):
        p = asm_path(module, name)
        if not p.is_file():
            missing.append(f"{module}:{name}")
            continue
        s = scan(p.read_text())
        row = {"unit": f"{module}:{name}", "module": module, "name": name,
               "text_size": text_size, "data_size": data_size, **s}
        (blocked if s["magic"] else reach).append(row)

    out = {"reachable": reach, "blocked": blocked, "missing": missing}
    if a.json:
        Path(a.json).write_text(json.dumps(out, indent=1) + "\n")
    if not a.quiet:
        by = {}
        for r in reach:
            b = by.setdefault(r["module"], [0, 0])
            b[0] += 1
            b[1] += r["text_size"]
        print(f"reachable {len(reach)} units / {sum(r['text_size'] for r in reach)} B")
        for m, (n, t) in sorted(by.items(), key=lambda kv: -kv[1][1]):
            print(f"  {m:7s} {n:4d} units {t:7d} B")
        print(f"blocked   {len(blocked)} units / {sum(r['text_size'] for r in blocked)} B")
        print(f"missing   {len(missing)}: {missing[:5]}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
