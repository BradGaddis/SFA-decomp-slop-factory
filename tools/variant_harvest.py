#!/usr/bin/env python3
"""Score prior bodies that are named after a unit plus a suffix, not the unit itself.

`tools/prior_harvest.py` keys a candidate file on its whole stem, so it only sees
`fn_8017D290.c`. Waves that kept several drafts of one function wrote
`fn_8017D290_rep.c`, `fn_8017D290_f.c`, `fn_8017D290_v2.c`, and a wave that named a
body after the function it was *thinking* about wrote `v_deref.c`; none of those were
ever scored against the unit they belong to. On the 513-2048 B band of `main` that is
17,585 files across 551 units that no prior re-measure ever looked at.

A stem belongs to a unit when the stem is the unit name, or starts with it and the
next character is a separator (`_`, `-`, `.`, `@`, `~`). Bodies are deduplicated by
content, compiled across a cheap compiler cascade, and only the survivors of the
cascade pay for the full matrix.

    python3 tools/variant_harvest.py --reach /var/tmp/w_hand2/reach.json \\
        --manifest /var/tmp/w_hand2/var.json --jobs 20
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

WORK = ROOT / "build" / "scratch" / "variant"
SUFFIXES = (".draft", ".c", ".cp")
SEPARATORS = ("_", "-", ".", "@", "~", "+", "#")
CASCADE = ["GC/1.3", "GC/1.2.5n", "GC/2.6", "GC/1.0"]
FLAGSETS = [
    ["-O4,p"],
    ["-O4,p", "-sdata", "0", "-sdata2", "0"],
    ["-O4,p", "-opt", "nopeephole"],
    ["-O4,p", "-use_lmw_stmw", "off"],
    ["-O3,p"],
]
COMPILERS = [f"GC/{v}" for v in
             ("1.0", "1.1", "1.1p1", "1.2.5", "1.2.5n", "1.3", "1.3.2", "1.3.2r",
              "2.0", "2.0p1", "2.5", "2.6", "2.7", "3.0a3", "3.0a3.2", "3.0a3.3",
              "3.0a3.4", "3.0a3p1", "3.0a5", "3.0a5.2")]


def stem_of(name: str) -> str:
    for suf in SUFFIXES:
        if name.endswith(suf):
            return name[: -len(suf)]
    return name


def collect(roots: list[str], names: list[str]) -> dict[str, list[Path]]:
    """unit -> candidate paths whose stem is that unit or the unit plus a suffix."""
    by_len = sorted(names, key=len, reverse=True)
    out: dict[str, list[Path]] = {n: [] for n in names}
    for root in roots:
        if not Path(root).is_dir():
            continue
        for dirpath, dirs, files in os.walk(root):
            dirs[:] = [d for d in dirs
                       if d not in ("obj", "__pycache__", "src", "repo", ".git")]
            for f in files:
                if not (f.endswith(".c") or f.endswith(".cp") or f.endswith(".c.draft")):
                    continue
                stem = stem_of(f)
                hit = None
                for n in by_len:
                    if stem == n:
                        hit = n
                        break
                    if stem.startswith(n) and stem[len(n)] in SEPARATORS:
                        hit = n
                        break
                if hit:
                    if stem != hit:  # prior_harvest already owns the exact-name case
                        out[hit].append(Path(dirpath) / f)
    return {k: v for k, v in out.items() if v}


def dedupe(paths: list[Path]) -> list[Path]:
    seen: dict[str, Path] = {}
    for p in paths:
        try:
            data = p.read_bytes()
        except OSError:
            continue
        seen.setdefault(hashlib.sha256(data).hexdigest(), p)
    return list(seen.values())


def has_extab(retail: Path) -> bool:
    try:
        out = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(retail)]).stdout
    except Exception:  # noqa: BLE001 - no section list just means "no extab"
        return False
    return bool(re.search(r"\]\s+extab\s", out))


def full_matrix(unit: str, retail: Path, src: Path, obj: Path, extab: bool,
                starting: float) -> dict:
    best = {"pct": starting}
    for cc in COMPILERS:
        for fl in FLAGSETS[:2]:
            flags = fl + (["-Cpp_exceptions", "on"] if extab else [])
            ok, _ = M.build(src, obj, cc, flags)
            if not ok:
                continue
            sc = M.score("main", unit, obj, retail)
            if sc["pct"] > best["pct"]:
                best = {"pct": sc["pct"], "compiler": cc, "flags": flags,
                        "reloc_equal": sc["reloc_equal"], "extra": sc["extra_sections"]}
            if sc["pct"] == 100.0 and sc["reloc_equal"] and not sc["extra_sections"]:
                best.update({"hit": True})
                return best
    return best


def one(unit: str, name: str, srcs: list[Path], jobs_compilers: list[str]) -> dict:
    retail = M.unit_paths("main", name)["retail"]
    obj = WORK / "obj" / f"main__{name}.o"
    extab = has_extab(retail)
    best = {"unit": unit, "pct": 0.0, "hit": False}
    for src in srcs:
        top = 0.0
        for cc in jobs_compilers:
            flags = ["-O4,p"] + (["-Cpp_exceptions", "on"] if extab else [])
            ok, _ = M.build(src, obj, cc, flags)
            if not ok:
                continue
            sc = M.score("main", name, obj, retail)
            if sc["pct"] == 100.0 and sc["reloc_equal"] and not sc["extra_sections"]:
                return {"unit": unit, "name": name, "pct": 100.0, "hit": True,
                        "src": str(src), "compiler": cc, "flags": flags,
                        "reloc_equal": True, "extra": []}
            if sc["pct"] > top:
                top = sc["pct"]
        if top > best["pct"]:
            best = {"unit": unit, "name": name, "pct": top, "hit": False,
                    "src": str(src), "compiler": jobs_compilers[-1]}
        if top >= 95.0:
            deep = full_matrix(unit, retail, src, obj, extab, top)
            if deep.get("hit"):
                return {"unit": unit, "name": name, "pct": 100.0, "hit": True,
                        "src": str(src), "compiler": deep["compiler"],
                        "flags": deep["flags"], "reloc_equal": True, "extra": []}
            if deep["pct"] > best["pct"]:
                best.update(deep)
    return best


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--reach", default="/var/tmp/w_hand2/reach.json")
    ap.add_argument("--roots", nargs="*", default=["/tmp/opencode", "/var/tmp"])
    ap.add_argument("--module", default="main")
    ap.add_argument("--jobs", type=int, default=20)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--per-unit", type=int, default=12,
                    help="cap distinct bodies scored per unit (all are deduped)")
    ap.add_argument("--manifest", default="")
    ap.add_argument("--json", default="")
    a = ap.parse_args(argv)

    reach = [r for r in json.loads(Path(a.reach).read_text())["reachable"]
             if r["module"] == a.module]
    names = [r["name"] for r in reach]
    unit_of = {r["name"]: r["unit"] for r in reach}
    found = collect(a.roots, names)
    WORK.mkdir(parents=True, exist_ok=True)
    (WORK / "obj").mkdir(parents=True, exist_ok=True)
    todo = [(unit_of[n], n, dedupe(v)[: a.per_unit]) for n, v in found.items()]
    todo = [t for t in todo if t[2]]
    if a.limit:
        todo = todo[: a.limit]
    print(f"{len(names)} units, {len(todo)} with suffix-named bodies, "
          f"{sum(len(t[2]) for t in todo)} distinct bodies")
    t0 = time.time()
    hits = []
    report = []

    def work(item):
        return one(item[0], item[1], item[2], CASCADE)

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        for res in ex.map(work, todo):
            report.append(res)
            if res["hit"]:
                hits.append(res)
                print(f"  HIT {res['unit']} {res['compiler']} {' '.join(res['flags'])}"
                      f" <- {res['src']}")
    print(f"{len(hits)} hits, {round(time.time() - t0, 1)}s")
    report.sort(key=lambda r: -r["pct"])
    for r in report[:20]:
        print(f"  {r['pct']:6.2f} {r['unit']:28s} {r.get('src','')}")
    if a.json:
        Path(a.json).write_text(json.dumps(report, indent=1) + "\n")
    if a.manifest:
        man = [{"unit": h["name"], "src": h["src"], "compiler": h["compiler"],
                "flags": ["-Iinclude", "-Iinclude/libc", "-Isrc", *h["flags"]],
                "post": ""} for h in hits]
        Path(a.manifest).write_text(json.dumps(man, indent=1) + "\n")
    return 0 if hits else 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
