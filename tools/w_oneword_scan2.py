#!/usr/bin/env python3
"""w_oneword_scan2: find retail .text where `li rD,0` is followed within a small
window by `mr rA,rD` (the destination is a copy of a just-materialised zero), and
report which such units already have matched source. A matched hit names the C
idiom directly.

    python3 /var/tmp/w_oneword/w_oneword_scan2.py --window 4 --out /var/tmp/w_oneword/scan2.json
"""
from __future__ import annotations
import argparse, json, struct, sys
from pathlib import Path

ROOT = Path("/var/home/brad/Projects/starfox-decomp-v5")
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402
OBJ = ROOT / "build" / "GF7E01"


def words(t: bytes) -> list[int]:
    return list(struct.unpack(f">{len(t)//4}I", t[: len(t)//4 * 4]))


def is_li0(w: int) -> int | None:
    if (w & 0xFC1F0000) == 0x38000000 and (w & 0xFFFF) == 0:
        return (w >> 21) & 31
    return None


def is_mr(w: int) -> tuple[int, int] | None:
    if (w & 0xFC0007FE) == 0x7C000378:
        a, s = (w >> 16) & 31, (w >> 21) & 31
        if ((w >> 11) & 31) == s:
            return a, s
    return None


def writes(w: int, r: int) -> bool:
    """crude: does this instruction's RA/RD field equal r (treated as a def)?"""
    op = w >> 26
    if op in (14, 15, 32, 33, 34, 35, 36, 37, 38, 39, 40, 42, 44, 46, 48, 50):
        return ((w >> 21) & 31) == r
    if op in (24, 25, 26, 28, 29):  # ori/and etc (RA is source) - ignore
        return ((w >> 21) & 31) == r and ((w >> 16) & 31) == 0
    return False


def find(t: bytes, window: int) -> list[dict]:
    w = words(t)
    hits = []
    for i in range(len(w)):
        d = is_li0(w[i])
        if d is None:
            continue
        for k in range(1, window + 1):
            if i + k >= len(w):
                break
            mw = is_mr(w[i + k])
            if mw and mw[1] == d and mw[0] != d:
                if all(not writes(w[i + j], d) for j in range(1, k)):
                    hits.append({"off": i * 4, "zero": d, "dst": mw[0], "gap": k})
                break
            if writes(w[i + k], d):
                break
    return hits


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--window", type=int, default=4)
    ap.add_argument("--out", default="/var/tmp/w_oneword/scan2.json")
    a = ap.parse_args()
    out = {}
    matched = []
    for moddir in sorted(OBJ.iterdir()):
        if not moddir.is_dir() or moddir.name == "GF7E01":
            continue
        module = moddir.name
        objdir = moddir / "obj"
        if not objdir.is_dir():
            continue
        srcroot = ROOT / "src" / "GF7E01" / module
        for o in sorted(objdir.glob("*.o")):
            try:
                t = M.section_bytes(o).get(".text") or b""
            except Exception:
                continue
            if not t:
                continue
            h = [x for x in find(t, a.window) if x["zero"] >= 13 or x["dst"] >= 13]
            if not h:
                continue
            has_src = (srcroot / (o.stem + ".c")).is_file()
            out.setdefault(module, []).append({"unit": o.stem, "src": has_src,
                                               "size": len(t), "hits": h[:8]})
            if has_src:
                matched.append([module, o.stem, h[:8]])
    Path(a.out).write_text(json.dumps(out, indent=1))
    print(json.dumps({"units": sum(len(v) for v in out.values()),
                      "matched": matched[:30]}, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
