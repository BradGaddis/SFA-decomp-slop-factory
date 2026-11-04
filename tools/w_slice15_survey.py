#!/usr/bin/env python3
"""Complexity census of a slice's retail assembly, to pick what is worth authoring.

A 900-byte body of straight-line field stores is a transcription; a 900-byte body with 40
branches and 6 calls is a rewrite. Both cost the same in bytes, so the only rational order to
work a large slice in is by *difficulty*, not by size. This parses each unit's dtk `.s` and
records the shape metrics in sqlite.

    python3 tools/w_slice15_survey.py --slice /tmp/opencode/slice15b.json \
        --db /var/tmp/w_slice15/survey.db
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

INSN = re.compile(r"^\s*/\* [0-9A-F]+ [0-9A-F]+ [0-9A-F ]+\*/\s+(\S+)")
BRANCH = re.compile(r"^(b|beq|bne|blt|bgt|ble|bge|bdnz|bdz|bso|bns|bc|bclr|bctrl)$")

SCHEMA = """
CREATE TABLE IF NOT EXISTS survey(
  unit TEXT PRIMARY KEY, module TEXT, bytes INT, insns INT, calls INT, branches INT,
  loads INT, stores INT, alu INT, fp INT, distinct_mnem INT, labels INT, complexity REAL,
  score REAL);
"""


def metrics(asm: Path) -> dict:
    text = asm.read_text()
    mnems = []
    for line in text.splitlines():
        m = INSN.match(line)
        if m:
            mnems.append(m.group(1))
    calls = sum(1 for m in mnems if m in ("bl", "bctrl"))
    branches = sum(1 for m in mnems if BRANCH.match(m))
    loads = sum(1 for m in mnems if m.startswith(("lwz", "lbz", "lhz", "lha", "lfs", "lfd",
                                                 "lmw", "lwzu", "lbzu", "lhzu")))
    stores = sum(1 for m in mnems if m.startswith(("stw", "stb", "sth", "stfs", "stfd", "stmw",
                                                   "stwu", "stbu", "sthu")))
    fp = sum(1 for m in mnems if m.startswith(("lfs", "lfd", "stfs", "stfd", "fmr", "fadd",
                                               "fsub", "fmul", "fdiv", "fcmpo", "fcmpu",
                                               "frsp", "fneg", "fctiw", "ps_")))
    alu = len(mnems) - calls - branches - loads - stores - fp
    labels = len(re.findall(r"^\.L_[0-9A-F]+:", text, re.M))
    return {"insns": len(mnems), "calls": calls, "branches": branches, "loads": loads,
            "stores": stores, "fp": fp, "alu": alu,
            "distinct_mnem": len(set(mnems)), "labels": labels,
            # how many decisions the reader has to hold: branches dominate, calls second.
            "complexity": branches * 3 + calls * 2 + labels * 2 + len(set(mnems))}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--slice", default="/tmp/opencode/slice15b.json")
    ap.add_argument("--db", default="/var/tmp/w_slice15/survey.db")
    a = ap.parse_args(argv)
    units = json.loads(Path(a.slice).read_text())["units"]
    con = sqlite3.connect(a.db)
    con.executescript(SCHEMA)
    rows = []
    for u in units:
        module, _, name = u.rpartition(":")
        if not name:
            module, name = "main", u
        paths = M.unit_paths(module, name)
        asm = Path(paths["asm"])
        if not asm.is_file():
            continue
        mt = metrics(asm)
        size = asm.stat().st_size  # placeholder, replaced below
        retail = Path(paths["retail"])
        nbytes = 0
        if retail.is_file():
            nbytes = len(M.section_bytes(retail).get(".text", b""))
        rows.append((u, module, nbytes, mt))
    rows.sort(key=lambda r: (r[3]["complexity"], r[2]))
    for u, module, nbytes, mt in rows:
        con.execute("insert or replace into survey values"
                    " (?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                    (u, module, nbytes, mt["insns"], mt["calls"], mt["branches"],
                     mt["loads"], mt["stores"], mt["alu"], mt["fp"], mt["distinct_mnem"],
                     mt["labels"], mt["complexity"], 0.0))
    con.commit()
    for u, module, nbytes, mt in rows[:30]:
        print(f"{mt['complexity']:4d} {nbytes:5d}B {mt['insns']:4d}i br{mt['branches']:3d} "
              f"call{mt['calls']:2d} st{mt['stores']:3d} {u}")
    print(f"{len(rows)} units surveyed -> {a.db}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
