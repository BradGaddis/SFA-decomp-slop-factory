#!/usr/bin/env python3
"""Make `-Cpp_exceptions on` a rule of the split, not a habit of the installer.

WHY THIS EXISTS

  A retail split object owns `extab`/`extabindex` exactly when the original translation
  unit was compiled with C++ exceptions enabled. Both sections are allocated and precede
  `.text` in the link, so a source-built replacement that does not carry them shortens the
  image by 8 B + 12 B: `.text` stays aligned (the ldscript pads to 0x20), so no function
  moves, but every later extab/extabindex entry slides down and the 23-file hash gate
  fails on a unit whose `.text` is byte-exact. Measured on main:auto_fn_800FE404_text
  (156 B of identical .text): 540 exception-table symbols moved by -8 and -12 and
  1,688 bytes of main.dol differed, with the file length unchanged.

  tools/install_units.py discovers the flag at *verify* time, after stage() has already
  written unit_flags.json, so the discovered value never reaches configure.py. The unit
  verifies at 100 % and the build then compiles it without the flag. This tool closes the
  gap at the split instead of at the installer: every unit whose retail object owns
  extab/extabindex gets the flag in config/<version>/unit_flags.json, merged into whatever
  recipe the unit already has (a unit's `-opt`/`-sdata` choices are preserved).

    python3 tools/w_autolink_flags.py --check   # report, write nothing (exit 1 if a source unit is missing it)
    python3 tools/w_autolink_flags.py --apply   # merge the flag into unit_flags.json

  A unit with no source is linked from its retail object, so adding the flag cannot change
  the current image - the tool asserts that: any unit that already has a source but lacks
  the flag is a live hash-gate failure and is reported as an error instead of silently
  merged.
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
BUILD = ROOT / "build" / VERSION
CONF = ROOT / "config" / VERSION
READELF = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-readelf"
EXC = ["-Cpp_exceptions", "on"]


def has_extab(obj: Path) -> bool:
    if not obj.is_file():
        return False
    out = subprocess.run([str(READELF), "-SW", str(obj)],
                         capture_output=True, text=True).stdout
    return bool(re.search(r"^\s*\[\s*\d+\]\s+extab\s", out, re.M))


def units() -> list[tuple[str, dict]]:
    cfg = json.loads((BUILD / "config.json").read_text())
    out = [(cfg["name"], u) for u in cfg["units"]]
    for module in cfg.get("modules", []):
        out += [(module["name"], u) for u in module["units"]]
    return out


def flag_key(module: str, name: str) -> str:
    return name if module in ("", "main") else f"{module}:{name}"


def has_source(module: str, name: str) -> bool:
    base = ROOT / "src" / VERSION / ("" if module in ("", "main") else module)
    return any((base / f"{name}{ext}").is_file() for ext in (".c", ".cp"))


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--plan", type=Path, help="write the full addition plan as JSON here")
    args = ap.parse_args(argv)
    if not args.apply and not args.check:
        args.check = True

    path = CONF / "unit_flags.json"
    flags: dict[str, list[str]] = json.loads(path.read_text()) if path.is_file() else {}
    plan: dict[str, list[str]] = {}
    unsafe: list[str] = []
    total_bytes = 0
    for module, unit in units():
        name = unit.get("name")
        obj = unit.get("object")
        if not name or not obj or not has_extab(ROOT / obj):
            continue
        key = flag_key(module, name)
        recipe = flags.get(key) or []
        if "-Cpp_exceptions" in recipe:
            i = recipe.index("-Cpp_exceptions")
            if i + 1 < len(recipe) and recipe[i + 1] == "on":
                continue
            # A unit that explicitly says `off` while retail owns the tables is the same
            # configuration error as no flag at all.
        if has_source(module, name):
            unsafe.append(key)
            continue
        plan[key] = recipe + [f for f in EXC if f not in recipe]
        total_bytes += unit.get("code_size") or 0

    if args.plan:
        args.plan.parent.mkdir(parents=True, exist_ok=True)
        args.plan.write_text(json.dumps(plan, indent=1, sort_keys=True) + "\n")

    print(f"{len(plan)} unit(s) own extab/extabindex without `-Cpp_exceptions on` "
          f"({total_bytes} B of text)")
    if unsafe:
        print(f"  {len(unsafe)} already have a source, which means the hash gate is red "
              f"for them: {', '.join(sorted(unsafe)[:8])}")
    if args.check:
        for key in sorted(plan)[:10]:
            print(f"  {key}: {plan[key]}")
        if len(plan) > 10:
            print(f"  ... and {len(plan) - 10} more")
        return 1 if unsafe else 0

    for key, recipe in plan.items():
        flags[key] = recipe
    path.write_text(json.dumps(flags, indent=1, sort_keys=True) + "\n")
    print(f"unit_flags.json updated ({len(flags)} recipes)")
    return 1 if unsafe else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
