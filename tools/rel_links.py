#!/usr/bin/env python3
"""Read REL import tables and report each module's imported module IDs.

The REL header (version 3) stores, at offset 0x28/0x2C, the file offset and
size of the import table. Each 8-byte entry is (module_id, symbol_table_offset).
This tool prints one line per module so the project configuration's `links:`
lists can be derived from the shipped bytes instead of guessed.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path


def read_rel(path: Path) -> dict:
    data = path.read_bytes()
    (module_id, _next, _prev, num_sections) = struct.unpack_from(">IIII", data, 0)
    # Version 3 layout (offsets in bytes from start of file)
    imp_offset, imp_size = struct.unpack_from(">II", data, 0x28)
    name_offset, name_size = struct.unpack_from(">II", data, 0x10)
    name = data[name_offset : name_offset + name_size].split(b"\0")[0].decode(
        "ascii", "replace"
    )
    imports = []
    for off in range(imp_offset, imp_offset + imp_size, 8):
        mid, _symoff = struct.unpack_from(">II", data, off)
        if mid not in imports:
            imports.append(mid)
    return {
        "name": path.stem,
        "module_id": module_id,
        "num_sections": num_sections,
        "name_field": name,
        "imports": imports,
    }


def main(argv: list[str]) -> int:
    roots = [Path(p) for p in argv[1:]]
    if not roots:
        roots = [Path("orig/GF7E01/files")]
    for root in roots:
        files = sorted(root.glob("*.rel")) if root.is_dir() else [root]
        for path in files:
            info = read_rel(path)
            print(
                f"{info['name']:8s} id={info['module_id']:2d} "
                f"name={info['name_field']!r} imports={info['imports']}"
            )
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
