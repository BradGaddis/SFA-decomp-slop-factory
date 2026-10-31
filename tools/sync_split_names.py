#!/usr/bin/env python3
"""Make split names agree with the symbols they cover.

A split is keyed by the name of the symbol at its start address. Renaming symbols without renaming
the splits leaves the two files describing different unit sets: the linker is told a unit exists
under the new name while nothing defines it, and the split object that does define the code is
never linked. The symptom is a clean build full of `undefined:` for symbols that symbols.txt
clearly defines.

This rewrites each split's name to the symbol at its `.text` start (or its first section start), in
both the main and the module split files.

    python3 tools/sync_split_names.py --check
    python3 tools/sync_split_names.py --apply
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CONF = ROOT / "config" / "GF7E01"
SECTION = re.compile(r"^\s+(\S+)\s+start:0x([0-9A-Fa-f]+)")
NAME_LINE = re.compile(r"^(\S+):\s*$")
SYMBOL = re.compile(r"^(\S+)\s*=\s*\.(\w+):0x([0-9A-Fa-f]+)")


def symbols(path: Path) -> dict[tuple[str, int], str]:
    out: dict[tuple[str, int], str] = {}
    if not path.is_file():
        return out
    for line in path.read_text(errors="replace").splitlines():
        m = SYMBOL.match(line)
        if m:
            out[(m.group(2), int(m.group(3), 16))] = m.group(1)
    return out


def rename_splits(splits: Path, syms: dict[tuple[str, int], str], apply: bool) -> list[tuple[str, str]]:
    if not splits.is_file():
        return []
    lines = splits.read_text().splitlines()
    out, changes = [], []
    current, start = None, None
    for line in lines:
        m = NAME_LINE.match(line)
        if m:
            current, start = m.group(1), None
            continue
        sec = SECTION.match(line)
        if sec and start is None and current:
            # symbols.txt keys the section without its leading dot ("text"), splits.txt with
            # it (".text"); normalise or every lookup silently misses.
            section = sec.group(1).lstrip(".")
            start = int(sec.group(2), 16)
            want = syms.get((section, start))
            if want and want != current:
                changes.append((current, want))
                out[-1] = f"{want}:"
        out.append(line)
    if apply and changes:
        # second pass: the name line precedes its sections, so rewrite by position
        text = "\n".join(lines) + "\n"
        for old, new in changes:
            text = re.sub(rf"(?m)^{re.escape(old)}:$", f"{new}:", text)
        splits.write_text(text)
    return changes


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true")
    args = ap.parse_args(argv)
    total = 0
    for module_dir in [CONF] + [d for d in CONF.iterdir() if d.is_dir()]:
        splits = module_dir / "splits.txt"
        syms = symbols(module_dir / "symbols.txt")
        changes = rename_splits(splits, syms, args.apply)
        if changes:
            total += len(changes)
            print(f"{module_dir.name or 'main'}: {len(changes)} split(s) renamed")
            for old, new in changes[:5]:
                print(f"   {old} -> {new}")
    print(f"{total} split name(s) {'renamed' if args.apply else 'would be renamed'}")
    return 0 if total == 0 or args.apply else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
