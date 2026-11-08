#!/usr/bin/env python3
"""Fix C++ linkage on a manifest of `.cp` sources before it is gated.

A retail object's relocations name symbols the way the original C compiler emitted them:
`fn_8_39790`, not `fn_8_39790__FPvPvPv`. When a reconstructed body is a `.cp` file, every
`extern` declaration without an explicit `extern "C"` is compiled with C++ linkage, the
relocation record names the mangled symbol, and the scorer reports

    pct 100.00  reloc_equal False

— text byte-identical, relocation list rejected. That looks like a body problem and is
not: it is a linkage problem, and it costs whole units. Adding `extern "C"` to each
declaration makes the relocation names match and the unit scores 100/100.

    python3 tools/fix_cpp_linkage.py scratch/work/w_m4tu/manifest.json --gate

`--gate` also re-measures every row and writes `<manifest>.verified.json`, so the manifest
it leaves behind is the one that may be installed.
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
EXTERN = re.compile(r'(?m)^extern\s+(?!")')


def patch(text: str) -> tuple[str, int]:
    n = len(EXTERN.findall(text))
    return EXTERN.sub('extern "C" ', text), n


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("manifest")
    ap.add_argument("--gate", action="store_true")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv)
    rows = json.loads(Path(a.manifest).read_text())
    changed = 0
    for r in rows:
        src = Path(r["src"])
        if not src.is_absolute():
            src = ROOT / src
        if src.suffix not in (".cp", ".cpp", ".cc") or not src.is_file():
            continue
        text = src.read_text(errors="replace")
        fixed, n = patch(text)
        if n:
            changed += n
            print(f"fix_cpp_linkage: {src.name}: {n} extern(s) -> extern \"C\"")
            if not a.dry_run:
                src.write_text(fixed)
    print(f"fix_cpp_linkage: {changed} declarations fixed")
    if a.gate and not a.dry_run:
        out = Path(a.manifest).with_suffix(".verified.json")
        rc = subprocess.run([sys.executable, str(ROOT / "tools" / "manifest_gate.py"),
                             a.manifest, "--out", str(out)]).returncode
        return rc
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
