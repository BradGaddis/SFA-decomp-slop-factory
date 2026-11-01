#!/usr/bin/env python3
"""Which register does mwcc give one variable? A one-question micro probe.

Register home is not an instruction-selection question, so `interp_micro.py`'s
shape search deliberately ignores it — but a *single* register can be the whole
residual of a 624 byte body, and chasing it through the whole unit mixes in
every other variable's pressure. This tool compiles one small function per
variant and reports, for each, the register the probe variable landed in, next
to the retail instruction it has to reproduce.

    python3 tools/reg_probe.py --dir /var/tmp/w/micro --load "0x14(r1)" \\
        --retail build/GF7E01/m4/obj/fn_8_1D68C.o

The probe is a plain regex over the candidate's own disassembly: the first
`lwz rN, <load>(r1)` after the last call. Two candidates that differ only in a
register are then one line apart in the output instead of one disassembly apart.
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

OUT = ROOT / "build" / "scratch" / "regprobe"


def disasm(obj: Path) -> list[str]:
    out = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text",
                 str(obj)]).stdout
    rows = []
    for line in out.splitlines():
        if ":\t" not in line:
            continue
        rows.append(line.split("\t", 2)[-1].strip())
    return rows


def probe(rows: list[str], pattern: str) -> tuple[int, str]:
    # A trailing \b would never match after ")" — anchor only the left edge.
    rx = re.compile(r"(?<![0-9A-Za-z_])" + re.escape(pattern))
    for i, line in enumerate(rows):
        if rx.search(line):
            m = re.match(r"(\w+)\s+(r\d+)", line)
            return i, (m.group(2) if m else "?")
    return -1, "-"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--dir", required=True)
    ap.add_argument("--load", required=True, help="operand of the probe load, e.g. 0x14(r1)")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flag", action="append", default=[])
    ap.add_argument("--expect", help="register the retail body uses, e.g. r5")
    ap.add_argument("--jobs", type=int, default=8)
    args = ap.parse_args(argv)

    flags = args.flag or ["-O4,p"]
    OUT.mkdir(parents=True, exist_ok=True)
    srcs = sorted(Path(args.dir).glob("*.cp")) + sorted(Path(args.dir).glob("*.c"))
    rows_out = []
    for src in srcs:
        obj = OUT / f"{src.stem}.o"
        ok, log = M.build(src, obj, args.compiler, flags)
        if not ok:
            rows_out.append((src.stem, "FAIL", (log.strip().splitlines() or [""])[-1][:60]))
            continue
        idx, reg = probe(disasm(obj), args.load)
        rows_out.append((src.stem, reg, f"idx={idx}"))
    hit = [r for r in rows_out if args.expect and r[1] == args.expect]
    for name, reg, note in sorted(rows_out, key=lambda r: (r[1] != args.expect, r[0])):
        mark = " <<<" if args.expect and reg == args.expect else ""
        print(f"{name:28s} {reg:4s} {note}{mark}")
    if args.expect:
        print(f"-- {len(hit)}/{len(rows_out)} land in {args.expect}")
    return 0 if hit else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
