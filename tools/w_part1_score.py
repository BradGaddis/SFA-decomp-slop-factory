#!/usr/bin/env python3
"""One-shot compile + word-level diff for a w_part1 candidate.

    python3 tools/w_part1_score.py <module>:<unit> <src.c> [--compiler GC/2.6]
                                  [--flags=-O4,p] [--asm]

Prints a single line with pct / differing words / size, and with --asm the
retail and candidate disassembly side by side.  Nothing is written outside
/var/tmp/w_part1.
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


def dis(obj: Path) -> list[str]:
    out = subprocess.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text",
                          str(obj)], capture_output=True, text=True).stdout
    rows = []
    for line in out.splitlines():
        parts = line.split("\t")
        if len(parts) < 3:
            continue
        head = parts[0].strip().rstrip(":")
        if not head or any(ch not in "0123456789abcdef" for ch in head):
            continue
        rows.append(" ".join(parts[2].split()))
    return rows


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default="GC/2.6")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--asm", action="store_true")
    ap.add_argument("--tryall", action="store_true",
                    help="sweep the compiler list and report the best recipe")
    a = ap.parse_args(argv)

    module, name = a.unit.split(":", 1)
    retail = M.unit_paths(module, name)["retail"]
    src = Path(a.source)
    obj = OUT / f"{module}__{name}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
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
    ok, log, used = M.build_like_install(src, obj, a.compiler, flags, retail)
    if not ok:
        print(f"BUILD FAILED {log[-1200:]}")
        return 2
    if a.tryall:
        best = None
        for comp in ["GC/1.0", "GC/1.1", "GC/1.2.5n", "GC/1.3", "GC/1.3.2",
                     "GC/2.0", "GC/2.5", "GC/2.6", "GC/2.7"]:
            for fl in ["-O4,p", "-O3,p", "-O4,s"]:
                obj = OUT / f"{module}__{name}.o"
                ff = [f if not f.startswith("-O") else fl for f in [fl]]
                if module != "main":
                    ff = ff + ["-sdata", "0", "-sdata2", "0"]
                ok, log, used = M.build_like_install(src, obj, comp, ff, retail)
                if not ok:
                    continue
                res = M.score(module, name, obj)
                pct = res.get("pct", 0.0)
                if best is None or pct > best[0]:
                    best = (pct, comp, fl, res.get("reloc_equal"))
                    if pct == 100.0:
                        break
        if best:
            print(f"{a.unit} BEST pct={best[0]:.2f} compiler={best[1]} flags={best[2]} "
                  f"reloc={best[3]}")
            return 0 if best[0] == 100.0 else 1
        print("no build")
        return 3
    res = M.score(module, name, obj)
    print(f"{a.unit} pct={res['pct']:.2f} diff={res.get('diff_words')}/{res.get('words')} "
          f"size={res.get('size_delta')} reloc={res.get('reloc_equal')}")
    if a.asm:
        r, c = dis(retail), dis(obj)
        for i in range(max(len(r), len(c))):
            rw = r[i] if i < len(r) else "-"
            cw = c[i] if i < len(c) else "-"
            mark = "  " if rw == cw else "!!"
            print(f"{i*4:04X} {mark} R {rw:34s} C {cw}")
    return 0 if res.get("pct") == 100.0 else 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
