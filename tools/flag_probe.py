#!/usr/bin/env python3
"""Probe compiler/flag profiles for a unit that compiles but does not match.

A large share of near-misses differ only because the original TU was compiled
with slightly different options (pooling, inlining, frame layout). This tool
compiles one lifted source under a matrix of pinned CodeWarrior versions and
flag profiles, scores each result against the retail split object, and reports
the best combination as JSON.

    python3 tools/flag_probe.py main auto_fn_8007E9D8_text
    python3 tools/flag_probe.py main <unit> --source build/scratch/lift/x.c
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

PROFILES = {
    "base": [],
    "pool": ["-str", "reuse,pool,readonly"],
    "no-pool": ["-O4"],
    "size": ["-O4,s"],
    "o3": ["-O3,p"],
    "deferred": ["-inline", "deferred"],
    "no-deferred": ["-inline", "nodeferred"],
    "lmw": ["-use_lmw_stmw", "on"],
    "sdata0": ["-sdata", "0"],
    "sdata2-0": ["-sdata2", "0"],
    "rostr": ["-str", "reuse,readonly"],
}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("module")
    ap.add_argument("unit")
    ap.add_argument("--source")
    ap.add_argument("--versions", default=",".join(M.MW_VERSIONS[:4]))
    args = ap.parse_args(argv)

    paths = M.unit_paths(args.module, args.unit)
    src = Path(args.source) if args.source else M.lift(args.module, args.unit)
    if not src.is_file():
        sys.exit("no lifted source")
    results = []
    for version in args.versions.split(","):
        for name, extra in PROFILES.items():
            obj = M.WORK / f"probe_{version.replace('/', '_')}_{name}.o"
            ok, _ = M.build(src, obj, version, extra)
            if not ok:
                continue
            r = M.score(args.module, args.unit, obj)
            results.append({
                "version": version,
                "profile": name,
                "pct": r["pct"],
                "text_ok": r["sections"].get(".text") == "ok",
                "extra_sections": r.get("extra_sections", []),
            })
    results.sort(key=lambda r: (r["pct"], r["text_ok"]), reverse=True)
    print(json.dumps(results[:10], indent=2))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
