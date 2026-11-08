#!/usr/bin/env python3
"""Lift a unit with the data objects m2c needs, named explicitly.

`match.lift` appends the blocks it finds under a `jumptable_*` name, because dtk names a
switch table that way.  Some units instead load a *data* table with `lis`/`ori` and index
it themselves; m2c then reports

    (m2c inferred the table name X from an earlier low-half relocation; if the CTR is
     loaded from a computed address, no such table exists and this unit is a dispatcher)

and produces no body at all, so the unit can never be scored.  The table is real, it is just
not a branch table: mbg0:fn_19_1DEC indexes lbl_19_data_A274, a 0x104C-byte array of
`{text pointer, config word}` pairs.  Appending that object's own asm block is the whole fix.

    python3 tools/lift_with_data.py --module mbg0 --unit fn_19_1DEC \\
        --data lbl_19_data_A274 -o scratch/work/w_mbg2/liftfix/fn_19_1DEC.c
"""
from __future__ import annotations

import argparse
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402


def data_block(module: str, name: str) -> str | None:
    lines = M._load_data_asm(module).splitlines()
    for i, line in enumerate(lines):
        if line.startswith(f".obj {name}"):
            out = [f"{name}:"]
            for l in lines[i + 1:]:
                if l.startswith(".endobj"):
                    break
                out.append(l)
            return "\n".join(out)
    return None


def run_m2c(asm_path: Path, extra: list[str]) -> str:
    ctx = ROOT / "build" / "GF7E01" / "ctx.h"
    cmd = [sys.executable, "-m", "m2c", "-t", "ppc-mwcc", "--valid-syntax", *extra]
    # Same default as match.lift: an invented switch on a function retail
    # dispatches without the CTR is never the shipped statement.
    asm = asm_path.read_text(errors="replace")
    if not re.search(r"\b(?:bctr|bcctr|mtctr)\b", asm):
        cmd.append("--no-switches")
    if ctx.is_file():
        cmd += ["--context", str(ctx)]
    cmd.append(str(asm_path))
    proc = subprocess.run(cmd, cwd=str(ROOT), capture_output=True, text=True,
                          env={**os.environ, "PYTHONPATH": str(ROOT / "tools")})
    return proc.stdout


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", required=True)
    ap.add_argument("--unit", required=True)
    ap.add_argument("--data", action="append", default=[])
    ap.add_argument("-o", "--out", required=True)
    args = ap.parse_args(argv)

    paths = M.unit_paths(args.module, args.unit)
    raw = paths["asm"].read_text(errors="replace")
    asm_text = M.normalize_dtk_sym_labels(raw)
    asm_text = M.augment_with_jump_tables(asm_text, args.module)

    blocks = []
    for name in args.data:
        b = data_block(args.module, name)
        if b is None:
            print(f"missing data object {name}", file=sys.stderr)
            return 2
        blocks.append(b)
    if blocks:
        asm_text += "\n.section .data\n" + "\n".join(blocks) + "\n"

    tmp = ROOT / "build" / "scratch" / f"{args.module}__{args.unit}.withdata.s"
    tmp.parent.mkdir(parents=True, exist_ok=True)
    tmp.write_text(asm_text)

    text = run_m2c(tmp, [])
    if not text.strip() or "Decompilation failure" in text:
        alt = run_m2c(tmp, ["--gotos-only"])
        if alt.strip() and "Decompilation failure" not in alt:
            text = alt
    if not text.strip() or "Decompilation failure" in text:
        print(text[:2000], file=sys.stderr)
        print("lift failed", file=sys.stderr)
        return 1
    text = M.sanitize_source(text, args.module)
    Path(args.out).write_text(text)
    print(f"wrote {args.out} ({len(text.splitlines())} lines)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
