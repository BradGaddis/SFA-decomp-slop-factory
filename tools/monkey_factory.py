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
MAX_ATTEMPTS = 3
LEASE_SECONDS = 180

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


def connect() -> sqlite3.Connection:
    con = db.connect()
    db.init(con)
    db.ensure_schema(con)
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


def _progress(con, run_id: int, unit: str, stage: str, operator: str = "",
              parent_sha: str = "", child_sha: str = "", body_path: str = "",
              tuple_value=None, detail: str = "") -> None:
    """One upsert per stage for factory_watch; never allowed to break a run."""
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


def acquire_lock() -> bool:
    LOCK.parent.mkdir(parents=True, exist_ok=True)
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


def release_lock() -> None:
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


def refresh_queue(con, limit: int = 50, module: str | None = None) -> list[dict]:
    """Refresh the persistent queue from the candidate factory's best bodies."""
    where = ["u.status <> 'matched'",
             "u.kind='code'", "u.text_size>=8",
             "c.path IS NOT NULL", "c.path <> ''",
             "COALESCE(c.built,0)=1",
             "COALESCE(c.installable,0)=0", "COALESCE(c.asm_block,0)=0"]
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
    now = _now()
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
    for row in rows:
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
    q = [dict(r) for r in con.execute(
        "SELECT q.*, u.text_size FROM monkey_queue q "
        "JOIN unit u ON u.module=q.module AND u.name=substr(q.unit, instr(q.unit, ':')+1) "
        "WHERE q.state='open' AND q.attempts < ? AND (q.next_ts IS NULL OR q.next_ts<=?) "
        "  AND u.status<>'matched' "
        "  AND NOT EXISTS (SELECT 1 FROM lane_claim l WHERE l.unit=q.unit "
        "                  AND l.expires_at > ?) "
        "ORDER BY u.text_size ASC, q.priority DESC, q.unit LIMIT ?",
        (MAX_ATTEMPTS, now, now, max(1, limit)))]
    return [row for row in q if row["unit"] not in blocked]


def _parent_row(con, unit: str) -> dict | None:
    row = con.execute("SELECT * FROM best_candidate WHERE unit=?", (unit,)).fetchone()
    return dict(row) if row else None


def has_candidates(con, module: str | None = None) -> bool:
    where = ["u.status <> 'matched'", "u.kind='code'", "u.text_size>=8",
             "c.path IS NOT NULL", "c.path <> ''",
             "COALESCE(c.installable,0)=0", "COALESCE(c.asm_block,0)=0"]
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
             "COALESCE(c.installable,0)=0", "COALESCE(c.asm_block,0)=0"]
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
    if rng.random() < 0.15:
        return ["replay_stored"]
    # Always pair the best measured operator with a broad seed transform: most
    # registered names are highly specific and produce no variant for a given body,
    # while spellings/decl_order almost always produce something.  The pair is what
    # makes a bounded turn spend its budget on a real trial.
    seeds = [n for n in ("spellings", "decl_order", "array_grow4") if n in names]
    primary = names[0] if names else ""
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
    if len(names) > 2 and rng.random() < 0.25:
        picked.append(rng.choice(names[:min(20, len(names))]))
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
             allow_empty: bool = False, unit: str | None = None) -> dict:
    """Measure one bounded monkey turn.  Never installs, lands or builds."""
    started = _now()
    seed = int(seed if seed is not None else time.time_ns() & 0xFFFFFFFF)
    rng = random.Random(seed)
    con = connect()
    try:
        queue = refresh_queue(con, limit=max(1, units), module=module)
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
            _heartbeat(con, "idle", None, "no candidate body to monkey-fy")
            return {"tool": "monkey_factory", "status": "idle", "seed": seed,
                    "queue": 0, "results": [], "note":
                    "the candidate factory has not published a body with headroom"}
        if dry_run:
            return {"tool": "monkey_factory", "status": "dry-run", "seed": seed,
                    "queue": queue[:units], "results": []}
        if not acquire_lock():
            return {"tool": "monkey_factory", "status": "locked", "seed": seed,
                    "error": "another monkey run holds the lock"}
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
            release_lock()
    finally:
        con.close()


def loop(idle_sleep: float = 30.0, units: int = 2, budget: int = 4,
         seed: int | None = None, module: str | None = None,
         strategies: list[str] | None = None, max_runs: int | None = None,
         unit: str | None = None, while_factory: bool = False,
         factory_max_age: float = 120.0, cycle: bool = True,
         cycle_cooldown: float = 300.0) -> dict:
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
        if while_factory:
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
                            strategies=strategies, unit=unit)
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
        lock = LOCK.is_file()
        return {"tool": "monkey_factory", "status": "ok", "lock": lock,
                "heartbeat": dict(beat) if beat else None,
                "last_run": dict(run) if run else None,
                "queue_open": open_q, "queue_total": q,
                "factory": factory_running(),
                "results": {"rows": res[0], "accepted": res[1], "adopted": adopted},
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
        return {"tool": "monkey_factory", "run_id": run_id, "runs": runs,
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
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv)
    strategies = [s.strip() for s in (a.strategies or "").split(",") if s.strip()] or None
    if a.self_test:
        return self_test()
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
                              cycle_cooldown=a.cycle_cooldown),
                         indent=1, default=str))
        return 0
    # --once is the default
    out = run_once(units=a.units, budget=a.budget, seed=a.seed, module=a.module,
                   dry_run=a.dry_run, strategies=strategies, unit=a.unit)
    print(json.dumps(out, indent=1, default=str))
    return 0 if out.get("status") in ("done", "idle", "dry-run") else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
