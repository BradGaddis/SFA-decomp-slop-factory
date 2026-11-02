#!/usr/bin/env python3
"""Project-wide census of the SDK seam: unmatched units whose `.text` is a shipped SDK body.

`tools/sdk_sweep.py` builds ONE index (one compiler/flag recipe) and scans whatever modules it
is pointed at. That is correct for `main`, but every REL module was compiled with a different
memory model (`-sdata 0 -sdata2 0`) and the mbg library with the shared-save idiom off, so a
single index cannot see their bodies. This driver builds one index per flag group, keyed and
cached per flag set, and scans each module only against the index built for the flags that
module was shipped with.

Output is the same `runs` JSON the emit/close tools consume, with every hit labelled by the
flag recipe that found it. Joins are also split into per-unit records (`unit_runs`) because a
split unit is installable on its own even when its neighbours are consecutive SDK functions -
the install unit is the split unit, not the shipped translation unit.

    python3 tools/seam_census.py --json /var/tmp/w_seam/runs.json
    python3 tools/seam_census.py --groups rel --statuses asm
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import pickle
import sqlite3
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import sdk_match as S  # noqa: E402
import sdk_sweep as W  # noqa: E402

OUT = ROOT / "build" / "scratch" / "seam_census"

# module flag groups: every REL module was built with the REL memory model; mbg additionally
# with the shared-save prologue. `match.default_flags` is the source of truth.
GROUPS = {
    "main": ["-O4,p"],
    "rel": ["-O4,p", "-sdata", "0", "-sdata2", "0"],
    "mbg": ["-O4,p", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off"],
}


def group_of(module: str) -> str:
    if module == "main":
        return "main"
    if module in ("mbg0", "mbg1", "mbg2"):
        return "mbg"
    return "rel"


def cache_path(flags: list[str], compilers: list[str]) -> Path:
    tag = hashlib.sha1((" ".join(compilers) + "|" + " ".join(flags)).encode()).hexdigest()[:10]
    return OUT / f"index-{tag}.pkl"


def build_index(compilers: list[str], flags: list[str], jobs: int) -> dict[bytes, list[dict]]:
    """`sdk_match.index_sdk` with one compile per (source, compiler) in parallel.

    The serial builder is the dominant cost of a project-wide census: 183 sources times eight
    compilers. MWCC_TMP gives every worker its own wibo temp directory, which is the mode the
    build itself uses for concurrent compiles.
    """
    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_seam/wibo")
    tag = "" if not flags else "-" + hashlib.sha1(" ".join(flags).encode()).hexdigest()[:8]
    out = OUT / "obj"
    tasks = [(cc, src) for cc in compilers
             for src in sorted((ROOT / "src" / "sdk").rglob("*.c"))]

    def one(task: tuple[str, Path]) -> list[tuple[bytes, dict]]:
        cc, src = task
        obj = out / (cc.replace("/", "_") + tag) / f"{src.stem}.o"
        ok, _log = M.build(src, obj, cc, flags)
        if not ok:
            return []
        data = M.section_bytes(obj).get(".text", b"")
        rows = []
        for name, off, size in S.func_ranges(obj):
            body = data[off:off + size]
            if body:
                rows.append((body, {"file": str(src.relative_to(ROOT)), "func": name,
                                    "compiler": cc, "flags": flags}))
        return rows

    index: dict[bytes, list[dict]] = {}
    with ThreadPoolExecutor(max_workers=max(1, jobs)) as pool:
        for rows in pool.map(one, tasks):
            for body, rec in rows:
                index.setdefault(body, []).append(rec)
    return index


def load_index(compilers: list[str], flags: list[str], jobs: int = 8) -> dict[bytes, list[dict]]:
    """Compiled SDK bodies, rebuilt only when a source or the recipe moved.

    The stamp includes the compiler set, the flag list and every source's mtime/size, so a
    cached index can never be paired with a recipe it was not built for. `main`'s recipe is
    exactly `sdk_sweep`'s default, so its existing cache is reused instead of recompiling the
    same bodies a second time.
    """
    want = W.stamp(compilers, flags)
    path = cache_path(flags, compilers)
    if path.is_file():
        try:
            cached = pickle.loads(path.read_bytes())
            if cached.get("stamp") == want:
                print(f"index[{group_tag(flags)}]: {len(cached['index'])} bodies (cached)",
                      file=sys.stderr)
                return cached["index"]
        except Exception:
            pass
    if flags == ["-O4,p"] and W.CACHE.is_file():
        try:
            cached = pickle.loads(W.CACHE.read_bytes())
            if cached.get("stamp") == want:
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_bytes(pickle.dumps(cached))
                print(f"index[main]: {len(cached['index'])} bodies (reused sdk_sweep)",
                      file=sys.stderr)
                return cached["index"]
        except Exception:
            pass
    index = build_index(compilers, flags, jobs)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(pickle.dumps({"stamp": want, "index": index}))
    print(f"index[{group_tag(flags)}]: {len(index)} bodies (built)", file=sys.stderr)
    return index


def group_tag(flags: list[str]) -> str:
    if "-use_lmw_stmw" in flags:
        return "mbg"
    if "-sdata" in flags:
        return "rel"
    return "main"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--compilers", nargs="*", default=W.DEFAULT_COMPILERS)
    ap.add_argument("--groups", nargs="*", default=list(GROUPS))
    ap.add_argument("--modules", nargs="*", default=None)
    ap.add_argument("--statuses", nargs="*", default=["asm", "needs-tu"],
                    help="unit statuses to scan; '' means every unit")
    ap.add_argument("--min-run", type=int, default=1)
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--json", default=str(OUT / "runs.json"))
    args = ap.parse_args(argv)

    conn = sqlite3.connect(f"file:{ROOT / 'scratch/data/project.db'}?mode=ro", uri=True)
    all_mods = [r[0] for r in conn.execute(
        "select distinct module from unit where status in ('asm','needs-tu') order by 1")]
    mods = args.modules or all_mods
    runs: list[dict] = []
    per_scan: list[dict] = []
    for group in args.groups:
        flags = GROUPS[group]
        group_mods = [m for m in mods if group_of(m) == group]
        if not group_mods:
            continue
        index = load_index(args.compilers, flags, args.jobs)
        for module in group_mods:
            for status in args.statuses:
                got = W.scan(conn, index, module, status, args.min_run)
                for r in got:
                    # A join is only an install shape the split does not have; each member is
                    # individually a byte-identical body and is installable as its own TU.
                    for h in r:
                        runs.append({"module": module, "unit": h["unit"], "address": h["address"],
                                     "size": h["size"], "file": h["file"], "func": h["func"],
                                     "compiler": h["compiler"], "status": h["status"],
                                     "flags": flags, "alts": r[0].get("alts", [])})
                per_scan.append({"module": module, "status": status or "any",
                                 "group": group, "hits": sum(len(r) for r in got),
                                 "bytes": sum(h["size"] for r in got for h in r)})
    conn.close()
    runs.sort(key=lambda r: (-r["size"], r["module"], r["unit"]))
    report = {"scanned": per_scan,
              "hits": len(runs), "hit_bytes": sum(r["size"] for r in runs),
              "runs": [{"module": r["module"], "units": [r["unit"]], "funcs": [r["func"]],
                        "file": r["file"], "compiler": r["compiler"], "size": r["size"],
                        "address": r["address"], "status": r["status"],
                        "flags": r["flags"], "alts": r.get("alts", [])} for r in runs]}
    out = Path(args.json)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(report, indent=1) + "\n")
    by_module: dict[str, list[int]] = {}
    for r in runs:
        e = by_module.setdefault(r["module"], [0, 0])
        e[0] += 1
        e[1] += r["size"]
    print(json.dumps({"hits": report["hits"], "hit_bytes": report["hit_bytes"],
                      "by_module": {k: {"units": v[0], "bytes": v[1]}
                                    for k, v in sorted(by_module.items())}}, indent=1))
    for s in per_scan:
        if s["hits"]:
            print(f"  {s['module']:<6} {s['status']:<9} {s['group']:<5} "
                  f"{s['hits']:5d} hits {s['bytes']:7d}B")
    print(f"runs -> {out}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
