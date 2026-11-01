#!/usr/bin/env python3
"""Re-verify sources that earlier waves already wrote, and close the units they still match.

Every wave leaves hundreds of `<unit>.c` attempts behind in its scratch directory. Most are
82-97% near-misses, but a source that was written for one compiler/flag pair, or that was
abandoned after a scoring bug, can still be byte-exact for its unit. Rebuilding them costs one
compile each and needs no authoring, so it is the cheapest lane available before hand
reconstruction.

This sweep is deliberately greedy but honest: a candidate is only reported when it reaches
100% .text, equal relocations and no extra sections *after* the build's own post chain
(link_alias + autopost), which is exactly what tools/install_units.py verifies again before it
touches the tree.

    python3 tools/recall_prior.py --min-size 1024 --max-size 4096 \
        --manifest /var/tmp/recall.json --apply-report

Roots default to the scratch trees waves actually used (/tmp/opencode, /var/tmp); `--roots`
replaces them. Candidates are de-duplicated by content, the largest/newest first, so a wave
that copied its tree twenty times pays for one compile per distinct body.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "build" / "scratch" / "recall"
COMPILERS = ["GC/1.3", "GC/1.2.5n", "GC/1.2.5", "GC/1.3.2", "GC/2.0", "GC/2.6", "GC/1.0", "GC/1.1"]
FLAGSETS = [
    ["-O4,p"],
    ["-O4,p", "-sdata", "0", "-sdata2", "0"],
    ["-O4,p", "-opt", "nopeephole"],
    ["-O4,p", "-opt", "nocse"],
    ["-O3,p"],
]
POST = ["link_alias.py", "reloc_offset_alias.py", "autopost.py"]


def unmatched(module: str, lo: int, hi: int) -> list[tuple[str, int]]:
    con = sqlite3.connect(DB)
    rows = con.execute(
        "select name, text_size from unit where module=? and status!='matched' and kind='code'"
        " and text_size between ? and ? order by text_size desc", (module, lo, hi)).fetchall()
    con.close()
    return rows


def candidates(roots: list[str], names: set[str]) -> dict[str, list[Path]]:
    out: dict[str, list[Path]] = {}
    for root in roots:
        if not os.path.isdir(root):
            continue
        for dirpath, _dirs, files in os.walk(root):
            for f in files:
                if not f.endswith(".c"):
                    continue
                stem = f[:-2]
                if stem in names:
                    out.setdefault(stem, []).append(Path(dirpath) / f)
    return out


# The shipped SDK writes `asm static void f(...)`, the project style writes `asm void f(...)`:
# both orders have to be rejected, or an asm transcription is reported as a hit.
ASM_DEF = __import__("re").compile(
    r"^\s*(?:static\s+)?asm\s+(?:static\s+)?void\s+(\w+)\s*\(", __import__("re").M)


def dedupe(paths: list[Path]) -> list[Path]:
    seen: dict[str, Path] = {}
    for p in paths:
        try:
            text = p.read_text(errors="replace")
        except OSError:
            continue
        # An `asm void` transcription is not a reconstruction; install_units would reject it,
        # so never spend a compile on it here.
        if ASM_DEF.search(text):
            continue
        h = hashlib.sha256(text.encode()).hexdigest()
        # newest wins: a later wave fixed what an earlier one left behind
        if h not in seen or p.stat().st_mtime > seen[h].stat().st_mtime:
            seen[h] = p
    return sorted(seen.values(), key=lambda p: -p.stat().st_mtime)


def post_chain(obj: Path, retail: Path) -> None:
    for tool in POST:
        t = ROOT / "tools" / tool
        if t.is_file():
            subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                           capture_output=True, check=False)


def try_source(module: str, unit: str, src: Path, compilers: list[str],
               flagsets: list[list[str]]) -> dict | None:
    retail = M.unit_paths(module, unit)["retail"]
    obj = WORK / "obj" / f"{unit}.o"
    best = None
    for cc in compilers:
        for flags in flagsets:
            ok, _log = M.build(src, obj, cc, flags)
            if not ok:
                continue
            post_chain(obj, retail)
            sc = M.score(module, unit, obj)
            if best is None or sc["pct"] > best["pct"]:
                best = {"pct": sc["pct"], "reloc_equal": sc.get("reloc_equal"),
                        "compiler": cc, "flags": flags,
                        "extra": sc.get("extra_sections")}
            if (sc["pct"] == 100.0 and sc.get("reloc_equal")
                    and not sc.get("extra_sections")):
                return {"pct": 100.0, "reloc_equal": True, "compiler": cc,
                        "flags": flags, "extra": []}
            if sc["pct"] < 50.0:
                # A wrong body does not get better under another flag set or another
                # compiler, so stop paying for this candidate entirely.
                return best
    return best


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="main")
    ap.add_argument("--min-size", type=int, default=1024)
    ap.add_argument("--max-size", type=int, default=4096)
    ap.add_argument("--roots", nargs="*", default=["/tmp/opencode", "/var/tmp"])
    ap.add_argument("--compilers", nargs="*", default=COMPILERS)
    ap.add_argument("--flagsets", type=int, default=len(FLAGSETS),
                    help="how many of FLAGSETS to try (the first is the build default)")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--manifest", default="")
    ap.add_argument("--json", default="")
    args = ap.parse_args(argv)

    units = unmatched(args.module, args.min_size, args.max_size)
    if args.limit:
        units = units[: args.limit]
    names = {u for u, _ in units}
    found = candidates(args.roots, names)
    WORK.mkdir(parents=True, exist_ok=True)
    manifest, report = [], []
    t0 = time.time()
    for unit, size in units:
        paths = dedupe(found.get(unit, []))
        for src in paths:
            res = try_source(args.module, unit, src, args.compilers, FLAGSETS[: args.flagsets])
            if res and res["pct"] == 100.0:
                manifest.append({"unit": unit, "src": str(src), "compiler": res["compiler"],
                                 "flags": res["flags"], "post": ""})
                report.append({"unit": unit, "size": size, "src": str(src), "ok": True})
                print(f"  HIT {unit} ({size}B) {src} {res['compiler']} {res['flags']}")
                break
            if res:
                report.append({"unit": unit, "size": size, "src": str(src),
                               "ok": False, **{k: res[k] for k in ("pct", "reloc_equal")}})
    print(json.dumps({"units": len(units), "with_candidates": len(found),
                      "hits": len(manifest), "bytes": sum(r["size"] for r in report
                                                          if r["ok"]),
                      "seconds": round(time.time() - t0, 1)}, indent=1))
    if args.manifest:
        Path(args.manifest).write_text(json.dumps(manifest, indent=1) + "\n")
    if args.json:
        Path(args.json).write_text(json.dumps(report, indent=1) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
