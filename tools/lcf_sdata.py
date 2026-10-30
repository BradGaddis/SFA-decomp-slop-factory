#!/usr/bin/env python3
"""Make every REL linker script declare the small-data output sections.

dtk generates each module's ldscript from the sections the retail REL actually has, and
most game modules have no `.sdata`/`.sbss`/`.sdata2`/`.sbss2`. But the REL link is run with
`-sdata 0 -sdata2 0` (dtk-template's REL flags), and with those flags mwldeppc requires the
linker command file to declare those sections even when nothing goes into them:

    ### mwldeppc.exe Linker Error:
    #   Small data sections must have their own output sections specified in the
    #   linker command file.

A zero-length output section satisfies it and changes no bytes. This appends the four
sections to each module's ldscript when they are missing, keeping existing ordering.

    python3 tools/lcf_sdata.py --check
    python3 tools/lcf_sdata.py --apply
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
VERSION = "GF7E01"

SECTIONS = [(".sdata", 0x4), (".sbss", 0x8), (".sdata2", 0x8), (".sbss2", 0x4)]


def patch(path: Path, apply: bool) -> bool:
    text = path.read_text()
    missing = [(n, a) for n, a in SECTIONS if f"{n} " not in text and f"{n}:" not in text]
    if not missing:
        return False
    if not apply:
        return True
    # insert before .bss when present (small data belongs with data), else before the
    # GROUP's closing brace
    lines = text.split("\n")
    insert_at = None
    for i, line in enumerate(lines):
        if re.match(r"\s+\.bss\b", line):
            insert_at = i
            break
    if insert_at is None:
        for i, line in enumerate(lines):
            if line.strip() in ("}", "};") and any("GROUP" in l for l in lines[:i]):
                insert_at = i
                break
    if insert_at is None:
        insert_at = 1
    pad = re.match(r"(\s*)", lines[insert_at]).group(1) if lines else "        "
    new = [f"{pad}{name} ALIGN(0x{align:X}):{{}}" for name, align in missing]
    lines[insert_at:insert_at] = new
    path.write_text("\n".join(lines))
    return True


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--check", action="store_true")
    args = ap.parse_args(argv)
    cfg = ROOT / "build" / VERSION / "config.json"
    if not cfg.is_file():
        return 0
    data = json.loads(cfg.read_text())
    touched = 0
    for module in [data, *data["modules"]]:
        lcf = module.get("ldscript")
        if not lcf:
            continue
        path = ROOT / lcf
        if path.is_file() and patch(path, args.apply):
            touched += 1
    if args.check:
        print(f"{touched} linker script(s) missing small-data sections")
    elif touched:
        print(f"lcf_sdata: patched {touched} linker script(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
