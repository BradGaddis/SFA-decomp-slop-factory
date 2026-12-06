#!/usr/bin/env python3
"""Periodic factory net-measurement snapshot for the candidate-factory operator.

Appends one JSON object per cycle to a log, then sleeps `--interval` seconds (600 by
default).  Net is measured per finished wave with `cand_search.objective()` against the
prior candidate row for that unit -- seq-only and global-best comparisons are invalid.

Usage:
    python3 -u tools/cadence_check.py --prefix auto127 --interval 600 \
        --log scratch/logs/auto127_cadence.log
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import subprocess
import sys
import time
from datetime import datetime
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
DB = ROOT / "scratch" / "data" / "project.db"

import cand_search as CS  # noqa: E402  (needs sys.path above)
import candidate_factory as CF  # noqa: E402  (needs sys.path above)


def _obj(row) -> tuple:
    return tuple(CS.objective(dict(row)))


def front_status(con: sqlite3.Connection) -> dict:
    """One-query view of whether the factory still has mechanical work (defect 1601).

    auto138/141/143/144 each stopped on a 4-wave 0-net streak after the SAME front had been
    consumed, and each time the diagnosis needed bespoke SQL over body_measure, w_cand_src,
    candidate and the lever-failure memo (findings 1592/1594).  This puts the three numbers
    that decide "keep sweeping vs hand off source-level work" into every cadence snapshot:

      * ``unsearched`` -- open units with no candidate row at all (0 since auto118);
      * ``dispatchable_close_cells`` -- live, un-memoized, objective-improving close cells,
        counted with the factory's OWN ``_live_close_cell_stats`` so the number cannot drift
        from what the close stage will actually dispatch;
      * ``text_exact_open_units`` -- open units owning a text-exact sourced body.  These are
        the source-level handoff targets: a close reverify cannot manufacture the missing
        section bytes (main:__init_data's ``.init 168 B vs 192 B`` is the standing example).

    A snapshot with zero unsearched units and zero dispatchable close cells is an exhaustion
    signal, not a selection bug: the next gain needs hand-authored source, not another sweep.
    """
    out = {
        "threshold": CS.CLOSE_MIN_SEQ,
        "open_units": 0, "unsearched": 0,
        "dispatchable_close_cells": 0, "close_units": 0,
        "text_exact_open_units": [],
    }
    con.row_factory = sqlite3.Row
    try:
        units = [dict(r) for r in con.execute(
            "SELECT module, name FROM unit WHERE status<>'matched'")]
        names = [f"{r['module']}:{r['name']}" for r in units]
        out["open_units"] = len(units)
        if names:
            marks = ",".join("?" * len(names))
            searched = {r[0] for r in con.execute(
                f"SELECT DISTINCT unit FROM candidate WHERE unit IN ({marks})", names)}
            out["unsearched"] = len(set(names) - searched)
            stats = CF._live_close_cell_stats(con, units)
            out["close_units"] = len(stats)
            out["dispatchable_close_cells"] = sum(v[0] for v in stats.values())
            out["text_exact_open_units"] = [r[0] for r in con.execute(
                "SELECT DISTINCT bm.unit FROM body_measure bm "
                "JOIN w_cand_src w ON w.unit=bm.unit AND w.sha1=bm.sha1 "
                "JOIN unit u ON u.module||':'||u.name=bm.unit "
                "WHERE bm.size_equal=1 AND COALESCE(bm.seq_exact,0)>=100 "
                "AND u.status<>'matched' ORDER BY bm.unit")]
    except sqlite3.Error:
        pass
    return out


def _procs() -> list[str]:
    out = subprocess.run(["ps", "-eo", "pid,etime,args"], capture_output=True, text=True).stdout
    return [ln.strip()[:200] for ln in out.splitlines()
            if ("factory_loop.py" in ln or "candidate_factory.py" in ln
                or "db_prune.py" in ln)
            and "cadence_check.py" not in ln and "forkserver" not in ln
            and "grep" not in ln][:12]


def snapshot(con: sqlite3.Connection, prefix: str) -> dict:
    con.row_factory = sqlite3.Row
    hb = con.execute("SELECT ts,phase,pass,wave,pid,note FROM factory_heartbeat "
                     "ORDER BY ts DESC LIMIT 1").fetchone()
    waves = [dict(r) for r in con.execute(
        "SELECT wave,started,finished,units,installable,cpu_s FROM candidate_wave "
        "WHERE wave LIKE ? ORDER BY started DESC LIMIT 12", (prefix + "%",))]

    net = []
    for w in waves:
        if not w["finished"]:
            continue
        rows = [dict(r) for r in con.execute("SELECT * FROM candidate WHERE wave=?", (w["wave"],))]
        gains, losses, same, new = [], [], 0, 0
        for r in rows:
            # Exclude this wave by NAME as well as ts<started: a resumed wave's rows were
            # written by the orphaned child before the adopting supervisor stamped `started`,
            # so a ts-only filter lets the wave compare against itself and report a false
            # zero-net wave (measured on auto147_101020, 2026-11-24).
            p = con.execute("SELECT * FROM candidate WHERE unit=? AND ts<? AND wave<>? "
                            "ORDER BY ts DESC LIMIT 1",
                            (r["unit"], w["started"], w["wave"])).fetchone()
            if p is None:
                new += 1
                continue
            po, wo = _obj(p), _obj(r)
            if wo > po:
                gains.append([r["unit"], list(po), list(wo)])
            elif wo < po:
                losses.append([r["unit"], list(po), list(wo)])
            else:
                same += 1
        net.append({
            "wave": w["wave"], "units": w["units"], "gains": len(gains),
            "losses": len(losses), "same": same, "new": new,
            "installable": con.execute(
                "SELECT COUNT(*) FROM candidate WHERE wave=? AND installable=1",
                (w["wave"],)).fetchone()[0],
            "gain_sample": gains[:8], "loss_sample": losses[:5],
        })

    stages = [dict(r) for r in con.execute(
        "SELECT stage, COUNT(*) AS n, SUM(improved) AS imp, SUM(installable) AS inst, "
        "ROUND(SUM(cost_s),1) AS cpu FROM candidate_try WHERE wave LIKE ? "
        "GROUP BY stage ORDER BY n DESC", (prefix + "%",))]

    return {
        "now": datetime.now().astimezone().isoformat(timespec="seconds"),
        "prefix": prefix,
        "procs": _procs(),
        "heartbeat": dict(hb) if hb else None,
        "waves": waves,
        "net": net,
        "stages": stages,
        "front": front_status(con),
    }


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--prefix", default="auto127")
    ap.add_argument("--interval", type=int, default=600)
    ap.add_argument("--log", default=str(ROOT / "scratch" / "logs" / "factory_cadence.log"))
    ap.add_argument("--once", action="store_true")
    a = ap.parse_args()
    log = Path(a.log)
    log.parent.mkdir(parents=True, exist_ok=True)
    while True:
        with log.open("a") as fh:
            fh.write(f"=== {datetime.now().astimezone().isoformat(timespec='seconds')} "
                     f"cadence: sleeping {a.interval}s ===\n")
            con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True, timeout=60)
            try:
                fh.write(json.dumps(snapshot(con, a.prefix), indent=2, default=str) + "\n")
            finally:
                con.close()
            fh.flush()
        if a.once:
            return 0
        time.sleep(a.interval)


if __name__ == "__main__":
    raise SystemExit(main())
