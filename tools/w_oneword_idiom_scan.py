#!/usr/bin/env python3
"""w_oneword_idiom_scan: find every retail .text where `li rD,0` is immediately
followed by `mr rA,rD` (a copy of a just-materialised zero), and report which of
those units already have matched source in src/. The matched ones reveal the C
idiom that produces a register copy instead of a re-materialised `li`.

    python3 /var/tmp/w_oneword/w_oneword_idiom_scan.py [--out file.json]
"""
from __future__ import annotations
import argparse, json, struct, sys
from pathlib import Path

ROOT = Path("/var/home/brad/Projects/starfox-decomp-v5")
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

OBJ = ROOT / "build" / "GF7E01"


def words(b: bytes) -> list[int]:
    return list(struct.unpack(f">{len(b)//4}I", b[: len(b) // 4 * 4]))


def find(text: bytes) -> list[dict]:
    w = words(text)
    hits = []
    for i in range(len(w) - 1):
        a = w[i]
        if (a & 0xFC1F0000) == 0x38000000 and (a & 0xFFFF) == 0:      # li rD,0 = addi rD,r0,0
            rd = (a >> 21) & 31
            b = w[i + 1]
            if (b & 0xFC0007FE) == 0x7C000378:                        # mr rA,rS
                ra, rs = (b >> 16) & 31, (b >> 21) & 31
                if rs == rd and ra != rs and ((b >> 11) & 31) == rs:
                    hits.append({"off": i * 4, "s": rs, "d": ra})
    return hits


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default="/var/tmp/w_oneword/idiom_hits.json")
    ap.add_argument("--limit-modules")
    a = ap.parse_args()
    mods = {}
    total = 0
    for moddir in sorted(OBJ.iterdir()):
        if not moddir.is_dir():
            continue
        module = "" if moddir.name == "GF7E01" else moddir.name
        if module == "":
            continue
        if a.limit_modules and module not in a.limit_modules.split(","):
            continue
        objdir = moddir / "obj"
        if not objdir.is_dir():
            continue
        srcroot = ROOT / "src" / "GF7E01" / module
        for o in sorted(objdir.glob("*.o")):
            try:
                secs = M.section_bytes(o)
            except Exception:
                continue
            t = secs.get(".text") or b""
            if not t:
                continue
            h = find(t)
            if not h:
                continue
            matched = (srcroot / (o.stem + ".c")).is_file()
            mods.setdefault(module, []).append(
                {"unit": o.stem, "src": matched, "n": len(h), "hits": h[:6],
                 "size": len(t)})
            total += len(h)
    matched = [(m, u) for m, us in mods.items() for u in us if u["src"]]
    Path(a.out).write_text(json.dumps({"total_hits": total, "by_module": mods}, indent=1))
    print(json.dumps({"units_with_idiom": sum(len(v) for v in mods.values()),
                      "matched_units": len(matched),
                      "matched_units_examples": matched[:40]}, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
