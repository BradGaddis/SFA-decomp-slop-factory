#!/usr/bin/env python3
"""Reproducers for tools/factory_loop.py (the factory supervisor)."""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))


def check_close_order_is_forwarded_by_the_supervisor():
    """The supervisor's --order must accept `close` and forward it to the factory.

    auto137 launch failed with argparse code 2 because candidate_factory.py gained
    `--order close` but factory_loop.py still rejected it in its own choice list, so the
    supervisor that owns the lock could never start the close-cell-aware campaign.
    """
    src = (ROOT / "tools" / "factory_loop.py").read_text()
    # The forwarded argv is built literally at "--order", a.order; keep the choice in sync.
    assert '"--order", a.order' in src
    start = src.index('ap.add_argument("--order"')
    end = src.index("ap.add_argument", start + 1)
    assert '"close"' in src[start:end], "factory_loop --order choices must include 'close'"


def check_material_gain_counts_large_folded_and_block_moves():
    """#2266: a 25-block / 14.85-folded win is material even at seq +0.43.

    auto251_225409 stopped after one pass because `main:fn_8018F520` went
    [0,0,65.62,65.62,-51,0] -> [0,0,66.05,80.47,-26,0] and the 0.5 seq guard called it a
    micro gain.  The objective tuple moved toward the install on three fields, so the
    supervisor must keep sweeping.  The #1851 regression guard still wins: a folded/block
    win paired with a seq loss is NOT progress.
    """
    import factory_loop as FL

    before = (1, (0, 0, 65.62, 65.62, -51, 0))
    after = (1, (0, 0, 66.05, 80.47, -26, 0))
    assert FL._material_gain(before, after), "25 fewer blocks is not rounding noise"

    # Below every material threshold: this really is a micro gain.
    micro = (1, (0, 0, 66.05, 65.72, -50, 0))
    assert not FL._material_gain(before, micro)

    # Folded/block gains cannot mask a regression on any other distance field (#1851).
    regressed_seq = (1, (0, 0, 63.00, 80.47, -26, 0))
    assert not FL._material_gain(before, regressed_seq)
    regressed_blocks = (1, (0, 0, 66.05, 80.47, -60, 0))
    assert not FL._material_gain(before, regressed_blocks)
    regressed_section = (1, (0, 0, 66.05, 80.47, -26, -2))
    assert not FL._material_gain(before, regressed_section)

    # A dominant flip keeps its own rule: admissible when no distance field regresses.
    flip = (2, (0, 0, 65.62, 65.62, -51, 0))
    assert FL._material_gain(before, flip)
    assert not FL._material_gain(before, (2, (0, 0, 65.62, 65.62, -60, 0)))


def check_sample_order_is_forwarded_by_the_supervisor():
    """Fresh randomized passes require `--order sample` to reach the child.

    The operator asked for a new randomized 50-unit slice each pass.  If the supervisor
    rejected `sample` or replaced it in `child_cmd`, the campaign would silently fall back
    to P-ranked or size-ascending passes instead of the pseudo-random stratified sample.
    """
    import factory_loop as FL

    src = (ROOT / "tools" / "factory_loop.py").read_text()
    start = src.index('ap.add_argument("--order"')
    end = src.index("ap.add_argument", start + 1)
    assert '"sample"' in src[start:end], "factory_loop --order choices must include 'sample'"

    a = argparse.Namespace(
        limit=50, workers=12, budget_seconds=420.0, rounds="3", order="sample",
        shape_budget=64, spell_budget=24, jobs=1, class_=None, status_filter=None,
        shallow=False, no_reopen=True, no_window=False, include_claimed=False)
    cmd = FL.child_cmd(a, "rolling_wave", False)
    assert cmd[cmd.index("--order") + 1] == "sample"
    assert cmd[cmd.index("--limit") + 1] == "50"
    assert "--no-reopen" in cmd, "freshness window must keep each sample new"


def check_shuffled_order_is_forwarded_by_the_supervisor():
    """Operator requirement 2026-11-28: each pass draws 50 wave-shuffled units."""
    import factory_loop as FL

    src = (ROOT / "tools" / "factory_loop.py").read_text()
    start = src.index('ap.add_argument("--order", default="size-asc"')
    end = src.index("ap.add_argument", start + 1)
    assert '"shuffled"' in src[start:end]

    a = argparse.Namespace(
        limit=50, workers=12, budget_seconds=420.0, rounds="3", order="shuffled",
        shape_budget=64, spell_budget=24, jobs=1, class_=None, status_filter=None,
        shallow=False, no_reopen=True, no_window=False, include_claimed=False)
    cmd = FL.child_cmd(a, "rolling_wave", False)
    assert cmd[cmd.index("--order") + 1] == "shuffled"
    assert cmd[cmd.index("--limit") + 1] == "50"
    assert "--no-reopen" in cmd


def check_no_window_keeps_wall_lever_seeding():
    """#2254: the whole-corpus switch must not suppress the wall seeders.

    auto249_075250 forwarded `--force` for `--no-window`, selected every open unit, and
    spent 59,397.9 CPU-s for 0 installs while 458 wall cells still owned a seedable body.
    Keep the gate off, but forward `--seed-wall` so the child can create levers first.
    """
    import factory_loop as FL

    a = argparse.Namespace(
        limit=0, workers=12, budget_seconds=420.0, rounds="3", order="p",
        shape_budget=64, spell_budget=24, jobs=1, class_=None, status_filter=None,
        shallow=False, no_reopen=True, no_window=True, include_claimed=False)
    cmd = FL.child_cmd(a, "whole_corpus", False)
    assert "--force" in cmd
    assert "--seed-wall" in cmd, "a forced whole-corpus pass must seed published walls"
    a.no_window = False
    cmd = FL.child_cmd(a, "normal_pass", False)
    assert "--seed-wall" not in cmd, "a normal pass keeps its existing seeder gate"


def check_lane_scope_can_be_switched_off():
    """`--no-lane-scope` must make a pass exactly the requested sweep.

    An operator asking for `--limit 50` saw the watch report 6/6 first: `lane_scope_pass`
    runs before `one_pass` on every pass, so the newest wave_plan row was the small lane
    wave and the 50-unit sweep had not started. The default keeps the original behaviour.
    """
    import factory_loop as FL

    assert FL.lane_scope_enabled(argparse.Namespace(no_lane_scope=True)) is False
    assert FL.lane_scope_enabled(argparse.Namespace(no_lane_scope=False)) is True
    assert FL.lane_scope_enabled(argparse.Namespace()) is True


def check_prune_runs_in_background_without_blocking_the_pass():
    """A due prune must never hold the supervisor between passes.

    auto123 pass 1 finished 13:46:31; pass 2 could not start until 13:52:45 because the
    synchronous subprocess.run(db_prune --max-rows 8000000 --checkpoint) took 329 s on the
    32.3 GB DB. The heartbeat went 'stalled' with no wave row while the child worked, even
    though the prune itself is chunked and yields the write lock. Launch it, mark it due at
    launch so the next pass cannot spawn a duplicate, and reap only when it has exited.
    """
    import factory_loop as FL

    class _FakeProc:
        pid = 424242
        rc = None

        def poll(self):
            return self.rc

        def wait(self, timeout=None):
            raise AssertionError("the pass loop must never wait for a prune")

    saved = (FL._PRUNE_PROC, FL.subprocess.Popen, FL._prune_due,
             FL._prune_mark, FL.beat)
    launched = {}
    try:
        FL._PRUNE_PROC = None
        FL.subprocess.Popen = lambda *a, **kw: _FakeProc()
        FL._prune_due = lambda hours: True
        FL._prune_mark = lambda: launched.update(marked=True)
        FL.beat = lambda phase, index, wave, note: launched.update(
            phase=phase, note=note)
        # _prune_start forwards every db_prune knob the supervisor CLI supplies by default;
        # the fixture must carry them too, or the AttributeError is swallowed as prune_error
        # and the test passes/fails on the wrong thing. Popen is faked below: no prune runs.
        args = argparse.Namespace(keep_days=0.5, keep_src_days=30.0,
                                  prune_wall_seconds=120.0,
                                  max_rows=8_000_000, prune_hours=6.0)
        assert FL._prune_start(args, 2) is True
        assert launched["marked"] is True
        assert launched["phase"] == "pruning"
        # One prune at a time, even when the due timer still says yes.
        assert FL._prune_start(args, 3) is False
        # Reaping a live prune is a no-op; after it exits the slot is free again.
        FL._prune_reap()
        assert FL._PRUNE_PROC is not None
        FL._PRUNE_PROC.rc = 0
        FL._prune_reap()
        assert FL._PRUNE_PROC is None
    finally:
        (FL._PRUNE_PROC, FL.subprocess.Popen, FL._prune_due,
         FL._prune_mark, FL.beat) = saved

    import re

    src = (ROOT / "tools" / "factory_loop.py").read_text()
    assert not re.search(r"subprocess\.run\(.{0,400}db_prune\.py", src, re.S), \
        "the synchronous prune invocation must be gone"
    assert "subprocess.Popen(" in src and "factory_prune.log" in src
    assert "_prune_start(a, index)" in src


def check_stale_snapshot_is_refreshed_before_each_pass():
    """`--order p` must actually use the P(install) order, not a days-old fallback.

    auto133/134/135 all opened their passes with "smart-loop snapshot is missing or
    stale": smart_loop_unit_state's newest `updated` was 4-6 days old, so
    candidate_factory._order_by_probability silently ranked by the live body tuple.  The
    audit measured that as 29,801 CPU-s to 4 KB of installs versus 6,338 for P(install).
    The supervisor must rebuild the snapshot when it crosses the same 2 h gate, and must
    not rebuild a fresh one (one cheap read, not a 30-day history scan, per pass).
    """
    import factory_loop as FL

    saved = (FL._con, FL.beat)
    calls = {"snap": 0, "beat": 0}

    class _Row:
        def __init__(self, newest, n):
            self._d = {"newest": newest, "n": n}

        def __getitem__(self, k):
            return self._d[k]

    class _Result:
        def __init__(self, row):
            self.row = row

        def fetchone(self):
            return self.row

    class _Probe:
        def __init__(self, newest, n):
            self.newest, self.n = newest, n
            self.closed = False

        def execute(self, sql):
            assert "MAX(updated)" in sql
            return _Result(_Row(self.newest, self.n))

        def close(self):
            self.closed = True

    try:
        import types
        fake_ls = types.ModuleType("loop_state")
        fake_ls.ensure = lambda con: None
        fake_ls.snapshot = lambda con: calls.update(snap=calls["snap"] + 1) or {
            "units": 1309, "parked": 0}
        sys.modules["loop_state"] = fake_ls

        # Fresh snapshot: one probe read, no rebuild, no beat.
        FL._con = lambda: _Probe(__import__("time").time(), 1309)
        FL.beat = lambda *a, **kw: calls.update(beat=calls["beat"] + 1)
        assert FL._snapshot_refresh_if_stale(1) is False
        assert calls["snap"] == 0 and calls["beat"] == 0

        # Missing or stale (>2 h): rebuild once and beat the heartbeat.
        FL._con = lambda: _Probe(__import__("time").time() - 3 * 3600, 1309)
        assert FL._snapshot_refresh_if_stale(2) is True
        assert calls["snap"] == 1 and calls["beat"] == 1

        FL._con = lambda: _Probe(0.0, 0)
        assert FL._snapshot_refresh_if_stale(3) is True
        assert calls["snap"] == 2 and calls["beat"] == 2
    finally:
        (FL._con, FL.beat) = saved
        sys.modules.pop("loop_state", None)

    import re
    src = (ROOT / "tools" / "factory_loop.py").read_text()
    assert "SNAPSHOT_MAX_AGE_S = 2 * 3600" in src
    assert re.search(r"_snapshot_refresh_if_stale\(index\)", src), \
        "the pass loop must refresh the snapshot before reading --order p"


def check_dry_pass_feeds_the_piece_donor_corpus_before_stopping():
    """DEFECT #2263: an un-indexed matched body is a lever a dry pass has not spent.

    The piece seeder's cross-unit donor source is `body_piece`.  It held 200 of 5 170
    indexable matched bodies on 2026-12-03 because the indexer could not resolve overlay
    sources, so the seeder answered "no compatible donor line" on the near-close units whose
    only remaining lift is a corpus donor.  A dry pass that still owns un-indexed bodies must
    buy donor material and retry instead of stopping; a dry pass on a complete corpus still
    stops exactly as before.
    """
    import factory_loop as FL

    assert FL.corpus_feed_decision({"new_units": 3, "before": {"gap": 3}}) is True
    assert FL.corpus_feed_decision({"new_units": 0}) is False
    assert FL.corpus_feed_decision({"before": {"gap": 0}}) is False
    assert FL.corpus_feed_decision({}) is False
    assert FL.corpus_feed_decision(None) is False

    src = (ROOT / "tools" / "factory_loop.py").read_text()
    start = src.index("if a.while_progress:")
    end = src.index('if row["changed"]:', start)
    block = src[start:end]
    stop_at = block.index('"stop": "no progress"')
    assert "corpus_feed(index, a)" in block
    assert "corpus_feed_decision(feed)" in block
    # The feed is the LAST repair tried, and it precedes the stop.
    assert block.index("corpus_feed(index, a)") < stop_at
    assert block.index("corpus_feed_decision(feed)") < stop_at
    # A dry pass that grew the corpus must retry, not fall through to the stop row.
    feed_block = block[block.index("corpus_feed_decision(feed)"):stop_at]
    assert "continue" in feed_block, feed_block
    # Defaults are on, and the old behaviour is one flag away.
    assert '"--no-corpus-feed"' in src and 'default=True' in src


def check_corpus_gap_counts_only_unlearned_matched_bodies():
    """Coverage is measured from the tables, so a child crash cannot fake growth."""
    import sqlite3

    import factory_loop as FL

    con = sqlite3.connect(":memory:")
    con.execute("CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INTEGER)")
    con.execute("CREATE TABLE body_piece(unit TEXT, word TEXT, text TEXT)")
    con.executemany("INSERT INTO unit VALUES (?,?,?,?)", [
        ("main", "a", "matched", 400),
        ("main", "b", "matched", 1000),
        ("main", "c", "matched", 20),        # below the indexer's 40 B floor
        ("main", "d", "matched", 5000),      # above the indexer's 4 000 B ceiling
        ("main", "e", "asm", 800),           # open unit: not a teacher
    ])
    con.execute("INSERT INTO body_piece VALUES ('main:a', '12345678', 'x')")
    con.execute("INSERT INTO body_piece VALUES ('main:a', '87654321', 'x')")
    assert FL.corpus_gap(con) == {"matched": 2, "indexed": 1, "gap": 1}, FL.corpus_gap(con)
    con.execute("INSERT INTO body_piece VALUES ('main:b', '9abcdef0', 'y')")
    # `indexed` counts distinct units; a second word from a learned body is not new coverage.
    assert FL.corpus_gap(con) == {"matched": 2, "indexed": 2, "gap": 0}
    con.execute("DELETE FROM body_piece WHERE unit='main:b'")
    assert FL.corpus_gap(con) == {"matched": 2, "indexed": 1, "gap": 1}
    con.close()
    # A schema without the tables is "nothing to feed", never an exception.
    bare = sqlite3.connect(":memory:")
    assert FL.corpus_gap(bare) == {"matched": 0, "indexed": 0, "gap": 0}
    bare.close()


def check_zero_selection_notice_is_reported_in_the_dry_stop():
    """auto157 burned three dry revives after the child had proved exhaustion.

    The child emits exactly one structured notice when selection returns zero units.  With
    --while-progress the supervisor stops on the first dry pass anyway; the notice is carried
    in the single stop row so the operator can see why without reading the child log.
    """
    import factory_loop as FL

    notice = {"kind": "selection_exhaustion", "reason": "new-info cycle exhausted",
              "close_frontier_dropped": {"installable_handoff": ["main:a"]},
              "source_walls_deferred": 207, "installable_excluded": 364}
    log = "\n".join([
        '{"wave": "auto157_083124", "selected": 0}',
        json.dumps(notice),
        '{"pass_progress": {"progress": false}}',
    ])
    parsed = FL.selection_exhaustion_from_log(log)
    assert parsed == notice, parsed
    assert FL.selection_exhaustion_from_log('{"wave":"x"}\nnot json') is None
    assert FL.dry_stop_for_exhaustion({"units": 0, "selection_exhaustion": notice}) == notice
    assert FL.dry_stop_for_exhaustion({"units": 2, "selection_exhaustion": notice}) is None
    assert FL.dry_stop_for_exhaustion({"units": 0}) is None
    # DEFECT #1855: live claims are a repairable gate, not information exhaustion.
    starved = {**notice, "claim_starved": True, "live_claims": 900}
    assert FL.dry_stop_for_exhaustion({"units": 0, "selection_exhaustion": starved}) is None

    src = (ROOT / "tools" / "factory_loop.py").read_text()
    start = src.index("if a.while_progress:")
    end = src.index('if row["changed"]:', start)
    block = src[start:end]
    assert '"stop": "no progress"' in block
    assert "selection_exhaustion" in block and "skipped_claimed" in block
    assert "revive_after_dry" not in block and "claim_starved_repair" not in block
    assert block.index('if not prog["progress"]:') < block.index('"stop": "no progress"')


def check_chronic_deferral_is_parsed_on_a_productive_pass():
    """DEFECT #1921: a 29-selected pass must still publish its chronic deferral.

    auto167 pass 1 made seven material gains and selected 29 units, so no exhaustion
    notice existed.  The standalone row is the only channel that reaches the
    supervisor on a productive pass; both compact and pretty rows must be read.
    """
    import json

    import factory_loop as FL

    log = "\n".join((
        json.dumps({"selected": 29, "wave": "auto167_220837"}),
        json.dumps({"kind": "chronic_repeat_deferred",
                    "units": ["main:fn_801BA460"], "wave": "auto167_220837"}),
    ))
    assert FL.chronic_repeat_from_log(log) == ["main:fn_801BA460"]
    pretty = ('{\n "kind": "chronic_repeat_deferred",\n'
              ' "units": ["main:a", "main:b"],\n "wave": "w"\n}\n')
    assert FL.chronic_repeat_from_log(pretty) == ["main:a", "main:b"]
    assert FL.chronic_repeat_from_log('not json\n{"selected": 3}') == []


def check_chronic_repeat_is_handed_off_once():
    """DEFECT #1921: a spent unchained lever becomes ONE source handoff, not a re-sweep.

    candidate_factory publishes `chronic_repeat_deferred` in its exhaustion notice; the
    supervisor must turn that into a single lane row and never replace a wall already
    published by cand_search's more specific predicates.
    """
    import sqlite3 as sq

    import factory_loop as FL

    uri = "file:factory_loop_chronic_1921?mode=memory&cache=shared"
    keeper = sq.connect(uri, uri=True)
    keeper.row_factory = sq.Row
    for ddl in (
        "CREATE TABLE candidate(wave TEXT, unit TEXT, built INT, asm_block INT,"
        " installable INT, seq_exact REAL, sha1 TEXT, ts REAL)",
        "CREATE TABLE source_wall_handoff(unit TEXT, wall_class TEXT, wave TEXT, ts REAL,"
        " seq_exact REAL, residual_blocks INT, built_sha1 TEXT, compiler TEXT, flags TEXT,"
        " lever TEXT, PRIMARY KEY(unit))",
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT)",
    ):
        keeper.execute(ddl)
    keeper.execute("INSERT INTO candidate VALUES ('w1','main:__chronic_test',1,0,0,"
                   "73.58,'42d9784f',1.0)")
    keeper.commit()

    def _new():
        c = sq.connect(uri, uri=True)
        c.row_factory = sq.Row
        return c

    saved = FL._con
    try:
        FL._con = _new
        first = FL.record_source_walls("w1", chronic=["main:__chronic_test"])
        assert first["chronic_deferred"] == 1, first
        rows = keeper.execute("SELECT unit,wall_class,lever FROM source_wall_handoff").fetchall()
        assert len(rows) == 1 and rows[0]["wall_class"] == "repeat-unchained", rows
        assert "source rewrite" in rows[0]["lever"], rows[0]
        # A second pass over the same unit must not duplicate the handoff.
        second = FL.record_source_walls("w2", chronic=["main:__chronic_test"])
        assert second["chronic_deferred"] == 0, second
        assert keeper.execute("SELECT COUNT(*) FROM source_wall_handoff").fetchone()[0] == 1
        # A wall already published by a real predicate keeps its specific class.
        keeper.execute("INSERT INTO source_wall_handoff VALUES "
                       "('main:__real_wall','bag-source','w1',1.0,80.0,2,'abc','GC/1.2.5n','',"
                       "'opcode census')")
        keeper.commit()
        third = FL.record_source_walls("w3", chronic=["main:__real_wall"])
        assert third["chronic_deferred"] == 0, third
        row = keeper.execute("SELECT wall_class FROM source_wall_handoff "
                             "WHERE unit='main:__real_wall'").fetchone()
        assert row["wall_class"] == "bag-source", row
    finally:
        FL._con = saved
        keeper.close()


def check_no_compiling_body_wall_is_handed_off():
    """DEFECT #2201: size-unequal wall-atlas no-compiling-body rows get a handoff.

    auto203_202651 selected 41/50 units whose next_lever carried
    `wall no-compiling-body`; 31 had no source_wall_handoff row so
    gated_source_walls() could not defer them, burning 580 lever trials for
    0 material gains.  record_source_walls() must publish a terminal handoff
    for size-unequal no-compiling-body rows and leave size-equal/stale-label
    rows alone.
    """
    import sqlite3 as sq

    import factory_loop as FL

    uri = "file:factory_loop_ncbody_2201?mode=memory&cache=shared"
    keeper = sq.connect(uri, uri=True)
    keeper.row_factory = sq.Row
    for ddl in (
        "CREATE TABLE candidate(wave TEXT, unit TEXT, built INT, asm_block INT,"
        " installable INT, seq_exact REAL, sha1 TEXT, ts REAL, size_equal INT,"
        " residual_blocks INT, next_lever TEXT, not_installable TEXT,"
        " multiset_equal INT)",
        "CREATE TABLE source_wall_handoff(unit TEXT, wall_class TEXT, wave TEXT, ts REAL,"
        " seq_exact REAL, residual_blocks INT, built_sha1 TEXT, compiler TEXT, flags TEXT,"
        " lever TEXT, PRIMARY KEY(unit, wall_class))",
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT)",
        "CREATE TABLE finding_unit(unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, ts REAL)",
        "CREATE TABLE wall_atlas_unit(unit TEXT, ts REAL)",
    ):
        keeper.execute(ddl)
    # size-unequal no-compiling-body -> recorded
    keeper.execute(
        "INSERT INTO candidate VALUES ('w1','main:__nc0',1,0,0,60.0,'sha_nc0',1.0,"
        "0,10,'insdel | wall no-compiling-body: base_mat','[]',0)")
    # size-equal with stale no-compiling-body label -> NOT recorded by this predicate
    keeper.execute(
        "INSERT INTO candidate VALUES ('w1','main:__nc_sz1',1,0,0,96.0,'sha_sz1',1.0,"
        "1,2,'insdel | wall no-compiling-body: base_mat','[]',1)")
    # no wall label -> NOT recorded
    keeper.execute(
        "INSERT INTO candidate VALUES ('w1','main:__plain',1,0,0,70.0,'sha_p',1.0,"
        "0,5,'insdel / addr_form_pre','[]',0)")
    keeper.commit()

    def _new():
        c = sq.connect(uri, uri=True)
        c.row_factory = sq.Row
        return c

    saved = FL._con
    try:
        FL._con = _new
        res = FL.record_source_walls("w1")
        assert res["recorded"] >= 1, res
        rows = keeper.execute(
            "SELECT unit,wall_class,lever FROM source_wall_handoff ORDER BY unit,wall_class"
        ).fetchall()
        got = [(r["unit"], r["wall_class"]) for r in rows]
        assert ("main:__nc0", "no-compiling-body") in got, got
        assert all(u != "main:__nc_sz1" for u, _ in got), got
        assert all(u != "main:__plain" for u, _ in got), got
        lever = [r["lever"] for r in rows if r["unit"] == "main:__nc0"][0]
        assert "NO-COMPILING-BODY WALL" in lever, lever
        # idempotent / re-record keeps single row
        res2 = FL.record_source_walls("w1")
        got2 = keeper.execute(
            "SELECT COUNT(*) FROM source_wall_handoff WHERE unit='main:__nc0' "
            "AND wall_class='no-compiling-body'"
        ).fetchone()[0]
        assert got2 == 1, (res2, got2)
    finally:
        FL._con = saved
        keeper.close()


def check_effective_exhaustion_stops_a_populated_dry_revival():
    """DEFECT #1852: a tiny informed tail must not get three more revive passes.

    #1849 stops only at zero selections.  auto159 passed 3/1/1 informed re-sweeps with
    no unchained body, so all three revives were spent re-deriving the same tail.  The
    child now marks that populated tail `effective_exhaustion`; the supervisor must stop
    on it, but only when the pass was actually dry.
    """
    import factory_loop as FL

    plain = {"kind": "selection_exhaustion", "reason": "new-info cycle exhausted",
             "source_walls_deferred": 231, "installable_excluded": 364}
    effective = {**plain, "reason": "tiny informed cycle tail with no unchained body",
                 "selected": 1, "selected_units": ["m3:fn_7_3D4"],
                 "effective_exhaustion": True}
    assert FL.dry_stop_for_exhaustion({"units": 3, "selection_exhaustion": plain}) is None
    assert FL.dry_stop_for_exhaustion({"units": 1, "selection_exhaustion": effective}) == effective
    assert FL.dry_stop_for_exhaustion({"units": 0, "selection_exhaustion": plain}) == plain
    assert FL.selection_exhaustion_from_log(json.dumps(effective)) == effective

    src = (ROOT / "tools" / "factory_loop.py").read_text()
    assert 'notice.get("effective_exhaustion")' in src


def check_while_progress_dry_pass_stops_even_with_revive_flag():
    """DEFECT #1885/#1959: a dry pass returns control; claim starvation retries once.

    auto162 revived nine dry passes instead of returning control.  DEFECT #1959 added one
    `--include-claimed` retry when the dry pass was claim-starved, because lanes can hold
    the whole open pool.  Revive flags must not consume either stop: print one retry row,
    then one stop row with the progress tuple and selection gate census, then exit.
    """
    import contextlib
    import io

    import factory_loop as FL

    saved = {n: getattr(FL, n) for n in (
        "_lock", "_unlock", "coverage", "_snapshot_refresh_if_stale", "_prune_start",
        "lane_scope_enabled", "lane_scope_pass", "one_pass", "pass_progress",
        "record_source_walls", "beat", "STATE")}
    calls: dict = {"beat": [], "lane": 0}
    try:
        FL._lock = lambda: True
        FL._unlock = lambda: None
        FL.coverage = lambda: {"complete": False}
        FL._snapshot_refresh_if_stale = lambda index: None
        FL._prune_start = lambda a, index: None
        FL.lane_scope_enabled = lambda a: True

        def fake_lane(a, index):
            calls["lane"] += 1
            return {"wave": "lane", "units": []}

        FL.lane_scope_pass = fake_lane
        claims: list[bool] = []

        def fake_one_pass(a, index):
            claims.append(bool(getattr(a, "include_claimed", False)))
            return {
                "wave": "dry", "started": 1.0, "changed": [], "skipped_claimed": 23,
                "chronic_repeat_deferred": ["main:standalone"],
                "selection_exhaustion": {"claim_starved": True, "live_claims": 900,
                                         "skipped_claimed": 23,
                                         "chronic_repeat_deferred": ["main:notice"]}}

        FL.one_pass = fake_one_pass
        FL.pass_progress = lambda wave, started: {
            "gains": [], "losses": [], "new": [], "same": 50, "new_installable": [],
            "material_gains": 0, "micro_gains": 0, "lever_spend": 0, "progress": False}

        def fake_walls(wave, chronic=None):
            calls["walls_chronic"] = list(chronic or ())
            return {"wave": wave, "recorded": 0,
                    "chronic_deferred": len(chronic or ()), "pruned": [], "walls": []}

        FL.record_source_walls = fake_walls
        FL.beat = lambda *args, **kwargs: calls["beat"].append((args, kwargs))
        with tempfile.TemporaryDirectory() as td:
            FL.STATE = Path(td) / "state.json"
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                rc = FL.main(["--prefix", "t", "--while-progress", "--revive-on-dry",
                              "--max-dry-revives", "3", "--interval", "0"])
    finally:
        for name, value in saved.items():
            setattr(FL, name, value)

    text = out.getvalue()
    decoder = json.JSONDecoder()
    rows: list[dict] = []
    pos = 0
    while pos < len(text):
        if text[pos].isspace():
            pos += 1
            continue
        try:
            obj, pos = decoder.raw_decode(text, pos)
        except json.JSONDecodeError:
            nl = text.find("\n", pos)          # the plain-text reason line
            pos = len(text) if nl < 0 else nl + 1
            continue
        rows.append(obj)
    stops = [r for r in rows if r.get("stop") == "no progress"]
    retries = [r for r in rows if r.get("claim_starved_retry")]
    assert rc == 0, rc
    assert len(stops) == 1, rows
    assert len(retries) == 1, rows
    assert claims == [False, True], claims
    stop = stops[0]
    assert stop["progress"] is False and stop["same"] == 50, stop
    assert stop["selection_exhaustion"]["claim_starved"] is True, stop
    assert stop["skipped_claimed"] == 23, stop
    assert not any("revive" in r or "claim_starved_repair" in r for r in rows), rows
    assert calls["lane"] == 2, calls
    # DEFECT #1921: both the standalone productive-pass row and the exhaustion field
    # reach the handoff writer, without duplicates.
    assert calls["walls_chronic"] == ["main:standalone", "main:notice"], calls
    assert calls["beat"][-1][0][0] == "stopped", calls["beat"]


def check_zero_unit_skipped_claimed_pass_emits_claim_starved_notice():
    """DEFECT #1855: auto161 pass 1 selected 23 units and produced no row.

    All 23 were `skipped_claimed`, so candidate rows were zero and the child never reached
    its zero-selection notice branch. The supervisor must synthesize the same structured
    claim-starved row from the final summary instead of rotating the order blindly.
    """
    import factory_loop as FL

    saved = FL._live_claim_count
    try:
        FL._live_claim_count = lambda: 900
        summary_log = "\n".join([
            '{"wave": "auto161_114242", "selected": 23}',
            json.dumps({"wave": "auto161_114242", "selected": 23, "done": 23,
                        "skipped_claimed": 23, "compiles": 0}),
        ])
        summary = FL.child_summary_from_log(summary_log)
        assert summary and summary["skipped_claimed"] == 23, summary
        row = {"units": 0, "selected": summary["selected"],
               "skipped_claimed": summary["skipped_claimed"]}
        notice = FL.claim_starved_notice(row)
        assert notice, row
        assert notice["claim_starved"] is True, notice
        assert notice["live_claims"] == 900, notice
        assert notice["selected"] == 23 and notice["skipped_claimed"] == 23, notice
        assert notice["effective_exhaustion"] is False, notice
        assert FL.claim_starved_notice({"units": 0, "skipped_claimed": 0}) is None
        assert FL.claim_starved_notice({"units": 2, "skipped_claimed": 23}) is None
        assert FL.claim_starved_notice({**row, "selection_exhaustion": notice}) is None
    finally:
        FL._live_claim_count = saved


def check_rewritten_candidate_paths_are_invalidated():
    """A mutable scratch path that no longer matches candidate.sha1 is not evidence.

    auto157_081145 adopted main:auto_03_80067984_text's size-equal row with recorded sha
    a3192537a5b8; the file under that path had been rewritten to 04437ac54c29 and could not
    compile.  Mark only rewritten files stale; missing files are a retention matter, not
    proof the recorded objective tuple is wrong.
    """
    import hashlib

    import factory_loop as FL

    with tempfile.TemporaryDirectory() as td:
        good = Path(td) / "good.c"
        rewritten = Path(td) / "rewritten.c"
        good.write_text('#include "types.h"\nint good;\n')
        rewritten.write_text('#include "types.h"\nint rewritten;\n')
        con = sqlite3.connect(":memory:")
        try:
            con.execute("CREATE TABLE candidate(unit TEXT, path TEXT, sha1 TEXT, "
                        "stale INT DEFAULT 0)")
            con.executemany(
                "INSERT INTO candidate(unit, path, sha1, stale) VALUES (?,?,?,0)",
                [("main:x", str(good), hashlib.sha1(good.read_bytes()).hexdigest()),
                 ("main:x", str(rewritten), "0" * 40),
                 ("main:x", str(Path(td) / "pruned.c"), "1" * 40)])
            changed = FL.invalidate_stale_body_paths(con, ["main:x"])
            flags = [r[0] for r in con.execute(
                "SELECT stale FROM candidate ORDER BY path")]
        finally:
            con.close()
    assert changed == [str(rewritten)], changed
    assert flags == [0, 0, 1], flags

    con = sqlite3.connect(":memory:")
    try:
        con.execute("CREATE TABLE candidate(path TEXT, sha1 TEXT, stale INT DEFAULT 0)")
        assert FL.invalidate_stale_body_paths(con, []) == []
    finally:
        con.close()


def check_watch_does_not_call_a_dead_factory_live():
    """A sweep with no factory process must never read as live.

    Measured 2026-11-18: the factory heartbeat pid was dead (age 5,002 s) while the watch
    reported sweep 'cf06' live=True from unrelated rows written 440 s earlier - an abandoned
    wave with 1,023 selected units looked like a running pass.
    """
    src = (ROOT / "tools" / "factory_watch.py").read_text()
    assert "NO PROCESS, NO SWEEP" in src, "the liveness gate on sweep.live was removed"
    assert '_sweep_now["live"] = False' in src
    i = src.index("NO PROCESS, NO SWEEP")
    j = src.index("_sweep_now = _sweep(con, now)")
    assert j < i, "the gate must run after _sweep() computes live"


def check_child_summary_parses_pretty_printed_json():
    """DEFECT #1910: the child summary is indent=1, not one JSON line.

    auto166 pass 1 child selected 6 units and pass 2 selected 6, but the supervisor
    reported selected=0 both times: its line scanner looked for `{` and
    `skipped_claimed` on the same line.  Decode whole objects so selection and claim
    diagnostics survive into the dry-stop report.
    """
    import json

    import factory_loop as FL

    pretty = json.dumps({"wave": "auto166_213101", "selected": 6,
                         "skipped_claimed": 2, "compiles": 41}, indent=1)
    got = FL.child_summary_from_log("noise\n" + pretty + "\n")
    assert got == {"wave": "auto166_213101", "selected": 6,
                   "skipped_claimed": 2, "compiles": 41}, got
    compact = json.dumps({"wave": "compact", "selected": 1, "skipped_claimed": 0})
    assert FL.child_summary_from_log(compact)["selected"] == 1
    assert FL.child_summary_from_log("plain prose with { braces }") is None


def check_source_wall_publication_survives_a_locked_database():
    """DEFECT #2269: a locked wall write must not kill the supervisor.

    auto254 (2026-12-04) printed pass 229's result, then died with
    `sqlite3.OperationalError: database is locked` inside record_source_walls.  The pass was
    already durable at that point; the side-table publication took the campaign down with it.
    The write is retried, and a lock that outlasts the budget is reported, not raised.
    """
    import db_retry
    import factory_loop as FL

    with tempfile.TemporaryDirectory() as td:
        db = Path(td) / "p.db"
        con = sqlite3.connect(db)
        try:
            con.executescript("""
                CREATE TABLE candidate (
                    wave TEXT, unit TEXT, ts REAL, seq_exact REAL, folded_exact REAL,
                    installable INTEGER DEFAULT 0, built INTEGER DEFAULT 0,
                    size_equal INTEGER DEFAULT 0, multiset_equal INTEGER DEFAULT 0,
                    residual_blocks INTEGER, asm_block INTEGER DEFAULT 0,
                    sha1 TEXT, compiler TEXT, flags TEXT, next_lever TEXT);
                CREATE TABLE source_wall_handoff (
                    unit TEXT, wall_class TEXT, wave TEXT, ts REAL, seq_exact REAL,
                    residual_blocks INTEGER, built_sha1 TEXT, compiler TEXT, flags TEXT,
                    lever TEXT, PRIMARY KEY (unit, wall_class));
            """)
            con.commit()
        finally:
            con.close()

        saved_db, saved_prune = FL.DB, FL._prune_stale_source_walls
        saved_budget = db_retry.WRITE_BUDGET_S
        FL.DB = db

        def _locked(_con):
            raise sqlite3.OperationalError("database is locked")

        # The write inside the retried closure is the part that can lose the race; simuate
        # it and remove the backoff so the test is fast.
        FL._prune_stale_source_walls = _locked
        db_retry.WRITE_BUDGET_S = 0.0
        try:
            got = FL.record_source_walls("w", chronic=[])
        finally:
            FL.DB, FL._prune_stale_source_walls = saved_db, saved_prune
            db_retry.WRITE_BUDGET_S = saved_budget
    assert got["recorded"] == 0 and got["pruned"] == [], got


def check_dry_pass_mid_sweep_continues_to_the_next_fresh_units():
    """DEFECT #2267: the first 50 fresh units improving nothing must not end the run.

    auto255 (2026-12-04) was the first campaign after the run-fresh `--order shuffled` fix:
    pass 1 drew 50 units the run had never measured, spent 796 compiles, improved nothing,
    and `--while-progress` stopped - while 694 open units had not been swept yet.  A
    run-fresh sweep is only exhausted when a pass cannot fill `--limit` from unworked units.
    """
    import factory_loop as FL

    shuffled = argparse.Namespace(order="shuffled", limit=50)
    assert FL.run_sweep_continues(
        {"selected": 50, "skipped_claimed": 0, "run_fresh_pool": 240}, shuffled) is True
    # `fresh` is the same covering walk, only the order inside the pool differs (#2265/#2267),
    # so the supervisor must continue it on the same evidence the shuffled sweep reports.
    fresh = argparse.Namespace(order="fresh", limit=50)
    assert FL.run_sweep_continues(
        {"selected": 50, "skipped_claimed": 0, "run_fresh_pool": 240}, fresh) is True
    assert FL.run_sweep_continues(
        {"selected": 12, "skipped_claimed": 0, "run_fresh_pool": 12}, fresh) is False
    # A short selection means the run has no more drawable units; stop for the operator.
    assert FL.run_sweep_continues(
        {"selected": 12, "skipped_claimed": 0, "run_fresh_pool": 12}, shuffled) is False
    # A claimed pass wrote no work; the claim retry owns it, the sweep must not loop.
    assert FL.run_sweep_continues(
        {"selected": 50, "skipped_claimed": 50, "run_fresh_pool": 240}, shuffled) is False
    # A child that does not report the pool keeps the old one-pass-per-campaign verdict.
    assert FL.run_sweep_continues(
        {"selected": 50, "skipped_claimed": 0}, shuffled) is False
    # Another order makes no covering-walk promise.
    assert FL.run_sweep_continues(
        {"selected": 50, "skipped_claimed": 0, "run_fresh_pool": 240},
        argparse.Namespace(order="p", limit=50)) is False


def check_current_wave_epoch_fingerprints_the_wave_budget_key():
    """DEFECT #2271: the loop asked for the inputs epoch with NO search budgets.

    `inputs_epoch` keys a trial on (shape, spell, flag, compiler budgets, rounds,
    POST_EXTRA_BODIES), so the budgetless fingerprint can never equal the one the child
    wrote.  The knob values are not lost - `candidate_wave.params_json` stores exactly
    them - so the loop must fingerprint with the newest wave's key.
    """
    import cand_search as CS

    con = sqlite3.connect(":memory:")
    con.execute("CREATE TABLE candidate_wave(wave TEXT, started REAL, finished REAL,"
                " params_json TEXT)")
    con.execute("INSERT INTO candidate_wave VALUES ('w0', 1.0, 2.0, ?)",
                (json.dumps({"shape_budget": 64, "spell_budget": 24, "flag_budget": 5,
                             "compiler_budget": 4, "rounds": 3}),))
    con.execute("INSERT INTO candidate_wave VALUES ('w1', 3.0, NULL, ?)",
                (json.dumps({"shape_budget": 12, "spell_budget": 2, "flag_budget": 1,
                             "compiler_budget": 1, "rounds": 1}),))
    seen: list[tuple | None] = []
    saved = CS.inputs_epoch
    try:
        CS.inputs_epoch = lambda budgets=None: seen.append(budgets) or "FAKE-EPOCH"
        got = CS.current_wave_epoch(con)
        # The newest wave by COALESCE(finished, started) is the one in flight (w1).
        assert got == "FAKE-EPOCH", got
        assert seen and seen[-1] == (12, 2, 1, 1, 1, CS.POST_EXTRA_BODIES), seen
        # No wave row: the budgetless fingerprint is the old, never-wrong fallback.
        con.execute("DELETE FROM candidate_wave")
        seen.clear()
        assert CS.current_wave_epoch(con) == "FAKE-EPOCH"
        assert seen and seen[-1] is None, seen
    finally:
        CS.inputs_epoch = saved
        con.close()


def check_searched_epoch_reads_the_budgeted_epoch():
    """DEFECT #2271: 96 units had settled trials under the child epoch and the loop saw 0.

    `searched_epoch` must ask for the epoch the factory writes (`current_wave_epoch`), not
    the budgetless one, or the "exhausted until the toolchain changes" park rule is dead.
    """
    import cand_search as CS
    import loop_state as LS

    con = sqlite3.connect(":memory:")
    con.execute("CREATE TABLE candidate_try(unit TEXT, epoch TEXT)")
    con.execute("INSERT INTO candidate_try VALUES ('main:a', 'BUDGETED')")
    con.execute("INSERT INTO candidate_try VALUES ('main:b', 'BUDGETLESS')")
    saved = CS.current_wave_epoch
    try:
        CS.current_wave_epoch = lambda con_: "BUDGETED"
        epoch, units = LS.searched_epoch(con)
        assert epoch == "BUDGETED", epoch
        assert units == {"main:a"}, units
    finally:
        CS.current_wave_epoch = saved
        con.close()
