#!/usr/bin/env python3
"""Match an unmatched unit whose retail .text is a *run of consecutive functions* from one
shipped SDK source, under the recipe that reproduces this game's SDK build.

`tools/sdk_sweep.py` keys its index on a single function body and looks a unit up by its whole
.text, so a unit that covers several functions of one translation unit can never hit. The split
slices the image, not the SDK sources, and many units are exactly such tails (e.g. dvd/fstload.c's
`cb` + `__fstLoad`). This indexes every contiguous run of one compiled source instead.

The second difference is the recipe. `-schedule off` reproduces retail's instruction order for
SDK code in this image (EXIGetID is byte-exact only with it), and the sweep's fixed flag list
never tried it, so units that are otherwise identical were reported as near-misses.

    python3 tools/sdk_run_sweep.py --module main --min-bytes 512 --max-bytes 2048 \\
        --json /var/tmp/w/runs.json
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import sdk_match as S  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "build" / "scratch" / "sdk_runs"
FLAGS = ["-O4,p", "-schedule", "off"]


def sdk_sources() -> list[Path]:
    return sorted((ROOT / "src" / "sdk").rglob("*.c"))


def index_source(src: Path, compiler: str, lo: int, hi: int) -> list[dict]:
    obj = OUT / "obj" / compiler.replace("/", "_") / f"{src.stem}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, _log = M.build(src, obj, compiler, FLAGS)
    if not ok:
        return []
    data = M.section_bytes(obj).get(".text", b"")
    funcs = S.func_ranges(obj)
    out: list[dict] = []
    for i, (_, off, size) in enumerate(funcs):
        total = 0
        names = []
        for j in range(i, len(funcs)):
            total += funcs[j][2]
            names.append(funcs[j][0])
            if total > hi:
                break
            if total >= lo:
                out.append({"file": str(src.relative_to(ROOT)), "funcs": list(names),
                            "compiler": compiler, "bytes": total,
                            "body": data[off:off + total]})
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="main")
    ap.add_argument("--min-bytes", type=int, default=512)
    ap.add_argument("--max-bytes", type=int, default=2048)
    ap.add_argument("--compilers", nargs="*", default=["GC/1.2.5n", "GC/1.0", "GC/1.3"])
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--json", default=str(OUT / "runs.json"))
    a = ap.parse_args(argv)

    srcs = sdk_sources()
    print(f"{len(srcs)} SDK sources", flush=True)
    index: dict[bytes, list[dict]] = {}
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        def work(src):
            rows = []
            for cc in a.compilers:
                rows += index_source(src, cc, a.min_bytes, a.max_bytes)
            return rows
        for rows in ex.map(work, srcs):
            for r in rows:
                body = r.pop("body")
                index.setdefault(body, []).append(r)

    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    units = conn.execute(
        "select unit from queue where module=? and bytes between ? and ? and blocker!='jumptable'",
        (a.module, a.min_bytes, a.max_bytes)).fetchall()
    conn.close()
    hits = []
    for (unit,) in units:
        data = M.section_bytes(M.unit_paths(a.module, unit)["retail"]).get(".text", b"")
        for cand in index.get(data, []):
            hits.append({"module": a.module, "unit": unit, "file": cand["file"],
                         "funcs": cand["funcs"], "compiler": cand["compiler"],
                         "bytes": len(data)})
            break
    report = {"units": len(units), "indexed": len(index), "hits": hits,
              "hit_bytes": sum(h["bytes"] for h in hits)}
    out = Path(a.json)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(report, indent=1) + "\n")
    print(f"{len(units)} units, {len(index)} distinct bodies, {len(hits)} hits "
          f"({report['hit_bytes']} bytes)", flush=True)
    for h in hits[:40]:
        print(f"  {h['bytes']:5d}B {h['unit']:24s} {h['file']} {' '.join(h['funcs'][:3])}"
              f"{' ...' if len(h['funcs']) > 3 else ''} [{h['compiler']}]", flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
