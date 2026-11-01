#!/usr/bin/env python3
"""Sweep every module and every unmatched status for byte-identical SDK functions, once.

`tools/sdk_match.py` scans one module for one status and rebuilds the SDK body index from
scratch on every call (~40 s, almost all of it recompiling the same src/sdk sources). A wave
that has to cover 20 modules times two statuses therefore pays that cost forty times, and the
default status hides most of the hits: units left in `asm` are just as provable.

This driver builds the index once, caches it on disk keyed by the compiler set and by the
mtime/size of every src/sdk source, then scans every (module, status) pair against the same
index. Output is the same runs JSON `tools/sdk_emit.py` and `tools/sdk_recipe.py` already
consume, with a `module` field added so a hit outside `main` is emitted against its own retail
object.

    python3 tools/sdk_sweep.py --json build/scratch/sdk_scan/runs.json
    python3 tools/sdk_sweep.py --modules m4 m8 --statuses asm
"""
from __future__ import annotations

import argparse
import json
import pickle
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import sdk_match as S  # noqa: E402

OUT = ROOT / "build" / "scratch" / "sdk_scan"
CACHE = OUT / "index.pkl"
DEFAULT_COMPILERS = ["GC/1.2.5n", "GC/1.0", "GC/1.3", "GC/2.6",
                     "GC/1.1", "GC/1.2.5", "GC/1.3.2", "GC/2.0"]


def sdk_sources() -> list[Path]:
    return sorted((ROOT / "src" / "sdk").rglob("*.c"))


def stamp(compilers: list[str], flags: list[str]) -> dict:
    files = {str(p.relative_to(ROOT)): [p.stat().st_mtime, p.stat().st_size]
             for p in sdk_sources()}
    return {"compilers": compilers, "flags": flags, "files": files}


def load_index(compilers: list[str], flags: list[str]) -> dict[bytes, list[dict]]:
    """Index of compiled SDK function bodies, rebuilt only when a source or the set moved.

    The flag list is part of the cache key: an index built with the default scheduler has
    different bodies from one built with `-schedule off`, and pairing a stale index with a
    new recipe is exactly the silent near-miss this lane exists to remove.
    """
    want = stamp(compilers, flags)
    if CACHE.is_file():
        try:
            cached = pickle.loads(CACHE.read_bytes())
            if cached.get("stamp") == want:
                print(f"index: {len(cached['index'])} bodies (cached)", file=sys.stderr)
                return cached["index"]
        except Exception:
            pass
    index = S.index_sdk(compilers, flags)
    CACHE.parent.mkdir(parents=True, exist_ok=True)
    CACHE.write_bytes(pickle.dumps({"stamp": want, "index": index}))
    print(f"index: {len(index)} bodies (built)", file=sys.stderr)
    return index


def modules(conn) -> list[str]:
    rows = conn.execute("select distinct module from unit where status in ('asm','needs-tu') "
                        "order by 1").fetchall()
    return [r[0] for r in rows]


def scan(conn, index, module: str, status: str, min_run: int) -> list[dict]:
    where = f"u.module='{module}'"
    if status:
        where += f" and u.status='{status}'"
    units = conn.execute(
        "select u.name, u.text_size, min(f.address) from unit u "
        "join function f on f.module=u.module and f.unit=u.name "
        f"where {where} group by u.name order by 3").fetchall()
    order: dict[tuple[str, str], int] = {}
    hits: list[dict] = []
    for name, size, addr in units:
        if not addr:
            continue
        retail = M.unit_paths(module, name)["retail"]
        if not retail.is_file():
            continue
        data = M.section_bytes(retail).get(".text", b"")
        for cand in index.get(data, []):
            key = (cand["file"], cand["func"])
            if key not in order:
                src = ROOT / cand["file"]
                body = src.read_text(errors="replace") if src.is_file() else ""
                order[key] = body.find(cand["func"])
            hits.append({"module": module, "unit": name, "address": addr, "size": size,
                         "bytes": len(data), "file": cand["file"], "func": cand["func"],
                         "compiler": cand["compiler"], "func_index": order[key],
                         "status": status or "any",
                         # Byte-identical bodies are common in the SDK (identical callbacks,
                         # stubs, getters). Any of them compiles to the same .text, but only the
                         # one the shipped unit was built from has the right *symbol references*
                         # - a self-reference in CARDErase.c's EraseCallback is the next unit's
                         # function in CARDWrite.c's. Keep the alternates so the emitter can try
                         # each one instead of failing the unit on its first alphabetically
                         # matching source.
                         "alts": [{"file": c["file"], "func": c["func"], "compiler": c["compiler"]}
                                  for c in index[data][:8]]})
            break
    return [r for r in S.contiguous_runs(hits) if len(r) >= min_run]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--compilers", nargs="*", default=DEFAULT_COMPILERS)
    ap.add_argument("--modules", nargs="*", default=None)
    ap.add_argument("--statuses", nargs="*", default=["asm", "needs-tu"],
                    help="unit statuses to scan; '' means every unit")
    ap.add_argument("--min-run", type=int, default=1)
    ap.add_argument("--flags", default="-O4,p",
                    help="compiler flags for the index (retail's SDK recipe is "
                         "'-O4,p -schedule off')")
    ap.add_argument("--json", default=str(OUT / "runs.json"))
    args = ap.parse_args(argv)

    flags = args.flags.split()
    index = load_index(args.compilers, flags)
    conn = sqlite3.connect(f"file:{ROOT / 'scratch/data/project.db'}?mode=ro", uri=True)
    mods = args.modules or modules(conn)

    runs: list[dict] = []
    per_scan = []
    for module in mods:
        for status in args.statuses:
            got = scan(conn, index, module, status, args.min_run)
            per_scan.append({"module": module, "status": status or "any",
                             "hits": sum(len(r) for r in got),
                             "bytes": sum(h["size"] for r in got for h in r)})
            runs.extend(got)
    conn.close()

    runs.sort(key=lambda r: sum(h["size"] for h in r), reverse=True)
    report = {
        "scanned": per_scan,
        "hits": sum(s["hits"] for s in per_scan),
        "hit_bytes": sum(s["bytes"] for s in per_scan),
        "runs": [{"module": r[0]["module"], "units": [h["unit"] for h in r],
                  "funcs": [h["func"] for h in r], "file": r[0]["file"],
                  "compiler": r[0]["compiler"], "size": sum(h["size"] for h in r),
                  "address": r[0]["address"], "status": r[0]["status"],
                  "flags": r[0].get("flags", flags),
                  "alts": [{"file": h["file"], "func": h["func"], "compiler": h["compiler"],
                            "flags": h.get("flags", [])} for h in r]} for r in runs],
    }
    out = Path(args.json)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(report, indent=1) + "\n")
    print(json.dumps({"hits": report["hits"], "hit_bytes": report["hit_bytes"],
                      "runs": len(report["runs"]),
                      "singles": sum(1 for r in report["runs"] if len(r["units"]) == 1),
                      "joins": sum(1 for r in report["runs"] if len(r["units"]) > 1)}, indent=1))
    for s in per_scan:
        if s["hits"]:
            print(f"  {s['module']:<6} {s['status']:<9} {s['hits']:5d} hits {s['bytes']:7d}B")
    print(f"runs -> {out}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
