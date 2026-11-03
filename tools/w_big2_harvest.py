#!/usr/bin/env python3
"""w_big2_harvest: score every prior-wave candidate source that names a unit in
this wave's slice.  A wave that starts from zero re-derives what is already on
disk; 18k .c files under /var/tmp and 80k under /tmp/opencode are prior work.

The match is on the unit's address token (the hex suffix of the dtk name) and on
the module prefix, because the same body appears as `fn_19_51A4.c`,
`mbg0__fn_19_51A4.c`, `51a4.c`, and `h3.c` in a per-unit directory.

    python3 tools/w_big2_harvest.py --jobs 4 --keep 6 \\
        --json /var/tmp/w_big2/harvest.json
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sqlite3
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

SEARCH = ["/var/tmp", "/tmp/opencode"]


def units(min_size: int = 2048, skip: tuple[str, ...] = ("m4",)) -> list[tuple[str, str, int]]:
    con = sqlite3.connect(f"file:{ROOT/'scratch/data/project.db'}?mode=ro", uri=True)
    out = [(m, n, s) for m, n, s in con.execute(
        "select module,name,text_size from unit where status!='matched' and"
        " text_size>=? and kind='code'", (min_size,)) if m not in skip]
    con.close()
    return out


def index() -> dict[str, list[str]]:
    """address token -> candidate .c paths, newest first."""
    bytok: dict[str, list[tuple[float, str]]] = {}
    for base in SEARCH:
        for dirpath, dirnames, filenames in os.walk(base):
            depth = dirpath[len(base):].count(os.sep)
            if depth >= 3:
                dirnames[:] = []
            dirnames[:] = [d for d in dirnames if d not in ("perm", ".git", "obj")]
            for fn in filenames:
                if not fn.endswith(".c"):
                    continue
                m = re.search(r"([0-9A-Fa-f]{3,6})", fn)
                if not m:
                    continue
                p = os.path.join(dirpath, fn)
                try:
                    mt = os.stat(p).st_mtime
                except OSError:
                    continue
                bytok.setdefault(m.group(1).upper(), []).append((mt, p))
    return {k: [p for _, p in sorted(v, reverse=True)] for k, v in bytok.items()}


def token(unit: str) -> str:
    m = re.search(r"([0-9A-Fa-f]{2,})$", unit)
    if m:
        return m.group(1).upper()
    m = re.search(r"([0-9A-Fa-f]{3,6})$", unit)
    return m.group(1).upper() if m else unit.upper()


def try_one(job) -> dict:
    module, unit, size, cands = job
    import match as M  # noqa: PLC0415
    work = Path("/var/tmp/w_big2/harvest")
    work.mkdir(parents=True, exist_ok=True)
    retail = M.unit_paths(module, unit)["retail"]
    b = M.section_bytes(Path(retail)).get(".text") or b""
    flags = M.with_module_flags(module, ["-O4,p"])
    best = None
    tried = 0
    for src in cands:
        for comp in ("GC/1.3", "GC/2.6"):
            obj = work / f"{module}__{unit}.{tried}.o"
            ok, log = M.build(Path(src), obj, comp, flags)
            tried += 1
            if not ok:
                continue
            a = M.section_bytes(obj).get(".text") or b""
            d = [i for i in range(0, min(len(a), len(b)), 4) if a[i:i + 4] != b[i:i + 4]]
            n = len(d) + abs(len(a) - len(b)) // 4
            rec = {"src": src, "comp": comp, "diff": n, "size": len(a),
                   "retail": len(b), "first": [hex(x) for x in d[:4]]}
            if best is None or n < best["diff"]:
                best = rec
            if n == 0:
                break
        if best and best["diff"] == 0:
            break
    return {"unit": f"{module}:{unit}", "bytes": size, "tried": tried,
            "best": best}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--keep", type=int, default=6)
    ap.add_argument("--min-size", type=int, default=2048)
    ap.add_argument("--json", default="/var/tmp/w_big2/harvest.json")
    args = ap.parse_args(argv)
    idx = index()
    jobs = []
    for module, unit, size in units(args.min_size):
        tok = token(unit.split("_")[-1])
        cands = idx.get(tok, [])[:args.keep]
        if cands:
            jobs.append((module, unit, size, cands))
    print(f"{len(jobs)} units have candidate sources; indexing done")
    out = []
    with ProcessPoolExecutor(max_workers=args.jobs) as ex:
        for i, r in enumerate(ex.map(try_one, jobs)):
            out.append(r)
            if i % 20 == 0:
                print(f"  {i}/{len(jobs)}", flush=True)
    out.sort(key=lambda r: (r["best"]["diff"] if r["best"] else 10 ** 9))
    Path(args.json).write_text(json.dumps(out, indent=1))
    print(f"\n{'unit':34s} {'B':>6s} {'diff':>5s} source")
    for r in out[:40]:
        b = r["best"]
        if not b:
            print(f"{r['unit']:34s} {r['bytes']:6d} {'--':>5s} (no candidate compiled)")
            continue
        print(f"{r['unit']:34s} {r['bytes']:6d} {b['diff']:5d} {b['comp']} {b['src']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
