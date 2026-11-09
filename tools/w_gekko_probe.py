#!/usr/bin/env python3
"""Compile one candidate source and print its disassembly, for fast iteration.

    python3 tools/w_gekko_probe.py /var/tmp/w_gekko/var/x.c [--compiler GC/1.3] [--flags -O4,p]
"""
from __future__ import annotations

import argparse
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
WIBO = ROOT / "build" / "tools" / "bin" / "wibo"
COMPILERS = ROOT / "build" / "tools" / "compilers"
OBJDUMP = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objdump"

BASE = [
    "-nodefaults", "-proc", "gekko", "-align", "powerpc", "-enum", "int",
    "-fp", "hardware", "-Cpp_exceptions", "off", "-inline", "auto",
    "-pragma", "cats off", "-pragma", "warn_notinlined off", "-maxerrors", "1",
    "-nosyspath", "-RTTI", "off", "-fp_contract", "on", "-str", "reuse",
    "-multibyte", "-use_lmw_stmw", "on", "-DNDEBUG=1",
]
INCS = [ROOT / "include", ROOT / "include" / "libc", ROOT / "src",
        ROOT / "src" / "sdk", ROOT / "src" / "sdk" / "gx",
        ROOT / "build" / "GF7E01" / "include"]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("source")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p")
    from argvutil import parse  # dash values: --flags -O4,p
    a = parse(ap, argv)
    src = Path(a.source)
    out = src.with_suffix(".o")
    cmd = [str(WIBO), str(COMPILERS / a.compiler / "mwcceppc.exe"), *BASE,
           a.flags]
    for d in INCS:
        cmd += ["-i", str(d)]
    cmd += ["-c", str(src), "-o", str(out)]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.stdout.strip():
        print(r.stdout)
    if r.returncode != 0 or not out.is_file():
        print(r.stderr)
        return 1
    d = subprocess.run([str(OBJDUMP), "-dr", str(out)], capture_output=True,
                       text=True).stdout
    for line in d.splitlines():
        s = line.strip()
        if not s or s.startswith("Disassembly") or s == f"{out}:" \
                or "file format" in s:
            continue
        print(line.rstrip())
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
