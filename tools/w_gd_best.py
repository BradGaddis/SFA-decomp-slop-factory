#!/usr/bin/env python3
"""Best shipped-SDK candidate(s) for each unmatched __GDCurrentDL unit, by code distance.

The mapping from a retail unit to its SDK function is a lookup only when the bodies agree
byte-for-byte; when they do not, the useful question is "which function is this, and how
far off is the body".  This scores every gd function (both write idioms) against every
family unit and prints the closest three, so a mismatch is a measured distance rather
than a guess.

    python3 tools/w_gd_best.py
    python3 tools/w_gd_best.py --units fn_80183240 auto_fn_800F2E50_text
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
from w_gd_gen import chunks, emit  # noqa: E402
from w_gd_scan import family  # noqa: E402

WORK = Path("/var/tmp/w_gd/best")


def words(b: bytes) -> list[int]:
    return [int.from_bytes(b[i:i + 4], "big") for i in range(0, len(b) - 3, 4)]


def body_of(name: str, body: str, idiom: str, cc: str, flags: list[str]) -> bytes | None:
    cand = WORK / f"{name}__{idiom}.c"
    cand.parent.mkdir(parents=True, exist_ok=True)
    cand.write_text(emit(name, body, idiom, None))
    obj = WORK / f"{name}__{idiom}.o"
    if not M.build(cand, obj, cc, flags):
        return None
    return M.section_bytes(obj).get(".text", b"")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", nargs="*", default=[])
    ap.add_argument("--compiler", default="GC/2.6")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--src", default="src/sdk/gd")
    ap.add_argument("--top", type=int, default=3)
    ap.add_argument("--window", type=int, default=96)
    a = ap.parse_args(argv)
    cands = []
    for src in sorted((ROOT / a.src).rglob("*.c")):
        for name, body in chunks(src):
            for idiom in ("direct", "header"):
                b = body_of(name, body, idiom, a.compiler, a.flags.split())
                if b:
                    cands.append((name, idiom, src.name, b))
    print(f"{len(cands)} candidate bodies", file=sys.stderr)
    for mod, unit, size in sorted(family(ROOT / "scratch/data/project.db"),
                                  key=lambda r: -r[2]):
        if a.units and unit not in a.units:
            continue
        retail = M.section_bytes(M.unit_paths(mod, unit)["retail"]).get(".text", b"")
        wr = words(retail)
        scored = []
        for name, idiom, f, b in cands:
            if abs(len(b) - len(retail)) > a.window:
                continue
            wc = words(b)
            n = min(len(wr), len(wc))
            if not n:
                continue
            same = sum(1 for x, y in zip(wr, wc) if x == y)
            scored.append((same / max(len(wr), len(wc)), name, idiom, len(b)))
        scored.sort(key=lambda x: -x[0])
        best = "  ".join(f"{s:.2f} {n}[{i[:3]}] {sz}B" for s, n, i, sz in scored[:a.top]) or "-"
        print(f"{size:6d} {unit:26s} {best}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
