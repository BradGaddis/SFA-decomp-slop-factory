#!/usr/bin/env python3
"""Harvest EXACT units from the stored candidate bodies, measured through the install path.

WHY THIS EXISTS
---------------
1,833 open units already have candidate bodies in `w_cand_src`, and 6 have recorded progress
tuples.  Those bodies were measured by whatever tool the lane had at the time, usually with a
plain `-O4,p` and no registered post chain, so their recorded percentage is not the install
percentage: `m4:fn_8_4E168` was recorded at 64/65 words (folded 66.15) and is EXACT under its
registered recipe (`-lang=c++ -Cpp_exceptions off` plus its `w_reg_subobj_fix` chain).
A body that is already exact is an install waiting for someone to look.

This re-measures the best stored bodies of open units with the INSTALL recipe (via
`body_sweep`/`lanes.prepare_candidate`) and emits a manifest of the exact ones.

    python3 tools/sweep_harvest.py --limit 150 --min-folded 90 --jobs 6
    python3 tools/sweep_harvest.py --units m4:fn_8_4E168,m4:fn_8_4E274 --out /tmp/x.json

The manifest is written but NOT queued: registration must be committed before an install, and
`--check-config` reports which exact units have an uncommitted recipe.
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
for p in (ROOT / "tools", ROOT / "tools" / "mcp"):
    if str(p) not in sys.path:
        sys.path.insert(0, str(p))

import body_sweep as BS  # noqa: E402
import cand_store  # noqa: E402


def _mp():
    """fork when available: a spawn worker re-imports the whole tool stack per task."""
    import multiprocessing  # noqa: PLC0415
    return multiprocessing.get_context("fork" if "fork" in multiprocessing.get_all_start_methods()
                                       else "spawn")


def open_units(limit: int, min_folded: float) -> list[dict]:
    """Open units that have at least one stored body and look worth re-measuring."""
    import sqlite3
    con = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=60)
    con.row_factory = sqlite3.Row
    try:
        rows = con.execute(
            "SELECT w.unit AS unit, COUNT(*) AS bodies, MAX(w.pct) AS best_pct,"
            " u.text_size AS size"
            " FROM w_cand_src w JOIN unit u ON u.module || ':' || u.name = w.unit"
            " WHERE u.status != 'matched'"
            " GROUP BY w.unit HAVING MAX(w.pct) >= ?"
            " ORDER BY u.text_size DESC LIMIT ?", (min_folded, limit)).fetchall()
    finally:
        con.close()
    return [dict(r) for r in rows]


def bodies_for(unit: str, keep: int, out_dir: Path) -> list[str]:
    """The best stored bodies for one unit, written to files and returned as paths.

    `cand_store.get` returns the body TEXT in its `src` column, not a path - treating it as a
    path is why the first fleet run reported every cell as a compile failure while the same
    unit measured EXACT when the body was read from its lane file.
    """
    rows = cand_store.get(unit, min_pct=0.0)
    try:
        import handlers.memo as MEMO  # noqa: PLC0415
    except Exception:  # noqa: BLE001
        MEMO = None
    def key(r):
        m = (MEMO.best_for(unit, r["sha1"]) if MEMO else None) or {}
        return (0 if m.get("size_equal") else 1, -(m.get("seq_exact") or -1),
                -(m.get("folded_exact") or -1), -(r.get("pct") or 0))
    out, seen = [], set()
    for r in sorted(rows, key=key):
        text = r["src"]
        if text in seen:
            continue
        seen.add(text)
        stem = unit.rpartition(":")[2]
        d = out_dir / stem
        d.mkdir(parents=True, exist_ok=True)
        path = d / f"{r['sha1'][:12]}{r.get('suffix') or '.c'}"
        if not path.is_file() or path.read_text(errors="replace") != text:
            path.write_text(text)
        out.append(str(path.relative_to(ROOT)))
        if len(out) >= keep:
            break
    return out


def _uncommitted_recipes(units: list[str]) -> dict[str, list[str]]:
    """Which exact units have a recipe entry that exists only in the working tree."""
    dirty = subprocess.run(["git", "diff", "--name-only", "config/GF7E01"],
                           cwd=ROOT, capture_output=True, text=True).stdout.split()
    if not dirty:
        return {}
    changed = set()
    for name in dirty:
        try:
            work = json.loads((ROOT / "config" / "GF7E01" / Path(name).name).read_text())
        except (OSError, ValueError):
            continue
        head_raw = subprocess.run(["git", "show", f"HEAD:{name}"], cwd=ROOT,
                                  capture_output=True, text=True).stdout
        try:
            head = json.loads(head_raw) if head_raw.strip() else {}
        except ValueError:
            head = {}
        changed.update(k for k, v in work.items() if head.get(k) != v)
    return {u: sorted(changed & {u, u.rpartition(":")[2]}) for u in units
            if changed & {u, u.rpartition(":")[2]}}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--limit", type=int, default=150)
    ap.add_argument("--min-folded", type=float, default=90.0)
    ap.add_argument("--bodies", type=int, default=2, help="bodies per unit")
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--units", default="")
    ap.add_argument("--out", default="scratch/work/w_harvest/manifest.json")
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)

    if a.units:
        picked = [{"unit": u.strip(), "bodies": 0, "best_pct": None, "size": None}
                  for u in a.units.split(",") if u.strip()]
    else:
        picked = open_units(a.limit, a.min_folded)

    out_path = Path(a.out)
    if not out_path.is_absolute():
        out_path = ROOT / out_path
    body_dir = out_path.parent / "bodies"
    work, index = [], []
    transcribed: list[str] = []
    for row in picked:
        unit = row["unit"]
        srcs = bodies_for(unit, a.bodies, body_dir)
        if not srcs:
            continue
        index.append({"unit": unit, "srcs": srcs})
        for s in srcs:
            # recipe resolved inside prepare_candidate; the install path, not a guess
            work.append((unit, s, None, None, ""))

    if not work:
        print(json.dumps({"units": len(picked), "cells": 0,
                          "note": "no stored bodies for the selected units"}, indent=1))
        return 1

    import os
    os.environ.setdefault("MWCC_TMP", str(ROOT / "build" / "scratch" / "body_sweep" / "tmp"))
    with ProcessPoolExecutor(max_workers=a.jobs, mp_context=_mp()) as ex:
        rows = list(ex.map(BS.one, work))

    by_unit: dict[str, list[dict]] = {}
    for r in rows:
        by_unit.setdefault(r["unit"], []).append(r)
    exact = []
    for unit, cands in by_unit.items():
        good = [c for c in cands if c.get("installable")]
        if not good and any(c.get("asm_block") for c in cands):
            transcribed.append(unit)
        if not good:
            continue
        best = sorted(good, key=lambda c: -(c.get("seq_exact") or 0))[0]
        exact.append({"unit": unit, "src": best["src"],
                      "compiler": best.get("compiler"), "flags": best.get("flags"),
                      "post": "", "pct": 100.0, "text_size": best.get("size"),
                      "note": "sweep_harvest: stored body is EXACT under the registered "
                              "recipe through the install path (prepare_candidate)"})

    uncommitted = _uncommitted_recipes([e["unit"] for e in exact])
    out = out_path
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(exact, indent=1) + "\n")
    failed = [r for r in rows if not r.get("built")]
    result = {"units_swept": len(by_unit), "cells": len(rows), "exact": len(exact),
              "compile_failures": len(failed),
              "failure_sample": [{"unit": r["unit"],
                                  "src": Path(r["src"]).name,
                                  "error": (r.get("error") or "").splitlines()[-1][:200]
                                  if r.get("error") else ""} for r in failed[:5]],
              "manifest": str(out),
              "exact_units": [e["unit"] for e in exact],
              "asm_transcriptions": transcribed,
              "needs_recipe_commit": uncommitted,
              "next": ("commit any uncommitted recipe for the exact units, then submit the "
                       "manifest with --lane, drain, and release")}
    if a.json:
        print(json.dumps(result, indent=1))
    else:
        for e in exact:
            print(f"EXACT {e['unit']:26s} {e['text_size']} {Path(e['src']).name}")
        print(f"units={len(by_unit)} cells={len(rows)} exact={len(exact)} "
              f"compile_failures={len(failed)}")
        if uncommitted:
            print("needs_recipe_commit:", ", ".join(sorted(uncommitted)))
    return 0 if exact else 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
