#!/usr/bin/env python3
"""Rank a slice by how *guessable* the original source is, not just by size.

`w_slice15_survey.py` counts shape; this one counts the things that actually decide whether a
body can be transcribed byte-exactly in one sitting:

  * callee-saved GPRs and FPRs the prologue spills -- every one is an allocation decision that
    has to be reproduced from a source we do not have,
  * whether the body has a loop (backward branch),
  * distinct 16-bit immediates and distinct registers touched -- high counts mean the compiler
    was juggling, which means the residual will be a register-home class we cannot steer,
  * jump tables and float arithmetic.

    python3 tools/w_slice15_rank.py --slice /tmp/opencode/slice15b.json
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

LINE = re.compile(r"^\s*/\* [0-9A-F]+ [0-9A-F]+ [0-9A-F ]+\*/\s+(.+)$")
REG = re.compile(r"\br(\d+)\b")
FREG = re.compile(r"\bf(\d+)\b")
IMM = re.compile(r"0x[0-9A-Fa-f]+|(?<![\w-])\d+\b")


def analyse(asm: Path) -> dict:
    lines = []
    for raw in asm.read_text().splitlines():
        m = LINE.match(raw)
        if m:
            lines.append(m.group(1))
    regs, fregs, imms = set(), set(), set()
    saves_gpr = saves_fpr = 0
    branches = []
    loop = False
    jt = 0
    floatops = 0
    for i, ins in enumerate(lines):
        op = ins.split()[0]
        for r in REG.findall(ins):
            regs.add(int(r))
        for r in FREG.findall(ins):
            fregs.add(int(r))
        for x in IMM.findall(ins.split(None, 1)[1] if " " in ins else ""):
            imms.add(x)
        if op == "stfd":
            saves_fpr += 1
        elif op == "stmw":
            saves_gpr += 5
        elif op in ("stw", "stb") and "(r1)" in ins and i < 6:
            saves_gpr += 1
        if op.startswith("b") and op not in ("blr", "bctrl", "bl"):
            m = re.search(r"\.L_([0-9A-F]+)", ins)
            if m:
                branches.append((m.group(1), i))
        if op == "b" and "0x" not in ins and ".L_" not in ins:
            jt += 1
        if op.startswith(("fadd", "fsub", "fmul", "fdiv", "fmadd", "fmsub", "fnmadd",
                          "fnmsub", "frsp", "fres", "frsqrte")):
            floatops += 1
    # a backward branch to an earlier label is a loop
    labels = {}
    for i, ins in enumerate(lines):
        pass
    for name, idx in branches:
        labels.setdefault(name, idx)
    for name, idx in branches:
        if name in labels and idx > labels[name]:
            loop = True
    return {"insns": len(lines), "gpr_saves": saves_gpr, "fpr_saves": saves_fpr,
            "nregs": len(regs), "nfregs": len(fregs), "nimms": len(imms),
            "branches": len(branches), "loop": int(loop), "floatops": floatops,
            "calls": sum(1 for x in lines if x.startswith(("bl ", "bctrl")))}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--slice", default="/tmp/opencode/slice15b.json")
    ap.add_argument("--max-insns", type=int, default=10000)
    ap.add_argument("--limit", type=int, default=25)
    a = ap.parse_args(argv)
    units = json.loads(Path(a.slice).read_text())["units"]
    con = sqlite3.connect("/var/tmp/w_slice15/survey.db")
    rows = []
    for u in units:
        module, _, name = u.rpartition(":")
        if not name:
            module, name = "main", u
        p = M.unit_paths(module, name)
        asm = Path(p["asm"])
        if not asm.is_file():
            continue
        a_ = analyse(asm)
        if a_["insns"] > a.max_insns:
            continue
        retail = Path(p["retail"])
        nbytes = len(M.section_bytes(retail).get(".text", b"")) if retail.is_file() else 0
        # cost: every extra allocation the reader must reproduce, every control-flow decision
        cost = (a_["fpr_saves"] * 3 + a_["gpr_saves"] * 2 + a_["loop"] * 4
                + a_["branches"] * 2 + a_["calls"] * 2 + a_["nimms"] * 0.3
                + a_["floatops"] * 0.5 + a_["nfregs"] * 0.5)
        rows.append((cost, nbytes, u, a_))
    rows.sort(key=lambda r: r[0])
    print(f"{'cost':>6} {'bytes':>5} {'insns':>5} gpr fpr regs fregs imms br loop float calls  unit")
    for cost, nbytes, u, a_ in rows[: a.limit]:
        print(f"{cost:6.1f} {nbytes:5d} {a_['insns']:5d} {a_['gpr_saves']:3d} {a_['fpr_saves']:3d}"
              f" {a_['nregs']:4d} {a_['nfregs']:5d} {a_['nimms']:4d} {a_['branches']:2d}"
              f" {a_['loop']:4d} {a_['floatops']:5d} {a_['calls']:5d}  {u}")
    con.executescript("CREATE TABLE IF NOT EXISTS rank(unit TEXT PRIMARY KEY, cost REAL,"
                      " bytes INT, insns INT, gpr_saves INT, fpr_saves INT, nregs INT,"
                      " nfregs INT, nimms INT, branches INT, loop INT, floatops INT,"
                      " calls INT)")
    for cost, nbytes, u, a_ in rows:
        con.execute("insert or replace into rank values(?,?,?,?,?,?,?,?,?,?,?,?,?)",
                    (u, cost, nbytes, a_["insns"], a_["gpr_saves"], a_["fpr_saves"],
                     a_["nregs"], a_["nfregs"], a_["nimms"], a_["branches"], a_["loop"],
                     a_["floatops"], a_["calls"]))
    con.commit()
    con.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
