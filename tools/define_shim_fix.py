#!/usr/bin/env python3
"""Prepend a `#define <defined symbol> <unit>` shim where a source defines the wrong name.

SDK-derived sources keep their library name for the definition (PSMTXMultVec) while the split
unit is named after its retail symbol (fn_8013B10C). install_units adds the shim when it
installs such a unit, but sources that entered the tree by another route still define the
library name and the link fails with `undefined: fn_8013B10C`. This repairs them in place.

    python3 tools/define_shim_fix.py --check
    python3 tools/define_shim_fix.py --apply
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
VERSION = "GF7E01"
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

NM = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"
CONF = ROOT / "config" / VERSION


def defined(path: Path, compiler: str, flags: list[str]) -> list[str]:
    obj = ROOT / "build" / "scratch" / "shimcheck" / (path.stem + ".o")
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, _ = M.build(path, obj, compiler, flags)
    if not ok:
        return []
    out = subprocess.run([str(NM), "--defined-only", str(obj)],
                         capture_output=True, text=True).stdout
    return [line.split()[2] for line in out.splitlines()
            if len(line.split()) >= 3 and line.split()[1] in ("T", "W")]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--check", action="store_true")
    args = ap.parse_args(argv)
    flags_map = json.loads((CONF / "unit_flags.json").read_text())
    mw_map = json.loads((CONF / "unit_mw.json").read_text())
    fixed = 0
    for path in sorted((ROOT / "src" / VERSION).rglob("*.c")) + \
            sorted((ROOT / "src" / VERSION).rglob("*.cp")):
        parent = path.parent.name
        module = "main" if parent == VERSION else parent
        key = path.stem if module == "main" else f"{module}:{path.stem}"
        flags = flags_map.get(key) or []
        if "-nodefaults" in flags:
            keep: list[str] = []
            i = 0
            while i < len(flags):
                if flags[i] == "-i" and i + 1 < len(flags):
                    keep += [flags[i], flags[i + 1]]
                    i += 2
                    continue
                if flags[i].startswith("-D") or flags[i].startswith("-O"):
                    keep.append(flags[i])
                i += 1
            flags = keep
        compiler = mw_map.get(key) or ("GC/1.3" if module != "main" else "GC/1.3")
        text = path.read_text()
        if text.startswith(f"#define ") and f" {path.stem}\n" in text.splitlines()[0] + "\n":
            continue
        # Compare against the retail object, not the unit name: a unit called
        # auto_fn_80107660_text is expected to define fn_80107660.
        retail = M.unit_paths(module, path.stem)["retail"]
        want: list[str] = []
        if retail.is_file():
            out = subprocess.run([str(NM), "--defined-only", str(retail)],
                                 capture_output=True, text=True).stdout
            want = [line.split()[2] for line in out.splitlines()
                    if len(line.split()) >= 3 and line.split()[1] in ("T", "W")]
        if not want:
            continue
        names = defined(path, compiler, flags)
        if len(names) == 1 and names[0] not in want:
            print(f"  {key}: defines {names[0]}, retail wants {want[0]}")
            if args.apply:
                path.write_text(f"#define {names[0]} {want[0]}\n" + text)
            fixed += 1
    print(f"{fixed} source(s) {'repaired' if args.apply else 'need a shim'}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
