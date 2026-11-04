#!/usr/bin/env python3
"""w_blob2_join.py - find already-matched units whose retail code equals a family unit.

The free family is a C++ library inlined into 117 unmatched m4 units.  The same
library is linked into every module of the image and 4 400 units are already
matched, so the cheapest way to close a host is to find the identical function
under another name and reuse its source.

Code identity is the .text bytes with every relocated field zeroed: symbol names
and addresses differ between modules, the instruction stream does not.

    python3 tools/w_blob2_join.py --jobs 8 [--out /var/tmp/w_blob2/join.json]
    python3 tools/w_blob2_join.py --show fn_8_89BC
"""
from __future__ import annotations

import argparse
import hashlib
import json
import sqlite3
import sys
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"


def key(module: str, unit: str) -> tuple | None:
    try:
        p = M.unit_paths(module, unit)["retail"]
    except Exception:  # noqa: BLE001
        return None
    if not p.is_file():
        return None
    txt = M.section_bytes(p).get(".text")
    if not txt:
        return None
    r = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-rW", str(p)])
    d = bytearray(txt)
    for line in r.stdout.splitlines():
        f = line.split()
        if len(f) >= 6 and f[2].startswith("R_PPC"):
            try:
                off = int(f[0], 16)
            except ValueError:
                continue
            # REL24 / ADDR16_HA / ADDR16_LO / ADDR32 / SDA21: the relocated field
            # is 16 or 32 bits at the reloc offset.
            if f[2] in ("R_PPC_ADDR32",):
                d[off:off + 4] = b"\0\0\0\0"
            else:
                d[off:off + 2] = b"\0\0"
    return (len(txt), hashlib.sha1(bytes(d)).hexdigest())


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--inv", default="/var/tmp/w_blob2/inventory.json")
    ap.add_argument("--out", default="/var/tmp/w_blob2/join.json")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--show", default=None)
    a = ap.parse_args()
    inv = json.loads(Path(a.inv).read_text())
    fam = sorted(inv["info"])
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    matched = conn.execute(
        "SELECT module, name FROM unit WHERE status='matched'").fetchall()
    conn.close()
    jobs = [("m4", u) for u in fam] + [(m, n) for m, n in matched]
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        keys = list(ex.map(lambda j: key(*j), jobs))
    index = defaultdict(list)
    for (m, n), k in zip(jobs, keys):
        if k:
            index[k].append(f"{m}:{n}")
    res = {}
    for u in fam:
        k = key("m4", u)
        if k is None:
            continue
        cands = [c for c in index.get(k, []) if c != f"m4:{u}"]
        res[u] = cands
    hits = {u: c for u, c in res.items() if c}
    Path(a.out).write_text(json.dumps({"hits": hits, "miss": sorted(set(res) - set(hits))},
                                      indent=1))
    print(f"{len(hits)}/{len(res)} family units have an identical matched unit")
    for u, c in sorted(hits.items()):
        print(f"  m4:{u:12s} <- {' '.join(c)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
