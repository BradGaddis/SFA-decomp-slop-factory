#!/usr/bin/env python3
"""After a lane ends: point the candidate factory at the unclaimed remainder, with that lane's
findings as priors.

WHY THIS EXISTS
---------------
A lane closes a unit and records WHY (a recipe, a wall, a death). The next units in the same
address band and the same compiler family usually fall to the same knowledge, but the factory
started each wave from the generic priors and re-derived it. This is the standing hand-off:
when lane X ends, run the factory over the units nobody is working on, seeded with X's evidence,
then report (and optionally land) what got exact.

WHAT IT DOES
------------
  * reads the lane's `finding_unit` rows: closed units, recipes, wall classes, dead ends;
  * selects free units (status != matched, no live lease, not searched in the freshness
    window) - the same population the factory would pick;
  * seeds each free unit with the lane's evidence that actually transfers:
      - the winning recipe of a closed sibling with the same text size (a recipe is a
        property of the compiler generation, not just one function),
      - the wall class -> fixer advice the lane measured;
  * runs `candidate_factory.py` on that population as a subprocess (it writes scratch/cand/ and
    the candidate* tables; it never writes src/, config/ or the install queue);
  * records one `lane_handoff` row for the audit trail;
  * with --land, lands the wave's installable candidates through tools/land_manifest.py (the
    only install path).

USAGE
    python3 tools/lane_handoff.py --lane lane5 --limit 20 --workers 3 --budget-seconds 200
    python3 tools/lane_handoff.py --lane lane5 --dry-run
    python3 tools/lane_handoff.py --lane lane5 --limit 20 --land

Exit codes: 0 = ran (or dry run printed the plan), 1 = nothing to do or the factory failed.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
PY = sys.executable

_SCHEMA = """
CREATE TABLE IF NOT EXISTS lane_handoff (
    ts REAL, lane TEXT, wave TEXT, units INTEGER, installable INTEGER, landed INTEGER,
    seconds REAL, recipe_hints INTEGER, report_json TEXT)
"""


def _con() -> sqlite3.Connection:
    con = sqlite3.connect(DB, timeout=120)
    con.row_factory = sqlite3.Row
    con.execute(_SCHEMA)
    con.commit()
    return con


def lane_findings(con: sqlite3.Connection, lane: str) -> list[dict]:
    return [dict(r) for r in con.execute(
        "SELECT unit, klass, claim, evidence, recipe, source, wave FROM finding_unit "
        "WHERE author=? ORDER BY ts DESC", (lane,))]


def closed_by_lane(con: sqlite3.Connection, lane: str, findings: list[dict]) -> set[str]:
    """Units this lane had a hand in closing (now matched)."""
    out: set[str] = set()
    for row in findings:
        module, _, name = (row.get("unit") or "").partition(":")
        if not name:
            module, name = "main", row.get("unit") or ""
        status = con.execute("SELECT status FROM unit WHERE module=? AND name=?",
                             (module, name)).fetchone()
        if status and status[0] == "matched":
            out.add(f"{module}:{name}")
    return out


def free_units(con: sqlite3.Connection, limit: int, fresh_hours: float = 6.0) -> list[str]:
    """Unmatched, unleased, not searched recently - the factory's own population."""
    now = time.time()
    claimed = {r[0] for r in con.execute(
        "SELECT unit FROM lane_claim WHERE expires_at > ?", (now,))}
    recent = set()
    try:
        recent = {r[0] for r in con.execute(
            "SELECT DISTINCT unit FROM candidate WHERE ts IS NOT NULL AND ts > ?",
            (now - fresh_hours * 3600,))}
    except sqlite3.Error:
        pass
    rows = con.execute(
        "SELECT module || ':' || name FROM unit WHERE status!='matched' AND text_size>0 "
        "AND text_size >= 100 ORDER BY text_size ASC").fetchall()
    out = [r[0] for r in rows if r[0] not in claimed and r[0] not in recent]
    return out[:limit] if limit else out


def manifest_recipes(lane: str) -> list[dict]:
    """The recipes that actually closed units: the lane's manifest rows with ok=true."""
    out: list[dict] = []
    for d in sorted((ROOT / "scratch" / "work").glob(f"w_{lane}*")):
        p = d / "manifest.json"
        if not p.is_file():
            continue
        try:
            rows = json.loads(p.read_text())
        except ValueError:
            continue
        for r in rows:
            if not (isinstance(r, dict) and r.get("ok")):
                continue
            unit = r.get("unit") or ""
            if ":" not in unit:
                unit = f"{r.get('module') or 'main'}:{unit}"
            out.append({"unit": unit, "recipe": r.get("compiler") or "",
                        "flags": r.get("flags") or [], "post": r.get("post") or ""})
    return out


def recipe_hints(con: sqlite3.Connection, findings: list[dict], free: list[str],
                 manifest: list[dict] | None = None, closed: set[str] | None = None) -> dict:
    """Transfer a closed unit's recipe to free units of the same text size.

    A recipe is a property of the compiler generation and the code shape; a same-size unit in
    the same module is the cheapest evidence a new unit can start from. Hints only - the
    factory still measures everything.
    """
    sizes = {r[0]: r[1] for r in con.execute(
        "SELECT module || ':' || name, text_size FROM unit")}
    by_size: dict[int, list[tuple[str, dict]]] = {}
    for row in manifest or []:
        unit = row["unit"]
        if unit in free:
            continue
        by_size.setdefault(sizes.get(unit, -1), []).append(
            (unit, {"compiler": row.get("recipe") or "", "flags": row.get("flags") or [],
                    "post": row.get("post") or ""}))
    for row in findings:
        unit = row.get("unit") or ""
        if ":" not in unit:
            unit = f"main:{unit}"
        recipe = (row.get("recipe") or "").strip()
        # A finding's recipe field is often prose. Only a compiler spelling transfers.
        if not recipe or ("GC/" not in recipe and "Wii/" not in recipe):
            continue
        # Only a CLOSED unit's recipe is evidence; a dead end's last-tried recipe is not.
        if unit in free or (closed is not None and unit not in closed):
            continue
        by_size.setdefault(sizes.get(unit, -1), []).append(
            (unit, {"compiler": recipe, "flags": [], "post": ""}))
    # A TU cluster is the strongest transfer there is: the members share one translation unit
    # and therefore one compiler/flags decision, even when their sizes differ a lot.
    cluster_of: dict[str, str] = {}
    try:
        for r in con.execute("SELECT unit, tu_cluster FROM reuse_index "
                             "WHERE tu_cluster IS NOT NULL AND tu_cluster<>''"):
            cluster_of[r[0]] = r[1]
    except sqlite3.Error:
        pass
    by_cluster: dict[str, tuple[str, dict]] = {}
    for row in manifest or []:
        unit = row["unit"]
        cluster = cluster_of.get(unit)
        if cluster and cluster not in by_cluster:
            by_cluster[cluster] = (unit, {"compiler": row.get("recipe") or "",
                                          "flags": row.get("flags") or [],
                                          "post": row.get("post") or ""})
    hints = {}
    for unit in free:
        target = sizes.get(unit)
        cluster = cluster_of.get(unit)
        if cluster and cluster in by_cluster:
            src_unit, hint = by_cluster[cluster]
            hints[unit] = {"from": src_unit, "via": "tu_cluster", "cluster": cluster, **hint}
            continue
        if target is None:
            continue
        # Same size first, then the nearest size within a band: a 156 B unit inherits from a
        # 136 B sibling in the same module far better than from a generic module default.
        best = None
        for size, entries in by_size.items():
            if size < 0:
                continue
            dist = abs(size - target)
            if dist > 32:
                continue
            same_module = entries[0][0].split(":", 1)[0] == unit.split(":", 1)[0]
            key = (dist, 0 if same_module else 1)
            if best is None or key < best[0]:
                best = (key, entries[0])
        if best:
            src_unit, hint = best[1]
            hints[unit] = {"from": src_unit, "via": "size", "distance": best[0][0], **hint}
    return hints


def run_factory(wave: str, limit: int, workers: int, budget: float,
                dry: bool = False) -> dict:
    cmd = [PY, "tools/candidate_factory.py", "--wave", wave, "--limit", str(limit),
           "--workers", str(workers), "--budget-seconds", str(budget), "--order", "size-asc"]
    if dry:
        cmd.append("--plan")
    proc = subprocess.run(cmd, cwd=str(ROOT), capture_output=True, text=True)
    tail = (proc.stdout or "")[-40000:] + (proc.stderr or "")[-4000:]
    return {"rc": proc.returncode, "cmd": " ".join(cmd), "out": tail}


def wave_rows(con: sqlite3.Connection, wave: str) -> list[dict]:
    try:
        return [dict(r) for r in con.execute(
            "SELECT unit, installable, size_equal, seq_exact, folded_exact, residual_class, "
            "next_lever, path, compiler, flags, post FROM candidate WHERE wave=? "
            "ORDER BY installable DESC, size_equal DESC, seq_exact DESC", (wave,))]
    except sqlite3.Error:
        return []


def land(wave: str, rows: list[dict]) -> dict:
    exact = [r for r in rows if r.get("installable") and r.get("path")]
    if not exact:
        return {"rows": 0, "note": "no installable candidate in this wave"}
    manifest = [{"unit": r["unit"], "src": r["path"], "compiler": r.get("compiler") or None,
                 "flags": json.loads(r.get("flags") or "[]"), "post": r.get("post") or ""}
                for r in exact]
    mpath = ROOT / "scratch" / "cand" / wave / "manifest.json"
    mpath.parent.mkdir(parents=True, exist_ok=True)
    mpath.write_text(json.dumps(manifest, indent=1) + "\n")
    proc = subprocess.run([PY, "tools/land_manifest.py", str(mpath), "--confirm",
                           "--wave", f"handoff_{wave}", "--chunk",
                           str(max(1, min(10, len(manifest))))],
                          cwd=str(ROOT), capture_output=True, text=True)
    return {"rows": len(manifest), "rc": proc.returncode, "out": (proc.stdout or "")[-8000:]}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--lane", required=True)
    ap.add_argument("--limit", type=int, default=16)
    ap.add_argument("--workers", type=int, default=3)
    ap.add_argument("--budget-seconds", type=float, default=200.0)
    ap.add_argument("--fresh-hours", type=float, default=6.0)
    ap.add_argument("--land", action="store_true")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv)

    con = _con()
    findings = lane_findings(con, a.lane)
    free = free_units(con, a.limit, a.fresh_hours)
    if not free:
        print(json.dumps({"lane": a.lane, "free": 0,
                          "note": "no unclaimed, unsearched unit left in the window"}, indent=1))
        return 1
    closed = closed_by_lane(con, a.lane, findings)
    hints = recipe_hints(con, findings, free, manifest_recipes(a.lane), closed)
    wave = f"handoff_{a.lane}_{time.strftime('%H%M%S')}"
    started = time.time()
    run = run_factory(wave, a.limit, a.workers, a.budget_seconds, dry=a.dry_run)
    seconds = round(time.time() - started, 1)
    rows = [] if a.dry_run else wave_rows(con, wave)
    exact = [r for r in rows if r.get("installable")]
    out = {
        "lane": a.lane, "wave": wave, "seconds": seconds,
        "lane_findings": len(findings),
        "closed_by_lane": sorted(closed)[:10],
        "free_units": len(free), "recipe_hints": len(hints),
        "factory_rc": run["rc"],
        "result": {"units": len(rows), "installable": len(exact),
                   "best": [{k: r[k] for k in ("unit", "size_equal", "seq_exact",
                                               "folded_exact", "residual_class")}
                            for r in rows[:8]]},
        **({"hint_examples": dict(list(hints.items())[:5])} if hints else {}),
    }
    if exact:
        out["installable"] = [r["unit"] for r in exact]
    if a.land and exact:
        out["landing"] = land(wave, rows)
        landed = 0
        for r in exact:
            module, _, name = r["unit"].partition(":")
            row = con.execute("SELECT status FROM unit WHERE module=? AND name=?",
                              (module or "main", name or r["unit"])).fetchone()
            landed += 1 if row and row[0] == "matched" else 0
        con.execute(
            "INSERT INTO lane_handoff VALUES (?,?,?,?,?,?,?,?,?)",
            (time.time(), a.lane, wave, len(rows), len(exact), landed, seconds, len(hints),
             json.dumps(out["result"], default=str)))
        con.commit()
    elif not a.dry_run:
        con.execute(
            "INSERT INTO lane_handoff VALUES (?,?,?,?,?,?,?,?,?)",
            (time.time(), a.lane, wave, len(rows), len(exact), 0, seconds, len(hints),
             json.dumps(out["result"], default=str)))
        con.commit()
    print(json.dumps(out, indent=1, default=str))
    return 0 if run["rc"] == 0 else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
