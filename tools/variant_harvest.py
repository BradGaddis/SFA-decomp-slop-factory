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
content, staged under a short basename (mwcc truncates a source basename at 63
characters and *silently* produces no object at 66+), and scored through exactly the
chain `install_units.verify` uses -- `match.build_like_install` plus the build's own
post steps -- over the same compiler/flag matrix as `prior_harvest`.

Discovery is the only thing this lane adds; everything after it is prior_harvest's
`try_unit`, so a body found here is found by the same soundness rules, and every
measured score lands in the same sqlite tables (`wide_score`, `wide_hit`, `wide_unit`).

    python3 tools/variant_harvest.py --reach /var/tmp/w_wide2/reach.json \\
        --module main --out /var/tmp/w_wide2/obj --jobs 8 \\
        --db scratch/data/project.db --manifest /var/tmp/w_wide2/var_main.json
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import prior_harvest as PH  # noqa: E402

SUFFIXES = (".draft", ".c", ".cp")
SEPARATORS = ("_", "-", ".", "@", "~", "+", "#")
PROBE_COMPILERS = ["GC/1.0", "GC/1.2.5n", "GC/1.3", "GC/2.6", "GC/2.7", "GC/3.0a3"]


def stem_of(name: str) -> str:
    for suf in SUFFIXES:
        if name.endswith(suf):
            return name[: -len(suf)]
    return name


def collect(roots: list[str], names: list[str]) -> dict[str, list[Path]]:
    """unit -> candidate paths whose stem is that unit plus a suffix.

    The prefix test is a separator scan, not a scan over every unit name: with 2,302
    units and 458,794 candidate files the naive form is a billion string compares.
    Scanning separators right-to-left picks the longest unit prefix.
    """
    names_set = set(names)
    out: dict[str, list[Path]] = {}
    for root in roots:
        if not Path(root).is_dir():
            continue
        for dirpath, dirs, files in os.walk(root):
            dirs[:] = [d for d in dirs
                       if d not in ("obj", "__pycache__", ".git")]
            for f in files:
                if not (f.endswith(".c") or f.endswith(".cp") or f.endswith(".c.draft")):
                    continue
                stem = stem_of(f)
                if stem in names_set:
                    continue  # prior_harvest already owns the exact-name case
                for i in range(len(stem) - 1, 0, -1):
                    if stem[i] in SEPARATORS and stem[:i] in names_set:
                        out.setdefault(stem[:i], []).append(Path(dirpath) / f)
                        break
    return out


def dedupe(paths: list[Path]) -> list[Path]:
    """Newest distinct body per content, hand-authored before machine lifts."""
    seen: dict[str, Path] = {}
    for p in paths:
        try:
            data = p.read_bytes()
        except OSError:
            continue
        seen.setdefault(hashlib.sha256(data).hexdigest(), p)
    ordered = sorted(seen.values(), key=lambda p: ("scratch/lift" in str(p), -p.stat().st_mtime))
    return ordered


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--reach", default="/var/tmp/w_wide2/reach.json")
    ap.add_argument("--roots", nargs="*", default=["/var/tmp", "/tmp/opencode"])
    ap.add_argument("--module", default="main")
    ap.add_argument("--out", default="", help="scratch dir for staged sources/objects")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--per-unit", type=int, default=12,
                    help="cap distinct bodies scored per unit (all are deduped)")
    ap.add_argument("--db", default="", help="sqlite file for every measured score")
    ap.add_argument("--no-widen", dest="widen", action="store_false",
                    help="score only the default flag sets")
    ap.add_argument("--no-narrow", dest="narrow", action="store_false",
                    help="sweep all compilers instead of the prologue-narrowed list")
    ap.add_argument("--probe-min", type=float, default=90.0)
    ap.add_argument("--manifest", default="")
    ap.add_argument("--json", default="")
    a = ap.parse_args(argv)

    if a.out:
        PH.WORK = Path(a.out)
    PH.WORK.mkdir(parents=True, exist_ok=True)
    (PH.WORK / "obj").mkdir(parents=True, exist_ok=True)

    reach = [r for r in json.loads(Path(a.reach).read_text())["reachable"]
             if r["module"] == a.module]
    names = [r["name"] for r in reach]
    unit_of = {r["name"]: r for r in reach}
    found = collect(a.roots, names)
    todo = [(unit_of[n], dedupe(v)[: a.per_unit]) for n, v in found.items()]
    todo = [t for t in todo if t[1]]
    if a.limit:
        todo = todo[: a.limit]
    print(f"{len(names)} units, {len(todo)} with suffix-named bodies, "
          f"{sum(len(t[1]) for t in todo)} distinct bodies", flush=True)

    meta: dict = {}
    if a.db:
        import sqlite3
        con = sqlite3.connect(a.db)
        con.executescript(PH.SCHEMA)
        q = sqlite3.connect(PH.DB)
        for mod, unit, bytes_, band, blocker in q.execute(
                "select module, unit, bytes, band, blocker from queue"):
            meta[(mod, unit)] = (bytes_, band, blocker)
        q.close()
        con.commit()
        con.close()

    t0 = time.time()
    manifest, report = [], []
    scored: list[tuple] = []

    def work(item):
        r, srcs = item
        shapes = (PH.FLAGSETS + PH.WIDE_FLAGSETS) if a.widen else PH.FLAGSETS
        both = [["-O4,p"], ["-O4,p", "-schedule", "off"],
                ["-O4,p", "-sdata", "0", "-sdata2", "0"]]
        if a.widen:
            probe = [(PROBE_COMPILERS[:1], shapes, 1.0),
                     (PROBE_COMPILERS, shapes, a.probe_min)]
        else:
            probe = [(PROBE_COMPILERS[:1], both, max(40.0, a.probe_min - 30.0)),
                     (PROBE_COMPILERS, both, a.probe_min)]
        compilers = PH.COMPILERS
        if a.narrow:
            compilers, _why = PH.narrow_compilers(
                compilers, M.unit_paths(r["module"], r["name"])["asm"])
        return PH.try_unit(r["module"], r["name"], srcs,
                           M.unit_paths(r["module"], r["name"])["retail"],
                           compilers, shapes, probe, a.probe_min, a.per_unit)

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        for res, rows_ in ex.map(work, todo):
            report.append(res)
            scored.extend(rows_)
            if res["hit"]:
                manifest.append({"unit": res["unit"], "src": res["src"],
                                 "sha": res.get("sha", ""),
                                 "compiler": res["compiler"], "flags": res["flags"],
                                 "post": ""})
                print(f"  HIT {res['unit']} {res['compiler']} {' '.join(res['flags'])}"
                      f" <- {res['src']}", flush=True)
            if len(report) % 50 == 0:
                print(f"  {len(report)}/{len(todo)} units, {len(manifest)} hits, "
                      f"{round(time.time() - t0)}s", flush=True)
                if a.db:
                    PH.flush(a.db, scored, report, manifest, meta)
                    scored.clear()

    report.sort(key=lambda x: -x["pct"])
    print(f"{len(manifest)} hits, {round(time.time() - t0, 1)}s", flush=True)
    for r in report[:15]:
        print(f"  {r['pct']:6.2f} {r['unit']:24s} {r.get('compiler', '')} "
              f"{' '.join(r.get('flags', []))}")
    if a.db:
        PH.flush(a.db, scored, report, manifest, meta)
    if a.manifest:
        Path(a.manifest).write_text(json.dumps(manifest, indent=1) + "\n")
    if a.json:
        Path(a.json).write_text(json.dumps(report, indent=1) + "\n")
    return 0 if manifest else 2


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
