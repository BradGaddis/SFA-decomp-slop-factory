#!/usr/bin/env python3
"""Read one candidate-factory pass as a single JSON record.

The operator loop is: run the factory, read the pass, fix the mechanism that limited it,
restart.  The read used to cost a dozen ad-hoc sqlite invocations that each had to guess
which table carried the truth (candidate_wave.units is rewritten mid-pass, the seeder
sub-waves own their own trial rows, an `installable` row can be a `prior-best` replay).
This tool is that read, in one place, read-only, cheap:

    python3 tools/factory_pass_read.py                # latest pass
    python3 tools/factory_pass_read.py auto249_152832

Sections, and what each one answers:

  wave          selected vs queued units, wall skip size, finished?, CPU-s, wall clock
  authored      installs whose provenance is NOT a prior-best replay, and the material
                gain/new-install verdict `--while-progress` uses (read from the log)
  candidates    how many bodies the pass wrote, and how close the best ones are
  stages        candidate_try spend per stage: tries, improves, installs, CPU-s
  seeders       `<wave>-stored` / `<wave>-piece` trials, distinct cells, published bodies
  top           the nearest cells with their wall class, so a close is one query away
  per_try       the run itself: trials, compiles, wall clock

Never writes.  Never installs.  Set FACTORY_PASS_DB to read a snapshot copy when the
live writer is mid-pass and holding the read lock.
"""
from __future__ import annotations

import json
import os
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = Path(os.environ.get("FACTORY_PASS_DB") or (ROOT / "scratch" / "data" / "project.db"))
LOG = ROOT / "scratch" / "logs" / "factory_loop.log"


def _con() -> sqlite3.Connection:
    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True, timeout=120)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA query_only=1")
    return con


def _latest_wave(con: sqlite3.Connection) -> str:
    row = con.execute(
        "SELECT wave FROM candidate_wave WHERE wave NOT LIKE '%-%' "
        "ORDER BY started DESC LIMIT 1").fetchone()
    return str(row[0]) if row else ""


def _last_progress(wave: str) -> dict:
    """The supervisor's own `pass_progress` result for this wave, if it already ran.

    Two shapes land in the log: the wrapped `{"pass_progress": {...}}` block the
    supervisor prints after a pass, and a bare progress object printed by the adopting
    path (auto249_113537).  Accept both, keyed on the wave.
    """
    try:
        text = LOG.read_text(errors="replace")
    except OSError:
        return {}

    def _pick(obj: dict) -> dict | None:
        prog = obj.get("pass_progress") if "pass_progress" in obj else obj
        if (isinstance(prog, dict) and prog.get("wave") == wave
                and "progress" in prog and "material_gains" in prog):
            return {k: prog.get(k) for k in (
                "progress", "material_gains", "micro_gains", "remeasurements",
                "new_installable", "same", "lever_spend")}
        return None

    for marker in ('"pass_progress"', '"material_gains"'):
        pos = text.rfind(marker)
        while pos != -1:
            start = text.rfind("{", 0, pos)
            if start == -1:
                break
            try:
                obj, _ = json.JSONDecoder().raw_decode(text[start:])
            except ValueError:
                obj = None
            if isinstance(obj, dict):
                picked = _pick(obj)
                if picked:
                    return picked
            pos = text.rfind(marker, 0, pos)
    return {}


def _wave(con: sqlite3.Connection, wave: str) -> dict:
    row = con.execute(
        "SELECT wave, units, installable, started, finished, cpu_s, params_json "
        "FROM candidate_wave WHERE wave=?", (wave,)).fetchone()
    if row is None:
        return {"wave": wave, "error": "no candidate_wave row"}
    params = {}
    try:
        params = json.loads(row["params_json"] or "{}")
    except ValueError:
        params = {}
    keep = ("force_seed", "wall_gated", "shape_budget", "spell_budget", "seed_wall")
    return {
        "wave": row["wave"],
        "units": row["units"],
        "queued_units": params.get("queued_units"),
        "skip_stages_units": params.get("skip_stages_units"),
        "seed": {k: params.get(k) for k in keep if k in params},
        "installable": row["installable"],
        "started": row["started"],
        "finished": row["finished"],
        "cost_s": round(float(row["cpu_s"] or 0.0), 1),
        "wall_s": (round(float(row["finished"]) - float(row["started"]), 1)
                   if row["finished"] and row["started"] else None),
    }


def _authored(con: sqlite3.Connection, wave: str, started: float) -> dict:
    """Installs this wave AUTHORED (a prior-best replay is not authored work)."""
    installs = [dict(r) for r in con.execute(
        "SELECT unit, seq_exact, size_equal, path FROM candidate "
        "WHERE wave=? AND COALESCE(installable,0)=1", (wave,))]
    out = []
    for row in installs:
        prior = con.execute(
            "SELECT 1 FROM candidate WHERE unit=? AND COALESCE(installable,0)=1 "
            "AND (wave<>? AND wave NOT LIKE ?||'-%') LIMIT 1",
            (row["unit"], wave, wave)).fetchone()
        prov = con.execute(
            "SELECT stage, strategy FROM candidate_try WHERE unit=? "
            "AND (wave=? OR wave LIKE ?||'-%') ORDER BY rowid DESC LIMIT 1",
            (row["unit"], wave, wave)).fetchone()
        replay = bool(prov) and str(prov["strategy"] or "") == "prior-best"
        out.append({"unit": row["unit"], "seq": round(float(row["seq_exact"] or 0), 2),
                    "size_equal": row["size_equal"], "prior_installable": bool(prior),
                    "prior_best_replay": replay,
                    "authored": not prior and not replay, "path": row["path"]})
    return {"authored": [r for r in out if r["authored"]],
            "replayed_or_prior": [r for r in out if not r["authored"]],
            "progress": _last_progress(wave)}


def _candidates(con: sqlite3.Connection, wave: str) -> dict:
    row = con.execute(
        "SELECT COUNT(*) n, COALESCE(SUM(installable),0) inst,"
        " COALESCE(SUM(size_equal),0) se,"
        " COALESCE(SUM(seq_exact>=99),0) ge99,"
        " COALESCE(SUM(seq_exact>=95),0) ge95"
        " FROM candidate WHERE wave=?", (wave,)).fetchone()
    return {"rows": row["n"], "installable": row["inst"], "size_equal": row["se"],
            "seq_ge99": row["ge99"], "seq_ge95": row["ge95"]}


def _stages(con: sqlite3.Connection, wave: str) -> dict:
    rows = con.execute(
        "SELECT stage, COUNT(*) tries, COALESCE(SUM(improved),0) imp,"
        " COALESCE(SUM(installable),0) ins, COALESCE(SUM(cost_s),0.0) cpu"
        " FROM candidate_try WHERE wave=? OR wave LIKE ?||'-%'"
        " GROUP BY stage ORDER BY cpu DESC", (wave, wave)).fetchall()
    return {str(r["stage"]): {"tries": r["tries"], "improved": r["imp"],
                              "installs": r["ins"], "cpu_s": round(r["cpu"], 1)}
            for r in rows}


def _seeders(con: sqlite3.Connection, wave: str) -> dict:
    out = {}
    for kind in ("stored", "piece"):
        sub = f"{wave}-{kind}"
        row = con.execute(
            "SELECT COUNT(*) tries, COUNT(DISTINCT unit) cells,"
            " COALESCE(SUM(improved),0) imp, COALESCE(SUM(cost_s),0.0) cpu"
            " FROM candidate_try WHERE wave=?", (sub,)).fetchone()
        if not row or not row["tries"]:
            continue
        published = [dict(r) for r in con.execute(
            "SELECT t.unit, c.seq_exact, c.size_equal FROM candidate_try t"
            " JOIN candidate c ON c.unit=t.unit AND c.wave=?"
            " WHERE t.wave=? AND COALESCE(t.improved,0)=1 GROUP BY t.unit",
            (wave, sub))]
        out[kind] = {"tries": row["tries"], "cells": row["cells"],
                     "improved_rows": row["imp"], "cpu_s": round(row["cpu"], 1),
                     "published": [{"unit": p["unit"],
                                    "seq": round(float(p["seq_exact"] or 0), 2),
                                    "size_equal": p["size_equal"]}
                                   for p in published]}
    return out


def _top(con: sqlite3.Connection, wave: str, limit: int) -> list[dict]:
    walls = {}
    try:
        for r in con.execute("SELECT unit, wall_class FROM source_wall_handoff"):
            walls[str(r["unit"])] = str(r["wall_class"])
    except sqlite3.Error:
        pass
    rows = con.execute(
        "SELECT unit, seq_exact, size_equal, installable, residual_blocks, path"
        " FROM candidate WHERE wave=? ORDER BY seq_exact DESC, size_equal DESC LIMIT ?",
        (wave, limit)).fetchall()
    return [{"unit": r["unit"], "seq": round(float(r["seq_exact"] or 0), 2),
             "size_equal": r["size_equal"], "installable": r["installable"],
             "residual_blocks": r["residual_blocks"],
             "wall_class": walls.get(str(r["unit"])), "path": r["path"]}
            for r in rows]


def main(argv: list[str]) -> int:
    con = _con()
    try:
        wave = argv[0] if argv else _latest_wave(con)
        if not wave:
            print(json.dumps({"error": "no passes in candidate_wave"}))
            return 2
        head = _wave(con, wave)
        if "error" in head:
            print(json.dumps(head))
            return 2
        started = float(head.get("started") or 0.0)
        report = {
            "wave": head,
            "authored": _authored(con, wave, started),
            "candidates": _candidates(con, wave),
            "stages": _stages(con, wave),
            "seeders": _seeders(con, wave),
            "top": _top(con, wave, 12),
        }
        print(json.dumps(report, indent=1))
    finally:
        con.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
