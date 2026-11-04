#!/usr/bin/env python3
"""Decode an idiom by compiling it in isolation and dumping the machine code.

An instruction run in retail asm is usually a C expression with a known codegen shape
(`v % 4` is slwi/srwi/subf/rotlwi/add; `v % 3` is mulhw/mulli/subf). Guessing wastes a
compile per guess on the real unit; this answers it in one shot.

    python3 tools/w_m8b_micro.py 's32 f(s32 v){return v % 4;}' --compiler GC/1.3
    python3 tools/w_m8b_micro.py --file body.c
"""
from __future__ import annotations

import argparse
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

CFLAGS = ["-nodefaults", "-proc", "gekko", "-align", "powerpc", "-enum", "int",
          "-fp", "hardware", "-Cpp_exceptions", "off", "-O4,p", "-inline", "auto",
          "-pragma", "cats off", "-pragma", "warn_notinlined off", "-maxerrors", "1",
          "-nosyspath", "-RTTI", "off", "-fp_contract", "on", "-str", "reuse",
          "-multibyte", "-use_lmw_stmw", "on", "-DNDEBUG=1",
          "-i", str(ROOT / "include"), "-i", str(ROOT / "include" / "libc"),
          "-i", str(ROOT / "src"), "-lang=c"]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("code", nargs="?")
    ap.add_argument("--file")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="")
    args = ap.parse_args(argv)
    code = Path(args.file).read_text() if args.file else args.code
    if not code:
        ap.error("need a code snippet or --file")
    if "#include" not in code:
        code = '#include "types.h"\n' + code
    tmp = Path(tempfile.mkdtemp(prefix="micro-", dir="/var/tmp/w_m8b/tmp"))
    src = tmp / "m.c"
    obj = tmp / "m.o"
    src.write_text(code)
    exe = ROOT / "build" / "tools" / "compilers" / args.compiler / "mwcceppc.exe"
    import re as _re
    extra: list[str] = []
    for chunk in _re.split(r",(?=-)", args.flags):
        for token in chunk.split():
            if "," in token and not _re.fullmatch(r"-O\d+,[a-z]", token):
                extra.extend(p for p in token.split(",") if p)
            else:
                extra.append(token)
    cmd = [str(ROOT / "build" / "tools" / "bin" / "wibo"), str(exe), *CFLAGS,
           *extra, "-c", "-o", str(obj), str(src)]
    proc = subprocess.run(cmd, capture_output=True, text=True, check=False)
    if proc.returncode != 0:
        print((proc.stdout + proc.stderr)[-1500:])
        return 1
    out = subprocess.run([str(ROOT / "build" / "tools" / "binutils" /
                              "powerpc-eabi-objdump"), "-d", "--section=.text",
                          str(obj)], capture_output=True, text=True).stdout
    for ln in out.splitlines():
        if ":\t" in ln:
            parts = ln.strip().split("\t")
            if len(parts) >= 3:
                print(f"{parts[1].strip():26s} {parts[2].strip()}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
