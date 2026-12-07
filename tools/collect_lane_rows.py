#!/usr/bin/env python3
"""Collect every lane's verified manifest rows into one submission.

WHY THIS EXISTS
---------------
Lanes write `manifest_*.json` / `manifest_*.verified.json` under their scratch lane, and only
`land_available` rows reached the drain. Measured 2026-12-06: wave 29 submitted 5 rows and
installed none, while lane C alone held 70 `ok:true` rows in `manifest_lane.json` - the work
existed and never met the installer. The bank is not a file an operator should have to remember
to merge by hand at 02:00.

WHAT COUNTS
-----------
A row is taken when ALL of these hold, because each one has cost a wave before:

  * the file is a manifest under `scratch/work/` (any depth) and the row is a dict;
  * `ok` is true when the key exists (a row that says `ok:false` was refused by its own tools);
  * the unit is still OPEN in scratch/data/project.db (never reinstall a matched unit);
  * the source file exists and carries a compiler + flags (or `compiler: "as"`);
  * no `<obj>`/`<retail>` placeholder in `post`;
  * an asm-block body must pass asm_provenance.asm_gate for its unit;
  * the unit is not in the install_block ledger.

Duplicates are resolved by preferring the row with the LONGEST post (the most packaging work),
then the newest file, so a lane's improved row wins over its earlier draft.

    python3 tools/collect_lane_rows.py --out scratch/work/dispatch/lane_rows.json
    python3 tools/collect_lane_rows.py --out ... --report     # counts per lane, no write
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work"
sys.path.insert(0, str(ROOT / "tools"))


def open_units() -> set[str]:
    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    try:
        return {f"{m}:{n}" for m, n in
                con.execute("SELECT module, name FROM unit WHERE status != 'matched'")}
    finally:
        con.close()


def blocked() -> dict[str, str]:
    try:
        import install_block  # noqa: PLC0415
        return install_block.blocked()
    except Exception:  # noqa: BLE001
        return {}


def rows_of(path: Path) -> list[dict]:
    try:
        data = json.loads(path.read_text())
    except Exception:  # noqa: BLE001 - a truncated manifest is not a candidate
        return []
    if isinstance(data, dict):
        data = data.get("rows") or data.get("units") or data.get("entries") or []
    if not isinstance(data, list):
        return []
    return [r for r in data if isinstance(r, dict)]


def collect(open_set: set[str], blocked_set: dict[str, str]) -> tuple[list[dict], dict]:
    best: dict[str, tuple[tuple[int, float], dict, Path]] = {}
    tallies: dict[str, int] = {}
    # Rows the gate already rejected for a measured reason, keyed by (unit, source sha1). A row
    # whose source changed has a new sha1 and is tried again; the same bytes are not resubmitted.
    # Without this, a second sweep of the lane bank re-sent 363 stale drafts and installed none.
    try:
        import install_attempts as _IA  # noqa: PLC0415
        rejected = _IA.rejected()
    except Exception:  # noqa: BLE001 - no memory is simply no filtering
        rejected = set()
    import hashlib as _hashlib
    for path in sorted(WORK.rglob("manifest*.json")):
        rel = path.relative_to(WORK)
        lane = rel.parts[0] if rel.parts else "?"
        for row in rows_of(path):
            unit = str(row.get("unit") or "")
            if not unit:
                continue
            if unit not in open_set:
                tallies["already matched"] = tallies.get("already matched", 0) + 1
                continue
            if unit in blocked_set:
                tallies["install-blocked"] = tallies.get("install-blocked", 0) + 1
                continue
            if row.get("ok") is False:
                tallies["own tools refused"] = tallies.get("own tools refused", 0) + 1
                continue
            src = Path(str(row.get("src") or ""))
            if not src.is_file():
                tallies["source missing"] = tallies.get("source missing", 0) + 1
                continue
            if rejected:
                try:
                    sha = _hashlib.sha1(src.read_bytes()).hexdigest()
                except OSError:
                    sha = ""
                if sha and (unit, sha) in rejected:
                    tallies["already rejected by the gate"] = \
                        tallies.get("already rejected by the gate", 0) + 1
                    continue
            if not row.get("compiler") or (str(row.get("compiler")) != "as" and not row.get("flags")):
                tallies["no recipe"] = tallies.get("no recipe", 0) + 1
                continue
            post = row.get("post")
            post_s = post if isinstance(post, str) else json.dumps(post)
            if "<obj>" in post_s or "<retail>" in post_s:
                tallies["placeholder post"] = tallies.get("placeholder post", 0) + 1
                continue
            if re.search(r"(?<![A-Za-z0-9_])(?:__asm|asm)\b", src.read_text(errors="replace")):
                try:
                    import asm_provenance as A  # noqa: PLC0415
                    gate = A.asm_gate(unit, src)
                    if not (bool(gate.get("blocks")) and all(b["proven"] for b in gate["blocks"])):
                        tallies["asm unproven"] = tallies.get("asm unproven", 0) + 1
                        continue
                except Exception:  # noqa: BLE001
                    tallies["asm unproven"] = tallies.get("asm unproven", 0) + 1
                    continue
            cleaned = dict(row)
            cleaned["unit"] = unit
            cleaned["src"] = str(src)
            key = (len(post_s), path.stat().st_mtime)
            if unit not in best or key > best[unit][0]:
                best[unit] = (key, cleaned, path)
                tallies[f"lane {lane}"] = tallies.get(f"lane {lane}", 0) + 1
    return [r for _k, r, _p in best.values()], tallies


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--out", help="where to write the merged wave manifest")
    ap.add_argument("--report", action="store_true", help="print tallies only")
    a = ap.parse_args(argv)
    rows, tallies = collect(open_units(), blocked())
    for k in sorted(tallies):
        print(f"  {k:22s} {tallies[k]}")
    print(f"collected {len(rows)} installable row(s)")
    if a.report or not a.out:
        return 0
    Path(a.out).write_text(json.dumps(rows, indent=1) + "\n")
    print(f"wrote {a.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
