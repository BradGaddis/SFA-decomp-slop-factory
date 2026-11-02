#!/usr/bin/env python3
"""Turn `w_sdkcarve.py` results into an integrate.py manifest, verified the install way.

`w_sdkcarve.py` measures with `match.build`; the install path measures through the MCP
lane (`prepare_candidate`), which retries with `-Cpp_exceptions on` and applies the unit's
registered post. A unit that passes the first and fails the second is exactly the class
that a drain's preflight throws away and that costs a whole batch its chunk. So every
entry is re-measured here with the same call the preflight uses, and only a
`pct == 100 && ok && promotable` row reaches the manifest.

    python3 tools/w_sdkcarve_manifest.py /var/tmp/w_sdkcarve/carve_all2.json \
        --out /var/tmp/w_sdkcarve/manifest.json
"""
from __future__ import annotations

import argparse
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

from handlers.lanes import prepare_candidate  # noqa: E402


def check(row: dict) -> dict:
    unit = row["unit"]
    try:
        out = prepare_candidate(unit, row["src"], row.get("compiler"),
                               list(row.get("flags") or []), row.get("post") or "")
    except Exception as exc:  # noqa: BLE001
        return {"entry": None, "unit": unit, "why": f"{type(exc).__name__}: {exc}"}
    if not out.get("built"):
        return {"entry": None, "unit": unit,
                "why": (out.get("error") or "no build").strip().splitlines()[-1][:160]}
    sc = out["score"]
    sections = sc.get("sections") or {}
    bad = {k: v for k, v in sections.items() if v != "ok"}
    if not sc.get("ok") or bad:
        return {"entry": None, "unit": unit, "why": f"score {sc.get('pct')} {bad}"}
    return {"entry": {"unit": unit, "module": row.get("module", "main"),
                      "src": row["src"], "compiler": out["compiler"],
                      "flags": out["flags"]},
            "unit": unit, "pct": sc.get("pct"), "bytes": row.get("bytes"),
            "renamed": row.get("renamed")}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("carve", nargs="+")
    ap.add_argument("--out", default="/var/tmp/w_sdkcarve/manifest.json")
    ap.add_argument("--jobs", type=int, default=4)
    a = ap.parse_args(argv)
    rows = []
    for p in a.carve:
        rows += [r for r in json.loads(Path(p).read_text()) if r.get("text_equal")]
    with ThreadPoolExecutor(max_workers=a.jobs) as pool:
        done = list(pool.map(check, rows))
    entries = [d["entry"] for d in done if d["entry"]]
    for d in done:
        if d["entry"]:
            print(f"OK   {d['unit']:<32} {d['bytes']:>5}B  {d['pct']}%")
        else:
            print(f"DROP {d['unit']:<32} {d['why']}")
    total = sum(d["bytes"] or 0 for d in done if d["entry"])
    print(f"{len(entries)} verified, {total} B -> {a.out}")
    Path(a.out).parent.mkdir(parents=True, exist_ok=True)
    Path(a.out).write_text(json.dumps(entries, indent=1) + "\n")
    Path(a.out).with_suffix(".dropped.json").write_text(
        json.dumps([d for d in done if not d["entry"]], indent=1) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
