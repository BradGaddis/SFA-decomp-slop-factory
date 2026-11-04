#!/usr/bin/env python3
"""Find the C shape that makes MWCC keep a live entry guard over an unrolled store loop.

Retail bodies in this band (`fn_801BA608`, `fn_801DAD94`, `fn_801B8AF8`) start a run of
fully unrolled constant-trip stores with `li rX, 0 / cmpwi rX, K / bge`, and the guard is
*never taken* -- 0 is always less than K. `src/GF7E01/fn_801B8DC0.c` (matched) shows the same
guard on loops that are only partly unrolled, but a plain `for (i = 0; i < K; i++) *p++ = c;`
compiles with the guard removed. Without the rule, ~a dozen of the largest units in the slice
cannot be written byte-exactly, because one missing `li/cmpwi/bge` shifts every later word.

This sweeps the axes that can plausibly reach the unroller: store type, counter type, trip
count against the unroll threshold, destination (extern array of known vs unknown size, or a
parameter), the constant's spelling, loop form, and the two `-opt` switches that change
propagation. It reports every shape that emits a guard, i.e. `li rX,0` followed by a compare
against the same register with a forward branch and no counted loop for that trip count.

    python3 tools/w_slice15_guard_probe.py --db /var/tmp/w_slice15/guard.db --jobs 3
"""
from __future__ import annotations

import argparse
import itertools
import json
import re
import sqlite3
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

WORK = Path("/var/tmp/w_slice15/guard")
REGTYPES = ["s32", "u32", "s16", "u16", "u8", "s8"]
STORETYPES = [("s16", "s16", "0x7f"), ("u16", "u16", "0x7f"), ("s32", "s32", "0x7f"),
              ("s8", "s8", "0x7f"), ("u8", "u8", "0x7f")]
TRIPS = [16, 17, 24, 32, 33, 64]
DESTS = ["unknown", "known", "param"]
VALUES = ["literal", "cast_u8", "cast_s16"]
FORMS = ["for_ptr", "for_index", "while_ptr", "for_ptr_useafter", "for_end",
         "two_loops", "for_then_loop"]
FLAGSETS = [["-O4,p"], ["-O4,p", "-opt", "nopropagation"], ["-O4,p", "-opt", "nocse"],
            ["-O4,p", "-opt", "nopeephole"], ["-O4,p", "-opt", "nopropagation",
                                             "-opt", "nocse"]]

SCHEMA = """
CREATE TABLE IF NOT EXISTS guard(
  ts REAL, shape TEXT, store TEXT, counter TEXT, trip INT, dest TEXT, value TEXT,
  form TEXT, flags TEXT, guard INT, guard_insn TEXT, insns INT, bdnz INT, note TEXT);
"""

GUARD = re.compile(r"li\s*(r\d+)\s*,\s*(?:0x0|0)$")
CMP = re.compile(r"cmpl?wi\s*(r\d+)\s*,\s*(\S+)$")


def source(store, counter, trip, dest, value, form) -> str | None:
    decl_dest = {"unknown": f"extern {store} lbl_8036BA50[];",
                 "known": f"extern {store} lbl_8036BA50[0x400];",
                 "param": ""}[dest]
    ptype = {"unknown": f"{store} *p = lbl_8036BA50;",
             "known": f"{store} *p = lbl_8036BA50;",
             "param": f"{store} *p = dst;"}[dest]
    val = {"literal": "0x7f", "cast_u8": "(u8)0x7f", "cast_s16": "(s16)0x7f"}[value]
    if form == "for_ptr":
        body = f"for (i = 0; i < {trip}; i++) {{ *p++ = {val}; }}"
        after = "*p++ = 0x10;"
    elif form == "for_index":
        body = f"for (i = 0; i < {trip}; i++) {{ p[i] = {val}; }}"
        after = "p[0] = 0x11;"
    elif form == "while_ptr":
        body = (f"i = 0;\n    while (i < {trip}) {{ *p++ = {val}; i++; }}")
        after = "*p++ = 0x10;"
    elif form == "for_end":
        body = f"for (i = 0; i < {trip}; i++) {{ *p++ = {val}; }}"
        after = ""
    elif form == "two_loops":
        body = (f"for (i = 0; i < {trip}; i++) {{ *p++ = {val}; }}\n"
                f"    for (i = 0; i < {trip}; i++) {{ *p++ = 0x11; }}")
        after = "*p++ = 0x10;"
    elif form == "for_then_loop":
        body = f"for (i = 0; i < {trip}; i++) {{ *p++ = {val}; }}"
        after = ("*p++ = 0x10;\n    for (i = 0; i < 3; i++) { *p++ = 0x12; }")
    else:  # useafter
        body = f"for (i = 0; i < {trip}; i++) {{ *p++ = {val}; }}"
        after = "*p++ = 0x10;\n    g_ = i;"
    sig = "void f(void *dst)" if dest == "param" else "void f(void)"
    return (f'#include "types.h"\n{decl_dest}\n'
            + ("extern s32 g_;\n" if form == "for_ptr_useafter" else "")
            + f"{sig} {{\n    {counter} i;\n    {ptype}\n    {body}\n    {after}\n}}\n")


def disasm(obj: Path) -> list[str]:
    out = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text",
                 str(obj)]).stdout
    return [l.split("\t")[-1].strip() for l in out.splitlines() if ":\t" in l]


def probe(job) -> dict:
    (store, counter, trip, dest, value, form, flags, index) = job
    text = source(store, counter, trip, dest, value, form)
    if text is None:
        return None
    WORK.mkdir(parents=True, exist_ok=True)
    src = WORK / f"g{index:05d}.c"
    obj = WORK / f"g{index:05d}.o"
    src.write_text(text)
    ok, log = M.build(src, obj, "GC/1.3", flags)
    if not ok:
        return {"shape": src.stem, "note": (log or "")[-160:].replace("\n", " ")}
    ins = disasm(obj)
    guard, insn = 0, ""
    for k, line in enumerate(ins):
        m = GUARD.match(line.strip())
        if not m:
            continue
        reg = m.group(1)
        for j in range(k + 1, min(k + 4, len(ins))):
            cm = CMP.match(ins[j].strip())
            if cm and cm.group(1) == reg:
                guard, insn = 1, f"{line.strip()} / {ins[j].strip()}"
                break
        if guard:
            break
    return {"shape": f"{store}/{counter}/K{trip}/{dest}/{value}/{form}", "trips": trip,
            "store": store, "counter": counter, "trip": trip, "dest": dest, "value": value,
            "form": form, "flags": " ".join(flags), "guard": guard, "guard_insn": insn,
            "insns": len(ins), "bdnz": sum(1 for x in ins if x.startswith("bdnz")),
            "note": ""}


def control() -> int:
    """The detector must fire on a body known to carry the guard."""
    asm = ROOT / "build" / "GF7E01" / "asm" / "fn_801B8DC0.s"
    if not asm.is_file():
        return -1
    ins = []
    for line in asm.read_text().splitlines():
        m = re.match(r"^\s*/\* [0-9A-F]+ [0-9A-F]+ [0-9A-F ]+\*/\s+(.+)$", line)
        if m:
            ins.append(m.group(1))
    for k, line in enumerate(ins):
        m = GUARD.match(line.strip())
        if m:
            for j in range(k + 1, min(k + 4, len(ins))):
                cm = CMP.match(ins[j].strip())
                if cm and cm.group(1) == m.group(1):
                    return k
    return -1


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--db", default="/var/tmp/w_slice15/guard.db")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--max", type=int, default=0)
    a = ap.parse_args(argv)
    ctl = control()
    print(f"control fn_801B8DC0 guard detected at instruction {ctl}", flush=True)
    if ctl < 0:
        print("detector broken; not sweeping", file=sys.stderr)
        return 3
    jobs = []
    for (stype, ctype, val), trip, dest, value, form, flags in itertools.product(
            STORETYPES, TRIPS, DESTS, VALUES, FORMS, FLAGSETS):
        jobs.append((stype, ctype, trip, dest, value, form, flags, len(jobs)))
    if a.max:
        jobs = jobs[: a.max]
    rows = []
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        for r in ex.map(probe, jobs):
            if r:
                rows.append(r)
    con = sqlite3.connect(a.db)
    con.executescript(SCHEMA)
    ts = time.time()
    for r in rows:
        con.execute("insert into guard values(?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                    (ts, r.get("shape", ""), r.get("store", ""), r.get("counter", ""),
                     r.get("trip", 0), r.get("dest", ""), r.get("value", ""),
                     r.get("form", ""), r.get("flags", ""), r.get("guard", 0),
                     r.get("guard_insn", ""), r.get("insns", 0), r.get("bdnz", 0),
                     r.get("note", "")))
    con.commit()
    hits = [r for r in rows if r.get("guard")]
    print(f"{len(rows)} shapes, {len(hits)} emit a guard")
    for r in hits[:40]:
        print(f"  GUARD {r['shape']:44s} bdnz={r['bdnz']} insns={r['insns']:4d} "
              f"{r['flags']}  [{r['guard_insn']}]")
    return 0 if hits else 2


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
