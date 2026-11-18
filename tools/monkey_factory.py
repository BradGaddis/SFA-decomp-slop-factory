#!/usr/bin/env python3
"""The monkey factory: co-evolve with the candidate factory through the database.

It does NOT depend on the candidate factory's code and the candidate factory does
not depend on it.  The shared substrate is the project database:

  * the candidate factory publishes its best body in `candidate` / `w_cand_src`;
  * the monkey reads `best_candidate`, mutates that body with the registered
    permuter, measures it through the same single-body compile path, and records
    the result in `monkey_result` / `monkey_operator_effect`;
  * a strict improvement is published as a `candidate` row under a `monkey_*`
    wave and a `w_cand_src` body, and its unit is marked `stale=1`;
  * the candidate factory's existing selection/acquisition re-measures it and
    keeps it only if `cand_search._better` agrees;
  * `monkey_reconcile` records the delayed reward when the factory's best body
    hash becomes the monkey's child.

The monkey never installs, lands or builds the tree.  It only compiles one body
at a time through `handlers.permute.permute_run` (which uses `prepare_candidate`)
and reads the resulting objects.  A runtime guard blocks every tree-build/install
entry point, and an audit hook blocks writes under `src/`.

If there is no candidate body to mutate, the loop idles (`monkey_heartbeat` phase
`idle`) and sleeps until the candidate factory publishes one.

USAGE
    python3 tools/monkey_factory.py --once --units 2 --budget 4
    python3 tools/monkey_factory.py --loop --idle-sleep 30
    python3 tools/monkey_factory.py --loop --while-factory   # stop with the factory
    python3 tools/monkey_factory.py --status
    python3 tools/monkey_factory.py --report
    python3 tools/monkey_factory.py --reconcile
    python3 tools/monkey_factory.py --window 30          # lock onto the 30 worst units
    python3 tools/monkey_factory.py --window-clear       # release the lock
    python3 tools/monkey_factory.py --self-test
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import random
import re
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
for _p in (ROOT / "tools", ROOT / "tools" / "mcp"):
    if str(_p) not in sys.path:
        sys.path.insert(0, str(_p))

import db  # noqa: E402
import paths  # noqa: E402
from permute_kinds import RECIPE_KINDS, RECALL_KINDS  # noqa: E402

MONKEY = ROOT / "scratch" / "monkey"
LOCK = ROOT / "build" / "scratch" / "queue" / "monkey.lock"


def lock_path(worker: int = 0) -> Path:
    """One lock per worker.  `monkey.lock` stays the default worker's path so existing
    readers (factory_watch, monkey_factory.factory_running) keep working."""
    return LOCK if not worker else LOCK.with_name(f"monkey.w{int(worker)}.lock")
MAX_ATTEMPTS = 3
LEASE_SECONDS = 180
# THROUGHPUT.  The philosophy is "throw variants at the wall": the unit of progress is an
# ATTEMPT, not a carefully chosen one.  Measured 2026-11-14: `refresh_queue` costs 2.2 s
# and one attempt costs 1-3 s, so a single worker spent ~half its life rebuilding a queue
# it had just rebuilt.  Two knobs fix that: refresh every `REFRESH_EVERY_S` seconds
# instead of every run, and shard the queue across N worker processes so the compiles run
# in parallel (the old single global lock serialised the whole thing).
REFRESH_EVERY_S = 120.0
# The lease claim is a WRITE.  It used to run on every selection, i.e. roughly once a
# second per worker: eight workers produced ~8 write-lock acquisitions a second against the
# factory and the smart loop, and under contention the workers sat in `refresh_queue`
# without ever reaching a heartbeat.  One attempt per this many seconds is plenty.
REFRESH_TRY_EVERY_S = 45.0
# Below this many open rows the queue is refilled from best_candidate; above it, the existing
# rows are reused.  Refreshing is a 1,300-row transaction and is only worth its lock.
QUEUE_LOW_WATER = 200
_LAST_REFRESH_TRY = 0.0
# Measured on 26,219 results (2026-11-14).  Replaying a stored body rather than mutating
# the parent is the monkey's best lever by every measure:
#   * durable (still the unit's best afterwards): 1.65% vs 0.63% of attempts (z~7.8);
#   * UNIT CLOSURES: 14 of the 15 matched units whose installed source is a monkey body
#     came from `replay_stored` - 2.75 closures per 1,000 attempts against 0.047 for
#     mutation, ~58x;
#   * and the lead holds in the most recent 24-h window (38.9 durable per 1k).
# The old share was 15%, i.e. the best lever was the least-used one.
REPLAY_SHARE = float(os.environ.get("SFA_MONKEY_REPLAY", "0.50"))
# An operator with this many tries and no adoption is not worth another second; the list
# is computed from the ledger, so it is empty until the evidence accumulates.
RETIRE_MIN_TRIES = 2000

# Anything that would reach a tree build or an install.  A single-body compile
# through mwcc is allowed; these are not.
# NO FACTORY LANDS.  A wave produces bodies and a hand-off row; landing is the
# orchestrator's call, through land_handoff.py.  These are the exact paths that reach the
# tree, the manifest or the image, and the guard refuses them before they are spawned - so a
# prompt-injected or over-eager worker cannot install a unit by writing one line of code.
FORBIDDEN = (
    "ninja", "configure.py", "install_units", "integrate.py", "image_proof",
    "build_tree", "land_manifest", "land_handoff", "installable_sweep", "tu_batch",
    "tools/verify.py", "candidate_factory.py", "factory_loop.py", "make ",
)

_REAL_POPEN = subprocess.Popen
_REAL_SYSTEM = os.system
_GUARD_ACTIVE = False
_WRITE_GUARD_ACTIVE = False
_WRITE_GUARD_INSTALLED = False


# ------------------------------------------------------------------ safety

def _command_text(cmd) -> str:
    if isinstance(cmd, (list, tuple)):
        return " ".join(str(x) for x in cmd)
    return str(cmd)


def check_command(cmd) -> None:
    """Refuse a tree build/install command before it is spawned."""
    text = _command_text(cmd)
    low = text.lower()
    for token in FORBIDDEN:
        if token in low:
            raise RuntimeError(f"monkey: forbidden build/install command: {text[:240]}")


def _guarded_popen(*args, **kwargs):
    cmd = args[0] if args else kwargs.get("args")
    if _GUARD_ACTIVE:
        check_command(cmd)
    return _REAL_POPEN(*args, **kwargs)


def _guarded_system(cmd):
    if _GUARD_ACTIVE:
        check_command(cmd)
    return _REAL_SYSTEM(cmd)


def _audit_hook(event, args):
    if not _WRITE_GUARD_ACTIVE or event != "open":
        return
    try:
        path = args[0]
        mode = args[1]
    except (IndexError, TypeError):
        return
    if not path or not isinstance(mode, str) or not any(c in mode for c in "wax+"):
        return
    try:
        p = Path(path).resolve()
    except Exception:  # noqa: BLE001
        return
    if p == ROOT / "src" or (ROOT / "src") in p.parents:
        raise RuntimeError(f"monkey: refusing to write under src/: {p}")


def install_write_guard() -> None:
    global _WRITE_GUARD_INSTALLED
    if not _WRITE_GUARD_INSTALLED:
        sys.addaudithook(_audit_hook)
        _WRITE_GUARD_INSTALLED = True


class _Guard:
    """Enable the command and write guards for one measured turn."""

    def __enter__(self):
        global _GUARD_ACTIVE, _WRITE_GUARD_ACTIVE
        install_write_guard()
        subprocess.Popen = _guarded_popen
        os.system = _guarded_system
        _GUARD_ACTIVE = True
        _WRITE_GUARD_ACTIVE = True
        return self

    def __exit__(self, *_exc):
        global _GUARD_ACTIVE, _WRITE_GUARD_ACTIVE
        _GUARD_ACTIVE = False
        _WRITE_GUARD_ACTIVE = False
        subprocess.Popen = _REAL_POPEN
        os.system = _REAL_SYSTEM


# ------------------------------------------------------------------ helpers

def _now() -> float:
    return time.time()


def _f(value, default: float = 0.0) -> float:
    try:
        return float(value)
    except (TypeError, ValueError):
        return default


def _jload(value, default):
    if value is None:
        return default
    if isinstance(value, (list, dict)):
        return value
    try:
        return json.loads(value)
    except (TypeError, ValueError):
        return default


def _sha(text: str) -> str:
    return hashlib.sha1(text.encode("utf-8", "replace")).hexdigest()


def _split(unit: str) -> tuple[str, str]:
    if ":" in unit:
        module, _, name = unit.partition(":")
        return module, name
    return "main", unit


def _tuple_of(row: dict | None) -> list:
    if not row:
        return [0, 0, 0.0, 0.0]
    return [int(row.get("size_equal") or 0), int(row.get("multiset_equal") or 0),
            _f(row.get("seq_exact"), -1.0), _f(row.get("folded_exact"), -1.0)]


def _objective(row: dict | None) -> tuple:
    if not row:
        return (0, 0, 0, -1.0, -1.0)
    return (0 if row.get("asm_block") else 1,
            int(row.get("size_equal") or 0),
            int(row.get("multiset_equal") or 0),
            _f(row.get("seq_exact"), -1.0),
            _f(row.get("folded_exact"), -1.0))


def _better(child: dict, parent: dict | None) -> bool:
    """The factory's strict tuple comparison, plus a quality guard for agents.

    A size-equal body with a much lower aligned sequence is lexicographically better
    but worse work to hand a lane.  The monkey publishes only a child that does not
    materially regress seq/folded while gaining a tuple dimension; an exact body is
    always publishable.
    """
    if child.get("asm_block"):
        return False
    if parent is None:
        return True
    if child.get("ok") and not parent.get("installable"):
        return True
    if _objective(child) <= _objective(parent):
        return False
    child_seq = _f(child.get("seq_exact"), -1.0)
    child_folded = _f(child.get("folded_exact"), -1.0)
    parent_seq = _f(parent.get("seq_exact"), -1.0)
    parent_folded = _f(parent.get("folded_exact"), -1.0)
    if child.get("ok"):
        return True
    if child_folded < parent_folded - 2.0:
        return False
    if child_seq < parent_seq - 2.0:
        return False
    return True


_DB_READY = False


def connect() -> sqlite3.Connection:
    global _DB_READY
    con = db.connect()
    # DDL ONCE PER PROCESS, not once per run.  `db.init`/`ensure_schema` are dozens of
    # CREATE TABLE IF NOT EXISTS statements, and every one of them needs the write lock even
    # when the table already exists.  With eight workers opening a connection per run, that
    # was several hundred lock acquisitions a minute against the factory and the smart loop
    # - and when the lock was held, the connect() call sat in a 120 s busy wait, which is
    # exactly how the pool went silent while 1,356 units were queued.
    if not _DB_READY:
        db.init(con)
        db.ensure_schema(con)
        # These two are OUR tables, and they are created once per process with the rest of
        # the DDL.  Leaving them outside the guard made every connect() a writer: two
        # CREATE TABLE IF NOT EXISTS statements, each needing SQLite's single write lock,
        # at roughly one connect per run per worker.  Under load that is the whole pool
        # queueing for a lock it never gets.
        try:
            con.execute("CREATE TABLE IF NOT EXISTS monkey_meta(k TEXT PRIMARY KEY, v REAL)")
            con.execute("CREATE TABLE IF NOT EXISTS monkey_window("
                        " unit TEXT PRIMARY KEY, added REAL NOT NULL DEFAULT 0,"
                        " note TEXT NOT NULL DEFAULT '')")
            con.commit()
        except sqlite3.Error:
            pass
        _DB_READY = True
    # Fail fast and retry in the loop instead of hanging for two minutes on a writer.
    try:
        con.execute("PRAGMA busy_timeout=30000")
    except sqlite3.Error:
        pass
    return con


def _relative(path: str | Path) -> str:
    try:
        return str(Path(path).resolve().relative_to(ROOT))
    except Exception:  # noqa: BLE001
        return str(path)


def _heartbeat(con, phase: str, run_id: int | None = None, note: str = "") -> None:
    try:
        con.execute("INSERT INTO monkey_heartbeat(ts, phase, run_id, pid, note) "
                    "VALUES (?,?,?,?,?)", (_now(), phase, run_id, os.getpid(), note[:500]))
        con.commit()
    except sqlite3.Error:
        pass


_PROGRESS_N = 0
PROGRESS_EVERY = 4   # telemetry is sampled: every write competes for SQLite's single writer


def _progress(con, run_id: int, unit: str, stage: str, operator: str = "",
              parent_sha: str = "", child_sha: str = "", body_path: str = "",
              tuple_value=None, detail: str = "") -> None:
    """One upsert per stage for factory_watch; never allowed to break a run."""
    global _PROGRESS_N
    _PROGRESS_N += 1
    if PROGRESS_EVERY > 1 and (_PROGRESS_N % PROGRESS_EVERY) != 1:
        return
    try:
        con.execute(
            "INSERT INTO monkey_progress(ts, run_id, pid, unit, stage, operator, "
            "parent_sha, child_sha, body_path, tuple, detail) VALUES (?,?,?,?,?,?,?,?,?,?,?) "
            "ON CONFLICT(run_id, unit) DO UPDATE SET ts=excluded.ts, stage=excluded.stage, "
            "operator=excluded.operator, parent_sha=excluded.parent_sha, "
            "child_sha=excluded.child_sha, body_path=excluded.body_path, "
            "tuple=excluded.tuple, detail=excluded.detail",
            (_now(), run_id, os.getpid(), unit, stage, operator, parent_sha, child_sha,
             body_path, json.dumps(tuple_value or []), detail[:500]))
        con.commit()
    except sqlite3.Error:
        pass


# ------------------------------------------------------------------ lock

def _pid_alive(pid: int) -> bool:
    try:
        os.kill(pid, 0)
        return True
    except OSError:
        return False


def acquire_lock(worker: int = 0) -> bool:
    lock = lock_path(worker)
    lock.parent.mkdir(parents=True, exist_ok=True)
    LOCK = lock  # local alias for the body below
    try:
        if LOCK.is_file():
            try:
                pid = int(LOCK.read_text().strip().split()[0])
            except (ValueError, OSError):
                pid = 0
            if pid and _pid_alive(pid):
                return False
            LOCK.unlink(missing_ok=True)
        LOCK.write_text(f"{os.getpid()} {_now()}\n")
        return True
    except OSError:
        return False


def release_lock(worker: int = 0) -> None:
    LOCK = lock_path(worker)
    try:
        if LOCK.is_file():
            try:
                pid = int(LOCK.read_text().strip().split()[0])
            except (ValueError, OSError):
                pid = 0
            if pid == os.getpid():
                LOCK.unlink(missing_ok=True)
    except OSError:
        pass


FACTORY_LOCK = ROOT / "build" / "scratch" / "queue" / "factory.loop.lock"


def factory_running(max_age: float = 120.0) -> dict:
    """Is the candidate-factory supervisor alive?  Used by --while-factory.

    The supervisor holds `factory.loop.lock`; a fresh `factory_heartbeat` is the
    fallback for a pass started by hand.  This reads the factory's own state and
    never imports or calls it.
    """
    pid = 0
    lock = False
    try:
        if FACTORY_LOCK.is_file():
            lock = True
            try:
                pid = int(FACTORY_LOCK.read_text().strip().split()[0])
            except (ValueError, OSError):
                pid = 0
    except OSError:
        pass
    if pid and _pid_alive(pid):
        return {"running": True, "reason": "factory lock held by a live pid",
                "pid": pid, "heartbeat_age_s": None}
    age = None
    try:
        con = db.connect()
        try:
            row = con.execute("SELECT MAX(ts) FROM factory_heartbeat").fetchone()
            age = (_now() - float(row[0])) if row and row[0] else None
        finally:
            con.close()
    except Exception:  # noqa: BLE001
        age = None
    if age is not None and age <= max_age:
        return {"running": True, "reason": "fresh factory heartbeat", "pid": pid or None,
                "heartbeat_age_s": round(age, 1)}
    return {"running": False,
            "reason": ("factory lock exists but its pid is not alive" if lock else
                       "no factory lock or recent heartbeat"),
            "pid": pid or None,
            "heartbeat_age_s": round(age, 1) if age is not None else None}


# ------------------------------------------------------------------ queue

def _priority(row: dict) -> float:
    text_size = _f(row.get("text_size"))
    score = (1000.0 * _f(row.get("size_equal")) +
             300.0 * _f(row.get("multiset_equal")) +
             3.0 * _f(row.get("seq_exact")) +
             2.0 * _f(row.get("folded_exact")) +
             min(text_size / 1024.0, 100.0))
    residual = str(row.get("residual_class") or "")
    score += 10.0 * len([c for c in residual.split(",") if c.strip()])
    return round(score, 4)


def _live_claim(con, unit: str) -> bool:
    try:
        row = con.execute(
            "SELECT 1 FROM lane_claim WHERE unit=? AND expires_at > ? LIMIT 1",
            (unit, str(_now()))).fetchone()
        return row is not None
    except sqlite3.Error:
        return False


def make_window(con, n: int = 30, order: str = "worst", module: str | None = None) -> dict:
    """Lock the monkey onto the N worst-scoring open units and keep it there.

    "Worst" is the same body score the queue uses: size_equal, multiset_equal, sequence,
    folded, plus a size term.  The window is a table, not a process variable, so every
    worker in the pool and every restart works the SAME batch.
    """
    where = ["u.status<>'matched'", "u.kind='code'", "u.text_size>=8",
             "c.path IS NOT NULL", "c.path<>''", "COALESCE(c.built,0)=1",
             "COALESCE(c.installable,0)=0", "COALESCE(c.asm_block,0)=0",
             "COALESCE(c.seq_exact,-1) > 0"]
    args: list = []
    if module:
        where.append("c.module=?")
        args.append(module)
    direction = "DESC" if order == "best" else "ASC"
    rows = con.execute(
        "SELECT c.unit, c.module, c.seq_exact, c.folded_exact FROM best_candidate c "
        "JOIN unit u ON u.module=c.module AND u.name=c.name WHERE " + " AND ".join(where) +
        f" ORDER BY (1000.0*COALESCE(c.size_equal,0) + 300.0*COALESCE(c.multiset_equal,0) "
        f"        + 3.0*COALESCE(c.seq_exact,0) + 2.0*COALESCE(c.folded_exact,0)) {direction},"
        " c.unit LIMIT ?", args + [max(1, int(n))]).fetchall()
    con.execute("DELETE FROM monkey_window")
    con.executemany("INSERT OR REPLACE INTO monkey_window(unit, added, note) VALUES (?,?,?)",
                    [(r[0], _now(), f"seq={r[2]} fold={r[3]}") for r in rows])
    con.execute("INSERT OR REPLACE INTO monkey_meta(k, v) VALUES('window_active', 1)")
    con.commit()
    return {"window": len(rows), "order": order,
            "units": [r[0] for r in rows[:10]]}


def clear_window(con) -> int:
    n = con.execute("SELECT COUNT(*) FROM monkey_window").fetchone()[0]
    con.execute("DELETE FROM monkey_window")
    con.execute("INSERT OR REPLACE INTO monkey_meta(k, v) VALUES('window_active', 0)")
    con.commit()
    return n


def window_state(con) -> dict:
    try:
        active = con.execute("SELECT v FROM monkey_meta WHERE k='window_active'").fetchone()
        active = bool(active and int(active[0])) if active else False
        units = [r[0] for r in con.execute("SELECT unit FROM monkey_window ORDER BY added")]
        return {"active": active, "size": len(units), "units": units[:10]}
    except sqlite3.Error:
        return {"active": False, "size": 0, "units": []}


def _window_active(con) -> bool:
    """Is a LOCKED WINDOW in force?  An EMPTY window is not a window.

    The batch drains as units close; the flag would otherwise stay 1 over an empty table
    and every worker would select nothing and idle forever.  A drained window therefore
    falls back to the normal frontier, which is what an operator means by "the batch is
    done, carry on".
    """
    try:
        row = con.execute("SELECT v FROM monkey_meta WHERE k='window_active'").fetchone()
        if not row or not int(row[0]):
            return False
        return con.execute("SELECT 1 FROM monkey_window LIMIT 1").fetchone() is not None
    except sqlite3.Error:
        return False


def _queue_diagnostic(con) -> dict:
    """Counts that explain an empty selection instead of guessing."""
    now = _now()
    out: dict = {}
    try:
        out["queue_open"] = con.execute(
            "SELECT COUNT(*) FROM monkey_queue WHERE state='open'").fetchone()[0]
        out["queue_running"] = con.execute(
            "SELECT COUNT(*) FROM monkey_queue WHERE state='running'").fetchone()[0]
        out["cooling_down"] = con.execute(
            "SELECT COUNT(*) FROM monkey_queue WHERE state='open' AND next_ts > ?",
            (now,)).fetchone()[0]
        out["exhausted"] = con.execute(
            "SELECT COUNT(*) FROM monkey_queue WHERE state='open' AND attempts >= ?",
            (MAX_ATTEMPTS,)).fetchone()[0]
        out["claimed"] = con.execute(
            "SELECT COUNT(*) FROM monkey_queue q JOIN lane_claim l ON l.unit=q.unit "
            "WHERE l.expires_at > ?", (now,)).fetchone()[0]
        out["window"] = window_state(con)
    except sqlite3.Error as exc:
        out["error"] = str(exc)[:200]
    return out


def _select_queue(con, now, limit, shard, in_window, attempt_cap, window_clause,
                  order, blocked):
    """The selection half of refresh_queue, usable without touching the rebuild.

    A STALE `running` ROW IS SELECTABLE.  A run killed mid-unit left its queue row
    'running'; the selection only looked at `state='open'`, so those units were invisible
    until a rebuild happened to run - and under write contention the rebuild itself could
    stall, which is exactly how the whole pool went quiet with 1,356 eligible units on the
    board.  Past the lease the row is work again, no rebuild required.
    """
    q = [dict(r) for r in con.execute(
        "SELECT q.*, u.text_size, COALESCE(s.close_score, 0.5) AS close_score "
        "FROM monkey_queue q "
    "JOIN unit u ON u.module=q.module AND u.name=substr(q.unit, instr(q.unit, ':')+1) "
    "LEFT JOIN smart_loop_unit_state s ON s.unit=q.unit "
    "WHERE (q.state='open' OR (q.state='running' AND q.last_ts < ?)) "
    "  AND q.attempts < ? AND (q.next_ts IS NULL OR q.next_ts<=?) "
    "  AND u.status<>'matched' "
    "  AND ((s.close_score IS NULL OR s.close_score < 0.75) OR ? = 1) "
    "  AND EXISTS (SELECT 1 FROM best_candidate b2 WHERE b2.unit=q.unit "
    "            AND COALESCE(b2.seq_exact,-1) > 0) "
    "  AND NOT EXISTS (SELECT 1 FROM lane_claim l WHERE l.unit=q.unit "
    "                  AND l.expires_at > ?) " + window_clause + shard +
    # THROW-SHIT ORDERING (default `worst`): the lowest-scoring bodies first, so the
    # shotgun spends its attempts on what no other process will touch.  The ledger is
    # explicit about the trade - durable wins per 1,000 attempts by parent sequence are
    # 3.20 (seq<20), 9.43 (20-50), 9.06 (50-80), 20.20 (80+) - so `--queue-order best`
    # is the higher-yield setting and `worst` is the coverage setting.  Both are one
    # flag apart; the default follows the operator's stated philosophy.
    " ORDER BY " + (
        "q.priority ASC, COALESCE(s.close_score, 0.5) ASC" if order == "worst"
        else "q.priority DESC, COALESCE(s.close_score, 0.5) ASC" if order == "best"
        else "COALESCE(s.close_score, 0.5) ASC, q.priority ASC") +
    ", q.unit LIMIT ?",
    # Parameter order follows the placeholders: stale-lease cut, attempt cap, next_ts now,
    # the window bypass, the claim cut, the limit.
    (now - LEASE_SECONDS, attempt_cap, now, 1 if in_window else 0, now,
     max(1, limit)))]
    return [row for row in q if row["unit"] not in blocked]


def refresh_queue(con, limit: int = 50, module: str | None = None,
                  workers: int = 1, worker: int = 0, order: str = "worst") -> list[dict]:
    """Refresh the persistent queue from the candidate factory's best bodies.

    `workers`/`worker` SHARD the frontier by stable queue rowid, so N monkey processes
    compile in parallel instead of serialising behind one global lock.  Observed
    throughput was ~10 attempts/minute for one worker; the work is compile-bound and
    embarrassingly parallel, so this is the lever that matters most.
    """
    now = _now()
    workers = max(1, int(workers))
    worker = max(0, int(worker)) % workers
    # `rowid` is stable for a TEXT-keyed table that is upserted, and it splits the queue
    # evenly (a character hash clustered 49/518 on this corpus; rowid is 1.0 by design).
    shard = " AND (q.rowid %% %d) = %d" % (workers, worker) if workers > 1 else ""
    # ONE refresh per window across the whole pool, claimed ATOMICALLY.  The first
    # version read a timestamp and then rebuilt, so eight workers all read "due" and all
    # rebuilt 1,300 rows at once - 10,400 write-lock acquisitions every window, which is
    # what made eight workers slower than one (measured 12 attempts/min against 27).
    # A locked window changes the contract: only those units, and a much higher attempt
    # cap.  These are computed BEFORE the early-return path so a throttled worker still
    # selects from the right population.
    in_window = _window_active(con)
    attempt_cap = 100000 if in_window else MAX_ATTEMPTS
    window_clause = (" AND q.unit IN (SELECT unit FROM monkey_window) "
                     if in_window else "")
    global _LAST_REFRESH_TRY
    due = True
    # THE QUEUE IS A CACHE, NOT A MIRROR.  Rebuilding it costs one transaction over ~1,300
    # upserts, and under write contention (factory + smart loop + eight workers) that
    # transaction is what stalled the whole pool: workers sat inside `refresh_queue` and
    # never reached a heartbeat while 1,356 eligible bodies were already queued.  A queue
    # with plenty of open rows does not need a refresh at all - refresh when it runs low,
    # or every REFRESH_EVERY_S at most.
    if workers > 1:
        try:
            open_n = con.execute(
                "SELECT COUNT(*) FROM monkey_queue WHERE state='open'").fetchone()[0]
        except sqlite3.Error:
            open_n = 0
        if open_n >= QUEUE_LOW_WATER:
            return _select_queue(con, now, limit, shard, in_window, attempt_cap,
                                 window_clause, order, _denied_units())
        if now - _LAST_REFRESH_TRY < REFRESH_TRY_EVERY_S:
            return _select_queue(con, now, limit, shard, in_window, attempt_cap,
                                 window_clause, order, _denied_units())
        _LAST_REFRESH_TRY = now
        try:
            con.execute("INSERT OR IGNORE INTO monkey_meta(k, v) VALUES('queue_refresh', 0)")
            cur = con.execute(
                "UPDATE monkey_meta SET v=? WHERE k='queue_refresh' AND v < ?",
                (now, now - REFRESH_EVERY_S))
            con.commit()
            due = (cur.rowcount or 0) > 0
        except sqlite3.Error:
            due = True
    where = ["u.status <> 'matched'",
             "u.kind='code'", "u.text_size>=8",
             "c.path IS NOT NULL", "c.path <> ''",
             "COALESCE(c.built,0)=1",
             "COALESCE(c.installable,0)=0", "COALESCE(c.asm_block,0)=0",
             # A parent with no measurable instruction sequence is not a mutation base:
             # 2,741 attempts (10.5% of the ledger) produced ZERO accepted results and
             # ZERO adoptions.  Measured 2026-11-14, so the filter is free money.
             "COALESCE(c.seq_exact,-1) > 0"]
    args: list = []
    if module:
        where.append("c.module=?")
        args.append(module)
    rows = [dict(r) for r in con.execute(
        "SELECT c.*, u.text_size, u.status AS live_status, "
        "       u.c_path AS installed_source "
        "FROM best_candidate c JOIN unit u ON u.module=c.module AND u.name=c.name "
        "WHERE " + " AND ".join(where) +
        " ORDER BY c.size_equal DESC, c.multiset_equal DESC, c.seq_exact DESC, "
        "          c.folded_exact DESC, c.ts DESC", args)]
    blocked = _denied_units()
    if blocked:
        # Close rows an older build queued and this build must not work: the factory will
        # never re-measure them, so an attempt would only add a pending result nothing can
        # adopt.  One statement, not one per config key.
        full = sorted(u for u in blocked if ":" in u)
        if full:
            con.execute(
                "UPDATE monkey_queue SET state='done' WHERE state<>'done' AND unit IN (%s)"
                % ",".join("?" * len(full)), full)
    # A parent body that never compiled cannot be mutated into one by the permuter.  The
    # factory's new matrix path owns those units; the monkey should not spend a turn
    # rejecting them.
    try:
        con.execute(
            "UPDATE monkey_queue SET state='done' WHERE state='open' AND unit IN ("
            "  SELECT unit FROM best_candidate WHERE COALESCE(built,0)=0)")
    except sqlite3.Error:
        pass
    for row in (rows if due else []):
        unit = row["unit"]
        if unit in blocked:
            continue
        if _live_claim(con, unit):
            continue
        parent_sha = row.get("sha1") or ""
        prior = con.execute("SELECT * FROM monkey_queue WHERE unit=?", (unit,)).fetchone()
        prior = dict(prior) if prior else None
        attempts = 0
        improvements = 0
        state = "open"
        next_ts = now
        if prior:
            same_parent = (prior.get("parent_sha") or "") == parent_sha
            attempts = int(prior.get("attempts") or 0) if same_parent else 0
            improvements = int(prior.get("improvements") or 0) if same_parent else 0
            if same_parent and prior.get("state") == "running":
                # LEASE, not a permanent flag.  A killed run left its rows 'running' and
                # refresh_queue preserved that state, so the unit could never be selected
                # again (`reset_cycle` only reopens done/open).  16 such rows existed, the
                # oldest 3.6 days old.  Past the lease the row is open again.
                if now - _f(prior.get("last_ts")) > LEASE_SECONDS:
                    state = "open"
                else:
                    state = "running"
                    next_ts = _f(prior.get("next_ts"))
            elif same_parent and attempts >= MAX_ATTEMPTS:
                state = "done"
        reason = []
        if row.get("size_equal"):
            reason.append("size-equal")
        if row.get("residual_class"):
            reason.append(row["residual_class"])
        if row.get("next_lever"):
            reason.append(row["next_lever"])
        con.execute(
            "INSERT INTO monkey_queue(unit, module, parent_sha, priority, reason, "
            "attempts, improvements, state, last_ts, next_ts) "
            "VALUES (?,?,?,?,?,?,?,?,?,?) "
            "ON CONFLICT(unit) DO UPDATE SET module=excluded.module, "
            "parent_sha=excluded.parent_sha, priority=excluded.priority, "
            "reason=excluded.reason, attempts=excluded.attempts, "
            "improvements=excluded.improvements, state=excluded.state, "
            "last_ts=excluded.last_ts, next_ts=excluded.next_ts",
            (unit, row.get("module") or _split(unit)[0], parent_sha, _priority(row),
             "; ".join(x for x in reason if x)[:300], attempts, improvements, state,
             now, next_ts))
    con.commit()
    # ORDERING AND EXCLUSION ARE MEASURED, not inherited.  Durable wins per 1,000
    # attempts by the unit's close_score band (26,219 results, still-best afterwards):
    #     0.00-0.20  9.55   |  0.45-0.75  8.12  |  0.20-0.45  3.47  |  0.75+  0.00 (0/188)
    # So the far corpus is the monkey's best ground, and the units the repair pass owns
    # (close >= 0.75) are a measured dead end for source mutation - excluded outright.
    # Size-ascending, the old order, is not correlated with any of this.
    #
    # `order='worst'` (the default) throws variants at the LOWEST-scoring bodies first:
    # those are the units no other process will spend a turn on, which is the point of a
    # shotgun.  The ledger is honest about the trade: durable wins per 1,000 attempts by
    # parent sequence are 3.20 (seq<20), 9.43 (20-50), 9.06 (50-80), 20.20 (80+), so
    # `--queue-order best` is the higher-yield setting and `worst` is the coverage setting.
    # Both are one flag apart; the default follows the operator's stated philosophy.
    # A locked window is a different contract: only those units, and a much higher attempt
    # cap, because "go to town" means keep throwing until the batch closes.
    if in_window:
        # A closed unit leaves the window: the batch is a work list, not a museum.
        try:
            con.execute(
                "DELETE FROM monkey_window WHERE unit IN ("
                "  SELECT w.unit FROM monkey_window w JOIN unit u "
                "    ON u.module||':'||u.name=w.unit WHERE u.status='matched'"
                "  UNION SELECT w.unit FROM monkey_window w JOIN best_candidate b "
                "    ON b.unit=w.unit WHERE COALESCE(b.installable,0)=1)")
            con.commit()
        except sqlite3.Error:
            pass
    return _select_queue(con, now, limit, shard, in_window, attempt_cap,
                         window_clause, order, blocked)


def _parent_row(con, unit: str) -> dict | None:
    row = con.execute("SELECT * FROM best_candidate WHERE unit=?", (unit,)).fetchone()
    return dict(row) if row else None


def has_candidates(con, module: str | None = None) -> bool:
    where = ["u.status <> 'matched'", "u.kind='code'", "u.text_size>=8",
             "c.path IS NOT NULL", "c.path <> ''",
             "COALESCE(c.installable,0)=0", "COALESCE(c.asm_block,0)=0",
             # A parent with no measurable instruction sequence is not a mutation base:
             # 2,741 attempts (10.5% of the ledger) produced ZERO accepted results and
             # ZERO adoptions.  Measured 2026-11-14, so the filter is free money.
             "COALESCE(c.seq_exact,-1) > 0"]
    args: list = []
    if module:
        where.append("c.module=?")
        args.append(module)
    return con.execute(
        "SELECT 1 FROM best_candidate c JOIN unit u "
        "ON u.module=c.module AND u.name=c.name WHERE " + " AND ".join(where) +
        " LIMIT 1", args).fetchone() is not None


def peek_queue(con, limit: int = 20, module: str | None = None) -> list[dict]:
    """Read-only view of what refresh_queue would select; no writes."""
    where = ["u.status <> 'matched'", "u.kind='code'", "u.text_size>=8",
             "c.path IS NOT NULL", "c.path <> ''",
             "COALESCE(c.installable,0)=0", "COALESCE(c.asm_block,0)=0",
             # A parent with no measurable instruction sequence is not a mutation base:
             # 2,741 attempts (10.5% of the ledger) produced ZERO accepted results and
             # ZERO adoptions.  Measured 2026-11-14, so the filter is free money.
             "COALESCE(c.seq_exact,-1) > 0"]
    args: list = []
    if module:
        where.append("c.module=?")
        args.append(module)
    rows = [dict(r) for r in con.execute(
        "SELECT c.unit, c.module, c.path, c.sha1, c.size_equal, c.multiset_equal, "
        "       c.seq_exact, c.folded_exact, c.residual_class, c.next_lever, "
        "       u.text_size, u.status AS live_status "
        "FROM best_candidate c JOIN unit u ON u.module=c.module AND u.name=c.name "
        "WHERE " + " AND ".join(where), args)]
    out = []
    for row in rows:
        if _live_claim(con, row["unit"]):
            continue
        prior = con.execute("SELECT attempts, state, parent_sha FROM monkey_queue "
                            "WHERE unit=?", (row["unit"],)).fetchone()
        attempts = 0
        state = "open"
        if prior:
            attempts = int(prior["attempts"] or 0)
            state = prior["state"] or "open"
            if (prior["parent_sha"] or "") != (row.get("sha1") or ""):
                attempts = 0
                state = "open"
        if state == "done" or attempts >= MAX_ATTEMPTS:
            continue
        reason = []
        if row.get("size_equal"):
            reason.append("size-equal")
        if row.get("residual_class"):
            reason.append(row["residual_class"])
        if row.get("next_lever"):
            reason.append(row["next_lever"])
        out.append({"unit": row["unit"], "module": row.get("module"),
                    "parent_sha": row.get("sha1"), "priority": _priority(row),
                    "reason": "; ".join(x for x in reason if x)[:300],
                    "attempts": attempts, "state": state,
                    "text_size": row.get("text_size")})
    out.sort(key=lambda r: (_f(r.get("text_size")), -(r.get("priority") or 0), r["unit"]))
    return out[:max(1, min(int(limit), 200))]


def reset_cycle(con, cooldown: float = 300.0, module: str | None = None) -> int:
    """Re-open the exhausted queue for the next sweep.

    `--while-factory` is a continuous sweep of the unmatched, unclaimed frontier,
    not a one-pass budget: when every unit has spent its attempts, the monkey
    starts the list again after a cooldown.  `monkey_result` still deduplicates
    the exact same mutation, so a repeat costs a cheap lookup/cached measure, not
    a blind redo.  Matched units and live claims are never re-opened.
    """
    where = ["state IN ('done','open')", "attempts >= ?"]
    args: list = [MAX_ATTEMPTS]
    if module:
        where.append("module=?")
        args.append(module)
    cur = con.execute(
        "UPDATE monkey_queue SET state='open', attempts=0, next_ts=? "
        "WHERE " + " AND ".join(where) + " "
        "AND EXISTS (SELECT 1 FROM unit u WHERE u.module=monkey_queue.module "
        "            AND u.name=substr(monkey_queue.unit, instr(monkey_queue.unit, ':')+1) "
        "            AND u.status<>'matched') "
        "AND EXISTS (SELECT 1 FROM best_candidate c WHERE c.unit=monkey_queue.unit "
        "            AND COALESCE(c.installable,0)=0 AND COALESCE(c.asm_block,0)=0) "
        "AND NOT EXISTS (SELECT 1 FROM lane_claim l WHERE l.unit=monkey_queue.unit "
        "                AND l.expires_at > ?)",
        (_now() + max(0.0, float(cooldown)), *args, _now()))
    # Units that never got a queue row because they were claimed at refresh time
    # are picked up by the next refresh_queue call; this only reopens exhausted rows.
    return cur.rowcount if cur.rowcount is not None else 0


# ------------------------------------------------------------------ operators

def _retired_operators(con, min_tries: int = RETIRE_MIN_TRIES) -> set[str]:
    """Operators with a large sample and ZERO adoptions.

    Data-driven, like the loop's zero-yield stage list: on 2026-11-14 the set is EMPTY
    (0 of 275 operators), so this changes nothing today - it exists so that the day an
    operator reaches 2,000 tries without a single adoption the monkey stops paying for it
    automatically instead of after an audit.
    """
    if (_POLICY_CACHE["retired"] is not None
            and time.time() - _POLICY_CACHE["ts"] < 300):
        return _POLICY_CACHE["retired"]
    try:
        out = {r[0] for r in con.execute(
            "SELECT operator FROM monkey_operator_effect WHERE operator NOT LIKE '%,%' "
            "GROUP BY operator HAVING SUM(tries) >= ? AND SUM(adopted) = 0",
            (max(1, int(min_tries)),))}
    except sqlite3.Error:
        return set()
    _POLICY_CACHE.update({"retired": out})
    return out


_POLICY_CACHE: dict = {"ts": 0.0, "share": None, "retired": None}


def _replay_share(con) -> float:
    """Adaptive slice of the budget for `replay_stored`, from the last day's hit rates.

    Replay is the shotgun's best barrel by a wide margin (14 of the 15 installed monkey
    bodies came from it; 2.75 closures per 1,000 attempts against 0.047 for mutation), but
    it has a finite pool - it resurrects stored bodies that are not the current best, and
    that pool drains as the store is re-measured.  A fixed 50/50 keeps paying for a barrel
    that may be empty.  This allocates by the measured acceptance rate of the last 24 h,
    with Laplace smoothing so a quiet hour cannot swing it to zero, and clamps it to
    [0.15, 0.75] so neither strategy is ever starved (the "throw shit at it" floor).
    """
    if (_POLICY_CACHE["share"] is not None
            and time.time() - _POLICY_CACHE["ts"] < 300):
        return _POLICY_CACHE["share"]
    try:
        rows = con.execute(
            "SELECT CASE WHEN operator LIKE 'replay_stored%' THEN 1 ELSE 0 END AS rep, "
            "       COUNT(*) n, COALESCE(SUM(accepted),0) a "
            "FROM monkey_result WHERE ts > ? GROUP BY rep",
            (time.time() - 86400,)).fetchall()
    except sqlite3.Error:
        return REPLAY_SHARE
    stats = {int(r["rep"]): (int(r["n"]), int(r["a"])) for r in rows}
    n_r, a_r = stats.get(1, (0, 0))
    n_m, a_m = stats.get(0, (0, 0))
    rate_r = (a_r + 2.0) / (n_r + 20.0)
    rate_m = (a_m + 2.0) / (n_m + 20.0)
    if rate_r + rate_m <= 0:
        return REPLAY_SHARE
    share = max(0.15, min(0.75, rate_r / (rate_r + rate_m)))
    _POLICY_CACHE.update({"ts": time.time(), "share": share})
    return share


def _operator_candidates(con, module: str) -> list[str]:
    try:
        rows = [dict(r) for r in con.execute(
            "SELECT s.name, s.kind, "
            "       COALESCE(SUM(CASE WHEN e.scope=? THEN e.fixed - e.broke ELSE 0 END),0) mnet, "
            "       COALESCE(SUM(e.fixed - e.broke),0) net, "
            "       COALESCE(MAX(e.best_pass),0) bp, "
            "       COALESCE(SUM(e.tries),0) tries "
            "FROM permute_strategy s LEFT JOIN permute_effect e ON e.strategy=s.name "
            "WHERE COALESCE(s.scope,'') <> '__retired__' "
            "GROUP BY s.name, s.kind", (module,))]
    except sqlite3.Error:
        rows = []
    # A RECIPE/RECALL row generates no source variants.  Selecting one cost a turn: the
    # name went to permute_run, which skipped it, and the monkey fell back to local edits.
    # Flags rows are consumed by the factory's flag ladder instead.
    rows = [r for r in rows if (r.get("kind") or "") not in RECIPE_KINDS
            and (r.get("kind") or "") not in RECALL_KINDS]
    rows = [r for r in rows if r["name"] not in ("body",)]
    retired = _retired_operators(con)
    if retired:
        rows = [r for r in rows if r["name"] not in retired]
    rows.sort(key=lambda r: (-_f(r["mnet"]), -_f(r["net"]), -_f(r["bp"]), -_f(r["tries"]),
                             r["name"]))
    return [r["name"] for r in rows]


def _monkey_operator(con, name: str, scope: str) -> dict | None:
    row = con.execute("SELECT * FROM monkey_operator_effect WHERE operator=? AND scope=?",
                      (name, scope)).fetchone()
    return dict(row) if row else None


def _pair_rate(con, first: str, second: str, module: str) -> float | None:
    """Measured adoption rate for a strategy PAIR, or None with too little data."""
    try:
        row = con.execute(
            "SELECT SUM(tries), SUM(adopted) FROM monkey_operator_effect "
            "WHERE operator IN (?,?) AND scope=?",
            (f"{first},{second}", f"{second},{first}", module)).fetchone()
    except sqlite3.Error:
        return None
    if not row or not row[0] or int(row[0]) < 200:
        return None
    return float(row[1] or 0) / float(row[0])


def choose_strategies(con, unit: str, module: str, rng: random.Random,
                      count: int = 1, explicit: list[str] | None = None) -> list[str]:
    if explicit:
        # An explicit list is the caller's budget choice; do not silently truncate it.
        return list(explicit)
    names = _operator_candidates(con, module)
    if not names:
        # No registered library yet: these two local transforms are always safe and
        # semantics-preserving, and they keep the loop alive on a fresh database.
        return ["local_decl_swap", "local_commutative_swap"][:count]
    # Occasionally resurrect a stored body instead of mutating: the store holds
    # 179k measured bodies and the current best is not always the best one.
    if rng.random() < _replay_share(con):
        return ["replay_stored"]
    # Always pair the best measured operator with a broad seed transform: most
    # registered names are highly specific and produce no variant for a given body,
    # while spellings/decl_order almost always produce something.  The pair is what
    # makes a bounded turn spend its budget on a real trial.
    seeds = [n for n in ("spellings", "decl_order", "array_grow4") if n in names]
    primary = names[0] if names else ""
    # EPSILON-GREEDY ON THE PRIMARY, 25% of turns.  The old exploration branch APPENDED a
    # random operator and then truncated to `out[:max(2, count+1)]`, i.e. two entries for
    # the default count=1 - so it was always dropped and the policy was pure exploitation
    # of `names[0]`.  Measured over 4 days: one pair took 46% of all attempts while only 31
    # of 100+ registered operators were ever tried as a primary, and daily operator
    # diversity fell 107 -> 34.  Exploration now replaces the primary (budget unchanged)
    # and draws from the tail of the ledger's ranking, which is where untried operators
    # live; a name that produces no variant already falls back to the local transforms.
    if names and len(names) > 3 and rng.random() < 0.25:
        tail = names[min(5, len(names) - 1):] or names
        primary = rng.choice(tail)
    picked = [primary] if primary else []
    if seeds:
        # Prefer the pair the monkey's own ledger says pays.  Measured: 9,276 tries of
        # primary+array_grow4 adopted 277, primary+decl_order 45, primary+spellings 9.
        # Without this the seed was random and two thirds of the budget went to pairs
        # with a ~0.1% adoption rate.
        scored = [(rate, seed) for seed in seeds
                  if (rate := _pair_rate(con, primary, seed, module)) is not None]
        if scored:
            best_rate = max(rate for rate, _ in scored)
            floor = max(best_rate * 0.25, 0.001)
            keep = [seed for rate, seed in scored if rate >= floor]
            picked.append(rng.choice(keep or [max(scored)[1]]))
        else:
            picked.append(rng.choice(seeds))
    out = []
    for name in picked:
        if name and name not in out:
            out.append(name)
    return out[:max(2, count + 1)] if len(out) > 1 else out or names[:count]


# ------------------------------------------------------------------ fallback mutations

_DECL = re.compile(
    r"^(?P<indent>\s*)(?P<type>(?:u8|u16|u32|u64|s8|s16|s32|s64|f32|f64|"
    r"unsigned|signed|void|char|short|int|long|float|double|[A-Za-z_]\w*))"
    r"\s+(?P<name>\*?[A-Za-z_]\w*(?:\[[^\]]*\])?)\s*;", re.M)
_COMMUTATIVE = re.compile(r"\b([A-Za-z_]\w*|\d+)\s*([+*&|^])\s*([A-Za-z_]\w*|\d+)\b")


def local_mutations(text: str, rng: random.Random, count: int = 1) -> list[dict]:
    out: list[dict] = []
    lines = text.splitlines(keepends=True)
    idx = [i for i, line in enumerate(lines) if _DECL.match(line)]
    if len(idx) >= 2:
        i, j = rng.sample(idx, 2)
        copy = lines[:]
        copy[i], copy[j] = copy[j], copy[i]
        out.append({"operator": "local_decl_swap", "text": "".join(copy),
                    "detail": {"lines": [i + 1, j + 1]}})
    hits = list(_COMMUTATIVE.finditer(text))
    if hits:
        for hit in rng.sample(hits, k=min(count, len(hits), 3)):
            a, op, b = hit.group(1), hit.group(2), hit.group(3)
            if a == b:
                continue
            new = text[:hit.start()] + f"{b} {op} {a}" + text[hit.end():]
            out.append({"operator": "local_commutative_swap", "text": new,
                        "detail": {"site": hit.group(0)}})
    return out[:max(1, count)]


# ------------------------------------------------------------------ measurement

def _result_tuple(row: dict) -> list:
    return [int(row.get("size_equal") or 0), int(row.get("multiset_equal") or 0),
            _f(row.get("seq_exact"), -1.0), _f(row.get("folded_exact"), -1.0)]


def _pick_result(results: list[dict], parent: dict | None) -> dict | None:
    best = None
    for row in results or []:
        if not row.get("built") or not row.get("src"):
            continue
        candidate = {"size_equal": row.get("size_equal"),
                     "multiset_equal": row.get("multiset_equal"),
                     "seq_exact": row.get("seq_exact"),
                     "folded_exact": row.get("folded_exact"),
                     "ok": bool(row.get("ok")),
                     "asm_block": bool(row.get("asm_block"))}
        if not _better(candidate, parent):
            continue
        if best is None or _objective(candidate) > _objective(best):
            best = dict(row)
            best["_tuple"] = _result_tuple(candidate)
            best["_ok"] = bool(row.get("ok"))
    return best


def _local_measure(unit: str, parent: dict, budget: int,
                   rng: random.Random) -> dict:
    module, name = _split(unit)
    parent_text = (ROOT / parent["path"]).read_text(errors="replace")
    children = local_mutations(parent_text, rng, count=min(budget, 2))
    rows = []
    for child in children:
        src = MONKEY / "tmp" / f"{name}_{child['operator']}.c"
        src.parent.mkdir(parents=True, exist_ok=True)
        src.write_text(child["text"])
        row = _measure_one(unit, str(src), parent.get("compiler"),
                           _jload(parent.get("flags"), []))
        if row.get("built"):
            row["label"] = child["operator"]
            rows.append(row)
    if not rows and children:
        rows = [{"built": False, "src": None,
                 "error": "local mutation did not compile"}]
    return {"unit": unit, "strategies": [c["operator"] for c in children],
            "trials": len(rows), "results": rows, "passed": False,
            "base_pct": parent.get("positional_pct")}


def _stored_replay(con, unit: str, parent: dict, budget: int) -> dict:
    """Resurrect a stored body the current best forgot, measured under the parent recipe."""
    rows = [dict(r) for r in con.execute(
        "SELECT w.src, w.sha1, w.compiler, w.flags, w.suffix, "
        "       bm.size_equal, bm.multiset_equal, bm.seq_exact, bm.folded_exact "
        "FROM w_cand_src w LEFT JOIN body_measure bm "
        "  ON bm.unit=w.unit AND bm.sha1=w.sha1 "
        "WHERE w.unit=? AND w.sha1<>? "
        "ORDER BY COALESCE(bm.size_equal,0) DESC, COALESCE(bm.folded_exact,0) DESC, "
        "         COALESCE(bm.seq_exact,0) DESC, w.pct DESC LIMIT ?",
        (unit, parent.get("sha1") or "", max(2, min(int(budget), 6))))]
    results = []
    for row in rows:
        text = row.get("src") or ""
        if not text.strip() or re.search(r"^\s*(?:asm|__asm)\b", text, re.M):
            continue
        name = unit.partition(":")[2]
        suffix = row.get("suffix") or ".c"
        src = MONKEY / "tmp" / f"{name}_replay_{row['sha1'][:10]}{suffix}"
        src.parent.mkdir(parents=True, exist_ok=True)
        src.write_text(text)
        measured = _measure_one(unit, str(src), parent.get("compiler"),
                                _jload(parent.get("flags"), []))
        if measured.get("built"):
            measured["label"] = f"replay:{row['sha1'][:10]}"
            measured["asm_block"] = 1 if measured.get("asm_block") else 0
            results.append(measured)
    return {"unit": unit, "strategies": ["replay_stored"], "trials": len(results),
            "results": results, "passed": False,
            "base_pct": parent.get("positional_pct")}


def measure_parent(con, unit: str, parent: dict, budget: int,
                   strategies: list[str] | None, explicit: bool = False,
                   rng: random.Random | None = None) -> dict:
    """Run the registered permuter on the parent body and return the best result."""
    module, name = _split(unit)
    rng = rng or random.Random(0)
    if strategies is None and not explicit:
        strategies = choose_strategies(con, unit, module, rng, count=1)
    if strategies and "replay_stored" in strategies:
        replay = _stored_replay(con, unit, parent, budget)
        if replay.get("results"):
            return replay
        strategies = [s for s in strategies if s != "replay_stored"] or None
    if any(s.startswith("local_") for s in strategies or []) or not strategies:
        return _local_measure(unit, parent, budget, rng)
    from handlers.permute import permute_run  # noqa: PLC0415
    flags = _jload(parent.get("flags"), [])
    out = permute_run(unit, parent["path"], strategies=strategies,
                      compilers=[parent.get("compiler")] if parent.get("compiler") else None,
                      flags_sets=[flags] if flags else None, jobs=1, budget=max(2, budget))
    if int(out.get("trials") or 0) == 0:
        # The chosen names produced no variant for THIS body.  The local transforms
        # are the guaranteed non-empty fallback; the rejection ledger records which
        # names were empty so the operator prior learns from it.
        fallback = _local_measure(unit, parent, budget, rng)
        fallback["strategies"] = list(strategies or []) + fallback["strategies"]
        fallback["empty_registered"] = list(strategies or [])
        return fallback
    return out


def _measure_one(unit: str, src: str, compiler, flags) -> dict:
    """The same single-body measurement path the factory uses; no tree build."""
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    import body_report as BR  # noqa: PLC0415
    out = prepare_candidate(unit, src, compiler, flags or None, "")
    if not out.get("built"):
        return {"built": False, "error": (out.get("error") or "")[-600:], "src": src}
    metrics = BR.metrics(Path(out["obj"]), Path(out["retail"]))
    try:
        text = Path(src).read_text(errors="replace")
    except OSError:
        text = ""
    return {"built": True, "src": src, "obj": out["obj"], "retail": out["retail"],
            "compiler": out.get("compiler"), "flags": out.get("flags"),
            "size_equal": metrics["size_equal"], "size": metrics["size"],
            "seq_exact": metrics["seq_exact"], "folded_exact": metrics["folded_exact"],
            "multiset_equal": metrics.get("multiset_equal"),
            "asm_block": 1 if re.search(r"^\s*(?:asm|__asm)\b", text, re.M) else 0,
            "ok": bool((out.get("score") or {}).get("ok")),
            "pct": (out.get("score") or {}).get("text_pct"),
            "verdict": (out.get("score") or {}).get("verdict", "")}


# ------------------------------------------------------------------ publishing

def _operator_effect(con, operator: str, scope: str, improved: bool, exact: bool,
                     delta: float) -> None:
    con.execute(
        "INSERT INTO monkey_operator_effect(operator, scope, tries, improved, exact, "
        "adopted, mean_delta, total_delta, last_ts) VALUES (?,?,?,?,?,0,?,?,?) "
        "ON CONFLICT(operator, scope) DO UPDATE SET "
        "tries=monkey_operator_effect.tries+excluded.tries, "
        "improved=monkey_operator_effect.improved+excluded.improved, "
        "exact=monkey_operator_effect.exact+excluded.exact, "
        "total_delta=monkey_operator_effect.total_delta+excluded.total_delta, "
        "last_ts=excluded.last_ts",
        (operator, scope, 1, 1 if improved else 0, 1 if exact else 0,
         delta, delta, _now()))
    con.execute("UPDATE monkey_operator_effect SET mean_delta = "
                "CASE WHEN tries>0 THEN total_delta/tries ELSE 0 END "
                "WHERE operator=? AND scope=?", (operator, scope))


def _publish(con, run_id: int, unit: str, parent: dict, child: dict, child_text: str,
             child_tuple: list, child_ok: bool, operator: str, mutation: dict,
             seed: int | None, cost_s: float, source: str) -> dict:
    module, name = _split(unit)
    now = _now()
    child_sha = _sha(child_text)
    parent_sha = parent.get("sha1") or ""
    suffix = Path(parent.get("path") or "x.c").suffix or ".c"
    dest = MONKEY / str(run_id) / module / f"{name}{suffix}"
    dest.parent.mkdir(parents=True, exist_ok=True)
    dest.write_text(child_text)
    dest_rel = _relative(dest)
    # The body store is the acquisition path the factory already reads.
    try:
        import cand_store  # noqa: PLC0415
        cand_store.save(unit, child_text, compiler=child.get("compiler") or "",
                        flags=child.get("flags") or [], pct=max(1.0, min(99.0,
                                                                       child_tuple[3] + 0.5)),
                        conn=con, suffix=suffix)
    except Exception:  # noqa: BLE001 - the candidate row below is still the claim
        pass
    # A candidate row under a monkey wave is what guarantees the next factory pass
    # sees the body in its prior-wave acquisition.  It is NOT marked installable:
    # the independent factory must re-measure and pass its own verdict first.
    con.execute(
        "INSERT OR REPLACE INTO candidate("
        "wave, unit, module, name, unit_status, path, sha1, suffix, compiler, flags, post, "
        "built, size_equal, multiset_equal, seq_exact, folded_exact, positional_pct, "
        "residual_blocks, installable, not_installable, residual_json, residual_class, "
        "blocker, asm_block, tu_cluster, tu_members, tu_ready, next_lever, source_kind, "
        "trials, cost_s, stale, inputs_epoch, ts) "
        "VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
        (f"monkey_{run_id}", unit, module, name, parent.get("unit_status") or "",
         dest_rel, child_sha, suffix, child.get("compiler") or "",
         json.dumps(child.get("flags") or []), "", 1,
         child_tuple[0], child_tuple[1], child_tuple[2], child_tuple[3],
         child.get("pct"), None, 0,
         json.dumps(["monkey result pending independent factory verification"]
                    if child_ok else [child.get("verdict") or "monkey child"]),
         "{}", "", "monkey", 0, parent.get("tu_cluster"),
         int(parent.get("tu_members") or 0), int(parent.get("tu_ready") or 0),
         operator, f"monkey:{operator}", 1, cost_s, 1, now, now))
    # Measurements the factory's priors already read.
    try:
        con.execute(
            "INSERT INTO body_measure(unit, sha1, compiler, flags, post, pct, size_cand, "
            "size_retail, size_equal, seq_exact, folded_exact, multiset_equal, classes, "
            "ts, tool) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
            (unit, child_sha, child.get("compiler") or "",
             json.dumps(child.get("flags") or []), "", _f(child.get("pct")),
             child.get("size"), parent.get("text_size") or parent.get("size_retail"),
             child_tuple[0], child_tuple[2], child_tuple[3], child_tuple[1], "[]",
             now, "monkey"))
    except sqlite3.Error:
        pass
    # The finding wakes factory_loop's watermark and reopens the unit even if the
    # stale flag is cleared by another writer.
    claim = (f"MONKEY IMPROVED {unit}: {_tuple_of(parent)} -> {child_tuple} via {operator}"
             + (" (exact; pending factory verification)" if child_ok else ""))
    evidence = (f"parent {parent_sha} -> child {child_sha}; body {dest_rel}; "
                f"mutation {json.dumps(mutation, default=str)[:300]}; seed {seed}; "
                f"run {run_id}; measured through prepare_candidate, not a tree build")
    try:
        con.execute(
            "INSERT INTO finding_unit(ts, module, unit, klass, off, topic, claim, evidence, "
            "confidence, recipe, source, wave, author) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)",
            (now, module, name, "recipe", None, f"{unit}-monkey", claim, evidence,
             "high" if child_ok else "medium", operator, dest_rel,
             f"monkey_{run_id}", "mcp:monkey"))
        con.execute("INSERT INTO finding(ts, topic, claim, evidence, confidence) "
                    "VALUES (?,?,?,?,?)", (now, f"{unit}-monkey", claim, evidence,
                                           "high" if child_ok else "medium"))
    except sqlite3.Error:
        pass
    # The only write to the factory's own table: mark its newest row stale.  The
    # factory's select_units treats that as "inputs changed, search it again".
    try:
        con.execute(
            "UPDATE candidate SET stale=1 WHERE rowid=("
            "  SELECT rowid FROM candidate WHERE unit=? AND wave<>? "
            "  ORDER BY ts DESC LIMIT 1)", (unit, f"monkey_{run_id}"))
    except sqlite3.Error:
        pass
    mutation_hash = _sha(json.dumps(mutation, sort_keys=True, default=str) +
                         parent_sha + child_sha)[:20]
    con.execute(
        "INSERT INTO monkey_result(run_id, ts, unit, parent_sha, child_sha, mutation_hash, "
        "parent_tuple, child_tuple, parent_installable, child_installable, accepted, "
        "adopted, superseded, operator, scope, mutation, seed, src_path, compiler, flags, "
        "post, cost_s, reason) "
        "VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?) "
        "ON CONFLICT(unit, parent_sha, mutation_hash) DO UPDATE SET "
        "run_id=excluded.run_id, ts=excluded.ts, child_sha=excluded.child_sha, "
        "parent_tuple=excluded.parent_tuple, child_tuple=excluded.child_tuple, "
        "child_installable=excluded.child_installable, accepted=excluded.accepted, "
        "operator=excluded.operator, mutation=excluded.mutation, seed=excluded.seed, "
        "src_path=excluded.src_path, compiler=excluded.compiler, flags=excluded.flags, "
        "cost_s=excluded.cost_s, reason=excluded.reason",
        (run_id, now, unit, parent_sha, child_sha, mutation_hash,
         json.dumps(_tuple_of(parent)), json.dumps(child_tuple),
         1 if parent.get("installable") else 0, 1 if child_ok else 0, 1,
         0, 0, operator, module, json.dumps(mutation, default=str), seed,
         dest_rel, child.get("compiler") or "", json.dumps(child.get("flags") or []),
         "", cost_s, "strict improvement"))
    con.commit()
    _operator_effect(con, operator, module, True, child_ok,
                     child_tuple[3] - _tuple_of(parent)[3])
    con.commit()
    return {"published": True, "unit": unit, "parent_sha": parent_sha,
            "child_sha": child_sha, "path": dest_rel, "tuple": child_tuple,
            "exact": child_ok, "operator": operator}


def _record_rejection(con, run_id: int, unit: str, parent: dict, result: dict | None,
                      operator: str, mutation: dict, seed: int | None,
                      cost_s: float, reason: str) -> dict:
    module, _ = _split(unit)
    parent_sha = parent.get("sha1") or ""
    child_sha = ""
    child_tuple = [0, 0, -1.0, -1.0]
    if result:
        child_sha = result.get("_sha") or ""
        child_tuple = result.get("_tuple") or _result_tuple(result)
    mutation_hash = _sha(json.dumps(mutation, sort_keys=True, default=str) +
                         parent_sha + child_sha + reason)[:20]
    con.execute(
        "INSERT INTO monkey_result(run_id, ts, unit, parent_sha, child_sha, mutation_hash, "
        "parent_tuple, child_tuple, parent_installable, child_installable, accepted, "
        "adopted, superseded, operator, scope, mutation, seed, src_path, compiler, flags, "
        "post, cost_s, reason) "
        "VALUES (?,?,?,?,?,?,?,?,?,?,0,0,0,?,?,?,?,?,?,?,?,?,?) "
        "ON CONFLICT(unit, parent_sha, mutation_hash) DO UPDATE SET ts=excluded.ts, "
        "run_id=excluded.run_id, reason=excluded.reason, cost_s=excluded.cost_s",
        (run_id, _now(), unit, parent_sha, child_sha, mutation_hash,
         json.dumps(_tuple_of(parent)), json.dumps(child_tuple),
         1 if parent.get("installable") else 0, 0,
         operator, module, json.dumps(mutation, default=str), seed,
         result.get("src") if result else None, result.get("compiler") if result else None,
         json.dumps(result.get("flags") or []) if result else "[]", "", cost_s, reason[:500]))
    con.commit()
    _operator_effect(con, operator, module, False, False, 0.0)
    con.commit()
    return {"published": False, "unit": unit, "reason": reason, "operator": operator}


# ------------------------------------------------------------------ reconcile

def _factory_adoption(con, unit: str, child_sha: str, since: float):
    """A non-monkey candidate row with the same body, written after the result."""
    return con.execute(
        "SELECT wave, ts FROM candidate WHERE unit=? AND sha1=? "
        "AND wave NOT LIKE 'monkey%' AND ts>=? ORDER BY ts LIMIT 1",
        (unit, child_sha, since)).fetchone()


def _factory_swept_after(con, unit: str, since: float, child_sha: str):
    """A non-monkey body for the unit persisted after the monkey result.

    This is the REJECTION signal.  `best_candidate` is the wrong test: it ranks bodies by
    the tuple, so the monkey child can remain "best" even after the factory measured its own
    (different) body and refused to adopt.  The adoption test above already ran, so a later
    row with a different hash means the factory saw this unit and chose otherwise.
    """
    return con.execute(
        "SELECT wave, ts, sha1 FROM candidate WHERE unit=? AND wave NOT LIKE 'monkey%' "
        "AND ts>? AND sha1<>? ORDER BY ts DESC LIMIT 1",
        (unit, since, child_sha)).fetchone()


def _operator_adopted(con, operator: str, scope: str, delta: int) -> None:
    if not operator or not delta:
        return
    if delta > 0:
        con.execute(
            "INSERT INTO monkey_operator_effect(operator, scope, tries, improved, exact, "
            "adopted, mean_delta, total_delta, last_ts) VALUES (?,?,0,0,0,1,0,0,?) "
            "ON CONFLICT(operator, scope) DO UPDATE SET "
            "adopted=monkey_operator_effect.adopted+1, last_ts=excluded.last_ts",
            (operator, scope, _now()))
    else:
        con.execute(
            "UPDATE monkey_operator_effect SET adopted=MAX(0, adopted-1), last_ts=? "
            "WHERE operator=? AND scope=?", (_now(), operator, scope))


def _denied_units() -> set[str]:
    """Units the project refuses to pursue (deny + blacklist + build-breaking).

    The old reader walked `blacklist.json` as a dict of units, so its only key, `units`,
    became a unit named `main:units`, and the four names it lists were never blocked.  A
    monkey improvement on one of them could never be adopted.
    """
    global _DENY_CACHE
    if _DENY_CACHE is not None:
        return _DENY_CACHE
    try:
        from blocked_units import blocked_units  # noqa: PLC0415
        _DENY_CACHE = blocked_units()
    except Exception:  # noqa: BLE001 - a config read must never stop the loop
        _DENY_CACHE = set()
    return _DENY_CACHE


def _unit_closed_reason(con, unit: str) -> str | None:
    """Why a unit can no longer be factory work, or None if it still is."""
    row = con.execute("SELECT status, text_size, kind FROM unit "
                      "WHERE module||':'||name=?", (unit,)).fetchone()
    if not row:
        return "unit-missing"
    if row["status"] == "matched":
        return "unit-matched"
    if row["kind"] != "code" or int(row["text_size"] or 0) < 8:
        return "unit-data"
    if unit in _denied_units():
        return "unit-denied"
    return None


_DENY_CACHE: set[str] | None = None


def _adopted_count(con) -> int:
    """Authoritative adoption count: a non-monkey candidate row with the child body."""
    return con.execute(
        "SELECT COUNT(*) FROM monkey_result mr WHERE mr.accepted=1 AND EXISTS ("
        "  SELECT 1 FROM candidate c WHERE c.unit=mr.unit AND c.sha1=mr.child_sha "
        "  AND c.wave NOT LIKE 'monkey%' AND c.ts>=mr.ts)").fetchone()[0]


def reconcile(con, limit: int = 200) -> dict:
    """Delayed reward: did the INDEPENDENT factory persist the monkey's child?

    A monkey row is not adoption.  The factory must have written its own candidate
    row (`wave NOT LIKE 'monkey%'`) with the same body hash at or after the monkey
    result.  This also repairs rows the old self-adopting rule already marked.
    """
    rows = [dict(r) for r in con.execute(
        "SELECT * FROM monkey_result WHERE accepted=1 "
        "ORDER BY (adopted=0 AND superseded=0) DESC, ts DESC LIMIT ?",
        (max(1, limit),))]
    adopted = corrected = superseded = pending = 0
    for row in rows:
        factory = _factory_adoption(con, row["unit"], row["child_sha"], _f(row["ts"]))
        if factory:
            if not row.get("adopted"):
                con.execute("UPDATE monkey_result SET adopted=1, adopted_ts=?, "
                            "superseded=0 WHERE id=?", (_f(factory["ts"]), row["id"]))
                _operator_adopted(con, row.get("operator") or "",
                                  row.get("scope") or "", +1)
                adopted += 1
            else:
                con.execute("UPDATE monkey_result SET adopted_ts=COALESCE(adopted_ts,?), "
                            "superseded=0 WHERE id=?", (_f(factory["ts"]), row["id"]))
            continue
        # No factory row: the monkey row alone never counts as acceptance.
        closed = _unit_closed_reason(con, row["unit"])
        if closed:
            # The unit closed (or is denied/data-only) while the result sat in the queue.
            if row.get("adopted"):
                _operator_adopted(con, row.get("operator") or "",
                                  row.get("scope") or "", -1)
                corrected += 1
            con.execute("UPDATE monkey_result SET adopted=0, adopted_ts=NULL, "
                        "superseded=1 WHERE id=?", (row["id"],))
            superseded += 1
            continue
        if row.get("adopted"):
            con.execute("UPDATE monkey_result SET adopted=0, adopted_ts=NULL WHERE id=?",
                        (row["id"],))
            _operator_adopted(con, row.get("operator") or "",
                              row.get("scope") or "", -1)
            corrected += 1
        # The factory independently swept the unit after this result and persisted a
        # DIFFERENT body.  That is a rejection, whatever `best_candidate` prefers: keying
        # this on best_candidate left an improvement pending forever when the factory's
        # body won the tuple order but was not the monkey child (main:fn_801D1E14).
        swept = _factory_swept_after(con, row["unit"], _f(row["ts"]),
                                     row["child_sha"] or "")
        if swept:
            con.execute("UPDATE monkey_result SET superseded=1 WHERE id=?", (row["id"],))
            superseded += 1
        else:
            con.execute("UPDATE monkey_result SET superseded=0 WHERE id=?", (row["id"],))
            pending += 1
    con.commit()
    total = _adopted_count(con)
    return {"checked": len(rows), "adopted": adopted, "corrected": corrected,
            "superseded": superseded, "pending": pending, "total_adopted": total}


# ------------------------------------------------------------------ one run

def _queue_state(con, unit: str, **fields) -> None:
    if not fields:
        return
    sets = ", ".join(f"{k}=?" for k in fields)
    con.execute(f"UPDATE monkey_queue SET {sets} WHERE unit=?",
                (*fields.values(), unit))
    con.commit()


def run_once(units: int = 2, budget: int = 4, seed: int | None = None,
             module: str | None = None, dry_run: bool = False,
             strategies: list[str] | None = None, run_reconcile: bool = True,
             allow_empty: bool = False, unit: str | None = None,
             workers: int = 1, worker: int = 0, order: str = "worst") -> dict:
    """Measure one bounded monkey turn.  Never installs, lands or builds."""
    started = _now()
    seed = int(seed if seed is not None else time.time_ns() & 0xFFFFFFFF)
    rng = random.Random(seed)
    con = connect()
    try:
        # A run killed mid-flight (a restarted pool) must not sit "running" forever: it
        # hides real throughput and pollutes every rate computed from monkey_run.
        try:
            con.execute("UPDATE monkey_run SET status='stale' WHERE status='running' "
                        "AND ts < ?", (_now() - 900,))
            con.commit()
        except sqlite3.Error:
            pass
        queue = refresh_queue(con, limit=max(1, units), module=module,
                              workers=workers, worker=worker, order=order)
        if unit:
            row = con.execute("SELECT status FROM unit WHERE module=? AND name=?",
                              _split(unit)).fetchone()
            allowed = bool(row and row["status"] != "matched" and not _live_claim(con, unit))
            parent = _parent_row(con, unit) if allowed else None
            if parent:
                queue = [{"unit": unit, "module": _split(unit)[0],
                          "parent_sha": parent.get("sha1"), "priority": _priority(parent),
                          "reason": "explicit", "attempts": 0, "improvements": 0,
                          "state": "open", "text_size": parent.get("text_size")}]
            else:
                queue = []
        if not queue:
            # Say WHY, with counts.  "no candidate body to monkey-fy" was printed while
            # 1,356 eligible bodies sat in the queue, because the real blockers were stale
            # leases and per-unit cooldowns - a message that sends the reader to the wrong
            # place is worse than no message.
            why = _queue_diagnostic(con)
            _heartbeat(con, "idle", None, "no unit selectable: " + json.dumps(why))
            return {"tool": "monkey_factory", "status": "idle", "seed": seed,
                    "queue": 0, "why": why,
                    "state": window_state(con),
                    "note": ("no unit selectable right now; see `why` "
                             "(cooldown, stale lease, claim, window or shard)")}
        if dry_run:
            return {"tool": "monkey_factory", "status": "dry-run", "seed": seed,
                    "queue": queue[:units], "results": []}
        if not acquire_lock(worker):
            return {"tool": "monkey_factory", "status": "locked", "seed": seed,
                    "error": f"another monkey run holds worker {worker}'s lock"}
        cur = con.execute(
            "INSERT INTO monkey_run(ts, seed, units, status) VALUES (?,?,?,?)",
            (started, seed, min(len(queue), units), "running"))
        run_id = int(cur.lastrowid)
        con.commit()
        _heartbeat(con, "running", run_id, f"seed={seed} units={len(queue[:units])}")
        results = []
        compiles = 0
        improved = exact = 0
        try:
            with _Guard():
                for item in queue[:max(1, units)]:
                    unit = item["unit"]
                    parent = _parent_row(con, unit)
                    if not parent or not parent.get("path"):
                        _queue_state(con, unit, state="done", last_ts=_now())
                        continue
                    if not (ROOT / parent["path"]).is_file():
                        _queue_state(con, unit, state="done", last_ts=_now())
                        continue
                    _queue_state(con, unit, state="running", last_ts=_now(),
                                 next_ts=_now() + LEASE_SECONDS)
                    _progress(con, run_id, unit, "select",
                              parent_sha=parent.get("sha1") or "",
                              body_path=parent.get("path") or "",
                              tuple_value=_tuple_of(parent))
                    chosen = choose_strategies(con, unit, item.get("module") or
                                               _split(unit)[0], rng, count=1,
                                               explicit=strategies)
                    _progress(con, run_id, unit, "measure", operator=",".join(chosen),
                              parent_sha=parent.get("sha1") or "",
                              body_path=parent.get("path") or "",
                              tuple_value=_tuple_of(parent),
                              detail=f"budget={budget}")
                    t0 = _now()
                    try:
                        out = measure_parent(con, unit, parent, budget, chosen,
                                             explicit=bool(strategies), rng=rng)
                    except Exception as exc:  # noqa: BLE001 - one unit must not stop a run
                        _progress(con, run_id, unit, "reject", operator=",".join(chosen),
                                  parent_sha=parent.get("sha1") or "",
                                  body_path=parent.get("path") or "",
                                  tuple_value=_tuple_of(parent),
                                  detail=f"measure failed: {type(exc).__name__}: {exc}")
                        _record_rejection(con, run_id, unit, parent, None,
                                          ",".join(chosen), {"strategies": chosen},
                                          seed, _now() - t0,
                                          f"measure failed: {type(exc).__name__}: {exc}")
                        _queue_state(con, unit, attempts=int(item.get("attempts") or 0) + 1,
                                     state="open", last_ts=_now(),
                                     next_ts=_now() + 60)
                        results.append({"unit": unit, "error": str(exc)[:300]})
                        continue
                    compiles += int(out.get("trials") or 0) + 1
                    _progress(con, run_id, unit, "compare", operator=",".join(chosen),
                              parent_sha=parent.get("sha1") or "",
                              body_path=parent.get("path") or "",
                              tuple_value=_tuple_of(parent),
                              detail=f"trials={out.get('trials')}")
                    child = _pick_result(out.get("results") or [], parent)
                    if child is None:
                        _progress(con, run_id, unit, "reject", operator=",".join(chosen),
                                  parent_sha=parent.get("sha1") or "",
                                  body_path=parent.get("path") or "",
                                  tuple_value=_tuple_of(parent),
                                  detail="no strictly better child")
                        _record_rejection(con, run_id, unit, parent, None,
                                          ",".join(chosen),
                                          {"strategies": chosen,
                                           "trials": out.get("trials")},
                                          seed, _now() - t0,
                                          "no strictly better child")
                        attempts = int(item.get("attempts") or 0) + 1
                        _queue_state(con, unit, attempts=attempts,
                                     state="done" if attempts >= MAX_ATTEMPTS else "open",
                                     last_ts=_now(),
                                     next_ts=_now() + 60 if attempts < MAX_ATTEMPTS else 0)
                        results.append({"unit": unit, "published": False,
                                        "reason": "no strictly better child",
                                        "operator": chosen})
                        continue
                    child_path = ROOT / child["src"]
                    if not child_path.is_file():
                        _record_rejection(con, run_id, unit, parent, child,
                                          ",".join(chosen), {"strategies": chosen}, seed,
                                          _now() - t0, "child source disappeared")
                        continue
                    child_text = child_path.read_text(errors="replace")
                    if _sha(child_text) == (parent.get("sha1") or ""):
                        _record_rejection(con, run_id, unit, parent, child,
                                          ",".join(chosen), {"strategies": chosen}, seed,
                                          _now() - t0, "child is the parent body")
                        continue
                    child_tuple = child.get("_tuple") or _result_tuple(child)
                    pub = _publish(con, run_id, unit, parent, child, child_text,
                                   child_tuple, bool(child.get("_ok")),
                                   ",".join(chosen),
                                   {"strategies": chosen, "trials": out.get("trials")},
                                   seed, _now() - t0, child["src"])
                    _progress(con, run_id, unit, "publish", operator=",".join(chosen),
                              parent_sha=parent.get("sha1") or "",
                              child_sha=pub["child_sha"], body_path=pub["path"],
                              tuple_value=child_tuple,
                              detail=f"exact={bool(pub.get('exact'))}")
                    improved += 1
                    exact += 1 if pub.get("exact") else 0
                    _queue_state(con, unit, parent_sha=pub["child_sha"],
                                 attempts=int(item.get("attempts") or 0) + 1,
                                 improvements=int(item.get("improvements") or 0) + 1,
                                 state="done" if pub.get("exact") else "open",
                                 last_ts=_now(), next_ts=_now() + 120)
                    results.append(pub)
            rec = reconcile(con) if run_reconcile else {"checked": 0, "adopted": 0}
            status = "done"
            con.execute(
                "UPDATE monkey_run SET finished=?, attempts=?, improved=?, exact=?, "
                "compiles=?, seconds=?, status=?, note=? WHERE id=?",
                (_now(), len(results), improved, exact, compiles, _now() - started,
                 status, json.dumps(rec, default=str), run_id))
            con.commit()
            _heartbeat(con, "done", run_id,
                       f"improved={improved} exact={exact} adopted={rec.get('adopted')}")
            return {"tool": "monkey_factory", "status": status, "run_id": run_id,
                    "seed": seed, "queue": len(queue), "improved": improved,
                    "exact": exact, "compiles": compiles, "results": results,
                    "reconcile": rec,
                    "seconds": round(_now() - started, 2)}
        except Exception as exc:  # noqa: BLE001
            con.execute("UPDATE monkey_run SET finished=?, status='error', note=? "
                        "WHERE id=?", (_now(), f"{type(exc).__name__}: {exc}"[:500], run_id))
            con.commit()
            _heartbeat(con, "error", run_id, f"{type(exc).__name__}: {exc}")
            return {"tool": "monkey_factory", "status": "error", "run_id": run_id,
                    "seed": seed, "error": f"{type(exc).__name__}: {exc}",
                    "seconds": round(_now() - started, 2)}
        finally:
            release_lock(worker)
    finally:
        con.close()


def loop(idle_sleep: float = 30.0, units: int = 2, budget: int = 4,
         seed: int | None = None, module: str | None = None,
         strategies: list[str] | None = None, max_runs: int | None = None,
         unit: str | None = None, while_factory: bool = False,
         factory_max_age: float = 120.0, cycle: bool = True,
         cycle_cooldown: float = 300.0, workers: int = 1, worker: int = 0,
         order: str = "worst", standalone: bool = False) -> dict:
    """Run bounded turns forever, idling when there is no candidate body.

    With `while_factory`, stop as soon as the candidate-factory supervisor stops: the
    monkey is a companion process, not an independent permanent service.  Without it,
    the monkey keeps learning from the bodies already in the database.

    With `cycle` (the default), exhausting every queue entry re-opens the unmatched,
    unclaimed frontier after `cycle_cooldown` seconds, so the monkey keeps sweeping
    smallest-to-largest instead of stopping after one pass.
    """
    runs = 0
    last: dict = {}
    while max_runs is None or runs < max_runs:
        # `--standalone` ignores the candidate factory's heartbeat entirely: the monkey
        # works the unmatched corpus whether or not a factory pass is running.  It is a
        # peer process with its own queue, its own lock and its own ledger, so tying its
        # liveness to another supervisor's heartbeat was always a policy choice, not a
        # technical requirement.
        if while_factory and not standalone:
            state = factory_running(max_age=factory_max_age)
            if not state.get("running"):
                return {"tool": "monkey_factory", "status": "factory-stopped",
                        "runs": runs, "factory": state, "last": last}
        # A write that loses the race for the database must never kill the loop. With five lanes
        # plus the factory, refresh_queue's UPDATE raised "database is locked" and the whole monkey
        # exited - the operator then has to notice a silent death and restart it (measured twice on
        # 2026-11-11). Wait, then try again; a real error still propagates.
        try:
            last = run_once(units=units, budget=budget, seed=seed, module=module,
                            strategies=strategies, unit=unit, workers=workers,
                            worker=worker, order=order)
        except sqlite3.OperationalError as exc:
            if "locked" not in str(exc).lower() and "busy" not in str(exc).lower():
                raise
            time.sleep(max(5.0, float(idle_sleep)))
            continue
        runs += 1
        if last.get("status") == "idle":
            reopened = 0
            if cycle:
                con = connect()
                try:
                    reopened = reset_cycle(con, cooldown=cycle_cooldown, module=module)
                    con.commit()
                finally:
                    con.close()
                if reopened:
                    time.sleep(max(1.0, min(float(idle_sleep), float(cycle_cooldown))))
                    continue
            else:
                con = connect()
                try:
                    have = has_candidates(con, module=module)
                finally:
                    con.close()
                if have:
                    return {"tool": "monkey_factory", "status": "exhausted",
                            "runs": runs, "last": last,
                            "note": "one sweep finished; --cycle reopens it"}
            time.sleep(max(1.0, float(idle_sleep)))
        elif last.get("status") in ("error", "locked"):
            time.sleep(max(2.0, float(idle_sleep)))
    return {"tool": "monkey_factory", "status": "stopped", "runs": runs,
            "last": last}


# ------------------------------------------------------------------ reporting

def closures_from_monkey(con) -> dict:
    """Units whose INSTALLED source is a monkey body - the monkey's strongest KPI.

    A candidate row is a suggestion; an installed, matched unit whose source hashes to a
    monkey child is proof the mutation reached the tree.  Measured 2026-11-14: 15 units /
    7,612 B, 14 of them `replay_stored`.
    """
    import hashlib as _hl  # noqa: PLC0415
    out = {"units": 0, "bytes": 0, "examples": []}
    try:
        rows = list(con.execute(
            "SELECT r.unit, r.child_sha, u.c_path, u.text_size "
            "FROM monkey_result r JOIN unit u ON u.module||':'||u.name=r.unit "
            "WHERE r.accepted=1 AND u.status='matched'"))
    except sqlite3.Error:
        return out
    seen: set[str] = set()
    for unit, sha, cpath, size in rows:
        if unit in seen or not cpath:
            continue
        p = Path(cpath) if Path(cpath).is_absolute() else ROOT / cpath
        try:
            if _hl.sha1(p.read_bytes()).hexdigest() != sha:
                continue
        except OSError:
            continue
        seen.add(unit)
        out["units"] += 1
        out["bytes"] += int(size or 0)
        if len(out["examples"]) < 8:
            out["examples"].append(unit)
    return out


def status() -> dict:
    con = connect()
    try:
        beat = con.execute("SELECT * FROM monkey_heartbeat ORDER BY ts DESC LIMIT 1").fetchone()
        run = con.execute("SELECT * FROM monkey_run ORDER BY ts DESC LIMIT 1").fetchone()
        open_q = con.execute("SELECT COUNT(*) FROM monkey_queue WHERE state='open'").fetchone()[0]
        q = con.execute("SELECT COUNT(*) FROM monkey_queue").fetchone()[0]
        res = con.execute("SELECT COUNT(*), COALESCE(SUM(accepted),0) "
                          "FROM monkey_result").fetchone()
        adopted = _adopted_count(con)
        # DURABLE adoption is the honest number: an accepted body that is STILL the unit's
        # best.  Measured 2026-11-14: 218 of 1,230 accepted (17.7%), against 895 'adopted'
        # - most adoptions are later beaten by the factory or the repair pass.
        durable = con.execute(
            "SELECT COUNT(*) FROM monkey_result r JOIN best_candidate b ON b.unit=r.unit "
            "WHERE r.accepted=1 AND b.sha1=r.child_sha").fetchone()[0]
        lock = LOCK.is_file()
        return {"tool": "monkey_factory", "status": "ok", "lock": lock,
                "heartbeat": dict(beat) if beat else None,
                "last_run": dict(run) if run else None,
                "window": window_state(con),
                "queue_open": open_q, "queue_total": q,
                "factory": factory_running(),
                "results": {"rows": res[0], "accepted": res[1], "adopted": adopted,
                            "durable_still_best": durable,
                            "durable_rate": (round(durable / res[1], 4)
                                             if res[1] else 0.0),
                            "closures": closures_from_monkey(con),
                            "policy": {"replay_share": round(_replay_share(con), 3),
                                       "retired_operators": sorted(_retired_operators(con))}}, 
                "next": ("running" if lock else
                         "idle; start with --loop or --once" if not run else "stopped"),
                }
    finally:
        con.close()


def report(run_id: int | None = None, limit: int = 20) -> dict:
    con = connect()
    try:
        if run_id is None:
            row = con.execute("SELECT * FROM monkey_run ORDER BY ts DESC LIMIT 1").fetchone()
            run_id = row["id"] if row else None
        runs = [dict(r) for r in con.execute(
            "SELECT * FROM monkey_run ORDER BY ts DESC LIMIT ?", (max(1, limit),))]
        results = [dict(r) for r in con.execute(
            "SELECT * FROM monkey_result WHERE run_id=? ORDER BY accepted DESC, ts DESC "
            "LIMIT ?", (run_id, max(1, limit * 5)))] if run_id else []
        for item in results:
            factory = _factory_adoption(con, item["unit"], item["child_sha"],
                                        _f(item["ts"]))
            unit_row = con.execute("SELECT status FROM unit WHERE module||':'||name=?",
                                   (item["unit"],)).fetchone()
            item["unit_status"] = unit_row["status"] if unit_row else None
            item["unit_closed"] = _unit_closed_reason(con, item["unit"])
            item["factory_adopted"] = bool(factory)
            item["adopted"] = 1 if factory else 0
            if factory:
                item["adopted_state"] = "factory-candidate"
            elif item["unit_closed"]:
                item["adopted_state"] = item["unit_closed"]
            elif item.get("superseded"):
                item["adopted_state"] = "superseded"
            elif item.get("accepted"):
                item["adopted_state"] = "pending"
        ops = [dict(r) for r in con.execute(
            "SELECT * FROM monkey_operator_effect ORDER BY (improved+1.0)/(tries+2.0) DESC, "
            "tries DESC LIMIT ?", (max(1, limit),))]
        adopted = _adopted_count(con)
        accepted = con.execute("SELECT COUNT(*) FROM monkey_result WHERE accepted=1").fetchone()[0]
        durable = con.execute(
            "SELECT COUNT(*) FROM monkey_result r JOIN best_candidate b ON b.unit=r.unit "
            "WHERE r.accepted=1 AND b.sha1=r.child_sha").fetchone()[0]
        return {"tool": "monkey_factory", "run_id": run_id, "runs": runs,
                "durable": {"accepted": accepted, "adopted": adopted,
                            "still_best": durable,
                            "rate": round(durable / accepted, 4) if accepted else 0.0},
                "closures": closures_from_monkey(con),
                "results": results, "operators": ops,
                "precision": {"accepted": accepted, "adopted": adopted,
                              "rate": round(adopted / accepted, 3) if accepted else None},
                "next": ("an adopted result is one the independent factory wrote as its "
                         "own candidate row with the same body hash; accepted-but-not-"
                         "adopted is pending")}
    finally:
        con.close()


# ------------------------------------------------------------------ self test

def _insert_synthetic_candidate(con, unit: str, path: str, sha: str, text_size: int = 64,
                                wave: str = "__monkey_selftest__",
                                tuple_value=(1, 0, 80.0, 75.0)) -> None:
    module, name = _split(unit)
    con.execute("INSERT OR IGNORE INTO unit(name, module, kind, text_size, data_size, "
                "functions, status) VALUES (?,?,?,?,?,?,?)",
                (name, module, "code", max(8, int(text_size or 8)), 0, 1, "asm"))
    con.execute(
        "INSERT OR REPLACE INTO candidate(wave, unit, module, name, unit_status, path, sha1, "
        "suffix, compiler, flags, post, built, size_equal, multiset_equal, seq_exact, "
        "folded_exact, positional_pct, residual_blocks, installable, not_installable, "
        "residual_json, residual_class, blocker, asm_block, tu_cluster, tu_members, tu_ready, "
        "next_lever, source_kind, trials, cost_s, stale, inputs_epoch, ts) "
        "VALUES (?,?,?,?,?,?,?,?,?,?,?,1,?,?,?,?,?,2,0,"
        "'[]','{}','register-home','text',0,NULL,0,0,'','stored',1,0.1,0,0,?)",
        (wave, unit, module, name, "asm", path, sha, ".c", "GC/2.6",
         json.dumps(["-O4,p"]), "", tuple_value[0], tuple_value[1], tuple_value[2],
         tuple_value[3], tuple_value[2], _now()))
    con.commit()


def contract_test() -> list[str]:
    """Prove the publication/learning contract on a disposable database."""
    failures: list[str] = []
    old_path = db.DB_PATH
    tmp = ROOT / "scratch" / "monkey" / "selftest.db"
    tmp.parent.mkdir(parents=True, exist_ok=True)
    tmp.unlink(missing_ok=True)
    db.DB_PATH = tmp
    db._SCHEMA_READY.discard(str(tmp))
    con = None
    try:
        con = connect()
        # 1. The shared view exists and prefers real bodies.
        con.execute("SELECT 1 FROM best_candidate LIMIT 1")
        unit = "main:__monkey_selftest__"
        parent_text = "void fn(void) { u32 a; u32 b; a = 1; b = 2; }\n"
        parent_path = ROOT / "scratch" / "monkey" / "selftest_parent.c"
        parent_path.write_text(parent_text)
        parent_sha = _sha(parent_text)
        _insert_synthetic_candidate(con, unit, _relative(parent_path), parent_sha, 64)
        parent = _parent_row(con, unit)
        if not parent or parent.get("sha1") != parent_sha:
            failures.append("best_candidate did not return the synthetic parent")
        # 2. A strict improvement publishes every shared signal.
        child_text = "void fn(void) { u32 b; u32 a; a = 1; b = 2; }\n"
        child = {"compiler": "GC/2.6", "flags": ["-O4,p"], "pct": 81.0, "size": 64,
                 "seq_exact": 82.0, "folded_exact": 78.0, "ok": False,
                 "verdict": "2 bad words"}
        child_tuple = [1, 0, 82.0, 78.0]
        pub = _publish(con, 999, unit, parent, child, child_text, child_tuple, False,
                       "decl_order", {"strategies": ["decl_order"]}, 7, 0.2,
                       _relative(parent_path))
        if not pub.get("published"):
            failures.append("publish returned not-published")
        for table, sql, args in (
                ("w_cand_src", "SELECT COUNT(*) FROM w_cand_src WHERE unit=? AND sha1=?",
                 (unit, _sha(child_text))),
                ("candidate", "SELECT COUNT(*) FROM candidate WHERE unit=? AND wave='monkey_999'",
                 (unit,)),
                ("monkey_result", "SELECT COUNT(*) FROM monkey_result WHERE unit=? AND accepted=1",
                 (unit,)),
                ("finding_unit", "SELECT COUNT(*) FROM finding_unit WHERE unit=? AND author='mcp:monkey'",
                 ("__monkey_selftest__",)),
                ("monkey_operator_effect", "SELECT COUNT(*) FROM monkey_operator_effect "
                                           "WHERE operator='decl_order' AND improved>0", ())):
            if not con.execute(sql, args).fetchone()[0]:
                failures.append(f"publish did not write {table}")
        row = con.execute("SELECT installable, stale FROM candidate WHERE wave='monkey_999'"
                          ).fetchone()
        if row and (row["installable"] or not row["stale"]):
            failures.append("monkey candidate must be non-installable and stale")
        # 3. A worse child is not better.
        worse = {"size_equal": 0, "multiset_equal": 0, "seq_exact": 10.0,
                 "folded_exact": 10.0, "ok": False, "asm_block": False}
        if _better(worse, parent):
            failures.append("a worse child compared as better")
        if not _better({"size_equal": 1, "multiset_equal": 0, "seq_exact": 82.0,
                        "folded_exact": 78.0, "ok": False, "asm_block": False}, parent):
            failures.append("a strict child compared as not better")
        # 4. A monkey row alone is NOT adoption; a non-monkey factory row is.
        rec = reconcile(con, limit=10)
        if rec.get("adopted"):
            failures.append("the monkey row adopted itself")
        if not rec.get("pending"):
            failures.append("the monkey-only result was not pending")
        _insert_synthetic_candidate(con, unit, pub.get("path") or _relative(parent_path),
                                    pub.get("child_sha") or _sha(child_text),
                                    wave="__factory_selftest__",
                                    tuple_value=child_tuple)
        rec = reconcile(con, limit=10)
        if not rec.get("adopted"):
            failures.append("reconcile did not adopt after a factory row appeared")
        # 5. Guard: a build is refused, a single-body compile is not.
        try:
            check_command(["ninja", "-C", "build"])
            failures.append("the build guard allowed ninja")
        except RuntimeError:
            pass
        try:
            check_command(["mwcc", "file.c"])
        except RuntimeError:
            failures.append("the build guard refused mwcc")
        # 6. Write guard refuses src, allows scratch.
        install_write_guard()
        global _WRITE_GUARD_ACTIVE
        _WRITE_GUARD_ACTIVE = True
        try:
            try:
                (ROOT / "src" / "__monkey_guard__.c").write_text("x")
                failures.append("the write guard allowed a src write")
                (ROOT / "src" / "__monkey_guard__.c").unlink(missing_ok=True)
            except RuntimeError:
                pass
            (ROOT / "scratch" / "monkey" / "__guard_ok__.c").write_text("x")
            (ROOT / "scratch" / "monkey" / "__guard_ok__.c").unlink(missing_ok=True)
        finally:
            _WRITE_GUARD_ACTIVE = False
        # 7. The engine has no candidate-factory dependency.
        source = Path(__file__).read_text(errors="replace")
        if re.search(r"^\s*(?:import|from)\s+candidate_factory\b", source, re.M):
            failures.append("monkey_factory imports candidate_factory")
        factory_source = (ROOT / "tools" / "candidate_factory.py").read_text(errors="replace")
        if "monkey_factory" in factory_source:
            failures.append("candidate_factory depends on the monkey factory")
    except Exception as exc:  # noqa: BLE001
        failures.append(f"{type(exc).__name__}: {exc}")
    finally:
        if con is not None:
            con.close()
        db.DB_PATH = old_path
        tmp.unlink(missing_ok=True)
        try:
            (ROOT / "scratch" / "monkey" / "selftest_parent.c").unlink(missing_ok=True)
        except OSError:
            pass
    return failures


def selftest_report() -> dict:
    failures = contract_test()
    return {"self_test": "fail" if failures else "ok", "failures": failures}


def self_test() -> int:
    out = selftest_report()
    print(json.dumps(out, indent=1))
    return 1 if out["failures"] else 0


# ------------------------------------------------------------------ cli

def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--once", action="store_true", help="one bounded turn")
    ap.add_argument("--loop", action="store_true", help="run until stopped")
    ap.add_argument("--status", action="store_true")
    ap.add_argument("--report", nargs="?", const=0, type=int, metavar="RUN_ID")
    ap.add_argument("--reconcile", action="store_true")
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--units", type=int, default=2)
    ap.add_argument("--budget", type=int, default=4)
    ap.add_argument("--seed", type=int)
    ap.add_argument("--module")
    ap.add_argument("--unit", help="one explicit unit to monkey-fy")
    ap.add_argument("--strategies", help="comma-separated permute strategies")
    ap.add_argument("--idle-sleep", type=float, default=30.0)
    ap.add_argument("--while-factory", action="store_true",
                    help="loop only while the candidate-factory supervisor is running")
    ap.add_argument("--factory-max-age", type=float, default=120.0,
                    help="seconds a factory heartbeat counts as alive (default 120)")
    ap.add_argument("--cycle-cooldown", type=float, default=300.0,
                    help="seconds before an exhausted frontier is swept again")
    ap.add_argument("--no-cycle", action="store_true",
                    help="stop after one smallest-to-largest sweep instead of reopening it")
    ap.add_argument("--max-runs", type=int)
    ap.add_argument("--workers", type=int, default=1,
                    help="number of monkey PROCESSES sharing the frontier (sharded)")
    ap.add_argument("--worker", type=int, default=0,
                    help="this process's shard index, 0..workers-1")
    ap.add_argument("--window", type=int, metavar="N",
                    help="LOCK the monkey onto the N worst-scoring open units and exit; "
                         "every worker then hammers only that batch")
    ap.add_argument("--standalone", action="store_true",
                    help="work the unmatched corpus regardless of the candidate "
                         "factory's heartbeat (overrides --while-factory)")
    ap.add_argument("--window-clear", action="store_true",
                    help="release the locked window and return to the whole frontier")
    ap.add_argument("--window-order", choices=("worst", "best"), default="worst",
                    help="which end of the corpus to take the window from")
    ap.add_argument("--queue-order", choices=("worst", "best", "unit"), default="worst",
                    help="worst = throw variants at the lowest-scoring bodies first "
                         "(coverage); best = highest-scoring first (measured higher yield)")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv)
    strategies = [s.strip() for s in (a.strategies or "").split(",") if s.strip()] or None
    if a.self_test:
        return self_test()
    if a.window_clear or a.window:
        con = connect()
        try:
            if a.window_clear:
                n = clear_window(con)
                print(json.dumps({"window": "cleared", "released": n}, indent=1))
            if a.window:
                print(json.dumps(make_window(con, a.window, a.window_order,
                                             module=a.module), indent=1))
        finally:
            con.close()
        if not a.loop and not a.once:
            return 0
    if a.status:
        print(json.dumps(status(), indent=1, default=str))
        return 0
    if a.report is not None:
        print(json.dumps(report(a.report or None), indent=1, default=str))
        return 0
    if a.reconcile:
        con = connect()
        try:
            print(json.dumps(reconcile(con), indent=1, default=str))
        finally:
            con.close()
        return 0
    if a.loop:
        print(json.dumps(loop(idle_sleep=a.idle_sleep, units=a.units, budget=a.budget,
                              seed=a.seed, module=a.module, strategies=strategies,
                              max_runs=a.max_runs, unit=a.unit,
                              while_factory=a.while_factory,
                              factory_max_age=a.factory_max_age,
                              cycle=not a.no_cycle,
                              cycle_cooldown=a.cycle_cooldown,
                              workers=a.workers, worker=a.worker,
                              order=a.queue_order, standalone=a.standalone),
                         indent=1, default=str))
        return 0
    # --once is the default
    out = run_once(units=a.units, budget=a.budget, seed=a.seed, module=a.module,
                   dry_run=a.dry_run, strategies=strategies, unit=a.unit,
                   workers=a.workers, worker=a.worker, order=a.queue_order)
    print(json.dumps(out, indent=1, default=str))
    return 0 if out.get("status") in ("done", "idle", "dry-run") else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
