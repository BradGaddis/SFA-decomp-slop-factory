#!/usr/bin/env python3
"""Re-verify the candidates a recall report already measured, and emit an install manifest.

A recall report records the best build each unit reached. Everything at 100% .text is worth
one more compile before it is trusted: the report may have been produced while another wave
was rewriting the tree (an install re-splits build/<ver>/obj, and the retail object a score
compares against is regenerated), so a row that says 100% can be stale in either direction.
This tool rebuilds only those rows, applies the build's post chain plus the derived extab
label mapping, and keeps the ones that are still exact - the manifest it writes is the
input to `tools/install_units.py --manifest`.

    python3 tools/extab_verify.py --report /var/tmp/w_extab2/report_all.json \
        --manifest /var/tmp/w_extab2/ready.json --jobs 8
"""
from __future__ import annotations

import argparse
import json
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import extab_recall as R  # noqa: E402
import match as M  # noqa: E402


def one(row: dict) -> dict | None:
    unit = row["unit"]
    src = Path(row["src"])
    if not src.is_file():
        return None
    retail = M.unit_paths("main", unit)["retail"]
    obj = R.WORK / "verify" / f"{unit}{src.suffix}"
    obj.parent.mkdir(parents=True, exist_ok=True)
    flags = list(row.get("flags") or ["-O4,p"])
    if "-Cpp_exceptions" not in flags:
        flags += ["-Cpp_exceptions", "on"]
    ok, _log = M.build(src, obj, row.get("compiler") or "GC/2.6", flags)
    if not ok:
        return None
    R.post_chain(obj, retail)
    r = M.score("main", unit, obj)
    if not (r.get("ok") and r.get("pct") == 100.0 and r.get("reloc_equal")):
        return None
    return {"unit": unit, "src": str(src), "compiler": row.get("compiler") or "GC/2.6",
            "flags": flags}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--report", required=True)
    ap.add_argument("--manifest", required=True)
    ap.add_argument("--threshold", type=float, default=100.0)
    ap.add_argument("--jobs", type=int, default=8)
    args = ap.parse_args(argv)
    rows = json.loads(Path(args.report).read_text())
    rows = [r for r in rows if (r.get("pct") or 0) >= args.threshold and r.get("src")]
    rows.sort(key=lambda r: r["unit"])
    print(f"{len(rows)} rows at >= {args.threshold}% to re-verify")
    ready: list[dict] = []
    with ProcessPoolExecutor(max_workers=args.jobs) as pool:
        for res in pool.map(one, rows, chunksize=1):
            if res:
                ready.append(res)
                print(f"  exact {res['unit']} {res['compiler']} {' '.join(res['flags'])}", flush=True)
    Path(args.manifest).parent.mkdir(parents=True, exist_ok=True)
    Path(args.manifest).write_text(json.dumps(ready, indent=1) + "\n")
    print(f"{len(ready)} verified of {len(rows)}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
