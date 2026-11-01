#!/usr/bin/env python3
"""Find unmatched units that are byte-for-byte a shipped SDK function, and the runs around them.

The retail image contains the Dolphin SDK built from its own sources, and this repository carries
that source tree. So a large class of units does not need reconstructing at all: compile the SDK
source, index each function's bytes, and look the unit's retail `.text` up in the index. A hit is a
proof (identical bytes at identical length), not a guess.

Chains matter more than single hits: a retail object usually holds several consecutive functions
of one SDK file, so a contiguous run of units is one joined translation unit.

    python3 tools/sdk_match.py                      # default compilers, all modules
    python3 tools/sdk_match.py --module main --min-run 2
    python3 tools/sdk_match.py --json build/scratch/sdk_scan/runs.json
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

OUT = ROOT / "build" / "scratch" / "sdk_scan"


def func_ranges(obj: Path) -> list[tuple[str, int, int]]:
    """[(name, offset, size)] for defined function symbols, in address order."""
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


def index_sdk(compilers: list[str], flags: list[str] | None = None) -> dict[bytes, list[dict]]:
    """body bytes -> sources that produce them (one compile per file per compiler).

    `flags` are appended to the project's base flag set. They matter because the SDK in
    this image was built with `-schedule off` (EXIGetID is byte-exact only under it), so
    an index built with the default scheduler does not contain the retail bodies at all.
    The object path carries a digest of the flag list, so a cached index for one recipe
    can never be paired with objects from another.
    """
    flags = list(flags or [])
    tag = "" if not flags else "-" + hashlib.sha1(" ".join(flags).encode()).hexdigest()[:8]
    index: dict[bytes, list[dict]] = {}
    OUT.mkdir(parents=True, exist_ok=True)
    for cc in compilers:
        for src in sorted((ROOT / "src" / "sdk").rglob("*.c")):
            obj = OUT / "obj" / (cc.replace("/", "_") + tag) / f"{src.stem}.o"
            ok, _log = M.build(src, obj, cc, flags)
            if not ok:
                continue
            data = M.section_bytes(obj).get(".text", b"")
            for name, off, size in func_ranges(obj):
                body = data[off:off + size]
                if body:
                    index.setdefault(body, []).append(
                        {"file": str(src.relative_to(ROOT)), "func": name,
                         "compiler": cc, "flags": flags})
    return index


def contiguous_runs(items: list[dict]) -> list[list[dict]]:
    """Maximal chains of hits that are adjacent in the image and consecutive in one SDK file."""
    items = sorted(items, key=lambda h: h["address"])
    runs, cur = [], []
    for hit in items:
        if cur:
            last = cur[-1]
            adjacent = last["address"] + last["size"] == hit["address"]
            same_file = last["file"] == hit["file"]
            ordered = last["func_index"] + 1 == hit["func_index"]
            same_recipe = last.get("flags") == hit.get("flags")
            if adjacent and same_file and ordered and same_recipe:
                cur.append(hit)
                continue
            runs.append(cur)
        cur = [hit]
    if cur:
        runs.append(cur)
    return [r for r in runs if r]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--compilers", nargs="*", default=["GC/1.2.5n", "GC/1.0", "GC/1.3"])
    ap.add_argument("--module", default="main")
    ap.add_argument("--status", default="needs-tu",
                    help="unit status to scan (default needs-tu; use '' for every unmatched unit)")
    ap.add_argument("--min-run", type=int, default=1)
    ap.add_argument("--flags", default="-O4,p",
                    help="extra compiler flags for the index (retail's SDK recipe is "
                         "'-O4,p -schedule off')")
    ap.add_argument("--json", default=str(OUT / "runs.json"))
    args = ap.parse_args(argv)

    flags = args.flags.split()
    index = index_sdk(args.compilers, flags)
    print(f"{len(index)} distinct function bodies compiled from src/sdk", file=sys.stderr)

    conn = sqlite3.connect(f"file:{ROOT / 'scratch/data/project.db'}?mode=ro", uri=True)
    where = f"u.module='{args.module}'"
    if args.status:
        where += f" and u.status='{args.status}'"
    units = conn.execute(
        "select u.name, u.text_size, min(f.address) from unit u "
        "join function f on f.module=u.module and f.unit=u.name "
        f"where {where} group by u.name order by 3").fetchall()
    conn.close()

    # function order inside each SDK file, so a run can be checked for consecutiveness
    order: dict[tuple[str, str], int] = {}
    hits: list[dict] = []
    for name, size, addr in units:
        if not addr:
            continue
        data = M.section_bytes(M.unit_paths(args.module, name)["retail"]).get(".text", b"")
        for cand in index.get(data, []):
            key = (cand["file"], cand["func"])
            if key not in order:
                src = ROOT / cand["file"]
                body = src.read_text(errors="replace") if src.is_file() else ""
                order[key] = body.find(cand["func"])
            hits.append({"unit": name, "address": addr, "size": size, "bytes": len(data),
                         "file": cand["file"], "func": cand["func"],
                         "compiler": cand["compiler"], "func_index": order[key],
                         "flags": cand.get("flags", [])})
            break

    runs = contiguous_runs(hits)
    runs.sort(key=lambda r: sum(h["size"] for h in r), reverse=True)
    report = {
        "scanned": len(units),
        "hits": len(hits),
        "hit_bytes": sum(h["size"] for h in hits),
        "runs": [{"units": [h["unit"] for h in r],
                  "funcs": [h["func"] for h in r],
                  "file": r[0]["file"],
                  "compiler": r[0]["compiler"],
                  "flags": r[0].get("flags", []),
                  "size": sum(h["size"] for h in r),
                  "address": r[0]["address"]} for r in runs if len(r) >= args.min_run],
    }
    out = Path(args.json)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(report, indent=1) + "\n")
    print(json.dumps({k: report[k] for k in ("scanned", "hits", "hit_bytes")}, indent=1))
    for r in report["runs"][:25]:
        kind = "join " if len(r["units"]) > 1 else "single"
        print(f"  {kind} {r['size']:5d}B {len(r['units'])}u  {r['file']:<34} "
              f"{r['compiler']:<10} {r['units'][0]}")
    print(f"{len(report['runs'])} run(s) -> {out}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
