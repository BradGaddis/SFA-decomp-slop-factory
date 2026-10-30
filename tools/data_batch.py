#!/usr/bin/env python3
"""Generate, compile and score data-unit reconstructions in bulk.

Every data unit is fully specified by dtk's split asm, so tools/data_gen.py can transcribe
it. This runs that transcription over the unmatched data units, compiles each one, applies
the same post steps the build uses, and keeps only the ones that score exactly.

    python3 tools/data_batch.py --limit 200 --jobs 10
    python3 tools/data_batch.py --module main --limit 50
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
VERSION = "GF7E01"
sys.path.insert(0, str(ROOT / "tools"))

import data_gen  # noqa: E402
import match as M  # noqa: E402

OUT = ROOT / "build" / "scratch" / "datagen"
DATA_SUFFIX = ("_data", "_rodata", "_sdata", "_sdata2", "_bss", "_sbss", "_sbss2")


def candidates(module: str | None) -> list[tuple[str, str, int]]:
    cfg = json.loads((ROOT / "build" / VERSION / "config.json").read_text())
    mods = [("main", cfg)] + [(m["name"], m) for m in cfg["modules"]]
    have = set()
    for f in (ROOT / "src" / VERSION).rglob("*.c"):
        parent = f.parent.name
        have.add(("main" if parent == "GF7E01" else parent, f.stem))
    out = []
    for name, mod in mods:
        if module and name != module:
            continue
        for u in mod["units"]:
            unit = u["name"]
            if (name, unit) in have:
                continue
            if not unit.startswith("auto_0") or not unit.endswith(DATA_SUFFIX):
                continue
            if not u.get("data_size"):
                continue
            out.append((name, unit, u["data_size"]))
    out.sort(key=lambda x: x[2])
    return out


def one(job: tuple[str, str, int]) -> dict | None:
    module, unit, _size = job
    text, problems = data_gen.generate(module, unit)
    if text is None:
        return None
    OUT.mkdir(parents=True, exist_ok=True)
    src = OUT / f"{module}_{unit}.c"
    src.write_text(text)
    obj = OUT / f"{module}_{unit}.o"
    for comp, flags in (("GC/1.3", ["-O4,p"]), ("GC/2.6", ["-O4,p"]),
                        ("GC/1.3", ["-O4,p", "-sdata", "0"])):
        ok, _log = M.build(src, obj, comp, flags)
        if not ok:
            continue
        tool = ROOT / "tools" / "data_fix.py"
        if tool.is_file():
            subprocess.run([sys.executable, str(tool), str(obj), unit],
                           capture_output=True, check=False)
        r = M.score(module, unit, obj)
        if r.get("ok") and r.get("pct") == 100.0 and not r.get("extra_sections"):
            return {"unit": f"{module}:{unit}" if module != "main" else unit,
                    "src": str(src), "compiler": comp, "flags": flags}
    return None


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module")
    ap.add_argument("--limit", type=int, default=100)
    ap.add_argument("--jobs", type=int, default=10)
    ap.add_argument("--manifest", default=str(OUT / "manifest.json"))
    args = ap.parse_args(argv)
    jobs = candidates(args.module)[: args.limit]
    if not jobs:
        print("no data units to generate")
        return 0
    hits: list[dict] = []
    with ProcessPoolExecutor(max_workers=args.jobs) as pool:
        for res in pool.map(one, jobs, chunksize=1):
            if res:
                hits.append(res)
    Path(args.manifest).parent.mkdir(parents=True, exist_ok=True)
    Path(args.manifest).write_text(json.dumps(hits, indent=1) + "\n")
    print(f"{len(hits)} exact of {len(jobs)} generated ({100.0 * len(hits) / len(jobs):.1f}%)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
