#!/usr/bin/env python3
"""Try one source against one unit across a recipe matrix, and print the best shapes.

    python3 tools/w_r2p3_try.py main:fn_801BBB6C /tmp/x.c
    python3 tools/w_r2p3_try.py main:fn_801BBB6C /tmp/x.c --matrix "-O2 -O3"

Printing is deliberately terse: one line per recipe with pct, size and the first differing
word pair, so a search loop over source shapes stays readable. `--diff` prints the full
instruction blame of the best recipe.
"""
from __future__ import annotations

import argparse
import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
os.environ.setdefault("MWCC_TMP", "/var/tmp/w_r2p3/wibo")
os.environ.setdefault("TMPDIR", "/var/tmp/w_r2p3/tmp")
os.environ.setdefault("SFA_NO_RECORD", "1")

import match as M  # noqa: E402

COMPILERS = ["GC/2.6", "GC/1.2.5n", "GC/1.3", "GC/1.3.2"]
BASE = ["-O4,p", "-O3,p", "-O2,p", "-O1,p", "-O4,s", "-O3,s", "-O2,s"]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--matrix", default="")
    ap.add_argument("--compiler", nargs="*", default=[])
    ap.add_argument("--flags", default="")
    ap.add_argument("--diff", action="store_true")
    ap.add_argument("--top", type=int, default=8)
    a = ap.parse_args(argv)
    module, _, stem = a.unit.partition(":")
    if not stem:
        module, stem = "main", a.unit
    retail = M.unit_paths(module, stem)["retail"]
    comps = a.compiler or COMPILERS
    if a.flags:
        bases = [a.flags.split()]
    elif a.matrix:
        bases = [m.split() for m in a.matrix.split("|")]
    else:
        bases = [b.split() for b in BASE]
    src = Path(a.source)
    out = Path("/var/tmp/w_r2p3/try")
    out.mkdir(parents=True, exist_ok=True)
    rows = []
    for comp in comps:
        for fl in bases:
            obj = out / f"{stem}_{comp.replace('/', '_')}_{abs(hash(tuple(fl))) % 99999}.o"
            ok, log = M.build(src, obj, comp, fl)
            if not ok:
                rows.append((0.0, comp, " ".join(fl), len(M.section_bytes(obj).get(".text", b"")),
                             "COMPILE: " + log.strip().splitlines()[-1][:100] if log.strip() else "COMPILE"))
                continue
            sc = M.score(module, stem, obj)
            tex = M.section_bytes(obj).get(".text", b"")
            rows.append((sc["pct"], comp, " ".join(fl), len(tex), sc.get("first_diff", "")))
    rows.sort(key=lambda r: (-r[0], r[3]))
    for pct, comp, fl, size, fd in rows[: a.top]:
        print(f"{pct:6.2f}% {size:5d}B {comp:11s} {fl:28s} {fd}")
    if a.diff and rows:
        best = rows[0]
        obj = out / f"{stem}_{best[1].replace('/', '_')}_{abs(hash(tuple(best[2].split()))) % 99999}.o"
        d = M.score(module, stem, obj)
        print("sections:", d["sections"], "reloc:", d.get("reloc_equal"))
        for line in (M.__dict__.get("_blame") or []):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
