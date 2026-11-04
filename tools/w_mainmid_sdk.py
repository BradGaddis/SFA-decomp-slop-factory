#!/usr/bin/env python3
"""Index every *run* of function bodies compiled from src/sdk and look up main units.

A retail unit is often not one SDK function but a contiguous run of them (dtk carves at
symbol boundaries, not source boundaries), so indexing single bodies misses the multi-
function units.  This indexes windows of 1..N consecutive functions per object, then looks
up the whole retail `.text` of each unit.  A hit is a proof: identical bytes and identical
length, no guessing.

    python3 tools/w_mainmid_sdk.py --band 1024 4095
    python3 tools/w_mainmid_sdk.py --unit main:OSReset
    python3 tools/w_mainmid_sdk.py --recipes broad --json /var/tmp/w_mainmid/sdk_hits.json
"""
from __future__ import annotations

import argparse
import hashlib
import json
import sqlite3
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

OUT = Path("/var/tmp/w_mainmid/sdkidx")

NARROW = [
    ([], "GC/1.3"),
    ([], "GC/1.2.5n"),
    ([], "GC/1.0"),
    (["-schedule", "off"], "GC/1.2.5n"),
    (["-schedule", "off"], "GC/1.0"),
    (["-schedule", "off"], "GC/1.3"),
    (["-opt", "noloop"], "GC/1.2.5n"),
    (["-schedule", "off", "-opt", "noloop"], "GC/1.2.5n"),
]

BROAD = NARROW + [
    ([], "GC/1.1"),
    ([], "GC/1.1p1"),
    ([], "GC/1.3.2"),
    ([], "GC/2.0"),
    ([], "GC/2.6"),
    ([], "GC/3.0a3"),
    (["-schedule", "off"], "GC/1.1"),
    (["-schedule", "off"], "GC/1.3.2"),
    (["-schedule", "off"], "GC/2.0"),
    (["-inline", "off"], "GC/1.2.5n"),
    (["-use_lmw_stmw", "off"], "GC/1.2.5n"),
    (["-schedule", "off", "-use_lmw_stmw", "off"], "GC/1.2.5n"),
]

MAXF = 8


def func_ranges(obj: Path) -> list[tuple[str, int, int]]:
    out = subprocess.run([str(M.BIN / "powerpc-eabi-nm"), "-S", "--defined-only", str(obj)],
                         capture_output=True, text=True).stdout
    rows = []
    for line in out.splitlines():
        parts = line.split()
        if len(parts) != 4:
            continue
        _addr, size, typ, name = parts
        if typ not in ("T", "t"):
            continue
        rows.append((name, int(_addr, 16), int(size, 16)))
    rows.sort(key=lambda r: r[1])
    return rows


def build_index(recipes) -> tuple[dict[bytes, list[dict]], int]:
    index: dict[bytes, list[dict]] = {}
    sources = sorted((ROOT / "src" / "sdk").rglob("*.c"))
    nblob = 0
    for flags, cc in recipes:
        tag = hashlib.sha1((" ".join(flags) + "|" + cc).encode()).hexdigest()[:8]
        for src in sources:
            obj = OUT / "obj" / tag / f"{src.stem}.o"
            obj.parent.mkdir(parents=True, exist_ok=True)
            fail = obj.with_suffix(".fail")
            if fail.is_file():
                continue
            if not obj.is_file():
                ok, _log = M.build(src, obj, cc, flags)
                if not ok:
                    fail.touch()
                    continue
            data = M.section_bytes(obj).get(".text", b"")
            ranges = [r for r in func_ranges(obj) if r[2]]
            for i in range(len(ranges)):
                acc = b""
                for j in range(i, min(i + MAXF, len(ranges))):
                    acc += data[ranges[j][1]:ranges[j][1] + ranges[j][2]]
                    nblob += 1
                    index.setdefault(acc, []).append(
                        {"file": str(src.relative_to(ROOT)), "func": ranges[i][0],
                         "nfunc": j - i + 1, "compiler": cc, "flags": flags})
    return index, nblob


def slice_units(band, free_only: bool) -> list[tuple[str, int]]:
    conn = sqlite3.connect(f"file:{ROOT / 'scratch/data/project.db'}?mode=ro", uri=True)
    rows = conn.execute(
        "select name, text_size from unit where module='main' and status!='matched' "
        "and text_size between ? and ? order by text_size desc", band).fetchall()
    conn.close()
    if free_only:
        sys.path.insert(0, str(ROOT / "tools"))
        import importlib.util
        spec = importlib.util.spec_from_file_location("pu", ROOT / "tools" / "pending_units.py")
        pu = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(pu)
        d = pu.collect()
        skip = set(d["backlog"]) | set(d["installed"])
        rows = [r for r in rows if f"main:{r[0]}" not in skip]
    return rows


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--band", nargs=2, type=int, default=[1024, 4095])
    ap.add_argument("--unit", default="")
    ap.add_argument("--recipes", default="narrow", choices=["narrow", "broad"])
    ap.add_argument("--free-only", action="store_true")
    ap.add_argument("--json", default="")
    a = ap.parse_args(argv)
    recipes = BROAD if a.recipes == "broad" else NARROW
    index, nblob = build_index(recipes)
    print(f"index: {len(index)} distinct runs from {nblob} windows", file=sys.stderr)
    if a.unit:
        module, _, name = a.unit.rpartition(":")
        module = module or "main"
        data = M.section_bytes(M.unit_paths(module, name)["retail"]).get(".text", b"")
        hits = index.get(data, [])
        print(f"{a.unit}: {len(data)} B -> {len(hits)} hit(s)")
        for h in hits:
            print("  ", h)
        return 0
    hits = []
    total = 0
    units = slice_units(a.band, a.free_only)
    for name, size in units:
        total += size
        data = M.section_bytes(M.unit_paths("main", name)["retail"]).get(".text", b"")
        for h in index.get(data, []):
            hits.append({"unit": name, "bytes": len(data), **h})
    best: dict[str, dict] = {}
    for h in hits:
        if h["unit"] not in best:
            best[h["unit"]] = h
    print(f"slice {a.band[0]}..{a.band[1]}: {len(units)} units, {total} B, "
          f"{len(best)} exact SDK hit(s), {sum(h['bytes'] for h in best.values())} B")
    for h in sorted(best.values(), key=lambda x: -x["bytes"]):
        print(f"  {h['bytes']:5d}  {h['unit']:<28} {h['file']:<40} {h['func']:<28} "
              f"x{h['nfunc']} {h['compiler']} {' '.join(h['flags'])}")
    if a.json:
        Path(a.json).parent.mkdir(parents=True, exist_ok=True)
        Path(a.json).write_text(json.dumps(hits, indent=1) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
