#!/usr/bin/env python3
"""w_tri_large_diff.py - side-by-side aligned diff of a candidate against retail.

Prints aligned blocks: retail instruction, candidate instruction, for every
run that is not equal, with the retail/candidate word index.  Branch targets,
displacement-bearing operands and symbol names are normalised only for
*alignment*, never for the printed text.

    python3 tools/w_tri_large_diff.py mbg0:fn_19_4148 <src.c> [--compiler GC/1.3] [--flags ...] [-n N]
"""
from __future__ import annotations

import argparse
import difflib
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

OPS = None


def stream(path: Path) -> list[str]:
    r = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "-r", "--section=.text", str(path)])
    out = []
    for line in r.stdout.splitlines():
        p = line.split("\t")
        if len(p) >= 3 and p[0].strip().endswith(":") and p[1].strip():
            try:
                bytes.fromhex(p[1].replace(" ", ""))
            except ValueError:
                continue
            out.append(p[2].strip())
        elif len(p) >= 2 and p[0].strip().endswith(":") and "R_PPC" in p[-1] and out:
            out[-1] += "  [" + p[-1].strip() + "]"
    return out


def key(t: str) -> str:
    t = re.sub(r"0x[0-9a-f]+", "#", t)
    t = re.sub(r"\b[0-9a-f]{4,}\b", "#", t)
    t = re.sub(r"<[^>]*>", "<>", t)
    t = re.sub(r"\[.*?\]", "", t)
    t = re.sub(r"\br\d+\b", "r", t)
    t = re.sub(r"\bf\d+\b", "f", t)
    return " ".join(t.split())


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p|-sdata|0|-sdata2|0|-use_lmw_stmw|off")
    ap.add_argument("-n", type=int, default=40)
    ap.add_argument("--verbose", action="store_true")
    a = ap.parse_args()
    module, _, name = a.unit.partition(":")
    retail = M.unit_paths(module, name)["retail"]
    obj = Path("/var/tmp/w_tri_large/tmp/diff") / f"{name}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    flags = [f for f in a.flags.split("|") if f]
    ok, log = M.build(Path(a.source), obj, a.compiler, flags)
    if not ok:
        print("COMPILE FAIL\n" + log[-3000:])
        return 2
    rw = stream(retail)
    cw = stream(obj)
    sm = difflib.SequenceMatcher(a=[key(x) for x in rw], b=[key(x) for x in cw], autojunk=False)
    n = 0
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        n += 1
        if n > a.n:
            print("... (more)")
            break
        print(f"--- {tag} retail[{i1}:{i2}] cand[{j1}:{j2}]")
        for k in range(i1, i2):
            print(f"  R {k:4d}  {rw[k]}")
        for k in range(j1, j2):
            print(f"  C {k:4d}  {cw[k]}")
    print(f"=== retail {len(rw)} words, cand {len(cw)} words, "
          f"{len([1 for t, *_ in sm.get_opcodes() if t != 'equal'])} diff blocks")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
