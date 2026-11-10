#!/usr/bin/env python3
"""Compile a probe file with every GC compiler and print each function's switch tree.

`cc_show.py` answers "what did THIS body compile to for THIS unit".  A codegen *rule*
question (which source shape makes mwcc pivot a 4-slot switch on 1 instead of 2) needs
the same question asked of many compilers at once, and it does not need retail at all.
This tool compiles one file per compiler with tools/match.build and prints the first
`--words` instructions of every function whose name matches `--match`.

    python3 tools/cc_probe.py scratch/work/w_lane136/sw_probe.c \
        --words 8 --match '^f(01|02|07)$'
"""
from __future__ import annotations

import argparse
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
from buildflags import normalize  # noqa: E402

ALL_GC = ["1.0", "1.1", "1.1p1", "1.2.5", "1.2.5n", "1.3", "1.3.2", "1.3.2r",
          "2.0", "2.0p1", "2.5", "2.6", "2.7", "3.0a3", "3.0a5"]


def func_windows(obj: Path) -> list[tuple[str, int, int]]:
    """[(name, start, end)] for every function symbol in .text, in address order."""
    out = subprocess.run([str(M.BIN / "powerpc-eabi-nm"), "-S", "--defined-only",
                          str(obj)], capture_output=True, text=True).stdout
    rows = []
    for line in out.splitlines():
        p = line.split()
        if len(p) == 4 and p[2] in ("T", "t"):
            size = int(p[1], 16)
            if size:
                rows.append((p[3], int(p[0], 16), size))
    return sorted(rows, key=lambda r: r[1])


def disasm(obj: Path) -> list[str]:
    out = subprocess.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "-j", ".text",
                          "-EB", "--adjust-vma=0", str(obj)],
                         capture_output=True, text=True).stdout
    return [ln.rstrip() for ln in out.splitlines()
            if re.match(r"^\s+[0-9a-f]+:", ln)]



def _join_dash_flags(argv: list[str], names=("--flags",)) -> list[str]:
    """Rewrite `--flags -O4,p` to `--flags=-O4,p` before argparse sees it.

    argparse reads a leading `-` as the next OPTION, so
    `asm_side.py <unit> body.c --flags -O4,p` died with "argument --flags: expected one
    argument" while every JSON-argument tool accepts the same text (lane163 #461). The value
    is unambiguous: the token after `--flags` belongs to it whatever it starts with.
    """
    out: list[str] = []
    i = 0
    while i < len(argv):
        tok = argv[i]
        if tok in names and i + 1 < len(argv):
            out.append(f"{tok}={argv[i + 1]}")
            i += 2
            continue
        out.append(tok)
        i += 1
    return out

def main(argv=None) -> int:
    argv = _join_dash_flags(list(sys.argv[1:] if argv is None else argv))
    ap = argparse.ArgumentParser()
    ap.add_argument("src", type=Path)
    ap.add_argument("--compilers", nargs="*", default=ALL_GC)
    ap.add_argument("--flags", action="append", default=None)
    ap.add_argument("--words", type=int, default=8,
                    help="instructions printed per function (default 8)")
    ap.add_argument("--match", default=".", help="regex on the function name")
    args = ap.parse_args(argv)

    flags = normalize(args.flags) or ["-O4,p"]
    want = re.compile(args.match)
    tmpdir = Path(tempfile.mkdtemp(prefix="ccprobe-", dir=ROOT / "scratch" / "tmp"))

    for ver in args.compilers:
        compiler = ver if "/" in ver else f"GC/{ver}"
        obj = tmpdir / (ver.replace("/", "_") + ".o")
        ok, log = M.build(args.src, obj, compiler, flags)
        print(f"=== {compiler}  flags={' '.join(flags)}")
        if not ok:
            head = "\n".join(log.splitlines()[:6])
            print(f"  FAILED: {head}")
            continue
        stream = disasm(obj)
        for name, start, size in func_windows(obj):
            if not want.search(name):
                continue
            print(f"  -- {name}")
            shown = 0
            for line in stream:
                head = line.strip().split("\t")[0].strip().rstrip(":")
                try:
                    off = int(head, 16)
                except ValueError:
                    continue
                if not (start <= off < start + size):
                    continue
                if shown >= args.words:
                    break
                parts = line.split("\t")
                text = parts[2].strip() if len(parts) > 2 else "?"
                print(f"     {text}")
                shown += 1
    for p in tmpdir.glob("*"):
        p.unlink()
    tmpdir.rmdir()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
