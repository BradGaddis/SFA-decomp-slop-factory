#!/usr/bin/env python3
"""Rank the main <1 KB band by how mechanical the body is.

The unit of work in this band is a *body shape*, not a unit, so this scores each
unmatched main unit under 1 KB on the properties that decide how cheap the
reconstruction is:

  calls    number of `bl` sites (a straight-line call sequence is a transcription)
  cond     conditional branches (control flow the source has to reproduce)
  loops    backward branches (a loop the source must spell as a loop)
  fpr      floating-point instructions (the FPR home wall)
  words    instruction count

`--class flat-calls` selects bodies that are essentially call sequences: many calls,
no loops, few conditional branches. `--class straight` selects bodies with no branch
at all. Both are the cheapest bytes in the slice and the ones a template can repeat.

    python3 tools/w_mainsmall_rank.py --class flat-calls --min-bytes 256 --limit 40
    python3 tools/w_mainsmall_rank.py --class straight --limit 40 --json /var/tmp/w/x.json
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

DB = ROOT / "scratch" / "data" / "project.db"
_LINE = re.compile(r"^\s*(?:/\*[^*]*\*/\s*)?(\S+)")


def classify(module: str, unit: str) -> dict | None:
    text = M.unit_paths(module, unit)["asm"].read_text(errors="replace")
    ops = []
    for line in text.splitlines():
        m = _LINE.match(line)
        if m:
            ops.append(m.group(1))
    if not ops:
        return None
    calls = sum(1 for o in ops if o == "bl")
    loops = sum(1 for o in ops if o.startswith("bdnz") or o.startswith("bdnzt"))
    cond = sum(1 for o in ops if o.startswith("b") and o not in
               ("bl", "blr", "b", "blrl"))
    fpr = sum(1 for o in ops if o.startswith(("lfs", "lfd", "stfs", "stfd", "fmul", "fadd",
                                             "fsub", "fdiv", "fcmpo", "fcmpu", "fabs",
                                             "fneg", "frsp", "fctiw", "psq", "ps_")))
    exotic = sum(1 for o in ops if o.startswith(("mtspr", "mfspr", "stwux", "lwzux", "stswi",
                                                 "lswi", "dcbz", "dcbf", "icbi", "sync",
                                                 "eieio", "tlbie", "stwcx", "lwarx", "sc",
                                                 "lmw", "stmw", "ps_", "psq_")))
    return {"unit": unit, "module": module, "words": len(ops), "calls": calls,
            "loops": loops, "cond": cond, "fpr": fpr, "exotic": exotic}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--class", dest="cls", default="flat-calls")
    ap.add_argument("--min-bytes", type=int, default=0)
    ap.add_argument("--max-bytes", type=int, default=1024)
    ap.add_argument("--limit", type=int, default=40)
    ap.add_argument("--json")
    a = ap.parse_args(argv)
    c = sqlite3.connect(DB)
    rows = c.execute("select unit,bytes from queue where module='main' and bytes between ? and ?",
                     (a.min_bytes, a.max_bytes)).fetchall()
    out = []
    for unit, size in rows:
        f = classify("main", unit)
        if not f:
            continue
        f["bytes"] = size
        if a.cls == "flat-calls":
            if f["loops"] or f["cond"] > 2 or f["calls"] < 3 or f["fpr"] > 4:
                continue
        elif a.cls == "straight":
            if f["loops"] or f["cond"] or f["calls"]:
                continue
        elif a.cls == "no-loop":
            if f["loops"]:
                continue
        elif a.cls == "clean":
            if f["loops"] or f["cond"] > 2 or f["fpr"] > 2 or f["exotic"]:
                continue
        out.append(f)
    out.sort(key=lambda f: -f["bytes"])
    if a.json:
        Path(a.json).write_text(json.dumps(out, indent=1))
    for f in out[:a.limit]:
        print(f"{f['unit']:<24} {f['bytes']:>5}B {f['words']:>4}w calls={f['calls']:>3} "
              f"cond={f['cond']:>2} loops={f['loops']} fpr={f['fpr']:>2}")
    print(f"# {len(out)} units, {sum(f['bytes'] for f in out)} B")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
