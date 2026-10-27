#!/usr/bin/env python3
"""Record per-unit compiler flags the retail objects imply.

The retail split objects carry extab/extabindex exactly when the original
translation unit was compiled with C++ exceptions enabled. A decompiled unit
must make the same choice, otherwise the linked layout changes. This tool scans
the split objects and writes config/GF7E01/unit_flags.json, which configure.py
turns into per-object extra_cflags.

    python3 tools/unit_flags.py
"""
from __future__ import annotations

import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build" / "GF7E01"
READELF = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-readelf"
OUT = ROOT / "config" / "GF7E01" / "unit_flags.json"


def main() -> int:
    flags: dict[str, list[str]] = {}
    objects = list((BUILD / "obj").glob("*.o"))
    for module_dir in BUILD.glob("*/obj"):
        objects += list(module_dir.glob("*.o"))
    for obj in objects:
        out = subprocess.run([str(READELF), "-SW", str(obj)],
                             capture_output=True, text=True).stdout
        has_extab = any(f" {name} " in out for name in ("extab",))
        if has_extab:
            # Unit names are the object stems for the main module; module units
            # are qualified as <module>/<unit>.
            module = "" if obj.parent.parent.name == "GF7E01" else obj.parent.parent.name + "/"
            flags[module + obj.stem] = ["-Cpp_exceptions", "on"]
    OUT.write_text(json.dumps(flags, indent=1, sort_keys=True) + "\n")
    print(f"{len(flags)} units need -Cpp_exceptions on -> {OUT.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
