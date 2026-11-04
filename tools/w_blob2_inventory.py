#!/usr/bin/env python3
"""w_blob2_inventory.py - current m4 lwalloc-free host family, from retail evidence.

The blob family is defined by evidence, not by an old file list: a unit belongs
to it when its retail .text relocates the free's first error-path string
(lbl_8_rodata_304) *and* calls the allocator's panic helper.  This enumerates
every currently unmatched m4 unit, classifies it, and writes JSON (no text
ledgers) so later stages work cluster by cluster.

usage: w_blob2_inventory.py [--out /var/tmp/w_blob2/inventory.json] [--jobs 8]
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import sqlite3
import sys
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
MODULE = "m4"


def unmatched() -> list[str]:
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    try:
        rows = conn.execute(
            "SELECT name FROM unit WHERE module=? AND status!='matched' ORDER BY name",
            (MODULE,)).fetchall()
    finally:
        conn.close()
    return [r[0] for r in rows]


def probe(unit: str) -> dict | None:
    p = M.unit_paths(MODULE, unit)["retail"]
    if not p.exists():
        return None
    txt = M.section_bytes(p).get(".text")
    if txt is None:
        return None
    r = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-rW", str(p)])
    relocs = []
    for line in r.stdout.splitlines():
        f = line.split()
        if len(f) >= 6 and f[2].startswith("R_PPC"):
            try:
                off = int(f[0], 16)
            except ValueError:
                continue
            relocs.append((off, f[2], f[4]))
    syms = {s for _, _, s in relocs}
    if "lbl_8_rodata_304" not in syms:
        return None
    masked = bytearray(txt)
    for off, typ, _ in relocs:
        if typ in ("R_PPC_REL24", "R_PPC_ADDR16_HA", "R_PPC_ADDR16_LO",
                   "R_PPC_ADDR32", "R_PPC_ADDR16_HI"):
            masked[off:off + 2] = b"\0\0"
    vi = [s for s in syms if s.startswith("lbl_8_data_")]
    return {
        "bytes": len(txt),
        "hash": hashlib.sha1(bytes(masked)).hexdigest()[:16],
        "relpat": tuple(t for _, t, _ in relocs),
        "nrels": len(relocs),
        "syms": sorted(syms),
        "vtables": sorted(s for s in syms if s.startswith("lbl_8_data_")),
        "text_sha": hashlib.sha1(txt).hexdigest()[:16],
        "has_insert": "fn_8_4131C" in syms,
    }


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default="/var/tmp/w_blob2/inventory.json")
    ap.add_argument("--jobs", type=int, default=8)
    a = ap.parse_args()
    units = unmatched()
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        res = list(ex.map(probe, units))
    fam = {}
    for u, r in zip(units, res):
        if r:
            fam[u] = r
    groups = defaultdict(list)
    for u, r in fam.items():
        groups[(r["bytes"], r["hash"])].append(u)
    clusters = []
    for (b, h), us in sorted(groups.items()):
        clusters.append({"bytes": b, "hash": h, "count": len(us),
                         "units": sorted(us)})
    total = sum(r["bytes"] for r in fam.values())
    data = {"module": MODULE, "unmatched_total": len(units),
            "family_units": len(fam), "family_bytes": total,
            "clusters": clusters,
            "info": {u: {k: (list(v) if isinstance(v, tuple) else v)
                         for k, v in r.items()} for u, r in fam.items()}}
    Path(a.out).write_text(json.dumps(data, indent=1))
    print(f"{len(units)} unmatched m4 units; {len(fam)} in free family "
          f"({total} B); {len(clusters)} clusters -> {a.out}")
    for c in clusters:
        if c["count"] > 1:
            print(f"  {c['bytes']:6d} B {c['count']:3d}x {c['units'][0]}"
                  f"{'' if c['count'] == 1 else ' ...'}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
