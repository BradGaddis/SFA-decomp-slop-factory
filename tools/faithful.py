#!/usr/bin/env python3
"""Enforce the source-fidelity rule: asm blocks only where the original was asm.

A decompilation reconstructs source. Transcribing a retail `.fn` block into an
`asm void f(void){ nofralloc ... }` wrapper reproduces the bytes but is not a
reconstruction, so it is only legitimate for functions whose shipped source
really was assembly (MetroTRK entry stubs, paired-single DSP kernels, the
stack-switch idiom, C++ adjustor thunks, and the hand-written SDK asm helpers).

The allow-list lives in config/GF7E01/asm_allowed.json:
    { "UnitName": ["fn_name", ...], "AnotherUnit": ["*"] }

    python3 tools/faithful.py            # report every asm block and whether it is allowed
    python3 tools/faithful.py --strict   # non-zero exit when a violation exists
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "src" / "GF7E01"
ALLOWED = ROOT / "config" / "GF7E01" / "asm_allowed.json"
ASM_DEF = re.compile(r"^\s*(?:static\s+)?asm\s+void\s+(\w+)\s*\(", re.M)


def allow_list() -> dict[str, list[str]]:
    if not ALLOWED.is_file():
        return {}
    data = json.loads(ALLOWED.read_text())
    return {k: list(v) for k, v in data.items()}


def scan() -> list[tuple[str, str, int]]:
    out: list[tuple[str, str, int]] = []
    for path in sorted(list(SRC.glob("*.c")) + list(SRC.glob("*.cp"))):
        text = path.read_text(errors="replace")
        for m in ASM_DEF.finditer(text):
            line = text.count("\n", 0, m.start()) + 1
            out.append((path.stem, m.group(1), line))
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--strict", action="store_true")
    args = ap.parse_args(argv)
    allowed = allow_list()
    blocks = scan()
    violations = []
    for unit, func, line in blocks:
        names = allowed.get(unit, [])
        if "*" in names or func in names:
            continue
        violations.append((unit, func, line))
    print(f"{len(blocks)} asm block(s) in {len({u for u, _, _ in blocks})} unit(s); "
          f"{len(violations)} not allow-listed")
    for unit, func, line in violations:
        print(f"  VIOLATION {unit}.c:{line} {func}")
    return 1 if (violations and args.strict) else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
