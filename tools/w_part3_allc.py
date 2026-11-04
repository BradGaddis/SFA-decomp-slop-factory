#!/usr/bin/env python3
"""Sweep EVERY installed mwcc build for one candidate source.

The project keeps 25 GC compiler builds (1.0 .. 3.9.3) but every default recipe
in the tree names one of four. Retail was built with *a* version, and a body that
is 13 words where retail has 14 under 2.6 can be an exact match under another
version, because the difference is an optimization the newer build performs.

    python3 tools/w_part3_allc.py main:fn_X /var/tmp/w/src.c [--flags=-O4,p] [--jobs 3]

Prints every byte-exact recipe, then the closest misses. Exit 0 on an exact hit.
"""
from __future__ import annotations

import argparse
import itertools
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

OUT = Path("/var/tmp/w_part3/allc")


def versions():
    root = M.COMPILERS
    out = []
    for fam in ("GC", "ProDG"):
        d = root / fam
        if not d.is_dir():
            continue
        for v in sorted(x.name for x in d.iterdir() if x.is_dir()):
            if (d / v / "mwcceppc.exe").is_file():
                out.append(f"{fam}/{v}")
    return out


def one(unit, module, src, comp, flags, idx):
    OUT.mkdir(parents=True, exist_ok=True)
    obj = OUT / f"{module}__{unit.split(':')[-1]}__{idx:03d}.o"
    ok, _log = M.build(src, obj, comp, flags)
    if not ok:
        return (0.0, comp, "compile-fail")
    retail = M.unit_paths(module, unit)["retail"]
    want = M.section_bytes(retail)
    got = M.section_bytes(obj)
    if got == want:
        return (100.0, comp, "EXACT")
    a, b = got.get(".text", b""), want.get(".text", b"")
    words = min(len(a), len(b)) // 4
    bad = sum(1 for i in range(words) if a[i * 4:i * 4 + 4] != b[i * 4:i * 4 + 4])
    pct = 100.0 * (words - bad) / max(1, len(b) // 4)
    return (pct, comp, f"{len(a)}/{len(b)}B {bad}w")


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--flags", nargs="*", default=["-O4,p"])
    ap.add_argument("--jobs", type=int, default=3)
    args, unknown = ap.parse_known_args(argv)
    if unknown:
        args.flags = list(args.flags) + unknown
    module, _, unit = args.unit.rpartition(":")
    if not unit:
        module, unit = "main", args.unit
    flags = M.with_module_flags(module, args.flags)
    src = Path(args.source)
    vs = versions()
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        res = list(pool.map(lambda t: one(unit, module, src, t[1], flags, t[0]), enumerate(vs)))
    res.sort(reverse=True)
    exact = [r for r in res if r[0] >= 99.999]
    for p, c, note in exact:
        print(f"EXACT {c} {' '.join(flags)}")
    for p, c, note in res[:5]:
        print(f"  {p:6.2f} {c:12s} {note}")
    return 0 if exact else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
