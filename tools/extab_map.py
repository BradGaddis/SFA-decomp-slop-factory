#!/usr/bin/env python3
"""Derive extab/extabindex symbol mappings for units whose text already matches.

MWCC emits the two exception-table symbols a unit owns as local `@N` labels, while retail
names them by address (`@etb_80005660`, `@eti_8000C9F4`). The bytes are identical; only the
relocation target names differ, which is enough to fail relocation equality. configure.py
already applies `config/<ver>/extab_rename.json` to every unit listed there, so the fix is
to derive the mapping positionally: the k-th local symbol in the extab section becomes the
k-th retail symbol in that section, and likewise for extabindex.

    python3 tools/extab_map.py --check
    python3 tools/extab_map.py --apply
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
VERSION = "GF7E01"
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

CONF = ROOT / "config" / VERSION
RENAMES = CONF / "extab_rename.json"
LOCAL_RE = re.compile(r"^@\d+$")


def built_object(module: str, unit: str) -> Path:
    if module == "main":
        return ROOT / "build" / VERSION / "src" / f"{unit}.o"
    return ROOT / "build" / VERSION / module / "src" / f"{unit}.o"


def object_symbols(path: Path) -> dict[tuple[str, int, int], str]:
    """(section, offset, size) -> name for every defined symbol in an object."""
    out = subprocess.run([str(ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-readelf"),
                          "-s", str(path)], capture_output=True, text=True).stdout
    sections: dict[int, str] = {}
    heads = subprocess.run([str(ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-readelf"),
                            "-S", str(path)], capture_output=True, text=True).stdout
    for line in heads.splitlines():
        m = re.match(r"^\s*\[\s*(\d+)\]\s+(\S+)", line)
        if m:
            sections[int(m.group(1))] = m.group(2)
    table: dict[tuple[str, int, int], str] = {}
    for line in out.splitlines():
        t = line.split()
        if len(t) < 8:
            continue
        try:
            value, size, ndx = int(t[1], 16), int(t[2], 0), t[6]
        except ValueError:
            continue
        if not ndx.isdigit():
            continue
        section = sections.get(int(ndx))
        if section:
            table[(section, value, size)] = t[7]
    return table


def derive(module: str, unit: str) -> list[str] | None:
    obj = built_object(module, unit)
    if not obj.is_file():
        return None
    retail = M.unit_paths(module, unit)["retail"]
    if not retail.is_file():
        return None
    tr = M.relocations(retail)
    cr = M.relocations(obj)
    pairs: list[str] = []
    for section in ("extab", "extabindex"):
        # relocation lines are '<off> <type> <sym>[+<addend>]'
        a = [line.split()[-1].split('+')[0] for line in tr.get(section, [])]
        b = [line.split()[-1].split('+')[0] for line in cr.get(section, [])]
        if len(a) != len(b):
            return None
        for want, have in zip(a, b):
            if want == have:
                continue
            if LOCAL_RE.match(have) and want.startswith("@et"):
                pairs.append(f"{have}={want}")
            else:
                return None
    # A private constant pool or switch table that retail keeps as a named object in the
    # same section: the bytes are identical, only the symbol name differs.
    if not pairs:
        cs = object_symbols(obj)
        rs = object_symbols(retail)
        for key, have in cs.items():
            if not LOCAL_RE.match(have):
                continue
            want = rs.get(key)
            if want and want != have and not want.startswith("@"):
                pairs.append(f"{have}={want}")
    return pairs or None


def candidates() -> list[tuple[str, str]]:
    out: list[tuple[str, str]] = []
    root = ROOT / "src" / VERSION
    for f in list(root.glob("*.c")) + list(root.glob("*.cp")):
        out.append(("main", f.stem))
    for d in root.iterdir():
        if not d.is_dir():
            continue
        for f in list(d.glob("*.c")) + list(d.glob("*.cp")):
            out.append((d.name, f.stem))
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--check", action="store_true")
    args = ap.parse_args(argv)
    existing = json.loads(RENAMES.read_text()) if RENAMES.is_file() else {}
    found: dict[str, list[str]] = {}
    for module, unit in candidates():
        key = unit if module == "main" else f"{module}:{unit}"
        if key in existing:
            continue
        pairs = derive(module, unit)
        if pairs:
            found[key] = pairs
    if args.apply and found:
        existing.update(found)
        RENAMES.write_text(json.dumps(existing, indent=1, sort_keys=True) + "\n")
    verb = "wrote" if args.apply else "would write"
    print(f"{verb} {len(found)} extab mapping(s)")
    for key in list(found)[:6]:
        print(f"  {key}: {' '.join(found[key])}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
