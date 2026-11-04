#!/usr/bin/env python3
"""w_r2p2_var: score a directory of hand-written variants for one unit, in parallel.

The per-unit loop of the r2 part2 lane: write N bodies, measure them all at the
unit's recipe compiler, print the best and its first differing word. `--matrix`
adds the fallback compilers for a variant that is close but not exact.

    python3 tools/w_r2p2_var.py m2:fn_6_D830 /var/tmp/w_r2p2/var/fn_6_D830
    python3 tools/w_r2p2_var.py m2:fn_6_D830 DIR --best-only --diff

Exit 0 when a variant satisfies the install contract (and prints its path).
"""
from __future__ import annotations

import argparse
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import w_r2p2_try as T  # noqa: E402


import re  # noqa: E402

PROFILES = [
    ("base", None), ("noprop", "-opt;nopropagation"), ("nocse", "-opt;nocse"),
    ("nolife", "-opt;nolifetimes"), ("nopeep", "-opt;nopeephole"),
    ("nodeadstore", "-opt;nodeadstore"), ("nosched", "-opt;noschedule"),
    ("nodeadcode", "-opt;nodeadcode"), ("noloop", "-opt;noloop"),
    ("nocomsub", "-opt;nocommonsubs"), ("nostrength", "-opt;nostrength"),
    ("noprop-nolife", "-opt;nopropagation;-opt;nolifetimes"),
    ("noprop-nocse", "-opt;nopropagation;-opt;nocse"),
    ("size", "-O4,s"), ("o3", "-O3,p"), ("o2", "-O2,p"),
    ("nolmw", "-use_lmw_stmw;off"), ("nofpcon", "-fp_contract;off"),
    ("noprop-nopeep", "-opt;nopropagation;-opt;nopeephole"),
    ("noprop-nosched", "-opt;nopropagation;-opt;noschedule"),
]


def expand_flags(base_flags: list[str], extra: str | None) -> list[str]:
    out = list(base_flags)
    if extra:
        out += [x for x in re.split(r";|,(?=-)", extra) if x]
    return out


def run_grid(unit: str, path: Path, compilers: list[str], flags: list[str],
             extra: str | None) -> dict:
    f = expand_flags(flags, extra)
    r = T.measure(unit, path, compilers[0], f)
    if not r.get("built"):
        return {"path": str(path), "pct": -1.0, "exact": False,
                "error": (r.get("error") or [""])[-1][:120]}
    return {"path": str(path), "pct": r["pct"], "exact": r["exact"],
            "compiler": compilers[0], "flags": r["flags"], "obj": r["obj"],
            "sections": T.sc_diff(r)}


def run(unit: str, path: Path, matrix: bool) -> dict:
    mw, flags = T.recipe(unit)
    mw = mw or "GC/2.6"
    ladder = [mw] + ([c for c in T.LADDER if c != mw] if matrix else [])
    best = {"path": str(path), "pct": -1.0, "exact": False}
    for c in ladder:
        r = T.measure(unit, path, c, flags)
        if not r.get("built"):
            return {"path": str(path), "pct": -1.0, "exact": False,
                    "error": (r.get("error") or [""])[-1][:120]}
        if r["pct"] > best["pct"]:
            best = {"path": str(path), "pct": r["pct"], "exact": r["exact"],
                    "compiler": c, "flags": r["flags"], "obj": r["obj"],
                    "sections": T.sc_diff(r)}
        if r["exact"]:
            return best
    return best


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("dir")
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--matrix", action="store_true")
    ap.add_argument("--grid", action="store_true")
    ap.add_argument("--best-only", action="store_true")
    ap.add_argument("--diff", action="store_true")
    args = ap.parse_args(argv)
    unit = args.unit if ":" in args.unit else f"main:{args.unit}"
    files = sorted(p for p in Path(args.dir).iterdir() if p.suffix in (".c", ".cp"))
    if not files:
        print(f"no variants in {args.dir}")
        return 1
    if args.grid:
        mw, flags = T.recipe(unit)
        compilers = [mw or "GC/2.6"] + ([c for c in T.LADDER if c != (mw or "GC/2.6")]
                                        if args.matrix else [])
        jobs = [(p, c, prof) for p in files for c in compilers for prof, _ in PROFILES]
        with ThreadPoolExecutor(args.jobs) as ex:
            results = list(ex.map(
                lambda j: run_grid(unit, j[0], [j[1]], flags, dict(PROFILES)[j[2]]), jobs))
    else:
        with ThreadPoolExecutor(args.jobs) as ex:
            results = list(ex.map(lambda p: run(unit, p, args.matrix), files))
    results.sort(key=lambda r: -r["pct"])
    for r in (results if not args.grid else [x for x in results if x["pct"] >= 90]):
        if not args.best_only:
            print(f"  {r['pct']:6.2f}% {'EXACT' if r['exact'] else ''} {Path(r['path']).name}"
                  f" {r.get('compiler', '')} {' '.join(r.get('flags') or [])}"
                  f" {r.get('error', '')}")
    best = results[0]
    print(f"best {best['pct']:.2f}% {Path(best['path']).name}"
          f" {best.get('compiler', '')} {best.get('sections', '')}")
    if args.diff and best.get("obj"):
        T.diff(unit, Path(best["obj"]))
    return 0 if best["exact"] else 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
