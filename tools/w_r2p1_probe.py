#!/usr/bin/env python3
"""Compile one candidate source against one unit across compilers and flag sets.

    python3 tools/w_r2p1_probe.py m4:fn_8_2BD4 /var/tmp/w_r2p1/src/x.c
    python3 tools/w_r2p1_probe.py m4:fn_8_2BD4 x.c --compilers GC/2.6,GC/1.3 \
        --flagsets "-O4,p|-O4,p -opt nopropagation"

Prints one line per (compiler, flagset): pct, byte size, differing word count, and
the registered recipe first. Sorted by pct/hit-size so the best recipe is line 1.
`--diff` prints the word blame of the best. Nothing is written outside /var/tmp.
"""
from __future__ import annotations

import argparse
import concurrent.futures
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DEFAULT_FLAGSETS = [
    "-O4,p",
    "-O4,p -opt nopropagation",
    "-O4,p -opt nopeephole",
    "-O4,p -opt nocse",
    "-O4,s",
    "-O3,p",
    "-O2,p",
    "-O1,p",
    "-O4,p -schedule off",
    "-O4,p -fp_contract off",
    "-O4,p -Cpp_exceptions on",
    "-O4,p -Cpp_exceptions off",
]

PROBE = Path("/var/tmp/w_r2p1/probe")


def config(unit: str) -> tuple[str | None, list[str] | None]:
    conf = ROOT / "config" / "GF7E01"
    wj = json.loads((conf / "unit_mw.json").read_text())
    fj = json.loads((conf / "unit_flags.json").read_text())
    return (wj.get(unit) or wj.get(unit.split(":", 1)[1]),
            fj.get(unit) or fj.get(unit.split(":", 1)[1]))


def one(module: str, stem: str, src: Path, compiler: str, flags: list[str]) -> dict:
    tag = re.sub(r"[^A-Za-z0-9]+", "_", compiler + "_" + " ".join(flags))
    obj = PROBE / f"{stem}__{tag}.o"
    full = M.with_module_flags(module, flags)
    ok, log = M.build(src, obj, compiler, full)
    if not ok:
        return {"compiler": compiler, "flags": " ".join(flags), "pct": 0.0,
                "size": 0, "diff": 99, "error": log[-200:]}
    r = M.score(module, stem, obj)
    tb = M.section_bytes(M.unit_paths(module, stem)["retail"]).get(".text", b"")
    cb = M.section_bytes(obj).get(".text", b"")
    diff = sum(1 for i in range(0, min(len(tb), len(cb)), 4)
               if tb[i:i + 4] != cb[i:i + 4])
    return {"compiler": compiler, "flags": " ".join(flags), "pct": r["pct"],
            "size": len(cb), "tsize": len(tb), "diff": diff,
            "reloc": r.get("reloc_equal"), "obj": str(obj)}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("src")
    ap.add_argument("--compilers", default="")
    ap.add_argument("--flagsets", default="")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--all", action="store_true", help="every installed compiler")
    ap.add_argument("--diff", action="store_true")
    a = ap.parse_args(argv)

    module, _, stem = a.unit.rpartition(":")
    if not stem:
        module, stem = "main", a.unit
    src = Path(a.src)

    comps = [c.strip() for c in a.compilers.split(",") if c.strip()]
    if a.all or not comps:
        comps = sorted(str(p.parent.relative_to(M.COMPILERS))
                       for p in Path(M.COMPILERS).rglob("mwcceppc.exe"))
    flagsets = [s.strip() for s in a.flagsets.split("|") if s.strip()] or DEFAULT_FLAGSETS

    combos: list[tuple[str, list[str]]] = []
    reg = config(a.unit)
    if reg[0] and reg[1]:
        combos.append((reg[0], list(reg[1])))
    for f in flagsets:
        fl = f.split()
        for c in comps:
            if (c, fl) not in combos:
                combos.append((c, fl))

    res = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs) as pool:
        futs = [pool.submit(one, module, stem, src, c, f) for c, f in combos]
        for f in concurrent.futures.as_completed(futs):
            res.append(f.result())
    res.sort(key=lambda r: (-r["pct"], r["diff"], r["size"]))
    for r in res[:14]:
        print(f"{r['pct']:7.2f}  sz={r['size']:5d}/{r['tsize']:5d}  d={r['diff']:3d}  "
              f"{r['compiler']:10s} {r['flags']}"
              + (f"  ERR {r['error'].strip().splitlines()[-1][:60]}" if r.get("error") else ""))
    if a.diff and res:
        import subprocess
        subprocess.run([sys.executable, str(ROOT / "tools" / "insn_diff.py"),
                        a.unit, res[0]["obj"], "--blame"],
                       cwd=str(ROOT), check=False)
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
