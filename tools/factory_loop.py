#!/usr/bin/env python3
"""Run the candidate factory in a loop, restarting whenever the database learned something new.

WHY THIS EXISTS
---------------
The factory reads accumulated evidence (wall priors, measured fixer and strategy yield, atlas
and prior-wave bodies). A single wave therefore only benefits from knowledge that existed when
it started: a lane that closes a unit mid-wave, a new finding, a mined rule or a new fixer is
invisible until someone restarts the run by hand. This supervisor does that automatically.

WHAT COUNTS AS "NEW INFORMATION"
--------------------------------
A watermark over the tables the factory's decisions are made from:
  * finding_unit     - a lane recorded a wall / recipe / dead end
  * body_measure     - a body was measured with a new tuple
  * permute_strategy - a rule was mined/registered
  * wall_atlas_unit  - the atlas learned a best body
  * fixer registry   - a new named fixer (tools/mcp/handlers/protofast.py FIXERS)
plus the count of candidate rows (a wave's own output, so a wave that produced rows counts as
progress and immediately earns another pass).

Each pass:
  1. take the watermark;
  2. run `candidate_factory --wave <prefix>_<stamp> --limit 0 ... --land` (its own freshness
     window skips units it searched recently, so a pass continues the frontier);
  3. if the watermark moved since step 1, run again at once; otherwise sleep `--interval`
     seconds and re-check (a lane finding or a new rule wakes it).

USAGE
    python3 tools/factory_loop.py --prefix auto --workers 6 --budget-seconds 60
    python3 tools/factory_loop.py --once          # one pass, then exit
    python3 tools/factory_loop.py --status        # watermark + last pass, no run

The loop holds `build/scratch/queue/factory.loop.lock` so two supervisors cannot run at once.
It never installs and never runs a tree build: the factory only searches and hands
`installable_ready` to the orchestrator, which calls `land_manifest` itself.
"""
from __future__ import annotations

import argparse
import copy
import hashlib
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
LOCK = ROOT / "build" / "scratch" / "queue" / "factory.loop.lock"
STATE = ROOT / "scratch" / "data" / "factory_loop.json"

_SCHEMA = (
    "CREATE TABLE IF NOT EXISTS factory_heartbeat ("
    "ts REAL, phase TEXT, pass INTEGER, wave TEXT, pid INTEGER, note TEXT)",
    "CREATE TABLE IF NOT EXISTS factory_reported ("
    "unit TEXT PRIMARY KEY, wave TEXT, ts REAL)",
    # DEFECT #1808: a terminal SOURCE wall is lane work, not another factory sweep.  A wave's
    # next_lever TEXT is not claimable: lanes cannot query it, and a unit the selection never
    # picked has no current-wave row at all.  One current row per (unit, wall_class) carries the
    # exact census lever and the body/recipe that proved the wall.
    "CREATE TABLE IF NOT EXISTS source_wall_handoff ("
    "unit TEXT, wall_class TEXT, wave TEXT, ts REAL, seq_exact REAL, residual_blocks INTEGER, "
    "built_sha1 TEXT, compiler TEXT, flags TEXT, lever TEXT, "
    "PRIMARY KEY (unit, wall_class))",
)


def _con() -> sqlite3.Connection:
    con = sqlite3.connect(DB, timeout=120)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=120000")
    for ddl in _SCHEMA:
        con.execute(ddl)
    con.commit()
    return con


def db_probe() -> tuple[float, str]:
    """Time a real write transaction (BEGIN IMMEDIATE) so a hung database is visible.

    `candidate_factory` is a heavy writer: six workers persisting candidate rows while five
    lanes write measurements and the MCP server answers queries. WAL allows one writer at a
    time, so a probe that takes seconds means every other writer is queueing behind it.
    """
    t0 = time.time()
    try:
        con = sqlite3.connect(DB, timeout=30)
        try:
            con.execute("PRAGMA busy_timeout=30000")
            con.execute("BEGIN IMMEDIATE")
            con.execute("ROLLBACK")
        finally:
            con.close()
        return (time.time() - t0) * 1000.0, "ok"
    except sqlite3.Error as exc:
        return (time.time() - t0) * 1000.0, f"busy: {exc}"


def beat(phase: str, index: int, wave: str = "", note: str = "") -> None:
    """Heartbeat: a row every cycle, so `--status` can tell running from wedged.

    Written during a pass (while the child runs) and while idle, so a supervisor that stops
    beating is visibly dead rather than merely quiet.
    """
    now = time.time()
    db_ms, db_state = db_probe()
    note = (note + f" [db {db_ms:.0f}ms {db_state}]").strip()
    try:
        con = _con()
        try:
            con.execute("INSERT INTO factory_heartbeat VALUES (?,?,?,?,?,?)",
                        (now, phase, index, wave, os.getpid(), note[:280]))
            # keep the table small: the last 500 beats are plenty for liveness introspection
            con.execute("DELETE FROM factory_heartbeat WHERE ts < ?", (now - 7 * 86400,))
            con.commit()
        finally:
            con.close()
    except sqlite3.Error:
        pass
    try:
        prev = {}
        try:
            prev = json.loads(STATE.read_text())
        except (OSError, ValueError):
            prev = {}
        prev.update({"heartbeat_ts": now, "phase": phase, "pass": index, "wave": wave,
                     "pid": os.getpid(), "note": note[:200]})
        STATE.write_text(json.dumps(prev, indent=1) + "\n")
    except OSError:
        pass


def child_cmd(a, wave: str, resumed: bool) -> list[str]:
    """The candidate_factory command one pass runs. Built here so a test can inspect it.

    `--no-window` forwards `--force`, which drops the six-hour freshness exclusion: every pass
    then selects the WHOLE unmatched corpus instead of "units nobody searched today". The loop's
    cycle fallback already re-covered the frontier once the fresh set ran dry, but between those
    points a pass could select 15 units out of 1,596 and still call itself a sweep (pass 10).
    """
    cmd = [PY, "tools/candidate_factory.py", "--wave", wave, "--limit", str(a.limit),
           "--workers", str(a.workers), "--budget-seconds", str(a.budget_seconds),
           "--rounds", str(a.rounds), "--order", a.order,
           # The per-unit search knobs a pass needs to be steerable: the shape/spell
           # budgets decide how hard one unit is worked, `--class`/`--status` scope the
           # sweep, and `--shallow` is the cheap mode. Forwarding them means the supervisor
           # can be asked for them instead of every caller re-learning the child's CLI.
           "--shape-budget", str(a.shape_budget),
           "--spell-budget", str(a.spell_budget)]
    if a.jobs is not None:
        # Forwarded ONLY when the operator asked for it.  The child derives it from
        # --workers otherwise (cand_search.auto_jobs), and a hard-coded `2` here is what
        # kept the supervisor from ever using the machine it was given: --workers 4 left
        # 8 of 16 cores idle with no way to see why.
        cmd += ["--jobs", str(a.jobs)]
    if a.class_:
        cmd += ["--class", a.class_]
    if a.status_filter:
        cmd += ["--status", a.status_filter]
    if a.shallow:
        cmd.append("--shallow")
    if a.no_reopen:
        cmd.append("--no-reopen")
    if getattr(a, "no_window", False):
        # NO WINDOW: `--force` drops the six-hour freshness exclusion, so every pass selects the
        # WHOLE unmatched corpus instead of "units nobody searched today". The cycle fallback
        # already re-covered the frontier after the fresh set ran dry, but between those points a
        # pass could select 15 units out of 1,596 and call it a sweep (pass 10: 15 units, 104 s).
        # Live lane claims are still honoured (candidate_factory filters `_claimed` unless
        # --include-claimed), so this widens the sweep without touching a lane's units.
        cmd.append("--force")
        # DEFECT #2254: `--force` also suppressed the wall-lever seeders.  A whole-corpus
        # pass then re-derived 737 open units (59,397.9 CPU-s, 28,360 compiles, 0 installs)
        # while 458 published wall cells still owned a seedable incumbent body.  Keep the
        # gate off, but ask the child to create levers for those walls before the sweep.
        cmd.append("--seed-wall")
    if a.include_claimed:
        cmd.append("--include-claimed")
    if resumed:
        cmd.append("--resume")
    return cmd


def notify_installable(index: int, wave: str) -> list[str]:
    """Queue an orchestrator notice for every installable row this wave has produced.

    The factory's own `--land` runs at the end of the pass, but a unit that is exact NOW is
    information the orchestrator can act on immediately (and it is the signal the user asked
    for). Duplicates are suppressed by factory_reported.
    """
    found: list[str] = []
    try:
        con = _con()
        try:
            rows = con.execute(
                "SELECT unit, seq_exact, folded_exact, path FROM candidate "
                "WHERE wave=? AND installable=1", (wave,)).fetchall()
            for r in rows:
                if con.execute("SELECT 1 FROM factory_reported WHERE unit=?",
                               (r["unit"],)).fetchone():
                    continue
                con.execute("INSERT OR REPLACE INTO factory_reported VALUES (?,?,?)",
                            (r["unit"], wave, time.time()))
                msg = (f"factory found {r['unit']} installable (seq {r['seq_exact']}, "
                       f"folded {r['folded_exact']}) in wave {wave}; body {r['path']}")
                try:
                    con.execute(
                        "INSERT INTO lane_notice(lane, ts, kind, unit, message, delivered) "
                        "VALUES ('orchestrator', ?, 'installable', ?, ?, NULL)",
                        (time.time(), r["unit"], msg))
                except sqlite3.Error:
                    pass
                found.append(r["unit"])
            con.commit()
        finally:
            con.close()
    except sqlite3.Error:
        pass
    for unit in found:
        print(json.dumps({"INSTALLABLE": unit, "wave": wave}), flush=True)
    return found


# The tools whose code the loop's decisions depend on. A pass started before one of them
# changed is running stale logic; `--audit` reports it and the loop restart is warranted.
WATCH = ("tools/candidate_factory.py", "tools/cand_search.py", "tools/reuse.py",
         "tools/permute.py", "tools/body_sweep.py", "tools/db.py",
         "tools/mcp/handlers/protofast.py", "tools/mcp/handlers/permute.py",
         "tools/mcp/handlers/lanes.py", "tools/mcp/handlers/memo.py",
         "tools/body_piece_index.py", "tools/lift_matrix.py")


def coverage() -> dict:
    """Matched / total code bytes and open units: the loop's real stopping condition."""
    con = _con()
    try:
        row = con.execute(
            "SELECT COALESCE(SUM(text_size),0) code_total, "
            "COALESCE(SUM(CASE WHEN status='matched' THEN text_size ELSE 0 END),0) code_matched, "
            "COALESCE(SUM(data_size),0) data_total, "
            "COALESCE(SUM(CASE WHEN status='matched' THEN data_size ELSE 0 END),0) data_matched, "
            "SUM(CASE WHEN status!='matched' AND text_size>0 THEN 1 ELSE 0 END) open "
            "FROM unit").fetchone()
    finally:
        con.close()
    ct, cm, dt, dm, open_units = (int(x or 0) for x in row[:5])
    # The decomp goal is CODE: the loop runs while matched code bytes < total code bytes.
    return {"code_total": ct, "code_matched": cm,
            "code_pct": round(100.0 * cm / ct, 4) if ct else 100.0,
            "data_total": dt, "data_matched": dm,
            "data_pct": round(100.0 * dm / dt, 4) if dt else 100.0,
            "open_units": open_units,
            "complete": bool(ct) and cm >= ct}


def code_freshness(since_ts: float | None = None) -> dict:
    """Which watched tool files are newer than `since_ts` (a pass start)."""
    changed = []
    for rel in WATCH:
        p = ROOT / rel
        try:
            if p.is_file() and since_ts is not None and p.stat().st_mtime > since_ts:
                changed.append(rel)
        except OSError:
            continue
    return {"watched": len(WATCH), "newer_than_pass": changed,
            "stale": bool(changed)}


def watermark() -> dict:
    """Everything whose change means the next pass could make a different decision."""
    out: dict = {}
    con = _con()
    try:
        for name, sql in (
                ("findings", "SELECT COUNT(*) FROM finding_unit"),
                ("findings_ts", "SELECT COALESCE(MAX(ts),0) FROM finding_unit"),
                ("measures", "SELECT COUNT(*) FROM body_measure"),
                ("strategies", "SELECT COUNT(*) FROM permute_strategy"),
                ("atlas", "SELECT COUNT(*) FROM wall_atlas_unit"),
                ("candidates", "SELECT COUNT(*) FROM candidate"),
                ("waves", "SELECT COUNT(*) FROM candidate_wave")):
            try:
                out[name] = con.execute(sql).fetchone()[0]
            except sqlite3.Error:
                out[name] = 0
    finally:
        con.close()
    try:
        sys.path.insert(0, str(ROOT / "tools" / "mcp"))
        from handlers import protofast as PF  # noqa: PLC0415
        out["fixers"] = len(PF.FIXERS)
    except Exception:  # noqa: BLE001
        out["fixers"] = 0
    return out


_CHILD = None


def _track_child(proc) -> None:
    global _CHILD
    _CHILD = proc


def _wait_for_other_child(wave: str, max_wait: float, index: int = 0) -> float:
    """Seconds waited for a candidate_factory ALREADY running `wave` (never kills it).

    Only the real driver process counts.  A candidate_factory's persistent forkserver server
    embeds the same command line (`... from multiprocessing.forkserver import main ... tools/
    candidate_factory.py --wave X ...`) and survives long after its parent exits, so matching
    on the command line alone made a restarted supervisor wait on a dead run's worker server
    for the whole --adopt-wait window (measured: a 14-minute stall with a stale heartbeat).
    A shell wrapper that merely mentions the command is excluded the same way.
    """
    import glob  # noqa: PLC0415
    needle = f"candidate_factory.py --wave {wave} "
    t0 = time.time()
    while True:
        others = []
        for path in glob.glob("/proc/[0-9]*/cmdline"):
            try:
                with open(path, "rb") as fh:
                    cmd = fh.read().replace(b"\x00", b" ").decode(errors="replace")
            except OSError:
                continue
            if needle not in cmd or "factory_loop.py" in cmd:
                continue
            # forkserver servers, shells and `python -c` wrappers are not the driver.
            if "forkserver" in cmd or " -c " in cmd or "python3 -c" in cmd:
                continue
            if "/bin/bash" in cmd or "/bin/sh" in cmd:
                continue
            others.append(path.split("/")[2])
        if not others:
            return time.time() - t0
        if time.time() - t0 >= max_wait:
            print(json.dumps({"adopt_wait_timeout": max_wait,
                              "still_running": others[:4]}), flush=True)
            return time.time() - t0
        # A legitimate wait must still look alive: the audit reads the heartbeat, and a
        # silent 30-minute sleep is indistinguishable from a wedged supervisor.
        beat("running", index, wave, f"waiting for an existing child on {wave}")
        time.sleep(5.0)


def _on_term(signum, frame):  # noqa: ANN001
    # Take our OWN child down with us so a graceful stop cannot orphan it.  This never
    # touches another supervisor's child (the user constraint) - only the process this
    # supervisor started.
    proc = _CHILD
    if proc is not None and proc.poll() is None:
        try:
            proc.terminate()
            proc.wait(timeout=15)
        except Exception:  # noqa: BLE001
            pass
    raise SystemExit(0)


def _prune_due(hours: float) -> bool:
    """True when the raw-evidence tables have not been pruned for `hours`."""
    try:
        st = json.loads(STATE.read_text())
        last = st.get("last_prune", 0)
    except (OSError, ValueError):
        last = 0
    return time.time() - last >= hours * 3600


def _prune_mark(reset: bool = False) -> None:
    try:
        st = {}
        try:
            st = json.loads(STATE.read_text())
        except (OSError, ValueError):
            st = {}
        st["last_prune"] = 0 if reset else time.time()
        STATE.write_text(json.dumps(st, indent=1) + "\n")
    except OSError:
        pass


# `--order p` in candidate_factory._order_by_probability reads smart_loop_unit_state's
# p_install ranking, and falls back to the live body tuple as soon as its newest `updated`
# is more than 2 h old.  MEASURED (audit_smart_loop, 30 days, 2-day holdout): the P(install)
# order reaches 4 KB of fresh installable bytes in 6,338 CPU-s against 29,801 for
# size-ascending - the largest single lever in the factory's own sweep.  auto133/134/135
# all ran with a 4-6 day stale snapshot because nothing in the supervisor rebuilt it, so
# `--order p` silently meant the fallback in every one of those campaigns.  Rebuild it
# in-process at pass start when stale; best-effort, so a failure never stops the sweep.
SNAPSHOT_MAX_AGE_S = 2 * 3600  # must match candidate_factory._order_by_probability


def _snapshot_refresh_if_stale(index: int) -> bool:
    """Rebuild the P(install) snapshot if it is missing or older than the ordering gate.

    Returns True only when a rebuild actually ran.  One cheap read decides staleness, so a
    fresh snapshot costs a single query per pass; the 30-day history scan only happens when
    the ordering would have degraded anyway.
    """
    try:
        probe = _con()
        try:
            row = probe.execute(
                "SELECT MAX(updated) AS newest, COUNT(*) AS n FROM smart_loop_unit_state"
            ).fetchone()
            newest = float(row["newest"] or 0.0)
            if int(row["n"]) and time.time() - newest <= SNAPSHOT_MAX_AGE_S:
                return False
        finally:
            probe.close()
        sys.path.insert(0, str(ROOT / "tools"))
        import loop_state  # noqa: PLC0415 - imported lazily; the sweep must not depend on it
        con = _con()
        try:
            loop_state.ensure(con)
            result = loop_state.snapshot(con)
        finally:
            con.close()
        print(json.dumps({"snapshot_refreshed": True, "pass": index, **result}),
              flush=True)
        beat("snapshot", index, "",
             f"refreshed P(install) snapshot: {result.get('units')} units")
        return True
    except Exception as exc:  # noqa: BLE001 - a stale snapshot is not fatal
        print(json.dumps({"snapshot_error": f"{type(exc).__name__}: {exc}"}),
              flush=True)
        return False


# The prune is chunked and commits between batches specifically so it can coexist with a
# sweep, but it used to be launched with subprocess.run(timeout=3600): the supervisor sat
# idle until it finished.  MEASURED 2026-11-20 (auto123): pass 1 finished 13:46:31, pass 2
# could not start until 13:52:45 - 329 s of no pass, no heartbeat beat, no wave row, while
# db_prune --apply --max-rows 8000000 --checkpoint worked on the 32.3 GB DB and permute_word
# sat at its 8M cap.  auto120's first wave was delayed ~14 min by the same hook.  Launch it
# in the background instead; the mark goes down at LAUNCH so a second pass cannot spawn a
# second prune, and Popen's stdout goes to a log file so a full pipe cannot stall the child.
_PRUNE_PROC: subprocess.Popen | None = None


# ---- donor-corpus feeding (defect #2263) ----
# The piece seeder's only inexhaustible donor source is `body_piece`, the cross-unit
# word -> source-line corpus.  Measured 2026-12-03: it held 200 of the 5 170 indexable
# matched bodies, so `piece_lever_seed` answered "no compatible donor line" or "all N
# compatible donor lines already priced" on the open units whose only remaining lever is a
# donor line.  Indexing a matched body is a one-off compile that teaches every future piece
# plan, so a dry pass is the right time to buy more of it: the pass that cannot spend a
# lever should spend its idle CPU creating one, and only stop once the corpus is complete.
CORPUS_FEED_LOG = ROOT / "scratch" / "logs" / "body_piece_index.log"


def corpus_gap(con: sqlite3.Connection) -> dict:
    """How many matched bodies the piece-donor corpus has never learned.

    Same population `tools/body_piece_index.py` indexes: matched units with a text body
    between 40 and 4 000 bytes.  `indexed` counts distinct `body_piece` units, which is the
    table's own coverage, so an interrupted or failing index run can never report growth it
    did not produce.
    """
    try:
        matched = int(con.execute(
            "SELECT COUNT(*) FROM unit WHERE status='matched' "
            "AND text_size BETWEEN 40 AND 4000").fetchone()[0] or 0)
        indexed = int(con.execute(
            "SELECT COUNT(DISTINCT unit) FROM body_piece").fetchone()[0] or 0)
    except sqlite3.Error:
        return {"matched": 0, "indexed": 0, "gap": 0}
    return {"matched": matched, "indexed": indexed, "gap": max(0, matched - indexed)}



def _crash_retry(a, index: int, limit: int = 2) -> bool:
    """Allow a small number of pass retries for a dead worker layer."""
    seen = getattr(a, "_crash_retries", 0)
    if seen >= limit:
        return False
    try:
        a._crash_retries = seen + 1
    except Exception:  # noqa: BLE001 - Namespace should accept it
        return False
    return True

def close_pass(index: int, a) -> dict:
    """Spend a fixed slice on CLOSING each of a few units before moving on.

    The sweep optimises a tuple; this optimises a finish. For each unit it tries every body the
    unit already owns, then declaration order, spelling and statement order, and it keeps going
    until the clock expires - not until the first improvement. A body that becomes exact goes
    straight to the image proof; a proof that fails demotes the body and the search continues
    with the remaining budget. When the money runs out the improvement is kept as a bare row
    and the unit gets a `close-attempt-exhausted` wall row naming the axes spent.

    This is the session's closing recipe, on a clock, over shuffled units.
    """
    if not getattr(a, "close", True):
        return {"tried": 0, "closed": [], "cost_s": 0.0}
    import random as _random
    import factory_close as FC  # noqa: PLC0415
    units = max(1, int(getattr(a, "close_units", 4) or 4))
    budget = float(getattr(a, "close_seconds", 60.0) or 60.0)
    band = int(getattr(a, "close_band", 25) or 0)
    con = _con()
    try:
        rows = con.execute(
            "SELECT u.module || ':' || u.name, COALESCE(pa.differing, 9999) "
            "FROM unit u LEFT JOIN provenance_audit pa "
            "  ON pa.unit = u.module || ':' || u.name WHERE u.status='asm'").fetchall()
    except sqlite3.Error:
        rows = []
    finally:
        con.close()
    if not rows:
        return {"tried": 0, "closed": [], "cost_s": 0.0}
    # THE BAND. Every close this session came from a body within a couple of dozen words of
    # retail, and only ~216 of 1,697 open units are in the 1-25 band: a uniform shuffle spends
    # most of the close budget on units that cannot close this pass. Draw from the band first
    # and widen only when it cannot fill the pass.
    def _pick(max_gap: int) -> list[str]:
        pool = [u for u, d in rows if max_gap <= 0 or d <= max_gap]
        _random.Random(1000 + index).shuffle(pool)
        return pool
    if band <= 0:
        rows_sel = _pick(0)
    else:
        rows_sel = _pick(band)
        if len(rows_sel) < units:
            rows_sel += [u for u in _pick(100) if u not in set(rows_sel)][:units * 4]
        if len(rows_sel) < units:
            rows_sel += [u for u in _pick(0) if u not in set(rows_sel)]
    rows = rows_sel
    closed, tried, cost, improved = [], 0, 0.0, []
    batch = rows[:units]
    parallel = max(1, int(getattr(a, "close_parallel", 2) or 2))
    # A unit rarely has six viable variants at once, so six compile workers inside ONE unit leave
    # cores idle. Run several units at the same time; each still owns its budget and its own
    # seen-set, and the DB writes are one batch per unit.
    def _run(unit: str):
        beat("closing", index, "", f"{unit}: {int(budget)} s to close")
        try:
            return unit, FC.close_unit(unit, budget)
        except Exception as exc:  # noqa: BLE001 - one unit must never stop the loop
            print(json.dumps({"close_error": f"{unit}: {type(exc).__name__}: {exc}"}),
                  flush=True)
            return unit, None
    if parallel > 1 and len(batch) > 1:
        from concurrent.futures import ThreadPoolExecutor as _TPE  # noqa: PLC0415
        with _TPE(max_workers=min(parallel, len(batch))) as pool:
            results = list(pool.map(_run, batch))
    else:
        results = [_run(u) for u in batch]
    for unit, got in results:
        if not got:
            continue
        tried += 1
        cost += float(got.get("cost_s") or 0)
        if got.get("closed"):
            closed.append(unit)
        elif got.get("improved"):
            improved.append(unit)
    if tried:
        print(json.dumps({"close_pass": {"units": tried, "closed": closed,
                                         "cost_s": round(cost, 1)}}, indent=1), flush=True)
    return {"tried": tried, "closed": closed, "improved": improved,
            "cost_s": round(cost, 1)}


def proof_pass(index: int, a) -> dict:
    """Prove every bare-exact body's IMAGE before calling it installable.

    A body that passes the object predicate can still move the DOL/REL: a definition that
    collides with another unit, a section at another offset. The lander sees that and refuses
    the row after the pass has already been spent, so the factory now asks the question itself,
    at hand-off: `link_screen.screen_entries` stages the source, rebuilds the module and
    compares the image hash. SAFE -> queue it. FAILED -> demote it (clear the installable flag,
    record `image-proof-failed`) and leave the unit in the frontier to be worked again.
    """
    if not getattr(a, "proof", True):
        return {"proved": 0, "safe": [], "demoted": []}
    limit = max(1, int(getattr(a, "proof_units", 4) or 4))
    import factory_proof as FP  # noqa: PLC0415
    import factory_db as FDB  # noqa: PLC0415
    FP.ensure_schema()
    # Pending rows live in the evidence DB; the unit status filter needs the big one, so read
    # the candidates here and drop any unit the tree already holds.
    try:
        con = FDB.connect()
        cand = con.execute("SELECT unit, src, compiler, flags FROM candidate_proof_pending "
                           "ORDER BY ts LIMIT ?", (limit * 4,)).fetchall()
        con.close()
    except sqlite3.Error:
        cand = []
    openunits = set()
    try:
        con = _con()
        openunits = {r[0] for r in con.execute("SELECT module || ':' || name FROM unit "
                                               "WHERE status='asm'")}
    except sqlite3.Error:
        pass
    finally:
        try:
            con.close()
        except Exception:  # noqa: BLE001
            pass
    rows = [r for r in cand if r[0] in openunits][:limit]
    safe, demoted = [], []
    if rows:
        beat("image_proof", index, "", f"batch of {len(rows)}: one build proves them all")
        batch = [{"unit": u, "src": s, "compiler": c, "flags": (f or []) if not isinstance(f, str)
                  else __import__("json").loads(f) if f.strip().startswith("[") else f.split(),
                  "post": "true"} for u, s, c, f in rows]
        try:
            got = FP.handoff_many(batch)
            safe = got.get("safe") or []
            demoted = [d.get("unit") if isinstance(d, dict) else d
                       for d in (got.get("demoted") or [])]
        except Exception as exc:  # noqa: BLE001 - a proof must never stop the loop
            print(json.dumps({"proof_error": f"{type(exc).__name__}: {exc}"}), flush=True)
        try:
            con = FDB.connect()
            for unit in safe:
                con.execute("DELETE FROM candidate_proof_pending WHERE unit=?", (unit,))
            for unit in demoted:
                con.execute("UPDATE candidate_proof_pending SET tried=tried+1, note=?, ts=? "
                            "WHERE unit=?", ("image hash moved", time.time(), unit))
            con.commit()
            con.close()
        except sqlite3.Error:
            pass
    if safe or demoted:
        print(json.dumps({"image_proof": {"safe": safe, "demoted": demoted}}, indent=1),
              flush=True)
    return {"proved": len(rows), "safe": safe, "demoted": demoted}


def shape_pass(index: int, a) -> dict:
    """Spend a dry pass on the lanes' own lever: SOURCE SHAPE with a no-op acceptance.

    The factory's arrows were post-chain fixers, which rewrite retail's words. The lanes
    close by editing declarations/statements so the compiler allocates retail's registers,
    and prove it with `post='true'`. That whole class was missing here, so the factory kept
    producing adoptions while the lanes produced closes (fn_801FCA0C 21 -> 0 words, fn_15_AE8
    464 -> 450, fn_17_6B84 84.6 -> 91.3 on the same lever).

    Selected units: open, newest candidate body is size-equal and within the colouring zone
    (seq >= 55), and not already measured with a no-op post. Bounded by --shape-units and
    --shape-tries; runs after the pass finishes, so it owns the box.
    """
    if not getattr(a, "shape", True):
        return {"tried": 0, "exact": [], "new_handoffs": 0}
    limit = max(0, int(getattr(a, "shape_units", 8) or 0))
    tries = max(0, int(getattr(a, "shape_tries", 12) or 0))
    if not limit or not tries:
        return {"tried": 0, "exact": [], "new_handoffs": 0}
    con = _con()
    try:
        rows = con.execute(
            """SELECT c.unit, c.path, c.compiler, c.flags
               FROM candidate c
               JOIN unit u ON u.module || ':' || u.name = c.unit
               WHERE u.status='asm' AND c.size_equal=1 AND c.seq_exact >= 55
                 AND LOWER(REPLACE(TRIM(COALESCE(c.post,'')),' ','')) <> 'true'
                 AND c.ts = (SELECT MAX(c2.ts) FROM candidate c2 WHERE c2.unit=c.unit)
                 AND c.path IS NOT NULL
               ORDER BY c.seq_exact DESC, c.ts DESC LIMIT ?""",
            (limit,)).fetchall()
    except sqlite3.Error:
        rows = []
    finally:
        con.close()
    import factory_shape as FS  # noqa: PLC0415
    exact, tried = [], 0
    for unit, path, compiler, flags in rows:
        src = Path(path)
        if not src.is_absolute():
            src = ROOT / src
        if not src.is_file():
            continue
        beat("srcshape", index, "", f"{unit}: declaration/statement order")
        try:
            out = FS.search(unit, str(src), compiler, flags, max_trials=tries)
        except Exception as exc:  # noqa: BLE001 - a shape search must never stop the loop
            print(json.dumps({"shape_error": f"{unit}: {type(exc).__name__}: {exc}"}),
                  flush=True)
            continue
        tried += 1
        if out.get("ok"):
            exact.append(unit)
    if exact:
        print(json.dumps({"srcshape": {"units": tried, "exact": exact,
                                       "handoffs": len(exact)}}, indent=1), flush=True)
    return {"tried": tried, "exact": exact, "new_handoffs": len(exact)}


def corpus_feed_decision(feed: dict | None) -> bool:
    """A dry pass that bought donor material is not the end of the campaign.

    Growth is measured from `body_piece` before and after the child, not from its exit
    code: an indexer that dies halfway still taught the corpus whatever it committed, and
    that is a real lever for the next pass.  A dry pass on a complete corpus returns False
    and the loop stops exactly as before.
    """
    return bool(feed and int(feed.get("new_units") or 0) > 0)


def corpus_feed(index: int, a) -> dict | None:
    """Index matched bodies into the donor corpus before a dry stop.  Returns the delta.

    Bounded by `--corpus-feed-units` and `--corpus-feed-seconds` so a dry stop can never
    become an unbounded maintenance job; resumable because the indexer skips every unit
    already in `body_piece`.  Runs with the pass finished, so it owns the box and does not
    compete with a sweep (unlike a feed at pass start).
    """
    if not getattr(a, "corpus_feed", True):
        return None
    con = _con()
    try:
        before = corpus_gap(con)
    finally:
        con.close()
    if before["gap"] <= 0:
        return {"before": before, "after": before, "new_units": 0, "rc": 0}
    units = max(0, int(getattr(a, "corpus_feed_units", 512) or 0))
    budget = float(getattr(a, "corpus_feed_seconds", 900.0) or 0.0)
    workers = max(1, int(getattr(a, "corpus_feed_workers", 8) or 8))
    CORPUS_FEED_LOG.parent.mkdir(parents=True, exist_ok=True)
    cmd = [PY, str(ROOT / "tools" / "body_piece_index.py"),
           "--limit", str(units), "--workers", str(workers)]
    beat("corpus", index, "", f"indexing up to {units} matched bodies into body_piece "
                              f"(corpus {before['indexed']}/{before['matched']})")
    rc = None
    timed_out = False
    try:
        with CORPUS_FEED_LOG.open("a") as sink:
            try:
                rc = subprocess.run(cmd, cwd=str(ROOT), stdout=sink,
                                    stderr=subprocess.STDOUT,
                                    timeout=budget or None).returncode
            except subprocess.TimeoutExpired:
                timed_out = True
    except Exception as exc:  # noqa: BLE001 - a feed must never stop the loop
        print(json.dumps({"corpus_feed_error": f"{type(exc).__name__}: {exc}"}),
              flush=True)
        return None
    con = _con()
    try:
        after = corpus_gap(con)
    finally:
        con.close()
    return {"before": before, "after": after,
            "new_units": max(0, after["indexed"] - before["indexed"]),
            "rc": rc, "timeout": timed_out}


def _prune_reap() -> None:
    """Collect a finished prune without ever waiting for one still running.

    DEFECT #2260: a prune that could not finish used to be reported as rc 0 and the mark
    stood, so the 6 h window restarted with a 60 GB database that had never been pruned
    (`factory_prune.log`: a page of "prune skipped: wall budget 120s exhausted").  A
    non-zero exit now prints `prune_incomplete` with the child's own last line and CLEARS
    the mark, so the next pass retries instead of waiting out the window.
    """
    global _PRUNE_PROC
    proc = _PRUNE_PROC
    if proc is None:
        return
    rc = proc.poll()
    if rc is None:
        return
    _PRUNE_PROC = None
    if rc == 0:
        print(json.dumps({"prune_done": True, "rc": 0}), flush=True)
        return
    reason = ""
    try:
        lines = [ln.strip() for ln in (ROOT / "scratch" / "logs" / "factory_prune.log")
                 .read_text(errors="replace").splitlines() if ln.strip()]
        reason = lines[-1][:200] if lines else ""
    except OSError:
        pass
    print(json.dumps({"prune_incomplete": True, "rc": rc, "reason": reason}), flush=True)
    _prune_mark(reset=True)


def _prune_start(a, index: int) -> bool:
    """Start one background prune if due. Returns True when a prune was launched."""
    global _PRUNE_PROC
    _prune_reap()
    if _PRUNE_PROC is not None or not _prune_due(a.prune_hours):
        return False
    log = None
    try:
        log_path = ROOT / "scratch" / "logs" / "factory_prune.log"
        log_path.parent.mkdir(parents=True, exist_ok=True)
        log = log_path.open("a")
        _PRUNE_PROC = subprocess.Popen(
            [PY, str(ROOT / "tools" / "db_prune.py"), "--apply",
             "--keep-days", str(a.keep_days),
             "--keep-src-days", str(a.keep_src_days),
             "--wall-seconds", str(a.prune_wall_seconds),
             "--max-rows", str(a.max_rows), "--checkpoint"],
            cwd=str(ROOT), stdout=log, stderr=subprocess.STDOUT, text=True)
        log.close()
        log = None
        _prune_mark()  # at launch: the prune yields the lock, the pass must not wait for it
        beat("pruning", index, "",
             f"db_prune running in background (pid {_PRUNE_PROC.pid})")
        return True
    except Exception as exc:  # noqa: BLE001 - a prune must not stop the sweep
        if log is not None:
            log.close()
        _PRUNE_PROC = None
        print(json.dumps({"prune_error": f"{type(exc).__name__}: {exc}"}),
              flush=True)
        return False


def _lock() -> bool:
    LOCK.parent.mkdir(parents=True, exist_ok=True)
    if LOCK.is_file():
        try:
            pid = int(LOCK.read_text().strip() or 0)
        except (OSError, ValueError):
            pid = 0
        if pid and Path(f"/proc/{pid}").exists():
            return False
        LOCK.unlink(missing_ok=True)
    LOCK.write_text(str(os.getpid()))
    return True


def _unlock() -> None:
    try:
        if LOCK.is_file() and LOCK.read_text().strip() == str(os.getpid()):
            LOCK.unlink()
    except OSError:
        pass


def _claimed_units(limit: int = 8) -> list[str]:
    """Units live lanes currently hold. Their bodies are the ones a lane will open next.

    `smart_loop` is excluded on purpose: it is a companion process that claims the units
    IT is about to search, so including its leases would make this pass spend the
    factory's budget on the same units at the same time.  A real lane claims a unit
    because a human will read the body next; that is the population this pass serves.
    """
    try:
        con = _con()
        try:
            now = time.time()
            rows = con.execute(
                "SELECT unit FROM lane_claim WHERE expires_at > ? "
                "AND COALESCE(lane,'') <> 'smart_loop' "
                "GROUP BY unit ORDER BY MIN(ts) LIMIT ?", (now, limit)).fetchall()
            return [r[0] for r in rows]
        finally:
            con.close()
    except sqlite3.Error:
        return []


def _live_claim_count() -> int:
    """Distinct units with an unexpired lease, for claim-starved diagnostics only.

    auto161 pass 2 had 900 such leases over a 929-unit pool; MCP `lane_claims` reported
    `expired=0`, so reaping was not a repair.  This is a READ: a claim is authoritative
    until its holder stops beating or its lease expires, and the lane-scoped repair below
    serves those units with `--include-claimed` instead of touching their rows.
    """
    try:
        con = _con()
        try:
            row = con.execute(
                "SELECT COUNT(DISTINCT unit) FROM lane_claim WHERE expires_at > ?",
                (time.time(),)).fetchone()
            return int((row[0] if row else 0) or 0)
        finally:
            con.close()
    except sqlite3.Error:
        return 0


def lane_scope_enabled(a) -> bool:
    """Should a pass start with the small lane-scoped sweep?

    An operator asking for a FIFTY-UNIT pass wants fifty units, not a six-unit lane warm-up
    first: `lane_scope_pass` runs before `one_pass` on every pass, so the newest `wave_plan`
    row is the lane wave and the watch shows 6/6 while the requested sweep has not started.
    `--no-lane-scope` turns it off; the default keeps the original behaviour.
    """
    return not bool(getattr(a, "no_lane_scope", False))


def lane_scope_pass(a, index: int) -> dict | None:
    """Sweep the units live lanes are holding BEFORE the global ascending pass.

    The factory exists to lift code so lanes do not re-derive it, but a global ascending pass
    over ~1,950 units reaches a lane's four units only once in hours. This small pass runs the
    same search on exactly the claimed units, so a lane sees new bodies for ITS units while it
    is still working. It never lands (the lane or the orchestrator installs) and it is bounded
    to a handful of units so it cannot starve the open-unit sweep.
    """
    units = _claimed_units(limit=max(1, min(12, a.workers * 2)))
    if not units:
        return None
    stamp = time.strftime("%H%M%S")
    wave = f"{a.prefix}_lane_{stamp}"
    log = ROOT / "scratch" / "tmp" / f"factory_lane_{stamp}.log"
    log.parent.mkdir(parents=True, exist_ok=True)
    cmd = [PY, str(ROOT / "tools" / "candidate_factory.py"),
           "--wave", wave, "--units", ",".join(units), "--include-claimed",
           "--limit", str(len(units)), "--workers", str(a.workers),
           "--budget-seconds", str(min(30.0, float(a.budget_seconds)))]
    if a.jobs is not None:
        cmd += ["--jobs", str(a.jobs)]  # same rule as the sweep pass: derive unless told
    if a.shallow:
        cmd.append("--shallow")
    started = time.time()
    beat("lane-scope", index, wave, f"lane-scoped pass over {len(units)} claimed unit(s)")
    try:
        with open(log, "w", encoding="utf-8") as sink:
            rc = subprocess.run(cmd, cwd=str(ROOT), stdout=sink,
                                stderr=subprocess.STDOUT, timeout=3600).returncode
    except subprocess.SubprocessError as exc:  # noqa: BLE001 - never stall the loop
        return {"wave": wave, "units": units, "error": str(exc)[:200]}
    out = {"wave": wave, "units": [u for u in units], "rc": rc,
           "seconds": round(time.time() - started, 1),
           "log": str(log.relative_to(ROOT))}
    print(json.dumps(out, indent=1), flush=True)
    return out


def one_pass(a, index: int) -> dict:
    # Do not start a pass into a database that is not accepting writes: every worker would
    # spend its first seconds in busy_timeout and the heartbeat would blame the factory. Wait
    # (bounded) for a write probe to succeed, and say so while waiting.
    waited = 0.0
    while True:
        ms, state = db_probe()
        if state == "ok" or waited >= a.db_wait:
            break
        beat("db-wait", index, "", f"database busy ({ms:.0f}ms): waiting to start a pass")
        time.sleep(5.0)
        waited += 5.0
    stamp = time.strftime("%H%M%S")
    wave = f"{a.prefix}_{stamp}"
    resumed = False
    # A killed pass must CONTINUE, not be replaced.  The factory's own freshness window
    # used to decide what a restarted supervisor did next, and the abandoned wave stayed
    # `finished=NULL` forever (19 of them by the time this was measured).  If the newest
    # pass under this prefix is unfinished and already wrote rows, resume it: selection
    # takes only the units it has not written.
    try:
        con = _con()
        try:
            row = con.execute(
                "SELECT w.wave, w.started, "
                "  (SELECT COUNT(*) FROM candidate c WHERE c.wave=w.wave) AS rows "
                "FROM candidate_wave w WHERE w.finished IS NULL AND w.wave LIKE ? "
                "ORDER BY w.started DESC LIMIT 1", (a.prefix + "_%",)).fetchone()
            # No age guard: the lock above proves no other supervisor is running, and a
            # wave carrying rows under this prefix is by definition abandoned work.
            if row and row["rows"]:
                wave, resumed = row["wave"], True
        finally:
            con.close()
    except sqlite3.Error:
        pass
    started = time.time()
    # Record the CURRENT pass as it starts, so `--audit` measures code staleness against the
    # pass that is actually running (it compared against the last COMPLETED pass and reported
    # stale forever after a restart).
    try:
        st = {}
        try:
            st = json.loads(STATE.read_text())
        except (OSError, ValueError):
            st = {}
        st["current"] = {"pass": index, "wave": wave, "started": started}
        STATE.write_text(json.dumps(st, indent=1) + "\n")
    except OSError:
        pass
    before = watermark()
    cmd = child_cmd(a, wave, resumed)
    # Run the pass as a child and poll it: a unit that becomes exact is reported the moment
    # its candidate row lands, not at the end of a 20-minute wave. The heartbeat is written on
    # every poll so the supervisor is visibly alive while the child works.
    # A previous supervisor may have been killed while its candidate_factory was running
    # this same wave.  That child is now an orphan and keeps writing the wave; a restarted
    # supervisor would resume the same wave and spawn a SECOND child (measured: two children
    # on auto_182814, double the WAL churn).  Never kill another instance - wait for it, then
    # continue from where its writes left the wave.  The wait is bounded so a stuck orphan
    # cannot stall the supervisor forever.
    waited = _wait_for_other_child(wave, a.adopt_wait, index)
    if waited:
        beat("running", index, wave, f"waited {waited:.0f}s for an existing child on {wave}")
    # The child's output goes to a FILE, never to a pipe. With PIPE the parent only poll()s
    # and does not read until the child exits, so once the child filled the 64 KB pipe buffer
    # it blocked in write() while the parent blocked waiting for an exit that could not come:
    # pass 3 ran 8,301 s with no compiles running and the heartbeat read "stalled" (message
    # channel: anon_pipe_read). A file cannot deadlock, and it leaves the pass log behind for
    # the next diagnosis.
    pass_log = ROOT / "scratch" / "tmp" / f"factory_pass_{index}.log"
    pass_log.parent.mkdir(parents=True, exist_ok=True)
    with open(pass_log, "w", encoding="utf-8") as _sink:
        proc = subprocess.Popen(cmd, cwd=str(ROOT), stdout=_sink,
                                stderr=subprocess.STDOUT, text=True)
        _track_child(proc)
        while proc.poll() is None:
            beat("running", index, wave, f"factory pass {index} running "
                 f"(log {pass_log.relative_to(ROOT)})")
            found = notify_installable(index, wave)
            time.sleep(15.0)
            if found:
                beat("running", index, wave, f"installable: {', '.join(found[:4])}")
    try:
        log_text = pass_log.read_text(errors="replace")
    except OSError:
        log_text = ""
    tail = log_text[-1200:]
    notify_installable(index, wave)
    after = watermark()
    changed = {k: (before.get(k), after.get(k)) for k in after if before.get(k) != after.get(k)}
    con = _con()
    try:
        n, exact = con.execute(
            "SELECT COUNT(*), COALESCE(SUM(installable),0) FROM candidate WHERE wave=?",
            (wave,)).fetchone()
        # The factory must also IMPROVE scores, not only close units: a pass that moves
        # twenty bodies from 40% to 80% is progress and has to be visible, or it cannot be
        # steered. Compare this wave's best tuple against every other wave's.
        imp = con.execute(
            """SELECT
                 SUM(CASE WHEN c.seq_exact > COALESCE(p.seq, -1) THEN 1 ELSE 0 END),
                 SUM(CASE WHEN c.folded_exact > COALESCE(p.folded, -1) THEN 1 ELSE 0 END),
                 SUM(CASE WHEN c.size_equal=1 AND COALESCE(p.size_equal,0)=0 THEN 1 ELSE 0 END)
               FROM candidate c
               LEFT JOIN (SELECT unit, MAX(seq_exact) seq, MAX(folded_exact) folded,
                                 MAX(size_equal) size_equal
                          FROM candidate WHERE wave<>? GROUP BY unit) p
                      ON p.unit=c.unit
               WHERE c.wave=?""", (wave, wave)).fetchone()
    finally:
        con.close()
    improved = {"seq": int((imp or (0, 0, 0))[0] or 0),
                "folded": int((imp or (0, 0, 0))[1] or 0),
                "size": int((imp or (0, 0, 0))[2] or 0)}
    summary = child_summary_from_log(log_text) or {}
    row = {"pass": index, "wave": wave, "rc": proc.returncode, "started": started,
           "seconds": round(time.time() - started, 1), "units": int(n or 0),
           "installable": int(exact or 0), "improved": improved,
           "changed": changed, "log_tail": tail,
           "selected": int(summary.get("selected") or 0),
           "skipped_claimed": int(summary.get("skipped_claimed") or 0)}
    # #2270: the run-fresh pool size is what distinguishes a dry sample from a dry RUN.
    if "run_fresh_pool" in summary:
        row["run_fresh_pool"] = summary.get("run_fresh_pool")
    # DEFECT #1855: a 23-selected/23-skipped pass produced no child notice because the
    # child never reached its zero-selection branch.  Synthesize the same structured row
    # so the supervisor can serve live lanes instead of blindly rotating the order.
    row["selection_exhaustion"] = (selection_exhaustion_from_log(log_text)
                                   or claim_starved_notice(row))
    # DEFECT #1921: chronic deferral is a standalone child row, not a field that only
    # exists on a zero-selection pass.  A productive pass must publish the handoff too.
    row["chronic_repeat_deferred"] = chronic_repeat_from_log(log_text)
    try:
        STATE.write_text(json.dumps({"last": row, "watermark": after}, indent=1) + "\n")
    except OSError:
        pass
    return row


# A rounding-level seq lift costs a whole wave without moving a unit toward an install.
# MEASURED auto147_122021 (2026-11-24): +0.08 seq_exact over 2677.73 CPU-s set
# progress=true, so no order rotation fired, while the two genuinely dry passes cost
# 3266.4 and 3341.7 CPU-s and did rotate.  Keep every gain in the report for diagnostics,
# but count only material ones toward --while-progress.  Set the env var to 0 for A/B.
MIN_PROGRESS_SEQ_DELTA = float(os.environ.get("SFA_MIN_PROGRESS_SEQ_DELTA", "0.5"))
BLOCK_SENTINEL = 10 ** 6  # must match cand_search.objective's no-block-count sentinel

# DEFECT #2266 (auto251_225409, 2026-12-04): a body that removed 25 residual blocks and
# gained 14.85 folded points was counted as a `micro_gain` because its alignment-based seq
# moved only 0.43 (< the 0.5 rounding guard).  The pass therefore stopped with
# `material_gains=0` and swept nothing further, although the objective tuple
# [0,0,65.62,65.62,-51,0] -> [0,0,66.05,80.47,-26,0] is much closer to an install.
# A large folded/block improvement is material distance, not rounding noise; keep both the
# seq threshold for small moves and the #1851 regression guard for dominant flips.
MATERIAL_FOLDED_DELTA = float(os.environ.get("SFA_MATERIAL_FOLDED_DELTA", "5.0"))
MATERIAL_BLOCK_DELTA = int(os.environ.get("SFA_MATERIAL_BLOCK_DELTA", "5"))


def _objective_regressed(before: tuple, after: tuple) -> bool:
    """Did any install-distance field move backwards by a material amount?

    The objective tuple is lexicographic, so the admissibility/size/bag fields can make a
    body with a much worse sequence score look like a gain.  DEFECT #1851 (auto158): that
    false progress kept --while-progress running on two bodies whose residual distance
    grew by 2 and 12 blocks while seq_exact fell 36.18 and 51.62 points.  A dominant flip
    is only material when no distance field regresses; seq/folded use the same 0.5-point
    threshold as a plain seq gain, while an extra residual block or section gap is exact.
    """
    return (
        float(after[2]) < float(before[2]) - MIN_PROGRESS_SEQ_DELTA
        or float(after[3]) < float(before[3]) - MIN_PROGRESS_SEQ_DELTA
        or float(after[4]) < float(before[4])
        or float(after[5]) < float(before[5])
    )


def _material_gain(before: tuple, after: tuple) -> bool:
    """Did a recorded gain actually move a body toward an install?

    `before`/`after` are the (admissible, objective) pairs pass_progress compares.  An
    admissibility/size/bag flip or a -1000000 -> real residual recovery is material only
    when no distance field regresses.  Otherwise the seq_exact lift must clear the
    threshold.  Folded-only and regressed-dominant gains stay in `gains` for diagnostics
    but do not suppress order rotation (defect #1851).
    """
    bo, ao = before[1], after[1]
    dominant_flip = (after[0] > before[0] or ao[0] > bo[0] or ao[1] > bo[1])
    sentinel_recovery = (float(bo[4]) <= -BLOCK_SENTINEL
                         and float(ao[4]) > float(bo[4]))
    if _objective_regressed(bo, ao):
        return False
    if dominant_flip or sentinel_recovery:
        return True
    if float(ao[2]) - float(bo[2]) >= MIN_PROGRESS_SEQ_DELTA:
        return True
    # Both fields move TOWARD the install (objective is -blocks), so the #1851 guard
    # above has already rejected any competing seq/folded/block/section regression.
    return (float(ao[3]) - float(bo[3]) >= MATERIAL_FOLDED_DELTA
            or float(ao[4]) - float(bo[4]) >= MATERIAL_BLOCK_DELTA)


def selection_exhaustion_from_log(log_text: str) -> dict | None:
    """Read candidate_factory's single structured zero-selection notice."""
    for line in reversed((log_text or "").splitlines()):
        line = line.strip()
        if not line.startswith("{"):
            continue
        try:
            row = json.loads(line)
        except ValueError:
            continue
        if isinstance(row, dict) and row.get("kind") == "selection_exhaustion":
            return row
    return None


def chronic_repeat_from_log(log_text: str) -> list[str]:
    """Read candidate_factory's standalone chronic-deferral row (defect #1921).

    `selection_exhaustion_from_log` only fires when a pass selects nothing.  The same
    deferral happens on productive passes, where an exhaustion notice would be wrong:
    auto167 pass 1 made seven material gains and still deferred main:fn_801BA460.
    Decode whole JSON objects like `child_summary_from_log` so a pretty-printed row
    cannot be missed, and keep the last occurrence of each unit.
    """
    text = log_text or ""
    decoder = json.JSONDecoder()
    out: list[str] = []
    for match in re.finditer(r"(?m)^\{", text):
        try:
            row, _ = decoder.raw_decode(text[match.start():])
        except ValueError:
            continue
        if not isinstance(row, dict) or row.get("kind") != "chronic_repeat_deferred":
            continue
        for unit in row.get("units") or ():
            if isinstance(unit, str) and unit and unit not in out:
                out.append(unit)
    return out


def child_summary_from_log(log_text: str) -> dict | None:
    """Read candidate_factory's final per-wave summary, which owns `skipped_claimed`.

    DEFECT #1910: candidate_factory prints that summary with `indent=1`, so the key sits
    on a line of its own.  The old line-at-a-time scan required `{` and `skipped_claimed`
    on the SAME line and silently returned no summary: auto166 reported selected=0 for
    two passes whose child logs both said selected=6.  Decode whole objects starting at
    each line's `{`; that accepts pretty and compact JSON and still ignores prose lines.
    """
    text = log_text or ""
    decoder = json.JSONDecoder()
    found: dict | None = None
    for match in re.finditer(r"(?m)^\{", text):
        try:
            row, _ = decoder.raw_decode(text[match.start():])
        except ValueError:
            continue
        if isinstance(row, dict) and "skipped_claimed" in row:
            found = row
    return found


def claim_starved_notice(row: dict) -> dict | None:
    """Synthesize the notice auto161 pass 1 failed to emit.

    It SELECTED 23 units, all 23 were `skipped_claimed`, and candidate rows numbered 0.
    The child therefore had no zero-selection branch to print a notice, while the parent
    could only see a dry pass and rotated the order.  A pass that produced no candidate
    row and whose child summary shows skipped claims is claim-starved by construction.
    """
    if row.get("selection_exhaustion") or int(row.get("units") or 0) != 0:
        return None
    skipped = int(row.get("skipped_claimed") or 0)
    if skipped <= 0:
        return None
    return {
        "kind": "selection_exhaustion",
        "reason": "live lane claims consumed the selected units",
        "close_frontier_reopened": 0,
        "close_frontier_dropped": {},
        "source_walls_deferred": 0,
        "installable_excluded": 0,
        "live_claims": int(row.get("live_claims") or _live_claim_count()),
        "fresh_set": 0,
        "informed": 0,
        "unchained": 0,
        "unchained_pool": 0,
        "cycle_gated": False,
        "selected": int(row.get("selected") or 0),
        "selected_units": [],
        "skipped_claimed": skipped,
        "effective_exhaustion": False,
        "claim_starved": True,
    }


def dry_stop_for_exhaustion(row: dict) -> dict | None:
    """An exhausted selection must stop, even when the pass has a tiny populated tail.

    auto157 burned three `--revive-on-dry` passes after the child had already proved that
    every remaining cell was closed (handoff/source wall/lane claim) or had no new
    experiment; #1849 handles that ZERO-unit case.  auto159 passes 2-4 selected only
    3/1/1 timestamp-informed re-sweeps with zero unchained stored bodies, so the notice
    was absent and the supervisor rotated close/worst/best again.  The child now marks
    that case `effective_exhaustion`, and the supervisor stops before a revive only on a
    dry pass (pass_progress is checked by the caller first).
    auto161 instead had 900 live claims over a 929-unit pool: that is claim starvation,
    not information exhaustion. Under --while-progress the stop row is still emitted so the
    operator can repair the gate before restarting (defect #1885).
    """
    notice = row.get("selection_exhaustion")
    if not notice:
        return None
    if notice.get("claim_starved"):
        return None
    units = int(row.get("units") or 0)
    if units == 0 or (units > 0 and notice.get("effective_exhaustion")):
        return notice
    return None


def run_sweep_continues(row: dict, a) -> bool:
    """A dry pass in the middle of a run-fresh sweep is not a dry RUN.

    auto255 (2026-12-04) was the first campaign after the run-fresh `--order shuffled` fix.
    Pass 1 drew 50 units the run had never measured, spent 796 real compiles on them, and
    improved nothing - so `--while-progress` stopped after one pass.  That verdict is
    correct for those 50 units and wrong for the campaign: 694 more open units had not been
    swept yet, and the next 50 are a different sample.  A run-fresh sweep only proves
    exhaustion when a pass selects FEWER units than `--limit`, i.e. there are no unworked
    units left to draw.  Until then, a dry pass means "advance the sweep".

    Claim-skipped slots are excluded: they wrote no work, so the claim retry path owns
    them and the sweep must not loop over a set of leases that never move.
    """
    if getattr(a, "order", None) not in ("shuffled", "fresh"):
        return False
    limit = int(getattr(a, "limit", 0) or 0)
    if limit <= 0:
        return False
    pool = row.get("run_fresh_pool")
    if pool is None:
        return False          # a child that predates the run-fresh report
    selected = int(row.get("selected") or 0)
    skipped = int(row.get("skipped_claimed") or 0)
    return selected >= limit and skipped < selected


def claim_starved_retry(a, notice: dict | None):
    """A dry pass caused by lane claims must retry over the claimed units.

    DEFECT #1959 (auto186_095325 pass 4): a `--while-progress --no-lane-scope` pass
    selected 0/780 fresh units because 800 lane claims dominated the fresh set.  Those
    claims are LIVE (their holders beat them), so reaping is not a repair, and
    `dry_stop_for_exhaustion` deliberately ignores claim starvation.  The factory can
    still work every unit: `candidate_factory` excludes `_claimed` only when
    `--include-claimed` is absent, and the lanes themselves run with that flag.  Before
    the generic no-progress gate stops the supervisor, re-run the next pass with the flag
    set.  `--no-lane-scope` does NOT set it (it only skips the small lane-scoped pass), so
    without this the factory stops while other lanes own the whole open pool.

    A notice that is not claim-starved, or an args object that already has the flag,
    returns None: a genuinely dry include-claimed pass then stops instead of looping.
    """
    if not isinstance(notice, dict) or not notice.get("claim_starved"):
        return None
    if getattr(a, "include_claimed", False):
        return None
    retry = copy.copy(a)
    retry.include_claimed = True
    return retry


def invalidate_stale_body_paths(con: sqlite3.Connection, units: list[str]) -> list[str]:
    """Drop candidate rows whose mutable scratch path no longer matches its sha1.

    A candidate row records the source digest at measurement time but stores a path under
    `scratch/` that later waves overwrite.  auto157_081145 compared against a size-equal
    main:auto_03_80067984_text row whose path had been rewritten: the recorded sha was
    a3192537a5b8, the file now hashes 04437ac54c29, and recompiling it failed.  The stale
    tuple made the real seq-body result look like an objective regression.  Only rows
    belonging to THIS wave are inspected, so the cost is bounded by the wave size.
    """
    if not units:
        return []
    try:
        cols = {r[1] for r in con.execute("PRAGMA table_info(candidate)")}
        if "stale" not in cols:
            return []
        rows = con.execute(
            "SELECT rowid, path, sha1 FROM candidate "
            "WHERE unit IN (%s) AND path IS NOT NULL AND sha1<>'' "
            "AND COALESCE(stale,0)=0" % ",".join("?" * len(units)), units).fetchall()
    except (sqlite3.Error, TypeError):
        return []
    changed: list[str] = []
    for rowid, path, sha in rows:
        p = Path(str(path))
        if not p.is_absolute():
            p = ROOT / p
        try:
            digest = hashlib.sha1(p.read_bytes()).hexdigest()
        except OSError:
            # A pruned path is not proof that the recorded tuple is wrong; only a REWRITTEN
            # file with a different digest is.  Missing paths are left for the retention
            # policy to handle so an old wave is not mass-invalidated on every pass.
            continue
        if digest != str(sha):
            try:
                con.execute("UPDATE candidate SET stale=1 WHERE rowid=?", (rowid,))
                changed.append(str(path))
            except sqlite3.Error:
                continue
    if changed:
        try:
            con.commit()
        except sqlite3.Error:
            pass
    return changed


def _wave_authored_trial(con: sqlite3.Connection, wave: str, unit: str) -> bool:
    """Strict provenance for a NON-material authored gain: a real improved trial exists.

    DEFECT #2268 (auto253_085630): the piece seeder published two new bodies
    (main:fn_801A7764 58.14->58.28, mb01a:fn_14_1F38 61.88->62.08) but both moved less than
    the material thresholds, so `material_gains=0` stopped the supervisor before the new
    bases could be spent again.  A wave-authored body is a new lever even when the step is
    small; unlike `_wave_authored_gain`, the legacy no-ledger fallback must NOT apply here,
    or an old fixture/imported wave with no `candidate_try` rows would count as authored.
    """
    try:
        row = con.execute(
            "SELECT 1 FROM candidate_try WHERE (wave=? OR wave LIKE ?||'-%') AND unit=? "
            "AND COALESCE(improved,0)=1 AND COALESCE(stage,'')<>'prior' "
            "AND COALESCE(strategy,'')<>'prior-best' LIMIT 1",
            (wave, wave, unit)).fetchone()
    except sqlite3.OperationalError:
        return False
    return row is not None


def _wave_authored_gain(con: sqlite3.Connection, wave: str, unit: str) -> bool:
    """Did THIS wave author the improvement, or only re-measure a stored body?

    MEASURED 2026-11-25 (defect #1898, auto163 passes 1 and 2): the only `improved=1`
    trials were `stage=prior`, `strategy=prior-best` re-adoptions of bodies already held
    in auto162/auto156 -- main:auto_fn_80059348_text 77.54/283 (auto162_125939,
    ts=1795629961), main:auto_03_80067984_text 25.68/61.2 and
    main:auto_fn_80046ABC_text 57.68/57.68.  All had installable=0 and zero improved
    non-prior trials, yet `--while-progress` kept running on them.  A prior-best row
    reports `improved=1` by construction: it is the wave's first measurement, not new
    work.  Waves with no provenance rows at all fall back to the legacy counting so an
    adopted/adopted-child wave is not silently declared dry.
    """
    try:
        # The gain may be authored by a seeder sub-wave (#2145), so provenance must follow
        # the same parent+sub-wave scope as the candidate rows above.
        rows = con.execute(
            "SELECT stage, strategy, improved FROM candidate_try "
            "WHERE (wave=? OR wave LIKE ?||'-%') AND unit=?",
            (wave, wave, unit)).fetchall()
    except sqlite3.OperationalError:
        return True
    if not rows:
        return True
    return any(int(imp or 0) and str(stage) != "prior" and str(strategy) != "prior-best"
               for stage, strategy, imp in rows)


def pass_progress(wave: str, started: float) -> dict:
    """Did this pass improve or close units?  The `--while-progress` gate.

    Operator requirement (auto187_175150, 2026-11-28): 50 shuffled units per pass, and a dry
    pass breaks so the operator can repair what prevented an improvement or close.  A pass
    is dry unless it produced a wave-authored objective gain, a new installable handoff, or a
    body for a unit with no prior body.  `lever_spend` stays in the report as diagnostics.

    A lever spend is a `candidate_try` row with a real verdict - `post` corpus chains, `lift`
    m2c passes, `recipe` compiles, `shape`/`spell` edits, `close` reverifies.  A prior-best
    re-measurement, a `memo:` skip and a `skipped-*` strategy are NOT lever spends: they are
    ledger replays that cost seconds and generate no new knowledge (defect #1898).  Rows are
    still compared with the BEST admissible objective the unit held before the wave started
    (not merely the newest row, which can have regressed) so a genuine gain cannot be hidden
    by an earlier better body; a close counts only when the unit had no earlier installable.
    """
    sys.path.insert(0, str(ROOT / "tools"))
    import cand_search as CS  # noqa: PLC0415 - the loop must not import this at startup
    con = _con()
    try:
        colset = {r[1] for r in con.execute("PRAGMA table_info(candidate)")}
        # NOTE #2269: `sha1` is the body identity.  It is optional only so the legacy
        # fixtures that predate it still exercise the gate; a DB without it cannot tell a
        # new body from a stored one, so it keeps the pre-#2269 behaviour.
        has_sha = "sha1" in colset
        cols = ("unit, seq_exact, folded_exact, installable, built, size_equal, "
                "multiset_equal, residual_blocks, asm_block"
                + (", sha1" if has_sha else ""))
        # DEFECT #2145: a starved tail's publishable gain is authored in a seeder sub-wave
        # (`<wave>-stored` / `<wave>-piece`) and then re-run under the parent wave. Counting
        # only the parent row made the gain look like a self re-measurement and stopped the
        # supervisor on a dry pass. Include the sub-waves, collapsing to the best row per
        # unit, so the pass is credited for the body it actually authored.
        rows = [dict(r) for r in con.execute(
            f"SELECT {cols} FROM candidate WHERE wave=? OR wave LIKE ?||'-%'", (wave, wave))]
        best_rows: dict[str, tuple[tuple, dict]] = {}
        for r in rows:
            key = (1 if CS._admissible(r) else 0, CS.objective(r))
            if r["unit"] not in best_rows or key > best_rows[r["unit"]][0]:
                best_rows[r["unit"]] = (key, r)
        rows = [v[1] for v in best_rows.values()]
        units = sorted(best_rows)
        invalidate_stale_body_paths(con, units)
        prior_best: dict[str, tuple] = {}
        prior_installable: set[str] = set()
        prior_shas: dict[str, set[str]] = {}
        if units:
            marks = ",".join("?" * len(units))
            # The run is compared by NAME, not just ts<started: a resumed wave's rows were
            # written by the orphaned child BEFORE the adopting supervisor stamped
            # `started`, so a ts-only filter lets the wave compare against its own closes
            # (measured on auto147_101020, 2026-11-24).
            #
            # DEFECT #2269 (auto254, 2026-12-04): a stale row is a body whose scratch FILE
            # was overwritten, not a body that was never measured.  Excluding it from the
            # baseline made the unit's true best body invisible: the pass re-derived that
            # same body, compared against the next-best row, and reported a gain.  All 229
            # passes of auto254 reported progress this way while 11,401 measurements
            # produced 101 distinct bodies -- 99 of them already in the ledger before the
            # run.  The recorded tuple is still the measurement; staleness belongs to the
            # lever (re-derive the body), not to the truth of what was measured.
            for p in con.execute(
                    f"SELECT {cols} FROM candidate WHERE unit IN ({marks}) "
                    f"AND ts<? AND wave<>? AND wave NOT LIKE ?||'-%'",
                    [*units, started, wave, wave]):
                d = dict(p)
                sha = str(d.get("sha1") or "") if has_sha else ""
                if sha:
                    prior_shas.setdefault(d["unit"], set()).add(sha)
                key = (1 if CS._admissible(d) else 0, CS.objective(d))
                if d["unit"] not in prior_best or key > prior_best[d["unit"]]:
                    prior_best[d["unit"]] = key
                if d["installable"]:
                    prior_installable.add(d["unit"])
        gains, losses, new, same, new_installable = [], [], [], 0, []
        material_gains = 0
        remeasurements = 0
        authored_gains = 0
        for r in rows:
            admissible, obj = (1 if CS._admissible(r) else 0), CS.objective(r)
            key = (admissible, tuple(obj))
            pb = prior_best.get(r["unit"])
            sha = str(r.get("sha1") or "") if has_sha else ""
            # A body the ledger already holds is not new information, even when this pass
            # measured it at a slightly better tuple (residual counts are re-derived per
            # measurement).  Only a body the unit never had is a lever the next pass can
            # spend differently.
            fresh = (not has_sha) or (bool(sha) and sha not in prior_shas.get(r["unit"], ()))
            if pb is None:
                new.append(r["unit"])
            elif key > pb:
                gains.append([r["unit"], list(pb[1]), list(obj)])
                if _material_gain(pb, key):
                    if fresh and _wave_authored_gain(con, wave, r["unit"]):
                        material_gains += 1
                    else:
                        remeasurements += 1
                elif fresh and _wave_authored_trial(con, wave, r["unit"]):
                    # #2268: a small step on a NEW body is still authorship, so the next
                    # pass can spend the base.  #2269: a stored body re-measured is not,
                    # which is what fed every auto254 pass an authored gain.
                    authored_gains += 1
            elif key < pb:
                losses.append([r["unit"], list(pb[1]), list(obj)])
            else:
                same += 1
            if r["installable"] and r["unit"] not in prior_installable:
                new_installable.append(r["unit"])
        # Lever spend is diagnostic only (operator requirement 2026-11-28): a pass that
        # spent levers without improving or closing a unit is dry and must break.  Count
        # only REAL trials - not prior-best replays, memo skips or skipped strategies - so
        # the diagnostic cannot be inflated by ledger replays.
        # Fixtures that predate the `verdict` column have no lever signal.
        lever_spend = 0
        if "verdict" in {c[1] for c in con.execute("PRAGMA table_info(candidate_try)")}:
            # DEFECT #1954: the dry-pass seeders price cells under `<wave>-stored` and
            # `<wave>-piece` (candidate_factory.stored_cell_lever_seed / piece_lever_seed).
            # An exact wave=? filter reported lever_spend=0 for auto185_072950 although
            # ten real compiles had been spent, so --while-progress stopped on a pass that
            # had worked ten units.  Include only this wave's direct sub-waves - the
            # literal hyphen after the full wave name cannot match a longer sibling wave.
            lever_spend = con.execute(
                "SELECT count(*) FROM candidate_try WHERE (wave=? OR wave LIKE ?||'-%') "
                "AND coalesce(strategy,'') <> 'prior-best' "
                "AND coalesce(strategy,'') NOT LIKE 'skipped-%' "
                "AND coalesce(verdict,'') <> '' "
                "AND coalesce(verdict,'') NOT LIKE 'memo:%' "
                "AND coalesce(verdict,'') NOT LIKE 'skipped%' "
                "AND coalesce(verdict,'') NOT LIKE 'not an installed MWCC%'",
                (wave, wave)).fetchone()[0]
    finally:
        con.close()
    return {
        "wave": wave,
        "gains": sorted(gains), "losses": sorted(losses),
        "new": sorted(new), "same": same,
        "new_installable": sorted(new_installable),
        "material_gains": material_gains,
        "remeasurements": remeasurements,
        "authored_gains": authored_gains,
        "micro_gains": len(gains) - material_gains - remeasurements - authored_gains,
        "lever_spend": lever_spend,
        "progress": bool(material_gains or authored_gains or new_installable or new),
    }


def _prune_stale_source_walls(con: sqlite3.Connection) -> list[str]:
    """Drop handoff rows whose unit has already closed (defect #1816).

    A wall recorded in wave N can be closed in wave N+k: a different stored body/recipe
    supplied the right opcode bag.  INSERT OR REPLACE alone never removes the old row, so a
    lane reading the handoff could be sent to already-solved work (measured:
    main:auto_fn_8002731C_text, bag-source at 91.3 in auto152_190656, installable at 100.0
    in auto152_191415).  Both an installable candidate and a matched unit mean "closed".
    """
    stale = [r[0] for r in con.execute(
        "SELECT DISTINCT h.unit FROM source_wall_handoff h "
        "WHERE EXISTS (SELECT 1 FROM candidate c "
        "WHERE c.unit=h.unit AND COALESCE(c.installable,0)=1)")]
    try:
        stale += [r[0] for r in con.execute(
            "SELECT h.unit FROM source_wall_handoff h "
            "WHERE EXISTS (SELECT 1 FROM unit u "
            "WHERE u.status='matched' AND u.module||':'||u.name=h.unit)")]
    except sqlite3.OperationalError:
        pass  # a minimal schema (unit tests) has no unit table / status column
    stale = sorted(set(stale))
    if stale:
        con.executemany("DELETE FROM source_wall_handoff WHERE unit=?",
                        [(u,) for u in stale])
    return stale


def record_source_walls(wave: str,
                        chronic: list[str] | None = None) -> dict:
    """Publish a wave's terminal SOURCE walls as claimable lane work (defect #1808).

    Uses cand_search's own predicates so the record cannot drift from the lever the factory
    just reported.  A bag wall needs an opcode census and a source edit; an extra-section wall
    at 100/100 needs a section edit; neither is reachable by another fixer sweep.  The record is
    one current row per (unit, wall_class), so re-running a wave never duplicates work.  Closed
    units are pruned on every pass (defect #1816), including productive passes with no walls.

    DEFECT #1921: `chronic` carries candidate_factory's `chronic_repeat_deferred` list -
    units whose last three chained waves reproduced the identical best tuple.  cand_search's
    wall predicates do not tag those bodies, but an opcode multiset that cannot move under
    another post chain needs the same lane source edit, so publish one row for each unit
    that does not already have a wall.  A later lane finding still reopens it through
    `gated_source_walls()`.
    """
    sys.path.insert(0, str(ROOT / "tools"))
    import cand_search as CS  # noqa: PLC0415 - keep the predicate single-sourced
    import candidate_factory as CF  # noqa: PLC0415 - share the stagnation gate

    con = _con()
    try:
        rows = [dict(r) for r in con.execute(
            "SELECT * FROM candidate WHERE wave=? AND built=1 "
            "AND COALESCE(asm_block,0)=0 AND COALESCE(installable,0)=0", (wave,))]
        # #2218: a near-close size/bag-equal cell that reproduced the same
        # tuple for three waves is source-level lane work, not another sweep.
        try:
            extra_chronic = sorted(CF.stagnant_close_units(con))
        except Exception:  # noqa: BLE001 - publication must never stop a pass
            extra_chronic = []
        # A wall's ts is its DECLARATION time, not the candidate row's ts.  Evidence
        # written inside the same pass (body measures, findings) is what produced the wall;
        # treating it as "newer" reopens every wall just published.  Measured auto153:
        # re-recording the final wave left 11/30 walls looking informed, including both
        # section walls and main:__init_data, so the gate could not defer the exact units
        # that burned the close budget.  New evidence arriving AFTER this record still
        # reopens a wall (auto152's main:auto_fn_8002731C_text), as intended.
        evidence: dict[str, float] = {}
        bag_history: dict[str, tuple[int, int]] = {}
        for sql in (
            "SELECT module||':'||unit, MAX(ts) FROM finding_unit "
            "WHERE ts IS NOT NULL GROUP BY 1",
            "SELECT unit, MAX(ts) FROM body_measure WHERE ts IS NOT NULL GROUP BY 1",
            "SELECT unit, MAX(ts) FROM wall_atlas_unit WHERE ts IS NOT NULL GROUP BY 1",
        ):
            try:
                for unit, ts in con.execute(sql):
                    evidence[unit] = max(evidence.get(unit, 0.0), float(ts or 0.0))
            except sqlite3.Error:
                pass  # a minimal unit-test schema does not carry every ledger table
        # DEFECT #1839: a bag that has NEVER matched retail's opcode multiset over a long
        # history is source-determined even below the 90% seq proxy.  auto155_035048 had 39
        # such cells (16.51..87.84, 53..212 rows, zero equal bags and zero installs) and the
        # seq-only predicate recorded ZERO walls.  Annotate the rows with their unit history
        # so bag_source_wall() can use the invariant itself, not its seq approximation.
        units = sorted({r["unit"] for r in rows})
        for i in range(0, len(units), 400):
            chunk = units[i:i + 400]
            try:
                for unit, n, ever in con.execute(
                    "SELECT unit, COUNT(*), MAX(CASE WHEN COALESCE(multiset_equal,0)=1 "
                    "THEN 1 ELSE 0 END) FROM candidate WHERE unit IN (%s) "
                    "GROUP BY unit" % ",".join("?" * len(chunk)), chunk):
                    bag_history[unit] = (int(n or 0), int(ever or 0))
            except sqlite3.Error:
                pass  # a minimal unit-test schema may lack multiset_equal
    finally:
        con.close()

    walls = []
    for row in rows:
        ni = row.get("not_installable")
        if isinstance(ni, str):
            try:
                ni = json.loads(ni)
            except ValueError:
                ni = [ni]
        row["not_installable"] = ni or []
        row["bag_attempts"], row["bag_ever_equal"] = bag_history.get(
            row["unit"], (0, 0))
        wall_class = None
        if CS.bag_source_wall(row):
            wall_class = "bag-source"
            lever = CS.bag_source_wall_lever(row)
        elif CS.terminal_section_wall(row):
            wall_class = "section-source"
            lever = str(row.get("next_lever") or "")
        elif CS.source_only_packaging_block(row):
            # DEFECT #1825: unit_sections tags a SOURCE reason only when .text is not
            # byte-exact.  main:__init_data's '.init: candidate 168 B, retail 192 B
            # [SOURCE: needs a source change whatever .text does]' is terminal but untagged
            # by terminal_section_wall(), so it was consuming close trials with no handoff.
            wall_class = "source-section"
            lever = str(row.get("next_lever") or "")
        elif CS.no_compiling_body_wall(row):
            # DEFECT #2201 (auto203_202651): wall-atlas no-compiling-body (no
            # candidate reproduces retail .text length) on size-unequal bodies.
            # Record as terminal handoff so gated_source_walls() defers it until
            # new evidence reopens the wall.
            wall_class = "no-compiling-body"
            lever = CS.no_compiling_body_wall_lever(row)
        if wall_class is None:
            continue
        wall_ts = max(float(row["ts"] or 0.0), evidence.get(row["unit"], 0.0))
        walls.append((row["unit"], wall_class, wave, wall_ts, row["seq_exact"],
                      row["residual_blocks"], row.get("sha1"), row.get("compiler"),
                      row.get("flags"), lever))

    con = _con()
    walls = list(walls)
    chronic_rows: list[tuple] = []
    pruned: list[str] = []
    try:
        # DEFECT #1921: one-shot handoff for units whose unchained-body lever was
        # spent to a fixpoint.  Never replace a wall already published by a real
        # predicate: that one names the more specific source edit.  ts is the
        # declaration time, so evidence already in the ledger cannot reopen it;
        # a NEW lane finding can, through gated_source_walls().
        try:
            already = {r[0] for r in con.execute(
                "SELECT unit FROM source_wall_handoff")}
            for unit in sorted((set(chronic or ()) | set(extra_chronic)) - already):
                try:
                    c = con.execute(
                        "SELECT seq_exact, sha1 FROM candidate WHERE unit=? "
                        "ORDER BY ts DESC LIMIT 1", (unit,)).fetchone()
                except sqlite3.Error:
                    c = None
                chronic_rows.append((
                    unit, "repeat-unchained", wave, time.time(),
                    float(c[0] or 0.0) if c else 0.0, 0,
                    str(c[1] or "") if c else "", "", "",
                    "unchained-body lever spent to a fixpoint at the same best "
                    "tuple; needs a source rewrite"))
        except sqlite3.Error:
            chronic_rows = []  # a minimal unit-test schema has no handoff table

        def _write() -> list[str]:
            # Rebuilt from `walls`/`chronic_rows` on every attempt: `write_with_retry`
            # restarts the transaction after a lock, so no cursor may be reused.
            if walls:
                con.executemany(
                    "INSERT OR REPLACE INTO source_wall_handoff("
                    "unit, wall_class, wave, ts, seq_exact, residual_blocks, "
                    "built_sha1, compiler, flags, lever) VALUES (?,?,?,?,?,?,?,?,?,?)",
                    walls)
            if chronic_rows:
                con.executemany(
                    "INSERT OR REPLACE INTO source_wall_handoff("
                    "unit, wall_class, wave, ts, seq_exact, residual_blocks, "
                    "built_sha1, compiler, flags, lever) VALUES (?,?,?,?,?,?,?,?,?,?)",
                    chronic_rows)
            gone = _prune_stale_source_walls(con)
            con.commit()
            return gone

        # DEFECT #2269 (auto254, 2026-12-04): the pass result was already written when this
        # publication hit `database is locked` and killed the supervisor after 229 passes.
        # A wall row is a side table; it must be retried, and if the lock outlasts the
        # budget the pass must continue rather than take the campaign down with it.
        try:
            from db_retry import write_with_retry  # noqa: PLC0415 - tools/ is on sys.path
            pruned = write_with_retry(con, _write)
        except sqlite3.OperationalError as exc:
            print(json.dumps({"source_walls_error": f"{type(exc).__name__}: {exc}"}),
                  flush=True)
            walls, chronic_rows = [], []
            pruned = []
    finally:
        con.close()
    return {"wave": wave, "recorded": len(walls),
            "chronic_deferred": len(chronic_rows), "pruned": pruned,
            "walls": [(w[0], w[1]) for w in walls]
             + [(w[0], w[1]) for w in chronic_rows]}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--prefix", default="auto")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--workers", type=int, default=6)
    ap.add_argument("--budget-seconds", type=float, default=60.0)
    ap.add_argument("--rounds", type=str, default="1")
    # Per-unit search knobs, forwarded to candidate_factory. The supervisor used to hard-code
    # the child's defaults, so a pass could not be told to work a unit harder (shape/spell
    # budget, rounds) or to sweep one class/status.
    ap.add_argument("--shape-budget", type=int, default=48)
    ap.add_argument("--spell-budget", type=int, default=24)
    ap.add_argument("--jobs", type=int, default=None,
                    help="compile threads inside one unit search; omit to let "
                         "candidate_factory derive it from --workers so the two "
                         "together fill the machine exactly once")
    ap.add_argument("--class", dest="class_",
                    choices=["ordinary-c", "asm-only", "psq", "needs-tu", "unknown"])
    ap.add_argument("--status-filter", dest="status_filter",
                    choices=["all", "asm", "needs-tu"], default=None,
                    help="restrict the pass to one unit status (the bare --status prints state)")
    ap.add_argument("--shallow", action="store_true")
    ap.add_argument("--no-window", action="store_true", dest="no_window",
                    help="every pass sweeps the WHOLE unmatched corpus: forward --force to "
                         "candidate_factory so the six-hour freshness window is not applied")
    ap.add_argument("--no-reopen", action="store_true",
                    help="keep the freshness window even when new knowledge landed")
    ap.add_argument("--include-claimed", action="store_true",
                    help="allow the factory onto units a lane holds (default: never)")
    ap.add_argument("--window", type=int, metavar="N",
                    help="lock the sweep onto the N best/worst open units; every pass "
                         "works only that batch")
    ap.add_argument("--window-order", choices=["best", "worst"], default="worst")
    ap.add_argument("--window-clear", action="store_true",
                    help="release the locked window and return to the whole frontier")
    ap.add_argument("--order", default="size-asc",
                    choices=["size-asc", "size-desc", "value", "sample", "shuffled",
                             "fresh", "model", "p", "close", "best", "worst"],
                    help="forwarded to the factory; `p` ranks by P(install); `close` ranks "
                         "by live close-cell count with P(install) tiebreak; `shuffled` "
                         "takes a fresh wave-seeded permutation each pass; `fresh` spends "
                         "the same run-fresh pool in install-predicate order")
    ap.add_argument("--no-lane-scope", action="store_true", dest="no_lane_scope",
                    help="skip the small lane-scoped pass that runs before every global pass, "
                         "so each pass is exactly the requested --limit sweep")
    ap.add_argument("--interval", type=float, default=60.0)
    # The factory NEVER lands.  It searches and writes installable_handoff; landing is the
    # orchestrator's call (tools/land_handoff.py), never the factory's.
    ap.add_argument("--land", action="store_true", default=False,
                    help="REMOVED: the factory never lands; use land_handoff explicitly")
    ap.add_argument("--no-land", dest="land", action="store_false")
    ap.add_argument("--once", action="store_true")
    ap.add_argument("--status", action="store_true")
    ap.add_argument("--max-passes", type=int, default=0)
    ap.add_argument("--db-wait", type=float, default=120.0,
                    help="seconds to wait for a writable database before a pass")
    ap.add_argument("--audit", action="store_true",
                    help="report coverage, heartbeat, and whether the running pass is stale")
    ap.add_argument("--forever", action="store_true",
                    help="ignore the matched-bytes stopping condition")
    ap.add_argument("--while-progress", action="store_true",
                    help="run pass after pass while each pass improves an objective tuple or "
                         "closes a new unit; on the FIRST pass that does neither, print a "
                         "'nothing improved or closed' report and exit")
    ap.add_argument("--revive-on-dry", action="store_true",
                    help="IGNORED under --while-progress, kept only for command compatibility; "
                         "the first dry pass stops so the operator can diagnose, repair, and "
                         "restart instead of spending more budget inside the same campaign")
    ap.add_argument("--max-dry-revives", type=int, default=3,
                    help="IGNORED under --while-progress; retained only so existing command "
                         "lines keep parsing")
    ap.add_argument("--prune-hours", type=float, default=6.0,
                    help="how often the supervisor bounds the raw-evidence tables")
    ap.add_argument("--keep-days", type=float, default=0.5,
                    help="age window passed to db_prune when it runs (permute tables)")
    ap.add_argument("--max-rows", type=int, default=8000000,
                    help="hard row cap passed to db_prune for permute_word (0 = age-only)")
    ap.add_argument("--keep-src-days", type=float, default=30.0,
                    help="source-body retention passed to db_prune; close-frontier bodies "
                         "are protected regardless of this window (defect #1555)")
    ap.add_argument("--prune-wall-seconds", type=float, default=900.0,
                    help="wall-clock budget passed to db_prune.  It is a background child "
                         "now, so it does not delay the next pass (defect #1549); 120 s was "
                         "small enough that a 60 GB database never finished the keep-set "
                         "scan and never deleted a row (defect #2260)")
    ap.add_argument("--adopt-wait", type=float, default=1800.0,
                    help="seconds to wait for an orphaned candidate_factory on the same "
                         "wave before starting a second one (never kills it)")
    ap.add_argument("--corpus-feed", dest="corpus_feed", action="store_true", default=True,                    help="on a dry `--while-progress` pass, index more matched bodies into "
                         "the piece-donor corpus (`body_piece`) and retry while it grows "
                         "(defect #2263).  The feed runs with the pass finished, so it does "
                         "not compete with a sweep; `--no-corpus-feed` restores the old "
                         "stop-at-once behaviour")
    ap.add_argument("--no-corpus-feed", dest="corpus_feed", action="store_false")
    ap.add_argument("--corpus-feed-units", type=int, default=512,
                    help="matched bodies to index per dry pass (0 = every remaining one; "
                         "the child is still bounded by --corpus-feed-seconds)")
    ap.add_argument("--corpus-feed-seconds", type=float, default=900.0,
                    help="wall budget for one corpus feed; committed units persist, so a "
                         "timeout resumes next dry pass instead of wasting the work")
    ap.add_argument("--corpus-feed-workers", type=int, default=8)
    # The lanes' own lever, inside the factory: declaration/statement order edits measured
    # with a NO-OP post.  A dry pass spends this before it declares exhaustion, because a
    # size-equal body whose residual is register colouring is not out of information.
    ap.add_argument("--close", dest="close", action="store_true", default=True,
                    help="after each pass, spend --close-seconds on CLOSING each of "
                         "--close-units shuffled units instead of only improving them")
    ap.add_argument("--no-close", dest="close", action="store_false")
    ap.add_argument("--close-band", type=int, default=25,
                    help="draw close targets from units within N differing words of retail "
                         "(the band every close has come from); 0 = the whole open corpus")
    ap.add_argument("--close-units", type=int, default=4)
    ap.add_argument("--close-sweep-units", type=int, default=12,
                    help="on a dry pass, how many band units the close stage may still walk "
                         "before the campaign is called exhausted")
    ap.add_argument("--close-parallel", type=int, default=2,
                    help="how many units a close pass works at once (each still has its own "
                         "budget); the trials inside a unit are already parallel")
    ap.add_argument("--close-seconds", type=float, default=60.0)
    ap.add_argument("--proof", dest="proof", action="store_true", default=True,
                    help="image-prove a bare-exact body before it is queued as installable; "
                         "a failed proof demotes it and the unit stays open")
    ap.add_argument("--no-proof", dest="proof", action="store_false")
    ap.add_argument("--proof-units", type=int, default=4,
                    help="how many pending bodies one pass may image-prove (each rebuilds "
                         "the shared tree; the build lock serialises them)")
    ap.add_argument("--shape", dest="shape", action="store_true", default=True,
                    help="on a dry pass, run the source-shape search (declaration order, "
                         "statement order) with post='true' acceptance")
    ap.add_argument("--no-shape", dest="shape", action="store_false")
    ap.add_argument("--shape-units", type=int, default=8,
                    help="how many colouring-zone units one dry pass may search")
    ap.add_argument("--shape-tries", type=int, default=12,
                    help="declaration/statement permutations per unit")
    a = ap.parse_args(argv)
    if a.land:
        print(json.dumps({"error": "landing removed from the factory; call land_manifest "
                                   "explicitly (the factory only searches and hands off)"}))
        return 2
    # A locked window is set/cleared through the SAME CLI the operator would use, so the
    # behaviour cannot drift between the supervisor and a direct call.
    if a.window or a.window_clear:
        cmd = [PY, str(ROOT / "tools" / "candidate_factory.py")]
        cmd += (["--window", str(a.window), "--window-order", a.window_order]
                if a.window else ["--window-clear"])
        if getattr(a, "module", None):
            cmd += ["--module", a.module]
        subprocess.run(cmd, cwd=str(ROOT))

    if a.audit:
        state = {}
        try:
            state = json.loads(STATE.read_text())
        except (OSError, ValueError):
            state = {}
        last = state.get("last") or {}
        current = state.get("current") or {}
        fresh = code_freshness((current or last).get("started"))
        cov = coverage()
        hb = state.get("heartbeat_ts")
        out = {"coverage": cov, "code_freshness": fresh,
               "heartbeat_age_s": round(time.time() - hb, 1) if hb else None,
               "last_pass": {k: last.get(k) for k in ("pass", "wave", "units",
                                                       "installable", "improved",
                                                       "started", "seconds")},
               "watermark": watermark()}
        print(json.dumps(out, indent=1))
        return 0 if not fresh["stale"] else 1

    if a.status:
        wm = watermark()
        last = beat_row = None
        try:
            last = json.loads(STATE.read_text()).get("last")
        except (OSError, ValueError):
            pass
        try:
            con = _con()
            try:
                r = con.execute("SELECT ts, phase, pass, wave, pid, note FROM factory_heartbeat "
                                "ORDER BY ts DESC LIMIT 1").fetchone()
                if r:
                    beat_row = {"age_s": round(time.time() - r["ts"], 1),
                                "phase": r["phase"], "pass": r["pass"], "wave": r["wave"],
                                "pid": r["pid"], "note": r["note"]}
                pending = con.execute("SELECT unit FROM factory_reported").fetchall()
            finally:
                con.close()
        except sqlite3.Error:
            pending = []
        ms, state = db_probe()
        print(json.dumps({"watermark": wm, "last_pass": last, "heartbeat": beat_row,
                          "db_probe_ms": round(ms, 1), "db_probe": state,
                          "installable_reported": [p["unit"] for p in pending][:20]},
                         indent=1))
        return 0

    import signal  # noqa: PLC0415
    for _sig in (signal.SIGTERM, signal.SIGINT):
        try:
            signal.signal(_sig, _on_term)
        except (ValueError, OSError):
            pass
    if not _lock():
        print(json.dumps({"error": "another factory supervisor holds the lock",
                          "lock": str(LOCK)}, indent=1))
        return 1
    try:
        index = 0
        while True:
            cov = coverage()
            if not (a.forever or a.while_progress) and cov["complete"]:
                print(json.dumps({"stop": "every byte of code is matched", **cov}, indent=1),
                      flush=True)
                return 0
            index += 1
            beat("starting", index, "", "pass starting")
            # Refresh the P(install) ordering snapshot before the pass reads it, so
            # `--order p` means the measured-best order rather than the body fallback.
            _snapshot_refresh_if_stale(index)
            # Bound the raw per-trial tables on a timer (see _prune_start): a prune now
            # runs alongside the pass it used to delay, never instead of it.
            _prune_start(a, index)
            if lane_scope_enabled(a):
                try:
                    lane_scope_pass(a, index)
                except Exception as exc:  # noqa: BLE001 - a scoped pass must never stop the loop
                    print(json.dumps({"lane_scope_error": f"{type(exc).__name__}: {exc}"}),
                          flush=True)
            row = one_pass(a, index)
            print(json.dumps(row, indent=1), flush=True)
            if a.once or (a.max_passes and index >= a.max_passes):
                return 0
            if a.while_progress:
                prog = pass_progress(row["wave"], row["started"])
                print(json.dumps({"pass_progress": prog}, indent=1), flush=True)
                notice = row.get("selection_exhaustion") or {}
                chronic = list(row.get("chronic_repeat_deferred") or ())
                for unit in notice.get("chronic_repeat_deferred") or ():
                    if unit not in chronic:
                        chronic.append(unit)
                walls = record_source_walls(row["wave"], chronic=chronic)
                print(json.dumps({"source_walls": walls}, indent=1), flush=True)
                try:
                    st = json.loads(STATE.read_text())
                except (OSError, ValueError):
                    st = {}
                st["last_progress"] = prog
                try:
                    STATE.write_text(json.dumps(st, indent=1) + "\n")
                except OSError:
                    pass
                # DEFECT #1885: --while-progress is authoritative.  The first pass that
                # improves/closes nothing returns control to the operator; repairing the gate
                # inside the same campaign hid the point at which diagnosis was required.
                # One stop row carries every gate signal so the next repair does not need log
                # archaeology.  Lever spend is diagnostic only (2026-11-28 requirement).
                # A PASS THAT WORKED NO UNIT CRASHED, IT DID NOT EXHAUST ANYTHING.
                # autoF9_124854 selected 50 units, compiled 0 and reported same=0: the child's
                # forkserver died with BrokenPipeError, and the dry-pass ladder then declared
                # the campaign exhausted. Retry a crashed pass instead of stopping.
                if row.get("selected") and int(row.get("compiles") or 0) == 0 \
                        and int(prog.get("same") or 0) == 0 \
                        and not prog.get("gains") and _crash_retry(a, index):
                    print(json.dumps({"pass_crashed": True, "pass": index,
                                      "wave": row["wave"],
                                      "reason": "selected units but compiled nothing and "
                                                "saw no rows: the worker layer died"},
                                     indent=1), flush=True)
                    beat("retrying", index, row["wave"], "worker layer died; retrying pass")
                    continue

                # CLOSE FIRST. A pass that leaves its units merely improved is not the goal;
                # spend a fixed slice per unit trying to finish it, then move on.
                closing = close_pass(index, a)
                if closing.get("improved") and not closing.get("closed"):
                    # A pass whose sweep is dry but whose close window IMPROVED a body is not
                    # exhaustion: the next pass starts from a better tuple. Count it, or the
                    # supervisor stops exactly when the close stage is making progress.
                    print(json.dumps({"close_improved": closing["improved"], "pass": index,
                                      "wave": row["wave"], "retry": True,
                                      "reason": "close window improved unit(s)"}, indent=1),
                          flush=True)
                    continue
                if closing.get("closed"):
                    print(json.dumps({"close_retry": True, "pass": index,
                                      "wave": row["wave"], "closed": closing["closed"],
                                      "reason": "closed unit(s) during the close window"},
                                     indent=1), flush=True)
                    continue
                # Prove the image BEFORE anything is called installable.  Runs on every
                # finished pass (not just a dry one): a bare-exact body is a candidate until
                # the built DOL/REL hashes to retail, and a failed proof demotes it.
                proved = proof_pass(index, a)
                if proved.get("safe"):
                    print(json.dumps({"image_proof_retry": True, "pass": index,
                                      "wave": row["wave"],
                                      "safe": proved["safe"],
                                      "reason": "bare-exact body proved the image; queued "
                                                "for the orchestrator"}, indent=1),
                          flush=True)
                    continue
                if not prog["progress"]:
                    # A DRY SWEEP IS NOT EXHAUSTION WHILE THE BAND STILL HAS UNSEEN WORK.
                    # The child's ledger settles after a few passes, so every pass looks dry
                    # while 1,689 units remain. Before stopping, walk a wider slice of the
                    # close band: the seen-set makes a repeat unit cost seconds, so this is
                    # cheap, and a single improved tuple keeps the campaign alive.
                    sweep_n = int(getattr(a, "close_sweep_units", 12) or 0)
                    if sweep_n and not closing.get("improved") and not closing.get("closed"):
                        saved = getattr(a, "close_units", 4)
                        try:
                            a.close_units = sweep_n
                            deeper = close_pass(index + 500, a)
                        finally:
                            a.close_units = saved
                        if deeper.get("closed") or deeper.get("improved"):
                            print(json.dumps({"close_sweep": {"closed": deeper.get("closed"),
                                                              "improved": deeper.get("improved"),
                                                              "units": deeper.get("tried")},
                                              "pass": index, "retry": True,
                                              "reason": "wider close sweep moved the band"},
                                             indent=1), flush=True)
                            continue
                    gate = dry_stop_for_exhaustion(row) or notice
                    skipped = row.get("skipped_claimed")
                    if skipped is None and isinstance(gate, dict):
                        skipped = gate.get("skipped_claimed", 0)
                    # DEFECT #1959: claim starvation is not information exhaustion.  The
                    # lanes hold the whole open pool, so a default sweep selects nothing
                    # even though the factory can work those units with --include-claimed.
                    # Retry the NEXT pass with the flag rather than stopping here; an
                    # already-flagged dry pass still stops (claim_starved_retry -> None).
                    retry = claim_starved_retry(a, gate)
                    if retry is not None:
                        live = gate.get("live_claims") if isinstance(gate, dict) else None
                        print(json.dumps({"claim_starved_retry": True, "pass": index,
                                          "wave": row["wave"], "live_claims": live,
                                          "reason": "claim-starved dry pass; retrying "
                                                    "with --include-claimed"}, indent=1),
                              flush=True)
                        beat("retrying", index, row["wave"],
                             "claim-starved dry pass; retrying with --include-claimed")
                        a = retry
                        continue
                    # THE LANES' LEVER: source shape, measured with a no-op post.  A dry pass
                    # whose frontier still owns size-equal colouring-zone bodies is not
                    # exhausted: their residual is which register a value lives in, and that
                    # is a declaration/statement order edit (fn_801FCA0C 21->0 words,
                    # fn_15_AE8 464->450, fn_17_6B84 84.6->91.3).  The factory had no such
                    # stage, so it produced adoptions while the lanes produced closes.
                    shape = shape_pass(index, a)
                    if shape.get("new_handoffs"):
                        print(json.dumps({"srcshape": shape, "retry": True, "pass": index,
                                          "wave": row["wave"],
                                          "reason": "source-shape search closed unit(s) that "
                                                    "the post-chain stages could not"},
                                         indent=1), flush=True)
                        beat("retrying", index, row["wave"],
                             f"srcshape closed {shape['new_handoffs']} unit(s)")
                        continue
                    # DEFECT #2263: the piece seeder can only lift a unit whose residual
                    # word some other body already produced. A dry pass that still owns
                    # un-indexed matched bodies is not information-exhausted: index them
                    # (idle CPU, one-off compiles) and retry, because the next pass has a
                    # richer donor corpus to spend. Stop only when the corpus is complete.
                    feed = corpus_feed(index, a)
                    if corpus_feed_decision(feed):
                        print(json.dumps({"corpus_feed": feed, "retry": True,
                                          "pass": index, "wave": row["wave"],
                                          "reason": "dry pass grew the piece-donor corpus; "
                                                    "the next pass can spend it"}, indent=1),
                              flush=True)
                        beat("retrying", index, row["wave"],
                             f"donor corpus +{feed['new_units']} units; retrying")
                        continue
                    # DEFECT #2270 (auto255, 2026-12-04): a run-fresh sweep covers the
                    # corpus in `--limit`-sized passes.  The first 50 of 744 open units
                    # improved nothing, which says nothing about the other 694.  Continue
                    # drawing until a pass cannot fill `--limit` from unworked units; only
                    # then is the sweep itself exhausted.
                    if run_sweep_continues(row, a):
                        print(json.dumps({"run_sweep_retry": True, "pass": index,
                                          "wave": row["wave"],
                                          "fresh_pool": int(row.get("run_fresh_pool") or 0),
                                          "selected": int(row.get("selected") or 0),
                                          "reason": "dry sample mid-sweep; the run-fresh "
                                                    "pool still has units this run has not "
                                                    "worked"}, indent=1), flush=True)
                        beat("sweeping", index, row["wave"],
                             "dry sample mid-sweep; drawing the next fresh units")
                        continue
                    reason = (f"nothing improved or closed in pass {index} "
                              f"(wave {row['wave']}): material_gains=0, "
                              f"new_installable=0, new_units=0, lever_spend="
                              f"{prog['lever_spend']}, unchanged={prog['same']}, "
                              f"losses={len(prog['losses'])}")
                    print(reason, flush=True)
                    print(json.dumps({"stop": "no progress", "pass": index,
                                      "wave": row["wave"], "reason": reason,
                                      **prog, "selection_exhaustion": gate,
                                      "skipped_claimed": skipped}, indent=1), flush=True)
                    beat("stopped", index, row["wave"], reason[:200])
                    return 0
                continue
            if row["changed"]:
                continue          # the database moved: another pass is worth it at once
            # Nothing new yet. Sleep `--interval` (default 60 s) and then run ANOTHER pass
            # anyway: even with no new rows, leases expire, the freshness window rolls over and
            # new units become free, so the loop keeps trying to lift more. A lane writing a
            # finding wakes it early.
            baseline = watermark()
            slept = 0.0
            while slept < a.interval:
                beat("sleeping", index, "",
                     f"no new database information; next pass in {a.interval - slept:.0f}s")
                time.sleep(min(5.0, a.interval - slept))
                slept += 5.0
                if watermark() != baseline:
                    beat("waking", index, "", "new database information arrived")
                    break
            continue
    finally:
        _unlock()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
