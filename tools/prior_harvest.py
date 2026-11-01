#!/usr/bin/env python3
"""Re-score every prior wave's candidate source against the reachable REL units.

Previous waves name their attempts four different ways (`fn_19_3538.c`,
`mbg0_fn_19_3538.c`, `mbg0__fn_19_3538.c`, `...c.draft`) and `tools/recall_prior.py`
only recognises the first, so hundreds of finished bodies were never re-measured.
This lane matches all four spellings, keeps the newest distinct body per unit, and
scores it across the full CodeWarrior matrix, reporting only what the install path
would accept (text equal, relocations equal, no extra sections).

    python3 tools/prior_harvest.py --reach /var/tmp/w_rel5/reach.json \
        --manifest /var/tmp/w_rel5/harvest.json [--module mbg0] [--jobs 12]
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

WORK = ROOT / "build" / "scratch" / "harvest"
POST = ["link_alias.py", "reloc_offset_alias.py", "autopost.py"]
COMPILERS = [f"GC/{v}" for v in
             ("1.0", "1.1", "1.1p1", "1.2.5", "1.2.5n", "1.3", "1.3.2", "1.3.2r",
              "2.0", "2.0p1", "2.5", "2.6", "2.7", "3.0a3", "3.0a3.2", "3.0a3.3",
              "3.0a3.4", "3.0a3p1", "3.0a5", "3.0a5.2")]
FLAGSETS = [
    ["-O4,p"],
    ["-O4,p", "-sdata", "0", "-sdata2", "0"],
    ["-O4,p", "-opt", "nopeephole"],
    ["-O4,p", "-use_lmw_stmw", "off"],
    ["-O3,p"],
    ["-O2,p"],
]
ASM_DEF = re.compile(r"^\s*(?:static\s+)?asm\s+(?:static\s+)?void\s+(\w+)\s*\(", re.M)


def name_keys(path: Path) -> list[str]:
    """Every unit stem a candidate file could be talking about."""
    n = path.name
    for suf in (".draft", ".c", ".cp"):
        if n.endswith(suf):
            n = n[: -len(suf)]
            break
    keys = [n]
    m = re.match(r"^(m[0-9a-z]+?)__?(.+)$", n)
    if m:
        keys.append(m.group(2))
    return keys


def collect(roots: list[str], wanted: dict[str, str]) -> dict[str, list[Path]]:
    """unit key -> candidate paths (newest first)."""
    out: dict[str, list[Path]] = {}
    for root in roots:
        if not Path(root).is_dir():
            continue
        for dirpath, dirs, files in os.walk(root):
            dirs[:] = [d for d in dirs if d not in ("obj", "__pycache__", "src")]
            for f in files:
                if not (f.endswith(".c") or f.endswith(".cp") or f.endswith(".c.draft")):
                    continue
                p = Path(dirpath) / f
                for k in name_keys(p):
                    if k in wanted:
                        out.setdefault(k, []).append(p)
                        break
    for k in out:
        out[k].sort(key=lambda p: -p.stat().st_mtime)
    return out


def dedupe(paths: list[Path]) -> list[Path]:
    seen: dict[str, Path] = {}
    for p in paths:
        try:
            text = p.read_text(errors="replace")
        except OSError:
            continue
        if ASM_DEF.search(text):
            continue
        h = hashlib.sha256(text.encode()).hexdigest()
        if h not in seen:
            seen[h] = p
    return list(seen.values())


def post_chain(obj: Path, retail: Path) -> None:
    for tool in POST:
        t = ROOT / "tools" / tool
        if t.is_file():
            subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                           capture_output=True, check=False)


def try_unit(module: str, unit: str, srcs: list[Path], retail: Path,
             compilers: list[str], flagsets: list[list[str]]) -> dict:
    best = {"unit": f"{module}:{unit}", "pct": 0.0, "hit": False}
    obj = WORK / "obj" / f"{module}__{unit}.o"
    for src in srcs[:6]:
        for cc in compilers:
            for flags in flagsets:
                ok, _log = M.build(src, obj, cc, flags)
                if not ok:
                    continue
                post_chain(obj, retail)
                sc = M.score(module, unit, obj, retail)
                if sc["pct"] > best["pct"]:
                    best = {"unit": f"{module}:{unit}", "pct": sc["pct"],
                            "hit": False, "src": str(src), "compiler": cc,
                            "flags": flags, "reloc_equal": sc["reloc_equal"],
                            "extra": sc["extra_sections"]}
                if sc["pct"] == 100.0 and sc["reloc_equal"] and not sc["extra_sections"]:
                    best.update({"hit": True, "src": str(src), "compiler": cc,
                                 "flags": flags, "reloc_equal": True, "extra": []})
                    return best
                if sc["pct"] < 40.0:
                    break
    return best


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--reach", default="/var/tmp/w_rel5/reach.json")
    ap.add_argument("--roots", nargs="*",
                    default=["/var/tmp", "/tmp/opencode"])
    ap.add_argument("--module", default="")
    ap.add_argument("--manifest", default="")
    ap.add_argument("--json", default="")
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--compilers", nargs="*", default=COMPILERS)
    ap.add_argument("--flagsets", type=int, default=len(FLAGSETS))
    a = ap.parse_args(argv)

    reach = json.loads(Path(a.reach).read_text())["reachable"]
    rows = [r for r in reach if not a.module or r["module"] == a.module]
    wanted = {r["name"]: r["unit"] for r in rows}
    found = collect(a.roots, wanted)
    WORK.mkdir(parents=True, exist_ok=True)
    (WORK / "obj").mkdir(parents=True, exist_ok=True)
    todo = [(r, dedupe(found.get(r["name"], []))) for r in rows]
    todo = [(r, s) for r, s in todo if s]
    if a.limit:
        todo = todo[: a.limit]
    print(f"{len(rows)} reachable units, {len(todo)} with prior candidates")
    t0 = time.time()
    manifest, report = [], []

    def work(item):
        r, srcs = item
        return try_unit(r["module"], r["name"], srcs,
                        Path(r["module"]) and M.unit_paths(r["module"], r["name"])["retail"],
                        a.compilers, FLAGSETS[: a.flagsets])

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        for res in ex.map(work, todo):
            report.append(res)
            if res["hit"]:
                manifest.append({"unit": res["unit"], "src": res["src"],
                                 "compiler": res["compiler"], "flags": res["flags"],
                                 "post": ""})
                print(f"  HIT {res['unit']} {res['compiler']} {' '.join(res['flags'])}")
    report.sort(key=lambda x: -x["pct"])
    print(f"{len(manifest)} hits, {round(time.time() - t0, 1)}s")
    for r in report[:15]:
        print(f"  {r['pct']:6.2f} {r['unit']:24s} {r.get('compiler','')} "
              f"{' '.join(r.get('flags', []))} reloc={r.get('reloc_equal')}")
    if a.manifest:
        Path(a.manifest).write_text(json.dumps(manifest, indent=1) + "\n")
    if a.json:
        Path(a.json).write_text(json.dumps(report, indent=1) + "\n")
    return 0 if manifest else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
