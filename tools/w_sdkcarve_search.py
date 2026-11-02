#!/usr/bin/env python3
"""Measure how far the SDK-carve lever reaches: index every shipped SDK function body
and look up every unmatched retail unit's `.text`, in every module.

`w_sdkcarve.py` needs the unit to be *named* after the SDK symbol.  This measures the
other half of the same idea: a unit whose symbol was stripped (`fn_801585F8`) still
matches when its bytes equal a compiled SDK function's bytes exactly.  Nothing is
carved here; this is the census that says how many more units the lever is worth.

    python3 tools/w_sdkcarve_search.py
    python3 tools/w_sdkcarve_search.py --module main --json /var/tmp/w_sdkcarve/search.json
"""
from __future__ import annotations

import argparse
import hashlib
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

SDK = ROOT / "src" / "sdk"
DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "build" / "scratch" / "w_sdkcarve_idx"

RECIPES = [
    ("GC/1.2.5n", ["-O4,p"]),
    ("GC/1.2.5n", ["-O4,p", "-DDEBUG"]),
]


def func_ranges(obj: Path) -> list[tuple[str, int, int]]:
    out = M.run([str(M.BIN / "powerpc-eabi-nm"), "-S", "--defined-only", str(obj)]).stdout
    rows = []
    for line in out.splitlines():
        p = line.split()
        if len(p) != 4 or p[2] not in ("T", "t"):
            continue
        rows.append((p[3], int(p[0], 16), int(p[1], 16)))
    return [r for r in rows if r[2]]


def build_index(jobs: int) -> dict[bytes, list[dict]]:
    from concurrent.futures import ThreadPoolExecutor
    srcs = sorted(SDK.rglob("*.c"))
    jobspec = [(s, cc, tuple(fl)) for cc, fl in RECIPES for s in srcs]

    def one(spec):
        src, cc, fl = spec
        tag = hashlib.sha1(" ".join(fl).encode()).hexdigest()[:8]
        obj = OUT / cc.replace("/", "_") / tag / (src.stem + ".o")
        ok, _ = M.build(src, obj, cc, list(fl))
        return src, cc, list(fl), obj if ok else None

    index: dict[bytes, list[dict]] = {}
    with ThreadPoolExecutor(max_workers=jobs) as pool:
        for src, cc, fl, obj in pool.map(one, jobspec):
            if obj is None or not obj.is_file():
                continue
            data = M.section_bytes(obj).get(".text", b"")
            for name, off, size in func_ranges(obj):
                body = data[off:off + size]
                if body:
                    index.setdefault(body, []).append(
                        {"file": str(src.relative_to(ROOT)), "func": name,
                         "compiler": cc, "flags": fl})
    return index


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--json", default="/var/tmp/w_sdkcarve/search.json")
    a = ap.parse_args(argv)
    index = build_index(a.jobs)
    print(f"{len(index)} distinct SDK function bodies", file=sys.stderr)
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    q = ("select u.module,u.name,u.text_size,min(f.address) from unit u "
         "join function f on f.module=u.module and f.unit=u.name "
         "where u.status!='matched'" + (" and u.module=?" if a.module else "") +
         " group by u.module,u.name order by 4")
    units = conn.execute(q, ((a.module,) if a.module else ())).fetchall()
    conn.close()
    hits, bymod = [], {}
    for module, name, size, _addr in units:
        try:
            retail = M.section_bytes(M.unit_paths(module, name)["retail"]).get(".text", b"")
        except Exception:  # noqa: BLE001
            continue
        if not retail:
            continue
        for cand in index.get(retail, []):
            hits.append({"module": module, "unit": name, "bytes": len(retail), **cand})
            bymod.setdefault(module, [0, 0])
            bymod[module][0] += 1
            bymod[module][1] += len(retail)
            break
    print(f"{len(hits)} unmatched units are byte-identical to a shipped SDK function, "
          f"{sum(h['bytes'] for h in hits)} B")
    for m, (n, b) in sorted(bymod.items(), key=lambda kv: -kv[1][1]):
        print(f"  {m:6} {n:5} units {b:8} B")
    Path(a.json).write_text(json.dumps(hits, indent=1) + "\n")
    print(f"-> {a.json}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
