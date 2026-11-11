#!/usr/bin/env python3
"""Give a lane its starting bodies BEFORE it starts: run the factory on its units first.

The candidate factory exists to lift code so lanes do not derive it. A lane that begins on a
cold unit spends its first hour re-doing work the factory can do in two minutes, so the
orchestrator prepares the ground first:

    python3 tools/lane_prepare.py --units main:a,main:b,m8:c --workers 4

Runs `candidate_factory --units ... --include-claimed` (compiles only - it never lands and
never touches the build tree), then prints, per unit, the factory's best body with its wave and
tuple, i.e. exactly what `lane_brief` would hand the lane as `start_from`. The dispatch prompt
then names those files, so the lane's first edit is on lifted code.

Exit status is 0 when every requested unit has at least one body; 2 otherwise (the prompt can
still be sent, but the missing units will start cold and that is worth knowing).
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))


def prepare(units: list[str], workers: int = 4, budget_seconds: float = 30.0,
            jobs: int = 1, lane: str = "") -> dict:
    wave = f"lane_prep_{time.strftime('%H%M%S')}"
    log = ROOT / "scratch" / "tmp" / f"{wave}.log"
    log.parent.mkdir(parents=True, exist_ok=True)
    cmd = [sys.executable, str(ROOT / "tools" / "candidate_factory.py"),
           "--wave", wave, "--units", ",".join(units), "--include-claimed",
           "--limit", str(len(units)), "--workers", str(workers),
           "--budget-seconds", str(budget_seconds), "--jobs", str(jobs)]
    started = time.time()
    with open(log, "w", encoding="utf-8") as sink:
        rc = subprocess.run(cmd, cwd=str(ROOT), stdout=sink,
                            stderr=subprocess.STDOUT).returncode
    # Ask the same tool the lane will ask, so the answer cannot disagree with the brief.
    import lane_brief  # noqa: PLC0415
    out = {"wave": wave, "rc": rc, "seconds": round(time.time() - started, 1),
           "log": str(log.relative_to(ROOT)), "units": {}}
    for unit in units:
        try:
            brief = lane_brief.brief(unit, bodies=1)
            out["units"][unit] = brief.get("start_from") or {
                "src": None, "rule": brief.get("bodies_rank") or "no body produced"}
        except Exception as exc:  # noqa: BLE001 - a missing body is data, not a crash
            out["units"][unit] = {"src": None, "error": f"{type(exc).__name__}: {exc}"[:200]}
    # A DENIED unit cannot produce a body by design (config/<ver>/unit_deny.json), so counting it
    # made a wave of three good bodies report `ready: false` and pushed the caller to improvise
    # units outside the factory. Denied units are named separately and do not decide readiness.
    # A blocked unit cannot produce a body by design (deny list, blacklist or the
    # build-breaking registry).  This used to read only unit_deny.json, so a blacklisted
    # unit looked ready and the lane was dispatched onto work the gate refuses.
    denied = set()
    try:
        from blocked_units import blocked_units  # noqa: PLC0415
        blocked = blocked_units()
        denied = {u for u in out["units"] if u in blocked}
    except Exception:  # noqa: BLE001 - a missing registry must not break preparation
        denied = set()
    out["denied"] = sorted(u for u in out["units"] if u in denied)
    for u in out["denied"]:
        out["units"][u] = {"src": None, "denied": True,
                           "rule": ("this unit is blocked (deny, blacklist or "
                                    "build-breaking registry): the factory will not "
                                    "produce a body for it, pick another unit")}
    # A unit another lane already holds, or one that is already matched, cannot be a fresh
    # assignment: `lane_prepare` used to report `ready: true` for a wave a live lane held, so a
    # duplicate lane was spawned and denied 10/10 at claim time (lane193 #575). Report them
    # here and keep them out of the readiness decision.
    taken: dict[str, str] = {}
    try:
        import sqlite3 as _sq  # noqa: PLC0415
        _con = _sq.connect(ROOT / "scratch" / "data" / "project.db", timeout=20)
        try:
            _now = time.time()
            for u in out["units"]:
                mod, _, nm = u.partition(":")
                row = _con.execute("select lane, expires_at from lane_claim where unit=?",
                                   (u,)).fetchone()
                # A claim held by THIS lane is the reservation that made the wave, not a
                # conflict: counting it as taken turned every atomically-claimed wave into
                # `ready: false` with no bodies at all.
                if row and (row[1] is None or row[1] > _now) and row[0] != lane:
                    taken[u] = f"live claim by {row[0]}"
                    continue
                st = _con.execute("select status from unit where module=? and name=?",
                                  (mod, nm)).fetchone()
                if st and st[0] == "matched":
                    taken[u] = "already matched"
        finally:
            _con.close()
    except Exception:  # noqa: BLE001 - a claim lookup must not break preparation
        taken = {}
    out["taken"] = taken
    for u, why in taken.items():
        out["units"][u] = {"src": None, "taken": True,
                           "rule": (f"{why}: this unit is not a fresh assignment - pick "
                                    f"another one (lane_pick --claim reserves a wave atomically)")}
    prepared = {u: v for u, v in out["units"].items()
                if u not in denied and u not in taken}
    out["ready"] = all((v or {}).get("src") for v in prepared.values()) if prepared else False
    out["ready_means"] = ("every non-denied, non-taken unit has a factory body to start from")
    if taken:
        out["taken_means"] = ("these units are held by a live lane or already matched; they are "
                              "NOT part of this wave")
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", required=True, help="comma-separated module:name list")
    ap.add_argument("--lane", default="", help="the lane this wave is for: its own claims are not conflicts")
    ap.add_argument("--workers", type=int, default=4)
    ap.add_argument("--budget-seconds", type=float, default=30.0)
    ap.add_argument("--jobs", type=int, default=1)
    a = ap.parse_args(argv)
    units = [u.strip() for u in a.units.split(",") if u.strip()]
    if not units:
        raise SystemExit("--units is empty")
    out = prepare(units, a.workers, a.budget_seconds, a.jobs, a.lane)
    # The dispatch prompt tells a lane its prepared bodies are in scratch/work/w_<lane>/, and
    # until now nothing created that directory: the lane looked, found nothing, and fell back
    # to the factory body without the brief it was promised (lane263 #800). Write the brief
    # there so the promise is true.
    if a.lane:
        out_dir = ROOT / "scratch" / "work" / f"w_{a.lane}"
        try:
            out_dir.mkdir(parents=True, exist_ok=True)
            (out_dir / "prepare.json").write_text(json.dumps(out, indent=1, default=str) + "\n")
            (out_dir / "prepare.md").unlink(missing_ok=True)  # never leave a markdown file
            out["out_dir"] = str(out_dir.relative_to(ROOT))
            out["out_dir_means"] = ("the brief is also on disk at prepare.json in this directory; "
                                    "write your manifest here")
        except OSError as exc:
            out["out_dir_error"] = str(exc)[:200]
    print(json.dumps(out, indent=1, default=str))
    return 0 if out["ready"] else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
