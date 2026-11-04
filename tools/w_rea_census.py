#!/usr/bin/env python3
"""w_rea_census: shape census of every unmatched unit, so the wave picks targets by evidence.

The remaining work is not uniform: a 600-byte function that falls off one ``blr`` and never
branches is transcription, while a 600-byte function with 40 basic blocks is a wall.  This
classifies every unit in the install queue from its own retail listing and stores the result in
an out-of-tree database (never a ledger file).

    python3 tools/w_rea_census.py                 # (re)build /var/tmp/w_rea/w_rea.db:shape
    python3 tools/w_rea_census.py --top 30         # ranked tractability report
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PROJ = Path(os.environ.get("W_REA_DIR", "/var/tmp/w_rea"))
DB = PROJ / "w_rea.db"
PROJECT_DB = ROOT / "scratch" / "data" / "project.db"
ASM = ROOT / "build" / "GF7E01" / "asm"

INSN = re.compile(r"^/\* ([0-9A-Fa-f]{8}) [0-9A-Fa-f]+ +[0-9A-Fa-f ]+ \*/\s+(\S+)\s*(.*)$")
LABEL = re.compile(r"^(\.L_[0-9A-Fa-f]+|\.L_\w+|@\d+):$")
BRANCH = {"b", "bl", "bc", "bcl", "blr", "bctr", "bclr", "bctrl", "beq", "bne", "blt", "bge",
          "bgt", "ble", "bdnz", "bdz", "beqlr", "bnelr", "bgtlr", "bltlr", "bgelr", "blelr",
          "bdnzlr", "bdzlr", "bdnzt", "bdnzf", "beqctr", "bnectr"}
LOADS = {"lwz", "lbz", "lhz", "lha", "lmw", "lfs", "lfd", "lwa", "lwzu", "lbzu", "lfsu"}
STORES = {"stw", "stb", "sth", "stmw", "stfs", "stfd", "stwu", "stbu", "sthu", "stwux"}
FLOATY = {"fmul", "fadd", "fsub", "fdiv", "fmadd", "fmsub", "fnmadd", "fnmsub", "fcmpo",
          "fcmpu", "fctiwz", "fres", "frsqrte", "frsp", "fneg", "fabs", "fmr", "lfs", "lfd",
          "stfs", "stfd", "psq_l", "psq_st", "ps_mul", "ps_add", "ps_sum0", "ps_muls0"}

SCHEMA = """
CREATE TABLE IF NOT EXISTS shape (
    module TEXT NOT NULL, unit TEXT NOT NULL,
    bytes INTEGER, functions INTEGER, blocker TEXT, extab INTEGER,
    insns INTEGER, branches INTEGER, labels INTEGER, calls INTEGER,
    loads INTEGER, stores INTEGER, flops INTEGER, sda INTEGER,
    jmptbl INTEGER, fnptr INTEGER, fpu INTEGER,
    linear_bytes INTEGER, linear_funcs INTEGER, biggest_linear INTEGER,
    first_insn TEXT,
    PRIMARY KEY (module, unit)
);
"""


def classify(path: Path) -> dict:
    fns: list[dict] = []
    cur = None
    pending = 0            # .ctors / extab style trailing data
    for raw in path.read_text(errors="replace").splitlines():
        s = raw.strip()
        if s.startswith(".fn "):
            cur = {"name": s.split()[1].rstrip(","), "insns": 0, "br": 0, "lbl": 0,
                   "calls": 0, "ld": 0, "st": 0, "fl": 0, "sda": 0, "jt": 0, "fnptr": 0}
            fns.append(cur)
            continue
        if s.startswith(".endfn"):
            cur = None
            continue
        if cur is None:
            continue
        if LABEL.match(s):
            cur["lbl"] += 1
            continue
        m = INSN.match(s)
        if not m:
            continue
        _addr, op, ops = m.group(1), m.group(2), m.group(3)
        cur["insns"] += 1
        if op in BRANCH:
            cur["br"] += 1
            if op in ("bl", "bcl"):
                cur["calls"] += 1
            continue          # bl*r / bctr are not basic blocks
        if op in LOADS:
            cur["ld"] += 1
        elif op in STORES:
            cur["st"] += 1
        if op in FLOATY:
            cur["fl"] += 1
        if "@sda21" in ops:
            cur["sda"] += 1
        if "jumptable_" in ops:
            cur["jt"] += 1
        if op in ("mtctr",) and "fn_" in ops:
            cur["fnptr"] += 1
    del pending
    return {"fns": fns}


def build() -> int:
    PROJ.mkdir(parents=True, exist_ok=True)
    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)
    src = sqlite3.connect(f"file:{PROJECT_DB}?mode=ro", uri=True)
    rows = src.execute("SELECT module, unit, bytes, functions, blocker, extab FROM queue").fetchall()
    src.close()
    out = []
    for module, unit, nbytes, nfuncs, blocker, extab in rows:
        p = ASM / f"{unit}.s" if module == "main" else ROOT / "build" / "GF7E01" / module / "asm" / f"{unit}.s"
        if not p.is_file():
            continue
        c = classify(p)
        fns = [f for f in c["fns"] if f["insns"]]
        if not fns:
            continue
        tot = sum(f["insns"] for f in fns)
        # A "linear" body: no conditional branch and at most one unconditional tail jump.
        lin = [f for f in fns if f["br"] <= 1]
        lin_bytes = sum(4 * f["insns"] for f in lin)
        out.append((
            module, unit, nbytes, len(fns), blocker, extab,
            tot, sum(f["br"] - f["calls"] for f in fns), sum(f["lbl"] for f in fns),
            sum(f["calls"] for f in fns), sum(f["ld"] for f in fns),
            sum(f["st"] for f in fns), sum(f["fl"] for f in fns),
            sum(f["sda"] for f in fns), sum(f["jt"] for f in fns),
            sum(f["fnptr"] for f in fns), 1 if any(f["fl"] for f in fns) else 0,
            lin_bytes, len(lin), max((4 * f["insns"] for f in lin), default=0),
            p.read_text(errors="replace").split("\n.fn ")[1].split("\n")[1].strip()[:40],
        ))
    conn.executemany("INSERT OR REPLACE INTO shape VALUES (%s)" % ",".join("?" * 21), out)
    conn.commit()
    print(f"shape: {len(out)} units")
    return 0


def report(top: int) -> int:
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    print("total linear bytes in queue:",
          conn.execute("SELECT SUM(linear_bytes) FROM shape").fetchone()[0])
    print("total units with >=1 linear body:",
          conn.execute("SELECT COUNT(*) FROM shape WHERE linear_bytes>0").fetchone()[0])
    q = """SELECT module||':'||unit, bytes, functions, blocker, insns, branches,
                  biggest_linear, linear_bytes
           FROM shape WHERE linear_bytes >= 200
           ORDER BY linear_bytes DESC LIMIT ?"""
    for r in conn.execute(q, (top,)):
        print(r)
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--top", type=int, default=0)
    a = ap.parse_args(argv)
    if a.top:
        return report(a.top)
    return build()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
