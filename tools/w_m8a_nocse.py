#!/usr/bin/env python3
"""A/B every candidate body for the w_m8a slice under the project recipe and
recipe+`-opt nocse`, and keep the better of the two.

mwcc's CSE pass deletes the `lis`+`lfs` reload of a rodata constant when a `bl`
earlier in the same block already passed the same value in that FPR. On
m8:fn_11_3846C that alone cost 21.6 points (75.45 % -> 97.07 %) with no source
change, so no unit's score is trustworthy until it has been measured both with
and without the pass. Nothing else in the project has `nocse` in its matrix.

    python3 tools/w_m8a_nocse.py --units /tmp/opencode/m8_a.json
    python3 tools/w_m8a_nocse.py --units /tmp/opencode/m8_a.json --search /var/tmp

Read-only with respect to src/, config/ and the database; writes only JSON under
/var/tmp/w_m8a/.
"""
from __future__ import annotations

import argparse
import glob
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

MODULE = "m8"
WORK = Path("/var/tmp/w_m8a")
BASE = ["-O4,p", "-sdata", "0", "-sdata2", "0"]
RECIPES = {
    "plain": BASE,
    "nocse": BASE + ["-opt", "nocse"],
}
COMPILERS = ["GC/1.3", "GC/1.3.2", "GC/2.6"]


def measure(unit: str, src: Path) -> dict:
    out = {"unit": unit, "src": str(src), "size": src.stat().st_size, "recipes": {}}
    with ThreadPoolExecutor(max_workers=3) as pool:
        futs = {}
        for name, flags in RECIPES.items():
            for comp in COMPILERS:
                obj = WORK / "obj" / f"ab_{unit}_{name}_{comp.replace('/', '_')}.o"
                futs[(name, comp)] = pool.submit(M.build, src, obj, comp, flags)
        results = {}
        for key, fut in futs.items():
            name, comp = key
            ok, log = fut.result()
            if not ok:
                results[key] = {"pct": 0.0, "ok": False, "err": log[-200:]}
                continue
            obj = WORK / "obj" / f"ab_{unit}_{name}_{comp.replace('/', '_')}.o"
            r = M.score(MODULE, unit, obj)
            results[key] = {
                "pct": round(r["pct"], 2),
                "ok": r["pct"] >= 100.0,
                "text": r["sections"].get(".text"),
                "extra": sorted(k for k in r["sections"] if k not in (".text", "relocations")),
            }
    for name in RECIPES:
        best = max((v for (n, _), v in results.items() if n == name), key=lambda v: v["pct"])
        comp = next(c for (n, c), v in results.items() if n == name and v is best)
        out["recipes"][name] = {"pct": best["pct"], "compiler": comp, **{k: v for k, v in best.items() if k != "pct"}}
    a = out["recipes"]["plain"]["pct"]
    b = out["recipes"]["nocse"]["pct"]
    out["winner"] = "nocse" if b > a else ("plain" if a > b else "tie")
    out["delta"] = round(b - a, 2)
    return out


def find_bodies(unit: str, search: list[str]) -> list[Path]:
    found = []
    pats = []
    for s in search:
        pats += [f"{s}/w_m8a/src/{unit}.c",
                 f"{s}/*/fixed/m8__{unit}.c",
                 f"{s}/*/lift/{unit}.c",
                 f"{s}/*/{unit}.c"]
    for pat in pats:
        for f in glob.glob(pat):
            p = Path(f)
            if p.is_file() and p.suffix in (".c", ".cp"):
                found.append(p)
    seen, out = set(), []
    for p in found:
        key = str(p.resolve())
        if key not in seen:
            seen.add(key)
            out.append(p)
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", required=True, help="JSON list of unit names")
    ap.add_argument("--search", default="/var/tmp", help="root to glob for candidate bodies")
    ap.add_argument("--out", default=str(WORK / "nocse_ab.json"))
    args = ap.parse_args(argv)

    units = json.loads(Path(args.units).read_text())
    pairs = []
    for u in units:
        for src in find_bodies(u, [args.search]):
            pairs.append((u, src))
    if not pairs:
        print("no candidate bodies found for this slice")
        return 0
    print(f"{len(pairs)} candidate bodies")
    rows = []
    for u, src in pairs:
        r = measure(u, src)
        r["path"] = str(src)
        rows.append(r)
        print(f"{u:14s} {src.name:28s} plain={r['recipes']['plain']['pct']:6.2f} "
              f"nocse={r['recipes']['nocse']['pct']:6.2f} -> {r['winner']}")
    Path(args.out).write_text(json.dumps(rows, indent=1))
    print(f"wrote {args.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
