#!/usr/bin/env python3
"""Re-score every candidate source left behind by earlier waves against the current tree.

Waves write hundreds of attempts under /tmp and /var/tmp; most are near misses, but the
tree keeps changing (new compilers, new post steps, new metric fixes), so a source that
lost last week can win today. This walks all previous candidates, scores them the way the
build would - including the jump-table and pool retargets - and reports the ones that are
now exact.

    python3 tools/prevsrc_sweep.py --limit 400 --jobs 10
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import subprocess
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
VERSION = "GF7E01"
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "build" / "scratch" / "prevsrc"
SEARCH_ROOTS = [Path("/var/tmp"), Path("/tmp")]
MODULES = ("m2", "m3", "m4", "m5", "m6", "m7", "m8", "m9", "m10",
           "mb01a", "mb01b", "mb02", "mb05", "mb10a", "mbg0", "mbg1", "mbg2")


def unmatched() -> dict[str, str]:
    conn = sqlite3.connect(DB)
    out = {}
    for module, unit in conn.execute("SELECT module, unit FROM queue"):
        out[unit] = module
    return out


def candidates(units: dict[str, str]) -> dict[str, list[Path]]:
    found: dict[str, list[Path]] = {}
    for root in SEARCH_ROOTS:
        if not root.is_dir():
            continue
        for path in root.rglob("*"):
            if path.suffix.lower() not in (".c", ".cp"):
                continue
            stem = path.stem
            if stem in units:
                found.setdefault(stem, []).append(path)
                continue
            for module in MODULES:
                prefix = module + "_"
                if stem.startswith(prefix) and stem[len(prefix):] in units:
                    found.setdefault(stem[len(prefix):], []).append(path)
                    break
    return {k: v[:4] for k, v in found.items()}


def one(job: tuple[str, str, list[str]]) -> dict | None:
    unit, module, sources = job
    OUT.mkdir(parents=True, exist_ok=True)
    base_flags = ["-O4,p"]
    if module != "main":
        base_flags += ["-sdata", "0", "-sdata2", "0"]
    compilers = ["GC/1.3", "GC/2.6", "GC/1.2.5n", "GC/1.3.2"]
    retail = M.unit_paths(module, unit)["retail"]
    for i, src_name in enumerate(sources):
        src = Path(src_name)
        if not src.is_file():
            continue
        obj = OUT / f"{module}_{unit}_{i}.o"
        for comp in compilers:
            # Same bar as install: retry with exceptions on when retail owns extab,
            # otherwise a section-diff candidate is scored as a relocation miss.
            ok, _log, _used = M.build_like_install(src, obj, comp, base_flags, retail)
            if not ok:
                continue
            for tool in ("jumptable_sym.py", "pool_sym.py"):
                path = ROOT / "tools" / tool
                if path.is_file():
                    subprocess.run([sys.executable, str(path), str(obj), str(retail)],
                                   capture_output=True, check=False)
            r = M.score(module, unit, obj)
            if r.get("ok") and r.get("pct") == 100.0 and r.get("reloc_equal") \
                    and not r.get("extra_sections"):
                return {"unit": f"{module}:{unit}" if module != "main" else unit,
                        "src": str(src), "compiler": comp, "flags": base_flags}
    return None


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--limit", type=int, default=200)
    ap.add_argument("--jobs", type=int, default=10)
    ap.add_argument("--manifest", default=str(OUT / "manifest.json"))
    args = ap.parse_args(argv)
    units = unmatched()
    found = candidates(units)
    jobs = [(u, units[u], paths) for u, paths in list(found.items())[: args.limit]]
    if not jobs:
        print("no previous sources for unmatched units")
        return 0
    hits: list[dict] = []
    with ProcessPoolExecutor(max_workers=args.jobs) as pool:
        for res in pool.map(one, jobs, chunksize=1):
            if res:
                hits.append(res)
                print(f"  hit {res['unit']} {res['compiler']} {' '.join(res['flags'])}")
    Path(args.manifest).parent.mkdir(parents=True, exist_ok=True)
    Path(args.manifest).write_text(json.dumps(hits, indent=1) + "\n")
    print(f"{len(hits)} exact of {len(jobs)} units with previous sources")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
