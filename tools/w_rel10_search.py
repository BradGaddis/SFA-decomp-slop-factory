#!/usr/bin/env python3
"""w_rel10_search.py - find the (compiler, flags) a unit was really built with.

A near-miss body is not a body problem: the same source under one of the 20 shipped GC
compilers, or one -opt switch away, can be byte-exact. This sweeps the compiler set
against a small flag lattice and ranks by sequence alignment, so the answer is a single
exact pair or a ranked shortlist of what still differs.

    python3 tools/w_rel10_search.py --unit m4:fn_8_5884 --source /var/tmp/w_hosts/cand2/fn_8_5884.cp
    python3 tools/w_rel10_search.py --unit m4:x --source s.c --fast     # fewer flag sets
"""
from __future__ import annotations

import argparse
import difflib
import os
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

TMP = Path(os.environ.get("MWCC_TMP", "/var/tmp/w_rel10/tmp"))

BASE = [
    "-O4,p",
    "-O4,s",
    "-O3,p",
    "-O3",
    "-O2,p",
    "-O2",
    "-O1",
    "-O4,p -opt nocse",
    "-O4,p -opt nopropagation",
    "-O4,p -opt nocse -opt nopropagation",
    "-O4,p -opt nopeephole",
    "-O4,p -opt noschedule",
    "-O4,p -opt nodeadcode",
    "-O4,p -opt nolifetimes",
    "-O4,p -inline off",
    "-O4,p -schedule off",
]


def words(b: bytes) -> list[bytes]:
    return [b[i:i + 4] for i in range(0, len(b) - len(b) % 4, 4)]


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--source", required=True)
    ap.add_argument("--jobs", type=int, default=10)
    ap.add_argument("--top", type=int, default=10)
    ap.add_argument("--fast", action="store_true")
    a = ap.parse_args()

    module, _, name = a.unit.rpartition(":")
    if not name:
        module, name = "main", a.unit
    retail = M.unit_paths(module, name)["retail"]
    rw = words(M.section_bytes(retail).get(".text", b""))
    comps = sorted(p.name for p in M.COMPILERS.glob("GC/*"))
    sets = BASE[:6] if a.fast else BASE
    jobs = [(f"GC/{c}", s) for c in comps for s in sets]
    src = Path(a.source)
    outdir = TMP / "search" / f"{module}_{name}"
    outdir.mkdir(parents=True, exist_ok=True)

    def run(j):
        comp, fl = j
        flags = M.with_module_flags(module, fl.split())
        obj = outdir / (comp.replace("/", "_") + fl.replace(" ", "_").replace(",", "") + ".o")
        ok, log, used = M.build_like_install(src, obj, comp, flags, retail)
        if not ok:
            return None
        cw = words(M.section_bytes(obj).get(".text", b""))
        sm = difflib.SequenceMatcher(a=rw, b=cw, autojunk=False)
        edits = sum(max(i2 - i1, j2 - j1) for t, i1, i2, j1, j2 in sm.get_opcodes() if t != "equal")
        pct = 100.0 * sum(1 for x, y in zip(rw, cw) if x == y) / max(len(rw), 1)
        return {"comp": comp, "flags": fl, "edits": edits, "pct": pct, "words": len(cw),
                "exact": edits == 0 and len(cw) == len(rw), "obj": str(obj)}

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        res = [r for r in ex.map(run, jobs) if r]
    res.sort(key=lambda r: (r["edits"], -r["pct"]))
    print(f"{a.unit} retail {len(rw)}w, {len(res)} builds")
    for r in res[:a.top]:
        mark = "*" if r["exact"] else " "
        print(f" {mark} {r['edits']:4d}ed {r['pct']:6.2f}% {r['words']:4d}w {r['comp']:12s} {r['flags']}")
    for r in res:
        if r["exact"]:
            reloc = M.relocations(retail) == M.relocations(Path(r["obj"]))
            print(f"EXACT {r['comp']} {r['flags']} reloc={reloc} {r['obj']}")
            return 0 if reloc else 1
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
