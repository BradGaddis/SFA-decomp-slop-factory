#!/usr/bin/env python3
"""Drive a campaign over the WHOLE open corpus, forever, and prove every step.

WHY THIS EXISTS
---------------
A single factory wave only sees the units whose bodies the ledger already knows.  Two kinds
of open unit are therefore never closed no matter how long the factory runs:

  * units with NO compiling body - the factory has nothing to improve, so it can only skip
    them; they need a lift (m2c) before any search can start (22 units at the time of
    writing, tools/lift_batch.py --no-compiling-only);
  * units whose body is already exact but which nobody has priced - the ledger holds
    `installable=1` rows that no process turns into an install (tools/land_handoff.py).

This driver closes that gap by running the phases in the order the evidence says pays, one
cycle at a time, and recording a measurable before/after for each cycle:

  1. SNAPSHOT  - once per label: the per-unit best tuple of every open unit
                 (`scratch/manifests/<label>_baseline.json`), which is what
                 tools/proof_factory.py compares against.
  2. TWINS     - mechanical twin_cluster transplant: a cluster whose retail .text is
                 BYTE-IDENTICAL across modules only needs the symbols renamed, so a matched
                 sibling's source is adapted for every open sibling (3-for-1 when it hits).
  3. LIFT      - m2c + compiler matrix + score for every unit with no compiling body, one
                 run per queue blocker (text/extab/jumptable/pool).
  4. FACTORY   - one full candidate-factory pass over every open unit (`--no-window`).
  5. HARVEST   - installable hand-offs -> a manifest with the measured chain -> the LANDING
                 GATE (`install_units --prove`) -> `integrate.py --submit`.  The driver never
                 applies; a drain owns the tree, so a rejection is a finding, not a rollback.
  6. REPORT    - proof_factory over the snapshot: improved units, closed units, bytes.

Every phase writes a row to `campaign_state` (label, cycle, phase, rc, note) and every report
is stored in `campaign_report`, so the campaign's progress is a query, not a memory.

USAGE
    python3 tools/campaign_drive.py --label camp_all --workers 12 --budget-seconds 1200
    python3 tools/campaign_drive.py --label camp_all --snapshot-only
    python3 tools/campaign_drive.py --label camp_all --report-only
    python3 tools/campaign_drive.py --label camp_all --cycles 1 --phases lift,harvest

Exit status is the number of phases that failed in the last cycle (0 = clean), so a wrapper
can restart loudly instead of spinning quietly.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
PY = sys.executable
MANIFESTS = ROOT / "scratch" / "manifests"
OUT = ROOT / "scratch" / "campaign"

_SCHEMA = (
    "CREATE TABLE IF NOT EXISTS campaign_state ("
    "label TEXT NOT NULL, cycle INTEGER NOT NULL, phase TEXT NOT NULL, ts REAL NOT NULL,"
    "rc INTEGER NOT NULL, note TEXT NOT NULL DEFAULT '')",
    "CREATE TABLE IF NOT EXISTS campaign_report ("
    "label TEXT NOT NULL, cycle INTEGER NOT NULL, ts REAL NOT NULL, json TEXT NOT NULL)",
)

PHASES = ("snapshot", "reach", "twins", "lift", "factory", "harvest", "report")


def con() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=120)
    c.row_factory = sqlite3.Row
    c.execute("PRAGMA busy_timeout=120000")
    for ddl in _SCHEMA:
        c.execute(ddl)
    c.commit()
    return c


def record(c: sqlite3.Connection, label: str, cycle: int, phase: str, rc: int,
           note: str = "") -> None:
    c.execute("INSERT INTO campaign_state VALUES (?,?,?,?,?,?)",
              (label, cycle, phase, time.time(), rc, note[:900]))
    c.commit()


def run(cmd: list[str], timeout: float, env_extra: dict | None = None) -> tuple[int, str]:
    env = dict(os.environ)
    env.setdefault("SFA_NO_RECORD", "1")
    env.setdefault("MWCC_TMP", str(ROOT / "build" / "scratch" / "camp" / "tmp"))
    # The close levers are expensive and deliberately on for a campaign: a wave that never
    # climbs the last words is exactly the wave that never closes anything.
    env.setdefault("SFA_WORD_CLIMB_BUDGET", "900")
    env.setdefault("SFA_WORD_CLIMB_TRIES", "700")
    env.setdefault("SFA_CLOSE_REVERIFY", "8")
    if env_extra:
        env.update(env_extra)
    try:
        p = subprocess.run(cmd, cwd=str(ROOT), capture_output=True, text=True,
                           timeout=timeout, env=env)
        return p.returncode, (p.stdout + p.stderr)[-4000:]
    except subprocess.TimeoutExpired:
        return 124, f"timeout after {timeout:.0f}s: {' '.join(cmd[:4])}"
    except OSError as exc:
        return 125, f"{type(exc).__name__}: {exc}"


# ------------------------------------------------------------------ 1. snapshot

def best_tuple(c: sqlite3.Connection, unit: str):
    return c.execute(
        "SELECT size_equal, multiset_equal, seq_exact, folded_exact FROM body_measure "
        "WHERE unit=? ORDER BY size_equal DESC, COALESCE(multiset_equal,-1) DESC, "
        "COALESCE(seq_exact,-1) DESC, COALESCE(folded_exact,-1) DESC, ts DESC LIMIT 1",
        (unit,)).fetchone()


def snapshot(label: str, refresh: bool = False) -> dict:
    """Write the per-unit baseline every later report is measured against."""
    path = MANIFESTS / f"{label}_baseline.json"
    c = con()
    try:
        units = [f"{r['module']}:{r['name']}" for r in c.execute(
            "SELECT module, name FROM unit WHERE status<>'matched' ORDER BY module, name")]
        baseline = {}
        for u in units:
            r = best_tuple(c, u)
            baseline[u] = {
                "size_equal": None if r is None else int(r["size_equal"]),
                "multiset_equal": None if r is None else int(r["multiset_equal"]),
                "seq": None if r is None else r["seq_exact"],
                "folded": None if r is None else r["folded_exact"],
            }
    finally:
        c.close()
    if path.exists() and not refresh:
        old = json.loads(path.read_text())
        # A campaign snapshot must not shrink when units install: the report counts a unit as
        # CLOSED by its unit.status, so dropping it from `units` would lose that credit.
        merged = old.get("baseline") or {}
        for u, v in baseline.items():
            merged.setdefault(u, v)
        snap = {"label": label, "ts": old.get("ts") or time.time(),
                "units": sorted(merged), "baseline": merged}
    else:
        snap = {"label": label, "ts": time.time(), "units": sorted(baseline),
                "baseline": baseline}
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(snap, indent=1) + "\n")
    return {"path": str(path), "units": len(snap["units"]),
            "no_compiling_body": sum(1 for v in snap["baseline"].values()
                                     if not (v.get("seq") or 0) and not (v.get("folded") or 0))}


# ------------------------------------------------------------------ 1b. reachability

def reach_phase() -> dict:
    """Fail fast: a cycle over a corpus the factory cannot touch must say so, not report 0.

    `unreachable` is the count of open units with no ladder rung (config-denied, no body and
    no untried acquisition, or a compiling body plus an unrung residual class).  The toolbox
    half (`fixers_unrung`) is the same contract for the fixers themselves.
    """
    try:
        import audit_reachability as A  # noqa: PLC0415
    except Exception as exc:  # noqa: BLE001 - missing tool is a hard failure, not a skip
        return {"rc": 1, "error": f"{type(exc).__name__}: {exc}"}
    res = A.audit()
    A.store(res)
    return {"rc": 0 if not res["unreachable"] and not res["fixers_unrung"] else 1,
            "units_open": res["units_open"], "by_class": res["by_class"],
            "unreachable": [r["unit"] for r in res["unreachable"]][:20],
            "fixers_unrung": res["fixers_unrung"][:20]}


# ------------------------------------------------------------------ 2. twins

def _module_number(name: str) -> str | None:
    m = re.match(r"^(?:fn|lbl)_(\d+)_", name)
    return m.group(1) if m else None


def twin_transplant(label: str, cycle: int) -> dict:
    """Mechanical cluster transplant: identical retail .text, different module symbols.

    `twin_cluster` groups units whose retail `.text` is byte-identical.  Across modules the
    only difference is the symbol naming convention (`fn_19_*`/`lbl_19_*` in mbg0,
    `fn_20_*` in mbg1, ...), so a matched sibling's source with the module number rewritten
    is the SAME body.  Nothing is guessed: the translation is the sibling's own source and
    the result is measured and only kept when it is exact.
    """
    c = con()
    try:
        clusters: dict[str, list[dict]] = {}
        for r in c.execute(
                "SELECT t.cluster, t.unit, t.module, t.name, u.status, u.c_path "
                "FROM twin_cluster t LEFT JOIN unit u "
                "  ON u.module=t.module AND u.name=t.name"):
            clusters.setdefault(r["cluster"], []).append(dict(r))
        recipe = {}
        for f, key in (("unit_mw.json", "mw"), ("unit_flags.json", "flags"),
                       ("unit_post.json", "post")):
            try:
                recipe[key] = json.loads((ROOT / "config" / "GF7E01" / f).read_text())
            except (OSError, json.JSONDecodeError):
                recipe[key] = {}
    finally:
        c.close()

    work = OUT / label / "twins"
    work.mkdir(parents=True, exist_ok=True)
    rows: list[dict] = []
    for cluster, members in clusters.items():
        donors = [m for m in members
                  if m["status"] == "matched" and m["c_path"] and (ROOT / m["c_path"]).is_file()]
        opens = [m for m in members if m["status"] != "matched"]
        if not donors or not opens:
            continue
        donor = donors[0]
        src_path = ROOT / donor["c_path"]
        try:
            text = src_path.read_text(errors="replace")
        except OSError:
            continue
        dn = _module_number(donor["name"])
        if not dn:
            continue
        for tgt in opens:
            tn = _module_number(tgt["name"])
            if not tn or tn == dn:
                continue
            adapted = (text.replace(f"fn_{dn}_", f"fn_{tn}_")
                           .replace(f"lbl_{dn}_", f"lbl_{tn}_"))
            if adapted == text:
                continue
            out = work / f"{tgt['name']}{src_path.suffix}"
            out.write_text(adapted)
            stem = donor["name"]
            post = recipe["post"].get(donor["unit"]) or recipe["post"].get(stem) or ""
            for a, b in ((f"src/{stem}.o", f"src/{tgt['name']}.o"),
                         (f"obj/{stem}.o", f"obj/{tgt['name']}.o")):
                post = post.replace(a, b)
            rows.append({
                "unit": tgt["unit"], "src": str(out.relative_to(ROOT)),
                "compiler": recipe["mw"].get(donor["unit"]) or recipe["mw"].get(stem),
                "flags": recipe["flags"].get(donor["unit"]) or recipe["flags"].get(stem),
                "post": post,
                "provenance": f"twin_cluster {cluster[:12]}: renamed sibling {donor['unit']}",
            })
    return {"candidates": len(rows), "manifest": _write(work / "manifest.json", rows)}


def _write(path: Path, rows: list[dict]) -> str:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(rows, indent=1) + "\n")
    return str(path)


# ------------------------------------------------------------------ 3. lift

def lift_phase(label: str, cycle: int, jobs: int, limit: int) -> dict:
    """Give every unit with no compiling body one, via m2c + the compiler matrix."""
    work = OUT / label / f"lift_{cycle}"
    work.mkdir(parents=True, exist_ok=True)
    results = {}
    total_exact = 0
    for blocker in ("text", "extab", "jumptable", "pool"):
        manifest = work / f"{blocker}.json"
        rc, out = run([PY, "tools/lift_batch.py", "--blocker", blocker,
                       "--band", "1073741824", "--limit", str(limit),
                       "--jobs", str(jobs), "--no-compiling-only",
                       "--manifest", str(manifest),
                       "--best", str(work / f"{blocker}_best.json")], timeout=6 * 3600)
        exact = 0
        try:
            exact = len(json.loads(manifest.read_text()))
        except (OSError, ValueError):
            exact = 0
        total_exact += exact
        results[blocker] = {"rc": rc, "exact": exact,
                            "tail": out.strip().splitlines()[-1:] if out else []}
    return {"blockers": results, "exact": total_exact, "dir": str(work)}


# ------------------------------------------------------------------ 4. factory

def factory_phase(label: str, cycle: int, workers: int, budget: float, rounds: str,
                  interval: float) -> dict:
    wave_prefix = f"{label}c{cycle}"
    rc, out = run([PY, "tools/factory_loop.py", "--prefix", wave_prefix,
                   "--once", "--workers", str(workers),
                   "--budget-seconds", str(budget), "--rounds", rounds,
                   "--status-filter", "asm", "--no-window", "--order", "size-asc",
                   "--interval", str(interval)],
                  timeout=96 * 3600)
    return {"rc": rc, "wave_prefix": wave_prefix, "tail": out.strip().splitlines()[-3:]}


# ------------------------------------------------------------------ 5. harvest

def _prove_and_submit(manifest: str, wave: str) -> dict:
    rc, out = run([PY, "tools/install_units.py", "--manifest", manifest,
                   "--prove", "--wave", wave], timeout=4 * 3600)
    if rc != 0:
        return {"stage": "prove", "rc": rc, "tail": out.strip().splitlines()[-4:]}
    rc2, out2 = run([PY, "tools/integrate.py", "--submit", manifest, "--wave", wave],
                    timeout=600)
    return {"stage": "submit", "prove_rc": rc, "submit_rc": rc2,
            "tail": out2.strip().splitlines()[-4:]}


def harvest_phase(label: str, cycle: int, extra_manifests: list[str]) -> dict:
    """Price every known-exact body through the LANDING gate and queue the ones that pass."""
    out: dict = {"manifests": []}
    # a) hand-off rows the factory/ledger already recorded
    land = ROOT / "scratch" / "manifests" / f"land_{label}c{cycle}.json"
    rc, text = run([PY, "tools/land_handoff.py", "--wave", f"{label}c{cycle}"],
                   timeout=3 * 3600)
    info = {"source": "handoff", "rc": rc}
    try:
        info.update({k: v for k, v in json.loads(text.strip().splitlines()[-1]).items()
                     if k in ("units", "rc", "manifest", "skipped", "post_attached")})
    except (ValueError, IndexError):
        info["tail"] = text.strip().splitlines()[-3:]
    if rc == 0 and land.is_file() and info.get("units"):
        if (info.get("units") or 0) > 0:
            info["landing"] = _prove_and_submit(str(land), f"{label}c{cycle}")
    out["manifests"].append(info)
    # b) this cycle's own manifests (twins + lift hits)
    for m in extra_manifests:
        if not Path(m).is_file():
            continue
        try:
            n = len(json.loads(Path(m).read_text()))
        except (OSError, ValueError):
            n = 0
        if not n:
            continue
        wave = f"{label}c{cycle}"
        out["manifests"].append({"source": m, "units": n,
                                 "landing": _prove_and_submit(m, wave)})
    return out


# ------------------------------------------------------------------ 6. report

def report(label: str, cycle: int, record_row: bool = True) -> dict:
    base = MANIFESTS / f"{label}_baseline.json"
    if not base.is_file():
        return {"error": "no baseline; run --snapshot-only first"}
    rc, out = run([PY, "tools/proof_factory.py", "--files", str(base), "--json"],
                  timeout=1800)
    data: dict = {"rc": rc}
    try:
        data.update(json.loads(out))
    except ValueError:
        data["tail"] = out.strip().splitlines()[-5:]
    if record_row and rc == 0:
        c = con()
        try:
            c.execute("INSERT INTO campaign_report VALUES (?,?,?,?)",
                      (label, cycle, time.time(), json.dumps(data)))
            c.commit()
        finally:
            c.close()
    return data


# ------------------------------------------------------------------ driver

def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--label", default="camp_all")
    ap.add_argument("--workers", type=int, default=12)
    ap.add_argument("--budget-seconds", type=float, default=1200.0)
    ap.add_argument("--rounds", default="3")
    ap.add_argument("--interval", type=float, default=120.0)
    ap.add_argument("--lift-limit", type=int, default=80)
    ap.add_argument("--cycles", type=int, default=0, help="0 = forever")
    ap.add_argument("--phases", default=",".join(PHASES),
                    help=f"comma list from {','.join(PHASES)}")
    ap.add_argument("--refresh-baseline", action="store_true")
    ap.add_argument("--snapshot-only", action="store_true")
    ap.add_argument("--report-only", action="store_true")
    ap.add_argument("--sleep-between-cycles", type=float, default=0.0)
    a = ap.parse_args(argv)
    phases = [p.strip() for p in a.phases.split(",") if p.strip()]
    bad = [p for p in phases if p not in PHASES]
    if bad:
        print(f"unknown phase(s): {bad}; known: {list(PHASES)}")
        return 2

    if a.snapshot_only:
        print(json.dumps(snapshot(a.label, a.refresh_baseline), indent=1))
        return 0
    if a.report_only:
        print(json.dumps(report(a.label, -1), indent=1))
        return 0

    OUT.mkdir(parents=True, exist_ok=True)
    cycles = 0
    failures = 0
    while True:
        cycles += 1
        failures = 0
        print(json.dumps({"label": a.label, "cycle": cycles,
                          "started": time.strftime("%Y-%m-%d %H:%M:%S")}))
        sys.stdout.flush()
        c = con()
        try:
            if "snapshot" in phases:
                info = snapshot(a.label, a.refresh_baseline and cycles == 1)
                record(c, a.label, cycles, "snapshot", 0, json.dumps(info))
                print(json.dumps({"snapshot": info}))
            extra: list[str] = []
            if "reach" in phases:
                info = reach_phase()
                record(c, a.label, cycles, "reach", info.get("rc", 1), json.dumps(info))
                failures += info.get("rc", 1)
                print(json.dumps({"reach": info}))
            if "twins" in phases:
                info = twin_transplant(a.label, cycles)
                record(c, a.label, cycles, "twins", 0, json.dumps(info))
                if info.get("candidates"):
                    extra.append(info["manifest"])
                print(json.dumps({"twins": info}))
            if "lift" in phases:
                info = lift_phase(a.label, cycles, a.workers, a.lift_limit)
                rc = 0 if all(v["rc"] == 0 for v in info["blockers"].values()) else 1
                record(c, a.label, cycles, "lift", rc, json.dumps(info))
                failures += rc
                for b in info["blockers"]:
                    p = OUT / a.label / f"lift_{cycles}" / f"{b}.json"
                    if p.is_file():
                        extra.append(str(p))
                print(json.dumps({"lift": info}))
            if "factory" in phases:
                info = factory_phase(a.label, cycles, a.workers, a.budget_seconds,
                                     a.rounds, a.interval)
                record(c, a.label, cycles, "factory", info["rc"], json.dumps(info))
                failures += 1 if info["rc"] else 0
                print(json.dumps({"factory": info}))
            if "harvest" in phases:
                info = harvest_phase(a.label, cycles, extra)
                landed = sum(1 for m in info["manifests"]
                             if (m.get("landing") or {}).get("submit_rc") == 0)
                record(c, a.label, cycles, "harvest", 0, json.dumps(info))
                print(json.dumps({"harvest": info, "manifests_queued": landed}))
            if "report" in phases:
                info = report(a.label, cycles)
                record(c, a.label, cycles, "report", info.get("rc", 0), json.dumps(info))
                print(json.dumps({"report": info}))
        finally:
            c.close()
        sys.stdout.flush()
        if a.cycles and cycles >= a.cycles:
            break
        if a.sleep_between_cycles:
            time.sleep(a.sleep_between_cycles)
    return 0 if not failures else min(failures, 125)


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
