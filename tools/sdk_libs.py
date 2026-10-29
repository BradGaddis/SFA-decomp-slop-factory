#!/usr/bin/env python3
"""Inventory the shipped Dolphin SDK libraries and their data footprints.

Every SDK library registers a version string ("<< Dolphin SDK - VI release build:
Apr  7 2004 04:13:59 (0x2301) >>"). Those strings sit at the head of each library's
data block, so consecutive strings bound the data each library occupies - and any
unmatched function whose relocations point inside that range belongs to that
library. That turns "which SDK file is this cluster" into a table lookup, and it
gives the exact ranges a reconstructed TU must claim.

    python3 tools/sdk_libs.py            # library -> data range + unmatched units
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import db  # noqa: E402
import match as M  # noqa: E402
import split_data as SD  # noqa: E402


def version_strings() -> list[tuple[str, int]]:
    dol = (ROOT / "orig" / "GF7E01" / "sys" / "main.dol").read_bytes()
    info = subprocess.run([str(ROOT / "build" / "tools" / "bin" / "dtk"), "dol", "info",
                           str(ROOT / "orig" / "GF7E01" / "sys" / "main.dol")],
                          capture_output=True, text=True).stdout
    secs = []
    for line in info.splitlines():
        m = re.match(r"\s+(\S+)\s*\|\s*0x([0-9A-F]+)\s*\|\s*0x([0-9A-F]+)\s*\|\s*0x([0-9A-F]+)", line)
        if m:
            secs.append((int(m.group(2), 16), int(m.group(3), 16), int(m.group(4), 16)))

    def addr_of(off: int) -> int | None:
        for a, size, foff in secs:
            if size and foff <= off < foff + size:
                return a + (off - foff)
        return None

    out = []
    for m in re.finditer(rb"<< Dolphin SDK - ([A-Za-z0-9_ ]+?)\t(release|debug) build:", dol):
        a = addr_of(m.start())
        if a is not None:
            out.append((m.group(1).decode().strip(), a))
    out.sort(key=lambda t: t[1])
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=str(ROOT / "scratch" / "data" / "sdk_libs.json"))
    args = ap.parse_args(argv)
    libs = version_strings()
    conn = db.connect()
    db.init(conn)
    matched = {r[0] for r in conn.execute(
        "select name from unit where module='main' and status='matched'")}
    sizes = {r[0]: r[1] for r in conn.execute(
        "select name, text_size from unit where module='main'")}
    syms = SD.load_symbols()
    unmatched = [u for u in sizes if u not in matched]
    refs: dict[str, list[tuple[str, int]]] = {}
    for unit in unmatched:
        obj = M.unit_paths("main", unit)["retail"]
        if not obj.is_file():
            continue
        refs[unit] = [(n, v[1]) for n, v in SD.referenced_data(obj, syms).items()]
    rows = []
    for i, (name, start) in enumerate(libs):
        end = libs[i + 1][1] if i + 1 < len(libs) else start + 0x400
        members = [u for u, rs in refs.items() if any(start <= a < end for _n, a in rs)]
        rows.append({"library": name, "data_start": start, "data_end": end,
                     "bytes": sum(sizes.get(u, 0) for u in members),
                     "units": sorted(members)})
    rows.sort(key=lambda r: -r["bytes"])
    Path(args.out).write_text(json.dumps(rows, indent=1) + "\n")
    print(f"{len(rows)} SDK libraries -> {args.out}")
    for r in rows:
        print(f"{r['library']:6s} data 0x{r['data_start']:08X}-0x{r['data_end']:08X} "
              f"{r['bytes']:7d}B in {len(r['units']):3d} unmatched units")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
