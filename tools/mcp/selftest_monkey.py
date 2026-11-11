#!/usr/bin/env python3
"""Battle tests for the monkey factory's side of the co-evolution contract.

The candidate factory must not import or read monkey code.  These checks prove the
shared-database contract instead:

  * an accepted child is visible to the factory's acquisition path;
  * a stale flag reopens the unit for the factory's selection;
  * a worse child is never published;
  * a turn with no candidate body idles instead of compiling;
  * dry-run compiles nothing;
  * build/install commands are refused;
  * the full turn works with the measurement stubbed, so the test is cheap and
    does not disturb the live frontier.
"""
from __future__ import annotations

import contextlib
import json
import sqlite3
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import paths  # noqa: E402

sys.path.insert(0, str(paths.TOOLS))

ROOT = paths.ROOT
_fixtures: dict = {}


@contextlib.contextmanager
def _temp_db():
    import db  # noqa: PLC0415
    import monkey_factory as MF  # noqa: PLC0415
    old = db.DB_PATH
    old_lock = MF.LOCK
    tmp = ROOT / "scratch" / "monkey" / f"selftest_{time.time_ns()}.db"
    tmp_lock = ROOT / "scratch" / "monkey" / f"selftest_{time.time_ns()}.lock"
    tmp.parent.mkdir(parents=True, exist_ok=True)
    tmp.unlink(missing_ok=True)
    db.DB_PATH = tmp
    MF.LOCK = tmp_lock
    db._SCHEMA_READY.discard(str(tmp))
    con = MF.connect()
    try:
        yield con
    finally:
        con.close()
        db.DB_PATH = old
        MF.LOCK = old_lock
        tmp_lock.unlink(missing_ok=True)
        for suffix in ("", "-wal", "-shm"):
            Path(str(tmp) + suffix).unlink(missing_ok=True)


def _synthetic_unit(con, unit: str, tuple_value=(1, 0, 80.0, 75.0)) -> dict:
    import monkey_factory as MF  # noqa: PLC0415
    module, _, name = unit.partition(":")
    con.execute("INSERT OR REPLACE INTO unit(name, module, kind, text_size, data_size, "
                "functions, status) VALUES (?,?,?,?,?,?,?)",
                (name, module, "code", 64, 0, 1, "asm"))
    text = "void fn(void) { u32 a; u32 b; a = 1; b = 2; }\n"
    path = ROOT / "scratch" / "monkey" / f"{name}_parent.c"
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text)
    con.execute(
        "INSERT OR REPLACE INTO candidate(wave, unit, module, name, unit_status, path, sha1, "
        "suffix, compiler, flags, post, built, size_equal, multiset_equal, seq_exact, "
        "folded_exact, positional_pct, residual_blocks, installable, not_installable, "
        "residual_json, residual_class, blocker, asm_block, tu_cluster, tu_members, tu_ready, "
        "next_lever, source_kind, trials, cost_s, stale, inputs_epoch, ts) "
        "VALUES ('__monkey_parent__',?,?,?,?,?,?,?,?,?,?,1,?,?,?,?,?,2,0,'[]','{}',"
        "'register-home','text',0,NULL,0,0,'','stored',1,0.1,0,0,?)",
        (unit, module, name, "asm", str(path.relative_to(ROOT)), MF._sha(text), ".c",
         "GC/2.6", json.dumps(["-O4,p"]), "", tuple_value[0], tuple_value[1],
         tuple_value[2], tuple_value[3], tuple_value[2], MF._now()))
    con.commit()
    return {"unit": unit, "path": str(path.relative_to(ROOT)), "text": text}


def _fake_measure(child_tuple=(1, 0, 90.0, 90.0), worse=False):
    import monkey_factory as MF  # noqa: PLC0415

    def fake(con, unit, parent, budget, strategies, explicit=False, rng=None):
        text = "void fn(void) { u32 b; u32 a; a = 1; b = 2; }\n"
        path = ROOT / "scratch" / "monkey" / f"{unit.partition(':')[2]}_child.c"
        path.write_text(text)
        value = (1, 0, 10.0, 10.0) if worse else child_tuple
        return {"unit": unit, "strategies": ["fake_edit"], "trials": 1,
                "results": [{"built": True, "src": str(path.relative_to(ROOT)),
                             "label": "fake_edit", "size_equal": value[0],
                             "multiset_equal": value[1],
                             "seq_exact": value[2],
                             "folded_exact": value[3],
                             "ok": False, "pct": value[3]}]}

    return fake


def contract_passes() -> None:
    import monkey_factory as MF  # noqa: PLC0415
    failures = MF.contract_test()
    if failures:
        raise RuntimeError(f"contract_test failed: {failures[:4]}")


def no_candidate_idles() -> None:
    import monkey_factory as MF  # noqa: PLC0415
    with _temp_db():
        out = MF.run_once(units=1, budget=2, seed=1)
    if out.get("status") != "idle":
        raise RuntimeError(f"an empty database did not idle: {out.get('status')}")


def dry_run_compiles_nothing() -> None:
    import monkey_factory as MF  # noqa: PLC0415
    import handlers.lanes as L  # noqa: PLC0415
    import handlers.permute as P  # noqa: PLC0415
    real_prepare, real_permute = L.prepare_candidate, P.permute_run

    def refuse(*_a, **_k):
        raise RuntimeError("a dry run compiled")

    L.prepare_candidate = refuse
    P.permute_run = refuse
    try:
        with _temp_db() as con:
            _synthetic_unit(con, "main:__monkey_dry__")
            out = MF.run_once(units=1, budget=2, seed=1, dry_run=True)
    finally:
        L.prepare_candidate = real_prepare
        P.permute_run = real_permute
    if out.get("status") != "dry-run":
        raise RuntimeError(f"dry run status was {out.get('status')}")
    if out.get("results"):
        raise RuntimeError("a dry run produced results")


def a_better_child_is_published_and_adopted() -> None:
    import monkey_factory as MF  # noqa: PLC0415
    real = MF.measure_parent
    MF.measure_parent = _fake_measure((1, 0, 90.0, 90.0))
    try:
        with _temp_db() as con:
            unit = "main:__monkey_better__"
            _synthetic_unit(con, unit, (1, 0, 80.0, 75.0))
            out = MF.run_once(units=1, budget=2, seed=5, unit=unit,
                              strategies=["fake_edit"], run_reconcile=False)
            if out.get("status") != "done" or not out.get("improved"):
                raise RuntimeError(f"better child was not published: {out}")
            row = con.execute("SELECT * FROM candidate WHERE unit=? AND wave LIKE 'monkey_%'",
                              (unit,)).fetchone()
            if row is None:
                raise RuntimeError("no monkey candidate row")
            if row["installable"] or not row["stale"]:
                raise RuntimeError("the monkey row must be non-installable and stale")
            body = con.execute("SELECT COUNT(*) FROM w_cand_src WHERE unit=?",
                               (unit,)).fetchone()[0]
            if not body:
                raise RuntimeError("the child body is not in w_cand_src")
            finding = con.execute("SELECT COUNT(*) FROM finding_unit WHERE unit=? "
                                  "AND author='mcp:monkey'",
                                  (unit.partition(":")[2],)).fetchone()[0]
            if not finding:
                raise RuntimeError("no finding was recorded")
            result = con.execute("SELECT * FROM monkey_result WHERE unit=?",
                                 (unit,)).fetchone()
            if not result or not result["accepted"]:
                raise RuntimeError("no accepted monkey_result")
            rec = MF.reconcile(con, limit=10)
            if rec.get("adopted"):
                raise RuntimeError("a monkey-only row adopted itself")
            if not rec.get("pending"):
                raise RuntimeError("a monkey-only row was not pending")
            # The independent factory publishes its own row with the same body.
            MF._insert_synthetic_candidate(con, unit, row["path"], result["child_sha"],
                                            wave="__factory_accept__",
                                            tuple_value=(1, 0, 90.0, 90.0))
            rec = MF.reconcile(con, limit=10)
            if not rec.get("adopted"):
                raise RuntimeError("the independent factory row did not adopt the child")
            result = con.execute("SELECT * FROM monkey_result WHERE unit=?",
                                 (unit,)).fetchone()
            if not result["adopted"]:
                raise RuntimeError("monkey_result.adopted was not set")
    finally:
        MF.measure_parent = real


def a_worse_child_is_not_published() -> None:
    import monkey_factory as MF  # noqa: PLC0415
    real = MF.measure_parent
    MF.measure_parent = _fake_measure(worse=True)
    try:
        with _temp_db() as con:
            unit = "main:__monkey_worse__"
            _synthetic_unit(con, unit, (1, 0, 90.0, 90.0))
            out = MF.run_once(units=1, budget=2, seed=5, unit=unit,
                              strategies=["fake_edit"])
            if out.get("improved"):
                raise RuntimeError("a worse child was published")
            row = con.execute("SELECT COUNT(*) FROM candidate WHERE unit=? "
                              "AND wave LIKE 'monkey_%'", (unit,)).fetchone()[0]
            if row:
                raise RuntimeError("a worse child wrote a candidate row")
            result = con.execute("SELECT * FROM monkey_result WHERE unit=?",
                                 (unit,)).fetchone()
            if not result or result["accepted"]:
                raise RuntimeError("a worse child was marked accepted")
    finally:
        MF.measure_parent = real


def build_guard_refuses_install_and_build() -> None:
    import monkey_factory as MF  # noqa: PLC0415
    for cmd in (["ninja"], ["python3", "configure.py"],
                ["python3", "tools/install_units.py"],
                ["python3", "tools/integrate.py"],
                ["python3", "tools/image_proof.py"],
                ["python3", "tools/verify.py"]):
        try:
            MF.check_command(cmd)
        except RuntimeError:
            continue
        raise RuntimeError(f"guard allowed {cmd}")
    MF.check_command(["mwcc", "body.c"])


def factories_are_independent() -> None:
    monkey = (ROOT / "tools" / "monkey_factory.py").read_text(errors="replace")
    factory = (ROOT / "tools" / "candidate_factory.py").read_text(errors="replace")
    if "candidate_factory" in monkey.replace("candidate_factory.py", ""):
        # The only allowed mention is the static independence check's own string.
        if "import candidate_factory" in monkey or "from candidate_factory" in monkey:
            raise RuntimeError("monkey_factory imports candidate_factory")
    if "monkey_factory" in factory:
        raise RuntimeError("candidate_factory mentions monkey_factory")
    if "monkey_result" in factory or "monkey_queue" in factory:
        raise RuntimeError("candidate_factory reads monkey tables")


def queue_is_read_only() -> None:
    import monkey_factory as MF  # noqa: PLC0415
    con = MF.connect()
    try:
        before = con.execute("SELECT COUNT(*) FROM monkey_queue").fetchone()[0]
        MF.peek_queue(con, limit=3)
        after = con.execute("SELECT COUNT(*) FROM monkey_queue").fetchone()[0]
    finally:
        con.close()
    if before != after:
        raise RuntimeError("peek_queue wrote to the queue")


def status_and_report_shapes() -> None:
    from handlers.monkey import monkey_report, monkey_status  # noqa: PLC0415
    status = monkey_status()
    if status.get("tool") != "monkey_factory" or "queue_open" not in status:
        raise RuntimeError(f"bad status shape: {status}")
    report = monkey_report(limit=3)
    if "precision" not in report or "runs" not in report:
        raise RuntimeError(f"bad report shape: {report}")


def factory_selection_honours_the_signal() -> None:
    """The candidate factory's own code, untouched, sees a monkey stale flag."""
    import argparse  # noqa: PLC0415
    import candidate_factory as CF  # noqa: PLC0415
    with _temp_db() as con:
        stale_unit = "main:__monkey_stale__"
        fresh_unit = "main:__monkey_fresh__"
        _synthetic_unit(con, stale_unit, (0, 0, 40.0, 45.0))
        _synthetic_unit(con, fresh_unit, (0, 0, 30.0, 35.0))
        args = argparse.Namespace(status="asm", class_=None, units=None, name=None,
                                  module=None, order="size-asc", wave="__monkey_probe__",
                                  force=False, include_claimed=False, limit=1,
                                  no_reopen=False, resume=False)
        con.execute("UPDATE candidate SET stale=1 WHERE unit=?", (stale_unit,))
        con.commit()
        reopened = CF.select_units(con, args)
        if not reopened:
            raise RuntimeError("factory selected nothing after a monkey stale flag")
        first = f"{reopened[0]['module']}:{reopened[0]['name']}"
        if first != stale_unit:
            raise RuntimeError(f"the factory did not order the monkey-stale unit first: "
                               f"{first}")


def queue_only_unmatched_and_unclaimed() -> None:
    import monkey_factory as MF  # noqa: PLC0415
    with _temp_db() as con:
        open_unit = "main:__monkey_open__"
        matched_unit = "main:__monkey_matched__"
        claimed_unit = "main:__monkey_claimed__"
        _synthetic_unit(con, open_unit, (0, 0, 50.0, 55.0))
        _synthetic_unit(con, matched_unit, (0, 0, 50.0, 55.0))
        _synthetic_unit(con, claimed_unit, (0, 0, 50.0, 55.0))
        con.execute("UPDATE unit SET status='matched' WHERE name='__monkey_matched__'")
        con.execute("INSERT INTO lane_claim(unit, lane, ts, ttl, expires_at, beat, token, "
                    "fence) VALUES (?,?,?,?,?,?,?,?)",
                    (claimed_unit, "selftest", MF._now(), 600, MF._now() + 600,
                     MF._now(), "t", 1))
        con.commit()
        peeked = {r["unit"] for r in MF.peek_queue(con, limit=20)}
        queued = {r["unit"] for r in MF.refresh_queue(con, limit=20)}
    if peeked != {open_unit}:
        raise RuntimeError(f"peek_queue leaked matched/claimed units: {peeked}")
    if queued != {open_unit}:
        raise RuntimeError(f"refresh_queue leaked matched/claimed units: {queued}")


def explicit_matched_or_claimed_is_refused() -> None:
    import monkey_factory as MF  # noqa: PLC0415
    with _temp_db() as con:
        matched_unit = "main:__monkey_explicit_matched__"
        claimed_unit = "main:__monkey_explicit_claimed__"
        _synthetic_unit(con, matched_unit, (0, 0, 50.0, 55.0))
        _synthetic_unit(con, claimed_unit, (0, 0, 50.0, 55.0))
        con.execute("UPDATE unit SET status='matched' WHERE name='__monkey_explicit_matched__'")
        con.execute("INSERT INTO lane_claim(unit, lane, ts, ttl, expires_at, beat, token, "
                    "fence) VALUES (?,?,?,?,?,?,?,?)",
                    (claimed_unit, "selftest", MF._now(), 600, MF._now() + 600,
                     MF._now(), "t", 1))
        con.commit()
        for unit in (matched_unit, claimed_unit):
            out = MF.run_once(units=1, budget=2, seed=1, unit=unit,
                              strategies=["fake_edit"])
            if out.get("status") != "idle":
                raise RuntimeError(f"explicit {unit} was not refused: {out.get('status')}")


def while_factory_stops_with_the_factory() -> None:
    import monkey_factory as MF  # noqa: PLC0415
    real = MF.factory_running
    MF.factory_running = lambda **_k: {"running": False, "reason": "selftest"}
    try:
        out = MF.loop(while_factory=True, max_runs=1)
    finally:
        MF.factory_running = real
    if out.get("status") != "factory-stopped":
        raise RuntimeError(f"while_factory did not stop: {out.get('status')}")


def queue_is_smallest_first() -> None:
    import monkey_factory as MF  # noqa: PLC0415
    with _temp_db() as con:
        small = "main:__monkey_small__"
        large = "main:__monkey_large__"
        _synthetic_unit(con, small, (1, 0, 70.0, 80.0))
        _synthetic_unit(con, large, (1, 0, 90.0, 95.0))
        con.execute("UPDATE unit SET text_size=32 WHERE name='__monkey_small__'")
        con.execute("UPDATE unit SET text_size=4096 WHERE name='__monkey_large__'")
        con.commit()
        peeked = [r["unit"] for r in MF.peek_queue(con, limit=20)]
        queued = [r["unit"] for r in MF.refresh_queue(con, limit=20)]
    if peeked[:2] != [small, large]:
        raise RuntimeError(f"peek_queue is not smallest-first: {peeked}")
    if queued[:2] != [small, large]:
        raise RuntimeError(f"refresh_queue is not smallest-first: {queued}")


def reset_cycle_reopens_only_unmatched() -> None:
    import monkey_factory as MF  # noqa: PLC0415
    with _temp_db() as con:
        open_unit = "main:__monkey_cycle__"
        matched_unit = "main:__monkey_cycle_matched__"
        claimed_unit = "main:__monkey_cycle_claimed__"
        _synthetic_unit(con, open_unit, (1, 0, 70.0, 80.0))
        _synthetic_unit(con, matched_unit, (1, 0, 70.0, 80.0))
        _synthetic_unit(con, claimed_unit, (1, 0, 70.0, 80.0))
        con.execute("UPDATE unit SET status='matched' WHERE name='__monkey_cycle_matched__'")
        con.execute("INSERT INTO lane_claim(unit, lane, ts, ttl, expires_at, beat, token, "
                    "fence) VALUES (?,?,?,?,?,?,?,?)",
                    (claimed_unit, "selftest", MF._now(), 600, MF._now() + 600,
                     MF._now(), "t", 1))
        for unit in (open_unit, matched_unit, claimed_unit):
            con.execute("INSERT OR REPLACE INTO monkey_queue(unit, module, parent_sha, "
                        "priority, reason, attempts, improvements, state, last_ts, next_ts) "
                        "VALUES (?,?,?,?,?,?,?,?,?,?)",
                        (unit, "main", "x", 1.0, "test", MF.MAX_ATTEMPTS, 0, "done",
                         MF._now(), 0))
        con.commit()
        reopened = MF.reset_cycle(con, cooldown=0.0)
        con.commit()
        rows = {r["unit"]: dict(r) for r in con.execute(
            "SELECT unit, state, attempts FROM monkey_queue")}
    if rows[open_unit]["state"] != "open" or rows[open_unit]["attempts"] != 0:
        raise RuntimeError(f"reset_cycle did not reopen the open unit: {rows[open_unit]}")
    if rows[matched_unit]["state"] == "open" or rows[claimed_unit]["state"] == "open":
        raise RuntimeError("reset_cycle reopened matched/claimed units")
    if reopened < 1:
        raise RuntimeError(f"reset_cycle reported {reopened} rows")


def idle_does_not_stop_the_while_factory_loop() -> None:
    import monkey_factory as MF  # noqa: PLC0415
    real_run, real_factory = MF.run_once, MF.factory_running
    real_has = MF.has_candidates
    calls = {"n": 0}

    def fake_run(**_k):
        calls["n"] += 1
        return {"status": "idle"}

    MF.run_once = fake_run
    MF.factory_running = lambda **_k: {"running": True}
    MF.has_candidates = lambda *_a, **_k: False
    try:
        out = MF.loop(while_factory=True, cycle=False, idle_sleep=0.01, max_runs=2)
    finally:
        MF.run_once, MF.factory_running = real_run, real_factory
        MF.has_candidates = real_has
    if calls["n"] != 2:
        raise RuntimeError(f"idle stopped the companion loop after {calls['n']} turns")
    if out.get("status") != "stopped":
        raise RuntimeError(f"loop did not stop at max_runs: {out.get('status')}")


def a_matched_unit_is_not_pending() -> None:
    import monkey_factory as MF  # noqa: PLC0415
    real = MF.measure_parent
    MF.measure_parent = _fake_measure((1, 0, 90.0, 90.0))
    try:
        with _temp_db() as con:
            unit = "main:__monkey_matched_late__"
            _synthetic_unit(con, unit, (1, 0, 80.0, 75.0))
            out = MF.run_once(units=1, budget=2, seed=5, unit=unit,
                              strategies=["fake_edit"], run_reconcile=False)
            if not out.get("improved"):
                raise RuntimeError(f"child was not published: {out}")
            con.execute("UPDATE unit SET status='matched' WHERE name='__monkey_matched_late__'")
            con.commit()
            rec = MF.reconcile(con, limit=10)
            if rec.get("pending"):
                raise RuntimeError("a matched unit was left pending")
            row = con.execute("SELECT adopted, superseded FROM monkey_result WHERE unit=?",
                              (unit,)).fetchone()
            if row["adopted"] or not row["superseded"]:
                raise RuntimeError(f"matched result was not superseded: {dict(row)}")
    finally:
        MF.measure_parent = real


def blocked_units_are_closed_and_not_queued() -> None:
    import monkey_factory as MF  # noqa: PLC0415
    import blocked_units as BU  # noqa: PLC0415
    blocked = sorted(u for u in BU.blocked_units()
                     if ":" in u and u.startswith("main:"))
    if not blocked:
        return
    unit = blocked[0]
    with _temp_db() as con:
        _synthetic_unit(con, unit, (0, 0, 50.0, 55.0))
        queued = {r["unit"] for r in MF.refresh_queue(con, limit=50)}
        reason = MF._unit_closed_reason(con, unit)
    if unit in queued:
        raise RuntimeError(f"a blocked unit was queued: {unit}")
    if reason is None:
        raise RuntimeError(f"a blocked unit was not closed: {unit}")


def strategy_selection_skips_recipes() -> None:
    """A flags/recipe row must not be handed to a source permuter."""
    import monkey_factory as MF  # noqa: PLC0415
    with _temp_db() as con:
        con.execute("CREATE TABLE IF NOT EXISTS permute_strategy ("
                    "name TEXT PRIMARY KEY, kind TEXT, params TEXT, notes TEXT, "
                    "author TEXT, ts REAL, scope TEXT DEFAULT '', evidence TEXT DEFAULT '')")
        con.execute("CREATE TABLE IF NOT EXISTS permute_effect ("
                    "strategy TEXT, scope TEXT, tries INTEGER DEFAULT 0, "
                    "fixed INTEGER DEFAULT 0, broke INTEGER DEFAULT 0, "
                    "best_pass REAL DEFAULT 0, last_ts REAL)")
        con.execute("INSERT OR REPLACE INTO permute_strategy(name,kind,params,ts) "
                    "VALUES ('__edit__','edit','{}',1)")
        con.execute("INSERT OR REPLACE INTO permute_strategy(name,kind,params,ts) "
                    "VALUES ('__flags__','flags','{}',2)")
        con.execute("INSERT OR REPLACE INTO permute_strategy(name,kind,params,ts) "
                    "VALUES ('__recipe__','recipe','{}',3)")
        con.commit()
        names = MF._operator_candidates(con, "main")
    if "__edit__" not in names:
        raise RuntimeError(f"the generator row was dropped: {names}")
    if "__flags__" in names or "__recipe__" in names:
        raise RuntimeError(f"a recipe row reached the source permuter: {names}")


def a_factory_sweep_supersedes_the_monkey_row() -> None:
    import monkey_factory as MF  # noqa: PLC0415
    real = MF.measure_parent
    MF.measure_parent = _fake_measure((1, 0, 90.0, 90.0))
    try:
        with _temp_db() as con:
            unit = "main:__monkey_swept__"
            _synthetic_unit(con, unit, (1, 0, 80.0, 75.0))
            out = MF.run_once(units=1, budget=2, seed=7, unit=unit,
                              strategies=["fake_edit"], run_reconcile=False)
            if not out.get("improved"):
                raise RuntimeError(f"child was not published: {out}")
            row = con.execute("SELECT id, ts, child_sha FROM monkey_result WHERE unit=?",
                              (unit,)).fetchone()
            # The factory independently measures the unit later and persists a DIFFERENT
            # body.  That is a rejection even if best_candidate still ranks the monkey child
            # higher by the tuple.
            other = "void fn(void) { u32 c; c = 3; }\n"
            con.execute(
                "INSERT INTO candidate(wave, unit, module, name, sha1, ts) "
                "VALUES ('auto_selftest', ?, 'main', 'fn', ?, ?)",
                (unit, MF._sha(other), row["ts"] + 1))
            con.commit()
            rec = MF.reconcile(con, limit=10)
            after = con.execute("SELECT adopted, superseded FROM monkey_result WHERE id=?",
                                (row["id"],)).fetchone()
            if rec.get("pending"):
                raise RuntimeError("a swept-back unit was left pending")
            if after["adopted"] or not after["superseded"]:
                raise RuntimeError(f"a later factory body did not supersede: {dict(after)}")
    finally:
        MF.measure_parent = real


def lane_release_reopens_the_newest_body() -> None:
    import handlers.protofast as PF  # noqa: PLC0415
    with _temp_db() as con:
        unit = "main:__lane_release__"
        _synthetic_unit(con, unit, (0, 0, 40.0, 45.0))
        con.execute("INSERT INTO lane_claim(unit, lane, ts, ttl, expires_at, beat, token, "
                    "fence) VALUES (?,?,?,?,?,?,?,?)",
                    (unit, "selftest", MF_now(), 600, MF_now() + 600,
                     MF_now(), "t", 1))
        con.commit()

        class _KeepOpen:
            def __getattr__(self, name):
                return getattr(con, name)

            def close(self):
                pass

        real = PF._claims_conn
        PF._claims_conn = lambda: _KeepOpen()
        try:
            out = PF.lane_release(units=[unit])
        finally:
            PF._claims_conn = real
        stale = con.execute("SELECT stale FROM candidate WHERE unit=? AND "
                            "wave='__monkey_parent__'", (unit,)).fetchone()[0]
    if out.get("reopened") != 1:
        raise RuntimeError(f"release did not report a reopen: {out}")
    if not stale:
        raise RuntimeError("release did not mark the newest body stale")


def MF_now():
    import monkey_factory as MF  # noqa: PLC0415
    return MF._now()


def queue_skips_unbuilt_parents() -> None:
    """A parent that never compiled is the factory's repair job, not a monkey turn."""
    import monkey_factory as MF  # noqa: PLC0415
    with _temp_db() as con:
        unit = "main:__monkey_unbuilt__"
        _synthetic_unit(con, unit, (0, 0, 20.0, 25.0))
        con.execute("UPDATE candidate SET built=0 WHERE unit=?", (unit,))
        con.commit()
        queued = {r["unit"] for r in MF.refresh_queue(con, limit=20)}
    if unit in queued:
        raise RuntimeError("an uncompiled parent was queued")


def pair_selection_prefers_adopted_seed() -> None:
    import random  # noqa: PLC0415
    import monkey_factory as MF  # noqa: PLC0415
    with _temp_db() as con:
        con.execute("CREATE TABLE IF NOT EXISTS permute_strategy ("
                    "name TEXT PRIMARY KEY, kind TEXT, params TEXT, notes TEXT, "
                    "author TEXT, ts REAL, scope TEXT DEFAULT '', evidence TEXT DEFAULT '')")
        con.execute("CREATE TABLE IF NOT EXISTS permute_effect ("
                    "strategy TEXT, scope TEXT, tries INTEGER DEFAULT 0, "
                    "fixed INTEGER DEFAULT 0, broke INTEGER DEFAULT 0, "
                    "best_pass REAL DEFAULT 0, last_ts REAL)")
        for name, kind in (("__p__", "edit"), ("array_grow4", "array_size"),
                           ("spellings", "spellings")):
            con.execute("INSERT OR REPLACE INTO permute_strategy(name,kind,params,ts) "
                        "VALUES (?,?,'{}',1)", (name, kind))
        con.execute("INSERT INTO monkey_operator_effect(operator, scope, tries, improved, "
                    "adopted, mean_delta, total_delta, last_ts) VALUES "
                    "('__p__,array_grow4','main',1000,100,100,0,0,1)")
        con.execute("INSERT INTO monkey_operator_effect(operator, scope, tries, improved, "
                    "adopted, mean_delta, total_delta, last_ts) VALUES "
                    "('__p__,spellings','main',1000,0,0,0,0,1)")
        con.commit()
        seen = []
        for seed in range(30):
            out = MF.choose_strategies(con, "main:__pair__", "main",
                                       random.Random(seed), count=1)
            if out and out[0] != "replay_stored":
                seen.append(out)
    if not seen:
        return
    for out in seen:
        if len(out) > 1 and out[1] != "array_grow4":
            raise RuntimeError(f"the zero-adoption seed was chosen: {out}")


def checks():
    return [
        ("monkey: publication/learning contract", contract_passes),
        ("monkey: blocked units are closed and not queued",
         blocked_units_are_closed_and_not_queued),
        ("monkey: a later factory body supersedes the result",
         a_factory_sweep_supersedes_the_monkey_row),
        ("monkey: strategy selection skips recipe rows",
         strategy_selection_skips_recipes),
        ("monkey: lane release reopens the newest body",
         lane_release_reopens_the_newest_body),
        ("monkey: queue skips uncompiled parents", queue_skips_unbuilt_parents),
        ("monkey: pair selection follows adoption",
         pair_selection_prefers_adopted_seed),
        ("monkey: no candidate body idles", no_candidate_idles),
        ("monkey: dry-run compiles nothing", dry_run_compiles_nothing),
        ("monkey: a better child is published and adopted", a_better_child_is_published_and_adopted),
        ("monkey: a worse child is not published", a_worse_child_is_not_published),
        ("monkey: a matched unit is not pending", a_matched_unit_is_not_pending),
        ("monkey: build/install guard", build_guard_refuses_install_and_build),
        ("monkey: factories are independent", factories_are_independent),
        ("monkey: the factory re-opens a monkey-stale unit", factory_selection_honours_the_signal),
        ("monkey: queue is unmatched and unclaimed only", queue_only_unmatched_and_unclaimed),
        ("monkey: queue is smallest-first", queue_is_smallest_first),
        ("monkey: reset_cycle reopens only unmatched", reset_cycle_reopens_only_unmatched),
        ("monkey: explicit matched/claimed unit is refused", explicit_matched_or_claimed_is_refused),
        ("monkey: --while-factory stops with the factory", while_factory_stops_with_the_factory),
        ("monkey: idle does not stop the companion loop", idle_does_not_stop_the_while_factory_loop),
        ("monkey: queue inspection is read-only", queue_is_read_only),
        ("monkey: status and report shapes", status_and_report_shapes),
    ]
