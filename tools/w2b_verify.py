#!/usr/bin/env python3
"""Verify a wave manifest the way the installer will, through the shared handler.

`unit_score` (the handler in tools/mcp/handlers/lanes.py) is the only measurement that
applies the build's own compiler/flags AND the registered post chain, so a candidate that
looks exact under raw `match.score` can still be dropped.  The MCP server this session
talks to does not expose `unit_score` as a tool (it is listed in tools/mcp/tools.json but
absent from the loaded registry), so this wrapper calls the same handler directly.

    python3 tools/w2b_verify.py manifest.json [--json report.json] [--jobs 2]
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

from handlers import lanes  # noqa: E402


def one(entry: dict) -> dict:
    unit = entry["unit"]
    if ":" not in unit:
        unit = f"{entry.get('module', 'main')}:{unit}"
    try:
        out = lanes.unit_score(unit, entry["src"], entry.get("compiler"),
                               entry.get("flags"), post=entry.get("post") or "")
    except Exception as exc:  # noqa: BLE001 - a bad entry is data
        return {"unit": unit, "ok": False, "error": f"{type(exc).__name__}: {exc}"}
    out["unit"] = unit
    out["src"] = entry["src"]
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("manifest")
    ap.add_argument("--json", default="")
    ap.add_argument("--jobs", type=int, default=2)
    a = ap.parse_args(argv)
    entries = json.loads(Path(a.manifest).read_text())
    rows = []
    with ThreadPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for r in pool.map(one, entries):
            rows.append(r)
    good = []
    for r in rows:
        secs = r.get("sections") or {}
        bad = {k: v for k, v in secs.items() if v != "ok"}
        flag = "OK  " if (r.get("ok") and r.get("pct") == 100 and r.get("reloc_equal")
                          and not bad) else "DROP"
        if flag == "OK  ":
            good.append(r)
        print(f"{flag} {r['unit']:40} pct={r.get('pct')} reloc={r.get('reloc_equal')} "
              f"{bad or ''} {r.get('error', '')}"[:300])
    print(f"{len(good)}/{len(rows)} verified exact, "
          f"{sum(Path(e['src']).stat().st_size for e in good if Path(e['src']).is_file())} B source")
    if a.json:
        Path(a.json).write_text(json.dumps(rows, indent=1) + "\n")
    return 0 if len(good) == len(rows) else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
