#!/usr/bin/env python3
"""Search source-level orderings for one unit (declaration order, statement order).

`-opt` space is exhausted and the allocator is deterministic, so the only lever left on a
near-miss is what the C says in what order. This compiles every permutation of a chosen
window of lines and reports the best recipe, so a lane spends pick-and-choose instead of
hand-editing.

    # permute lines 12..15 (each must be one self-contained statement/declaration)
    python3 tools/w_r2p1_permute.py m4:fn_8_2BD4 src.c --lines 12-15
    # permute whole blank-line-separated groups inside a region
    python3 tools/w_r2p1_permute.py m4:fn_8_2BD4 src.c --groups 10-40
    python3 tools/w_r2p1_permute.py ... --compilers GC/2.6,GC/1.3 --flagsets "-O4,p|..."

Best variants are written to /var/tmp/w_r2p1/perm/<unit>/vNN.c and the winner printed.
"""
from __future__ import annotations

import argparse
import concurrent.futures
import itertools
import json
import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

OUT = Path("/var/tmp/w_r2p1/perm")


def score_one(module: str, stem: str, path: Path, compiler: str, flags: list[str]) -> dict:
    obj = path.with_suffix(".o")
    ok, log = M.build(path, obj, compiler, M.with_module_flags(module, flags))
    if not ok:
        return {"pct": 0.0, "size": 0, "tsize": 0, "reloc": 0, "err": 1}
    r = M.score(module, stem, obj)
    tb = M.section_bytes(M.unit_paths(module, stem)["retail"]).get(".text", b"")
    cb = M.section_bytes(obj).get(".text", b"")
    return {"pct": r["pct"], "size": len(cb), "tsize": len(tb),
            "reloc": 1 if r.get("reloc_equal") else 0,
            "secs": 1 if all(r["sections"].get(k) == "ok" for k in r["sections"]) else 0,
            "err": 0}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("src")
    ap.add_argument("--lines", default="")
    ap.add_argument("--groups", default="")
    ap.add_argument("--pairs", default="")
    ap.add_argument("--compilers", default="GC/2.6,GC/1.3,GC/1.2.5n")
    ap.add_argument("--flagsets", default="-O4,p")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--limit", type=int, default=120)
    a = ap.parse_args(argv)
    module, _, stem = a.unit.rpartition(":")
    if not stem:
        module, stem = "main", a.unit
    text = Path(a.src).read_text().splitlines()
    comps = [c for c in a.compilers.split(",") if c]
    flagsets = [f.split() for f in a.flagsets.split("|") if f]

    blocks: list[str] = []
    if a.pairs:
        # every non-adjacent transposition of a statement window: the decisive lever 3
        # change is usually a non-adjacent swap, and N choose 2 is far cheaper than N!
        lo, hi = (int(x) for x in a.pairs.split("-"))
        head, body, tail = text[:lo - 1], text[lo - 1:hi], text[hi:]
        variants = [list(body)]
        for i in range(len(body)):
            for j in range(i + 2, len(body)):
                v = list(body)
                v[i], v[j] = v[j], v[i]
                variants.append(v)
    elif a.lines:
        lo, hi = (int(x) for x in a.lines.split("-"))
        head, body, tail = text[:lo - 1], text[lo - 1:hi], text[hi:]
        variants =[list(p) for p in itertools.permutations(body)]
    elif a.groups:
        lo, hi = (int(x) for x in a.groups.split("-"))
        head, tail = text[:lo - 1], text[hi:]
        region = text[lo - 1:hi]
        groups, cur = [], []
        for line in region:
            if line.strip() == "" and cur:
                groups.append(cur)
                cur = []
            else:
                cur.append(line)
        if cur:
            groups.append(cur)
        variants = [sum((list(g) for g in p), []) + [""] for p in itertools.permutations(groups)]
    else:
        raise SystemExit("need --lines A-B or --groups A-B")

    n = min(len(variants), a.limit)
    variants = variants[:n]
    d = OUT / stem
    d.mkdir(parents=True, exist_ok=True)
    jobs = []
    for i, v in enumerate(variants):
        p = d / f"v{i:03d}.c"
        p.write_text("\n".join(head + v + tail) + "\n")
        for c in comps:
            for f in flagsets:
                jobs.append((p, c, f))
    best = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs) as pool:
        futs = {pool.submit(score_one, module, stem, p, c, f): (p, c, f)
                for p, c, f in jobs}
        for fut in concurrent.futures.as_completed(futs):
            p, c, f = futs[fut]
            r = fut.result()
            r.update(path=str(p), compiler=c, flags=" ".join(f))
            best.append(r)
    best.sort(key=lambda r: (-r["pct"], r["size"] != r["tsize"], -r["reloc"]))
    for r in best[:8]:
        print(f"{r['pct']:7.2f} sz={r['size']:5d}/{r['tsize']:5d} r={r['reloc']} "
              f"{r['compiler']:10s} {r['flags']:20s} {r['path']}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
