#!/usr/bin/env python3
"""Price one joined-TU source under many compilers/flag sets, in parallel.

A reconstructed translation unit has one compiler and one flag set for every
member, but each member's standalone recipe is a *hint*, not the answer: the same
body can be byte-exact under a different level once the pool is shared. Sweeping
is therefore the cheapest search in this lane - three compiles in flight cost
less than one hand edit - so it is a tool, not a ritual.

    python3 tools/w_tu2_sweep.py --source tu.c \
        --units main:a,main:b --space default
    python3 tools/w_tu2_sweep.py --source tu.c --units m8:a,m8:b --space wide

Prints, best first: total matched words, per-member exact count, compiler, flags.
Exits 0 when some recipe makes every member byte-exact.
"""
from __future__ import annotations

import argparse
import json
import os
import sys
import threading
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

OUT = ROOT / "build" / "scratch" / "tujoin" / "wsweep"
LOCK = threading.Lock()

COMPILERS = ["GC/2.6", "GC/1.2.5n", "GC/1.3", "GC/1.0", "GC/1.3.2"]


def spaces(name: str) -> list[tuple[str, list[str]]]:
    """(compiler, extra-flags) pairs to try."""
    out = []
    ex = ["-Cpp_exceptions", "on"]
    if name == "default":
        levels = ["-O4,p", "-O3,p", "-O2,p"]
        for c in COMPILERS[:3]:
            for lv in levels:
                out.append((c, [lv, *ex]))
    elif name == "wide":
        levels = ["-O4,p", "-O3,p", "-O2,p", "-O4,s", "-O3,s", "-O2,s", "-O1,p"]
        for c in COMPILERS:
            for lv in levels:
                out.append((c, [lv, *ex]))
    elif name == "opt":
        for lv in ["-O4,p", "-O3,p", "-O2,p", "-O4,s", "-O3,s", "-O2,s"]:
            out.append(("", [lv, *ex]))
    elif name == "noexc":
        for c in COMPILERS[:3]:
            for lv in ["-O4,p", "-O2,p"]:
                out.append((c, [lv, "-Cpp_exceptions", "off"]))
    else:
        raise SystemExit(f"unknown space {name}")
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--source", required=True)
    ap.add_argument("--units", required=True)
    ap.add_argument("--space", default="default")
    ap.add_argument("--compiler", default="", help="pin the compiler")
    ap.add_argument("--flags", default="", help="pin the flags (skips the sweep)")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--show", type=int, default=6)
    a = ap.parse_args(argv)
    src = Path(a.source)
    units = [u if ":" in u else f"main:{u}" for u in a.units.split(",")]
    module = units[0].rpartition(":")[0] or "main"
    stems = [u.rpartition(":")[2] for u in units]
    texts = [M.section_bytes(M.unit_paths(module, s)["retail"]).get(".text", b"")
             for s in stems]
    want = b"".join(texts)
    todo = ([(a.compiler or "GC/2.6", a.flags.split())] if a.compiler
            else spaces(a.space))
    tmp_root = "/var/tmp/w_tu2/mwcctmp"
    os.makedirs(tmp_root, exist_ok=True)
    OUT.mkdir(parents=True, exist_ok=True)
    # module addressing mode / stmw idiom: appended unless already chosen
    resolved = []
    for i, (c, fl) in enumerate(todo):
        resolved.append((c, M.with_module_flags(module, fl), i))

    def work(item):
        c, fl, i = item
        obj = OUT / f"{module}__{stems[0]}_{i}.o"
        ok, log = M.build(src, obj, c, fl)
        if not ok:
            return (0.0, 0, 0, c, " ".join(fl), (log or "")[-120:])
        got = M.section_bytes(obj).get(".text", b"")
        n = sum(1 for x, y in zip(got, want) if x == y)
        pct = 100.0 * n / max(1, len(want))
        exact, off = 0, 0
        for t in texts:
            if got[off:off + len(t)] == t:
                exact += 1
            off += len(t)
        note = ""
        if len(got) != len(want):
            note = f"size {len(got)} vs {len(want)}"
        return (pct, exact, -abs(len(got) - len(want)), c, " ".join(fl), note)

    res = []
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        for r in ex.map(work, resolved):
            res.append(r)
    res.sort(reverse=True)
    for pct, exact, _d, c, fl, note in res[:a.show]:
        print(f"{pct:7.2f}%  {exact}/{len(stems)} exact  {c:11s} {fl}  {note}")
    best = res[0]
    if best[1] == len(stems):
        print(f"FULL MATCH: {best[3]} {best[4]}")
        return 0
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
