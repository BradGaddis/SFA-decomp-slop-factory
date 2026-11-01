#!/usr/bin/env python3
"""Find the best prior body for a unit that an earlier wave measured in a high band.

`prior_harvest` keeps the six newest candidate sources per unit and prefers hand-authored
ones over lifts, which is the right ordering when the question is "is there an exact body
in the corpus". It is the wrong ordering when the question is "this unit was measured at
96% once - where is *that* body": the 96% body can be the fifth-newest lift and get
crowded out by five newer zero-percent ones.

This driver starts from the project database's own attempt history (`attempt.match_pct`),
collects every candidate for those units, scores them on a cheap matrix, and emits the
best body per unit in the `{"unit","src","compiler","flags","pct"}` shape `tools/temp_last.py
--report` consumes.

    python3 tools/band_recover.py --min 85 --max 99.999 --out /var/tmp/w_lever/band3.json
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
import prior_harvest as P  # noqa: E402

COMPILERS = ["GC/1.3", "GC/1.2.5n", "GC/1.0", "GC/2.6", "GC/3.0a3"]
FLAGSETS = [["-O4,p"], ["-O4,p", "-schedule", "off"],
            ["-O4,p", "-sdata", "0", "-sdata2", "0"]]


def band_units(min_pct: float, max_pct: float) -> list[tuple[str, str]]:
    db = sqlite3.connect(f"file:{ROOT / 'scratch/data/project.db'}?mode=ro", uri=True)
    rows = db.execute(
        "select unit, max(match_pct) m from attempt group by unit "
        "having m>=? and m<? order by m desc", (min_pct, max_pct)).fetchall()
    out = []
    for unit, _m in rows:
        got = db.execute("select module from unit where name=?", (unit,)).fetchall()
        for (module,) in got:
            if module:
                out.append((module, unit))
    db.close()
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--min", type=float, default=85.0)
    ap.add_argument("--max", type=float, default=99.999)
    ap.add_argument("--roots", nargs="*",
                    default=["/var/tmp", "/tmp/opencode", "build/scratch"])
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--out", required=True)
    a = ap.parse_args(argv)

    units = band_units(a.min, a.max)
    print(f"{len(units)} unit(s) with a recorded attempt in [{a.min}, {a.max})",
          file=sys.stderr)
    wanted = {u: u for _m, u in units}
    found = P.collect(a.roots, wanted)

    def work(item):
        module, unit = item
        srcs = P.dedupe(found.get(unit, []))
        best = {"unit": f"{module}:{unit}", "pct": 0.0}
        retail = M.unit_paths(module, unit)["retail"]
        obj = P.WORK / "obj" / f"{module}__{unit}.o"
        obj.parent.mkdir(parents=True, exist_ok=True)
        for src in srcs[:10]:
            for cc in COMPILERS:
                for flags in FLAGSETS:
                    # Build the way install does: a candidate that reproduces .text but
                    # drops the exception tables because it was compiled without
                    # `-Cpp_exceptions on` must lose to one that keeps them, or the
                    # "best body" handed to the next wave is a section-diff unit
                    # wearing a 100% score (and gets reported as a relocation miss).
                    ok, _log, used = M.build_like_install(src, obj, cc, flags, retail)
                    if not ok:
                        continue
                    sc = M.score(module, unit, obj, retail)
                    rank = (sc["pct"], bool(sc.get("reloc_equal")),
                            not bool(sc.get("extra_sections")))
                    if rank > (best["pct"], best.get("reloc", False), not best.get("extra")):
                        best = {"unit": f"{module}:{unit}", "pct": sc["pct"],
                                "src": str(src), "compiler": cc, "flags": used,
                                "reloc": bool(sc.get("reloc_equal")),
                                "extra": sc.get("extra_sections") or []}
        return best

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        rows = list(ex.map(work, units))
    rows.sort(key=lambda r: -r["pct"])
    Path(a.out).write_text(json.dumps(rows, indent=1) + "\n")
    high = [r for r in rows if r["pct"] >= 85]
    print(json.dumps({"units": len(rows), "above_85": len(high),
                      "above_95": sum(1 for r in rows if r["pct"] >= 95)}, indent=1))
    for r in rows[:25]:
        print(f"  {r['pct']:7.3f} {r['unit']:30s} {r.get('compiler', '')} "
              f"{' '.join(r.get('flags') or [])} {r.get('src', '')[-46:]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
