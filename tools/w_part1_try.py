#!/usr/bin/env python3
"""Try N source variants for one unit and print the diff count for each.

    python3 tools/w_part1_try.py <module>:<unit> <dir> [--compiler C] [--flags ..] [--show]
"""
from __future__ import annotations

import argparse
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

OUT = Path("/var/tmp/w_part1/obj")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("dir")
    ap.add_argument("--compiler", default="GC/2.6")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--show", action="store_true")
    a = ap.parse_args(argv)
    module, name = a.unit.split(":", 1)
    retail = M.unit_paths(module, name)["retail"]
    flags: list[str] = []
    for piece in a.flags.split(","):
        if not piece:
            continue
        if piece.startswith("-") or not flags:
            flags.append(piece)
        elif flags[-1].startswith("-O") and flags[-1] != "-opt":
            flags[-1] += "," + piece
        else:
            flags.append(piece)
    if module != "main":
        flags = flags + ["-sdata", "0", "-sdata2", "0"]
    best = None
    for src in sorted(Path(a.dir).glob("*.c")):
        obj = OUT / f"{module}__{name}__{src.stem}.o"
        ok, log, used = M.build_like_install(src, obj, a.compiler, flags, retail)
        if not ok:
            print(f"{src.name:40s} BUILD FAILED")
            continue
        res = M.score(module, name, obj)
        pct = res.get("pct", 0.0)
        print(f"{src.name:40s} pct={pct:6.2f} reloc={res.get('reloc_equal')}")
        if best is None or pct > best[0]:
            best = (pct, src, obj)
    if a.show and best:
        print("BEST", best[1].name)
        subprocess.run([sys.executable, str(ROOT / "tools" / "w_part1_score.py"), a.unit,
                        str(best[1]), "--compiler", a.compiler, "--flags=" + a.flags,
                        "--asm"])
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
