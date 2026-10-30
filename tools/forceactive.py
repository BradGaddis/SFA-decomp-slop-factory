#!/usr/bin/env python3
"""Keep a module's FORCEACTIVE list complete so nothing is silently dropped.

dtk builds each REL's ldscript with a FORCEACTIVE list derived from the symbols the
rest of the image references. mwldeppc then discards any input section that is built
from source, is not referenced inside its own module, and is not in that list. The
module silently shrinks: mbg0 came out 0x98D0 against retail's 0x99A8, and the missing
0xD8 was twenty reconstructed units that nothing in mbg0 happened to call.

This appends every global text symbol that a module's own objects define to that
module's FORCEACTIVE list, which is what the original link did implicitly by keeping
all of the object file.

    python3 tools/forceactive.py --check     # report what would be added
    python3 tools/forceactive.py --apply
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
NM = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"
VERSION = "GF7E01"


def object_symbols(path: Path) -> list[str]:
    if not path.is_file():
        return []
    try:
        out = subprocess.run([str(NM), "--defined-only", str(path)],
                             capture_output=True, text=True).stdout
    except OSError:
        return []
    names = []
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 3 and parts[1] in ("T", "t", "W", "w"):
            names.append(parts[2])
    return names


def fix_module(module: dict, apply: bool) -> tuple[int, int]:
    lcf = ROOT / module["ldscript"]
    if not lcf.is_file():
        return 0, 0
    text = lcf.read_text()
    m = re.search(r"FORCEACTIVE\s*\{(.*?)\}", text, re.S)
    if not m:
        return 0, 0
    listed = set(m.group(1).split())
    wanted: list[str] = []
    seen = set()
    for unit in module["units"]:
        obj = unit.get("object")
        if not obj:
            continue
        for name in object_symbols(ROOT / obj):
            if name in listed or name in seen:
                continue
            seen.add(name)
            wanted.append(name)
    if apply and wanted:
        block = m.group(1).rstrip("\n")
        addition = "".join(f"\n    {n}" for n in wanted)
        lcf.write_text(text[:m.start(1)] + block + addition + "\n" + text[m.end(1):])
    return len(wanted), len(listed)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--check", action="store_true")
    args = ap.parse_args(argv)
    cfg_path = ROOT / "build" / VERSION / "config.json"
    if not cfg_path.is_file():
        return 0
    cfg = json.loads(cfg_path.read_text())
    total = 0
    for module in [cfg, *cfg["modules"]]:
        if not module.get("ldscript"):
            continue
        added, listed = fix_module(module, args.apply)
        if added:
            total += added
            if not args.check:
                print(f"{module['name']:6s} +{added} FORCEACTIVE symbols")
    if args.check:
        print(f"{total} symbol(s) missing from FORCEACTIVE lists")
    elif total:
        print(f"forceactive: {total} symbol(s) added")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
