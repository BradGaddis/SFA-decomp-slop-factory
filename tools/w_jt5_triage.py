#!/usr/bin/env python3
"""w_jt5: triage the slice - lift every unit with m2c, autofix, score, keep the best.

For each unit this records the best (compiler, flags, pct) a raw lift reaches and the
aligned instruction count, so authoring effort goes to the units where the draft already
agrees instead of to the ones that need a rewrite from scratch.

    python3 tools/w_jt5_triage.py [--jobs 4] [--force]
"""
from __future__ import annotations

import argparse
import json
import os
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

OUT = Path("/var/tmp/w_jt5/triage")

UNITS = [
    ("m2", "fn_6_CF40"), ("m2", "fn_6_124E0"), ("m2", "fn_6_FA40"),
    ("m2", "fn_6_4084"), ("m2", "fn_6_153D8"), ("m2", "fn_6_6918"),
    ("m3", "fn_7_3CF8"), ("m3", "fn_7_4F30"), ("m3", "fn_7_3D4"),
    ("m3", "fn_7_1AE4"), ("m3", "fn_7_6264"),
    ("m10", "fn_13_5BA0"), ("m10", "fn_13_8D0C"),
]

FLAGSETS = ["-O4,p -opt noloop", "-O4,p", "-O4,p -opt noloop -Cpp_exceptions off"]


def one(job):
    module, unit = job
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import match as M
    from handlers.lanes import prepare_candidate
    OUT.mkdir(parents=True, exist_ok=True)
    stem = f"{module}__{unit}"
    src = OUT / f"{stem}.c"
    if not src.is_file():
        try:
            M.lift(module, unit, src)
        except Exception as exc:  # noqa: BLE001
            return {"unit": f"{module}:{unit}", "error": f"lift: {exc}"}
    text = src.read_text()
    best = None
    variants = [text]
    try:
        fixed = M.autofix_compile(text)
        if fixed:
            variants.append(fixed)
    except Exception:  # noqa: BLE001
        pass
    for i, body in enumerate(variants):
        cand = OUT / f"{stem}.v{i}.c"
        cand.write_text(body)
        for fs in FLAGSETS:
            try:
                res = prepare_candidate(f"{module}:{unit}", str(cand), None, fs.split(), "")
            except Exception as exc:  # noqa: BLE001
                continue
            if not res.get("built"):
                continue
            s = res.get("score") or {}
            pct = s.get("pct") or 0.0
            if best is None or pct > best["pct"]:
                best = {"pct": pct, "flags": fs, "variant": i,
                        "reloc": s.get("reloc_equal"),
                        "sections": s.get("sections"), "src": str(cand)}
    return {"unit": f"{module}:{unit}", "best": best,
            "lifted_bytes": len(text)}


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--force", action="store_true")
    a = ap.parse_args(argv)
    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_jt5/tmp")
    jobs = list(UNITS)
    rows = []
    with ProcessPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for got in pool.map(one, jobs, chunksize=1):
            rows.append(got)
            b = got.get("best") or {}
            print(f"{got['unit']:22s} pct={b.get('pct')} flags={b.get('flags')} "
                  f"reloc={b.get('reloc')} {b.get('sections')}", flush=True)
    (OUT / "triage.json").write_text(json.dumps(rows, indent=1) + "\n")
    print(f"-> {OUT/'triage.json'}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
