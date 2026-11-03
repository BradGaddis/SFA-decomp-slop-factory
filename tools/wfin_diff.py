#!/usr/bin/env python3
"""w_sdkfin: aligned instruction diff + source context for one generated candidate."""
from __future__ import annotations
import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402
from capstone import CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN, Cs  # noqa: E402

md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
md.skipdata = True


def insns(code: bytes):
    return [(i.address, f"{i.mnemonic} {i.op_str}") for i in md.disasm(code, 0)]


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("units", nargs="+")
    ap.add_argument("--src", default="/var/tmp/w_sdkfin/src")
    ap.add_argument("--limit", type=int, default=6)
    a = ap.parse_args(argv)
    for unit in a.units:
        stem = unit.split(":")[-1]
        src = Path(a.src) / f"{stem}.c"
        retail = M.unit_paths("main", stem)["retail"]
        rtext = M.section_bytes(retail).get(".text", b"")
        o = Path("/var/tmp/w_sdkfin/dbg") / f"{stem}.o"
        o.parent.mkdir(parents=True, exist_ok=True)
        # find recipe from gen.json
        import json
        g = {r["unit"]: r for r in json.load(open("/var/tmp/w_sdkfin/gen.json"))}
        row = g.get(unit, {})
        flags = row.get("flags") or ["-O4,p"]
        comp = row.get("compiler") or "GC/1.2.5n"
        sdkdir = None
        an = {r["unit"]: r for r in json.load(open("/var/tmp/w_sdkfin/analyze.json"))}
        if unit in an:
            sdkdir = an[unit]["sdk_src"].split("/")[2]
        extra = ["-i", f"src/sdk/{sdkdir}"] if sdkdir else []
        ok, log = M.build(src, o, comp, extra + list(flags))
        print(f"===== {unit} {flags} build={ok}")
        if not ok:
            print(log[-800:])
            continue
        ctext = M.section_bytes(o).get(".text", b"")
        ci, ri = insns(ctext), insns(rtext)
        print(f"retail {len(rtext)} cand {len(ctext)} ({len(ri)} vs {len(ci)} insns)")
        n = 0
        for i in range(min(len(ri), len(ci))):
            if ri[i][1] != ci[i][1]:
                print(f"  @{i*4:04x} RD {ri[i][1]:36} | CD {ci[i][1]}")
                n += 1
                if n >= a.limit:
                    break
        if n == 0:
            print("  (prefix equal; length differs)")


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
