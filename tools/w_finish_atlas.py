#!/usr/bin/env python3
"""Classify every open unit's residual from the measurement the screen pass already made.

A wave that reports "97.14 % and not installable" for 683 units has told nobody anything
actionable. The question a next wave asks is *which kind* of difference is left, because one
class dies to a source edit (`cmpw` vs `cmplw` is a signedness), one dies to a recipe cell,
and one cannot die at all as a standalone body (a copy of a caller's register, a dead compare
left over from a switch dispatch in the caller - `mr r31,r30` where every source spelling
folds to `li`).

The class comes from the instruction diff, not from a hand-written table per unit:

  same_op_reg      same mnemonic, different register          - allocation, usually a shape
  same_op_mem      same mnemonic, different displacement      - a wrong struct offset
  signed_cmp       cmpw vs cmplw (or cmpwi vs cmplwi)         - signedness of one operand
  copy_vs_const    mr rA,rB  vs  li rA,K                      - a copy the compiler folded
  width            lbz/lhz/lwz (or stb/sth/stw) at one site   - a type width
  fp_precision     lfs/fmul s vs lfd/fmul (or frsp)            - float vs double
  order            both sides hold each other's instruction   - operand/statement order
  size             candidate .text is longer or shorter       - a missing or extra statement
  opcode           different mnemonic, nothing above applies  - different construct

    python3 tools/w_finish_atlas.py --build          # classify into w_finish_residual
    python3 tools/w_finish_atlas.py --report          # distribution + the worst classes
"""
from __future__ import annotations

import argparse
import collections
import json
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
create table if not exists w_finish_residual (
  unit text primary key, module text, pct real, bad int, words int,
  compiler text, flags text, cls text, detail text, sizes text, ts real);
create table if not exists w_finish_residual_unit (
  unit text, idx int, retail text, candidate text, kind text, ts real,
  primary key (unit, idx));
"""

_MNEM = re.compile(r"^\s*([a-z0-9_.]+)")


def _op(insn: str) -> str:
    m = _MNEM.match(insn or "")
    return m.group(1) if m else ""


def _operands(insn: str) -> list[str]:
    _, _, rest = (insn or "").partition(" ")
    return [t.strip() for t in rest.split(",") if t.strip()]


def _regs(insn: str) -> list[str]:
    return [o for o in _operands(insn) if re.fullmatch(r"[rf]?\d+", o)]


def classify(rows: list[dict], retail_words: int, cand_words: int) -> tuple[str, list[str]]:
    """One class per residual, from its instruction rows."""
    kinds: list[str] = []
    detail: list[str] = []
    for r in rows:
        a, b = r.get("retail", ""), r.get("candidate", "")
        oa, ob = _op(a), _op(b)
        if not a or not b:
            kinds.append("size")
            detail.append(f"offset {r['i']}: missing on one side")
            continue
        if a == b:
            continue
        if oa == ob:
            if {oa} & {"cmpw", "cmplw", "cmpwi", "cmplwi", "cmp"} and \
                    {oa, ob} & {"cmpw", "cmpwi"} and {oa, ob} & {"cmplw", "cmplwi"}:
                kinds.append("signed_cmp")
            elif {oa} & {"mr", "li", "lis"} and {oa, ob} & {"mr", "li"}:
                kinds.append("copy_vs_const")
            elif _regs(a) and _regs(b) and _operands(a) != _operands(b):
                # same mnemonic, same operand count, different register or displacement
                if [o for o in _operands(a) if not re.fullmatch(r"[rf]?\d+", o)] == \
                        [o for o in _operands(b) if not re.fullmatch(r"[rf]?\d+", o)]:
                    kinds.append("same_op_reg")
                else:
                    kinds.append("same_op_mem")
            else:
                kinds.append("same_op_reg")
        elif {oa, ob} <= {"cmpw", "cmplw", "cmpwi", "cmplwi"}:
            kinds.append("signed_cmp")
        elif {oa, ob} <= {"lbz", "lhz", "lwz", "lha", "lhau", "lwa"} or \
                {oa, ob} <= {"stb", "sth", "stw"}:
            kinds.append("width")
        elif {oa, ob} <= {"lfs", "lfd", "stfs", "stfd", "fmuls", "fmul", "fadds", "fadd",
                          "fsubs", "fsub", "fdivs", "fdiv", "frsp", "fcfid", "fctiwz"}:
            kinds.append("fp_precision")
        elif {oa, ob} <= {"mr", "li", "lis"}:
            kinds.append("copy_vs_const")
        else:
            kinds.append("opcode")
        detail.append(f"{r['i']}: {a}  |  {b}")
    if cand_words != retail_words:
        kinds.insert(0, "size")
        detail.insert(0, f"text {cand_words} words vs retail {retail_words}")
    if not kinds:
        return "none", detail
    # The class that names the most rows is the residual; ties break on the ladder above.
    order = ["size", "signed_cmp", "width", "fp_precision", "copy_vs_const", "opcode",
             "same_op_mem", "same_op_reg"]
    best = collections.Counter(kinds).most_common()
    top = max(best, key=lambda kv: (kv[1], -order.index(kv[0]) if kv[0] in order else -99))[0]
    # An adjacent swap of two instructions is an order residual, not two reg residuals.
    for x, y in zip(rows, rows[1:]):
        if x.get("candidate") and y.get("retail") and \
                x["candidate"].replace(" ", "") == y["retail"].replace(" ", "") and \
                x["retail"].replace(" ", "") == y.get("candidate", "").replace(" ", ""):
            top = "order"
            break
    return top, detail


def build() -> None:
    c = sqlite3.connect(DB, timeout=120)
    c.executescript(SCHEMA)
    # best measured cell per unit
    rows = c.execute(
        "select unit, compiler, flags, pct, bad, words, resid from w_finish_measure "
        "order by bad asc, pct desc").fetchall()
    best: dict[str, tuple] = {}
    for unit, comp, flags, pct, bad, words, resid in rows:
        if unit not in best:
            best[unit] = (comp, flags, pct, bad, words, resid)
    now = time.time()
    c.execute("delete from w_finish_residual")
    c.execute("delete from w_finish_residual_unit")
    for unit, (comp, flags, pct, bad, words, resid) in best.items():
        mod = unit.rpartition(":")[0] or "main"
        try:
            rr = json.loads(resid) if resid else []
        except ValueError:
            rr = []
        cand_words = words
        cls, detail = classify(rr, words, cand_words)
        if bad >= 10 ** 6:
            cls, detail = "nocompile", ["body does not compile"]
        c.execute("insert into w_finish_residual(unit,module,pct,bad,words,compiler,flags,cls,"
                  "detail,sizes,ts) values(?,?,?,?,?,?,?,?,?,?,?)",
                  (unit, mod, pct, bad, words, comp, flags, cls,
                   " ; ".join(detail[:6]), f"{words}w", now))
        for r in rr:
            c.execute("insert or replace into w_finish_residual_unit(unit,idx,retail,candidate,"
                      "kind,ts) values(?,?,?,?,?,?)",
                      (unit, r["i"], r.get("retail", ""), r.get("candidate", ""), cls, now))
    c.commit()
    print(f"classified {len(best)} units")


def report(limit: int) -> None:
    c = sqlite3.connect(DB, timeout=120)
    tot = c.execute("select count(*) from w_finish_residual").fetchone()[0]
    print(f"{tot} units classified")
    for cls, n, lo, hi in c.execute(
            "select cls, count(*), min(bad), max(bad) from w_finish_residual "
            "group by cls order by count(*) desc"):
        print(f"  {cls:14s} {n:4d} units   bad {lo}..{hi}")
    print(f"\nresiduals within 12 words (the recoverable band):")
    for unit, cls, pct, bad, words, det in c.execute(
            "select unit, cls, pct, bad, words, detail from w_finish_residual "
            "where bad <= 12 order by bad asc, pct desc limit ?", (limit,)):
        print(f"  {unit:38s} {cls:13s} pct={pct:6.2f} bad={bad:3d}/{words:3d} {det[:96]}")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--build", action="store_true")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--limit", type=int, default=60)
    a = ap.parse_args(argv)
    if a.build:
        build()
    if a.report or not a.build:
        report(a.limit)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
