#!/usr/bin/env python3
"""One pass over a lane's units: best stored body -> m2c noise clean -> spelling
variants -> compiler sweep, and print the winning cell per unit.

This is the cheap first pass the lane contract asks for ("recipe sweep first, then
re-lift"): it never authors source, it only removes m2c's two systematic lies
(`& ~mask` before an OR, `do/while(--ctr)` for a counted loop) and tries the
commutative `|` swap, then lets the compiler family decide.

    python3 tools/w_lane_units.py --lane lane301 \
        --unit main:fn_X=scratch/work/w_brief/fn_X/abc.c [--unit ...] [--sweep]

Writes scratch/work/<lane>/pass/<unit>/ and scratch/work/<lane>/pass/report.json.
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import w_m2c_clean  # noqa: E402
import w_m2c_variants  # noqa: E402

COMPILERS = "GC/1.0,GC/1.1,GC/1.2.5n,GC/1.3,GC/1.3.2,GC/2.0,GC/2.6,GC/3.0a3"


def sweep(unit: str, directory: Path, flags: list[str]) -> dict:
    cmd = [sys.executable, str(ROOT / "tools" / "body_sweep.py"), "--unit", unit,
           "--dir", str(directory), "--compilers", COMPILERS, "--top", "5",
           "--jobs", "8", "--json"]
    for f in flags:
        cmd += ["--flags", f]
    p = subprocess.run(cmd, capture_output=True, text=True)
    if p.returncode != 0:
        return {"unit": unit, "error": (p.stdout + p.stderr)[-800:]}
    try:
        data = json.loads(p.stdout[p.stdout.index("{"):])
    except Exception:
        return {"unit": unit, "error": "unparsable body_sweep output"}
    rows = data.get("ranked") or data.get("results") or []
    best = None
    for r in rows:
        key = (r.get("folded_exact") or 0, r.get("seq_exact") or 0, r.get("size_equal") or False)
        if best is None or key > best[0]:
            best = (key, r)
    return {"unit": unit, "best": best[1] if best else None, "ranked": len(rows)}


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--lane", required=True)
    ap.add_argument("--unit", action="append", default=[],
                    help="unit=bodypath")
    ap.add_argument("--sweep", action="store_true")
    ap.add_argument("--flags", action="append", default=[])
    a = ap.parse_args(argv)
    outdir = ROOT / "scratch" / "work" / a.lane / "pass"
    report = []
    for spec in a.unit:
        unit, _, body = spec.partition("=")
        d = outdir / unit.replace(":", "_")
        d.mkdir(parents=True, exist_ok=True)
        text = Path(ROOT / body).read_text()
        cleaned, stats = w_m2c_clean.clean(text)
        (d / "clean.c").write_text(cleaned)
        # spelling variants
        varieties = {
            "clean": cleaned,
            "swap": w_m2c_variants.swap_or(cleaned),
            "u32": w_m2c_variants.to_u32(cleaned),
            "swap_u32": w_m2c_variants.to_u32(w_m2c_variants.swap_or(cleaned)),
        }
        for name, body_text in varieties.items():
            (d / f"{name}.c").write_text(body_text)
        row = {"unit": unit, "src": body, "clean": stats}
        if a.sweep:
            row.update(sweep(unit, d, a.flags or ["-O4,p"]))
        report.append(row)
        b = row.get("best")
        if b:
            print(f"{unit:34s} fold={b.get('folded_exact')} seq={b.get('seq_exact')} "
                  f"size={b.get('size', {}).get('cand')}/{b.get('size', {}).get('retail')} "
                  f"{b.get('compiler')} {' '.join(b.get('flags') or [])} {b.get('src')}")
        else:
            print(f"{unit:34s} cleaned{stats}")
    (outdir / "report.json").write_text(json.dumps(report, indent=1))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
