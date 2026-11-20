#!/usr/bin/env python3
"""Reproducers for the candidate factory (tools/candidate_factory.py, tools/cand_search.py)."""
from __future__ import annotations

import argparse
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))


def check_select_units_excludes_known_build_breaking():
    """A unit on unit_sections' KNOWN_BUILD_BREAKING list can never install.

    The first pilot spent a slot on main:auto_03_801ED3EC_text, which came back size-equal and
    seq 100% and was still uninstallable (stale split row). It must not be selected at all.
    """
    import candidate_factory as CF
    import unit_sections

    # The deny table is DATA: it empties out as the units on it get fixed, and when it did
    # this test failed with "the fixture lost its subject" instead of testing the filter. Pin
    # the subject for the duration of the call (select_units imports the name at call time).
    saved = unit_sections.KNOWN_BUILD_BREAKING
    bad = "main:__known_bad_test"
    unit_sections.KNOWN_BUILD_BREAKING = {bad, "main:__also_bad_test"}
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT,"
                " functions INT)")
    con.execute("INSERT INTO unit VALUES ('main', '__known_bad_test', 'asm', 100, 1)")
    con.execute("INSERT INTO unit VALUES ('main', '__also_bad_test', 'asm', 100, 1)")
    con.execute("INSERT INTO unit VALUES ('main', '__ok_test', 'asm', 100, 1)")
    args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                              wave="unittest_wave", force=True, include_claimed=True,
                              limit=0)
    try:
        rows = CF.select_units(con, args)
    finally:
        unit_sections.KNOWN_BUILD_BREAKING = saved
    names = {f"{r['module']}:{r['name']}" for r in rows}
    assert bad not in names, names
    assert "main:__also_bad_test" not in names, names
    assert "main:__ok_test" in names, names


def check_packaged_verdict_decides_installable():
    """`cand_search` must not mark a row installable when the packaged object is not exact.

    It used to force installable=True whenever the chain reported after_ok, even when the
    re-measure of the packaged object disagreed - a false green that `--land` would submit.
    """
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "packaged_exact" in src, "the packaged re-measure is not consulted"
    assert "best[\"installable\"] = True" not in src, "the false green came back"


def check_select_units_skips_a_recently_searched_unit():
    """A new wave re-searched last wave's walls: factory2 spent 8 of 12 slots on factory1 units.

    A unit with a candidate row newer than the freshness window is skipped unless --force.
    """
    import time

    import candidate_factory as CF

    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT,"
                " functions INT)")
    # The freshness query filters `stale=0`, so the fixture must carry that column: without
    # it the query raised OperationalError, the blanket except swallowed it, `done` stayed
    # empty and the test passed for the wrong reason while the exclusion was untested.
    con.execute("CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT)")
    con.execute("INSERT INTO unit VALUES ('main', '__fresh_test', 'asm', 100, 1)")
    # A second, NEVER-searched unit: when the fresh set exhausts the factory re-sweeps
    # oldest-first ON PURPOSE (the cycle), so a one-unit fixture always comes back and would
    # assert the opposite of the current design. With a fresh unit present the window applies.
    con.execute("INSERT INTO unit VALUES ('main', '__stale_test', 'asm', 120, 1)")
    con.execute("INSERT INTO candidate VALUES ('oldwave', 'main:__fresh_test', ?, 0)",
                (time.time() - 60,))
    args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                              wave="freshness_wave", force=False, include_claimed=True,
                              limit=0)
    rows = CF.select_units(con, args)
    names = {r["name"] for r in rows}
    assert "__fresh_test" not in names, rows
    assert "__stale_test" in names, rows
    args.force = True
    rows = CF.select_units(con, args)
    assert "__fresh_test" in {r["name"] for r in rows}, rows


def check_flags_are_disabled_by_measured_yield():
    """A flag sweep with no gains in 5,108 tries must not keep the budget.

    All-time flags were productive (8,300 improvements / 24 installs), but the last install
    was auto_020952 and the last improvement auto63_061828.  auto110-120: 5,108 tries /
    6,260.5 s / 0 improved / 0 installed.  The gate is one flag; SFA_FLAGS_ENABLED=1 restores.
    """
    import cand_search as CS

    assert CS.FLAGS_ENABLED is False
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "and FLAGS_ENABLED and flags_allowed(best)" in src, \
        "the flag stage dispatch must respect the measured kill switch"


def check_close_exc_on_recompile_is_disabled_by_measured_yield():
    """A 25-try / 0-install / 3,887.7 s last-mile recompile must not keep the budget.

    Stage 3.41 recompiles every size-equal >=99.99 % non-exact body with
    `-Cpp_exceptions on`.  Measured 2026-11-20 (defect 1530): 25 tries, 0 improvements,
    0 installs, 3,887.7 CPU-s (avg 155.5 s) - 79 % of all slow close CPU, while the 17
    close installs came from the cheap tail/rung ladder.  auto123_142624: fn_80174A94
    spent 170.14 s to fall from 100/100 to 77.48; __init_data spent 145.08 s on a
    24-byte .init mismatch no flag can fix.  SFA_CLOSE_EXC_ON_ENABLED=1 restores it.
    """
    import cand_search as CS

    assert CS.CLOSE_EXC_ON_ENABLED is False, \
        "exc-on is a measured sink in the current regime; SFA_CLOSE_EXC_ON_ENABLED=1 restores it"
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert ("if CLOSE_EXC_ON_ENABLED and _on_flags is not None"
            " and time.time() < deadline - 12:" ) in src, \
        "the last-mile recompile must respect the measured kill switch"
    # exc_on_flags itself stays available: the tail rungs and the recipe ladder still use it.


def check_close_tail_failure_memo_stops_the_zero_yield_recompile():
    """The stage-3.41 tail ladder must memoize measured-failed (cell, rung) pairs.

    Measured 2026-11-20 (defect 1531): post-tail:tail / tail_surplus and the legacy
    rung:tail* ran 99 times with 0 improvements / 0 installs for 832.1 CPU-s.  Two
    units dominate and their cells are STABLE across waves: main:fn_80174A94 (sha1
    46c8210f, 12 tries / 2018.5 s, relocation-only residue) and main:__init_data
    (sha1 9bc5c73, 13 tries / 1936.2 s, source-level .init 168B vs 192B mismatch).
    The stage-0 close rungs already memoize; this ladder rebuilt the same 8-fixer
    tail chain every wave.  A failed cell must be skipped and a non-improving
    result recorded under lever='close_tail', so a new fixer (post_chain_sig) or an
    epoch bump invalidates it automatically.
    """
    import cand_search as CS

    assert CS.LEVER_MEMO_EPOCH.get("close_tail") == 1
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert ('_ctkey = lever_failure_key(unit, "close_tail", _ctsig)' in src
            and "if _lever_failure_get(_ctkey):" in src
            and '_lever_failure_put(_ctkey, unit, "close_tail", _ctsig' in src), \
        "the post-tail ladder must skip and record measured-failed cells"
    # The key must separate rungs and bodies: one failed rung must not silence a
    # different rung or a different body on the same unit, and close_tail must not
    # share the stage-0 close memo namespace.
    unit = "main:fn_80174A94"
    sig_tail = "46c8210f|GC/2.0p1|-O4,p|tail|base&&tail_fixers"
    sig_surplus = "46c8210f|GC/2.0p1|-O4,p|tail_surplus|base&&surplus_fixers"
    sig_other = "9bc5c73|GC/2.0p1|-O4,p|tail|base&&tail_fixers"
    k_tail = CS.lever_failure_key(unit, "close_tail", sig_tail)
    k_surplus = CS.lever_failure_key(unit, "close_tail", sig_surplus)
    k_other = CS.lever_failure_key(unit, "close_tail", sig_other)
    assert len({k_tail, k_surplus, k_other}) == 3, \
        "close_tail memo keys must separate rung and body"
    assert k_tail != CS.lever_failure_key(unit, "close", sig_tail), \
        "close_tail failures must not share the stage-0 close memo namespace"


def check_close_frontier_reopens_a_measured_body_under_no_reopen():
    """A >=95%-measured cell with stored source is an untried install verdict, not a repeat.

    Measured 2026-11-20: m5:fn_9_19B0 gained a 100 % size-equal cell at 09:10 but was
    cooldown-excluded by auto116-120; a direct probe closed it in 8.3 s (84.84 -> 100.0).
    Extending the gate to 95 % bought 4 objective gains over 11 open units.  The general
    reopen is disabled by --no-reopen, so this must work in that mode too.
    """
    import time

    import candidate_factory as CF

    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT,"
                " functions INT)")
    con.execute("CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT)")
    con.execute("CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL,"
                " size_equal INT, ts REAL)")
    con.execute("CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)")
    now = time.time()
    for name, status in (("__closefront_test", "asm"), ("__matched_test", "matched"),
                         ("__stale_test", "asm")):
        con.execute("INSERT INTO unit VALUES ('main', ?, ?, 100, 1)", (name, status))
        if name != "__stale_test":
            con.execute("INSERT INTO candidate VALUES ('oldwave', ?, ?, 0)",
                        (f"main:{name}", now - 60))
            con.execute("INSERT INTO body_measure VALUES (?, 'abc123', 98.0, 1, ?)",
                        (f"main:{name}", now - 30))
            con.execute("INSERT INTO w_cand_src VALUES (?, 'abc123', 'int x;')",
                        (f"main:{name}",))
    args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                              wave="closefront_wave", force=False, include_claimed=True,
                              limit=0, no_reopen=True)
    rows = CF.select_units(con, args)
    names = [r["name"] for r in rows]
    assert names[0] == "__closefront_test", names
    assert "__matched_test" not in names, "a matched unit is already in the build"
    # A direct test of the helper pins the epoch rule: an OLD cell must not reopen.
    con.execute("UPDATE body_measure SET ts=? WHERE unit='main:__closefront_test'",
                (now - 120,))
    assert CF.close_frontier_units(
        con, {"main:__closefront_test"},
        {"main:__closefront_test": now - 60}) == set()


def check_cycle_only_resweeps_units_with_newer_ledger_evidence():
    """A fresh-set-exhausted cycle must not pad a wave with unchanged units.

    auto122_125836 spent 341.9 CPU-s re-deriving the identical objective on 50/50 units
    for 0 installs after all 13 close-frontier units were claim-blocked.  Only units whose
    ledger moved after their last candidate row deserve a resweep slot; when none moved
    the exhaustion is surfaced instead of padding to --limit.
    """
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT,"
                " functions INT)")
    con.execute("CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT)")
    con.execute("CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)")
    con.execute("CREATE TABLE body_measure(unit TEXT, ts REAL)")
    con.execute("CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)")
    con.execute("CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)")
    for name in ("__newinfo_test", "__noinfo_test"):
        con.execute("INSERT INTO unit VALUES ('main', ?, 'asm', 100, 1)", (name,))
        con.execute("INSERT INTO candidate VALUES ('oldwave', ?, ?, 0)",
                    (f"main:{name}", now - 7200))
        con.execute("INSERT INTO body_measure VALUES (?, ?)",
                    (f"main:{name}", now - 7200))
    # Only one unit gained evidence after its candidate row.
    con.execute("INSERT INTO finding_unit VALUES ('main', '__newinfo_test', ?)",
                (now - 60,))
    args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                              wave="newinfo_wave", force=False, include_claimed=True,
                              limit=50, no_reopen=True)
    assert CF.information_frontier_units(
        con, {"main:__newinfo_test": now - 7200,
              "main:__noinfo_test": now - 7200}) == {"main:__newinfo_test"}
    rows = CF.select_units(con, args)
    assert [r["name"] for r in rows] == ["__newinfo_test"], [r["name"] for r in rows]
    # With no new evidence anywhere the gate surfaces exhaustion rather than padding.
    con.execute("DELETE FROM finding_unit")
    assert CF.select_units(con, args) == []
    saved = CF.NEW_INFO_CYCLE_ONLY
    CF.NEW_INFO_CYCLE_ONLY = False
    try:
        names = {r["name"] for r in CF.select_units(con, args)}
    finally:
        CF.NEW_INFO_CYCLE_ONLY = saved
    assert names == {"__newinfo_test", "__noinfo_test"}, names


def check_cycle_new_ledger_evidence_overrides_no_gain_cooldown():
    """A cooled unit whose ledger moved after its last candidate row must be selectable.

    auto124 passes 2-6 selected 0 units in ~450 s of spinning: 1,008 open units were
    no-net-cooled and the NEW-info gate filtered only the handful of NON-cooled units
    (which had no new evidence), so the 1,134 cooled-but-informed units were never
    reached.  `aged` is base minus no_gain; applying the evidence gate to `aged` alone
    makes cooldown hide exactly the units the gate exists to surface.  Cooldown is a
    cost guard, not a truth guard, so a newer finding/measurement re-opens the wall.
    """
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT)",
        "CREATE TABLE candidate_wave(wave TEXT, units INT, installable INT, started REAL,"
        " finished REAL, cpu_s REAL)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, size_equal INT,"
        " ts REAL)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
    ):
        con.execute(ddl)
    unit = "main:__cooled_informed_test"
    con.execute("INSERT INTO unit VALUES ('main','__cooled_informed_test','asm',100,1)")
    # Two completed waves whose latest is no better -> the no_gain cooldown query matches.
    for wave, ts in (("w1", now - 7200), ("w2", now - 60)):
        con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?)",
                    (wave, unit, ts, 0, 90.0, 1, 0))
        con.execute("INSERT INTO candidate_wave VALUES (?,1,0,?,?,0)", (wave, ts, ts))
    # Ledger evidence newer than the last candidate row: a fresh experiment, not a repeat.
    con.execute("INSERT INTO finding_unit VALUES ('main','__cooled_informed_test',?)",
                (now - 30,))
    args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                              wave="cooled_wave", force=False, include_claimed=True,
                              limit=50, no_reopen=True)
    rows = CF.select_units(con, args)
    assert [r["name"] for r in rows] == ["__cooled_informed_test"], [r["name"] for r in rows]
    # Remove the evidence: a cooled unit with no new ledger must still be excluded.
    con.execute("DELETE FROM finding_unit")
    assert CF.select_units(con, args) == []


def check_cycle_unchained_body_fallback_when_informed_pool_is_matched():
    """An unchained measured body is still work after the informed OPEN pool is consumed.

    auto125 pass 1 gained one unit; passes 1-2 consumed the only informed open units.  By
    pass 3, 1,100 units still had ledger evidence newer than their last candidate row but
    ALL 1,079 resolvable ones were already matched (0 open), so passes 3-9 selected 0 while
    304 open units owned unchained size-equal bodies.  The ladder already ranks those as
    untried experiments; the NEW-info gate must not drop them when ledger evidence runs
    dry.  The sole pass-1 gain (m9:tu_12_E8CC) was one of the 34 unchained-body units.
    """
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0)",
        "CREATE TABLE candidate_wave(wave TEXT, units INT, installable INT, started REAL,"
        " finished REAL, cpu_s REAL)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, size_equal INT,"
        " ts REAL, size_cand INT, size_retail INT, post TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
        "CREATE TABLE installable_handoff(unit TEXT)",
    ):
        con.execute(ddl)
    target = "main:__unchained_fallback_test"
    handed = "main:__handed_unchained_test"
    cutoff = "main:__old_cutoff_test"
    # The oldest candidate row sets information_frontier_units' scan cutoff.  Keep it
    # inside the 6 h freshness window so ALL units are 'done' and the cycle actually
    # runs, but older than the body measurements so none of them count as informed.
    # It has no unchained body, so it must never be selected by the fallback.
    con.execute("INSERT INTO unit VALUES ('main','__old_cutoff_test','asm',100,1)")
    con.execute("INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,installable) "
                "VALUES ('w0',?,?,0,80.0,0,0)", (cutoff, now - 1800))
    for unit, name in ((target, "__unchained_fallback_test"),
                       (handed, "__handed_unchained_test")):
        con.execute("INSERT INTO unit VALUES ('main',?,'asm',100,1)", (name,))
        # Two completed no-gain waves -> both units are no-net-cooled.
        for wave, ts in (("w1", now - 7200), ("w2", now - 60)):
            con.execute("INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,installable) "
                        "VALUES (?,?,?,0,90.0,1,0)", (wave, unit, ts))
            con.execute("INSERT INTO candidate_wave VALUES (?,1,0,?,?,0)", (wave, ts, ts))
        # A size-equal body that was measured and NEVER chained.  Its ts is between the
        # scan cutoff and this unit's last candidate row, so it is NOT "newer ledger
        # evidence" - only the unchained-body fallback can surface it.
        con.execute("INSERT INTO body_measure VALUES (?,?,90.0,1,?,100,100,'')",
                    (unit, "abc", now - 3600))
    # One of the two unchained units is already handed off as installable; re-finding it
    # is measured 0 net (auto95_135540) and must be excluded.
    con.execute("INSERT INTO installable_handoff VALUES (?)", (handed,))
    args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                              wave="unchained_wave", force=False, include_claimed=True,
                              limit=50, no_reopen=True)
    names = [r["name"] for r in CF.select_units(con, args)]
    assert names == ["__unchained_fallback_test"], names


def check_close_reverify_covers_the_95_to_99_band():
    """The 95-99 band was never re-verified, yet 11 open units own such cells with source.

    Bounded A/B on 2026-11-20 (SFA_CLOSE_MIN_SEQ=95, shape/spell off): 4 objective gains in
    ~200 s, including main:auto_fn_800B2C9C_text 89.09 -> 98.72.  A cell below the gate must
    still be refused, or every near-miss body becomes a fresh install attempt.
    """
    import cand_search as CS

    assert CS.CLOSE_MIN_SEQ == 95.0, "the measured 95% gate must be the default"
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE body_measure(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT,"
                " post TEXT, seq_exact REAL, folded_exact REAL, size_equal INT, ts REAL)")
    con.execute("CREATE TABLE candidate(unit TEXT, sha1 TEXT, built INT, asm_block INT,"
                " path TEXT)")
    con.execute("CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)")
    for sha, seq in (("near", 98.5), ("far", 94.0)):
        con.execute("INSERT INTO body_measure VALUES (?, ?, 'GC/2.6', '-O4,p', '', ?, ?, 1, 1)",
                    ("main:__closeband_test", sha, seq, seq))
        con.execute("INSERT INTO w_cand_src VALUES (?, ?, 'int x;')",
                    ("main:__closeband_test", sha))
    saved = CS.advisory_connect
    CS.advisory_connect = lambda: con
    try:
        bodies = CS._closeable_bodies("main:__closeband_test", limit=2)
    finally:
        CS.advisory_connect = saved
    assert [b["sha1"] for b in bodies] == ["near"], bodies


def check_post_allowed_reads_the_absolute_size_gap():
    """The size gap still matters, but only for a body whose words we cannot rank.

    Measured on wave factory10d (2026-11-17): the ratio gate (4 %) refuses a 96-byte body
    four words long.  The gate must refuse a 17-word body (452 vs 384 B) outright.  Since
    2026-11-18 the population that reaches this branch is only a body with NO block count,
    and all-time that population installed 0 units unless it was size-equal (55,378 chains /
    844,566 CPU-s, 0 installs), so a small NONZERO gap is refused too.
    """
    import cand_search as CS

    def body(cand, retail, blocks=None, size_equal=0, multiset=0):
        return {"size": {"cand": cand, "retail": retail}, "residual_blocks": blocks,
                "size_equal": size_equal, "multiset_equal": multiset, "seq_exact": 40.0}

    assert CS.post_allowed(body(129, 96)) is False, "33-byte gap must stay refused"
    assert CS.post_allowed(body(452, 384)) is False, "17-word gap must stay refused"
    # A small gap is not evidence of anything on its own: the words must match somewhere.
    assert CS.post_allowed(body(100, 96)) is False
    assert CS.post_allowed(body(100, 96, size_equal=1)) is True
    # The refusal has to NAME the measurement that refused it; the old ledger row said
    # "None residual blocks > 12" for every size-gap refusal.
    why = CS.post_refusal_reason(body(452, 384))
    assert "452" in why and "384" in why, why


def check_post_requires_zero_residual_blocks():
    """Only a word-aligned body gets a fixer chain: every install on record entered at 0.

    2026-11-18, over every post row that records its input tuple: 131 installs, all at
    residual_blocks == 0.  Bodies entering at 5-12 / 13-30 / 30+ cost 5,946 + 14,762 +
    23,331 CPU-s across 1,130 chains and installed none of them.
    """
    import cand_search as CS

    def body(blocks, **kw):
        row = {"size": {"cand": 400, "retail": 400}, "residual_blocks": blocks,
               "size_equal": 1, "multiset_equal": 1, "seq_exact": 100.0}
        row.update(kw)
        return row

    assert CS.POST_MAX_RESIDUAL_BLOCKS == 0
    assert CS.post_allowed(body(0)) is True
    assert CS.post_allowed(body(1)) is False
    assert CS.post_allowed(body(8)) is False, "size equality is not a licence at 8 blocks"
    assert CS.post_allowed(body(40, seq_exact=99.99)) is False


def check_memo_rows_always_carry_the_block_count():
    """The tuple's fifth term must be measured by EVERY producer, not just body_sweep.one.

    cf07 reached the post gate with no block count on 256 of 257 bodies because protofast's
    `_memo_record` and lanes' `_memo_measure` stored metrics() rows, and metrics() did not
    measure blocks.  A memo hit is served verbatim, so those NULL rows came back forever.
    """
    import body_report as BR

    src = (ROOT / "tools" / "body_report.py").read_text()
    ret = src[src.index("def metrics("):]
    ret = ret[:ret.index("\n\ndef ", 10)]
    assert '"residual_blocks": sum(' in ret, "metrics() must measure the block count"
    # ... and both other writers use metrics(), so they inherit it.
    for rel in ("tools/mcp/handlers/protofast.py", "tools/mcp/handlers/lanes.py"):
        text = (ROOT / rel).read_text()
        assert "BR.metrics(" in text, rel
    # A body_sweep tokenisation failure must not erase the metric's own count.
    bs = (ROOT / "tools" / "body_sweep.py").read_text()
    assert 'blocks = m.get("residual_blocks")' in bs

    # The fill-in helper must compile the body ONCE and only when the count is missing.
    cs = (ROOT / "tools" / "cand_search.py").read_text()
    assert "def ensure_block_count(" in cs
    assert "best = ensure_block_count(unit, best)" in cs


def check_near_close_bodies_get_a_longer_climb():
    """The reserved and spent climb budget must agree, and only >=95 earns the long climb.

    All 589 climb trials, banded by entry seq: >=95 is the only band that ever installed
    (5 installs / 9 improvements / 98 trials); 85-95 spent 187,461 CPU-s for 10 improvements
    and no install, so it must NOT get the long budget or the eligibility.
    """
    import cand_search as CS

    assert CS.WORD_CLIMB_MIN_SEQ == 95.0, CS.WORD_CLIMB_MIN_SEQ
    assert CS.word_climb_budget({"seq_exact": 94.9, "size_equal": 1}) == CS.WORD_CLIMB_BUDGET
    assert CS.word_climb_budget({"seq_exact": 95.0, "size_equal": 1}) == CS.WORD_CLIMB_BUDGET_NEAR
    assert CS.word_climb_budget({"seq_exact": 95.0, "size_equal": 0}) == CS.WORD_CLIMB_BUDGET
    assert CS.WORD_CLIMB_BUDGET_NEAR > CS.WORD_CLIMB_BUDGET
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "word_climb_budget(best) + 25.0" in src, "the post reserve and the spend drifted"
    assert "seq>=95   98 trials   9 improved   5 installs" in src, "the band table is gone"


def check_body_text_suffix_uses_the_c_spelling():
    """A multi-function body with one linkage wrapper must compile as C, not C++.

    main:auto_03_801147AC_text: the `.cp` compile mangled all eight functions; stripping the
    single `extern "C"` and compiling as C defined every symbol with none missing/extra.
    """
    import cand_search as CS

    multi = ('extern u8 *g;\nextern "C" s32 fn_A(void) { return 0; }\n'
             'u32 fn_B(void) { return 1; }\n')
    text, suffix = CS.body_text_suffix(multi)
    assert suffix == ".c", suffix
    assert 'extern "C"' not in text
    cpp = 'class A { public: int x; };\nextern "C" int fn(void) { return 0; }\n'
    assert CS.body_text_suffix(cpp)[1] == ".cp"
    plain = "int fn(void) { return 0; }\n"
    assert CS.body_text_suffix(plain) == (plain, ".c")
    block = 'extern "C" {\nint fn(void) { return 0; }\n}\n'
    assert CS.body_text_suffix(block)[1] == ".cp", "a linkage block must not be stripped"


def check_close_tier_leads_on_low_sequence_size_equal_bodies():
    """The `all,close` tier must be the FIRST experiment on its own population.

    Measured 2026-11-17 over every `auto*` post row: the tier improved 18 of the 18 times it
    ran (1 install) against 2,284 improvements in 55,516 rows (4.1 %) for every other chain,
    and 14 of 14 on this band.  The band is also the stage's largest cost bucket (11,301
    chains, 495 improvements, 107,507 CPU-s, 217 CPU per improvement).  Pass auto59_195014
    spent 1,656 s of its 2,004 s post CPU on seven of them and reached the tier on none.
    """
    import cand_search as CS

    base = {"size_equal": 1, "multiset_equal": 0, "seq_exact": 54.71}
    assert CS.close_tier_first(base) is True
    assert CS.close_tier_first({**base, "seq_exact": 79.99}) is True
    assert CS.close_tier_first({**base, "seq_exact": 80.0}) is False
    assert CS.close_tier_first({**base, "multiset_equal": 1}) is False
    assert CS.close_tier_first({**base, "size_equal": 0}) is False
    assert CS.close_tier_first(None) is False
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert 'primary_fixes, primary_order = ["all", "close"], "explicit"' in src, \
        "the close tier no longer leads on its population"
    # ... and the chain that did NOT run becomes the fallback: repeating the tier is waste.
    assert "_fb_fixes = (fixers or None) if _tier_first else None" in src, \
        "the fallback repeats the tier instead of running the plan chain"


def check_same_cell_requires_the_recipe():
    """Same text is not the same cell: the recipe decides size equality.

    m5:fn_9_F18's prior-best body and its size-equal cell share sha1 d8996a18; only the
    GC/1.3 -O4,p -sdata 0 -sdata2 0 recipe plus that cell's chain measured 565 B == retail.
    """
    import cand_search as CS

    a = {"sha1": "aa", "compiler": "GC/1.3", "flags": ["-O4,p"], "post": ""}
    assert CS.same_cell(a, dict(a)) is True
    assert CS.same_cell(a, {**a, "flags": ["-O4,s"]}) is False
    assert CS.same_cell(a, {**a, "compiler": "GC/2.6"}) is False
    assert CS.same_cell(a, {**a, "post": "all"}) is False
    assert CS.same_cell(a, {**a, "sha1": "bb"}) is False


def check_stored_size_equal_body_is_adopted():
    """A size-unequal unit with a stored size-equal body must adopt it before the ladder.

    22 of 787 open size-unequal units already own a body measured at retail's length; the
    post corpus loop rejected them on positional pct before the tuple was consulted.
    """
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "A STORED SIZE-EQUAL BODY BEATS ANY EDIT" in src
    assert "_stored_size_equal_bodies" in src, "the chain-inclusive corpus helper is gone"
    assert "corpus-size-equal" in src, "the adoption step is gone"
    # Both materialisers must carry the stale-path fallback: m5:fn_9_F18 owns two
    # size-equal cells reachable only through the climb store.
    assert src.count('_climb_glob(row["sha1"], row["path"])') >= 2, \
        "a materialiser lost the climb-store fallback"


def check_size_gap_tiers_the_sweep_order():
    """Size-unequal bodies within 32 B of retail must come before far ones.

    788 of 1,042 open units are size-unequal; 530 are within 32 B. Only those can be made
    installable by the size-fixing chain, so sequence alone must not outrank the gap.
    """
    import candidate_factory as CF

    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE best_candidate(unit TEXT, module TEXT, name TEXT,"
                " size_equal INT, multiset_equal INT, seq_exact REAL, folded_exact REAL)")
    con.execute("CREATE TABLE unit(module TEXT, name TEXT, text_size INT)")
    con.execute("CREATE TABLE body_measure(unit TEXT, ts REAL, size_cand INT, size_retail INT)")
    for unit, se, seq, gap in (("main:C", 1, 50.0, None),
                               ("main:B", 0, 70.0, 4),
                               ("main:A", 0, 85.0, 60)):
        con.execute("INSERT INTO best_candidate VALUES (?,?,?,?,?,?,?)",
                    (unit, "main", unit.split(":")[1], se, 0, seq, seq))
        con.execute("INSERT INTO unit VALUES ('main', ?, 512)", (unit.split(":")[1],))
        if gap is not None:
            con.execute("INSERT INTO body_measure VALUES (?,?,?,?)",
                        (unit, 1.0, 512 + gap, 512))
    rows = [{"module": "main", "name": n, "text_size": 512} for n in ("A", "B", "C")]
    best = CF._order_by_body_score(con, rows, "best")
    assert [r["name"] for r in best] == ["C", "B", "A"], [r["name"] for r in best]
    worst = CF._order_by_body_score(con, rows, "worst")
    assert [r["name"] for r in worst] == ["A", "B", "C"], [r["name"] for r in worst]


def check_size_unequal_bodies_get_the_size_levers():
    """A size-unequal body must get the fixpoint and the size-changing recipe/flag ladder.

    No word-level fixer can install a body whose .text is the wrong LENGTH; the fixpoint
    trades words, and a different compiler/flags can change the emitted size.
    """
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert 'fixers.insert(0, "insdel_to_fixpoint")' in src, "size fix no longer runs first"
    assert 'or not best.get("size_equal"))' in src, "recipe/flags are still gated on shape"


def check_lift_modes_cover_the_mid_sequence_band():
    """Every band must be explicit; a missing `else` used to fall back to six modes.

    Measured on pass auto50_155947: 42 of 50 units sat at 60-80 % and got no reconstruction
    at all. The 60-80 band gets passes3+no-frame. Measured auto117_084527 (0-net, avg seq
    62.51): 40-60 % bodies are still shape-wrong (control flow), so they get restructuring
    modes (gotos/passes1/passes3/no-spill/no-frame) while 60-80 stays narrow; >=80 gets none
    (word-level, the climb's job); a far size gap keeps its own set.
    """
    import cand_search as CS

    assert CS.lift_modes_for(None) == ["gotos", "passes1", "void", "no-andor", "no-frame"]
    assert CS.lift_modes_for({"built": True, "seq_exact": 30}) == \
        ["gotos", "passes1", "passes3", "no-spill", "no-unk", "no-frame"]
    assert CS.lift_modes_for({"built": True, "seq_exact": 50, "size_equal": 0}) == \
        ["gotos", "passes1", "passes3", "no-spill", "no-frame"]
    assert CS.lift_modes_for({"built": True, "seq_exact": 75, "size_equal": 1}) == \
        ["passes3", "no-frame"]
    assert CS.lift_modes_for({"built": True, "seq_exact": 85, "size_equal": 1}) == []
    assert CS.lift_modes_for({"built": True, "seq_exact": 75, "size_equal": 0,
                              "size": {"cand": 452, "retail": 384}}) == \
        ["passes3", "no-unk", "no-frame"]
    assert CS.lift_modes_for({"built": True, "seq_exact": 55, "size_equal": 0,
                              "size": {"cand": 452, "retail": 384}}) == \
        ["passes3", "no-unk", "no-frame"]


def check_size_far_body_gets_a_relift():
    """A sequence-near body whose .text is far from retail's length must still get m2c modes.

    Before this gate, `lift_modes` was empty for every body at seq >= 40, so a 75 % body that
    was 17 words long could never be reconstructed again.  The modes are ~1-2 s each.
    """
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "lift_modes_for" in src, "the size-gap lift gate is gone"
    assert "POST_SMALL_GAP_BYTES" in src, "the absolute gap bound is gone"
    assert "_small_size_gap" in src, "the fixpoint rung gate is gone"


def check_winning_body_is_materialised_under_scratch_cand():
    """A winner produced by permute_run must be copied into scratch/cand before it is persisted.

    Candidate rows pointing at tools/scratch/permute/... are what `factory_audit` reports as
    `scratch-only` errors, and a cleanup of that directory can delete the body an installable
    row names.
    """
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "EVERY FACTORY ARTIFACT LIVES UNDER" in src, "the materialisation step is gone"


def check_normalise_flags_collapses_repeated_groups():
    """A ladder line must not carry the same flag group N times.

    factory40b closed main:fn_801D919C with `-sdata 0 -sdata2 0` repeated eleven times: the
    ladder appends a fragment per rung, so the winner's flag string grew.  measure() keys its
    cells on the exact string, so each copy is a separate compile and a separate rate row.
    """
    import cand_search as CS

    dup = ("-O4,s -Cpp_exceptions off -opt nopropagation -sdata 0 -sdata2 0 "
           "-sdata 0 -sdata2 0 -fp_contract off -sdata 0 -sdata2 0")
    assert CS.normalise_flags(dup) == \
        "-O4,s -Cpp_exceptions off -opt nopropagation -sdata 0 -sdata2 0 -fp_contract off"
    # Different values of the same switch are NOT duplicates.
    assert CS.normalise_flags("-opt nopropagation -opt nocse") == \
        "-opt nopropagation -opt nocse"
    assert CS.normalise_flags("-O4,p") == "-O4,p"
    assert CS.normalise_flags("") == ""


def check_alternate_post_body_is_off_by_default():
    """The worst-yield lever must stay off unless asked for.

    Eight waves, 135 alternate chains, 20,502 CPU-s: two tuple improvements, zero installs.
    The best body's chains produced every improvement and all three closures in the same
    waves, and the post stage is 88 % of a pass's CPU.
    """
    import cand_search as CS

    assert CS.POST_EXTRA_BODIES == 0, "the alternate-body chain came back on by default"
    assert CS.POST_SMALL_GAP_BYTES == 32, "the small-gap allowance changed silently"


def check_exc_on_flags_turns_the_pair_on():
    """`-Cpp_exceptions off` must become `on`, not be skipped because the token exists.

    factory1k: the stored recipe carries the OFF pair, so a token test skipped the one lever
    that can make the compiler emit the `.extab`/`.extabindex` retail owns.
    """
    import cand_search as CS

    assert CS.exc_on_flags(["-O4,p", "-Cpp_exceptions", "off"]) == \
        ["-O4,p", "-Cpp_exceptions", "on"]
    assert CS.exc_on_flags(["-O4,p"]) == ["-O4,p", "-Cpp_exceptions", "on"]
    assert CS.exc_on_flags(["-O4,p", "-Cpp_exceptions", "on"]) is None
    assert CS.exc_on_flags(["-O4,s", "-Cpp_exceptions", "off", "-sdata", "0"]) == \
        ["-O4,s", "-sdata", "0", "-Cpp_exceptions", "on"]
    assert CS.exc_on_flags([]) == ["-Cpp_exceptions", "on"]


def check_exact_body_gets_the_last_mile_after_post():
    """A body that post makes byte-exact must get the exception flag and the packaging tail.

    Measured on factory20c: main:auto_fn_800C93A0_text reached size+multiset equal, seq 100
    inside `post: all+close` and was persisted with blocker `extab` because stage 0 (which
    owns the tail) runs before the body exists, and because `-Cpp_exceptions off` cannot
    emit the exception tables retail owns.
    """
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "THE LAST MILE ON A BODY THIS WAVE JUST MADE EXACT" in src
    assert '"exc-on"' in src, "the exception-flag lever is gone"
    assert '"post-tail:' in src, "the packaging tail after post is gone"
    assert "_text_exact" in src, "the post chain is allowed to run on a text-exact body"


def check_word_climb_budget_is_reserved_from_the_post_stage():
    """The source climb must be eligible exactly on the size-equal near-exact population.

    Measured on wave factory10e (2026-11-17): eight size-equal bodies at 86-97 % sequence
    had `word_climb` run on NONE of them, because two full post chains per unit consumed the
    420 s budget first.  The predicate below is what the post stage consults to reserve the
    climb's budget and skip its low-yield alternate body.
    """
    import cand_search as CS

    def body(se=1, seq=97.0, cand=None, retail=None):
        b = {"size_equal": se, "seq_exact": seq}
        if cand is not None:
            b["size"] = {"cand": cand, "retail": retail}
        return b

    assert CS.word_climb_eligible(body()) is True
    assert CS.word_climb_eligible(body(se=0, seq=97.0)) is False, "size-equal gate"
    assert CS.word_climb_eligible(body(se=1, seq=94.9)) is False, "sequence gate"
    assert CS.word_climb_eligible(body(se=1, seq=95.0)) is True, "the >=95 band is climbable"
    assert CS.word_climb_eligible(body(), stage_on=False) is False, "stage gate"
    # The 80-95 band is NOT climbable: 474 trials there bought 14 improvements and 0 installs
    # for 199 k CPU-s, while every climb install came from >=95.
    assert CS.word_climb_eligible(body(se=1, seq=80.0)) is False
    # A few words off retail is NOT climbable either: the climb cannot change length, so on
    # a size-unequal body it cannot install (98 climbs / 10,708 s / 2 improvements / 0
    # installs over two passes).  Size-unequal bodies keep the size levers instead.
    assert CS.word_climb_eligible(body(se=0, seq=80.0, cand=100, retail=96)) is False
    assert CS.word_climb_eligible(body(se=1, seq=95.0)) is True
    assert CS.word_climb_eligible(body(se=0, seq=71.9, cand=100, retail=96)) is False
    assert CS.word_climb_eligible(body(se=0, seq=92.0, cand=452, retail=384)) is False
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "wc_pending" in src, "the post stage does not reserve the climb budget"
    assert "not wc_pending" in src, "the low-yield alternate body is not skipped"


def check_word_climb_runs_despite_post_chain_block_gate():
    """A fixer-chain gate must not block the word climb on its own population.

    Measured auto116_072934 (2026-11-20): 16/45 size-equal bodies at seq 70-100 were
    word_climb-eligible but post_allowed=False (residual_blocks > 12), so the dispatch
    required both and the climb never ran (1 try / 0.1 s total). post_allowed gates fixer
    chains by block count; the climb moves words at the source level and must dispatch on
    its own eligibility when the body is not text-exact packaging.
    """
    import cand_search as CS

    # seq 95.2, 20 residual blocks: fixer chains refused, climb must still be admissible.
    b = {"size_equal": 1, "seq_exact": 95.2, "residual_blocks": 20}
    assert CS.word_climb_eligible(b) is True
    assert CS.post_allowed(b) is False, "fixer-chain gate must stay in place"
    text_exact = bool(b.get("size_equal") and float(b.get("seq_exact") or 0) >= 99.99)
    assert text_exact is False
    assert CS.word_climb_eligible(b, _stage_on("word_climb") if False else True) is True
    # Effective climb dispatch condition (mirrors cand_search): eligible, not text-exact.
    assert CS.word_climb_eligible(b) and not text_exact

    # Text-exact packaging body: climb should not be dispatched there.
    b2 = {"size_equal": 1, "seq_exact": 100.0, "residual_blocks": 0}
    text_exact2 = bool(b2.get("size_equal") and float(b2.get("seq_exact") or 0) >= 99.99)
    assert text_exact2 is True
    assert CS.word_climb_eligible(b2) is True
    assert not (CS.word_climb_eligible(b2) and not text_exact2)

    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "post_allowed still gates fixer chains" in src or "Not gated on post_allowed" in src,         "word_climb dispatch must not be fenced by post_allowed"


def check_saturated_units_get_a_new_experiment_not_a_skip():
    """A unit saturated for the current chain must be re-ranked, never dropped.

    Measured 2026-11-18: 101,392 size-equal bodies are measured and never chained (2,030
    units); only 291 units have a body that has ever been chained.  So saturation on the
    current body is a reason to try an UNCHAINED one first, not to skip the unit.
    """
    import sqlite3 as sq

    import candidate_factory as CF

    assert CF.SATURATED_STREAK == 3, CF.SATURATED_STREAK
    con = sq.connect(":memory:")
    con.execute("CREATE TABLE candidate(unit TEXT, ts REAL, size_equal INT, "
                "multiset_equal INT, seq_exact REAL, folded_exact REAL)")
    for i in range(3):
        con.execute("INSERT INTO candidate VALUES(?,?,?,?,?,?)",
                    ("m:flat", 1000.0 + i, 1, 0, 54.71, 54.71))
    for i, seq in enumerate((50.0, 55.0, 60.0)):
        con.execute("INSERT INTO candidate VALUES(?,?,?,?,?,?)",
                    ("m:climbing", 1000.0 + i, 1, 0, seq, seq))
    old = CF._fixer_mtimes
    try:
        CF._fixer_mtimes = lambda: {"some_fixer": 1.0}          # older than every attempt
        assert CF._ladder_saturated_units(con) == {"m:flat"}
        CF._fixer_mtimes = lambda: {"some_fixer": 9999.0}       # a fixer changed after them
        assert CF._ladder_saturated_units(con) == set(), "a touched fixer must re-open them"
    finally:
        CF._fixer_mtimes = old

    con2 = sq.connect(":memory:")
    con2.execute("CREATE TABLE body_measure(unit TEXT, sha1 TEXT, size_cand INT, "
                 "size_retail INT, post TEXT)")
    con2.execute("INSERT INTO body_measure VALUES('m:flat','a',100,100,'')")
    con2.execute("INSERT INTO body_measure VALUES('m:climbing','b',100,100,'all+close')")
    assert CF._units_with_unchained_bodies(con2) == {"m:flat"}

    src = (ROOT / "tools" / "candidate_factory.py").read_text()
    assert "ranked first" in src, "saturated units are not re-ranked by untried experiment"
    assert "if full in saturated:\n                continue" not in src, \
        "saturated units are being skipped instead of re-ranked"
    cs = (ROOT / "tools" / "cand_search.py").read_text()
    assert "never had a chain run on them" in cs, "the corpus-window measurement is gone"


def check_rung_attempts_are_recorded():
    """A measured chain rung must leave a row, or the ledger cannot say what was tried.

    Measured 2026-11-18: 1,027 of 1,027 units showed 5-7 named rungs absent from their
    strategy strings, and an untried rung was indistinguishable from a tried-and-refused one
    because the post row keeps the plan chain's name.
    """
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert '"strategy": f"rung:{_rung}"' in src, "a rung attempt writes no ledger row"
    # The rung row must be written before the after_ok branch, so a refused rung is recorded.
    i_rung = src.index('"strategy": f"rung:{_rung}"')
    i_ok = src.index('if _lt.get("after_ok"):', i_rung)
    assert i_rung < i_ok, "the rung row is written only on success"
    # The corpus window (92 % improvement rate) must not be starved by the rung ladder:
    # measured on auto66_083102, 24 rung rows and 0 improvements left the corpus stage no time.
    assert "_corpus_reserve" in src, "the rung ladder can starve the corpus stage"
    assert src.count("deadline - _corpus_reserve") >= 2, \
        "the reserve is computed but neither the gate nor the loop honours it"


def check_p_order_falls_back_to_the_live_body_tuple():
    """`--order p` with a stale snapshot must not silently become size-ascending.

    Measured 2026-11-17 (wave factory10d): the snapshot was 3.5 h old, so `--order p` opened
    the ten smallest units - the order the smart-loop audit measures as the worst of the
    three.  The fallback must prefer the CURRENT body tuple: a 900-byte size-equal body is a
    better bet than a 100-byte far one.
    """
    import candidate_factory as CF

    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE smart_loop_unit_state(unit TEXT, p_install REAL, updated REAL)")
    con.execute("CREATE TABLE best_candidate(unit TEXT, module TEXT, name TEXT,"
                " size_equal INT, multiset_equal INT, seq_exact REAL, folded_exact REAL)")
    con.execute("CREATE TABLE unit(module TEXT, name TEXT, text_size INT)")
    # Snapshot is five hours old: stale by the two-hour rule.
    con.execute("INSERT INTO smart_loop_unit_state VALUES ('main:far', 0.99, ?)",
                (__import__("time").time() - 5 * 3600,))
    con.execute("INSERT INTO best_candidate VALUES ('main:far','main','far',0,0,10,0)")
    con.execute("INSERT INTO best_candidate VALUES ('main:near','main','near',1,1,100,100)")
    con.execute("INSERT INTO unit VALUES ('main','far',100)")
    con.execute("INSERT INTO unit VALUES ('main','near',900)")
    rows = [{"module": "main", "name": "far", "text_size": 100},
            {"module": "main", "name": "near", "text_size": 900}]
    out = CF._order_by_probability(con, rows)
    assert out[0]["name"] == "near", out
    # A FRESH snapshot is evidence and wins: p_install says `far`, so `far` goes first.
    con.execute("UPDATE smart_loop_unit_state SET updated=?",
                (__import__("time").time(),))
    out = CF._order_by_probability(con, rows)
    assert out[0]["name"] == "far", out



def check_corpus_window_is_diverse_and_advances():
    """The post corpus window must draw one body per raw tuple and never re-chain a body.

    Measured 2026-11-18 (wave cf01): 80 corpus chains over 10 units, every unit's eight bodies
    from ONE raw (seq, folded) class, each landing on an identical tuple, 0 improved.  On
    m8:fn_11_39544 one body per class chained to 87.45/87.64/88.03/88.42 against best 87.64.
    And 269 (unit, body) pairs had been re-chained in two or more waves.
    """
    import cand_search as CS

    rows = ([{"seq": 36.49, "folded": 76.25, "sha1": f"a{i}"} for i in range(52)]
            + [{"seq": 36.29, "folded": 76.83, "sha1": "b"},
               {"seq": 36.29, "folded": 76.45, "sha1": "c"},
               {"seq": 36.1, "folded": 75.87, "sha1": "d"}])
    out = CS.diverse_by_raw_tuple(rows, 4)
    keys = [(r["seq"], r["folded"]) for r in out]
    assert len(set(keys)) == 4, keys
    assert keys[0] == (36.29, 76.83), "the best raw folded score must lead"
    # a thin inventory still fills the window from the tail
    assert len(CS.diverse_by_raw_tuple(rows[:3], 3)) == 3
    assert CS.diverse_by_raw_tuple(rows, 0) == []
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "diverse=True" in src and "skip_prefixes=corpus_chained_prefixes(unit)" in src, \
        "the post corpus window is not diverse or does not skip chained bodies"
    assert "_better(_cand, _incumbent)" in src, \
        "a stored-body chain is compared with the entry best, so a weaker later win replaces a stronger one"


def check_corpus_window_groups_by_object_and_stops_on_a_fixpoint():
    """Stored bodies are grouped by compiled object, and the window stops at a fixpoint.

    Measured 2026-11-18: 101,550 unchained size-equal bodies are ~12,608 objects (scores +
    opcode bag), and 58 of 74 historical corpus windows landed every chain on one tuple.
    """
    import cand_search as CS

    a = {"seq": 50.0, "folded": 60.0, "pct": 70.0, "classes": "{x}", "obj_sha": None}
    b = dict(a, classes="{y}")                     # same scores, different opcode bag
    c = dict(a, obj_sha="o1")
    d = dict(b, obj_sha="o1")                      # different proxy, same stored object
    assert CS.object_key(a) != CS.object_key(b)
    assert CS.object_key(c) == CS.object_key(d)
    out = CS.diverse_by_raw_tuple([a, b, dict(a)], 2)
    assert {CS.object_key(r) for r in out} == {CS.object_key(a), CS.object_key(b)}

    t = (1, 0, 87.64, 87.64)
    assert not CS.corpus_window_converged([(t, False), (t, False)], 3)
    assert CS.corpus_window_converged([(t, False)] * 3, 3)
    assert not CS.corpus_window_converged([(t, False), (t, True), (t, False)], 3)
    assert not CS.corpus_window_converged([(t, False), ((1, 0, 88.0, 88.0), False),
                                           (t, False)], 3)
    assert not CS.corpus_window_converged([(t, False)] * 5, 0), "0 disables the stop"
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "corpus_window_converged(_corpus_seen)" in src
    bs = (ROOT / "tools" / "body_sweep.py").read_text()
    assert bs.index('m["obj_sha"] = obj_sha') < bs.index("MEMO.record("), \
        "obj_sha must be computed before the memo write or body_measure never stores it"


def check_a_winning_corpus_body_can_be_packaged():
    """A stored body that wins the corpus window must carry `src` into packaging.

    Measured on cf02 (2026-11-18): main:auto_fn_80103C58_text's stored body b66b49e1 chained
    to ok=True / 100 % and the close was lost to `KeyError: 'src'` because the corpus row only
    had `path`.
    """
    import cand_search as CS

    b = CS.corpus_row_as_body({"path": "x/y.c", "sha1": "abc", "compiler": "GC/2.6"})
    assert b["src"] == "x/y.c" and b["src_sha1"] == "abc" and b["compiler"] == "GC/2.6"
    try:
        CS.corpus_row_as_body({"sha1": "abc"})
    except ValueError:
        pass
    else:
        raise AssertionError("a row with no file must fail loudly, not package nothing")
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "body = hb " not in src and "body = corpus_row_as_body(hb)" in src


def check_post_chain_cells_are_memoised():
    """A repeated (body, recipe, request, inputs) chain cell is served, not re-run.

    Measured on cf04 (2026-11-18): 37 of 41 plan chains were exact re-runs, 4,288 CPU-s (81 % of
    post), and none of the 3 post improvements came from a re-run.
    """
    import sqlite3 as sq
    import tempfile

    import cand_search as CS

    k = CS.post_chain_memo_key
    base = k("t:u", "int x;", ["all"], "canonical", "GC/2.6", ["-O4,p"])
    assert base == k("t:u", "int x;", ["all"], "canonical", "GC/2.6", ["-O4,p"])
    for other in (k("t:u", "int y;", ["all"], "canonical", "GC/2.6", ["-O4,p"]),
                  k("t:u", "int x;", ["all", "close"], "canonical", "GC/2.6", ["-O4,p"]),
                  k("t:u", "int x;", ["all"], "explicit", "GC/2.6", ["-O4,p"]),
                  k("t:u", "int x;", ["all"], "canonical", "GC/1.3", ["-O4,p"]),
                  k("t:u", "int x;", ["all"], "canonical", "GC/2.6", ["-O4,s"]),
                  k("t:v", "int x;", ["all"], "canonical", "GC/2.6", ["-O4,p"])):
        assert other != base, "a different input must be a different cell"
    calls = []

    def fake(unit, src, fixes=None, order="canonical", compiler=None, flags=None, **kw):
        calls.append(fixes)
        return {"after_ok": False, "after_pct": 42.0, "command": "cmd", "steps": [1] * 99}

    f = tempfile.NamedTemporaryFile("w", suffix=".c", delete=False)
    f.write("int memo_probe_%d;" % id(calls))
    f.close()
    hits = [0]
    wrapped = CS.memoised_post_chain(fake, hits)
    try:
        a = wrapped("test:memo_probe", f.name, fixes=["all"], compiler="GC/2.6", flags=["-O4,p"])
        b = wrapped("test:memo_probe", f.name, fixes=["all"], compiler="GC/2.6", flags=["-O4,p"])
        assert len(calls) == 1 and hits[0] == 1, (calls, hits)
        assert b["memo_hit"] and b["after_pct"] == 42.0 and b["command"] == "cmd"
        assert "steps" not in b, "the memo stores the slim result only"
        wrapped("test:memo_probe", f.name, fixes=["close"], compiler="GC/2.6", flags=["-O4,p"])
        assert len(calls) == 2, "a different request must run"
    finally:
        con = sq.connect(str(ROOT / "scratch" / "data" / "project.db"), timeout=30)
        con.execute("DELETE FROM post_chain_memo WHERE unit='test:memo_probe'")
        con.commit()
        con.close()
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "post_chain = memoised_post_chain(post_chain, chain_memo_hits)" in src


def check_failed_levers_are_memoised():
    """A lever that produced no accepted gain must not be re-paid on the next wave.

    Measured auto118 (2026-11-20, 12 waves, 0 installable): word_climb 20 tries / 3,026 s /
    0 improved (same bodies 3-4 times, identical equal-word verdicts), close 62 tries /
    1,550 s / 0 improved (main:fn_80174A94 re-packaged 35 times / 1,248 s, a split artefact).
    The memo is keyed to post_chain_sig(), so adding a fixer reopens the lever.
    """
    import sqlite3 as sq
    import cand_search as CS

    k = CS.lever_failure_key
    base = k("t:u", "word_climb", "sha|GC/2.6|-O4,p")
    assert base == k("t:u", "word_climb", "sha|GC/2.6|-O4,p")
    for other in (k("t:u", "close", "sha|GC/2.6|-O4,p"),
                  k("t:u", "word_climb", "sha2|GC/2.6|-O4,p"),
                  k("t:v", "word_climb", "sha|GC/2.6|-O4,p")):
        assert other != base, "a different lever/body/unit must be a different cell"

    # word_climb_sig is the body+recipe cell: changed sha, compiler or flags reopen it.
    b = {"src_sha1": "abc", "effective_compiler": "GC/2.6", "flags": ["-O4,p"]}
    sig = CS.word_climb_sig(b)
    assert sig == CS.word_climb_sig(dict(b))
    assert CS.word_climb_sig(dict(b, src_sha1="def")) != sig
    assert CS.word_climb_sig(dict(b, effective_compiler="GC/1.3")) != sig
    assert CS.word_climb_sig(dict(b, flags=["-O4,s"])) != sig

    unit = "test:failed_lever_probe"
    try:
        assert CS._lever_failure_get(base) is False
        CS._lever_failure_put(base, unit, "word_climb", "sig", "probe")
        assert CS._lever_failure_get(base) is True
        key2 = k(unit, "close", "probe")
        CS._lever_failure_put(key2, unit, "close", "probe", "probe")
        assert CS._lever_failure_get(key2) is True
    finally:
        con = sq.connect(str(ROOT / "scratch" / "data" / "project.db"), timeout=30)
        con.execute("DELETE FROM lever_failure_memo WHERE unit=?", (unit,))
        con.commit()
        con.close()

    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "if _climb_here and word_climb_exhausted(unit, best):" in src, \
        "word_climb dispatch must consult the failed-lever memo"
    assert "word_climb_record_failure(unit, best, _wc_verdict)" in src, \
        "an unaccepted climb must be recorded as a failure"
    assert "if _lever_failure_get(_ckey):" in src, \
        "close reverify must skip a measured-failure cell"
    assert "_lever_failure_put(_ckey, unit, \"close\", _csig" in src, \
        "a failed reverify must be recorded"


def check_word_climb_accepts_with_the_scoring_chain():
    """The winner must be measured with the chain the variants were scored with.

    Measured auto119_112505: 7 climbs / 813.7 s / 0 accepted. word_climb.build_obj counts
    equal .text words on an object compiled with `post=_pst`, but the acceptance measurement
    used post="", so "10/127 -> 83/127 equal words" still lost to best's chained seq_exact.
    A stale failure recorded under the buggy measurement must also self-invalidate via the
    per-lever epoch when the acceptance logic changes.
    """
    import cand_search as CS

    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "_timed_measure(_p, _comp, _flg, _pst)" in src, \
        "the climbed body must be measured with the chain the climb scored"
    assert 'fixes=["all", "close"]' in src, "the last-mile close fallback must remain"
    assert CS.LEVER_MEMO_EPOCH["word_climb"] >= 2, \
        "the acceptance-chain fix must invalidate failures recorded by the buggy path"
    assert CS.lever_failure_key("u", "word_climb", "sig") != \
        CS.lever_failure_key("u", "close", "sig")   # still keyed per lever


def check_word_climb_is_disabled_by_measured_yield():
    """A lever with zero recent gains must not keep the budget from the working stages.

    Measured 2026-11-20: 138 climbs since auto56, 0 improved, 14,696 CPU-s; auto118
    3,025.9 s/20/0 and auto119_112505 813.7 s/7/0. The last installable gain came from
    close reverify (auto117_081509, 11.11 s). The body-class predicate is unchanged; the
    dispatch and budget reservation are switched off together by one flag.
    """
    import cand_search as CS

    assert CS.WORD_CLIMB_ENABLED is False, \
        "word_climb is a measured sink in the current regime; SFA_WORD_CLIMB_ENABLED=1 restores it"
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "wc_pending = (WORD_CLIMB_ENABLED and word_climb_eligible" in src, \
        "the post-stage budget reservation must respect the kill switch"
    assert "_climb_here = (WORD_CLIMB_ENABLED" in src, \
        "the climb dispatch must respect the same kill switch"
    # The predicate's band logic is still valid and separately tested; the flag is the
    # single point that removes the lever so it cannot be half-disabled.


def check_recipe_ladder_skips_uninstalled_toolchains():
    """`as` (retail's .comment stamp for assembled objects) is not a compiler this tree drives.

    Measured 2026-11-18: 11,295 `as` recipe trials all-time, 6,961 CPU-s, zero improvements.
    """
    import cand_search as CS

    assert CS.compiler_installed("as") is False
    assert CS.compiler_installed(None) is False
    assert CS.compiler_installed("GC/9.9") is False
    assert CS.compiler_installed("GC/2.6") is True
    src = (ROOT / "tools" / "cand_search.py").read_text()
    i = src.index("recipe_candidates = [c for c in recipe_candidates if compiler_installed(c)]")
    assert i < src.index("for comp in recipe_candidates:", i), "the filter must precede the ladder"


def check_schema_generation_is_derived_not_remembered():
    """A column added to `_ADDED_COLUMNS` must reach an already-stamped database.

    The generation was a hand-written constant whose comment said "bump this whenever the
    `added` columns change".  That was forgotten when chain_memo_hits was added: the stamp
    still matched, ensure_schema returned early, and every wave INSERT failed with
    "no such column: chain_memo_hits".  The generation is now a hash of the DDL, so the
    column list IS the version.
    """
    import sqlite3 as sq
    import tempfile

    import db

    tmp = Path(tempfile.mkdtemp()) / "schema_probe.db"
    real = db.DB_PATH
    real_gen = db._SCHEMA_GENERATION
    try:
        db.DB_PATH = tmp
        db._SCHEMA_READY.clear()
        con = db.connect()
        con.close()
        # A column that exists only in the dict, as a future edit would look.
        db._ADDED_COLUMNS["candidate_wave"]["derived_generation_probe"] = \
            "INTEGER NOT NULL DEFAULT 7"
        db._SCHEMA_GENERATION = db._schema_generation()
        assert db._SCHEMA_GENERATION != real_gen, "adding a column must change the stamp"
        db._SCHEMA_READY.clear()
        con = db.connect()
        cols = {r[1] for r in con.execute("PRAGMA table_info(candidate_wave)")}
        con.close()
        assert "derived_generation_probe" in cols, cols
        assert "chain_memo_hits" in cols
    finally:
        db._ADDED_COLUMNS["candidate_wave"].pop("derived_generation_probe", None)
        db.DB_PATH = real
        db._SCHEMA_GENERATION = real_gen
        db._SCHEMA_READY.clear()


def check_chain_memo_hits_are_stored_per_wave():
    """post_chain_memo's payoff must be a stored measurement: candidate_wave.chain_memo_hits."""
    import db

    con = db.connect()
    cols = {r[1] for r in con.execute("PRAGMA table_info(candidate_wave)")}
    con.close()
    assert "chain_memo_hits" in cols
    src = (ROOT / "tools" / "candidate_factory.py").read_text()
    assert 'counts["chain_memo_hits"] += out.get("chain_memo_hits") or 0' in src
    assert "chain_memo_hits=?," in src.replace("\n", "").replace("  ", " ")


def check_post_chains_are_costed_individually():
    """Each chain attempt in the post stage carries its own measured cost.

    cf07 charged 98 plan rows 7,251 CPU-s while seven different chains ran per unit (plan,
    `all`, close tier, fixpoint, class, rungs, stored corpus bodies), so the ledger could not
    say which attempt earned its cost.  The block now times every call; a chain that already
    writes a row (rung/corpus) takes the measured time and the rest get a `chain:<role>` row,
    while the tag row keeps only the non-chain work.
    """
    src = (ROOT / "tools" / "cand_search.py").read_text()
    start = src.index("post_chain = memoised_post_chain(post_chain, chain_memo_hits)")
    end = src.index("# 3.41 THE LAST MILE ON A BODY THIS WAVE JUST MADE EXACT")
    block = src[start:end]
    assert "def _chain(label" in block
    assert "def _chain_residual" in block
    # No chain call OUTSIDE the helper may bypass the timer.
    import re
    body_start = block.index("def _chain_residual")
    after_helper = block[block.index("return max(0.0", body_start):]
    raw = [m.start() for m in re.finditer(r"(?<!_)= post_chain\(", after_helper)]
    assert not raw, f"{len(raw)} chain call(s) bypass _chain in the post block"
    assert "_chain_residual(time.time() - post_t0)" in block
    assert "if _lab.startswith((\"rung:\", \"corpus:\"))" in block
    assert '"cost_s": _chain_spend[-1][1]' in block


def check_flags_only_run_on_a_sequence_near_body():
    """A flag set is the whole story only when the words are already retail's order.

    All-time (2026-11-18) every flag-set install came from a body at seq >= 90, and 21 of 24
    were at 0 residual blocks (the exceptions flag giving an object retail's extab).  The
    ladder spent 161,000 CPU-s below seq 90 for 7,724 improvements and zero installs.
    """
    import cand_search as CS

    assert CS.FLAG_MIN_SEQ == 90.0
    assert CS.flags_allowed({"seq_exact": 95.0, "residual_blocks": 7}) is True
    assert CS.flags_allowed({"seq_exact": 100.0, "residual_blocks": 0}) is True
    assert CS.flags_allowed({"seq_exact": 72.0, "residual_blocks": 9}) is False
    assert CS.flags_allowed({"seq_exact": 0.0, "residual_blocks": None}) is False
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "and flags_allowed(best)" in src


def check_block_count_has_one_definition():
    """`blocks` is the ranking/gate term, so it must agree with seq_exact.

    Measured 2026-11-18: `insn_diff.instructions()` renders a relocation target's symbol
    spelling into the token, so main:auto_fn_8001915C_text measured seq_exact 100.0 AND
    blocks 8 in the same memo row; body_sweep.one overwrote metrics' 0 with it. The post
    gate demands blocks == 0, so a text-exact body could be refused its own chain.
    """
    src = (ROOT / "tools" / "body_sweep.py").read_text()
    ret = src[src.index("def one("):]
    ret = ret[:ret.index("\ndef ", 10)]
    assert "canonical = m.get(\"residual_blocks\")" in ret
    assert "blocks = canonical" in ret
    # The older number is kept, but only as a diagnostic - never as `blocks`.
    assert "residual_blocks_insn_diff" in ret
    assert "if blocks is None:\n        blocks = m.get(\"residual_blocks\")" in ret


def check_close_tail_budget_caps_expensive_packaging():
    """A single text-exact-but-stubborn body must not consume the unit budget in close.

    Measured cf08: main:auto_fn_8001915C_text spent 326 CPU-s in close post-tail for 0
    improvement (stale-metric/exact-looking packaging trap). The per-body tail spend is
    now bounded by CLOSE_TAIL_BUDGET (default 60 s, overridable).
    """
    import cand_search as CS

    assert CS.CLOSE_TAIL_BUDGET == 60.0
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "_tail_deadline = min(deadline - 10, time.time() + CLOSE_TAIL_BUDGET)" in src
    assert "min(deadline - 10, _tail_deadline)" in src


def check_saturated_re_sweep_dispatches_levers_on_alternate_bases():
    """A re-sweep must try word levers on alternate acquired bodies when best is exhausted.

    Measured auto73_174135 (2026-11-18, 47 completed units, 0 seq improvement): on a
    saturated re-sweep the deterministic levers (classlever/walllever/spell/shape) were
    almost entirely skipped-repeat:dispatch on the same best-body sha, so no new source
    variants were explored even though other acquired bodies existed.  The fix keeps the
    per-(stage,key,sha) repeat guard but, when the best body's dispatch is exhausted,
    re-runs the same levers on undispatched alternate acquired bases.
    """
    import sys
    import cand_search as CS

    # Keep the test self-contained: stub heavy/unit-specific dependencies and drive
    # run_unit through the lever rounds only.
    orig = {}

    def save(name):
        orig[name] = getattr(CS, name, None)

    def restore():
        for k, v in orig.items():
            setattr(CS, k, v)

    calls = []

    def fake_acquire(unit, wave):
        return [
            {"kind": "stored", "sha1": "aaa111", "path": "/tmp/cf_alt_a.c",
             "text": "a\n", "suffix": ".c", "compiler": "GC/1.3", "flags": "-O4,p"},
            {"kind": "stored", "sha1": "bbb222", "path": "/tmp/cf_alt_b.c",
             "text": "b\n", "suffix": ".c", "compiler": "GC/1.3", "flags": "-O4,p"},
        ]

    def fake_measure(unit, src, compiler=None, flags=None, post="", reuse=True):
        s = str(src)
        if "cf_alt_a" in s:
            sha, seq = "aaa111", 80.0
        elif "cf_alt_b" in s:
            sha, seq = "bbb222", 70.0
        else:
            sha, seq = CS._sha("x\n"), 60.0
        return {"built": True, "size_equal": True, "multiset_equal": True,
                "seq_exact": seq, "folded_exact": seq, "residual_blocks": 50,
                "src": s, "src_sha1": sha,
                "compiler": compiler or "GC/1.3", "flags": flags or "-O4,p",
                "post": post or "", "installable": False, "not_installable": [],
                "size": {"cand": 100, "retail": 100}}

    def fake_permute_run(unit, src, strategies=None, budget=0, jobs=1,
                         compilers=None, flags_sets=None):
        calls.append(("run", str(src), list(strategies or [])))
        return {"results": []}

    def fake_permute_spell(unit, src, budget=0, jobs=1, compilers=None, flags_sets=None):
        calls.append(("spell", str(src)))
        return {"results": []}

    import handlers.permute as HP
    save_hp_run = getattr(HP, "permute_run", None)
    save_hp_spell = getattr(HP, "permute_spell", None)
    save("_structurally_near")
    try:
        save("resolve_unit"); CS.resolve_unit = lambda u: {"module": "m8", "unit": "fn_test", "row": {"status": "open"}}
        save("acquire"); CS.acquire = fake_acquire
        save("measure"); CS.measure = fake_measure
        save("prior_cells"); CS.prior_cells = lambda unit, epoch: {
            ("classlever", "dispatch:xform", "aaa111"),
            ("walllever", "dispatch:wlev", "aaa111"),
            ("spell1", "dispatch:spell", "aaa111"),
            ("shape1", "dispatch:shape", "aaa111"),
        }
        save("wall_levers"); CS.wall_levers = lambda unit, limit=None: {"strategies": ["wlev"], "matched": [{"basis": "shape"}], "why": ""}
        save("class_transforms"); CS.class_transforms = lambda unit: ["xform"]
        save("_prior_best_body"); CS._prior_best_body = lambda unit: None
        save("_closeable_bodies"); CS._closeable_bodies = lambda unit: []
        save("inputs_epoch"); CS.inputs_epoch = lambda *a, **k: "ep"
        save("claimed_by_lane"); CS.claimed_by_lane = lambda *a, **k: ""
        save("_tu_cluster"); CS._tu_cluster = lambda unit: None
        CS._structurally_near = lambda row: True
        save("memoised_post_chain"); CS.memoised_post_chain = lambda x, *a, **k: x
        save("post_chain"); CS.post_chain = lambda *a, **k: {}
        save("compiler_ladder"); CS.compiler_ladder = lambda *a, **k: []
        save("flag_ladder"); CS.flag_ladder = lambda *a, **k: []
        save("compiler_installed"); CS.compiler_installed = lambda c: True
        save("best_for"); CS.best_for = lambda *a, **k: None
        save("pairing_oracle_held"); CS.pairing_oracle_held = lambda *a, **k: None
        save("advisory_connect"); CS.advisory_connect = lambda: (_ for _ in ()).throw(Exception("no db"))
        HP.permute_run = fake_permute_run
        HP.permute_spell = fake_permute_spell

        out = CS.run_unit("m8:fn_test", wave="w", budget_s=60, deep=True, rounds=1,
                          shape_budget=8, spell_budget=4,
                          skip_stages=["post", "climb", "word_climb", "anneal", "close",
                                       "flags", "recipe", "cpp", "lift", "scalarframe"])
    finally:
        HP.permute_run = save_hp_run
        HP.permute_spell = save_hp_spell
        restore()

    # Best body (aaa111) dispatches were exhausted; the same levers must run on the
    # alternate acquired body (bbb222) instead of being skipped entirely.
    srcs = [str(c[1]) for c in calls]
    assert any("cf_alt_b" in s for s in srcs), calls
    assert not any("cf_alt_a" in s for s in srcs), calls
    kinds = {(c[0], tuple(c[2]) if c[0] == "run" and len(c) > 2 else ()) for c in calls}
    assert ("spell", ()) in kinds or any(c[0] == "spell" for c in calls), calls
    # The alternate dispatch is recorded (new work, not a skip) so future passes can
    # recognize it as completed on that base sha.
    led = out.get("ledger") or []
    disp = [(r.get("stage"), r.get("strategy"), r.get("src_sha1"))
            for r in led if "dispatch:" in (r.get("strategy") or "")]
    assert any(s == "classlever" and sha == "bbb222" for s, _, sha in disp), disp
    assert any(s == "walllever" and sha == "bbb222" for s, _, sha in disp), disp
    assert any(s == "spell1" and sha == "bbb222" for s, _, sha in disp), disp
    assert any(s == "shape1" and sha == "bbb222" for s, _, sha in disp), disp
    # Best remains the higher-scoring body; alternates were explored for new variants.
    assert (out.get("best") or {}).get("src_sha1") == "aaa111", out.get("best")
