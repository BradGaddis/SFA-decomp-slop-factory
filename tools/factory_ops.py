#!/usr/bin/env python3
"""Operations around the candidate factory: its heartbeat, its audit, its invalidation.

WHY THIS EXISTS
---------------
`factory_loop.py` runs the factory continuously; `candidate_factory.py` runs one wave.
Neither can answer the questions the orchestrator asks between lanes:

  * is the loop alive, and how far through the code is it?      -> heartbeat_status
  * is it still using current information, or is it blind?      -> audit
  * the inputs changed - which units should be re-searched?     -> invalidate
  * it says a unit is installable - is that still true?         -> installable_verify
  * is a 60-second budget actually buying anything?             -> calibration
  * which open units now share one body?                        -> body_twin
  * which registered rules are net negative?                    -> rule_revalidate
  * a tool is broken - where do lanes report it?                -> defect_add

The design rule: every answer here is a DECISION with a fix, not a dashboard.  An
audit row carries the tool call that clears it; an invalidate call says how many
units it re-opened; a verify row says whether the gate still agrees.

USAGE
    python3 tools/factory_ops.py --heartbeat
    python3 tools/factory_ops.py --audit
    python3 tools/factory_ops.py --invalidate --blocker text --reason "new materialiser"
    python3 tools/factory_ops.py --ready
    python3 tools/factory_ops.py --verify --limit 5
    python3 tools/factory_ops.py --twins
    python3 tools/factory_ops.py --rules
    python3 tools/factory_ops.py --self-test
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
for _p in (ROOT / "tools", ROOT / "tools" / "mcp"):
    if str(_p) not in sys.path:
        sys.path.insert(0, str(_p))

os.environ.setdefault("SFA_NO_RECORD", "1")
os.environ.setdefault("MWCC_TMP", str(ROOT / "build" / "scratch" / "cand" / "tmp"))

CONFIG = ROOT / "config" / "GF7E01"
HEARTBEAT_STALE_S = 180.0       # the loop beats every 5-15 s; three minutes is dead
PASS_STALE_S = 45 * 60.0        # a wave with no end and no progress for 45 min is stuck

_CAL_SCHEMA = """
CREATE TABLE IF NOT EXISTS factory_calibration (
    budget_s   REAL NOT NULL,
    unit       TEXT NOT NULL,
    built      INTEGER NOT NULL DEFAULT 0,
    size_equal INTEGER NOT NULL DEFAULT 0,
    multiset_equal INTEGER NOT NULL DEFAULT 0,
    seq_exact  REAL,
    folded_exact REAL,
    compiles   INTEGER NOT NULL DEFAULT 0,
    cost_s     REAL NOT NULL DEFAULT 0,
    ts         REAL NOT NULL,
    PRIMARY KEY (budget_s, unit)
);
"""


_FACTORY_MODULES = ("candidate_factory.py", "factory_loop.py", "cand_search.py",
                    "body_sweep.py", "cpp_gen.py", "lift_matrix.py",
                    "mcp/handlers/glob.py", "mcp/handlers/piece.py",
                    "mcp/handlers/granular.py",
                    "mcp/handlers/diffkit.py",
                    "mcp/handlers/prior.py", "mcp/handlers/efficacy.py",
                    "mcp/handlers/fanout.py")
# The factory must never drive a tree build or an install.  Match CALLS/imports, not prose
# ("submit through land_manifest" is a hint, not a build).
_FORBIDDEN_BUILD = re.compile(
    r"^\s*(?:import|from)\s+(?:land_manifest|integrate|install_units)\b"
    r"|\bland_manifest\.land\b"
    r"|[\"']tools/(?:integrate|install_units)\.py[\"']"
    r"|\bimage_proof\s*\(", re.M)


def factory_build_offenders() -> list[str]:
    """Factory modules whose source calls a tree build/install path. Empty is the invariant."""
    out = []
    for rel in _FACTORY_MODULES:
        try:
            text = (ROOT / "tools" / rel).read_text(errors="replace")
        except OSError:
            continue
        if _FORBIDDEN_BUILD.search(text):
            out.append(rel)
    return out


def connect(busy_ms: int | None = None):
    import db  # noqa: PLC0415
    con = db.connect()
    if busy_ms is not None:
        # `db.connect()` waits 120 s for a writer. That is right for a measurement and wrong
        # for a bookkeeping insert: the MCP capture cap kills the call at 30-60 s and the
        # caller sees "handler exceeded 30s; long work belongs in a job tool" instead of
        # "the project database is write-locked" (defect #983). A short wait turns a hang
        # into a diagnosable refusal.
        con.execute(f"PRAGMA busy_timeout={int(busy_ms)}")
    db.ensure_schema(con)
    con.executescript(_CAL_SCHEMA)
    con.commit()
    return con


def _rel(value) -> str:
    try:
        return str(Path(value).resolve().relative_to(ROOT))
    except (OSError, ValueError):
        return str(value or "")


# --------------------------------------------------------------------------- heartbeat

def _classify_installable(rows: list[dict], now: float | None = None
                          ) -> tuple[list[dict], list[dict], list[dict]]:
    """Split installable rows into unleased / idle-leased / live-leased.

    The factory works a lease whose BEAT is older than BEAT_STALE_MINUTES
    (`cand_search.claimed_units`), but `submit` refuses ANY non-expired lease
    (`integrate.py:200`, verdict != expired).  A 100 % body can therefore be produced and
    handed off while the heartbeat says "nothing for the orchestrator to land", solely
    because its lease has not expired yet.  Measured 2026-11-20: auto123 closed
    main:auto_fn_800E3DEC_text at 14:11:50 while orch_score_c had not beaten the lease
    since 13:49:14; the lease did not expire until 15:19:14.  Name that third state so
    the row can be reaped or force-submitted instead of disappearing into the queue.
    """
    try:
        import cand_search as CS  # noqa: PLC0415 - same stale window as selection/guard
        stale_s = float(CS.claim_stale_seconds())
    except Exception:  # noqa: BLE001 - the documented default is 15 minutes
        stale_s = 900.0
    now = time.time() if now is None else now
    unleased: list[dict] = []
    idle: list[dict] = []
    live: list[dict] = []
    for row in rows:
        beat = float(row.get("lease_beat") or 0.0)
        if not row.get("leased_by"):
            row["lease_idle"] = False
            unleased.append(row)
        elif now - beat > stale_s:
            row["lease_idle"] = True
            idle.append(row)
        else:
            row["lease_idle"] = False
            live.append(row)
    return unleased, idle, live


def heartbeat_status(log_tail: int = 0) -> dict:
    """Is the loop alive, what is it doing, and what has it found that needs an install."""
    try:
        import factory_loop as FL  # noqa: PLC0415 - the loop owns its own state
    except Exception as exc:  # noqa: BLE001
        return {"error": f"cannot read factory_loop: {type(exc).__name__}: {exc}"[:200]}
    con = connect()
    try:
        beat = con.execute(
            "SELECT ts, phase, pass, wave, pid, note FROM factory_heartbeat "
            "ORDER BY ts DESC LIMIT 1").fetchone()
        # The reported queue is a notice log; a notice is only actionable while the unit
        # is still open.  An orchestrator that chases a matched unit wastes a lane.
        pending = [dict(r) for r in con.execute(
            "SELECT f.unit, f.wave, f.ts FROM factory_reported f JOIN unit u "
            "  ON u.module||':'||u.name = f.unit WHERE u.status<>'matched' "
            "ORDER BY f.ts")]
        open_units = con.execute(
            "SELECT COUNT(*) FROM unit WHERE status IN ('asm','needs-tu') "
            "AND text_size>0").fetchone()[0]
        installable = [dict(r) for r in con.execute(
            "SELECT c.wave, c.unit, c.seq_exact, c.folded_exact, c.ts, c.path, "
            "       (SELECT l.lane FROM lane_claim l WHERE l.unit=c.unit "
            "         AND l.expires_at > strftime('%s','now') LIMIT 1) AS leased_by, "
            "       (SELECT l.beat FROM lane_claim l WHERE l.unit=c.unit "
            "         AND l.expires_at > strftime('%s','now') LIMIT 1) AS lease_beat "
            "FROM candidate c JOIN unit u ON u.module||':'||u.name = c.unit "
            "WHERE c.installable=1 AND u.status<>'matched' ORDER BY c.ts DESC LIMIT 50")]
        last_wave = con.execute(
            "SELECT wave, started, finished, units, installable, cpu_s "
            "FROM candidate_wave ORDER BY started DESC LIMIT 1").fetchone()
    finally:
        con.close()
    unleased, idle_leased, live_leased = _classify_installable(installable)
    hb = dict(beat) if beat else None
    age = round(time.time() - hb["ts"], 1) if hb else None
    alive = bool(hb and hb.get("pid") and Path(f"/proc/{hb['pid']}").exists())
    try:
        cov = FL.coverage()
    except Exception:  # noqa: BLE001 - coverage is advisory
        cov = {}
    state = {}
    try:
        state = json.loads(Path(FL.STATE).read_text())
    except (OSError, ValueError):
        state = {}
    current = state.get("current") or {}
    progress = {}
    if current.get("wave"):
        con = connect()
        try:
            row = con.execute(
                "SELECT COUNT(*), COALESCE(SUM(installable),0) FROM candidate WHERE wave=?",
                (current["wave"],)).fetchone()
            progress = {"wave": current["wave"], "pass": current.get("pass"),
                        "rows": int(row[0] or 0), "installable": int(row[1] or 0)}
        finally:
            con.close()
    verdict, hint = "healthy", ""
    if not hb:
        verdict, hint = "no-heartbeat", "start factory_loop.py --prefix auto"
    elif not alive:
        verdict, hint = "dead", ("the heartbeat names a pid that is gone; restart "
                                 "factory_loop.py")
    elif age and age > HEARTBEAT_STALE_S:
        verdict, hint = "stalled", (f"last beat {age:.0f}s ago; the loop beats every 5-15s - "
                                    f"check job_log or restart it")
    elif hb.get("phase") == "running" and hb.get("pass"):
        hint = "a pass is running; installable rows appear in `pending_installable`"
    return {"verdict": verdict, "hint": hint,
            "heartbeat": {**hb, "age_s": age, "pid_alive": alive} if hb else None,
            "coverage": cov, "current_pass": progress,
            "last_wave": dict(last_wave) if last_wave else None,
            "pending_installable": pending,
            "installable_not_landed": installable,
            "idle_leased_installable": [r["unit"] for r in idle_leased],
            "open_units": open_units,
            # A row a lane lease holds is NOT the orchestrator's to land by default: submit
            # refuses it ("refusing units another lane holds a live lease on"), so listing
            # it as installable made the audit chase one unit twice and report "submit
            # failed" as if the manifest were broken (main:auto_fn_80019C7C_text, held by
            # laneExtabI).  An IDLE lease is a different case: the factory works it (a beat
            # older than 15 min is a reservation, not work) yet submit still refuses it until
            # it expires or is forced.  Name that state instead of reporting "nothing to
            # land" while a verified 100 % body is sitting in installable_handoff.
            "next": ("install the verified unleased rows with land_manifest" if unleased
                     else (f"{len(idle_leased)} verified row(s) behind IDLE lease(s): "
                           + ", ".join(f"{r['unit']} ({r['leased_by']})"
                                       for r in idle_leased[:3])
                           + " - reap the stale lease or submit with --force" if idle_leased
                           else ("every installable row is leased by a live lane; nothing "
                                 "for the orchestrator to land" if live_leased
                                 else "nothing to install yet: read candidate_frontier")))}


# ------------------------------------------------------------------------------- audit

def restart(prefix: str = "auto", workers: int = 6, budget_seconds: float = 20.0,
            interval: float = 60.0, land: bool = False, force: bool = False,
            wait_s: float = 25.0) -> dict:
    """Restart the supervisor with the CURRENT tools, and prove it came back.

    The audit's `config-current` / `code_freshness` warning means the running pass started
    before the tools it uses changed. Doing that by hand (kill, clear the lock, relaunch) has
    twice left a live process holding a lock nobody could see, and once killed the caller's
    own shell. This starts a NEW session leader, removes a dead lock only, and reports the new
    pid plus the first fresh heartbeat - so "restart after a tool change" is one call.

    `land` defaults to False: the factory's job is to GENERATE and verify code (it writes
    candidate rows, compiles them and proves the tuple); installing is the orchestrator's job.
    A restart that silently re-enabled landing queued waves nobody asked for.
    """
    import subprocess  # noqa: PLC0415
    lock = ROOT / "build" / "scratch" / "queue" / "factory.loop.lock"
    killed: list[int] = []
    if lock.is_file():
        try:
            pid = int(lock.read_text().strip() or 0)
        except (OSError, ValueError):
            pid = 0
        alive = bool(pid) and Path(f"/proc/{pid}").exists()
        if alive and not force:
            return {"restarted": False, "reason": "a supervisor is already alive",
                    "pid": pid,
                    "hint": "pass force=true to replace it (e.g. after a fixer change)"}
        if alive:
            for sig in (15, 9):
                try:
                    os.kill(pid, sig)
                except OSError:
                    break
                time.sleep(1.5)
                if not Path(f"/proc/{pid}").exists():
                    break
            killed.append(pid)
        lock.unlink(missing_ok=True)
    log = ROOT / "scratch" / "tmp" / "factory_loop_restart.log"
    log.parent.mkdir(parents=True, exist_ok=True)
    argv = [sys.executable, "-u", str(ROOT / "tools" / "factory_loop.py"),
            "--prefix", prefix, "--workers", str(int(workers)),
            "--budget-seconds", str(float(budget_seconds)),
            "--interval", str(float(interval))]
    if land:
        argv.append("--land")
    with log.open("ab") as fh:
        proc = subprocess.Popen(argv, cwd=str(ROOT), stdout=fh, stderr=fh,
                                stdin=subprocess.DEVNULL, start_new_session=True)
    deadline = time.time() + max(5.0, float(wait_s))
    hb = {}
    while time.time() < deadline:
        time.sleep(2.0)
        hb = heartbeat_status()
        beat = hb.get("heartbeat") or {}
        if beat.get("pid") == proc.pid and (beat.get("age_s") or 1e9) < 30:
            break
    beat = hb.get("heartbeat") or {}
    return {"restarted": True, "pid": proc.pid, "killed": killed,
            "heartbeat_pid": beat.get("pid"), "heartbeat_age_s": beat.get("age_s"),
            "phase": beat.get("phase"), "wave": beat.get("wave"),
            "coverage": hb.get("coverage"), "log": str(log.relative_to(ROOT))}


def _config_newest() -> float:
    newest = 0.0
    for name in ("unit_mw.json", "unit_flags.json", "unit_post.json"):
        try:
            newest = max(newest, (CONFIG / name).stat().st_mtime)
        except OSError:
            continue
    return newest


def audit(verify_installable: int = 0) -> dict:
    """Every way the running factory can be silently wrong, each with the fix.

    Read-only and fast unless `verify_installable` is non-zero: that re-runs the install
    predicate on that many installable rows, which is the only way to catch a candidate
    that was green before a config or fixer change and is refused now.
    """
    checks: list[dict] = []

    def add(ident: str, status: str, detail: str, fix: str = "") -> None:
        checks.append({"id": ident, "status": status, "detail": detail, "fix": fix})

    hb = heartbeat_status()
    if hb.get("verdict") == "healthy":
        add("loop-alive", "ok", f"heartbeat {hb['heartbeat']['age_s']}s old, pid alive")
    elif hb.get("verdict") == "no-heartbeat":
        add("loop-alive", "error", "no heartbeat has ever been written",
            "python3 tools/factory_loop.py --prefix auto")
    else:
        add("loop-alive", "error", hb.get("hint") or hb.get("verdict"),
            "restart factory_loop.py in the background")

    lock = ROOT / "build" / "scratch" / "queue" / "factory.loop.lock"
    if lock.is_file():
        try:
            pid = int(lock.read_text().strip() or 0)
        except (OSError, ValueError):
            pid = 0
        if pid and Path(f"/proc/{pid}").exists():
            add("single-supervisor", "ok", f"lock held by live pid {pid}")
        else:
            add("single-supervisor", "warn",
                f"stale lock names pid {pid or '?'} which is not running",
                "remove build/scratch/queue/factory.loop.lock before starting a loop")
    else:
        add("single-supervisor", "warn", "no lock file: no supervisor is running",
            "start factory_loop.py (it takes the lock itself)")

    con = connect()
    try:
        newest = con.execute(
            "SELECT wave, started, finished, units, cpu_s FROM candidate_wave "
            "ORDER BY started DESC LIMIT 1").fetchone()
        unfinished = [dict(r) for r in con.execute(
            "SELECT wave, started, units FROM candidate_wave WHERE finished IS NULL "
            "ORDER BY started DESC")]
        now = time.time()
        # The pass that is running RIGHT NOW is legitimately without an end; only a wave
        # nobody is working is stuck (the supervisor names its current wave in its state).
        live_wave = hb.get("current_pass", {}).get("wave") or hb.get("heartbeat", {}).get("wave")
        stuck = [r for r in unfinished
                 if r["started"] and now - r["started"] > PASS_STALE_S
                 and r["wave"] != live_wave]
        if stuck:
            names = ", ".join(r["wave"] for r in stuck[:3])
            add("passes-finish", "warn",
                f"{len(stuck)} wave(s) have no end ({names}); newest started "
                f"{(now - stuck[0]['started']) / 60:.0f} min ago",
                f"factory_resume <wave> to finish one, or factory_invalidate "
                f"--topic waves --wave <prefix> to close waves that will never run again")
        else:
            add("passes-finish", "ok", "no wave has been open longer than the pass budget")

        drift = 0.0
        if newest and newest["started"]:
            drift = _config_newest() - newest["started"]
        if drift > 0:
            add("config-current", "warn",
                f"recipe config changed {drift / 60:.0f} min after the newest wave started",
                "factory_invalidate --topic recipes, then run a pass")
        else:
            add("config-current", "ok", "the newest wave is newer than the recipe config")

        # Compare names in Python.  The join `ON u.module||':'||u.name = f.unit` is an
        # expression, so SQLite re-evaluated the concatenation for every frontier x unit
        # pair; the check alone measured 3.3 s over 7k x 7k rows.  Reading the two small
        # columns and intersecting them is O(n) and needs no index.
        matched_units = {f"{r[0]}:{r[1]}" for r in con.execute(
            "SELECT module, name FROM unit WHERE status='matched'")}
        frontier_units = [r[0] for r in con.execute("SELECT unit FROM candidate_frontier")]
        stale_names = [u for u in frontier_units if u in matched_units]
        matched = [{"unit": u} for u in stale_names[:5]]
        n_matched = len(stale_names)
        if n_matched:
            add("frontier-is-open-only", "warn",
                f"{n_matched} frontier row(s) name a unit that is already matched "
                f"(e.g. {matched[0]['unit'] if matched else '?'})",
                "factory_invalidate --topic matched")
        else:
            add("frontier-is-open-only", "ok", "every frontier row is still an open unit")

        # Lane findings are new information the factory must act on: a unit is reopened when
        # a finding is written about it, but only the SELECTION sees that - there was no audit
        # check that said so, so "audit the factory after every lane" was a manual habit with
        # nothing behind it. Name the units whose newest finding is newer than their newest
        # candidate row, with the call that re-searches them now.
        # A unit a LANE currently holds is not a gap: the lane is acting on the finding.
        fresh = [dict(r) for r in con.execute(
            "SELECT f.module||':'||f.unit AS unit, MAX(f.ts) AS fts, "
            "  (SELECT MAX(c.ts) FROM candidate c WHERE c.unit=f.module||':'||f.unit) AS cts "
            "FROM finding_unit f JOIN unit u ON u.module=f.module AND u.name=f.unit "
            "WHERE u.status!='matched' AND NOT EXISTS ("
            "  SELECT 1 FROM lane_claim l WHERE l.unit=f.module||':'||f.unit "
            "  AND l.expires_at > strftime('%s','now')) "
            "GROUP BY 1 HAVING fts > COALESCE(cts, 0) ORDER BY fts DESC")]
        if fresh:
            add("findings-current", "warn",
                f"{len(fresh)} open unit(s) have a lane finding newer than their last "
                f"candidate row (e.g. {fresh[0]['unit']}; "
                + ", ".join(r["unit"] for r in fresh[:6]) + ")",
                "factory_invalidate unit=[...] with those units, then run a pass")
        else:
            add("findings-current", "ok",
                "every open unit's last candidate row is newer than its last finding")

        # Invariant: no unit may be measured AFTER a lane takes a live lease on it.  The
        # factory checks at selection, at the unit start, at every stage boundary, and again
        # before persisting; this check proves the invariant holds rather than trusting it.
        # A lane-scoped factory pass (--include-claimed, wave name auto_lane_*) is ALLOWED
        # to search a unit the lane holds; only a default sweep is a violation.  Older
        # lane waves predate the params flag, so the wave-name prefix covers them.
        after_claim = [dict(r) for r in con.execute(
            "SELECT l.unit AS unit, l.lane AS lane FROM lane_claim l "
            "JOIN candidate c ON c.unit=l.unit "
            "JOIN candidate_wave w ON w.wave=c.wave "
            "WHERE l.expires_at > ? AND c.ts > l.ts "
            "  AND COALESCE(w.params_json,'') NOT LIKE '%\"include_claimed\": true%' "
            "  AND w.wave NOT LIKE 'auto_lane_%' "
            "GROUP BY l.unit, l.lane LIMIT 5", (time.time(),))]
        if after_claim:
            add("work-after-claim", "warn",
                f"{len(after_claim)} unit(s) were measured after a lane claimed them "
                f"(e.g. {after_claim[0]['unit']} by {after_claim[0]['lane']})",
                "cand_search aborts at stage boundaries now; an older row predates the guard")
        else:
            add("work-after-claim", "ok",
                "no unit was measured after a live claim was taken")

        stale = con.execute(
            "SELECT COUNT(*), COALESCE(MAX(ts),0) FROM candidate_frontier WHERE stale=1"
        ).fetchone()
        if stale[0]:
            add("stale-invalidated", "info",
                f"{stale[0]} frontier row(s) marked stale; selection takes them first",
                "run a pass; the rows clear when they are re-searched")
        else:
            add("stale-invalidated", "ok", "no invalidated rows waiting")

        # `cost_s=0` is legitimate for an error row (nothing was compiled) and for a
        # cache hit (the compile was free).  The gap that matters is a stage that DID
        # work - built an object - but recorded no time, so its yield-per-CPU is a lie.
        # `post` had exactly this: every post row carried cost 0 because the fixer chain
        # was never timed.  Only the NEWEST wave is judged: the historical rows record the
        # gaps of the code that wrote them, and warning about history forever is noise.
        newest_wave = con.execute(
            "SELECT wave FROM candidate_wave ORDER BY started DESC LIMIT 1").fetchone()
        newest_wave = newest_wave[0] if newest_wave else None
        zero_cost, total_try = con.execute(
            "SELECT SUM(CASE WHEN COALESCE(cost_s,0)=0 THEN 1 ELSE 0 END), COUNT(*) "
            "FROM candidate_try WHERE wave=? "
            "  AND COALESCE(strategy,'') NOT LIKE 'skipped%'", (newest_wave,)).fetchone()
        untimed = [dict(r) for r in con.execute(
            "SELECT stage, COUNT(*) AS built_rows, "
            "       SUM(CASE WHEN COALESCE(cost_s,0)=0 THEN 1 ELSE 0 END) AS zero_rows "
            "FROM candidate_try WHERE wave=? AND built=1 "
            "  AND COALESCE(strategy,'') NOT LIKE 'skipped%' GROUP BY stage "
            "HAVING zero_rows * 5 > built_rows * 2", (newest_wave,))] or []
        if total_try and zero_cost == total_try:
            add("stage-cost", "warn",
                f"all {total_try} candidate_try rows of {newest_wave} carry cost_s=0, so "
                f"stage yield has no cost and spend()'s EV is a guess",
                "measure per-stage cost in cand_search._note (cost_s is passed as 0.0)")
        elif untimed:
            worst = ", ".join(f"{r['stage']}={r['zero_rows']}/{r['built_rows']}" for r in
                              sorted(untimed, key=lambda r: -r["zero_rows"])[:3])
            add("stage-cost", "warn",
                f"{worst} built rows with no recorded cost in {newest_wave}; "
                f"per-stage yield is understated",
                "time the stage in cand_search; the next wave clears this")
        else:
            add("stage-cost", "ok",
                f"{total_try - (zero_cost or 0)}/{total_try} stage rows of {newest_wave} costed")

        # One C++ stage: two implementations existed (`cpp` and `cxx`) and both compiled
        # the same bodies.  Only the newest waves matter - historical rows are history.
        # Only the newest wave: a wave that started before the consolidation still
        # carries historical `cxx` rows, and warning about history forever is noise.
        recent = [r[0] for r in con.execute(
            "SELECT wave FROM candidate_wave ORDER BY started DESC LIMIT 1")]
        stages = {r[0] for r in con.execute(
            "SELECT DISTINCT stage FROM candidate_try WHERE stage IN ('cpp','cxx') "
            "AND wave IN (%s)" % ",".join("?" * len(recent)), recent)} if recent else set()
        if {"cpp", "cxx"} <= stages:
            add("cpp-single-stage", "warn",
                "the newest waves ran BOTH cpp and cxx stages; the two compile the same "
                "bodies",
                "keep `cpp` (the gated one) and remove `cxx` from cand_search")
        else:
            add("cpp-single-stage", "ok", "one C++ stage in the recent waves")

        cpp_rows = con.execute(
            "SELECT COALESCE(SUM(trials),0), COALESCE(SUM(improved),0) FROM ("
            "  SELECT COUNT(*) trials, SUM(improved) improved FROM candidate_try "
            "  WHERE stage IN ('cpp','cxx') AND wave IN (%s) GROUP BY wave)"
            % ",".join("?" * len(recent)), recent).fetchone() if recent else (0, 0)
        if cpp_rows[0] > 300 and not cpp_rows[1]:
            add("cpp-yield", "warn",
                f"the C++ stage spent {cpp_rows[0]} trials in the newest waves with 0 "
                f"improvements",
                "tighten the gate to two_load/mangled/extab (see cand_search 0.7)")
        elif cpp_rows[0]:
            add("cpp-yield", "ok",
                f"C++ stage: {cpp_rows[0]} trials, {cpp_rows[1]} improved")
        else:
            add("cpp-yield", "info", "no C++ trials in the newest waves")

        cp = con.execute(
            "SELECT COUNT(*), COALESCE(SUM(installable),0) FROM candidate WHERE suffix='.cp'"
        ).fetchone()
        add("cpp-bodies", "info" if cp[0] else "ok",
            f"{cp[0]} C++ candidate bodies stored ({cp[1]} installable)",
            "cpp_matrix on the unit" if cp[0] else "")

        bad_path = [dict(r) for r in con.execute(
            "SELECT wave, unit, path FROM candidate WHERE path IS NOT NULL AND path <> '' "
            "AND path NOT LIKE 'scratch/%' LIMIT 5")]
        if bad_path:
            add("scratch-only", "error",
                f"{len(bad_path)} candidate path(s) outside scratch/ (e.g. "
                f"{bad_path[0]['path']})",
                "the factory may only write under scratch/cand; inspect cand_search._write")
        else:
            add("scratch-only", "ok", "every stored candidate body is under scratch/")

        asm = con.execute(
            "SELECT COUNT(*) FROM candidate WHERE installable=1 AND asm_block=1").fetchone()[0]
        if asm:
            add("no-asm-transcripts", "error",
                f"{asm} asm transcription(s) are marked installable",
                "the install predicate refuses them; re-measure with body_sweep")
        else:
            add("no-asm-transcripts", "ok", "no asm transcription is marked installable")

        ready = con.execute(
            "SELECT COUNT(*) FROM candidate c JOIN unit u "
            "  ON u.module||':'||u.name = c.unit "
            "WHERE c.installable=1 AND u.status<>'matched' "
            "  AND NOT EXISTS (SELECT 1 FROM lane_claim l WHERE l.unit=c.unit "
            "                  AND l.expires_at > strftime('%s','now'))").fetchone()[0]
        add("installable-pending", "info" if ready else "ok",
            f"{ready} installable row(s) not yet matched and not held by a live lane",
            "installable_ready, then land_manifest" if ready else "")

        # No factory module may drive a tree build or an install.  This is a source check,
        # so a later edit that re-adds land_manifest/integrate/install_units/image_proof to
        # the factory call graph fails the audit before any pass can dirty the build.
        offenders = factory_build_offenders()
        if offenders:
            add("factory-no-build", "error",
                f"factory code references a tree build/install: {', '.join(offenders)}",
                "remove the landing/build call; the factory only compiles single units")
        else:
            add("factory-no-build", "ok",
                "no factory module references land_manifest/integrate/install_units/image_proof")

        # The raw per-trial tables grow without a lid while the factory sweeps; the DB was
        # measured at 9.3 GB and `quick_check` began timing out under load.  Report the size
        # and, past the ceiling, the prune call that bounds it.
        page_count = con.execute("PRAGMA page_count").fetchone()[0]
        page_size = con.execute("PRAGMA page_size").fetchone()[0]
        free_pages = con.execute("PRAGMA freelist_count").fetchone()[0]
        db_gb = page_count * page_size / 1e9
        free_gb = free_pages * page_size / 1e9
        # The age/row cap frees PAGEs; SQLite reuses them, so the file does not shrink
        # without an offline VACUUM.  Judging growth by the file size therefore warned on
        # 5.8 GB of reusable free pages while the real data was 4.9 GB.  The ceiling must be
        # on EFFECTIVE size (file minus freelist); the file figure is reported alongside.
        live_gb = db_gb - free_gb
        detail = (f"project.db {db_gb:.1f} GB ({live_gb:.1f} GB live, "
                  f"{free_gb:.1f} GB free/reusable)")
        if live_gb >= 12.0:
            add("db-size", "error", detail + " — live data above the 12 GB ceiling",
                "python3 tools/db_prune.py --apply --max-rows 6000000, then stop the loop and "
                "--offline --vacuum")
        elif live_gb >= 8.0:
            add("db-size", "warn", detail + " — live data above the 8 GB warn line",
                "python3 tools/db_prune.py --apply --max-rows 6000000")
        elif free_gb >= 2.0:
            add("db-size", "info", detail,
                "offline VACUUM would reclaim the free pages: python3 tools/db_prune.py "
                "--offline --vacuum (stop the loop first)")
        else:
            add("db-size", "ok", detail)

        # The efficacy ledger must not fill with suggestions that can never close: a
        # suggestion on a unit that is already matched, or one left open past a week, is a
        # dead row that distorts every followed/improved rate the loop budgets on.
        sug_on_matched = con.execute(
            "SELECT COUNT(*) FROM tool_suggestion s JOIN unit u "
            "  ON (u.module || ':' || u.name) = s.unit "
            "WHERE u.status = 'matched' AND NOT EXISTS ("
            "  SELECT 1 FROM tool_outcome o WHERE o.suggestion_id = s.id)").fetchone()[0]
        sug_stale = con.execute(
            "SELECT COUNT(*) FROM tool_suggestion s WHERE s.ts < ? AND NOT EXISTS ("
            "  SELECT 1 FROM tool_outcome o WHERE o.suggestion_id = s.id)",
            (time.time() - 7 * 86400,)).fetchone()[0]
        if sug_on_matched:
            add("suggestion-hygiene", "warn",
                f"{sug_on_matched} open suggestion(s) on already-matched units",
                "suggesters must skip matched units; delete the dead rows")
        elif sug_stale:
            add("suggestion-hygiene", "info",
                f"{sug_stale} open suggestion(s) older than 7 days",
                "suggestion_add now purges these before inserting")
        else:
            add("suggestion-hygiene", "ok", "no dead open suggestions")

        # spend() ranks stages by their measured yield; if the calibration is from another
        # era (older tool code, different budget) the EV it feeds is a guess.
        cal = con.execute(
            "SELECT COALESCE(MAX(ts),0) FROM factory_calibration").fetchone()[0]
        cal_age_h = (time.time() - cal) / 3600.0 if cal else 0
        if cal and cal_age_h > 6.0:
            add("calibration-age", "info",
                f"newest calibration is {cal_age_h:.0f} h old (advisory only; spend() "
                f"uses live candidate_try.cost_s)")
        else:
            add("calibration-age", "ok", "calibration is fresh")

        # The one number that separates a productive pass from a wasted one.
        yield_rows = con.execute(
            "SELECT wave, COUNT(*) rows, COALESCE(SUM(installable),0) inst "
            "FROM candidate WHERE wave IN ("
            "  SELECT wave FROM candidate_wave WHERE finished IS NOT NULL "
            "  ORDER BY finished DESC LIMIT 3) GROUP BY wave ORDER BY MAX(ts) DESC"
        ).fetchall()
        substantial = [r for r in yield_rows if (r["rows"] or 0) >= 20]
        if substantial and all(r["inst"] == 0 for r in substantial):
            add("install-yield", "warn",
                f"{len(substantial)} finished wave(s) of >=20 rows produced 0 installable "
                f"bodies; the frontier may be saturated",
                "check cpp-yield and the blocker mix; invalidate findings/recipes")
        elif yield_rows:
            best = max(yield_rows, key=lambda r: (r["inst"] or 0) / max(r["rows"], 1))
            add("install-yield", "ok",
                f"newest waves: {best['inst']} installable in {best['rows']} rows "
                f"({best['wave']})")
        else:
            add("install-yield", "info", "no finished waves to score yet")

        dup = con.execute(
            "SELECT COALESCE(SUM(n-1),0) FROM (SELECT unit, sha1, COUNT(*) n "
            "FROM candidate WHERE sha1 != '' GROUP BY unit, sha1 HAVING n > 1)").fetchone()[0]
        add("candidate-duplicates", "info" if dup else "ok",
            f"{dup} candidate row(s) duplicate a stored body across waves",
            "expected: a unit's best body repeats across waves; dedupe only if it matters")

        fr = con.execute(
            "SELECT COUNT(*), COALESCE(MAX(n),0), COUNT(DISTINCT unit) FROM ("
            "SELECT unit, COUNT(*) n FROM candidate_frontier GROUP BY unit)").fetchone()
        status = "warn" if (fr[1] or 0) > 6 else ("info" if (fr[2] or 0) else "ok")
        add("frontier-accumulation", status,
            f"{fr[0]} frontier rows for {fr[2]} units, up to {fr[1]} per unit",
            "prune finished-wave frontier rows to the newest per unit" if fr[1] > 6 else "")

        # The monkey is optional: absent tables mean it has never run, which is not a
        # factory problem.  When present, an unadopted improvement or a dead loop is
        # visible here without the candidate factory reading any monkey table.
        try:
            has_monkey = con.execute(
                "SELECT 1 FROM sqlite_master WHERE type='table' AND name='monkey_run'"
            ).fetchone()
        except sqlite3.Error:
            has_monkey = None
        if has_monkey:
            now = time.time()
            last = con.execute("SELECT * FROM monkey_run ORDER BY ts DESC LIMIT 1").fetchone()
            pending = con.execute(
                "SELECT COUNT(*) FROM monkey_result mr WHERE mr.accepted=1 "
                "AND mr.ts < ? AND COALESCE(mr.superseded,0)=0 AND NOT EXISTS ("
                "  SELECT 1 FROM candidate c WHERE c.unit=mr.unit AND c.sha1=mr.child_sha "
                "  AND c.wave NOT LIKE 'monkey%' AND c.ts>=mr.ts) "
                "AND NOT EXISTS (SELECT 1 FROM unit u "
                "  WHERE (u.module||':'||u.name)=mr.unit AND "
                "        (u.status='matched' OR u.kind<>'code' OR u.text_size<8))",
                (now - 3600,)).fetchone()[0]
            heartbeat = con.execute("SELECT MAX(ts) FROM monkey_heartbeat").fetchone()[0]
            lock = (ROOT / "build" / "scratch" / "queue" / "monkey.lock").is_file()
            if pending:
                add("monkey-feedback", "warn",
                    f"{pending} accepted monkey result(s) older than 1 h have no factory "
                    f"candidate row with the same body",
                    "run monkey_reconcile; if they are superseded the monkey should move on")
            elif last and last["status"] == "running" and \
                    now - (last["ts"] or now) > 3600:
                add("monkey-feedback", "warn",
                    f"monkey run {last['id']} has been 'running' for over an hour",
                    "check the monkey lock/process; run monkey_reconcile")
            elif lock and not heartbeat:
                add("monkey-feedback", "warn",
                    "monkey lock exists but no heartbeat was ever written",
                    "remove a stale lock or start monkey_factory --loop")
            else:
                add("monkey-feedback", "ok" if last else "info",
                    ("monkey has run and its latest result is reconciled" if last else
                     "monkey tables exist but no run yet"))
    finally:
        con.close()

    if verify_installable:
        verified = installable_verify(limit=int(verify_installable))
        refused = [r for r in verified.get("rows") or [] if not r.get("still_installable")]
        if refused:
            add("installable-verified", "error",
                f"{len(refused)} row(s) no longer pass the install predicate "
                f"(e.g. {refused[0]['unit']}: {refused[0].get('reason')})",
                "factory_invalidate --units <unit> so the search re-opens them")
        else:
            add("installable-verified", "ok",
                f"{len(verified.get('rows') or [])} installable row(s) re-verified")

    errors = [c for c in checks if c["status"] == "error"]
    warnings = [c for c in checks if c["status"] == "warn"]
    return {"ok": not errors, "errors": errors, "warnings": warnings, "checks": checks,
            "next": (errors[0]["fix"] if errors else
                     warnings[0]["fix"] if warnings else
                     "nothing to fix: read candidate_frontier for the work list")}


# -------------------------------------------------------------------------- invalidate

def invalidate(unit: str | list[str] | None = None, blocker: str | None = None,
               class_: str | None = None, wave: str | None = None,
               topic: str | None = None, reason: str = "",
               dry_run: bool = False) -> dict:
    """Mark candidate rows stale so the next pass re-searches them first.

    `topic='matched'` instead PRUNES frontier rows for units that are already matched:
    the frontier is a work list, and a matched unit is not work.  `topic='waves'` closes
    unfinished waves older than ten minutes (never the live one); with that topic `wave`
    is a prefix, so `wave='auto_'` bounds the cleanup to the supervisor's own waves.
    """
    units = [unit] if isinstance(unit, str) else list(unit or [])
    con = connect()
    try:
        if topic == "waves":
            # A wave that was superseded before `--resume` existed will never run again.
            # `finished` means "this wave will not run again", which is exactly true, so
            # closing it is honest bookkeeping rather than a claim of completion.
            live = ""
            try:
                import factory_loop as FL  # noqa: PLC0415
                live = (json.loads(Path(FL.STATE).read_text()).get("current") or {}).get(
                    "wave") or ""
            except (OSError, ValueError, ImportError):
                live = ""
            # For this topic `wave` is a PREFIX: closing is administrative, so a caller
            # must be able to bound it to the waves it owns (the loop's `auto_`).
            prefix = (wave or "") + "%"
            rows = [dict(r) for r in con.execute(
                "SELECT wave, started, units FROM candidate_wave WHERE finished IS NULL "
                "AND wave<>? AND wave LIKE ? AND started < ?",
                (live, prefix, time.time() - 600))]
            if not dry_run and rows:
                for row in rows:
                    merged = con.execute(
                        "SELECT params_json FROM candidate_wave WHERE wave=?",
                        (row["wave"],)).fetchone()[0]
                    try:
                        params = json.loads(merged or "{}")
                    except ValueError:
                        params = {}
                    params["closed"] = "abandoned"
                    con.execute(
                        "UPDATE candidate_wave SET finished=?, params_json=? WHERE wave=?",
                        (time.time(), json.dumps(params), row["wave"]))
                con.commit()
            return {"topic": "waves", "would_close": len(rows),
                    "closed": 0 if dry_run else len(rows), "dry_run": dry_run,
                    "waves": [r["wave"] for r in rows[:20]]}

        if topic == "matched":
            # Compare names in Python; the SQL expression join is O(frontier x unit) and
            # measured 3.3 s at 7k x 7k (see candidate_factory.matched_frontier_units).
            matched = {f"{m}:{n}" for m, n in con.execute(
                "SELECT module, name FROM unit WHERE status='matched'")}
            rows = [dict(r) for r in con.execute(
                "SELECT wave, unit FROM candidate_frontier") if r["unit"] in matched]
            if not dry_run and rows:
                units = sorted({r["unit"] for r in rows})
                for i in range(0, len(units), 500):
                    chunk = units[i:i + 500]
                    con.execute(
                        "DELETE FROM candidate_frontier WHERE unit IN (%s)"
                        % ",".join("?" * len(chunk)), chunk)
                con.commit()
            return {"topic": "matched", "would_prune": len(rows),
                    "pruned": 0 if dry_run else len(rows), "dry_run": dry_run,
                    "sample": [r["unit"] for r in rows[:10]]}

        where, args = [], []
        if units:
            where.append("(c.unit IN (%s))" % ",".join("?" * len(units)))
            args += units
        if blocker:
            where.append("c.blocker=?")
            args.append(blocker)
        if wave:
            where.append("c.wave=?")
            args.append(wave)
        if class_:
            # unit_class.db is a separate census file; resolve names first rather than
            # ATTACH, so a missing census cannot break an invalidation.
            wanted = {"ordinary-c": "ordinary_c", "needs-tu": "needs_tu"}.get(class_, class_)
            try:
                cc = sqlite3.connect(f"file:{ROOT / 'scratch/data/unit_class.db'}?mode=ro",
                                     uri=True)
                try:
                    names = {r[0] for r in cc.execute(
                        "SELECT module || ':' || name FROM unit_class WHERE verdict=?",
                        (wanted,))}
                finally:
                    cc.close()
            except sqlite3.Error:
                names = set()
            if not names:
                return {"error": f"no unit_class rows for class {class_!r}",
                        "invalidated": 0}
            where.append("(c.unit IN (%s))" % ",".join("?" * len(names)))
            args += sorted(names)
        if topic and topic != "all":
            # A topic names WHAT changed, which is only a label here: the caller filters
            # by blocker/class when the topic is narrower than "everything".
            pass
        clause = (" WHERE " + " AND ".join(where)) if where else ""
        rows = [dict(r) for r in con.execute(
            "SELECT DISTINCT c.wave, c.unit, c.blocker FROM candidate c" + clause, args)]
        if not dry_run:
            note = ("stale: " + (reason or topic or "inputs changed"))[:200]
            for row in rows:
                con.execute("UPDATE candidate SET stale=1 WHERE wave=? AND unit=?",
                            (row["wave"], row["unit"]))
                con.execute(
                    "UPDATE candidate_frontier SET stale=1, note=? WHERE wave=? AND unit=?",
                    (note, row["wave"], row["unit"]))
            con.commit()
        return {"invalidated": 0 if dry_run else len(rows), "would_invalidate": len(rows),
                "dry_run": dry_run, "reason": reason or topic or "",
                "by_blocker": {b: sum(1 for r in rows if r["blocker"] == b)
                               for b in {r["blocker"] for r in rows}},
                "units": [r["unit"] for r in rows[:20]],
                "next": ("run a pass; stale units are selected first, in size order"
                         if not dry_run else "re-run without dry_run to apply")}
    finally:
        con.close()


# ------------------------------------------------------------------------- installables

def installable_ready(wave: str | None = None, limit: int = 50) -> dict:
    """Installable rows that are not yet matched, newest first, manifest-shaped."""
    con = connect()
    try:
        where = ["c.installable=1", "u.status<>'matched'",
                 # A unit a lane holds a live lease on is not ours to land: the lane is
                 # working it and will submit it itself.  The factory reported one and
                 # submit refused it ("held by lane95"), so the ready list was lying.
                 "NOT EXISTS (SELECT 1 FROM lane_claim l WHERE l.unit = c.unit "
                 "  AND l.expires_at > strftime('%s','now'))"]
        args: list = []
        if wave:
            where.append("c.wave=?")
            args.append(wave)
        rows = [dict(r) for r in con.execute(
            "SELECT c.wave, c.unit, c.path, c.compiler, c.flags, c.post, "
            "       c.seq_exact, c.folded_exact, c.size_equal, c.ts "
            "FROM candidate c JOIN unit u ON u.module||':'||u.name = c.unit "
            "WHERE " + " AND ".join(where) +
            " ORDER BY c.ts DESC LIMIT ?", (*args, max(1, min(int(limit), 500))))]
    finally:
        con.close()
    seen, manifest = set(), []
    for row in rows:
        if row["unit"] in seen:
            continue
        seen.add(row["unit"])
        manifest.append({"unit": row["unit"], "src": row["path"],
                         "compiler": row["compiler"],
                         "flags": json.loads(row["flags"] or "[]"),
                         "post": row["post"] or ""})
    # The manifest needs the full post chain; the row list does not repeat it.
    for row in rows:
        row.pop("post", None)
    return {"wave": wave, "count": len(manifest), "manifest": manifest,
            "rows": rows,
            "next": ("land_manifest(manifest=...) after installable_verify"
                     if manifest else "no installable row is waiting")}


def installable_verify(wave: str | None = None, limit: int = 20,
                       hours: float = 72.0) -> dict:
    """Re-run the install predicate on rows the factory called installable.

    A row is a measurement, not a promise: the recipe config, a fixer or the retail
    object can change under it.  This is the check that stops the orchestrator landing a
    candidate the gate would now refuse.
    """
    import body_sweep  # noqa: PLC0415
    con = connect()
    try:
        where = ["c.installable=1"]
        args: list = []
        if wave:
            where.append("c.wave=?")
            args.append(wave)
        if hours:
            where.append("c.ts > ?")
            args.append(time.time() - hours * 3600)
        rows = [dict(r) for r in con.execute(
            "SELECT c.wave, c.unit, c.path, c.compiler, c.flags, c.post, c.ts "
            "FROM candidate c WHERE " + " AND ".join(where) +
            " ORDER BY c.ts DESC LIMIT ?", (*args, max(1, min(int(limit), 200))))]
    finally:
        con.close()
    out = []
    for row in rows:
        try:
            flags = row["flags"]
            flags = json.loads(flags) if isinstance(flags, str) else (flags or [])
        except (ValueError, TypeError):
            flags = []
        try:
            cell = body_sweep.one((row["unit"], row["path"], row["compiler"], flags,
                                   row["post"] or "", False))
            still = bool(cell.get("installable"))
            reason = "; ".join((cell.get("not_installable") or [])[:2]) or ""
        except Exception as exc:  # noqa: BLE001 - a failed check is a finding
            still, reason = False, f"{type(exc).__name__}: {exc}"[:300]
        out.append({"unit": row["unit"], "wave": row["wave"], "path": row["path"],
                    "still_installable": still, "reason": reason,
                    "row_age_h": round((time.time() - (row["ts"] or 0)) / 3600, 1)})
    refused = [r for r in out if not r["still_installable"]]
    return {"checked": len(out), "refused": len(refused), "rows": out,
            "next": ("factory_invalidate the refused units; they are stale"
                     if refused else "every row still passes; land with land_manifest")}


# -------------------------------------------------------------------------- calibration

def _calibration_job(pair) -> dict:
    """One (budget, unit) cell.  Module level so the process pool can pickle it."""
    import cand_search as CS  # noqa: PLC0415
    budget, unit = pair
    try:
        out = CS.run_unit(unit, wave=f"cal-{int(budget)}", budget_s=budget,
                          shape_budget=max(8, int(budget / 8)),
                          spell_budget=max(4, int(budget / 16)), rounds=2, jobs=2)
        best = out.get("best") or {}
        return {"budget_s": budget, "unit": unit, "built": bool(out.get("built")),
                "size_equal": 1 if best.get("size_equal") else 0,
                "multiset_equal": 1 if best.get("multiset_equal") else 0,
                "seq_exact": best.get("seq_exact"),
                "folded_exact": best.get("folded_exact"),
                "compiles": out.get("compiles") or 0,
                "cost_s": out.get("cost_s") or 0.0}
    except Exception as exc:  # noqa: BLE001 - one cell must not kill the calibration
        return {"budget_s": budget, "unit": unit, "built": False,
                "error": f"{type(exc).__name__}: {exc}"[:200]}


def calibration(sample: int = 6, budgets: list[float] | None = None,
                class_: str | None = "ordinary-c", order: str = "sample",
                workers: int = 4) -> dict:
    """Measure what a per-unit budget BUYS, on one fixed sample.

    The loop has to choose a budget; choosing 60 s because it is cheap is not a
    measurement.  The same units run at each budget, and the report gives the marginal
    gain per CPU-second so the choice is explicit.
    """
    import argparse  # noqa: PLC0415
    from concurrent.futures import ProcessPoolExecutor  # noqa: PLC0415
    import candidate_factory as CF  # noqa: PLC0415

    budgets = [float(b) for b in (budgets or [60, 180, 600])]
    con = connect()
    try:
        ns = argparse.Namespace(status="all", module=None, class_=class_, order=order,
                                limit=max(1, int(sample)), force=True, wave="__cal__",
                                units=[], include_claimed=False, resume=False)
        units = [f"{u['module']}:{u['name']}" for u in CF.select_units(con, ns)]
    finally:
        con.close()
    if not units:
        return {"error": "no units selected", "budgets": budgets}

    # ORDER IS A CONFOUND. Budgets were measured in ascending order, so every later budget
    # re-measured the same bodies against a WARM compile cache: the 60 s arm reported LESS CPU
    # than the 20 s arm (60.3 vs 88.8) having bought nothing, which reads as "more budget is
    # cheaper". Shuffle deterministically so neither arm systematically gets the warm cache,
    # and report compiles per arm so a cache-skewed run is visible.
    import random  # noqa: PLC0415
    pairs = [(b, u) for b in budgets for u in units]
    random.Random(0xC0FFEE).shuffle(pairs)
    with ProcessPoolExecutor(max_workers=max(1, min(int(workers), 8))) as pool:
        rows = list(pool.map(_calibration_job, pairs))
    con = connect()
    try:
        now = time.time()
        for row in rows:
            con.execute(
                "INSERT OR REPLACE INTO factory_calibration(budget_s, unit, built, "
                "size_equal, multiset_equal, seq_exact, folded_exact, compiles, cost_s, ts) "
                "VALUES (?,?,?,?,?,?,?,?,?,?)",
                (row["budget_s"], row["unit"], 1 if row.get("built") else 0,
                 row.get("size_equal") or 0, row.get("multiset_equal") or 0,
                 row.get("seq_exact"), row.get("folded_exact"),
                 row.get("compiles") or 0, row.get("cost_s") or 0.0, now))
        con.commit()
    finally:
        con.close()

    summary = []
    previous = None
    for budget in budgets:
        group = [r for r in rows if r["budget_s"] == budget and r.get("built")]
        n = max(1, len(group))
        avg_seq = sum((r.get("seq_exact") or 0) for r in group) / n
        size_eq = sum(1 for r in group if r.get("size_equal"))
        cost = sum(r.get("cost_s") or 0 for r in group)
        compiles = sum(r.get("compiles") or 0 for r in group)
        entry = {"budget_s": budget, "built": len(group), "of": len(units),
                 "size_equal": size_eq, "avg_seq": round(avg_seq, 2),
                 "cpu_s": round(cost, 1), "compiles": compiles,
                 "compiles_per_unit": round(compiles / n, 1),
                 "seq_per_cpu_s": round(avg_seq / cost, 4) if cost else None}
        if previous:
            entry["marginal_size_equal"] = size_eq - previous["size_equal"]
            entry["marginal_avg_seq"] = round(avg_seq - previous["avg_seq"], 2)
            entry["marginal_cpu_s"] = round(cost - previous["cpu_s"], 1)
        summary.append(entry)
        previous = entry
    best = max(summary, key=lambda e: (e["size_equal"], e["avg_seq"]))
    # A budget that compiles half as much per unit did not get a fair comparison; say so.
    cmin = min((e["compiles_per_unit"] for e in summary), default=0)
    cmax = max((e["compiles_per_unit"] for e in summary), default=0)
    cache_note = (None if not cmax or (cmin / cmax) >= 0.7 else
                  "compiles per unit differ by more than 30% between budgets; the arms "
                  "shared a compile cache at different temperatures, so treat CPU/marginal "
                  "numbers as indicative only")
    return {"units": units, "budgets": budgets, "summary": summary,
            **({"cache_note": cache_note} if cache_note else {}),
            "recommended_budget_s": best["budget_s"],
            "note": ("size_equal is the first goal, then mean seq; a budget that adds no "
                     "size-equal unit for its CPU-seconds is not buying the ladder")}


# ------------------------------------------------------------------------------- twins

# The unit's OWN symbol is the one thing that always differs between two bodies that are
# otherwise the same source: dtk names a function after its address, so leave it in and
# no pair ever groups.  Prefixes cover main/mbg/REL spellings.
SYMBOL = re.compile(r"\b(?:auto_fn|auto_03|fn)_[0-9A-Fa-f]+(?:_text)?\b")
IDENT = re.compile(r"\b(?:temp|var|uvar|t)_r\d+(?:_\d+)?\b")
NUM = re.compile(r"\b(?:0x[0-9A-Fa-f]+|\d+)\b")
LOCAL = re.compile(r"\b(?:arg\d+|unk[0-9A-Fa-f]+)\b")


def _signature(text: str) -> str:
    """Body shape with the unit's own symbol, register temporaries and constants masked."""
    out = SYMBOL.sub("SYM", text)
    out = IDENT.sub("R", out)
    out = LOCAL.sub("X", out)
    out = NUM.sub("N", out)
    out = re.sub(r"\s+", " ", out)
    return out.strip()


def body_twin(wave: str | None = None, limit: int = 30, min_units: int = 2,
              hours: float = 48.0) -> dict:
    """Open units whose best candidate body is the same body modulo names and constants.

    `near_twin` groups by the RETAIL instruction shape and needs a written body;
    `reuse_transplant` needs byte-identical retail `.text`.  After the factory has run,
    a third case appears: several units carry the same CANDIDATE body already written,
    differing only in identifiers.  Finishing one finishes all of them.
    """
    con = connect()
    try:
        # The freshest body PER UNIT across waves, not one wave's rows: the loop kills
        # passes, so the newest finished wave is often not the newest evidence.
        where = ["c.path IS NOT NULL", "u.status<>'matched'"]
        args: list = []
        if wave:
            where.append("c.wave=?")
            args.append(wave)
        if hours:
            where.append("c.ts > ?")
            args.append(time.time() - hours * 3600)
        rows = [dict(r) for r in con.execute(
            "SELECT unit, path, seq_exact, folded_exact, size_equal, blocker FROM ("
            "  SELECT c.unit, c.path, c.seq_exact, c.folded_exact, c.size_equal, "
            "         c.blocker, ROW_NUMBER() OVER (PARTITION BY c.unit "
            "         ORDER BY c.ts DESC) AS rn "
            "  FROM candidate c JOIN unit u ON u.module||':'||u.name = c.unit "
            "  WHERE " + " AND ".join(where) + ") WHERE rn=1", args)]
    finally:
        con.close()
    groups: dict[str, dict] = {}
    for row in rows:
        path = ROOT / row["path"]
        try:
            text = path.read_text(errors="replace")
        except OSError:
            continue
        sig = _signature(text)
        group = groups.setdefault(sig, {"signature": sig[:400], "units": [],
                                        "bytes": len(text)})
        group["units"].append({"unit": row["unit"], "path": row["path"],
                               "seq_exact": row["seq_exact"],
                               "folded_exact": row["folded_exact"],
                               "size_equal": bool(row["size_equal"]),
                               "blocker": row["blocker"]})
    out = [g for g in groups.values() if len(g["units"]) >= min_units]
    out.sort(key=lambda g: (-len(g["units"]), -g["bytes"]))
    for group in out:
        group["units"].sort(key=lambda r: (-(r["seq_exact"] or 0),
                                           -(r["folded_exact"] or 0)))
        group["n_units"] = len(group["units"])
    return {"wave": wave, "groups": out[:max(1, min(int(limit), 200))],
            "units_considered": len(rows),
            "next": ("pick the group's best body and finish it once: the same source "
                     "closes every member (reuse_unit names the substitutions)"
                     if out else "no shared body yet")}


# -------------------------------------------------------------------------- rule health

def rule_revalidate(apply: bool = False, min_tries: int = 10, ratio: float = 2.0,
                    limit: int = 20) -> dict:
    """Retire registered rules whose recorded evidence is net negative.

    Re-measuring a rule that has already broken 2,000 words is not a better use of a
    compile than searching a unit, so this acts on the recorded `permute_effect` rows.
    `ratio` is how many breaks per fix makes a rule a net loss; the default 2.0 retires
    a rule that costs two words for every one it repairs.
    Retirement is non-destructive and reversible: the scope becomes `__retired__`, which
    the library reader already excludes (it selects '' and the module scope), and
    `restore` puts it back.
    """
    con = connect()
    try:
        # The aggregate has to be filtered in an OUTER query.  `HAVING broke >= ?*fixed`
        # over a JOIN resolves `fixed` to a bare row column, not the SUM alias, so a rule
        # that fixed 2280 and broke 2257 was reported as retiring under a 2x rule.
        rows = [dict(r) for r in con.execute(
            "SELECT * FROM ("
            "  SELECT s.name, s.kind, s.scope, "
            "         COALESCE(SUM(e.tries),0) tries, COALESCE(SUM(e.fixed),0) fixed, "
            "         COALESCE(SUM(e.broke),0) broke "
            "  FROM permute_strategy s LEFT JOIN permute_effect e ON e.strategy=s.name "
            "  WHERE s.kind IN ('edit','spelling','transform') AND s.scope<>'__retired__' "
            "  GROUP BY s.name, s.kind, s.scope"
            ") WHERE tries>=? AND broke>fixed AND broke>=?*fixed "
            "ORDER BY broke DESC LIMIT ?",
            (int(min_tries), float(ratio), max(1, min(int(limit), 200))))]
        retired = []
        if apply:
            now = time.time()
            for row in rows:
                con.execute("UPDATE permute_strategy SET scope='__retired__', "
                            "evidence=COALESCE(evidence,'')||' | retired ' || ? "
                            "WHERE name=?", (time.strftime("%Y-%m-%d", time.localtime(now)),
                                             row["name"]))
                retired.append(row["name"])
            con.commit()
    finally:
        con.close()
    return {"candidates": rows, "retired": retired, "applied": bool(apply),
            "rule": f"retired when broke >= {ratio}x fixed over >= {min_tries} tries",
            "restore": ("set scope back to '' (or the module) to un-retire: "
                        "UPDATE permute_strategy SET scope='' WHERE name=?")}


# ----------------------------------------------------------------------------- defects

def defect_add(tool: str, detail: str, severity: str = "warn", unit: str | None = None,
               wave: str | None = None, repro: str | None = None) -> dict:
    """Record a broken tool, separately from matching knowledge."""
    if severity not in ("info", "warn", "error"):
        raise ValueError("severity must be info, warn or error")
    import sqlite3  # noqa: PLC0415

    import db_retry  # noqa: PLC0415
    con = connect(busy_ms=4000)
    try:
        # Defect #1544: the first locked INSERT used to drop the defect report.
        # Retry within the MCP tool's 30 s budget before giving up.
        ts = time.time()
        def _commit():
            cur = con.execute(
                "INSERT INTO tool_defect(ts, tool, severity, detail, unit, wave, repro, status) "
                "VALUES (?,?,?,?,?,?,?, 'open')",
                (ts, tool, severity, detail[:2000], unit, wave, repro))
            con.commit()
            return cur.lastrowid
        defect_id = db_retry.write_with_retry(con, _commit, budget_s=20.0)
        return {"id": defect_id, "tool": tool, "severity": severity,
                "open_defects": con.execute(
                    "SELECT COUNT(*) FROM tool_defect WHERE status='open'").fetchone()[0]}
    except sqlite3.OperationalError as exc:
        # Do not lose the caller's evidence to a transient writer: say so in one line.
        return {"ok": False, "error": f"project.db write-locked: {exc}",
                "retry": "call defect_add again; the row was NOT recorded"}
    finally:
        con.close()


def defect_list(open_only: bool = True, limit: int = 50) -> dict:
    """The defect ledger, newest first, grouped by tool."""
    con = connect()
    try:
        where = " WHERE status='open'" if open_only else ""
        total = con.execute("SELECT COUNT(*) FROM tool_defect" + where).fetchone()[0]
        rows = [dict(r) for r in con.execute(
            "SELECT id, ts, tool, severity, detail, unit, wave, repro, status "
            "FROM tool_defect" + where + " ORDER BY ts DESC LIMIT ?",
            (max(1, min(int(limit), 500)),))]
        by_tool: dict[str, int] = {}
        for row in rows:
            by_tool[row["tool"]] = by_tool.get(row["tool"], 0) + 1
    finally:
        con.close()
    # `count` used to be len(rows), so a 67-open ledger reported "count: 50" (the page
    # limit) and the operator believed there were fifty.  `total` is the truth; `count`
    # stays as the number of rows actually returned.
    return {"defects": rows, "count": len(rows), "total": total, "by_tool": by_tool,
            "truncated": total > len(rows),
            "next": ("fix the tool with the most errors first; defect_fix closes a row"
                     if rows else "no open defects")}


def defect_fix(id: int, note: str = "") -> dict:
    """Close one defect after the tool is fixed."""
    con = connect()
    try:
        cur = con.execute(
            "UPDATE tool_defect SET status='fixed', fixed_ts=?, detail=detail||? "
            "WHERE id=? AND status='open'",
            (time.time(), (" | fixed: " + note) if note else "", int(id)))
        con.commit()
        if not cur.rowcount:
            return {"error": f"no open defect with id {id}"}
        return {"fixed": int(id), "note": note}
    finally:
        con.close()


# ---------------------------------------------------------------------------- selftest

def self_test() -> int:
    failures = []
    _offenders = factory_build_offenders()
    if _offenders:
        failures.append(f"factory calls a tree build/install: {_offenders}")
    con = connect()
    try:
        cols = {r[1] for r in con.execute("PRAGMA table_info(candidate)")}
        for col in ("stale", "inputs_epoch"):
            if col not in cols:
                failures.append(f"candidate.{col} missing (ensure_schema did not migrate)")
        if "stale" not in {r[1] for r in con.execute("PRAGMA table_info(candidate_frontier)")}:
            failures.append("candidate_frontier.stale missing")
        if not con.execute(
                "SELECT 1 FROM sqlite_master WHERE type='table' AND name='tool_defect'"
        ).fetchone():
            failures.append("tool_defect missing")
        # The invalidation rule is the one that can silently re-open nothing: check the
        # dry run against a real wave and require it to see the rows the update would hit.
        wave = con.execute(
            "SELECT wave FROM candidate ORDER BY ts DESC LIMIT 1").fetchone()
        if wave:
            dry = invalidate(wave=wave[0], blocker="__no_such_blocker__", dry_run=True)
            if dry.get("would_invalidate") != 0:
                failures.append("dry run matched a blocker that does not exist")
        # body_twin and rule_revalidate must answer without a wave/sample.
        if not isinstance(body_twin().get("groups"), list):
            failures.append("body_twin returned no group list")
        if not isinstance(rule_revalidate(apply=False).get("candidates"), list):
            failures.append("rule_revalidate returned no candidate list")
        hb = heartbeat_status()
        if "verdict" not in hb:
            failures.append("heartbeat_status returned no verdict")
    finally:
        con.close()
    print(json.dumps({"self_test": "fail" if failures else "ok", "failures": failures},
                     indent=1))
    return 1 if failures else 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--heartbeat", action="store_true")
    ap.add_argument("--audit", action="store_true")
    ap.add_argument("--verify-installable", type=int, default=0,
                    help="also re-run the install predicate on this many installable rows")
    ap.add_argument("--invalidate", action="store_true")
    ap.add_argument("--ready", action="store_true")
    ap.add_argument("--verify", action="store_true")
    ap.add_argument("--twins", action="store_true")
    ap.add_argument("--rules", action="store_true")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--unit", action="append")
    ap.add_argument("--blocker")
    ap.add_argument("--class", dest="class_")
    ap.add_argument("--wave")
    ap.add_argument("--topic", help="'matched' prunes frontier rows for matched units")
    ap.add_argument("--reason", default="")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--limit", type=int, default=20)
    ap.add_argument("--budgets", default="60,180,600")
    ap.add_argument("--sample", type=int, default=6)
    ap.add_argument("--calibrate", action="store_true")
    ap.add_argument("--self-test", action="store_true")
    a = ap.parse_args(argv)
    if a.self_test:
        return self_test()
    if a.heartbeat:
        out = heartbeat_status()
    elif a.audit:
        out = audit(verify_installable=a.verify_installable)
    elif a.invalidate:
        out = invalidate(unit=a.unit, blocker=a.blocker, class_=a.class_, wave=a.wave,
                         topic=a.topic, reason=a.reason, dry_run=a.dry_run)
    elif a.ready:
        out = installable_ready(wave=a.wave, limit=a.limit)
    elif a.verify:
        out = installable_verify(wave=a.wave, limit=a.limit)
    elif a.twins:
        out = body_twin(wave=a.wave, limit=a.limit)
    elif a.rules:
        out = rule_revalidate(apply=a.apply, limit=a.limit)
    elif a.calibrate:
        out = calibration(sample=a.sample,
                          budgets=[float(b) for b in a.budgets.split(",") if b.strip()])
    else:
        ap.error("choose one of --heartbeat, --audit, --invalidate, --ready, --verify, "
                 "--twins, --rules, --calibrate, --self-test")
    print(json.dumps(out, indent=1, default=str))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
