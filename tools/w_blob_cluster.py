#!/usr/bin/env python3
"""w_blob_cluster.py - cluster the 165 m4 blob hosts by code identity.

Every host that inlines the lwalloc free contains the same instruction sequence;
what differs is the surrounding body.  Clustering on the .text bytes with the
relocated fields blanked out, plus the reloc *type* pattern, tells us which hosts
share one source modulo symbol names - those can all be generated from one
reconstruction.

usage: w_blob_cluster.py [--json OUT]
"""
import sys, json, hashlib, struct
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M

MODULE = "m4"


def text_and_relocs(unit):
    p = M.unit_paths(MODULE, unit)["retail"]
    b = M.section_bytes(p).get(".text")
    if b is None:
        return None, None
    r = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-rW", str(p)])
    relocs = []
    for line in r.stdout.splitlines():
        f = line.split()
        if len(f) >= 5 and f[2].isdigit() and f[3].startswith("R_PPC"):
            relocs.append((int(f[0], 16), f[3], f[4]))
    return b, relocs


def masked(b, relocs):
    d = bytearray(b)
    for off, typ, sym in relocs:
        if typ == "R_PPC_ADDR16_HA":
            # the @ha half and the @l half are both 16-bit immediates
            d[off:off + 2] = b"\0\0"
        elif typ in ("R_PPC_REL24", "R_PPC_ADDR16_LO", "R_PPC_ADDR32"):
            d[off:off + 2] = b"\0\0"
    return bytes(d)


def main():
    units = [l.strip() for l in (Path("/var/tmp/w_m4_5/blobunits.txt")).read_text().splitlines()
             if l.strip()]
    groups = defaultdict(list)
    info = {}
    for u in units:
        b, rel = text_and_relocs(u)
        if b is None:
            continue
        pat = tuple(t for _, t, _ in rel)
        key = (len(b), hashlib.sha1(masked(b, rel)).hexdigest()[:16], pat)
        groups[key].append(u)
        info[u] = {"bytes": len(b), "relocs": [(hex(o), t, s) for o, t, s in rel]}
    out = []
    for key, us in sorted(groups.items(), key=lambda kv: -len(kv[1])):
        out.append({"bytes": key[0], "hash": key[1], "nrels": len(key[2]),
                    "count": len(us), "units": us})
    for g in out:
        print(f"{g['bytes']:6d} B  {g['count']:3d} unit(s)  {g['hash']}  "
              f"{g['units'][0]}{'' if g['count'] == 1 else ' ...'}")
    print(f"-- {len(units)} units -> {len(out)} clusters")
    js = Path(sys.argv[sys.argv.index("--json") + 1]) if "--json" in sys.argv else None
    if js:
        js.write_text(json.dumps({"clusters": out, "info": info}, indent=1))
        print(f"wrote {js}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
