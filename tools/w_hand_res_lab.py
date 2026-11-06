#!/usr/bin/env python3
"""Hand-authoring bench for the near-miss lanes: dump, disassemble, try, journal.

The hand lane differs from the lattice lanes in one thing only: it needs to read the *whole*
retail function and the *whole* candidate next to each other, and it needs the candidate to
land on disk with the extension retail's language mode demands. Doing either by hand cost a
round trip each time (a `.c` file holding `extern "C"` is a syntax error under mwcc, and a
4-instruction window hides the data flow that produced the differing word).

    python3 tools/w_hand_res_lab.py dump main:fn_80177628      # best body -> work dir
    python3 tools/w_hand_res_lab.py dis  main:fn_80177628      # retail vs best body, whole text
    python3 tools/w_hand_res_lab.py try  main:fn_80177628 scratch/work/w_hand_res/fn.c \
        --compiler GC/1.3 --flags=-O4
    python3 tools/w_hand_res_lab.py log  --unit ... --verdict ... --residual ...
"""
from __future__ import annotations

import argparse
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work" / "w_hand_res"

JOURNAL = """
create table if not exists w_hand_res_tool (
  tool text, command_exactly_as_run text, input text, expected text, observed text,
  why_it_matters text, workaround_you_used text, units_blocked int, bytes_blocked int,
  severity text, ts real)
"""
LEDGER = """
create table if not exists w_hand_res_ledger (
  unit text, bytes int, pct_before real, pct_after real, compiler text, flags text,
  verdict text, residual text, ts real)
"""


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=120)
    c.executescript(JOURNAL)
    c.executescript(LEDGER)
    return c


def split(unit: str) -> tuple[str, str]:
    mod, _, name = unit.rpartition(":")
    if not mod:
        raise SystemExit(f"unit needs module:name, got {unit!r}")
    return mod, name


def best(unit: str):
    c = sqlite3.connect(DB, timeout=120)
    row = c.execute(
        "select src, compiler, flags, pct from w_cand_src where unit=? "
        "order by pct desc limit 1", (unit,)).fetchone()
    if not row:
        row = c.execute(
            "select src, compiler, flags, pct from w_rel5_score where unit=? "
            "order by pct desc limit 1", (unit,)).fetchone()
    return row


def cmd_dump(a) -> int:
    import match as M
    mod, name = split(a.unit)
    row = best(a.unit)
    if not row:
        print(f"{a.unit}: no candidate body in w_cand_src")
        return 1
    src, compiler, flags, pct = row
    suffix = M.source_suffix(mod, name)
    WORK.mkdir(parents=True, exist_ok=True)
    out = Path(a.out) if a.out else WORK / f"{name}{suffix}"
    out.write_text(src)
    print(f"{out}  ({pct:.2f}%  {compiler} {flags})")
    return 0


def cmd_dis(a) -> int:
    import insn_diff
    import match as M
    mod, name = split(a.unit)
    paths = M.unit_paths(mod, name)
    ret = insn_diff.instructions(paths["retail"])
    print(f"=== retail {paths['retail'].name}  ({len(ret)} words)")
    for i, x in enumerate(ret):
        print(f" {i:4d} {x}")
    cand = Path(a.src) if a.src else None
    if cand and cand.is_file():
        # Compile-in-place is `try`; here only show an existing object.
        obj = Path(a.obj) if a.obj else None
        if obj and obj.is_file():
            ci = insn_diff.instructions(obj)
            print(f"=== candidate {obj.name}  ({len(ci)} words)")
            for i, x in enumerate(ci):
                mark = "  " if i < len(ret) and ret[i] == x else ">>"
                print(f" {mark} {i:4d} {x}")
    return 0


DEFAULT_SWEEP = ["GC/1.3", "GC/1.2.5n", "GC/1.2.5", "GC/1.3.2", "GC/2.0",
                 "GC/2.5", "GC/2.6", "GC/3.0a3", "GC/1.0", "GC/1.1", "GC/1.1p1"]


def cmd_sweep(a) -> int:
    """Score ONE hand-authored body across the plausible compilers.

    The lattice waves swept compilers against m2c's body, so a hand-rebuilt body has never
    been measured on the compiler axis. Re-running a handful of cells on a *new* body is not
    a lattice re-run: the body is the axis that changed.
    """
    import match as M
    import w_finish_screen as S
    import insn_diff
    mod, name = split(a.unit)
    paths = M.unit_paths(mod, name)
    src = Path(a.src)
    compilers = a.compilers.split(",") if a.compilers else DEFAULT_SWEEP
    best = None
    for comp in compilers:
        obj = WORK / f"sweep__{mod}__{name}__{comp.replace('/', '_')}.o"
        ok, log, used = M.build_like_install(src, obj, comp, S.split_flags(a.flags),
                                             paths["retail"])
        if not ok:
            print(f"  {comp:12s} does not compile")
            continue
        tb = M.section_bytes(paths["retail"]).get(".text", b"")
        cb = M.section_bytes(obj).get(".text", b"")
        words = min(len(tb), len(cb)) // 4
        bad = [i for i in range(words) if tb[i * 4:i * 4 + 4] != cb[i * 4:i * 4 + 4]]
        pct = 100.0 * (words - len(bad)) / words if words else 0.0
        nb = len(bad) + abs(len(tb) - len(cb)) // 4
        print(f"  {comp:12s} {pct:6.2f}%  bad={nb}/{len(tb)//4}")
        if best is None or nb < best[1]:
            best = (comp, nb, pct, obj)
    if not best:
        return 1
    print(f"best: {best[0]} bad={best[1]} {best[2]:.2f}%")
    if best[1]:
        ta, ca = insn_diff.instructions(paths["retail"]), insn_diff.instructions(best[3])
        for i in range(max(len(ta), len(ca))):
            t = ta[i] if i < len(ta) else ""
            c = ca[i] if i < len(ca) else ""
            print(f" {'' if t == c else '>>'} {i:4d} {t:30s} | {c}")
    return 0


def cmd_log(a) -> int:
    import time
    c = conn()
    c.execute("insert into w_hand_res_ledger values (?,?,?,?,?,?,?,?,?)",
              (a.unit, a.bytes, a.pct_before, a.pct_after, a.compiler, a.flags,
               a.verdict, a.residual, time.time()))
    c.commit()
    print("logged")
    return 0


def cmd_journal(a) -> int:
    import time
    c = conn()
    c.execute("insert into w_hand_res_tool values (?,?,?,?,?,?,?,?,?,?,?)",
              (a.tool, a.command, a.input, a.expected, a.observed, a.why, a.workaround,
               a.units_blocked, a.bytes_blocked, a.severity, time.time()))
    c.commit()
    print("journaled")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    d = sub.add_parser("dump")
    d.add_argument("unit")
    d.add_argument("--out")
    d.set_defaults(fn=cmd_dump)

    s = sub.add_parser("dis")
    s.add_argument("unit")
    s.add_argument("src", nargs="?")
    s.add_argument("--obj")
    s.set_defaults(fn=cmd_dis)

    w = sub.add_parser("sweep")
    w.add_argument("unit")
    w.add_argument("src")
    w.add_argument("--flags", default="-O4,p")
    w.add_argument("--compilers", default="")
    w.set_defaults(fn=cmd_sweep)

    l = sub.add_parser("log")
    l.add_argument("--unit", required=True)
    l.add_argument("--bytes", type=int, default=0)
    l.add_argument("--pct-before", type=float, default=0.0)
    l.add_argument("--pct-after", type=float, default=0.0)
    l.add_argument("--compiler", default="")
    l.add_argument("--flags", default="")
    l.add_argument("--verdict", default="")
    l.add_argument("--residual", default="")
    l.set_defaults(fn=cmd_log)

    j = sub.add_parser("journal")
    j.add_argument("--tool", required=True)
    j.add_argument("--command", required=True)
    j.add_argument("--input", default="")
    j.add_argument("--expected", default="")
    j.add_argument("--observed", default="")
    j.add_argument("--why", default="")
    j.add_argument("--workaround", default="")
    j.add_argument("--units-blocked", type=int, default=0)
    j.add_argument("--bytes-blocked", type=int, default=0)
    j.add_argument("--severity", default="info")
    j.set_defaults(fn=cmd_journal)

    a = ap.parse_args(argv)
    return a.fn(a)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
