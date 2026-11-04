#!/usr/bin/env python3
"""Record per-unit compiler flags the retail objects imply.

The retail split objects carry extab/extabindex exactly when the original
translation unit was compiled with C++ exceptions enabled. A decompiled unit
must make the same choice, otherwise the linked layout changes.

This file is the *producer* of config/GF7E01/unit_flags.json, but it is not the
authority: configure.py calls `derive()` on every run and merges the result into
the loaded flags, so a stale JSON can never drop the flag again. That is the
durable fix for the drift that failed 1,057 units / 1,024,936 B on the hash gate
(a missing `-Cpp_exceptions on` shifts 540 symbols).

    python3 tools/unit_flags.py        # rewrite the JSON (same rule as configure)
    python3 tools/unit_flags.py --check  # exit 1 if the file is stale

Key format is `stem` for the executable and `module:stem` for a REL unit - the
two spellings configure.py reads.
"""
from __future__ import annotations

import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build" / "GF7E01"
OUT = ROOT / "config" / "GF7E01" / "unit_flags.json"


def section_names(path: Path) -> set[str]:
    """Section names of a 32-bit big/little-endian ELF, without spawning readelf."""
    try:
        data = path.read_bytes()
    except OSError:
        return set()
    if data[:4] != b"\x7fELF" or data[4] != 1:
        return set()
    order = ">" if data[5] == 2 else "<"
    try:
        (shoff,) = struct.unpack_from(order + "I", data, 0x20)
        shentsize, shnum, shstrndx = struct.unpack_from(order + "HHH", data, 0x2E)
        heads = [struct.unpack_from(order + "IIIIIIIIII", data, shoff + i * shentsize)
                 for i in range(shnum)]
        name_off, _t, _f, _a, off, size = heads[shstrndx][:6]
    except struct.error:
        return set()
    strtab = data[off:off + size]
    out = set()
    for h in heads:
        end = strtab.find(b"\0", h[0])
        out.add(strtab[h[0]:end if end >= 0 else len(strtab)].decode("latin-1"))
    return out


def derive(build: Path | None = None) -> dict[str, list[str]]:
    """unit -> flags, derived from the retail split objects owning extab/extabindex."""
    build = build or BUILD
    flags: dict[str, list[str]] = {}
    for obj in list((build / "obj").glob("*.o")) + list(build.glob("*/obj/*.o")):
        if not ({"extab", "extabindex"} & section_names(obj)):
            continue
        module = obj.parent.parent.name
        key = obj.stem if module == build.name else f"{module}:{obj.stem}"
        flags[key] = ["-Cpp_exceptions", "on"]
    return flags


def main(argv: list[str]) -> int:
    derived = derive()
    current: dict[str, list[str]] = {}
    if OUT.is_file():
        try:
            current = json.loads(OUT.read_text())
        except ValueError:
            current = {}
    if "--check" in argv:
        missing = sorted(u for u in derived
                         if "-Cpp_exceptions" not in (current.get(u) or []))
        if missing:
            print(f"unit_flags.json is stale: {len(missing)} unit(s) own extab/extabindex "
                  f"but do not record -Cpp_exceptions on, e.g. {', '.join(missing[:5])}")
            return 1
        print("unit_flags.json records the exception flag for every retail unit that needs it")
        return 0
    # MERGE, never replace: install_units.stage() also writes per-unit recipes (a unit's
    # -sdata/-opt) into this same file, and a blind rewrite would drop them.
    added = 0
    for unit, flags in derived.items():
        have = current.get(unit) or []
        if "-Cpp_exceptions" in have:
            continue
        current[unit] = have + flags
        added += 1
    OUT.write_text(json.dumps(current, indent=1, sort_keys=True) + "\n")
    print(f"{len(derived)} retail units need -Cpp_exceptions on; added {added} -> "
          f"{OUT.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
