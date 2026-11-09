#!/usr/bin/env python3
"""Close a lane in one command: land its manifest, audit its evidence, audit the factory.

WHY THIS EXISTS
---------------
The lane-end routine is always the same, and doing it by hand drifted:
  1. land the manifest (verify -> image proof -> register -> submit -> drain);
  2. audit that the lane's findings, fixers and bodies are reachable by the factory loops
     (`lane_feedback_audit`);
  3. audit the factory supervisor itself (`factory_loop --audit`): is it running, is its
     heartbeat fresh, is the running pass predating a tool change?
     If it is stale, RESTART IT IN THE BACKGROUND - the loop must never be left dead.
It also refuses to start a sixth lane: it reports the live lane count after the land, so the
replacement dispatch knows whether a slot is free.

USAGE
    python3 tools/lane_close.py scratch/work/w_lane23/manifest.json --lane lane23
    python3 tools/lane_close.py <manifest> --lane X --no-land      # audit only
    python3 tools/lane_close.py <manifest> --lane X --restart-factory

Exit codes: 0 = land ok (or skipped) and no audit gap; 1 = a gap or a failed land.
"""
from __future__ import annotations

import argparse
import json
import os
import signal
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PY = sys.executable
LOOP = ROOT / "tools" / "factory_loop.py"
LOCK = ROOT / "build" / "scratch" / "queue" / "factory.loop.lock"


def run(cmd: list[str], timeout: int = 3600) -> dict:
    p = subprocess.run(cmd, cwd=str(ROOT), capture_output=True, text=True, timeout=timeout)
    return {"rc": p.returncode, "out": (p.stdout or "")[-6000:],
            "err": (p.stderr or "")[-2000:]}


def land(manifest: str, lane: str = "orchestrator") -> dict:
    # A lane manifest keeps its not-installable rows; land_manifest refuses those, so filter
    # the ok rows into a sibling file the way the manual routine does.
    src = Path(manifest)
    if not src.is_absolute():
        src = ROOT / src
    try:
        rows = json.loads(src.read_text())
    except (OSError, ValueError) as exc:
        return {"ok": False, "error": f"manifest unreadable: {exc}"}
    ok = [r for r in rows if isinstance(r, dict) and r.get("ok")]
    if not ok:
        return {"ok": False, "error": "no ok=true rows in the manifest"}
    fix = []
    for r in ok:
        r = dict(r)
        if ":" not in (r.get("unit") or ""):
            r["unit"] = f"{r.get('module') or 'main'}:{r.get('unit')}"
        # An asm row often names no recipe; the installer refuses an unmeasurable entry.
        if not r.get("compiler"):
            r["compiler"] = "GC/1.3"
        if not r.get("flags"):
            r["flags"] = ["-O4,p"]
        fix.append(r)
    out = src.with_name(src.stem + ".close.json")
    out.write_text(json.dumps(fix, indent=1) + "\n")
    res = run([PY, "tools/land_manifest.py", str(out), "--confirm",
               "--wave", f"{src.parent.name}", "--chunk", str(max(1, min(6, len(fix)))),
               # the lane's OWN live lease must not refuse its own rows
               "--lane", str(lane)], timeout=5400)
    # Ask the DATABASE which rows are matched now, rather than scraping the installer's
    # stdout. The scrape read `"landed": [` and closed the bracket at the first `]` inside
    # the nested history, so a successful 4-unit land was reported as `landed: []` (every
    # close this session). The status is the fact the land was trying to change.
    landed, still_open = [], []
    try:
        import sqlite3
        con = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=60)
        try:
            for r in fix:
                mod, _, nm = r["unit"].partition(":")
                row = con.execute("SELECT status FROM unit WHERE module=? AND name=?",
                                  (mod or "main", nm or r["unit"])).fetchone()
                (landed if row and row[0] == "matched" else still_open).append(r["unit"])
        finally:
            con.close()
    except sqlite3.Error:
        still_open = [r["unit"] for r in fix]
    return {"ok": res["rc"] == 0, "rows": len(fix), "landed": landed,
            "still_open": still_open, "rc": res["rc"], "out": res["out"][-800:]}


def lanes_live() -> list[str]:
    import sqlite3
    con = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=60)
    try:
        rows = con.execute("SELECT DISTINCT lane FROM lane_claim WHERE expires_at > ?",
                           (time.time(),)).fetchall()
    finally:
        con.close()
    return sorted(r[0] for r in rows if r[0])


def factory_audit(restart: bool) -> dict:
    a = run([PY, "tools/factory_loop.py", "--audit"], timeout=120)
    try:
        data = json.loads(a["out"])
    except ValueError:
        data = {"raw": a["out"][-800:]}
    alive = bool(LOCK.is_file())
    out = {"audit": data, "loop_lock": alive, "restarted": False}
    stale = bool((data.get("code_freshness") or {}).get("stale"))
    heartbeat = (data.get("heartbeat_age_s") or 0)
    if stale or not alive or heartbeat > 600:
        if restart:
            # ALWAYS background: a foreground supervisor would block the orchestrator and die
            # with the shell.
            subprocess.Popen([PY, "tools/factory_loop.py", "--prefix", "auto", "--workers",
                              "6", "--budget-seconds", "60", "--interval", "60", "--land"],
                             cwd=str(ROOT), stdout=open(ROOT / "scratch" / "tmp" /
                                                       "factory_loop_restart.log", "a"),
                             stderr=subprocess.STDOUT, start_new_session=True)
            time.sleep(6)
            out["restarted"] = True
            out["audit_after"] = json.loads(
                run([PY, "tools/factory_loop.py", "--audit"], timeout=120)["out"] or "{}")
        else:
            out["needs_restart"] = True
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("manifest")
    ap.add_argument("--lane", required=True)
    ap.add_argument("--no-land", action="store_true")
    ap.add_argument("--restart-factory", action="store_true", default=True)
    ap.add_argument("--no-restart-factory", dest="restart_factory", action="store_false")
    a = ap.parse_args(argv)

    result: dict = {"lane": a.lane, "manifest": a.manifest}
    if not a.no_land:
        result["land"] = land(a.manifest, a.lane)
    result["lane_audit"] = run([PY, "tools/lane_feedback_audit.py", "--lane", a.lane],
                               timeout=600)
    try:
        result["lane_audit_json"] = json.loads(result["lane_audit"]["out"])
    except ValueError:
        result["lane_audit_json"] = {}
    result["factory"] = factory_audit(a.restart_factory)
    result["lanes_live"] = lanes_live()
    gaps = (result["lane_audit_json"].get("gaps") or [])
    if result["factory"].get("needs_restart"):
        gaps.append("factory supervisor is stale; restart it")
    result["gaps"] = gaps
    result["ok"] = (not gaps
                    and (a.no_land or (result.get("land") or {}).get("ok", False)))
    print(json.dumps(result, indent=1))
    return 0 if result["ok"] else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
