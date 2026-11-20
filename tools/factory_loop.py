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
import json
import os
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
         "tools/lift_matrix.py")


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


def _prune_mark() -> None:
    try:
        st = {}
        try:
            st = json.loads(STATE.read_text())
        except (OSError, ValueError):
            st = {}
        st["last_prune"] = time.time()
        STATE.write_text(json.dumps(st, indent=1) + "\n")
    except OSError:
        pass


# The prune is chunked and commits between batches specifically so it can coexist with a
# sweep, but it used to be launched with subprocess.run(timeout=3600): the supervisor sat
# idle until it finished.  MEASURED 2026-11-20 (auto123): pass 1 finished 13:46:31, pass 2
# could not start until 13:52:45 - 329 s of no pass, no heartbeat beat, no wave row, while
# db_prune --apply --max-rows 8000000 --checkpoint worked on the 32.3 GB DB and permute_word
# sat at its 8M cap.  auto120's first wave was delayed ~14 min by the same hook.  Launch it
# in the background instead; the mark goes down at LAUNCH so a second pass cannot spawn a
# second prune, and Popen's stdout goes to a log file so a full pipe cannot stall the child.
_PRUNE_PROC: subprocess.Popen | None = None


def _prune_reap() -> None:
    """Collect a finished prune without ever waiting for one still running."""
    global _PRUNE_PROC
    proc = _PRUNE_PROC
    if proc is None:
        return
    rc = proc.poll()
    if rc is None:
        return
    _PRUNE_PROC = None
    print(json.dumps({"prune_done": True, "rc": rc}), flush=True)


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
        tail = pass_log.read_text(errors="replace")[-1200:]
    except OSError:
        tail = ""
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
    row = {"pass": index, "wave": wave, "rc": proc.returncode, "started": started,
           "seconds": round(time.time() - started, 1), "units": int(n or 0),
           "installable": int(exact or 0), "improved": improved,
           "changed": changed, "log_tail": tail}
    try:
        STATE.write_text(json.dumps({"last": row, "watermark": after}, indent=1) + "\n")
    except OSError:
        pass
    return row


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
                    choices=["size-asc", "size-desc", "value", "sample", "model", "p",
                             "best", "worst"],
                    help="forwarded to the factory; `p` ranks by P(install)")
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
    ap.add_argument("--prune-hours", type=float, default=6.0,
                    help="how often the supervisor bounds the raw-evidence tables")
    ap.add_argument("--keep-days", type=float, default=0.5,
                    help="age window passed to db_prune when it runs (permute tables)")
    ap.add_argument("--max-rows", type=int, default=8000000,
                    help="hard row cap passed to db_prune for permute_word (0 = age-only)")
    ap.add_argument("--adopt-wait", type=float, default=1800.0,
                    help="seconds to wait for an orphaned candidate_factory on the same "
                         "wave before starting a second one (never kills it)")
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
            if not a.forever and cov["complete"]:
                print(json.dumps({"stop": "every byte of code is matched", **cov}, indent=1),
                      flush=True)
                return 0
            index += 1
            beat("starting", index, "", "pass starting")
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
