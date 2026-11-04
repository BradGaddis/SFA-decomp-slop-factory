#!/usr/bin/env python3
"""Side-by-side instruction streams for a kept candidate object and its retail object.

`w_near90_lab` says *which group* diverges; this prints the whole function so the schedule
around the residual is visible (the residual is usually one instruction moved across a
neighbour, and the fix is in the neighbouring source line, not the residual itself).

    python3 tools/w_near90_sides.py main:fn_80115308 [--obj work/obj/...o]
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
import match as M  # noqa: E402

OBJ = Path("/var/tmp/w_near90/work/obj")


def stream(obj: Path) -> list[str]:
    r = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "-r", "--section=.text", str(obj)])
    out = []
    for line in r.stdout.splitlines():
        p = line.split("\t")
        if len(p) >= 3 and p[0].strip().endswith(":") and p[1].strip():
            try:
                bytes.fromhex(p[1].replace(" ", ""))
            except ValueError:
                continue
            out.append(f"{p[0].strip().split(':')[0]:>6} {p[2].strip()}")
        elif len(p) >= 2 and p[0].strip().endswith(":") and "R_PPC" in p[-1]:
            if out:
                out[-1] += "  [" + p[-1].strip().replace("R_PPC_", "") + "]"
    return out


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("--obj", default="")
    a = ap.parse_args(argv)
    module, _, name = a.unit.partition(":")
    if not name:
        module, name = "main", a.unit
    retail = M.unit_paths(module, name)["retail"]
    if a.obj:
        cand = Path(a.obj)
    else:
        cands = sorted(OBJ.glob(f"{module}__{name}__*.o"))
        if not cands:
            print("no kept object", file=sys.stderr)
            return 1
        cand = cands[-1]
    sa, sr = stream(cand), stream(retail)
    print(f"candidate {cand.name}  ({len(sa)} insns)")
    for i in range(max(len(sa), len(sr))):
        r = sr[i] if i < len(sr) else ""
        c = sa[i] if i < len(sa) else ""
        mark = "  " if r == c else "**"
        print(f"{mark} {r:44s} | {c}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
