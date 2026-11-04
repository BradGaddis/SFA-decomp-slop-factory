#!/usr/bin/env python3
"""w_blob2_lift.py - m2c-lift every unit of the current free-host family.

Reads the inventory JSON, lifts each unit's retail asm to C with the project's
own m2c invocation, and writes one candidate per unit so the bench can measure
what a lift alone already reproduces.

    python3 tools/w_blob2_lift.py --out /var/tmp/w_blob2/lift --jobs 3
"""
from __future__ import annotations

import argparse
import json
import os
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402


def one(job):
    module, unit, out = job
    dst = Path(out) / f"{unit}.c"
    if dst.is_file() and dst.stat().st_size:
        return unit, "cached"
    try:
        M.lift(module, unit, dst)
    except SystemExit as exc:
        return unit, f"fail {exc}"
    except Exception as exc:  # noqa: BLE001
        return unit, f"error {exc}"
    return unit, "ok" if dst.is_file() and dst.stat().st_size else "empty"


FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0", "-Cpp_exceptions", "off"]


def fix(job):
    """Make a lift compile: m2c's inferred pointer types are not assignment compatible."""
    module, unit, out, tmp = job
    src = Path(out) / f"{unit}.c"
    obj = Path(tmp) / f"{unit}.o"
    ok, _log = M.build(src, obj, "GC/1.3", FLAGS)
    if ok:
        return unit, "compiles"
    try:
        text = M.autofix_compile(src.read_text(), "GC/1.3", FLAGS, rounds=40,
                                 work=Path(tmp) / f"fix_{unit}")
    except Exception as exc:  # noqa: BLE001
        return unit, f"autofix error {exc}"
    src.write_text(text)
    ok2, log2 = M.build(src, obj, "GC/1.3", FLAGS)
    return unit, "fixed" if ok2 else f"still broken: {log2.strip().splitlines()[-1][:80]}"


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--inv", default="/var/tmp/w_blob2/inventory.json")
    ap.add_argument("--out", default="/var/tmp/w_blob2/lift")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--fix", action="store_true")
    ap.add_argument("--tmp", default="/var/tmp/w_blob2/tmp")
    a = ap.parse_args()
    inv = json.loads(Path(a.inv).read_text())
    units = sorted(inv["info"])
    Path(a.out).mkdir(parents=True, exist_ok=True)
    jobs = [(inv["module"], u, a.out) for u in units]
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        res = list(ex.map(one, jobs))
    bad = [(u, s) for u, s in res if not s.startswith(("ok", "cached"))]
    for u, s in bad:
        print(f"{u}: {s}")
    print(f"lifted {len(res) - len(bad)}/{len(res)} -> {a.out}")
    if a.fix:
        tmp = a.tmp
        Path(tmp).mkdir(parents=True, exist_ok=True)
        fjobs = [(inv["module"], u, a.out, tmp) for u in units]
        with ThreadPoolExecutor(max_workers=a.jobs) as ex:
            fres = list(ex.map(fix, fjobs))
        nfix = sum(1 for _, s in fres if s in ("compiles", "fixed"))
        for u, s in fres:
            if s not in ("compiles", "fixed"):
                print(f"{u}: {s}")
        print(f"compiling {nfix}/{len(fres)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
