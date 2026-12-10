#!/usr/bin/env python3
"""Reproducers for the candidate factory (tools/candidate_factory.py, tools/cand_search.py)."""
from __future__ import annotations

import argparse
import sqlite3
import sys
import types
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


def check_close_order_spends_the_sweep_on_live_close_cells():
    """`--order close` must lead with the best live cell, then the most cells.

    auto136 (2026-11-21) stopped on a 5-wave 0-net streak while 108 open units still owned
    366 live close cells at SFA_CLOSE_MIN_SEQ=70; --order p selected high-P(install) units
    that had no live cell.  Counting cells (auto137) gave +9 gains / 1 loss over 7 waves -
    4x the yield - but then hit a 4-wave 0-net streak once the high-yield cells were gone
    (366 -> 120 live cells; only 3 at 100%, rest 70-80%).  A pure count rank treats four
    75% cells as better than one 100% cell, so rank by BEST cell seq first, count second,
    P(install) last.  Zero-cell units STILL in the sweep (they need lift/repair levers).
    """
    import candidate_factory as CF

    names = ("no_cell_high_p", "low_cells", "one_100_cell", "four_75_cells")
    rows = [{"module": "main", "name": n, "text_size": 100} for n in names]
    base = [{"module": "main", "name": n, "text_size": 100} for n in names]
    saved = (CF._order_by_probability, CF._live_close_cell_stats)
    try:
        CF._order_by_probability = lambda con, r: list(base)
        CF._live_close_cell_stats = lambda con, r: {
            "main:four_75_cells": (4, 75.0),   # more cells, lower yield
            "main:one_100_cell": (1, 100.0),   # fewer cells, higher yield -> leads
            "main:low_cells": (3, 72.0),
        }
        out = CF._order_by_close(None, rows)
        got = [r["name"] for r in out]
        assert got == ["one_100_cell", "four_75_cells", "low_cells", "no_cell_high_p"], got
        # No unit is dropped and none is invented, even when there are no live cells.
        assert sorted(r["name"] for r in CF._order_by_close(None, rows)) == sorted(names)
        CF._live_close_cell_stats = lambda con, r: {}
        assert [r["name"] for r in CF._order_by_close(None, rows)] == \
            [r["name"] for r in base], "no live cells must keep the P(install) order"
    finally:
        (CF._order_by_probability, CF._live_close_cell_stats) = saved

    src = (ROOT / "tools" / "candidate_factory.py").read_text()
    assert '"close"' in src and "_order_by_close" in src
    assert "cand_search.lever_failure_key(unit, \"close\", sig)" in src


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


def check_close_tail_offers_the_packaging_rung():
    """DEFECT #2137: text-exact bodies must be offered the packaging fixers.

    auto190_190718 stopped dry with two seq=100 / folded=100 / size-equal bodies whose only
    residues were packaging: m9:fn_12_3924 ("relocations differ from retail") and
    main:auto_fn_800672D8_text ("extab: contents differ; symbol .text in .text metadata
    differs").  Both were re-derived in auto188/189/190.  The two close-tail ladders named
    only eight fixers and never reloc_adopt_equal / extab_sym_name / sym_bind_fix /
    sym_value_adopt - the exact tools for those residues.  The rung list must live in ONE
    place beside CLOSE_TIER (the old hand-copied tuple drifted), be offered by BOTH ladders,
    and the post-tail copy must stay gated on a text-exact body so ten no-op fixers are not
    paid for on a body that still owes words.
    """
    import sys

    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.protofast import CLOSE_PACKAGE

    for fixer in ("reloc_adopt_equal", "extab_sym_name", "sym_bind_fix",
                  "sym_value_adopt", "extab_fpstate", "extab_len", "drop_data"):
        assert fixer in CLOSE_PACKAGE, fixer

    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert src.count('("package", _PKG)') == 2, \
        "both close-tail ladders must offer the packaging rung"
    assert src.count("from handlers.protofast import CLOSE_PACKAGE as _PKG") == 2, \
        "both close-tail ladders must read the one canonical rung list"
    assert 'float(best.get("seq_exact") or 0) < 99.99' in src, \
        "the post-tail packaging rung must stay gated on a text-exact body"
    ce = (ROOT / "tools" / "close_exact_wave.py").read_text()
    assert "CLOSE_PACKAGE" in ce and "from handlers.protofast import" in ce, \
        "close_exact_wave must share the canonical rung list, not hold a second copy"
    assert "CLOSE_PACKAGE = [" not in ce, \
        "a local CLOSE_PACKAGE definition would drift from the factory"


def check_close_tail_breaks_the_extab_gate_cycle():
    """DEFECT #2141: a text-exact body must get the retail-derived rename in ORDER.

    auto191_195926 stopped dry with main:auto_fn_800672D8_text at seq=100 / folded=100 /
    size-equal: stale 8-byte extab (2148000000000000 vs retail 280a000000000000), 18 stale
    .rela.text offsets, `@61` where retail names `@etb_800068F0`, and two `.text` symbols with
    st_value 4 vs retail's 0. savereg_extab refuses while a relocation differs, reloc_canon
    cannot prove the names equal, and sym_meta_adopt refuses while extab is stale. The #2137
    package rung ran in auto191 and could not break the cycle: canonical order puts
    reloc_adopt_equal after the extab gates and omits the rename entirely.

    The fix is a sixth rung built from a canonical tuple and priced in explicit order, with
    the same text-exact gate as `package`. Losing the order silently restores the cycle.
    """
    import sys

    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.protofast import CLOSE_EXTAB_BREAK, strip_packaging_post

    assert CLOSE_EXTAB_BREAK == (
        "extab_rename_adopt", "reloc_adopt_equal", "savereg_extab",
        "extab_sym_name", "section_index_adopt", "sym_meta_adopt"), \
        "rename must precede reloc offsets, which must precede extab and metadata"

    pf = (ROOT / "tools" / "mcp" / "handlers" / "protofast.py").read_text()
    assert '"extab_rename_adopt": ("w_extab_rename_adopt.py", "cr")' in pf, \
        "the gate-cycle breaker must be reachable by a fixer-name chain"
    assert (ROOT / "tools" / "w_extab_rename_adopt.py").is_file(), \
        "the retail-derived rename wrapper must exist"

    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert src.count('("extab_break", _EXT)') == 2, \
        "both close-tail ladders must offer the gate-cycle rung"
    assert src.count("from handlers.protofast import CLOSE_EXTAB_BREAK as _EXT") == 2, \
        "both ladders must read the one canonical tail"
    assert src.count('_rung == "extab_break" and (not _EXT') == 1, \
        "the post-tail copy must stay gated on a text-exact body"
    assert src.count("from handlers.protofast import last_mile_post as _last_mile") == 2, \
        "both ladders must price this rung with the proven last-mile post"
    assert "_strip_pkg" not in src, \
        "a strip-only handoff post loses the text phase and fails install_units"
    assert src.count("_last_mile(") == 2, \
        "both ladders must call the shared last-mile builder"

    ce = (ROOT / "tools" / "close_exact_wave.py").read_text()
    assert "from handlers.protofast import last_mile_post" in ce, \
        "the last-mile tool must share the factory's proven post builder"
    assert "CLOSE_EXTAB_BREAK" not in ce, \
        "the canonical tail must live in one place, beside CLOSE_PACKAGE"

    # Runtime check of the strip boundary: the installer runs a manifest post as ONE shell
    # command, so a stored failed packaging step must not survive into a handoff post, while
    # the text phase (what made .text equal) must remain.
    post = ("$python tools/post_step.py --object o.o --name reg_split -- true"
            " && $python tools/post_step.py --object o.o --name autolink_extab -- false"
            " && $python tools/post_step.py --object o.o --name sym_meta_adopt -- false"
            " && $python tools/post_step.py --object o.o --name insdel_word -- true")
    clean = strip_packaging_post(post)
    assert "--name reg_split" in clean and "--name insdel_word" in clean
    assert "autolink_extab" not in clean and "sym_meta_adopt" not in clean

    # Lock the BUILDER shape, not just its call sites: the stored text phase must be replayed
    # (otherwise install_units sees extra=['.sdata2']), packaging must be canonical, and the
    # gate-cycle tail must be explicit so the rename precedes reloc_adopt_equal.
    import handlers.protofast as PF  # noqa: PLC0415
    seen = []

    def fake_chain(unit, src, fixes=None, **kw):
        seen.append((list(fixes or []), kw.get("order", "canonical")))
        return {"command": "CMD%d" % len(seen)}

    saved_chain, saved_cache = PF.post_chain, PF._LAST_MILE_CACHE
    PF.post_chain = fake_chain
    PF._LAST_MILE_CACHE = {}
    try:
        built = PF.last_mile_post("u", "p.c", "GC/1.3", ["-O4,p"], post)
        assert built == "CMD1 && CMD2", built
        base_fixers, base_order = seen[0]
        tail_fixers, tail_order = seen[1]
        assert base_order == "canonical" and tail_order == "explicit", seen
        assert "reg_split" in base_fixers and "insdel_word" in base_fixers, base_fixers
        assert "autolink_extab" not in base_fixers and "sym_meta_adopt" not in base_fixers
        assert all(f in base_fixers for f in PF.CLOSE_PACKAGE), base_fixers
        assert tail_fixers == list(PF.CLOSE_EXTAB_BREAK), tail_fixers
    finally:
        PF.post_chain, PF._LAST_MILE_CACHE = saved_chain, saved_cache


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
    # #2161: the age gate now requires a LIVE close cell.  Stub the liveness oracle so
    # this test still pins the epoch rule in isolation.
    saved_live = CF._live_close_cell_stats
    try:
        CF._live_close_cell_stats = lambda con_, rows: {"main:__closefront_test": (1, 98.0)}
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
    finally:
        CF._live_close_cell_stats = saved_live


def check_unmemoized_close_cell_reopens_an_old_cooldown_excluded_unit():
    """An OLD but unmemoized close cell is still an owed install verdict (auto140, 2026-11-21).

    `close_frontier_units` reopens only cells newer than the last candidate row, but 191 open
    units owned 711 live cells and three probed units (main:__init_data at 100.0,
    main:auto_fn_80072D9C_text at 98.43, m8:fn_11_35E6C at 97.73) had bm.ts BEFORE that row
    with memo_failed=False.  `close` ran in 1 of 7 waves and produced all 3 net gains.
    Liveness must therefore be age-blind but still memo-aware: a cell that already failed
    reverify must not be retried.
    """
    import time

    import cand_search as CS
    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL,"
                " size_equal INT, ts REAL)")
    con.execute("CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)")
    # Both cells are TWO HOURS OLDER than the last candidate row and have stored source;
    # only the second has a recorded close reverify failure.
    for unit, sha, seq in (("main:__oldcell_test", "aaa111", 98.0),
                           ("main:__failedcell_test", "bbb222", 99.0)):
        con.execute("INSERT INTO body_measure VALUES (?, ?, ?, 1, ?)",
                    (unit, sha, seq, now - 7200))
        con.execute("INSERT INTO w_cand_src VALUES (?, ?, 'int x;')", (unit, sha))

    failed_sig = "|".join(["bbb222", "GC/3.0a3",
                           CS.normalise_flags(" ".join(CS._flags("-O4,p") or [])), ""])
    failed_key = CS.lever_failure_key("main:__failedcell_test", "close", failed_sig)
    saved = (CS._closeable_bodies, CS._lever_failure_get, CS.CLOSE_MIN_SEQ)
    try:
        CS.CLOSE_MIN_SEQ = 70.0
        CS._closeable_bodies = lambda unit, limit=None: {
            "main:__oldcell_test": [{"sha1": "aaa111", "compiler": "GC/3.0a3",
                                     "flags": "-O4,p", "post": "", "seq_exact": 98.0}],
            "main:__failedcell_test": [{"sha1": "bbb222", "compiler": "GC/3.0a3",
                                        "flags": "-O4,p", "post": "", "seq_exact": 99.0}],
        }.get(unit, [])
        CS._lever_failure_get = lambda key: key == failed_key

        assert set(CF._live_close_cell_stats(con, [
            {"module": "main", "name": "__oldcell_test"},
            {"module": "main", "name": "__failedcell_test"},
        ])) == {"main:__oldcell_test"}, "a memoized-failed cell is not live"

        done = {"main:__oldcell_test", "main:__failedcell_test", "main:__nocell_test"}
        assert CF.unmemoized_close_frontier_units(con, done) == {"main:__oldcell_test"}
        # The two gates are distinct: the age-based gate still rejects the very same cell.
        assert CF.close_frontier_units(
            con, {"main:__oldcell_test"},
            {"main:__oldcell_test": now}) == set()
    finally:
        (CS._closeable_bodies, CS._lever_failure_get, CS.CLOSE_MIN_SEQ) = saved


def check_close_frontier_does_not_reopen_dead_cells():
    """#2161: an age-newer >=95 cell with no LIVE verdict is not owed a reverify.

    auto196_094926 force-reopened five units whose only >=95% size-equal cells were
    memoized close failures or objective-dominated wrong-bag bodies.  They burned
    590.5 s in `post` and 103.5 s in `lift` for ZERO improvements and then produced
    terminal source walls.  The age gate must intersect the liveness oracle, not
    union with it.
    """
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT,"
                " functions INT)")
    con.execute("CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT)")
    con.execute("CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL,"
                " size_equal INT, ts REAL)")
    con.execute("CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)")
    for name in ("__aged_dead_test", "__aged_live_test"):
        full = f"main:{name}"
        con.execute("INSERT INTO unit VALUES ('main', ?, 'asm', 100, 1)", (name,))
        con.execute("INSERT INTO candidate VALUES ('oldwave', ?, ?, 0)",
                    (full, now - 7200))
        con.execute("INSERT INTO body_measure VALUES (?, 'aaa111', 99.0, 1, ?)",
                    (full, now - 60))
        con.execute("INSERT INTO w_cand_src VALUES (?, 'aaa111', 'int x;')", (full,))
    done = {"main:__aged_dead_test", "main:__aged_live_test"}
    last = {u: now - 7200 for u in done}
    saved = CF._live_close_cell_stats
    try:
        CF._live_close_cell_stats = lambda con_, rows: {"main:__aged_live_test": (1, 99.0)}
        assert CF.close_frontier_units(con, done, last) == {"main:__aged_live_test"}
        args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                                  wave="closefront_2161", force=False, include_claimed=True,
                                  limit=0, no_reopen=True)
        names = [r["name"] for r in CF.select_units(con, args)]
        assert names == ["__aged_live_test"], names
    finally:
        CF._live_close_cell_stats = saved


def check_select_units_reopens_an_old_live_close_cell_without_new_info():
    """select_units must union the age-blind frontier BEFORE the cooldown filter (auto140).

    A/B: with the union present the old-cell unit is selected (and prioritized); with it
    disabled the cooldown-excluded unit stays excluded and the wave surfaces exhaustion.
    """
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT,"
                " functions INT)")
    con.execute("CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT)")
    for name in ("__oldcell_wave_test", "__nocell_wave_test"):
        con.execute("INSERT INTO unit VALUES ('main', ?, 'asm', 100, 1)", (name,))
        con.execute("INSERT INTO candidate VALUES ('oldwave', ?, ?, 0)",
                    (f"main:{name}", now - 60))
    args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                              wave="closefront_age_wave", force=False, include_claimed=True,
                              limit=0, no_reopen=True)
    saved = CF._live_close_cell_stats
    try:
        CF._live_close_cell_stats = lambda con_, rows: {
            "main:__oldcell_wave_test": (2, 98.0)}
        names = [r["name"] for r in CF.select_units(con, args)]
        assert names == ["__oldcell_wave_test"], names
        saved_helper = CF.unmemoized_close_frontier_units
        try:
            CF.unmemoized_close_frontier_units = lambda con_, done: set()
            assert CF.select_units(con, args) == [], \
                "without the age-blind union both cooldown-excluded units stay out"
        finally:
            CF.unmemoized_close_frontier_units = saved_helper
    finally:
        CF._live_close_cell_stats = saved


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


def check_cycle_cooled_spendable_units_are_not_hidden_by_one_uncooled_unit():
    """DEFECT #1919: cooldown must not hide a spendable ledger after the first hit.

    auto167 pass 2 had 28 spendable open units, 27 of them no-net-cooled, but the old
    cycle applied the NEW-info gate to `aged` (base minus no_gain) first and only fell
    back to `base` when `aged` had no informed unit.  One non-cooled informed cell was
    enough to hide all 27 cooled cells: two units were selected, 653.48 CPU-s spent,
    zero gains, dry stop.  Newer spendable evidence overrides cooldown regardless of
    how many uncooled informed cells exist.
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
    ):
        con.execute(ddl)
    fresh = "main:__fresh_informed_test"
    cooled_a = "main:__cooled_informed_a"
    cooled_b = "main:__cooled_informed_b"
    con.execute("INSERT INTO unit VALUES ('main','__fresh_informed_test','asm',100,1)")
    con.execute("INSERT INTO candidate VALUES ('w0',?,?,0,90.0,1,0)", (fresh, now - 60))
    for unit, name in ((cooled_a, "__cooled_informed_a"),
                       (cooled_b, "__cooled_informed_b")):
        con.execute("INSERT INTO unit VALUES ('main',?,'asm',100,1)", (name,))
        # Two completed no-gain waves -> the no_gain cooldown query matches this unit.
        for wave, ts in (("w1", now - 7200), ("w2", now - 60)):
            con.execute("INSERT INTO candidate VALUES (?,?,?,0,90.0,1,0)", (wave, unit, ts))
            con.execute("INSERT INTO candidate_wave VALUES (?,1,0,?,?,0)", (wave, ts, ts))
    # All three have evidence newer than their last candidate row.  One is uncooled;
    # two are cooled.  All three are spendable and must be ranked.
    for unit in (fresh, cooled_a, cooled_b):
        con.execute("INSERT INTO finding_unit VALUES ('main',?,?)",
                    (unit.split(":", 1)[1], now - 30))
    args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                              wave="cooled_spendable_wave", force=False,
                              include_claimed=True, limit=50, no_reopen=True)
    names = {r["name"] for r in CF.select_units(con, args)}
    assert names == {"__fresh_informed_test", "__cooled_informed_a",
                     "__cooled_informed_b"}, names
    # With the cooled units' evidence removed, only the uncooled informed cell remains.
    con.execute("DELETE FROM finding_unit WHERE unit IN (?,?)",
                ("__cooled_informed_a", "__cooled_informed_b"))
    names = {r["name"] for r in CF.select_units(con, args)}
    assert names == {"__fresh_informed_test"}, names
    src = (ROOT / "tools" / "candidate_factory.py").read_text()
    assert "cooled by no-net but overridden" in src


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
        " size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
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
    # DEFECT #1926: a gate-filtered pool of ONE unchained body is now withheld as an
    # exhausted tail.  This regression is about the large pool (auto125 had 304 open
    # bodies), so keep four eligible units - above EFFECTIVE_EXHAUSTION_MAX_UNITS -
    # to prove unchained experiments are still spent when real work remains.
    fillers = [f"main:__unchained_filler{i}_test" for i in range(3)]
    cutoff = "main:__old_cutoff_test"
    # The oldest candidate row sets information_frontier_units' scan cutoff.  Keep it
    # inside the 6 h freshness window so ALL units are 'done' and the cycle actually
    # runs, but older than the body measurements so none of them count as informed.
    # It has no unchained body, so it must never be selected by the fallback.
    con.execute("INSERT INTO unit VALUES ('main','__old_cutoff_test','asm',100,1)")
    con.execute("INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,installable) "
                "VALUES ('w0',?,?,0,80.0,0,0)", (cutoff, now - 1800))
    for unit, name in ([(target, "__unchained_fallback_test"),
                        (handed, "__handed_unchained_test")]
                       + [(u, u.split(":")[1]) for u in fillers]):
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
        # DEFECT #1907: the body must have reachable source text; otherwise the worker
        # cannot run the unchained-chain experiment selection ranks it for.
        con.execute("INSERT INTO w_cand_src VALUES (?,?,?)", (unit, "abc", "int x;\n"))
    # One of the two unchained units is already handed off as installable; re-finding it
    # is measured 0 net (auto95_135540) and must be excluded.
    con.execute("INSERT INTO installable_handoff VALUES (?)", (handed,))
    args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                              wave="unchained_wave", force=False, include_claimed=True,
                              limit=50, no_reopen=True)
    names = [r["name"] for r in CF.select_units(con, args)]
    assert "__unchained_fallback_test" in names, names
    assert len(names) == 4, names


def check_zero_selection_cycle_emits_structured_exhaustion():
    """A zero-selection cycle must publish WHY it is empty for the supervisor.

    auto157 passes 7-9 selected 0 units and burned three `--revive-on-dry` passes: the
    source-wall cells were deferred, four close-frontier cells were dropped by claim and
    handoff gates, 364 installable cells were excluded, and no informed or unchained open
    cell remained.  The child already knew all of that; the parent only saw a dry pass.
    """
    import contextlib
    import io
    import json
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, size_equal INT,"
        " ts REAL, size_cand INT, size_retail INT, post TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
    ):
        con.execute(ddl)
    unit = "main:__zero_selection_test"
    con.execute("INSERT INTO unit VALUES ('main','__zero_selection_test','asm',100,1)")
    con.execute("INSERT INTO candidate VALUES ('oldwave',?,?,0)", (unit, now - 1800))
    # Older ledger evidence: the unit is in the fresh set but has no new information, so
    # the cycle cannot re-open it and selection must publish exhaustion.
    con.execute("INSERT INTO body_measure VALUES (?,?,80.0,0,?,10,100,'')",
                (unit, "abc", now - 3600))
    args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                              wave="exhaust_wave", force=False, include_claimed=True,
                              limit=50, no_reopen=True)
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        rows = CF.select_units(con, args)
    assert rows == [], [r["name"] for r in rows]
    notices = [json.loads(line) for line in buf.getvalue().splitlines()
               if line.startswith("{")]
    exhaust = [n for n in notices if n.get("kind") == "selection_exhaustion"]
    assert len(exhaust) == 1, notices
    assert exhaust[0]["cycle_gated"] is True, exhaust[0]
    assert exhaust[0]["fresh_set"] == 1, exhaust[0]
    assert exhaust[0]["informed"] == 0 and exhaust[0]["unchained"] == 0, exhaust[0]
    # DEFECT #1855: the zero-selection path used to omit unchained_pool, so auto161
    # reported unchained=42 alongside unchained_pool=0 and the gate census was unusable.
    assert exhaust[0]["unchained"] == exhaust[0]["unchained_pool"], exhaust[0]
    assert exhaust[0]["selected"] == 0 and exhaust[0]["selected_units"] == [], exhaust[0]
    assert exhaust[0]["claim_starved"] is False, exhaust[0]


def check_zero_selection_exhaustion_excludes_solved_handoffs():
    """DEFECT #2239: a solved installable handoff is not a spendable frontier cell.

    auto246_124121 selected 0 units, but its exhaustion row claimed `unchained=1` and
    `unchained_pool=1`.  The only survivor after the wall gate was
    main:auto_fn_800D9878_text, already in installable_handoff with a non-asm installable
    candidate row.  The notice must count the gate-filtered pool, not `pool_full`, or the
    supervisor and the operator cannot tell information exhaustion from a closed cell.
    """
    import contextlib
    import io
    import json
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, "
        "installable INT DEFAULT 0, asm_block INT DEFAULT 0, size_equal INT DEFAULT 0, "
        "sha1 TEXT, built INT DEFAULT 0, path TEXT)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, size_equal INT, "
        "ts REAL, size_cand INT, size_retail INT, post TEXT, multiset_equal INT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
        "CREATE TABLE installable_handoff(unit TEXT)",
    ):
        con.execute(ddl)
    unit = "main:__solved_handoff_test"
    con.execute("INSERT INTO unit VALUES ('main','__solved_handoff_test','asm',100,1)")
    con.execute("INSERT INTO candidate(wave,unit,ts,stale) VALUES ('oldwave',?,?,0)",
                (unit, now - 1800))
    # A measured, size-equal body that was never chained is an unchained lever in the raw
    # ledger, but the unit itself is already solved and handed off.
    con.execute("INSERT INTO body_measure VALUES (?,?,80.0,1,?,10,10,'',1)",
                (unit, "abc", now - 3600))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,'void f(void) {}')", (unit, "abc"))
    con.execute("INSERT INTO installable_handoff VALUES (?)", (unit,))
    args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                              wave="solved_handoff_wave", force=False,
                              include_claimed=True, limit=50, no_reopen=True)
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        rows = CF.select_units(con, args)
    assert rows == [], [r["name"] for r in rows]
    notices = [json.loads(line) for line in buf.getvalue().splitlines()
               if line.startswith("{")]
    exhaust = [n for n in notices if n.get("kind") == "selection_exhaustion"]
    assert len(exhaust) == 1, notices
    assert exhaust[0]["informed"] == 0, exhaust[0]
    assert exhaust[0]["unchained"] == 0, exhaust[0]
    assert exhaust[0]["unchained_pool"] == 0, exhaust[0]
    assert exhaust[0]["installable_excluded"] == 1, exhaust[0]


def check_uncapped_selection_reaches_the_informed_frontier():
    """DEFECT #2241: `--limit 0` must not stop at one fresh cell.

    auto247_131757 selected exactly one unit (`m9:fn_12_26A14`) and stopped dry after five
    levers while four other units still owned measurement-backed lane findings newer than
    their newest candidate row.  With a POSITIVE limit the cooled top-up refilled those
    slots; with `--limit 0` the top-up guard was skipped and the cycle branch never ran
    because `out` was non-empty.  An uncapped pass must spend the whole spendable
    informed/unchained frontier, not just the fresh head.
    """
    import contextlib
    import io
    import json
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, "
        "installable INT DEFAULT 0, asm_block INT DEFAULT 0, size_equal INT DEFAULT 0, "
        "sha1 TEXT, built INT DEFAULT 0, path TEXT)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL, topic TEXT, "
        "author TEXT, source TEXT, wave TEXT)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, size_equal INT, "
        "ts REAL, size_cand INT, size_retail INT, post TEXT, multiset_equal INT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
        "CREATE TABLE installable_handoff(unit TEXT)",
    ):
        con.execute(ddl)
    fresh = "main:__uncapped_fresh"
    informed = "main:__uncapped_informed"
    con.execute("INSERT INTO unit VALUES ('main','__uncapped_fresh','asm',100,1)")
    con.execute("INSERT INTO unit VALUES ('main','__uncapped_informed','asm',120,1)")
    # The informed cell was swept recently (so the freshness window excludes it) but a lane
    # filed a measurement-backed finding AFTER that row: real new evidence, not age.
    con.execute("INSERT INTO candidate(wave,unit,ts,stale) VALUES ('oldwave',?,?,0)",
                (informed, now - 600))
    con.execute("INSERT INTO finding_unit VALUES ('main','__uncapped_informed',?,?,?,?,?)",
                (now - 60, "wall", "mcp:wave_findings", "mcp:wall_triage; scratch/work/probe.c",
                 "wall-lane-2241"))
    args = argparse.Namespace(status="all", class_=None, module=None, order="shuffled",
                              wave="uncapped_wave", force=False, include_claimed=True,
                              limit=0, no_reopen=True, _no_seed=True)
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        rows = CF.select_units(con, args)
    names = {f"{r['module']}:{r['name']}" for r in rows}
    assert fresh in names, names
    assert informed in names, (
        f"uncapped selection dropped the spendable informed cell: {sorted(names)}\n"
        + buf.getvalue()[-1200:])
    # A capped pass already reaches it through the cooled top-up; the fix must not change
    # that contract.
    capped = argparse.Namespace(**vars(args))
    capped.limit = 50
    with contextlib.redirect_stdout(io.StringIO()):
        capped_rows = CF.select_units(con, capped)
    capped_names = {f"{r['module']}:{r['name']}" for r in capped_rows}
    assert informed in capped_names, capped_names


def check_zero_selection_under_live_claims_is_claim_starved():
    """DEFECT #1855: 900 live claims over 929 cells is not information exhaustion.

    auto161 pass 2 selected zero units because every eligible cell belonged to a live
    lane. The child already knows that number; it must name the gate so the supervisor
    serves the lanes with `--include-claimed` instead of rotating orders three times.
    """
    import contextlib
    import io
    import json
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, size_equal INT,"
        " ts REAL, size_cand INT, size_retail INT, post TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
        "CREATE TABLE lane_claim(unit TEXT, ts REAL, expires_at REAL, beat REAL, lane TEXT)",
    ):
        con.execute(ddl)
    units = ["main:__claimed_a", "main:__claimed_b"]
    for i, unit in enumerate(units):
        con.execute("INSERT INTO unit VALUES ('main',?,?,100,1)",
                    (f"__claimed_{'ab'[i]}", "asm"))
        con.execute("INSERT INTO candidate VALUES ('oldwave',?,?,0)", (unit, now - 1800))
        con.execute("INSERT INTO body_measure VALUES (?,?,80.0,0,?,10,100,'')",
                    (unit, "abc", now - 3600))
        con.execute("INSERT INTO lane_claim VALUES (?,?,?,?,?)",
                    (unit, now - 60, now + 3600, now, "orch_v_v5"))
    args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                              wave="claim_wave", force=False, include_claimed=False,
                              limit=50, no_reopen=True)
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        rows = CF.select_units(con, args)
    assert rows == [], [r["name"] for r in rows]
    notices = [json.loads(line) for line in buf.getvalue().splitlines()
               if line.startswith("{")]
    exhaust = [n for n in notices if n.get("kind") == "selection_exhaustion"]
    assert len(exhaust) == 1, notices
    notice = exhaust[0]
    assert notice["claim_starved"] is True, notice
    assert notice["reason"] == "live lane claims dominate", notice
    assert notice["live_claims"] == 2 and notice["fresh_set"] == 2, notice
    assert notice["unchained"] == notice["unchained_pool"], notice
    assert notice["selected"] == 0 and notice["effective_exhaustion"] is False, notice


def check_tiny_informed_cycle_tail_emits_effective_exhaustion():
    """DEFECT #1852: a 1-3 unit informed re-sweep tail is effectively exhausted.

    auto159 passes 2-4 selected 3/1/1 units, each with newer ledger evidence but zero
    unchained stored bodies and zero progress.  #1849 only emitted a notice at zero
    selections, so the supervisor rotated close/worst/best over the same tail.  The child
    must publish the same structured exhaustion with a populated `selected` count.
    """
    import contextlib
    import io
    import json
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
        "CREATE TABLE candidate_wave(wave TEXT, units INT, installable INT, started REAL,"
        " finished REAL, cpu_s REAL)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, size_equal INT,"
        " ts REAL, size_cand INT, size_retail INT, post TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
    ):
        con.execute(ddl)
    unit = "main:__tiny_informed_test"
    con.execute("INSERT INTO unit VALUES ('main','__tiny_informed_test','asm',100,1)")
    for wave, ts in (("w1", now - 7200), ("w2", now - 60)):
        con.execute("INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,installable) "
                    "VALUES (?,?,?,0,90.0,0,0)", (wave, unit, ts))
        con.execute("INSERT INTO candidate_wave VALUES (?,1,0,?,?,0)", (wave, ts, ts))
    # Ledger evidence newer than this unit's last candidate row: the CYCLE reopens it,
    # but there is no unchained measured body, so it is the exhausted tail.
    con.execute("INSERT INTO finding_unit VALUES ('main','__tiny_informed_test',?)",
                (now - 30,))
    args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                              wave="tiny_wave", force=False, include_claimed=True,
                              limit=50, no_reopen=True)
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        rows = CF.select_units(con, args)
    assert [r["name"] for r in rows] == ["__tiny_informed_test"], \
        [r["name"] for r in rows]
    notices = [json.loads(line) for line in buf.getvalue().splitlines()
               if line.startswith("{")]
    exhaust = [n for n in notices if n.get("kind") == "selection_exhaustion"]
    assert len(exhaust) == 1, notices
    notice = exhaust[0]
    assert notice["effective_exhaustion"] is True, notice
    assert notice["cycle_gated"] is True, notice
    assert notice["selected"] == 1 and notice["selected_units"] == [unit], notice
    assert notice["informed"] == 1 and notice["unchained"] == 0, notice
    assert notice["unchained_pool"] == 0, notice


def check_effective_exhaustion_requires_an_empty_unchained_pool():
    """DEFECT #1853: 39 untried bodies are not exhaustion.

    auto160 pass 1 selected a 3-unit informed tail and emitted effective_exhaustion=true
    while the same notice reported unchained_pool=39.  The #1852 gate tested only whether
    a SELECTED unit owned an unchained body, not whether the eligible POOL had one.  The
    CYCLE gate must also spend on those measured-but-never-chained bodies instead of
    hiding them behind timestamp-only re-sweeps.
    """
    import contextlib
    import io
    import json
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
        "CREATE TABLE candidate_wave(wave TEXT, units INT, installable INT, started REAL,"
        " finished REAL, cpu_s REAL)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, size_equal INT,"
        " ts REAL, size_cand INT, size_retail INT, post TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
    ):
        con.execute(ddl)
    informed = "main:__informed_tail"
    measured = "main:__unchained_pool"
    con.execute("INSERT INTO unit VALUES ('main','__informed_tail','asm',100,1)")
    con.execute("INSERT INTO unit VALUES ('main','__unchained_pool','asm',100,1)")
    for wave, ts in (("w1", now - 7200), ("w2", now - 60)):
        con.execute("INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,installable) "
                    "VALUES (?,?,?,0,90.0,0,0)", (wave, informed, ts))
        con.execute("INSERT INTO candidate_wave VALUES (?,1,0,?,?,0)", (wave, ts, ts))
    # Ledger evidence makes this unit the tiny informed tail.
    con.execute("INSERT INTO finding_unit VALUES ('main','__informed_tail',?)", (now - 30,))
    # A DIFFERENT eligible unit owns a measured, never-chained size-equal body.  Three
    # identical candidate tuples make it saturated, so `unchained` is populated; it is not
    # informed, so the old gate saw selected_unchained=0 but unchained_pool=1.
    for i, ts in enumerate((now - 7200, now - 7100, now - 7000)):
        con.execute("INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,installable) "
                    "VALUES (?,?,?,0,50.0,1,0)", (f"m{i}", measured, ts))
    con.execute("INSERT INTO body_measure VALUES (?,?,50.0,1,?,100,100,'')",
                (measured, "abc", now - 8000))
    # DEFECT #1907: a source row makes the measured body a spendable experiment.
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?)", (measured, "abc", "int x;\n"))
    args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                              wave="pool_wave", force=False, include_claimed=True,
                              limit=50, no_reopen=True)
    saved_mtimes = CF._fixer_mtimes
    CF._fixer_mtimes = lambda: {"fake": 0.0}
    try:
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rows = CF.select_units(con, args)
    finally:
        CF._fixer_mtimes = saved_mtimes
    names = [r["name"] for r in rows]
    # The unchained experiment is now in the pool and the ladder ranks it first.
    assert names == ["__unchained_pool", "__informed_tail"], names
    notices = [json.loads(line) for line in buf.getvalue().splitlines()
               if line.startswith("{")]
    exhaust = [n for n in notices if n.get("kind") == "selection_exhaustion"]
    assert exhaust == [], notices


def check_tiny_unchained_fallback_tail_emits_effective_exhaustion():
    """DEFECT #1920: a fallback-only 1-of-50 pass must publish its starvation.

    auto167 pass 2 selected 2 units and auto168 pass 2 selected 1 (main:fn_801BA460,
    40 tries / 45.9 CPU-s at the same 73.58 tuple as seven earlier waves) from the
    unchained-body fallback with zero spendable informed cells.  The #1852/#1853
    guard required selected <= informed AND no selected unchained, so neither pass
    emitted a notice and the supervisor's stop row said selection_exhaustion=null.
    """
    import contextlib
    import io
    import json
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
        "CREATE TABLE candidate_wave(wave TEXT, units INT, installable INT, started REAL,"
        " finished REAL, cpu_s REAL)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, size_equal INT,"
        " ts REAL, size_cand INT, size_retail INT, post TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
        "CREATE TABLE candidate_try(wave TEXT, unit TEXT, stage TEXT, strategy TEXT, "
        " improved INT, ts REAL)",
    ):
        con.execute(ddl)
    unit = "main:__tiny_fallback_test"
    con.execute("INSERT INTO unit VALUES ('main','__tiny_fallback_test','asm',100,1)")
    # Two completed no-gain waves cool the unit; the measured body is OLDER than the
    # last candidate row, so it is not spendable informed evidence - only the
    # unchained-body fallback can surface it.  Like auto171's main:fn_801CB5F4 the
    # tries are shape/spell work, NOT corpus-chain waves, so #1921's chronic detector
    # cannot classify this unit and the fallback is the only lever it has left.
    for wave, ts in (("w1", now - 7200), ("w2", now - 60)):
        con.execute("INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,installable) "
                    "VALUES (?,?,?,0,90.0,1,0)", (wave, unit, ts))
        con.execute("INSERT INTO candidate_wave VALUES (?,1,0,?,?,0)", (wave, ts, ts))
    con.execute("INSERT INTO body_measure VALUES (?,?,90.0,1,?,100,100,'')",
                (unit, "abc", now - 3600))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?)", (unit, "abc", "int x;\n"))
    con.executemany("INSERT INTO candidate_try VALUES (?,?,?,?,0,?)",
                    [("w2", unit, "shape1", f"lever{i}", now - 60)
                     for i in range(211)])
    saved_mtimes = CF._fixer_mtimes
    saved_stored = CF.stored_cell_lever_seed
    saved_piece = CF.piece_lever_seed
    CF._fixer_mtimes = lambda: {"fake": 0.0}
    # This case verifies withholding, not seeding.  DEFECT #1951 now seeds the withheld
    # tail first, so stub the seeders out to avoid compiling the synthetic unit.
    CF.stored_cell_lever_seed = lambda *a, **k: []
    CF.piece_lever_seed = lambda *a, **k: []
    try:
        assert unit not in CF.chronic_repeat_units(con)
        args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                                  wave="tiny_fallback_wave", force=False,
                                  include_claimed=True, limit=50, no_reopen=True)
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rows = CF.select_units(con, args)
    finally:
        CF._fixer_mtimes = saved_mtimes
        CF.stored_cell_lever_seed = saved_stored
        CF.piece_lever_seed = saved_piece
    # DEFECT #1926: the exhausted tail must be withheld before the worker pays for it.
    assert rows == [], [r["name"] for r in rows]
    notices = [json.loads(line) for line in buf.getvalue().splitlines()
               if line.startswith("{")]
    exhaust = [n for n in notices if n.get("kind") == "selection_exhaustion"]
    assert len(exhaust) == 1, notices
    notice = exhaust[0]
    assert notice["effective_exhaustion"] is True, notice
    assert notice["reason"] == "tiny unchained-body fallback with no informed lever", notice
    assert notice["informed"] == 0 and notice["unchained"] == 1, notice
    assert notice["unchained_pool"] == 1 and notice["selected"] == 1, notice
    # The withheld unit is published as lane work, and the standalone row keeps the
    # handoff independent of the supervisor's dry stop.
    assert notice["chronic_repeat_deferred"] == [unit], notice
    chronic = [n for n in notices if n.get("kind") == "chronic_repeat_deferred"]
    assert chronic == [{"kind": "chronic_repeat_deferred", "units": [unit],
                        "wave": "tiny_fallback_wave"}], notices


def check_starved_wall_pool_seeds_a_fresh_piece_lever():
    """DEFECT #1933: a dry pass must CREATE a spendable lever, not declare exhaustion.

    auto175 pass 1 gained a material improvement; pass 2 selected zero units while
    209 wall-deferred units still owned residual bodies and every informed cell was
    claimed or handed off.  Re-ranking could not help - the factory has no enabled
    source-editing stage - so a seeder must publish a NEW body from the piece corpus
    and hand that body to this wave's worker.
    """
    import contextlib
    import io
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
        "CREATE TABLE candidate_wave(wave TEXT, units INT, installable INT, started REAL,"
        " finished REAL, cpu_s REAL)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, size_equal INT,"
        " ts REAL, size_cand INT, size_retail INT, post TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
        "CREATE TABLE candidate_try(wave TEXT, unit TEXT, stage TEXT, strategy TEXT, "
        " improved INT, ts REAL)",
        "CREATE TABLE source_wall_handoff(unit TEXT, wall_class TEXT, wave TEXT, ts REAL,"
        " seq_exact REAL, residual_blocks INT, built_sha1 TEXT, compiler TEXT, flags TEXT,"
        " lever TEXT)",
    ):
        con.execute(ddl)
    unit = "main:__piece_seed_test"
    con.execute("INSERT INTO unit VALUES ('main','__piece_seed_test','asm',100,1)")
    # Fresh candidate row -> excluded from the primary pool; no stored body -> no
    # unchained lever; the wall row is newer than every ledger row -> gate-deferred.
    con.execute("INSERT INTO candidate VALUES ('w1',?,?,0,88.0,1,0,0,'aaa','',1)",
                (unit, now - 60))
    con.execute("INSERT INTO source_wall_handoff VALUES (?,?,?,?,?,?,?,?,?,?)",
                (unit, "bag-source", "w1", now, 88.0, 12, "aaa", "", "",
                 "BAG SOURCE REWRITE"))
    calls = []

    def _seed(connection, units, wave, log=True):
        calls.append((list(units), wave))
        return [unit]

    saved = CF.piece_lever_seed
    CF.piece_lever_seed = _seed
    try:
        args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                                  wave="piece_seed_wave", force=False,
                                  include_claimed=False, limit=50, no_reopen=True)
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rows = CF.select_units(con, args)
    finally:
        CF.piece_lever_seed = saved
    assert [r["name"] for r in rows] == ["__piece_seed_test"], rows
    assert len(calls) == 1, calls
    assert calls[0][0] == [unit] and calls[0][1] == "piece_seed_wave", calls
    notices = [__import__("json").loads(line) for line in buf.getvalue().splitlines()
               if line.startswith("{")]
    exhaust = [n for n in notices if n.get("kind") == "selection_exhaustion"]
    assert not [n for n in exhaust if n.get("effective_exhaustion")], notices


def check_dry_seed_budget_reaches_both_age_only_and_wall_units():
    """DEFECT #2160: the piece budget must not be consumed by one source class.

    auto195_034751 spent its entire three-unit piece-seed budget on age-only cells
    (m2:fn_6_12F44, m4:fn_8_1778, m4:fn_8_40460), all of which answered 'no compatible
    donor line', while 204 source-wall cells were queued behind them and 161 wall units
    owned size-equal donor bodies.  A starved pass must sample both classes, and the
    budget must be large enough to reach the wall tail.
    """
    import contextlib
    import io
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
        "CREATE TABLE candidate_wave(wave TEXT, units INT, installable INT, started REAL,"
        " finished REAL, cpu_s INT)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, size_equal INT,"
        " ts REAL, size_cand INT, size_retail INT, post TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
        "CREATE TABLE candidate_try(wave TEXT, unit TEXT, stage TEXT, strategy TEXT,"
        " improved INT, ts REAL)",
        "CREATE TABLE source_wall_handoff(unit TEXT, wall_class TEXT, wave TEXT, ts REAL,"
        " seq_exact REAL, residual_blocks INT, built_sha1 TEXT, compiler TEXT, flags TEXT,"
        " lever TEXT)",
        "CREATE TABLE installable_handoff(unit TEXT)",
    ):
        con.execute(ddl)

    age_units = []
    wall_units = []
    for i in range(4):
        age = f"main:__seed_age_{i}_2160"
        wall = f"main:__seed_wall_{i}_2160"
        age_units.append(age)
        wall_units.append(wall)
        con.execute("INSERT INTO unit VALUES ('main',?,'asm',100,1)",
                    (age.split(":", 1)[1],))
        con.execute("INSERT INTO unit VALUES ('main',?,'asm',100,1)",
                    (wall.split(":", 1)[1],))
        # Age-only: old enough to escape the freshness window, no ledger evidence.
        con.execute("INSERT INTO candidate VALUES ('w0',?,?,0,88.0,0,0,0,'aaa','',1)",
                    (age, now - 100 * 3600))
        # Wall-deferred: fresh candidate row, stationary source-wall handoff.
        con.execute("INSERT INTO candidate VALUES ('w1',?,?,0,88.0,1,0,0,'bbb','',1)",
                    (wall, now - 60))
        con.execute("INSERT INTO source_wall_handoff VALUES (?,?,?,?,?,?,?,?,?,?)",
                    (wall, "bag-source", "w1", now - 30 + i, 88.0, 12,
                     "bbb", "", "", "BAG SOURCE REWRITE"))

    captured = []
    saved = (CF._stored_cell_seed_order, CF.stored_cell_lever_seed,
             CF.piece_lever_seed, CF._seedable_units)
    try:
        CF._stored_cell_seed_order = lambda *a, **k: []
        CF.stored_cell_lever_seed = lambda *a, **k: []
        CF._seedable_units = lambda con, units: list(units)

        def _piece(con, units, wave, log=True):
            captured.extend(units)
            return [wall_units[0]]

        CF.piece_lever_seed = _piece
        args = argparse.Namespace(
            status="all", class_=None, module=None, order="shuffled",
            wave="seed_budget_2160", force=False, include_claimed=False,
            limit=50, no_reopen=True, log_reopen=False)
        with contextlib.redirect_stdout(io.StringIO()):
            rows = CF.select_units(con, args)
    finally:
        (CF._stored_cell_seed_order, CF.stored_cell_lever_seed,
         CF.piece_lever_seed, CF._seedable_units) = saved

    budget = CF.PIECE_SEED_MAX_UNITS
    assert budget >= 8, budget
    assert len(captured) >= budget, captured
    assert set(captured[:budget]) & set(age_units), captured[:budget]
    assert set(captured[:budget]) & set(wall_units), captured[:budget]
    assert [f"{r['module']}:{r['name']}" for r in rows][0] == wall_units[0], rows


def check_age_only_slice_keeps_only_units_with_a_spendable_lever():
    """DEFECT #1949: two levers in a 50-unit slice must not justify 48 re-derivations.

    auto181 pass 3 selected 50 age-only units.  All 50 had a prior candidate row and none
    had newer ledger evidence; exactly two owned a source-backed unchained body.  The old
    all-or-nothing guard saw a non-empty lever set and kept the entire slice, paying
    3,288.94 CPU-s / 1,478 compiles for 0 gains, 0 remeasurements and 0 installables.
    """
    import contextlib
    import io
    import time

    import candidate_factory as CF
    import unit_sections

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
        "CREATE TABLE candidate_wave(wave TEXT, units INT, installable INT, started REAL,"
        " finished REAL, cpu_s REAL)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT,"
        " seq_exact REAL, folded_exact REAL, size_equal INT, ts REAL,"
        " size_cand INT, size_retail INT, post TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL, measured INT)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
        "CREATE TABLE candidate_try(wave TEXT, unit TEXT, stage TEXT, strategy TEXT,"
        " improved INT, ts REAL)",
        "CREATE TABLE installable_handoff(unit TEXT)",
    ):
        con.execute(ddl)
    levers = ["main:__age_lever_a", "main:__age_lever_b"]
    stale_names = [f"main:__age_stale_{i}" for i in range(48)]
    # Two recently searched, installable-handoff cells make `done` non-empty without
    # competing for a factory slot: they are excluded as handed-off cells, so the 50
    # older candidate rows form the fresh pool under test.
    recent_names = ["main:__age_done_a", "main:__age_done_b"]
    names = levers + stale_names + recent_names
    for name in names:
        module, short = name.split(":", 1)
        con.execute("INSERT INTO unit VALUES (?,?, 'asm', 100, 1)", (module, short))
    for i, unit in enumerate(levers + stale_names):
        wave = f"w{i % 2}"
        ts = now - 7 * 3600 - i  # older than SEARCH_FRESH_HOURS: the fresh pool
        con.execute("INSERT INTO candidate VALUES (?,?,?,0,88.0,1,0,0,'aaa','',1)",
                    (wave, unit, ts))
        con.execute("INSERT INTO candidate_wave VALUES (?,1,0,?,?,0)",
                    (wave, ts - 60, ts))
    for i, unit in enumerate(recent_names):
        wave = f"done{i}"
        ts = now - 3600 - i
        con.execute("INSERT INTO candidate VALUES (?,?,?,0,100.0,1,1,0,'done','',1)",
                    (wave, unit, ts))
        con.execute("INSERT INTO candidate_wave VALUES (?,1,1,?,?,0)",
                    (wave, ts - 60, ts))
    for i, unit in enumerate(levers):
        sha = f"lever{i:08x}"
        con.execute("INSERT INTO body_measure VALUES (?,?,'','',90.0,90.0,1,?,100,100,'')",
                    (unit, sha, now - 10 * 3600))
        con.execute("INSERT INTO w_cand_src VALUES (?,?,'int x;\n')", (unit, sha))
    saved_mtimes = CF._fixer_mtimes
    saved_blocked = unit_sections.KNOWN_BUILD_BREAKING
    CF._fixer_mtimes = lambda: {"fake": 0.0}
    unit_sections.KNOWN_BUILD_BREAKING = set()
    try:
        args = argparse.Namespace(status="all", class_=None, module=None,
                                  order="size-asc", wave="age_only_wave", force=False,
                                  include_claimed=True, limit=50, no_reopen=True,
                                  plan=True, log_reopen=True)
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rows = CF.select_units(con, args)
    finally:
        CF._fixer_mtimes = saved_mtimes
        unit_sections.KNOWN_BUILD_BREAKING = saved_blocked
    got = {f"{r['module']}:{r['name']}" for r in rows}
    assert got == set(levers), (len(rows), sorted(got)[:5])
    assert not [r for r in rows if f"{r['module']}:{r['name']}" in stale_names]
    notices = [line for line in buf.getvalue().splitlines()
               if "age-only fresh unit(s) withheld" in line]
    assert len(notices) == 1 and "48 age-only" in notices[0], notices


def check_fresh_live_close_cells_survive_the_age_guard():
    """DEFECT #2155: a live 100% close cell on a FRESH unit is a spendable lever.

    auto193_020049 spent 467 levers on saturated bodies with ZERO close trials while
    main:__init_data and main:auto_fn_800B0074_text each owned four live 100% cells.
    The close-frontier reopen only inspects units in `done`, so those fresh units were
    age-deferred and then skipped by the top-up.  The worker's own cell predicate is
    the authority: a unit with a non-memoized close cell must lead the shuffled wave.
    """
    import contextlib
    import io
    import time

    import candidate_factory as CF
    import unit_sections

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
        "CREATE TABLE candidate_wave(wave TEXT, units INT, installable INT, started REAL,"
        " finished REAL, cpu_s REAL)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT,"
        " seq_exact REAL, folded_exact REAL, size_equal INT, ts REAL,"
        " size_cand INT, size_retail INT, post TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL, measured INT)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
        "CREATE TABLE candidate_try(wave TEXT, unit TEXT, stage TEXT, strategy TEXT,"
        " improved INT, ts REAL)",
        "CREATE TABLE installable_handoff(unit TEXT)",
    ):
        con.execute(ddl)
    close_unit = "main:__fresh_close_test"
    stale_unit = "main:__fresh_stale_test"
    done_units = ["main:__done_a", "main:__done_b"]
    for unit in (close_unit, stale_unit, *done_units):
        module, short = unit.split(":", 1)
        con.execute("INSERT INTO unit VALUES (?,?, 'asm', 100, 1)", (module, short))
    # Both pool units are age-only: their newest candidate row predates the 6 h window.
    for i, unit in enumerate((close_unit, stale_unit)):
        wave = f"w{i}"
        ts = now - 7 * 3600 - i
        con.execute("INSERT INTO candidate VALUES (?,?,?,0,70.0,0,0,0,'aaa','',1)",
                    (wave, unit, ts))
        con.execute("INSERT INTO candidate_wave VALUES (?,1,0,?,?,0)", (wave, ts - 60, ts))
    # Recent installable handoffs make `done` non-empty without competing for a slot.
    for i, unit in enumerate(done_units):
        wave = f"done{i}"
        ts = now - 3600 - i
        con.execute("INSERT INTO candidate VALUES (?,?,?,0,100.0,1,1,0,'done','',1)",
                    (wave, unit, ts))
        con.execute("INSERT INTO candidate_wave VALUES (?,1,1,?,?,0)", (wave, ts - 60, ts))
        con.execute("INSERT INTO installable_handoff VALUES (?)", (unit,))
    saved = (
        CF._fixer_mtimes, CF._live_close_cell_stats, CF.close_frontier_units,
        CF.unmemoized_close_frontier_units, CF._units_with_unchained_bodies,
        unit_sections.KNOWN_BUILD_BREAKING,
    )
    try:
        CF._fixer_mtimes = lambda: {"fake": 0.0}
        unit_sections.KNOWN_BUILD_BREAKING = set()
        # The cell is FRESH, so neither close-frontier reopen can see it.  Only the
        # worker-equivalent live-cell helper can name it as a lever.
        CF.close_frontier_units = lambda con_, done_, last_: set()
        CF.unmemoized_close_frontier_units = lambda con_, done_: set()
        CF._units_with_unchained_bodies = lambda con_: set()
        CF._live_close_cell_stats = lambda con_, rows_: {close_unit: (4, 100.0)}
        args = argparse.Namespace(status="all", class_=None, module=None,
                                  order="shuffled", wave="fresh_close_wave", force=False,
                                  include_claimed=True, limit=1, no_reopen=True,
                                  plan=True, log_reopen=True)
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rows = CF.select_units(con, args)
    finally:
        (CF._fixer_mtimes, CF._live_close_cell_stats, CF.close_frontier_units,
         CF.unmemoized_close_frontier_units, CF._units_with_unchained_bodies,
         unit_sections.KNOWN_BUILD_BREAKING) = saved
    got = {f"{r['module']}:{r['name']}" for r in rows}
    assert got == {close_unit}, (len(rows), sorted(got))
    assert "1 age-only fresh unit(s) withheld" in buf.getvalue(), buf.getvalue()
    src = (ROOT / "tools" / "candidate_factory.py").read_text()
    assert "| live_close_units) & pool_full" in src
    assert "priority = stale_units | reopened | close_frontier | live_close_units" in src


def check_live_close_cells_survive_a_source_wall_on_a_dry_pass():
    """DEFECT #2158: a source wall from priced cells must not hide untried close cells.

    auto194 pass 1 tried two of main:__init_data's four 100% cells and wrote a
    source-section wall.  Both dry seeders then published nothing and pass 2 ran ZERO units
    while two cells were still live.  `close` is the highest-yield stage in the project
    (6.3182 installs/1000s), so the unspent cells are a real fallback lever.
    """
    import candidate_factory as CF

    con = sqlite3.connect(":memory:")
    rows = [{"module": "main", "name": name, "text_size": 100}
            for name in ("__walled", "__handed", "__claimed", "__blocked", "__bag",
                         "__cooled")]
    saved = CF._live_close_cell_stats
    try:
        CF._live_close_cell_stats = lambda _con, _rows: {
            "main:__walled": (2, 100.0),
            "main:__handed": (4, 100.0),
            "main:__claimed": (1, 99.0),
            "main:__blocked": (3, 98.0),
            "main:__bag": (2, 100.0),
            "main:__cooled": (1, 100.0),
        }
        got = CF.close_reverify_fallback_units(
            con, rows,
            handed_off={"main:__handed"}, live={"main:__claimed"},
            blocked={"__blocked"}, wall_blocked={"main:__walled"},
            bag_walls={"main:__bag"})
    finally:
        CF._live_close_cell_stats = saved
    assert got == {"main:__walled"}, got

    src = (ROOT / "tools" / "candidate_factory.py").read_text()
    assert "close_reverify_fallback_units(" in src
    assert '"kind": "live_close_reverify_fallback"' in src
    assert ("if (not seeded and (withheld_tail or not out) and not explicit"
            in src), "the fallback must run only on a dry/withheld pass"
    assert src.count("withheld_tail = False") >= 2, \
        "the fallback must clear the withholding before the worker runs"


def check_age_deferred_units_get_a_piece_seed_on_a_dry_pass():
    """DEFECT #1949: a withheld age-only cell must not be stranded forever.

    The guard keeps 48 leverless cells out of a populated sweep.  On the next dry pass the
    seeder must try to CREATE a lever for them; otherwise those cells have no path back
    into the factory and the stop row becomes permanent for the rest of the open set.
    """
    import contextlib
    import io
    import time

    import candidate_factory as CF
    import unit_sections

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
        "CREATE TABLE candidate_wave(wave TEXT, units INT, installable INT, started REAL,"
        " finished REAL, cpu_s REAL)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT,"
        " seq_exact REAL, folded_exact REAL, size_equal INT, ts REAL,"
        " size_cand INT, size_retail INT, post TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL, measured INT)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
        "CREATE TABLE candidate_try(wave TEXT, unit TEXT, stage TEXT, strategy TEXT,"
        " improved INT, ts REAL)",
        "CREATE TABLE installable_handoff(unit TEXT)",
    ):
        con.execute(ddl)
    unit = "main:__age_seed_test"
    done = "main:__age_seed_done"
    for full in (unit, done):
        module, name = full.split(":", 1)
        con.execute("INSERT INTO unit VALUES (?,?,'asm',100,1)", (module, name))
    # One old candidate row: fresh pool, but no spendable lever.
    con.execute("INSERT INTO candidate VALUES ('w0',?,?,0,88.0,1,0,0,'aaa','',1)",
                (unit, now - 7 * 3600))
    con.execute("INSERT INTO candidate_wave VALUES ('w0',1,0,?,?,0)",
                (now - 7 * 3600 - 60, now - 7 * 3600))
    # One recent installable handoff: makes `done` non-empty without competing for a slot.
    con.execute("INSERT INTO candidate VALUES ('w1',?,?,0,100.0,1,1,0,'done','',1)",
                (done, now - 3600))
    con.execute("INSERT INTO candidate_wave VALUES ('w1',1,1,?,?,0)",
                (now - 3600 - 60, now - 3600))

    calls = []

    def _seed(connection, units, wave, log=True):
        calls.append((list(units), wave))
        return [unit]

    saved_seed = CF.piece_lever_seed
    saved_mtimes = CF._fixer_mtimes
    saved_blocked = unit_sections.KNOWN_BUILD_BREAKING
    CF.piece_lever_seed = _seed
    CF._fixer_mtimes = lambda: {"fake": 0.0}
    unit_sections.KNOWN_BUILD_BREAKING = set()
    try:
        args = argparse.Namespace(status="all", class_=None, module=None,
                                  order="size-asc", wave="age_seed_wave", force=False,
                                  include_claimed=True, limit=50, no_reopen=True,
                                  plan=False, log_reopen=True)
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rows = CF.select_units(con, args)
    finally:
        CF.piece_lever_seed = saved_seed
        CF._fixer_mtimes = saved_mtimes
        unit_sections.KNOWN_BUILD_BREAKING = saved_blocked
    assert [r["name"] for r in rows] == ["__age_seed_test"], rows
    assert len(calls) == 1 and calls[0] == ([unit], "age_seed_wave"), calls
    assert "1 age-only fresh unit(s) withheld" in buf.getvalue(), buf.getvalue()


def check_seed_preflight_skips_unbuildable_incumbents():
    """DEFECT #2133: do not spend a dry seed budget on a body that never built.

    auto189_183302 stopped dry after `stored_cell_lever_seed` priced six built=0 /
    seq_exact=0 incumbents (m4:fn_8_*) and `piece_lever_seed` then re-tried the first
    three, all of which died with "base does not compile".  Preflight the pool once in
    select_units so BOTH seeders start at the first buildable incumbent.
    """
    import contextlib
    import io
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
        "CREATE TABLE candidate_wave(wave TEXT, units INT, installable INT, started REAL,"
        " finished REAL, cpu_s REAL)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT,"
        " seq_exact REAL, folded_exact REAL, size_equal INT, ts REAL,"
        " size_cand INT, size_retail INT, post TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL, measured INT)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
        "CREATE TABLE candidate_try(wave TEXT, unit TEXT, stage TEXT, strategy TEXT,"
        " improved INT, ts REAL)",
        "CREATE TABLE installable_handoff(unit TEXT)",
        "CREATE TABLE best_candidate(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT,"
        " post TEXT, suffix TEXT, seq_exact REAL, ts REAL, installable INT,"
        " asm_block INT, built INT)",
    ):
        con.execute(ddl)
    bad = [f"main:__seed_preflight_bad{i}" for i in range(3)]
    good = "main:__seed_preflight_good"
    done = "main:__seed_preflight_done"
    for full in bad + [good, done]:
        module, name = full.split(":", 1)
        con.execute("INSERT INTO unit VALUES (?,?,'asm',100,1)", (module, name))
    # Four age-deferred units: one old candidate row, no spendable body or ledger lever.
    for full in bad + [good]:
        con.execute("INSERT INTO candidate VALUES ('w0',?,?,0,88.0,1,0,0,'aaa','',1)",
                    (full, now - 7 * 3600))
    con.execute("INSERT INTO candidate_wave VALUES ('w0',4,0,?,?,0)",
                (now - 7 * 3600 - 60, now - 7 * 3600))
    con.execute("INSERT INTO candidate VALUES ('w1',?,?,0,100.0,1,1,0,'done','',1)",
                (done, now - 3600))
    con.execute("INSERT INTO candidate_wave VALUES ('w1',1,1,?,?,0)",
                (now - 3600 - 60, now - 3600))
    for full in bad:
        con.execute("INSERT INTO best_candidate VALUES "
                    "(?,?,'GC/1.3.2','[]','',NULL,0,1.0,0,0,0)", (full, "deadbeef"))
    con.execute("INSERT INTO best_candidate VALUES "
                "(?,?,'GC/1.3','[]','',NULL,88.0,1.0,0,0,1)", (good, "abcdef01"))
    assert CF._seedable_units(con, bad + [good]) == [good]

    calls = []

    def _stored(connection, units, wave, log=True, bag_walls=None):
        calls.append(("stored", list(units)))
        return []

    def _piece(connection, units, wave, log=True):
        calls.append(("piece", list(units)))
        return [good]

    saved_stored = CF.stored_cell_lever_seed
    saved_piece = CF.piece_lever_seed
    CF.stored_cell_lever_seed = _stored
    CF.piece_lever_seed = _piece
    try:
        args = argparse.Namespace(status="all", class_=None, module=None,
                                  order="size-asc", wave="seed_preflight_wave",
                                  force=False, include_claimed=True, limit=50,
                                  no_reopen=True, plan=False, log_reopen=True)
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rows = CF.select_units(con, args)
    finally:
        CF.stored_cell_lever_seed = saved_stored
        CF.piece_lever_seed = saved_piece
    assert [r["name"] for r in rows] == ["__seed_preflight_good"], rows
    assert calls, calls
    for kind, units in calls:
        assert units == [good], (kind, units)
    assert "seed preflight skipped 3 unit(s)" in buf.getvalue(), buf.getvalue()
    con.close()


def check_starved_tail_is_seeded_before_being_withheld():
    """DEFECT #1951: seed the withheld starved tail, not only wall/age cells.

    auto183_063717 selected 3 unchained-body units, withheld them as a starved tail,
    then spent the whole dry-pass seed budget on 3 DIFFERENT wall units that published
    nothing.  selected=0, lever_spend=0, and the supervisor stopped.  The seed pool
    must lead with the units the pass withheld so the piece seeder can create a lever
    for exactly those cells.
    """
    import contextlib
    import io
    import json
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
        "CREATE TABLE candidate_wave(wave TEXT, units INT, installable INT, started REAL,"
        " finished REAL, cpu_s REAL)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, size_equal INT,"
        " ts REAL, size_cand INT, size_retail INT, post TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
        "CREATE TABLE candidate_try(wave TEXT, unit TEXT, stage TEXT, strategy TEXT,"
        " improved INT, ts REAL)",
        "CREATE TABLE installable_handoff(unit TEXT)",
    ):
        con.execute(ddl)
    unit = "main:__starved_seed_test"
    con.execute("INSERT INTO unit VALUES ('main','__starved_seed_test','asm',100,1)")
    # Two completed no-gain waves cool the unit; the body is older than the ledger row so
    # it is not informed evidence - only the unchained-body fallback surfaces it.
    for wave, ts in (("w1", now - 7200), ("w2", now - 60)):
        con.execute("INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,installable) "
                    "VALUES (?,?,?,0,90.0,1,0)", (wave, unit, ts))
        con.execute("INSERT INTO candidate_wave VALUES (?,1,0,?,?,0)", (wave, ts, ts))
    con.execute("INSERT INTO body_measure VALUES (?,?,90.0,1,?,100,100,'')",
                (unit, "abc", now - 3600))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?)", (unit, "abc", "int x;\n"))
    con.executemany("INSERT INTO candidate_try VALUES (?,?,?,?,0,?)",
                    [("w2", unit, "shape1", f"lever{i}", now - 60) for i in range(211)])

    calls = []

    def _no_stored(connection, units, wave, log=True, bag_walls=None):
        calls.append(("stored", list(units), wave))
        return []

    def _piece(connection, units, wave, log=True):
        calls.append(("piece", list(units), wave))
        return [unit]  # the seeder published a new body for the withheld unit

    saved_stored = CF.stored_cell_lever_seed
    saved_piece = CF.piece_lever_seed
    saved_mtimes = CF._fixer_mtimes
    CF.stored_cell_lever_seed = _no_stored
    CF.piece_lever_seed = _piece
    CF._fixer_mtimes = lambda: {"fake": 0.0}
    try:
        args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                                  wave="starved_seed_wave", force=False,
                                  include_claimed=True, limit=50, no_reopen=True,
                                  plan=False, log_reopen=True)
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rows = CF.select_units(con, args)
    finally:
        CF.stored_cell_lever_seed = saved_stored
        CF.piece_lever_seed = saved_piece
        CF._fixer_mtimes = saved_mtimes
    # The published lever releases the withheld tail back into this wave's work.
    assert [r["name"] for r in rows] == ["__starved_seed_test"], rows
    piece_calls = [c for c in calls if c[0] == "piece"]
    assert len(piece_calls) == 1, calls
    # The withheld starved unit leads the seed pool; it gets the first piece slots.
    assert piece_calls[0][1][0] == unit, calls
    notices = [json.loads(line) for line in buf.getvalue().splitlines()
               if line.startswith("{")]
    assert not [n for n in notices if n.get("kind") == "selection_exhaustion"], notices


def check_piece_seed_rejects_incompatible_donor_lines():
    """auto176_025339-piece spent 8 compiles on donor lines that could not build."""
    import sys
    import tempfile
    import types
    from pathlib import Path

    import candidate_factory as CF

    base = "void f(void) { int a; float f; a = 1; f = 2.0; }\n"
    assert CF._compatible_piece_donor(base, "a = 1;", "res = g(p, len);") is False
    assert CF._compatible_piece_donor(base, "a = 1;", "}") is False
    assert CF._compatible_piece_donor(base, "a = 1;", "f = 3.0;") is True
    assert CF._compatible_piece_donor(base, "a = 1;", "if (a == 0) {") is False
    assert CF._compatible_piece_donor(base, "if (a == 1) {", "if (a == 0) {") is True

    with tempfile.TemporaryDirectory() as td:
        src = Path(td) / "base.c"
        src.write_text(base)
        fake_btp = types.SimpleNamespace(
            analyse=lambda unit: {"unit": unit, "base": str(src)},
            glob_plan=lambda unit, plan: [
                {"line": 1, "text": "a = 1;",
                 "variants": ["res = g(p, len);", "}", "f = 3.0;"],
                 "words": ["0x0", "0x4", "0x8"]}])
        saved_btp = sys.modules.get("body_try_piece")
        sys.modules["body_try_piece"] = fake_btp
        import handlers.candidate as HC
        saved_exp = HC.experiment
        captured = {}

        def fake_exp(unit, **kwargs):
            captured.update(kwargs)
            return {"published": {"published": False}}

        HC.experiment = fake_exp
        con = sqlite3.connect(":memory:")
        con.row_factory = sqlite3.Row
        for ddl in (
            "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, ts REAL, "
            "seq_exact REAL, size_equal INT)",
            "CREATE TABLE source_wall_handoff(unit TEXT, ts REAL)",
            "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
            "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
            "CREATE TABLE best_candidate(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT, "
            "post TEXT, suffix TEXT)",
            "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
        ):
            con.execute(ddl)
        con.execute("INSERT INTO best_candidate VALUES "
                    "('main:x','aaa','GC/1.3',?, 'post-all', NULL)",
                    ('["-O4,p", "-Cpp_exceptions", "off"]',))
        con.execute("INSERT INTO w_cand_src VALUES ('main:x','bbb',?)",
                    ("void f(void) {\n    int a;\n    float f;\n"
                     "    a = 9;\n    f = 3.0;\n}\n",))
        con.execute("INSERT INTO body_measure VALUES ('main:x','bbb',0,94.0,1)")
        try:
            assert CF.piece_lever_seed(con, ["main:x"], "seed_wave", log=False) == []
        finally:
            HC.experiment = saved_exp
            if saved_btp is None:
                sys.modules.pop("body_try_piece", None)
            else:
                sys.modules["body_try_piece"] = saved_btp
        trials = captured.get("trials") or []
        assert len(trials) == 1 and trials[0]["replace"] == "f = 3.0;", trials
        # DEFECT #1944: the donor edit must be priced with the incumbent's exact recipe,
        # not the module default recipe that made a size-equal body look size-unequal.
        assert captured.get("compiler") == "GC/1.3", captured
        assert captured.get("flags") == ["-O4,p", "-Cpp_exceptions", "off"], captured
        assert captured.get("post") == "post-all", captured


def check_tier2_piece_donor_is_priced_and_labelled():
    """#2165: a same-unit near-exact donor with the same source shape is a real lever.

    auto199_123648 stopped dry with every selected unit on a terminal bag/source wall and no
    tier-1 size-equal donor line.  diag_2163 measured 845 excluded compatible variants across
    39 units.  Tier 2 must still refuse a donor with a different line count, an undeclared
    identifier, or a different statement kind, and the verdict must be memoized under a
    tier-2 key rather than mistaken for a tier-1 refusal.
    """
    import sys
    import tempfile
    import types
    from pathlib import Path

    import candidate_factory as CF

    base = ("void f(void) {\n"
            "    int a;\n"
            "    float f;\n"
            "    a = 1;\n"
            "}\n")
    with tempfile.TemporaryDirectory() as td:
        src = Path(td) / "base.c"
        src.write_text(base)
        fake_btp = types.SimpleNamespace(
            analyse=lambda unit: {"unit": unit, "base": str(src)},
            glob_plan=lambda unit, plan: [{
                "line": 4, "text": "a = 1;",
                "variants": ["a = 7;", "res = g(p, len);", "if (a == 0) {",
                             "f = 3.0;", "}"],
                "words": ["0x0", "0x4", "0x8", "0xc", "0x10"]}])
        saved_btp = sys.modules.get("body_try_piece")
        sys.modules["body_try_piece"] = fake_btp
        import handlers.candidate as HC
        saved_exp = HC.experiment
        captured = {}

        def fake_exp(unit, **kwargs):
            captured.update(kwargs)
            return {"published": {"published": False},
                    "rows": [{"not_installable": ["terminal tier2 verdict"]}]}

        HC.experiment = fake_exp
        con = sqlite3.connect(":memory:")
        con.row_factory = sqlite3.Row
        for ddl in (
            "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, ts REAL, "
            "seq_exact REAL, size_equal INT)",
            "CREATE TABLE source_wall_handoff(unit TEXT, ts REAL)",
            "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
            "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
            "CREATE TABLE best_candidate(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT, "
            "post TEXT, suffix TEXT)",
            "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
        ):
            con.execute(ddl)
        con.execute("INSERT INTO best_candidate VALUES "
                    "('main:x','aaa','GC/1.3',?, 'post-all', NULL)",
                    ('["-O4,p", "-Cpp_exceptions", "off"]',))
        donors = {
            # Same five-line shape, near-exact, size-unequal: tier 2 admits these lines.
            "ccc": ("void f(void) {\n int a;\n float f;\n f = 3.0;\n}\n", 92.0),
            "eee": ("void f(void) {\n int a;\n float f;\n res = g(p, len);\n}\n", 94.0),
            "fff": ("void f(void) {\n int a;\n float f;\n if (a == 0) {\n}\n", 95.0),
            # Four-line body: excluded by the source-shape gate even though "a = 7;" is
            # otherwise identifier-compatible.
            "ddd": ("void f(void) {\n int a;\n a = 7;\n}\n", 93.0),
        }
        for sha, (text, seq) in donors.items():
            con.execute("INSERT INTO w_cand_src VALUES ('main:x',?,?)", (sha, text))
            con.execute("INSERT INTO body_measure VALUES ('main:x',?,0,?,0)",
                        (sha, seq))
        try:
            allowed = CF._tier2_donor_lines(con, "main:x", "aaa",
                                            CF._piece_line_count(base))
            assert "f = 3.0;" in allowed, allowed
            assert "a = 7;" not in allowed, allowed  # different source line count
            assert not CF._size_equal_donor_lines(con, "main:x", "aaa"), \
                "tier 1 must be empty for this reproducer"
            assert CF.piece_lever_seed(con, ["main:x"], "tier2_wave", log=False) == []
            memo = con.execute(
                "SELECT sig, detail FROM seeder_failure_memo WHERE unit='main:x'").fetchone()
        finally:
            HC.experiment = saved_exp
            if saved_btp is None:
                sys.modules.pop("body_try_piece", None)
            else:
                sys.modules["body_try_piece"] = saved_btp

    trials = captured.get("trials") or []
    assert [t["replace"] for t in trials] == ["f = 3.0;"], trials
    assert trials[0]["label"].startswith("piece2:"), trials
    # DEFECT #1944 still holds: the tier-2 edit is priced under the incumbent recipe.
    assert captured.get("compiler") == "GC/1.3", captured
    assert captured.get("flags") == ["-O4,p", "-Cpp_exceptions", "off"], captured
    assert captured.get("post") == "post-all", captured
    assert memo is not None, "a terminal tier-2 verdict must be memoized"
    # DEFECT #2245: the verdict belongs to the DONOR, not the four-label trial set.
    assert "|donor:2:4:" in memo["sig"], memo["sig"]
    assert "terminal tier2 verdict" in memo["detail"], memo["detail"]

    src_text = (ROOT / "tools" / "candidate_factory.py").read_text()
    assert "PIECE_TIER2_MAX_BODIES" in src_text
    assert "PIECE_TIER2_MAX_TRIALS" not in src_text, \
        "the set-level tier caps died with the set-level memo"


def check_corpus_donor_tier_escapes_memoized_terminal_piece_verdict():
    """#2225/#2245: a memoized donor must not hide a corpus donor lever.

    auto214_120319 stopped dry with seven of eight piece slots on 'memo: terminal piece seed
    verdict'.  Both same-unit tiers draw only from this unit's stored bodies, while
    `body_piece` still knows cross-unit lines that emit retail's differing word.  The third
    tier must carry its own label and donor signature: a LEGACY set-level verdict (a sig that
    names a label list) must not seal the unit, a donor whose own verdict is memoized is
    still skipped, and the remaining fresh donor is published under the incumbent recipe.
    """
    import contextlib
    import io
    import json
    import sys
    import tempfile
    import types
    from pathlib import Path

    import candidate_factory as CF

    base = ("void f(void) {\n"
            "    int a;\n"
            "    float f;\n"
            "    a = 1;\n"
            "}\n")
    with tempfile.TemporaryDirectory() as td:
        src = Path(td) / "base.c"
        src.write_text(base)
        fake_btp = types.SimpleNamespace(
            _suffix=lambda _text: ".c",
            analyse=lambda unit: {"unit": unit, "base": str(src)},
            glob_plan=lambda unit, plan: [{
                "line": 4, "text": "a = 1;",
                "variants": ["a = 2;", "f = 3.0;"],
                "words": ["0x0", "0x4"]}])
        saved_btp = sys.modules.get("body_try_piece")
        sys.modules["body_try_piece"] = fake_btp
        import handlers.candidate as HC
        saved_exp = HC.experiment
        captured: dict[str, dict] = {}

        def fake_exp(unit, **kwargs):
            captured[unit] = kwargs
            return {"published": {"published": True}}

        HC.experiment = fake_exp
        con = sqlite3.connect(":memory:")
        con.row_factory = sqlite3.Row
        for ddl in (
            "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, ts REAL, "
            "seq_exact REAL, size_equal INT)",
            "CREATE TABLE source_wall_handoff(unit TEXT, ts REAL)",
            "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
            "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
            "CREATE TABLE best_candidate(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT, "
            "post TEXT, suffix TEXT)",
            "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
            "CREATE TABLE body_piece(word TEXT, unit TEXT, line_no INT, text TEXT, "
            "kind TEXT, class TEXT, ts REAL, lang TEXT)",
            "CREATE TABLE seeder_failure_memo(key TEXT PRIMARY KEY, unit TEXT, seed TEXT, "
            "sig TEXT, ts REAL, detail TEXT)",
        ):
            con.execute(ddl)
        units = ["main:__corpus_fresh", "main:__corpus_memoized"]
        for unit in units:
            con.execute("INSERT INTO best_candidate VALUES "
                        "('" + unit + "','aaa','GC/1.3',?, 'post-all', NULL)",
                        ('["-O4,p", "-Cpp_exceptions", "off"]',))
            con.execute("INSERT INTO w_cand_src VALUES (?,?,?)",
                        (unit, "bbb", "void f(void) {\n int a;\n float f;\n"
                                      " a = 2;\n}\n"))
            con.execute("INSERT INTO body_measure VALUES (?,?,0,94.0,1)",
                        (unit, "bbb"))
        con.execute("INSERT INTO body_piece VALUES "
                    "('00000000','other:fn',9,'f = 3.0;','body','rd',1.0,'.c')")
        # DEFECT #2245: the donor signature is what the memo names.  Compute it through the
        # ranking helper so the fixture cannot drift from the production key format.
        slots = fake_btp.glob_plan(units[0], {})
        ranking = CF._piece_trial_ranking(slots, base, {"a = 2;"}, set(), {"f = 3.0;"})
        sigs = {c["label"]: c["sig"] for c in ranking}
        assert set(sigs) == {"piece:4:0", "piece3:4:0"}, ranking
        legacy_sig = "aaa|piece:4:0|corpus:piece3:4:0"
        con.execute("INSERT INTO seeder_failure_memo VALUES (?,?,?,?,?,?)",
                    (CF._seeder_memo_key(units[0], legacy_sig), units[0], "seeder",
                     legacy_sig, 1.0, "terminal set verdict"))
        for label in ("piece:4:0", "piece3:4:0"):
            donor_sig = f"aaa|{sigs[label]}"
            con.execute("INSERT INTO seeder_failure_memo VALUES (?,?,?,?,?,?)",
                        (CF._seeder_memo_key(units[1], donor_sig), units[1], "seeder",
                         donor_sig, 1.0, "terminal donor verdict"))
        buf = io.StringIO()
        try:
            with contextlib.redirect_stdout(buf):
                seeded = CF.piece_lever_seed(con, units, "corpus_wave", log=True)
        finally:
            HC.experiment = saved_exp
            if saved_btp is None:
                sys.modules.pop("body_try_piece", None)
            else:
                sys.modules["body_try_piece"] = saved_btp

    assert seeded == [units[0]], seeded
    assert set(captured) == {units[0]}, captured
    trials = captured[units[0]].get("trials") or []
    assert [t["label"] for t in trials] == ["piece:4:0", "piece3:4:0"], trials
    assert [t["replace"] for t in trials] == ["a = 2;", "f = 3.0;"], trials
    assert captured[units[0]].get("compiler") == "GC/1.3", captured
    assert captured[units[0]].get("flags") == ["-O4,p", "-Cpp_exceptions", "off"], captured
    assert captured[units[0]].get("post") == "post-all", captured
    assert captured[units[0]].get("suffix") is None, captured
    assert con.execute("SELECT 1 FROM seeder_failure_memo WHERE key=?",
                       (CF._seeder_memo_key(units[0], legacy_sig),)).fetchone(), \
        "the legacy terminal verdict must remain memoized"
    notices = [json.loads(line) for line in buf.getvalue().splitlines()
               if line.startswith("{")]
    attempts = {a["unit"]: a for n in notices
                if n.get("kind") == "piece_lever_seed" for a in n.get("attempts", [])}
    assert attempts[units[0]].get("tier3") == 1, attempts
    assert attempts[units[0]].get("donors_left") == 0, attempts
    assert "already priced" in attempts[units[1]].get("error", ""), attempts
    con.close()


def check_piece_donor_memo_advances_to_next_ranked_donors():
    """#2245: a terminal verdict seals ONE donor, not the unit's whole donor list.

    mb10a:fn_18_28C0 owns 221 identifier-compatible corpus donors and
    main:auto_03_8001EBF4_text owns 107, but the old selector built four trials, memoized
    the LABEL LIST, and the next pass rebuilt the same four and hit its own memo.  Each
    trial is an independent single-line edit, so the next pass must continue with the next
    untried donors in rank order and stop only when the list is genuinely exhausted.
    """
    import contextlib
    import io
    import json
    import sys
    import tempfile
    import types
    from pathlib import Path

    import candidate_factory as CF

    base = ("void f(void) {\n"
            "    int a;\n"
            "    a = 1;\n"
            "}\n")
    donors = [f"a = {n};" for n in (2, 3, 4, 5, 6, 7)]
    with tempfile.TemporaryDirectory() as td:
        src = Path(td) / "base.c"
        src.write_text(base)
        slots = [{"line": 3, "text": "a = 1;", "variants": donors,
                  "words": [f"{0x10 + 4 * i:#x}" for i in range(len(donors))]}]
        fake_btp = types.SimpleNamespace(
            _suffix=lambda _text: ".c",
            analyse=lambda unit: {"unit": unit, "base": str(src)},
            glob_plan=lambda unit, plan: slots)
        saved_btp = sys.modules.get("body_try_piece")
        sys.modules["body_try_piece"] = fake_btp
        import handlers.candidate as HC
        saved_exp = HC.experiment
        captured: list[list[str]] = []

        def fake_exp(unit, **kwargs):
            trials = kwargs.get("trials") or []
            captured.append([t["replace"] for t in trials])
            # A failed call's BEST row still published nothing.  Returning it as `best`
            # must not exempt it from the memo, or the rank-0 donor is re-priced forever
            # (the repeated `piece3:91:0` on main:auto_03_8001EBF4_text).
            best = {"label": trials[0]["label"]} if trials else None
            return {"published": {"published": False}, "best": best,
                    "rows": [{"not_installable": ["terminal donor verdict"]}]}

        HC.experiment = fake_exp
        con = sqlite3.connect(":memory:")
        con.row_factory = sqlite3.Row
        for ddl in (
            "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, ts REAL, "
            "seq_exact REAL, size_equal INT)",
            "CREATE TABLE source_wall_handoff(unit TEXT, ts REAL)",
            "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
            "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
            "CREATE TABLE best_candidate(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT, "
            "post TEXT, suffix TEXT)",
            "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
            "CREATE TABLE body_piece(word TEXT, unit TEXT, line_no INT, text TEXT, "
            "kind TEXT, class TEXT, ts REAL, lang TEXT)",
        ):
            con.execute(ddl)
        con.execute("INSERT INTO best_candidate VALUES "
                    "('main:x','aaa','GC/1.3','[]','',NULL)")
        con.executemany("INSERT INTO body_piece VALUES (?,?,?,?,?,?,?,?)",
                        [("00000000", "other:fn", 9, d, "body", "rd", 1.0, ".c")
                         for d in donors])
        ranking = CF._piece_trial_ranking(slots, base, set(), set(), set(donors))
        expected = [[c["replace"] for c in ranking[i:i + 2]] for i in (0, 2, 4)]
        saved_budget = CF.PIECE_SEED_MAX_TRIALS
        CF.PIECE_SEED_MAX_TRIALS = 2
        buf = io.StringIO()
        try:
            with contextlib.redirect_stdout(buf):
                for _ in range(3):
                    assert CF.piece_lever_seed(con, ["main:x"], "advance_wave",
                                               log=True) == []
                assert CF.piece_lever_seed(con, ["main:x"], "advance_wave",
                                           log=True) == []
            notices = [json.loads(line) for line in buf.getvalue().splitlines()
                       if line.startswith("{")]
            exhausted = notices[-1:]
        finally:
            CF.PIECE_SEED_MAX_TRIALS = saved_budget
            HC.experiment = saved_exp
            if saved_btp is None:
                sys.modules.pop("body_try_piece", None)
            else:
                sys.modules["body_try_piece"] = saved_btp

    assert captured == expected, (captured, expected)
    assert sorted(sum(captured, [])) == sorted(donors), "every donor priced exactly once"
    memos = con.execute("SELECT sig FROM seeder_failure_memo WHERE unit='main:x'").fetchall()
    assert len(memos) == len(donors), memos
    assert all("|donor:3:" in r["sig"] for r in memos), [r["sig"] for r in memos]
    # The pass read must see the donor pool shrink: `donors_left` counts donors the unit has
    # never priced, so 6 donors at 2 trials per call reports 4, 2, 0 - the old formula
    # reported 4, 4, 4 and made an advancing seeder look stuck.
    left = [a.get("donors_left") for n in notices
            for a in n.get("attempts", []) if a.get("unit") == "main:x"]
    assert left[:3] == [4, 2, 0], left
    attempts = {a["unit"]: a for n in exhausted
                if n.get("kind") == "piece_lever_seed" for a in n.get("attempts", [])}
    assert "already priced" in attempts["main:x"].get("error", ""), attempts
    con.close()


def check_piece_trial_ranking_prefers_most_words_fixed():
    """#2245: inside a tier, price the donor that answers the most residual words first.

    The old builder sorted each slot's compatible variants and then appended them slot by
    slot, truncating at the trial budget, so a high-value donor on a later slot was never
    reached.  `glob_plan` stores ONE hex-offset string per variant, so the ranker must count
    the DISTINCT offsets a donor line is recalled for - not the width of the address string
    (the old `len(words[i])` bug).  Ranking is global: tier, then offsets answered, then
    line/digest.
    """
    import candidate_factory as CF

    base = ("void f(void) {\n"
            "    a = 1;\n"
            "    b = 2;\n"
            "    c = 3;\n"
            "}\n")
    slots = [
        {"line": 2, "text": "a = 1;", "variants": ["a = 9;"], "words": ["0x10"]},
        {"line": 3, "text": "b = 2;", "variants": ["a = 9;", "b = 9;"],
         "words": ["0x14", "0x18"]},
        {"line": 4, "text": "c = 3;", "variants": ["a = 9;", "c = 9;"],
         "words": ["0x1c", "0x20"]},
    ]
    rank = CF._piece_trial_ranking(slots, base,
                                   {"a = 9;", "b = 9;", "c = 9;"}, set(), set())
    assert [(c["replace"], c["line"]) for c in rank] == [
        ("a = 9;", 2), ("a = 9;", 3), ("a = 9;", 4), ("b = 9;", 3), ("c = 9;", 4)], rank
    assert [c["fixed"] for c in rank] == [3, 3, 3, 1, 1], rank
    assert [c["tier"] for c in rank] == [1, 1, 1, 1, 1], rank
    assert [c["label"] for c in rank] == [
        "piece:2:0", "piece:3:1", "piece:4:2", "piece:3:3", "piece:4:4"], rank


def check_piece_seed_preflight_drops_uncensus_and_demotes_tu():
    """#2245: 46 best_candidate rows have no census row and 21 are tu_* joins.

    `BTP.analyse` raises `ValueError: unknown unit` for a renamed/merged symbol after the
    seeder has paid its bookkeeping, and a tu_* row measures one donor edit over every member
    at once (four of eight slots in auto248_171143 went to TUs that published nothing).  Drop
    the uncensus'd cell at preflight and sort TUs behind the per-function cells.
    """
    import sys
    import types

    import candidate_factory as CF

    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    fake_btp = types.SimpleNamespace(_suffix=lambda _text: ".c")
    saved_btp = sys.modules.get("body_try_piece")
    sys.modules["body_try_piece"] = fake_btp
    try:
        con.execute("CREATE TABLE unit(module TEXT, name TEXT)")
        con.execute("CREATE TABLE best_candidate(unit TEXT, sha1 TEXT, path TEXT, "
                    "seq_exact REAL, built INT, asm_block INT)")
        con.execute("CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)")
        con.execute("CREATE TABLE body_piece(text TEXT, kind TEXT, lang TEXT, ts REAL)")
        con.execute("INSERT INTO body_piece VALUES ('int a = 1;','body','.c',1.0)")
        con.execute("INSERT INTO unit VALUES ('main','present')")
        con.execute("INSERT INTO unit VALUES ('main','tu_9')")
        con.execute("INSERT INTO unit VALUES ('main','nobody')")
        for unit in ("main:present", "main:tu_9"):
            con.execute("INSERT INTO best_candidate VALUES (?,?,?,?,?,?)",
                        (unit, "aaa", "scratch/cand/x.c", 95.0, 1, 0))
            con.execute("INSERT INTO w_cand_src VALUES (?,?,?)",
                        (unit, "aaa", "void f(void) {\n int a = 1;\n}"))
        # `main:missing` has a best_candidate row but no census row; `main:nobody` has a
        # census row but no incumbent body.  Neither can be priced.
        con.execute("INSERT INTO best_candidate VALUES "
                    "('main:missing','aaa','scratch/cand/x.c',95.0,1,0)")
        units = ["main:present", "main:missing", "main:tu_9", "main:nobody"]
        assert CF._seedable_units(con, units) == ["main:present", "main:tu_9"]
        ordered = CF._piece_corpus_seed_order(con, ["main:tu_9", "main:present"])
        assert ordered == ["main:present", "main:tu_9"], ordered
    finally:
        con.close()
        if saved_btp is None:
            sys.modules.pop("body_try_piece", None)
        else:
            sys.modules["body_try_piece"] = saved_btp


def check_corpus_ranked_seed_order_reaches_high_donor_cells():
    """#2226: after a failed stored seed, price the corpus-rich cells first.

    auto215_121723 spent all eight piece slots on stored-cell/wall-ranked units.  The seed
    pool already contained cells whose incumbent source shared 168-304 lines with
    `body_piece`, but they sat behind wrong-bag wall cells, so the corpus tier never reached
    them.  Rank by cheap corpus-line overlap, then by the published score as a tie-break.
    """
    import sqlite3
    import sys
    import types

    import candidate_factory as CF

    fake_btp = types.SimpleNamespace(_suffix=lambda _text: ".c")
    saved_btp = sys.modules.get("body_try_piece")
    sys.modules["body_try_piece"] = fake_btp
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    try:
        con.execute("CREATE TABLE best_candidate(unit TEXT, sha1 TEXT, path TEXT, "
                    "seq_exact REAL)")
        con.execute("CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)")
        con.execute("CREATE TABLE body_piece(text TEXT, kind TEXT, lang TEXT, ts REAL)")
        con.executemany("INSERT INTO body_piece VALUES (?,?,?,?)", [
            ("int a = 1;", "body", ".c", 1.0),
            ("int b = 2;", "body", ".c", 1.0),
        ])
        units = ["main:wall_low", "main:corpus_high", "main:corpus_tie_a",
                 "main:corpus_tie_b"]
        bodies = {
            "main:wall_low": "void f(void) { int z = 9; }",
            "main:corpus_high": "void f(void) { int a = 1;\n int b = 2; }",
            "main:corpus_tie_a": "void f(void) { int a = 1; }",
            "main:corpus_tie_b": "void f(void) { int b = 2; }",
        }
        scores = {"main:wall_low": 95.0, "main:corpus_high": 70.0,
                  "main:corpus_tie_a": 90.0, "main:corpus_tie_b": 80.0}
        for unit in units:
            con.execute("INSERT INTO best_candidate VALUES (?,?,?,?)",
                        (unit, "aaa", None, scores[unit]))
            con.execute("INSERT INTO w_cand_src VALUES (?,?,?)",
                        (unit, "aaa", bodies[unit]))
        ordered = CF._piece_corpus_seed_order(con, units)
        assert ordered == ["main:corpus_high", "main:corpus_tie_b",
                           "main:corpus_tie_a", "main:wall_low"], ordered

        # A minimal schema without incumbent paths keeps the old order: ranking is advisory.
        con.execute("CREATE TABLE minimal(unit TEXT)")
        minimal = sqlite3.connect(":memory:")
        try:
            minimal.execute("CREATE TABLE best_candidate(unit TEXT, sha1 TEXT)")
            assert CF._piece_corpus_seed_order(minimal, units) == units
        finally:
            minimal.close()
    finally:
        con.close()
        if saved_btp is None:
            sys.modules.pop("body_try_piece", None)
        else:
            sys.modules["body_try_piece"] = saved_btp

    src = (ROOT / "tools" / "candidate_factory.py").read_text()
    assert "piece_units = _piece_corpus_seed_order(con, seed_units)" in src
    assert "seeded = piece_lever_seed(con, piece_units, wave_name)" in src
    assert '"kind": "piece_corpus_seed_order"' in src


def check_piece_seed_order_demotes_unreachable_bodies():
    """#2262: a 14 % / 51-residual body must not outrank a 92 % body one line can close.

    auto249_161932 ranked the whole seed pool by corpus-line overlap with sequence only as
    a tiebreak, so `m3:fn_7_3CF8` (seq 14.74, 51 residual blocks, no size-equal body) took a
    slot on every pass while the published body never changed.  A single-line donor edit
    moves a handful of instructions: below the close band with a large residual it is
    demoted, not removed, so a pool made only of these still seeds.
    """
    import sqlite3
    import sys
    import types

    import candidate_factory as CF

    fake_btp = types.SimpleNamespace(_suffix=lambda _text: ".c")
    saved_btp = sys.modules.get("body_try_piece")
    sys.modules["body_try_piece"] = fake_btp
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    try:
        con.execute("CREATE TABLE best_candidate(unit TEXT, sha1 TEXT, path TEXT, "
                    "seq_exact REAL, residual_blocks INT, size_equal INT)")
        con.execute("CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)")
        con.execute("CREATE TABLE body_piece(text TEXT, kind TEXT, lang TEXT, ts REAL)")
        con.executemany("INSERT INTO body_piece VALUES (?,?,?,?)", [
            ("int a = 1;", "body", ".c", 1.0),
            ("int b = 2;", "body", ".c", 1.0),
            ("int c = 3;", "body", ".c", 1.0),
        ])
        units = ["main:deep", "main:near", "main:low_blocks"]
        bodies = {
            # The best corpus overlap of the three, and the least closeable body.
            "main:deep": "int a = 1;\nint b = 2;\nint c = 3;",
            "main:near": "int a = 1;\nint b = 2;",
            "main:low_blocks": "int c = 3;",
        }
        stats = {"main:deep": (14.74, 51, 0), "main:near": (92.0, 3, 1),
                 "main:low_blocks": (30.0, 4, 0)}
        for unit in units:
            con.execute("INSERT INTO best_candidate VALUES (?,?,?,?,?,?)",
                        (unit, "aaa", None) + stats[unit])
            con.execute("INSERT INTO w_cand_src VALUES (?,?,?)",
                        (unit, "aaa", bodies[unit]))
        ordered = CF._piece_corpus_seed_order(con, units)
        assert ordered == ["main:near", "main:low_blocks", "main:deep"], ordered

        # Fail-open: when every cell is below the band the seeder still gets all of them.
        only_deep = CF._piece_corpus_seed_order(con, ["main:deep"])
        assert only_deep == ["main:deep"], only_deep
    finally:
        con.close()
        if saved_btp is None:
            sys.modules.pop("body_try_piece", None)
        else:
            sys.modules["body_try_piece"] = saved_btp


def check_analysis_measurement_does_not_reopen_a_sealed_wall():
    """#1933: the -g analysis compile measures the incumbent body, not a new lever."""
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE source_wall_handoff(unit TEXT, wall_class TEXT, wave TEXT, ts REAL,"
        " seq_exact REAL, residual_blocks INT, built_sha1 TEXT, compiler TEXT, flags TEXT,"
        " lever TEXT)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, ts REAL)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
    ):
        con.execute(ddl)
    unit = "main:__seal_test"
    con.execute("INSERT INTO source_wall_handoff VALUES (?,?,?,?,?,?,?,?,?,?)",
                (unit, "bag-source", "w1", now - 100, 88.0, 12, "aaa", "", "", ""))
    con.execute("INSERT INTO body_measure VALUES (?,?,?,?)", (unit, "aaa", 88.0, now))
    # The -g compile LOOKS like new evidence, so the wall is spuriously reopened.
    assert unit not in CF.gated_source_walls(con)
    CF._seal_analysis_evidence(con, unit)
    assert unit in CF.gated_source_walls(con)
    # A genuinely newer lane finding still reopens it.
    con.execute("INSERT INTO finding_unit VALUES ('main','__seal_test',?)", (now + 10,))
    assert unit not in CF.gated_source_walls(con)


def check_nc_wall_candidate_lag_guard_gates_without_handoff():
    """#2201/auto204_225731: latest size-unequal nc-wall candidate row is gated.

    record_source_walls publishes handoffs post-pass, so a first-encounter nc wall
    burned a full pass before the handoff existed.  gated_source_walls() must also
    gate latest candidate rows carrying the nc wall signal (size_equal==0, no
    installable, no asm_block, next_lever contains 'wall no-compiling-body') when
    the information frontier has not reopened them.
    """
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE source_wall_handoff(unit TEXT, wall_class TEXT, wave TEXT, ts REAL,"
        " seq_exact REAL, residual_blocks INT, built_sha1 TEXT, compiler TEXT, flags TEXT,"
        " lever TEXT)",
        "CREATE TABLE candidate(unit TEXT, ts REAL, next_lever TEXT, size_equal INT,"
        " installable INT, asm_block INT, seq_exact REAL, residual_blocks INT, wave TEXT)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, multiset_equal INT, ts REAL)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
    ):
        con.execute(ddl)
    # size-unequal nc wall, no handoff -> gated
    con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?)",
                ("main:__nc_lag", now - 10,
                 "insdel | wall no-compiling-body: base_mat", 0, 0, 0, 60.0, 10, "w1"))
    # size-equal stale nc label -> not gated by nc predicate
    con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?)",
                ("main:__nc_sz1", now - 10,
                 "insdel | wall no-compiling-body: base_mat", 1, 0, 0, 96.0, 2, "w1"))
    # latest row is not nc-wall -> not gated
    con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?)",
                ("main:__nc_recovered", now - 20,
                 "insdel | wall no-compiling-body: base_mat", 0, 0, 0, 60.0, 10, "w0"))
    con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?)",
                ("main:__nc_recovered", now - 5,
                 "addr_form_pre / base_mat", 0, 0, 0, 70.0, 8, "w1"))
    con.commit()

    gated = CF.gated_source_walls(con)
    assert "main:__nc_lag" in gated, gated
    assert "main:__nc_sz1" not in gated, gated
    assert "main:__nc_recovered" not in gated, gated

    # newer evidence reopens the nc-lag wall
    con.execute("INSERT INTO finding_unit VALUES ('main','__nc_lag',?)", (now,))
    assert "main:__nc_lag" not in CF.gated_source_walls(con)


def check_wall_atlas_nc_gates_before_first_candidate():
    """#2210/auto207_082249: wall-atlas nc size-mismatch is terminal pre-sweep.

    auto207 spent 532 lever trials / 4,700 CPU-s for 0 gains; six of the nine
    selected nc-wall units had no prior candidate row, so the one-pass-lag
    guard could not see them.  A wall-atlas `no-compiling-body` row with
    size_match=0 is already evidence that no candidate reproduces retail's
    length, so select_units must defer it before the first burn.  A newer
    size_equal=1 body is a genuine re-open.
    """
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE source_wall_handoff(unit TEXT, wall_class TEXT, wave TEXT, ts REAL,"
        " seq_exact REAL, residual_blocks INT, built_sha1 TEXT, compiler TEXT, flags TEXT,"
        " lever TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, wall TEXT, size_match INT, ts REAL)",
        "CREATE TABLE candidate(unit TEXT, ts REAL, size_equal INT, installable INT,"
        " asm_block INT, next_lever TEXT, seq_exact REAL, residual_blocks INT, wave TEXT)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, ts REAL)",
    ):
        con.execute(ddl)
    for name in ("__atlas_first", "__atlas_size0", "__atlas_size1"):
        con.execute("INSERT INTO wall_atlas_unit VALUES ('main', ?, 'no-compiling-body', 0, ?)",
                    (name, now - 100))
    con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?)",
                ("main:__atlas_size0", now - 10, 0, 0, 0,
                 "insdel | wall no-compiling-body", 60.0, 10, "w1"))
    con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?)",
                ("main:__atlas_size1", now - 10, 1, 0, 0,
                 "insdel | wall no-compiling-body", 96.0, 2, "w1"))
    # Newer non-size evidence must not reopen the atlas-only wall.
    con.execute("INSERT INTO body_measure VALUES (?,?,?,?)",
                ("main:__atlas_first", "aaa", 70.0, now - 1))
    con.commit()

    gated = CF.gated_source_walls(con)
    assert "main:__atlas_first" in gated, gated
    assert "main:__atlas_size0" in gated, gated
    assert "main:__atlas_size1" not in gated, gated


def check_built_body_reopens_a_no_compiling_body_wall():
    """#2253: `no-compiling-body` is a size verdict, not a compile verdict.

    wall_atlas labels every diffuse or >12 B size residual `no-compiling-body`; on the
    measured DB the gate then deferred 443 open nc handoffs, 617 atlas nc rows and 631
    latest candidate nc rows, and every one of those units owned a built body.  The gated
    pass selected 2 units; the forced sweep improved 831 of 744.  A built body must
    therefore re-open the nc class, while a handoff whose body never built stays terminal
    and a bag-source handoff keeps its measured protection.
    """
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE source_wall_handoff(unit TEXT, wall_class TEXT, wave TEXT, ts REAL,"
        " seq_exact REAL, residual_blocks INT, built_sha1 TEXT, compiler TEXT, flags TEXT,"
        " lever TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, wall TEXT, size_match INT, ts REAL)",
        "CREATE TABLE candidate(unit TEXT, ts REAL, size_equal INT, installable INT,"
        " asm_block INT, next_lever TEXT, seq_exact REAL, residual_blocks INT, wave TEXT,"
        " built INT DEFAULT 0)",
        "CREATE TABLE best_candidate(unit TEXT, built INT, seq_exact REAL, ts REAL,"
        " size_equal INT)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, ts REAL)",
    ):
        con.execute(ddl)

    # nc handoff: a built best body re-opens it; no built body keeps it terminal.
    for unit, wall_class, seq in (("main:__nc_built", "no-compiling-body", 70.0),
                                  ("main:__nc_unbuilt", "no-compiling-body", 0.0),
                                  ("main:__bag_built", "bag-source", 90.0)):
        con.execute("INSERT INTO source_wall_handoff VALUES (?,?,?,?,?,?,?,?,?,?)",
                    (unit, wall_class, "w1", now - 100, seq, 9, "", "", "", ""))
    con.execute("INSERT INTO best_candidate VALUES (?,?,?,?,?)",
                ("main:__nc_built", 1, 70.0, now - 50, 0))
    con.execute("INSERT INTO best_candidate VALUES (?,?,?,?,?)",
                ("main:__nc_unbuilt", 0, 0.0, now - 50, 0))
    con.execute("INSERT INTO best_candidate VALUES (?,?,?,?,?)",
                ("main:__bag_built", 1, 90.0, now - 50, 1))

    # atlas nc: latest candidate built -> re-opened; unbuilt -> gated; an atlas-only
    # wall with a built best body is re-opened too.
    for name in ("__atlas_built", "__atlas_unbuilt", "__atlas_best_only"):
        con.execute("INSERT INTO wall_atlas_unit VALUES ('main', ?, 'no-compiling-body', 0, ?)",
                    (name, now - 100))
    for unit, built in (("main:__atlas_built", 1), ("main:__atlas_unbuilt", 0)):
        con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?)",
                    (unit, now - 10, 0, 0, 0, "insdel | wall no-compiling-body",
                     70.0, 9, "w1", built))
    con.execute("INSERT INTO best_candidate VALUES (?,?,?,?,?)",
                ("main:__atlas_best_only", 1, 70.0, now - 50, 0))

    # the one-pass-lag guard sees the latest candidate row itself: built -> re-opened.
    for unit, built in (("main:__lag_built", 1), ("main:__lag_unbuilt", 0)):
        con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?)",
                    (unit, now - 10, 0, 0, 0, "insdel | wall no-compiling-body",
                     70.0, 9, "w1", built))
        con.execute("INSERT INTO best_candidate VALUES (?,?,?,?,?)",
                    (unit, built, 70.0 if built else 0.0, now - 50, 0))
    con.commit()

    gated = CF.gated_source_walls(con)
    assert "main:__nc_built" not in gated, gated
    assert "main:__nc_unbuilt" in gated, gated
    assert "main:__bag_built" in gated, gated
    assert "main:__atlas_built" not in gated, gated
    assert "main:__atlas_unbuilt" in gated, gated
    assert "main:__atlas_best_only" not in gated, gated
    assert "main:__lag_built" not in gated, gated
    assert "main:__lag_unbuilt" in gated, gated
    con.close()


def check_stale_nc_wall_label_is_dropped_on_size_equal_body():
    """#2210: size_equal=1 + multiset_equal=1 disproves a nc-wall prior."""
    import cand_search as CS

    prior = {"wall": "no-compiling-body", "fixers": ["base_mat", "base_split"]}
    sized = {"size_equal": 1, "multiset_equal": 1, "seq_exact": 96.75}
    assert CS._prior_wall_note(prior, sized) == ""
    unequal = {"size_equal": 0, "multiset_equal": 0, "seq_exact": 70.0}
    assert "wall no-compiling-body" in CS._prior_wall_note(prior, unequal)


def check_stagnant_close_cells_are_gated():
    """#2218: three identical size/bag-equal tuples near 100% are a source wall."""
    import candidate_factory as CF

    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE source_wall_handoff(unit TEXT, wall_class TEXT, wave TEXT, ts REAL,"
        " seq_exact REAL, residual_blocks INT, built_sha1 TEXT, compiler TEXT, flags TEXT,"
        " lever TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, wall TEXT, size_match INT, ts REAL)",
        "CREATE TABLE candidate(unit TEXT, wave TEXT, ts REAL, seq_exact REAL,"
        " size_equal INT, multiset_equal INT, sha1 TEXT, installable INT,"
        " next_lever TEXT, residual_blocks INT, asm_block INT)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, ts REAL)",
    ):
        con.execute(ddl)
    for i, wave in enumerate(("w1", "w2", "w3")):
        con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                    ("main:__stagnant", wave, 100 + i, 96.26, 1, 1, "abc123", 0,
                     "insdel_word / base_mat", 10, 0))
    # moved tuple: a new body is a genuine re-open
    for i, wave in enumerate(("w1", "w2", "w3")):
        sha = "moved" if i == 2 else "def456"
        con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                    ("main:__moved", wave, 100 + i, 96.26, 1, 1, sha, 0,
                     "insdel_word / base_mat", 10, 0))
    # size-unequal repeated tuple is not this predicate
    for i, wave in enumerate(("w1", "w2", "w3")):
        con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                    ("main:__unequal", wave, 100 + i, 96.26, 0, 0, "aaa111", 0,
                     "insdel_word / base_mat", 10, 0))
    con.commit()

    # #2242: the stagnation gate now reads the tool clock, and this fixture's timestamps
    # are 1970-era.  Pin "no fixer known" so the fixture keeps testing the repetition
    # predicate instead of the clock (the clock has its own reproducer).
    saved = CF._fixer_mtimes
    CF._fixer_mtimes = lambda: {}
    try:
        assert CF.stagnant_close_units(con) == {"main:__stagnant"}
        gated = CF.gated_source_walls(con)
    finally:
        CF._fixer_mtimes = saved
    assert "main:__stagnant" in gated, gated
    assert "main:__moved" not in gated, gated
    # The generic no-new-information gate also defers this size-unequal cell:
    # three identical tuples across three waves cannot teach the factory more.
    assert "main:__unequal" in gated, gated


def check_bag_source_lag_units_gate_before_handoff():
    """#2222/auto210_103614: newest wrong-bag evidence gates before the handoff."""
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE source_wall_handoff(unit TEXT, wall_class TEXT, wave TEXT, ts REAL,"
        " seq_exact REAL, residual_blocks INT, built_sha1 TEXT, compiler TEXT, flags TEXT,"
        " lever TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, wall TEXT, size_match INT, ts REAL)",
        "CREATE TABLE candidate(unit TEXT, wave TEXT, ts REAL, seq_exact REAL, folded_exact REAL,"
        " size_equal INT, multiset_equal INT, sha1 TEXT, installable INT, asm_block INT,"
        " residual_blocks INT, next_lever TEXT)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL, topic TEXT, author TEXT, source TEXT)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, folded_exact REAL,"
        " ts REAL, compiler TEXT, flags TEXT, post TEXT, multiset_equal INT)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
    ):
        con.execute(ddl)

    # near-close wrong bag: seq proxy proves the wall immediately
    for i, wave in enumerate(("w1", "w2", "w3")):
        con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?,?)",
                    ("main:__bag_near", wave, 100 + i, 91.05, 91.05, 1, 0, "aaa111",
                     0, 0, 36, "BAG SOURCE REWRITE"))
    # low-seq but 20 rows with no equal bag: history proof
    for i in range(20):
        con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?,?)",
                    ("main:__bag_history", f"h{i}", 200 + i, 60.0, 60.0, 1, 0, "bbb222",
                     0, 0, 5, "insdel_word"))
    # newest row reached an equal bag: a genuine re-open
    for i, me in enumerate((0, 0, 1)):
        con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?,?)",
                    ("main:__bag_reopen", f"r{i}", 300 + i, 91.0, 91.0, 1, me, "ccc333",
                     0, 0, 9, "BAG SOURCE REWRITE"))
    # too few attempts below the seq proxy: still worth a sweep
    for i in range(3):
        con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?,?)",
                    ("main:__bag_fresh", f"f{i}", 400 + i, 60.0, 60.0, 1, 0, "ddd444",
                     0, 0, 5, "insdel_word"))
    # a genuinely better measured body with an equal bag re-opens the lag wall
    for i in range(2):
        con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?,?)",
                    ("main:__bag_measured", f"m{i}", 500 + i, 91.0, 91.0, 1, 0, "eee555",
                     0, 0, 12, "BAG SOURCE REWRITE"))
    con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?,?)",
                ("main:__bag_measured", "fff666", 100.0, 100.0, 900.0,
                 "GC/1.2.5n", "-O4,p", "", 1))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?)",
                ("main:__bag_measured", "fff666", "int f(void) { return 1; }"))
    con.commit()

    lag = CF.bag_source_lag_units(con)
    assert "main:__bag_near" in lag, lag
    assert "main:__bag_history" in lag, lag
    assert "main:__bag_reopen" not in lag, lag
    assert "main:__bag_fresh" not in lag, lag
    assert "main:__bag_measured" in lag, lag

    # #2242: pin the tool clock - the fixture stamps 1970-era rows.
    saved = CF._fixer_mtimes
    CF._fixer_mtimes = lambda: {}
    try:
        gated = CF.gated_source_walls(con)
    finally:
        CF._fixer_mtimes = saved
    assert "main:__bag_near" in gated, gated
    assert "main:__bag_history" in gated, gated
    assert "main:__bag_reopen" not in gated, gated
    # __bag_fresh is below both bag-wall thresholds, but its three identical
    # rows are still deferred by the generic no-new-information gate.
    assert "main:__bag_fresh" in gated, gated
    assert "main:__bag_measured" not in gated, gated


def check_wrong_bag_measurement_does_not_reopen_a_bag_wall():
    """#2224/auto213_113829: a higher seq on another wrong bag is not a lever."""
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE source_wall_handoff(unit TEXT, wall_class TEXT, wave TEXT, ts REAL,"
        " seq_exact REAL, residual_blocks INT, built_sha1 TEXT, compiler TEXT, flags TEXT,"
        " lever TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, wall TEXT, size_match INT,"
        " ts REAL, measured INT)",
        "CREATE TABLE candidate(unit TEXT, wave TEXT, ts REAL, seq_exact REAL, folded_exact REAL,"
        " size_equal INT, multiset_equal INT, sha1 TEXT, installable INT, asm_block INT,"
        " residual_blocks INT, next_lever TEXT)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL, topic TEXT, author TEXT,"
        " source TEXT)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, folded_exact REAL,"
        " ts REAL, compiler TEXT, flags TEXT, post TEXT, multiset_equal INT)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
    ):
        con.execute(ddl)

    units = ("main:__bag_wrong", "main:__bag_equal", "main:__bag_finding",
             "main:__bag_atlas")
    for unit in units:
        con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?,?)",
                    (unit, "w0", now - 10, 94.28, 94.63, 1, 0, "aaa111",
                     0, 0, 34, "BAG SOURCE REWRITE"))
        sha = unit.split(":")[1]
        bag = 1 if unit == "main:__bag_equal" else 0
        con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?,?)",
                    (unit, sha, 99.0, 99.0, now, "GC/1.2.5n", "-O4,p", "", bag))
        con.execute("INSERT INTO w_cand_src VALUES (?,?,?)",
                    (unit, sha, "int f(void) { return 1; }"))
    con.execute("INSERT INTO finding_unit VALUES (?,?,?,?,?,?)",
                ("main", "__bag_finding", now + 1, "external/source-edit",
                 "lane-agent", "lane-agent"))
    con.execute("INSERT INTO wall_atlas_unit VALUES (?,?,?,?,?,?)",
                ("main", "__bag_atlas", "bag-source", 1, now + 1, 1))
    con.commit()

    last = {u: now - 10 for u in units}
    spendable = CF.spendable_information_frontier_units(con, last, set())
    assert "main:__bag_wrong" not in spendable, spendable
    assert "main:__bag_equal" in spendable, spendable
    assert "main:__bag_finding" in spendable, spendable
    assert "main:__bag_atlas" in spendable, spendable

    gated = CF.gated_source_walls(con)
    assert "main:__bag_wrong" in gated, gated
    assert "main:__bag_equal" not in gated, gated
    assert "main:__bag_finding" not in gated, gated
    assert "main:__bag_atlas" not in gated, gated


def check_section_source_lag_units_gate_before_handoff():
    """#2223/auto212_111851: the packaged section wall gates before its handoff."""
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE source_wall_handoff(unit TEXT, wall_class TEXT, wave TEXT, ts REAL,"
        " seq_exact REAL, residual_blocks INT, built_sha1 TEXT, compiler TEXT, flags TEXT,"
        " lever TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, wall TEXT, size_match INT, ts REAL)",
        "CREATE TABLE candidate(unit TEXT, wave TEXT, ts REAL, seq_exact REAL, folded_exact REAL,"
        " size_equal INT, multiset_equal INT, sha1 TEXT, installable INT, asm_block INT,"
        " residual_blocks INT, next_lever TEXT)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL, topic TEXT, author TEXT, source TEXT)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, folded_exact REAL,"
        " ts REAL, compiler TEXT, flags TEXT, post TEXT, multiset_equal INT)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
    ):
        con.execute(ddl)
    wall = ("SOURCE-LEVEL SECTION WALL (no mechanical lever applies): "
            ".init: candidate 168 B, retail 192 B  [SOURCE: needs a source change "
            "whatever .text does] fixer chains cannot change a section size.")

    def add(unit, wave, ts, lever, sha, installed=0):
        con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?,?)",
                    (unit, wave, ts, 100.0, 100.0, 1, 1, sha, installed, 0, 0, lever))

    for i, wave in enumerate(("w1", "w2", "w3")):
        add("main:__section_lag", wave, now - 30 + 10 * i, wall, f"aaa{i}")
    add("main:__section_recovered", "w0", now - 30, wall, "bbb0")
    add("main:__section_recovered", "w1", now - 5,
        "packaging: run unit_sections; try data_split / local_sym_alias", "bbb1")
    add("main:__section_downstream", "w0", now - 10,
        wall + " DOWNSTREAM: resolves once .text is byte-exact", "ccc0")
    add("main:__section_installed", "w0", now - 10, wall, "ddd0", installed=1)
    add("main:__section_measured", "w0", now - 30, wall, "eee0")
    add("main:__section_measured", "w1", now - 10, wall, "eee1")
    con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?,?)",
                ("main:__section_measured", "fff666", 101.0, 101.0, now,
                 "GC/2.6", "-O4,p", "", 1))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?)",
                ("main:__section_measured", "fff666", "int f(void) { return 1; }"))
    for unit, topic, author in (
        ("__section_operator_finding", "factory-lag/section-source-wall",
         "mcp:factory-operator"),
        ("__section_lane_finding", "external/source-edit", "lane-agent"),
    ):
        add(f"main:{unit}", "w0", now - 10, wall, f"sha_{unit}")
        con.execute("INSERT INTO finding_unit VALUES (?,?,?,?,?,?)",
                    ("main", unit, now + 1, topic, author, "mcp:finding_add"))
    con.commit()

    lag = CF.section_source_lag_units(con)
    assert "main:__section_lag" in lag, lag
    assert "main:__section_recovered" not in lag, lag
    assert "main:__section_downstream" not in lag, lag
    assert "main:__section_installed" not in lag, lag
    assert "main:__section_measured" in lag, lag

    gated = CF.gated_source_walls(con)
    assert "main:__section_lag" in gated, gated
    assert "main:__section_recovered" not in gated, gated
    assert "main:__section_downstream" not in gated, gated
    assert "main:__section_installed" not in gated, gated
    assert "main:__section_measured" not in gated, gated
    assert "main:__section_operator_finding" in gated, gated
    assert "main:__section_lane_finding" not in gated, gated


def check_close_fallback_excludes_section_walls():
    """#2223: a proven .init section wall must not be reopened by the dry fallback."""
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE source_wall_handoff(unit TEXT, wall_class TEXT, wave TEXT, ts REAL,"
        " seq_exact REAL, residual_blocks INT, built_sha1 TEXT, compiler TEXT, flags TEXT,"
        " lever TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, wall TEXT, size_match INT, ts REAL)",
        "CREATE TABLE candidate(unit TEXT, wave TEXT, ts REAL, seq_exact REAL, folded_exact REAL,"
        " size_equal INT, multiset_equal INT, sha1 TEXT, installable INT, asm_block INT,"
        " residual_blocks INT, next_lever TEXT)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL, topic TEXT, author TEXT, source TEXT)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, folded_exact REAL, ts REAL)",
    ):
        con.execute(ddl)
    unit = "main:__section_wall"
    lever = ("SOURCE-LEVEL SECTION WALL (no mechanical lever applies): "
             ".init: candidate 168 B, retail 192 B")
    con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?,?)",
                (unit, "w1", now - 10, 100.0, 100.0, 1, 1, "aaa111", 0, 0, 0, lever))
    con.execute("INSERT INTO source_wall_handoff VALUES (?,?,?,?,?,?,?,?,?,?)",
                (unit, "source-section", "w1", now - 10, 100.0, 0, "aaa111", "", "", lever))
    con.commit()
    wall_blocked = CF.gated_source_walls(con)
    assert unit in wall_blocked, wall_blocked
    section_walls = CF.terminal_section_source_walls(con, wall_blocked)
    assert unit in section_walls, section_walls

    rows = [{"module": "main", "name": name, "text_size": 100}
            for name in ("__section_wall", "__unwalled")]
    saved = CF._live_close_cell_stats
    try:
        CF._live_close_cell_stats = lambda _con, _rows: {
            "main:__section_wall": (2, 100.0),
            "main:__unwalled": (2, 100.0),
        }
        got = CF.close_reverify_fallback_units(
            con, rows, handed_off=set(), live=set(), blocked=set(),
            wall_blocked={"main:__section_wall", "main:__unwalled"},
            bag_walls=set(), section_walls=section_walls)
        # Without the wall-class guard the dry pass used to re-spend the walled cell.
        old = CF.close_reverify_fallback_units(
            con, rows, handed_off=set(), live=set(), blocked=set(),
            wall_blocked={"main:__section_wall", "main:__unwalled"}, bag_walls=set())
    finally:
        CF._live_close_cell_stats = saved
    assert got == {"main:__unwalled"}, got
    assert old == {"main:__section_wall", "main:__unwalled"}, old


def check_stagnant_tuple_units_defer_any_repeated_no_gain_cell():
    """#2222: identical tuple across three waves is no new information, even below 90%."""
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE source_wall_handoff(unit TEXT, wall_class TEXT, wave TEXT, ts REAL,"
        " seq_exact REAL, residual_blocks INT, built_sha1 TEXT, compiler TEXT, flags TEXT,"
        " lever TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, wall TEXT, size_match INT, ts REAL)",
        "CREATE TABLE candidate(unit TEXT, wave TEXT, ts REAL, seq_exact REAL, folded_exact REAL,"
        " size_equal INT, multiset_equal INT, sha1 TEXT, installable INT, asm_block INT,"
        " residual_blocks INT, next_lever TEXT)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL, topic TEXT, author TEXT, source TEXT)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, folded_exact REAL,"
        " ts REAL, compiler TEXT, flags TEXT, post TEXT, multiset_equal INT)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
    ):
        con.execute(ddl)

    def put(unit, wave, ts, seq, sha="aaa111", installed=0):
        con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?,?)",
                    (unit, wave, ts, seq, seq, 0, 0, sha, installed, 0, 20, "insdel_word"))

    for i, wave in enumerate(("w1", "w2", "w3")):
        put("main:__tuple_stuck", wave, 100 + i, 38.86)
        sha = "moved" if i == 2 else "bbb222"
        put("main:__tuple_moved", wave, 200 + i, 38.86, sha)
        put("main:__tuple_install", wave, 300 + i, 38.86, installed=(i == 2))
        put("main:__tuple_onewave", "w1", 400 + i, 38.86)
        put("main:__tuple_reopen", wave, 500 + i, 60.0, "ccc333")
    con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?,?)",
                ("main:__tuple_reopen", "ddd444", 100.0, 100.0, now + 10,
                 "GC/1.2.5n", "-O4,p", "", 1))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?)",
                ("main:__tuple_reopen", "ddd444", "int f(void) { return 1; }"))
    con.commit()

    # #2242: pin the tool clock - this fixture stamps 1970-era candidate rows, and the
    # stagnation gate now reopens anything measured before the newest fixer.
    saved = CF._fixer_mtimes
    CF._fixer_mtimes = lambda: {}
    try:
        repeated = CF.stagnant_tuple_units(con)
        gated = CF.gated_source_walls(con)
    finally:
        CF._fixer_mtimes = saved
    assert "main:__tuple_stuck" in repeated, repeated
    assert "main:__tuple_moved" not in repeated, repeated
    assert "main:__tuple_install" not in repeated, repeated
    assert "main:__tuple_onewave" not in repeated, repeated
    assert "main:__tuple_reopen" in repeated, repeated

    assert "main:__tuple_stuck" in gated, gated
    assert "main:__tuple_moved" not in gated, gated
    assert "main:__tuple_onewave" not in gated, gated
    assert "main:__tuple_reopen" not in gated, gated


def check_chronic_repeat_units_defer_a_spent_unchained_lever():
    """DEFECT #1921: an unchained lever spent three times at one tuple is not work.

    auto166..auto169 each chained three source-backed bodies of main:fn_801BA460 and
    reproduced 73.58 / size_equal=1 / sha1 42d9784f for 40-78 CPU-s with zero material
    gains.  auto169_231122 had exactly one gate-filtered unchained body left - that unit -
    and paid 43.1 CPU-s for it before stopping dry.  cand_search's wall predicates never
    tagged it, so gated_source_walls() could not defer it.
    """
    import contextlib
    import io
    import json
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
        "CREATE TABLE candidate_wave(wave TEXT, units INT, installable INT, started REAL,"
        " finished REAL, cpu_s REAL)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, size_equal INT,"
        " ts REAL, size_cand INT, size_retail INT, post TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
        "CREATE TABLE installable_handoff(unit TEXT)",
        "CREATE TABLE candidate_try(wave TEXT, unit TEXT, stage TEXT, strategy TEXT,"
        " improved INT DEFAULT 0, cost_s REAL DEFAULT 0)",
    ):
        con.execute(ddl)
    unit = "main:__chronic_repeat_test"
    con.execute("INSERT INTO unit VALUES ('main','__chronic_repeat_test','asm',100,1)")
    # Three completed waves with the identical dominant tuple.  ts stays inside the
    # 6 h freshness window so all of them are 'done' and the cycle branch runs.
    for i, wave in enumerate(("cw1", "cw2", "cw3")):
        ts = now - 7200 + i * 60
        con.execute("INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,"
                    "installable,sha1) VALUES (?,?,?,0,73.58,1,0,'42d9784f')",
                    (wave, unit, ts))
        con.execute("INSERT INTO candidate_wave VALUES (?,1,0,?,?,0)", (wave, ts, ts))
        # The lever was actually spent each wave: one corpus chain on 'chainbod'.
        con.execute("INSERT INTO candidate_try VALUES (?,?,'post',"
                    "'corpus-chain:chainbod',0,13.0)", (wave, unit))
    # 'chainbod' is already chained (excluded by _units_with_unchained_bodies), but a
    # DIFFERENT body 'freshbod' is measured, source-backed and never chained: that is
    # the equivalent body selection would otherwise rank as a new experiment.
    for sha in ("42d9784f", "chainbod", "freshbod"):
        con.execute("INSERT INTO body_measure VALUES (?,?,73.58,1,?,100,100,'')",
                    (unit, sha, now - 3600))
        con.execute("INSERT INTO w_cand_src VALUES (?,?,'int x;\n')", (unit, sha))
    saved_mtimes = CF._fixer_mtimes
    args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                              wave="chronic_wave", force=False, include_claimed=True,
                              limit=50, no_reopen=True)
    try:
        CF._fixer_mtimes = lambda: {"fake": 0.0}  # older than every attempt
        assert CF.chronic_repeat_units(con) == {unit}, CF.chronic_repeat_units(con)
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rows = CF.select_units(con, args)
        assert rows == [], [r["name"] for r in rows]
        notices = [json.loads(line) for line in buf.getvalue().splitlines()
                   if line.startswith("{\"kind\"")]
        exhaustion = [n for n in notices if n.get("kind") == "selection_exhaustion"]
        deferrals = [n for n in notices if n.get("kind") == "chronic_repeat_deferred"]
        assert len(exhaustion) == 1, notices
        assert exhaustion[0]["chronic_repeat_deferred"] == [unit], exhaustion[0]
        assert exhaustion[0]["selected"] == 0, exhaustion[0]
        assert deferrals == [{"kind": "chronic_repeat_deferred", "units": [unit],
                              "wave": "chronic_wave"}], notices

        # Production shape (auto167 pass 1): gains and a 29-unit selection while the
        # same chronic unit is deferred.  Four informed cells push the selected tail
        # past EFFECTIVE_EXHAUSTION_MAX_UNITS, so NO exhaustion notice is printed;
        # the standalone row is the only way the supervisor learns the deferral.
        for i, name in enumerate(("__inform_a", "__inform_b", "__inform_c", "__inform_d")):
            u = f"main:{name}"
            con.execute("INSERT INTO unit VALUES ('main',?, 'asm',100,1)", (name,))
            for j, wave in enumerate(("cw1", "cw2", "cw3")):
                ts = now - 7200 + j * 60
                con.execute("INSERT INTO candidate(wave,unit,ts,stale,seq_exact,"
                            "size_equal,installable,sha1) VALUES (?,?,?,0,?,0,0,?)",
                            (wave, u, ts, 40.0 + i + j, f"inform{i}{j}"))
                con.execute("INSERT INTO candidate_wave VALUES (?,1,0,?,?,0)", (wave, ts, ts))
            con.execute("INSERT INTO finding_unit VALUES ('main',?,?)", (name, now - 60))
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rows = CF.select_units(con, args)
        assert len(rows) >= 4, [r["name"] for r in rows]
        notices = [json.loads(line) for line in buf.getvalue().splitlines()
                   if line.startswith("{\"kind\"")]
        assert not [n for n in notices if n.get("kind") == "selection_exhaustion"], notices
        assert [n for n in notices if n.get("kind") == "chronic_repeat_deferred"] == [
            {"kind": "chronic_repeat_deferred", "units": [unit],
             "wave": "chronic_wave"}], notices

        # A new fixer is new information: the same history must re-open the lever.
        CF._fixer_mtimes = lambda: {"fake": now + 9999.0}
        assert CF.chronic_repeat_units(con) == set()
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rows = CF.select_units(con, args)
        assert "__chronic_repeat_test" in [r["name"] for r in rows], \
            [r["name"] for r in rows]
        assert not [json.loads(x) for x in buf.getvalue().splitlines()
                    if x.startswith("{\"kind\"")
                    and json.loads(x).get("kind") == "chronic_repeat_deferred"], \
            buf.getvalue()
    finally:
        CF._fixer_mtimes = saved_mtimes


def check_close_frontier_drop_gates_are_reported():
    """The exhaustion notice must name which closed cell dropped a reopened frontier."""
    import candidate_factory as CF

    payload = CF.selection_exhaustion_payload(
        reason="new-info cycle exhausted",
        close_frontier={"main:a", "main:b"},
        close_dropped={"live_claim": ["main:a"],
                       "installable_handoff": ["main:b"]},
        wall_blocked={"main:c"},
        handed_off={"main:b", "main:c"},
        live={"main:a"},
        done={"main:a", "main:b"},
        informed=set(), unchained=set(), cycle_gated=True)
    assert payload["kind"] == "selection_exhaustion"
    assert payload["close_frontier_reopened"] == 2
    assert payload["close_frontier_dropped"] == {
        "installable_handoff": ["main:b"], "live_claim": ["main:a"]}
    assert payload["source_walls_deferred"] == 1
    assert payload["installable_excluded"] == 2
    assert payload["live_claims"] == 1


def check_prior_best_body_rejects_a_rewritten_scratch_path():
    """A stale candidate path must not become the next wave's prior-best body.

    auto157_081145 adopted the size-equal main:auto_03_80067984_text cell whose recorded
    sha1 was a3192537a5b8 while the mutable scratch file had been rewritten to
    04437ac54c29; it failed to compile and the wave fell to a lower-objective seq body.
    """
    import hashlib
    import tempfile

    import cand_search as CS

    stale_text = '#include "types.h"\nint stale_body;\n'
    good_text = '#include "types.h"\nint good_body;\n'
    with tempfile.TemporaryDirectory() as td:
        stale = Path(td) / "stale.c"
        good = Path(td) / "good.c"
        stale.write_text(stale_text)
        good.write_text(good_text)
        con = sqlite3.connect(":memory:")
        con.row_factory = sqlite3.Row
        con.execute(
            "CREATE TABLE candidate(unit TEXT, path TEXT, sha1 TEXT, compiler TEXT,"
            " flags TEXT, post TEXT, built INT, size_equal INT, multiset_equal INT,"
            " seq_exact REAL, folded_exact REAL, residual_blocks INT)")
        con.executemany(
            "INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?,?)", [
                ("main:x", str(stale), "0" * 40, "GC/2.6", '["-O4,p"]', "", 1, 1, 0,
                 25.0, 61.0, 21),
                ("main:x", str(good), hashlib.sha1(good_text.encode()).hexdigest(),
                 "GC/2.6", '["-O4,p"]', "", 1, 0, 0, 61.0, 61.0, 19),
            ])
        saved = CS.advisory_connect
        CS.advisory_connect = lambda *a, **k: con
        try:
            body = CS._prior_best_body("main:x", "objective")
        finally:
            CS.advisory_connect = saved
            con.close()
    assert body is not None
    assert body["sha1"] == hashlib.sha1(good_text.encode()).hexdigest(), body
    assert "good_body" in body["text"], body


def check_cooled_topup_prefers_unchained_and_rotates_by_wave():
    """Cooled top-up must not re-add the same highest-P units every wave (auto143, defect 1600).

    auto143's four dry waves shared 33 of 50 selected units, and 0 of the 50 owned an unchained
    stored body even though 2,064 open units did: `_append_topup(True)` walked `rows` in static
    P(install) order.  The fix prefers untried unchained-body experiments, then rotates the rest
    by wave seed so successive passes spend different cooled units instead of re-deriving the
    same tuples.  This pins both halves with a deterministic stand-in for the wave key.
    """
    import time

    import candidate_factory as CF

    def _seeded_key(wave, unit):
        acc = 0
        for ch in wave + unit:
            acc = (acc * 131 + ord(ch)) & 0x7fffffff
        return acc.to_bytes(4, "big")

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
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

    # One fresh unit (no candidate row) keeps `out` non-empty but below limit, so the top-up
    # branch runs instead of the cycle branch (which has its own unchained/rotation logic).
    con.execute("INSERT INTO unit VALUES ('main','__fresh_topup_test','asm',100,1)")
    unchained, plain = [], []
    for i in range(12):
        for prefix, bucket in (("unch", unchained), ("plain", plain)):
            name = f"__{prefix}_{i}_topup_test"
            full = f"main:{name}"
            bucket.append(full)
            con.execute("INSERT INTO unit VALUES ('main',?,'asm',100,1)", (name,))
            # A recent candidate row puts the unit in `done`, excluding it from the fresh pass
            # and the non-cooled top-up; only the cooled top-up may re-add it.
            con.execute(
                "INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,installable) "
                "VALUES ('w0',?,?,0,90.0,1,0)", (full, now - 60))

    # Force the saturated ranking path so the top-up sees a non-empty `unchained` set from the
    # patched function; the wave key is replaced with a deterministic stand-in.
    saved_sat = CF._ladder_saturated_units
    saved_uch = CF._units_with_unchained_bodies
    saved_key = CF._wave_shuffle_key
    CF._ladder_saturated_units = lambda con: {"main:__fresh_topup_test"}
    CF._units_with_unchained_bodies = lambda con: set(unchained)
    CF._wave_shuffle_key = _seeded_key
    try:
        def selected(wave):
            args = argparse.Namespace(
                status="all", class_=None, module=None, order="size-asc",
                wave=wave, force=False, include_claimed=True, limit=5,
                no_reopen=True, log_reopen=False)
            return [f"{r['module']}:{r['name']}" for r in CF.select_units(con, args)]

        a = selected("topup_wave_A")
        b = selected("topup_wave_B")
    finally:
        CF._ladder_saturated_units = saved_sat
        CF._units_with_unchained_bodies = saved_uch
        CF._wave_shuffle_key = saved_key

    # The fresh unit leads.  Every top-up slot must be an untried unchained-body unit, never a
    # plain cooled unit (the defect re-added the highest-P plain units in static order).
    assert a[0] == "main:__fresh_topup_test", a
    assert set(a[1:]) <= set(unchained), a
    assert set(b[1:]) <= set(unchained), b
    # Ordering is exactly the seeded rotation among unchained units, and the wave seed changes
    # which cooled units are spent.
    want_a = sorted(unchained, key=lambda u: _seeded_key("topup_wave_A", u))[:4]
    want_b = sorted(unchained, key=lambda u: _seeded_key("topup_wave_B", u))[:4]
    assert a[1:] == want_a, (a[1:], want_a)
    assert b[1:] == want_b, (b[1:], want_b)
    assert a[1:] != b[1:], (a, b)


def check_shuffled_topup_prefers_spendable_levers():
    """DEFECT #2131: wave-shuffling must not outrank live levers with age-only work.

    auto188 pass 1 selected 50, spent 6,748.63 CPU-s on 2,649 compiles and 544 lever spends,
    and gained nothing: 47 age-only units were withheld, only 2 spendable units survived, and
    the top-up filled the remaining slots by raw wave key from saturated cooled units.  Under
    --order shuffled the remaining slots must go to units with a spendable body/ledger lever,
    with the wave seed deciding order only inside that tier.
    """
    import time

    import candidate_factory as CF

    def _seeded_key(wave, unit):
        acc = 0
        for ch in wave + unit:
            acc = (acc * 131 + ord(ch)) & 0x7fffffff
        return acc.to_bytes(4, "big")

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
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

    # One age-only unit keeps `out` non-empty but below limit; the age guard withholds it.
    age_only = "main:__age_only_shuffle_topup_test"
    con.execute("INSERT INTO unit VALUES ('main','__age_only_shuffle_topup_test','asm',100,1)")
    con.execute(
        "INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,installable) "
        "VALUES ('w0',?,?,0,90.0,1,0)", (age_only, now - 7 * 3600))

    spend, plain = [], []
    for i in range(10):
        for prefix, bucket in (("spend", spend), ("plain", plain)):
            name = f"__{prefix}_{i}_shuffle_topup_test"
            full = f"main:{name}"
            bucket.append(full)
            con.execute("INSERT INTO unit VALUES ('main',?,'asm',100,1)", (name,))
            con.execute(
                "INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,installable) "
                "VALUES ('w0',?,?,0,90.0,1,0)", (full, now - 60))

    saved_sat = CF._ladder_saturated_units
    saved_uch = CF._units_with_unchained_bodies
    saved_key = CF._wave_shuffle_key
    saved_spendable = CF.spendable_information_frontier_units
    CF._ladder_saturated_units = lambda con: set(spend) | set(plain) | {age_only}
    CF._units_with_unchained_bodies = lambda con: set()
    CF._wave_shuffle_key = _seeded_key
    CF.spendable_information_frontier_units = lambda con, last, remeasured: set(spend)
    try:
        def selected(wave):
            args = argparse.Namespace(
                status="all", class_=None, module=None, order="shuffled",
                wave=wave, force=False, include_claimed=True, limit=5,
                no_reopen=True, log_reopen=False)
            return [f"{r['module']}:{r['name']}" for r in CF.select_units(con, args)]

        a = selected("shuffle_topup_A")
        b = selected("shuffle_topup_B")
    finally:
        CF._ladder_saturated_units = saved_sat
        CF._units_with_unchained_bodies = saved_uch
        CF._wave_shuffle_key = saved_key
        CF.spendable_information_frontier_units = saved_spendable

    # The age-only unit is withheld; every slot goes to a spendable lever, rotated by wave.
    assert age_only not in a and age_only not in b, (a, b)
    assert set(a) <= set(spend), a
    assert set(b) <= set(spend), b
    want_a = sorted(spend, key=lambda u: _seeded_key("shuffle_topup_A", u))[:5]
    want_b = sorted(spend, key=lambda u: _seeded_key("shuffle_topup_B", u))[:5]
    assert a == want_a, (a, want_a)
    assert b == want_b, (b, want_b)
    assert a != b, (a, b)


def check_cycle_gated_shuffled_pass_still_fills_fifty():
    """#2164: cycle gating must not shrink a shuffled rolling pass to the informed tail.

    auto199_123648 asked for 50 units, but its fresh set was exhausted and every unit had a
    recent candidate row, so `cycle_gated=true`.  The top-up guard excluded that state and
    selected only the five informed cells; the pass spent 302 compiles / 1664.5 CPU-s on
    terminal walls and stopped dry.  Under shuffled the informed cells stay first and the
    wave-keyed rotation fills the remaining slots.  Non-shuffled keeps the small tail.
    """
    import time

    import candidate_factory as CF

    def _seeded_key(wave, unit):
        acc = 0
        for ch in wave + unit:
            acc = (acc * 131 + ord(ch)) & 0x7fffffff
        return acc.to_bytes(4, "big")

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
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

    informed, cooled = [], []
    for i in range(50):
        bucket = informed if i < 5 else cooled
        prefix = "inform" if i < 5 else "cool"
        name = f"__{prefix}_{i}_cycle_topup_test"
        full = f"main:{name}"
        bucket.append(full)
        con.execute("INSERT INTO unit VALUES ('main',?,'asm',100,1)", (name,))
        # Every unit was searched recently: the fresh pool is empty and the cycle owns the
        # selection.  The five informed cells are reopened by the spendable-frontier stub.
        con.execute(
            "INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,installable) "
            "VALUES ('w0',?,?,0,90.0,1,0)", (full, now - 60))

    saved_sat = CF._ladder_saturated_units
    saved_uch = CF._units_with_unchained_bodies
    saved_key = CF._wave_shuffle_key
    saved_spendable = CF.spendable_information_frontier_units
    CF._ladder_saturated_units = lambda con_: set(informed) | set(cooled)
    CF._units_with_unchained_bodies = lambda con_: set()
    CF._wave_shuffle_key = _seeded_key
    CF.spendable_information_frontier_units = (
        lambda con_, last, remeasured: set(informed))
    try:
        def selected(wave, order):
            args = argparse.Namespace(
                status="all", class_=None, module=None, order=order,
                wave=wave, force=False, include_claimed=True, limit=50,
                no_reopen=True, log_reopen=False)
            return [f"{r['module']}:{r['name']}" for r in CF.select_units(con, args)]

        a = selected("cycle_topup_A", "shuffled")
        b = selected("cycle_topup_B", "shuffled")
        tail = selected("cycle_topup_A", "size-asc")
    finally:
        CF._ladder_saturated_units = saved_sat
        CF._units_with_unchained_bodies = saved_uch
        CF._wave_shuffle_key = saved_key
        CF.spendable_information_frontier_units = saved_spendable

    assert len(a) == 50 and len(b) == 50, (len(a), len(b))
    assert set(a[:5]) == set(informed), a[:5]
    assert set(b[:5]) == set(informed), b[:5]
    want_a = sorted(cooled, key=lambda u: _seeded_key("cycle_topup_A", u))[:45]
    want_b = sorted(cooled, key=lambda u: _seeded_key("cycle_topup_B", u))[:45]
    assert a[5:] == want_a, (a[5:], want_a)
    assert b[5:] == want_b, (b[5:], want_b)
    assert a[5:] != b[5:], (a, b)
    # A non-shuffled rolling pass keeps the old small informed tail, with no top-up.
    assert len(tail) == 5 and set(tail) == set(informed), tail


def check_cooled_filled_shuffled_pass_seeds_its_own_cells():
    """#2166: a full shuffled pass built from cooled cells must create a lever first.

    auto200_131437 topped its five informed cells up to 50 from the 313 no-net-cooled pool,
    queued another 50 claim reserves, swept 100 units with 844 real levers and 1,410 memo
    hits, and stopped dry.  The seeder gate only fired on `not out` or a <=3-unit starved
    tail, so none of the 176-598 unspent tier-1 donor lines on the wall cells was ever
    priced.  A cooled top-up is the same starvation signal and must lead the seed pool.
    """
    import contextlib
    import io
    import time

    import candidate_factory as CF

    def _seeded_key(wave, unit):
        acc = 0
        for ch in wave + unit:
            acc = (acc * 131 + ord(ch)) & 0x7fffffff
        return acc.to_bytes(4, "big")

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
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

    informed, cooled = [], []
    for i in range(50):
        bucket = informed if i < 2 else cooled
        prefix = "inform" if i < 2 else "cool"
        name = f"__{prefix}_{i}_cooled_seed_test"
        full = f"main:{name}"
        bucket.append(full)
        con.execute("INSERT INTO unit VALUES ('main',?,'asm',100,1)", (name,))
        con.execute(
            "INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,installable) "
            "VALUES ('w0',?,?,0,90.0,1,0)", (full, now - 60))

    calls = []

    def _no_stored(connection, units, wave, log=True, bag_walls=None):
        calls.append(("stored", wave, list(units)))
        return []

    def _piece(connection, units, wave, log=True):
        calls.append(("piece", wave, list(units)))
        return [cooled[0]]  # the seeder published a donor-line body for a cooled cell

    saved = (CF._ladder_saturated_units, CF._units_with_unchained_bodies,
             CF._wave_shuffle_key, CF.spendable_information_frontier_units,
             CF.stored_cell_lever_seed, CF.piece_lever_seed, CF._fixer_mtimes)
    CF._ladder_saturated_units = lambda con_: set(informed) | set(cooled)
    CF._units_with_unchained_bodies = lambda con_: set()
    CF._wave_shuffle_key = _seeded_key
    CF.spendable_information_frontier_units = (
        lambda con_, last, remeasured: set(informed))
    CF.stored_cell_lever_seed = _no_stored
    CF.piece_lever_seed = _piece
    CF._fixer_mtimes = lambda: {"fake": 0.0}
    try:
        def selected(wave, order):
            args = argparse.Namespace(
                status="all", class_=None, module=None, order=order,
                wave=wave, force=False, include_claimed=True, limit=50,
                no_reopen=True, plan=False, log_reopen=False)
            buf = io.StringIO()
            with contextlib.redirect_stdout(buf):
                rows = CF.select_units(con, args)
            return [f"{r['module']}:{r['name']}" for r in rows], buf.getvalue()

        shuffled, _log = selected("cooled_seed_A", "shuffled")
        plain, _plain_log = selected("cooled_seed_B", "size-asc")
    finally:
        (CF._ladder_saturated_units, CF._units_with_unchained_bodies,
         CF._wave_shuffle_key, CF.spendable_information_frontier_units,
         CF.stored_cell_lever_seed, CF.piece_lever_seed, CF._fixer_mtimes) = saved

    assert len(shuffled) == 50 and shuffled[0] == cooled[0], (len(shuffled), shuffled[:3])
    shuffled_calls = [c for c in calls if c[1] == "cooled_seed_A"]
    assert [c[0] for c in shuffled_calls] == ["stored", "piece"], calls
    # The cooled slots lead both seeders; the informed cells already own a fresh lever.
    for _kind, _wave, units in shuffled_calls:
        assert units[:8] == sorted(cooled)[:8], units[:8]
    # A non-shuffled small tail keeps the old contract and never pays for a seeder.
    assert len(plain) == 2 and set(plain) == set(informed), plain
    assert not [c for c in calls if c[1] == "cooled_seed_B"], calls


def check_exhausted_resweep_full_pass_seeds_its_own_cells():
    """#2228: a full shuffled pass from the wave-rotated-headroom cycle must seed too.

    auto231/232/233 each selected 10 units from `cycle: fresh set searched ...
    re-sweeping ... wave-rotated-headroom`, spent 125-156 levers on dispatches that the
    unchanged inputs_epoch marked as repeats, published no gain, and stopped dry.  The
    seeder gate saw `out=10` and `cooled_fill=set()` and never created a lever.  An
    exhausted resweep has no fresh experiment either, so it must lead the seed pool.
    """
    import contextlib
    import io
    import time

    import candidate_factory as CF

    def _seeded_key(wave, unit):
        acc = 0
        for ch in wave + unit:
            acc = (acc * 131 + ord(ch)) & 0x7fffffff
        return acc.to_bytes(4, "big")

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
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

    # Twelve cooled units: every unit's newest wave reproduced its predecessor's tuple,
    # so no_gain owns the whole pool and the cycle takes over.  Ten of them carry newer
    # ledger evidence and fill the whole --limit from the informed tail.
    informed = []
    for i in range(12):
        name = f"__resweep_{i}_2228_test"
        full = f"main:{name}"
        con.execute("INSERT INTO unit VALUES ('main',?,'asm',100,1)", (name,))
        for wave, ts in (("w0", now - 7200), ("w1", now)):
            con.execute(
                "INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,installable) "
                "VALUES (?,?,?,0,90.0,1,0)", (wave, full, ts))
        con.execute(
            "INSERT INTO candidate_wave VALUES (?,1,0,?,?,1.0)",
            ("w1", now - 60, now))
        if i < 10:
            informed.append(full)

    calls = []

    def _no_stored(connection, units, wave, log=True, bag_walls=None):
        calls.append(("stored", wave, list(units)))
        return []

    def _piece(connection, units, wave, log=True):
        calls.append(("piece", wave, list(units)))
        return [sorted(informed)[0]]  # a donor-line body for a cell about to be swept

    saved = (CF._ladder_saturated_units, CF._units_with_unchained_bodies,
             CF._wave_shuffle_key, CF.spendable_information_frontier_units,
             CF.stored_cell_lever_seed, CF.piece_lever_seed, CF._fixer_mtimes)
    CF._ladder_saturated_units = lambda con_: set(informed)
    CF._units_with_unchained_bodies = lambda con_: set()
    CF._wave_shuffle_key = _seeded_key
    CF.spendable_information_frontier_units = (
        lambda con_, last, remeasured: set(informed))
    CF.stored_cell_lever_seed = _no_stored
    CF.piece_lever_seed = _piece
    CF._fixer_mtimes = lambda: {"fake": 0.0}
    try:
        args = argparse.Namespace(
            status="all", class_=None, module=None, order="shuffled",
            wave="resweep_2228", force=False, include_claimed=True, limit=10,
            no_reopen=True, plan=False, log_reopen=True)
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rows = CF.select_units(con, args)
        log = buf.getvalue()
    finally:
        (CF._ladder_saturated_units, CF._units_with_unchained_bodies,
         CF._wave_shuffle_key, CF.spendable_information_frontier_units,
         CF.stored_cell_lever_seed, CF.piece_lever_seed, CF._fixer_mtimes) = saved

    selected = [f"{r['module']}:{r['name']}" for r in rows]
    assert len(selected) == 10 and set(selected) <= set(informed), (len(selected), selected)
    # Both seeders saw the selected cells; the published cell leads the new wave.
    assert [c[0] for c in calls] == ["stored", "piece"], calls
    # #2257: the caller owns the piece budget, so the handoff is sliced to
    # PIECE_SEED_MAX_UNITS and the first slots are still the selected cells in order.
    stored_units, piece_units = calls[0][2], calls[1][2]
    assert stored_units[:10] == sorted(selected), (stored_units[:10], sorted(selected))
    assert len(piece_units) <= CF.PIECE_SEED_MAX_UNITS, piece_units
    assert piece_units == sorted(selected)[:len(piece_units)], piece_units
    assert selected[0] == sorted(informed)[0], selected[:3]
    assert "wave-rotated-headroom" in log, log[:400]


def check_uncapped_starved_pass_runs_the_lever_seeder():
    """#2252: an uncapped pass with fewer cells than workers must CREATE a lever.

    auto249_200211 deferred 748 units as source-wall handoffs, exempted NONE (no open unit
    owned an UNSPENT unchained body), left 44 cells, and selected 2 while 692 of those wall
    cells had a seedable incumbent body and `_stored_cell_seed_order` returned none.  The
    piece seeder is the only lever that can create a body for them and it never ran,
    because `out` was not empty and the order was not `shuffled`: the pass paid 100 trials /
    590 s to re-derive the same two bodies.  `--limit 0` declares capacity for the whole
    frontier, so `len(out) < workers` is starvation.  A pass with enough cells must NOT pay
    for a seed.
    """
    import contextlib
    import io
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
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
    fresh, done = [], []
    for i in range(12):
        name = f"__starve_{i}_2252_test"
        con.execute("INSERT INTO unit VALUES ('main',?,'asm',100,1)", (name,))
        full = f"main:{name}"
        if i < 6:
            fresh.append(full)          # never searched: the whole primary pool
        else:
            done.append(full)           # searched inside the freshness window
            con.execute(
                "INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,installable) "
                "VALUES ('w1',?,?,0,90.0,1,0)", (full, now))
            con.execute("INSERT INTO candidate_wave VALUES ('w1',1,0,?,?,1.0)",
                        (now - 60, now))
    wall = "main:__starve_wall_2252_test"
    con.execute("INSERT INTO unit VALUES ('main','__starve_wall_2252_test','asm',100,1)")

    captured: list[list[str]] = []

    def _piece(connection, units, wave, log=True):
        captured.append(list(units))
        return []

    saved = (CF._units_with_unchained_bodies, CF._wave_shuffle_key,
             CF.spendable_information_frontier_units, CF.stored_cell_lever_seed,
             CF.piece_lever_seed, CF._piece_corpus_seed_order, CF._wall_seed_order,
             CF._stored_cell_seed_order, CF.chronic_repeat_units, CF._fixer_mtimes,
             CF.gated_source_walls, CF._ladder_saturated_units)
    CF._units_with_unchained_bodies = lambda con_: set()
    CF._wave_shuffle_key = lambda wave, unit: b"\0\0\0\0"
    CF.spendable_information_frontier_units = lambda con_, last, remeasured=None: set()
    CF.stored_cell_lever_seed = lambda *a, **k: []
    CF._stored_cell_seed_order = lambda con_, walls, bag_walls=None: [wall]
    CF._wall_seed_order = lambda con_, walls: [wall]
    CF._piece_corpus_seed_order = lambda con_, units: list(units)
    CF.piece_lever_seed = _piece
    CF.chronic_repeat_units = lambda con_: set()
    CF.gated_source_walls = lambda con_, composition=None: set()
    CF._ladder_saturated_units = lambda con_: set()
    CF._fixer_mtimes = lambda: {"fake": 0.0}
    try:
        def _run(workers):
            args = argparse.Namespace(
                status="all", class_=None, module=None, order="p",
                wave="starve_2252", force=False, include_claimed=True, limit=0,
                no_reopen=True, plan=False, log_reopen=False, workers=workers)
            with contextlib.redirect_stdout(io.StringIO()):
                return CF.select_units(con, args)

        starved = _run(workers=12)
        calls_after_starved = len(captured)
        roomy = _run(workers=2)
    finally:
        (CF._units_with_unchained_bodies, CF._wave_shuffle_key,
         CF.spendable_information_frontier_units, CF.stored_cell_lever_seed,
         CF.piece_lever_seed, CF._piece_corpus_seed_order, CF._wall_seed_order,
         CF._stored_cell_seed_order, CF.chronic_repeat_units, CF._fixer_mtimes,
         CF.gated_source_walls, CF._ladder_saturated_units) = saved

    assert calls_after_starved == 1, (calls_after_starved, captured)
    assert set(captured[0]) == set(fresh) | {wall}, captured[0]
    assert {f"{r['module']}:{r['name']}" for r in starved} >= set(fresh), starved
    # Six cells for two workers is not starvation (the floor is max(4, workers)):
    # no seed, no compile bought.
    assert len(captured) == 1, captured
    assert {f"{r['module']}:{r['name']}" for r in roomy} >= set(fresh), roomy
    con.close()


def check_forced_whole_corpus_pass_still_seeds_walled_cells():
    """#2254: `--force` must not suppress the only lever that can move a wall.

    auto249_075250 (2026-12-02) ran the supervisor's `--no-window` command, which forwards
    `--force`: 737 open units, 59,397.9 CPU-s, 28,360 compiles, 0 installs.  The wall gate
    was off by design, but the same flag also disabled both seeders while 492 units were
    published walls and 458 still owned a seedable incumbent body.  A forced whole-corpus
    pass must still be allowed to ask for a wall seed; an ordinary forced request without
    `--seed-wall` keeps the old no-seed contract.
    """
    import contextlib
    import io
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0, sha1 TEXT, path TEXT,"
        " built INT DEFAULT 0)",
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
    for i in range(6):
        name = f"__forced_seed_{i}_2254_test"
        con.execute("INSERT INTO unit VALUES ('main',?,'asm',100,1)", (name,))
        con.execute(
            "INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,installable,built) "
            "VALUES ('w1',?,?,0,90.0,1,0,1)", (f"main:{name}", now))
        con.execute("INSERT INTO candidate_wave VALUES ('w1',1,0,?,?,1.0)",
                    (now - 60, now))
    wall = "main:__forced_seed_wall_2254_test"
    con.execute("INSERT INTO unit VALUES ('main','__forced_seed_wall_2254_test','asm',100,1)")

    captured: list[list[str]] = []

    def _piece(connection, units, wave, log=True):
        captured.append(list(units))
        return []

    saved = (CF._units_with_unchained_bodies, CF._wave_shuffle_key,
             CF.spendable_information_frontier_units, CF.stored_cell_lever_seed,
             CF.piece_lever_seed, CF._piece_corpus_seed_order, CF._wall_seed_order,
             CF._stored_cell_seed_order, CF.chronic_repeat_units, CF._fixer_mtimes,
             CF.gated_source_walls, CF.terminal_bag_source_walls,
             CF._ladder_saturated_units)
    CF._units_with_unchained_bodies = lambda con_: set()
    CF._wave_shuffle_key = lambda wave, unit: b"\0\0\0\0"
    CF.spendable_information_frontier_units = lambda con_, last, remeasured=None: set()
    CF.stored_cell_lever_seed = lambda *a, **k: []
    CF._stored_cell_seed_order = lambda con_, walls, bag_walls=None: []
    CF._wall_seed_order = lambda con_, walls: [wall] if wall in walls else []
    CF._piece_corpus_seed_order = lambda con_, units: list(units)
    CF.piece_lever_seed = _piece
    CF.chronic_repeat_units = lambda con_: set()
    CF.gated_source_walls = lambda con_, composition=None: {wall}
    CF.terminal_bag_source_walls = lambda con_, walls=None: set()
    CF._ladder_saturated_units = lambda con_: set()
    CF._fixer_mtimes = lambda: {"fake": 0.0}
    try:
        def _run(seed_wall: bool):
            args = argparse.Namespace(
                status="all", class_=None, module=None, order="p",
                wave=f"forced_seed_2254_{int(seed_wall)}", force=True,
                seed_wall=seed_wall, include_claimed=True, limit=0,
                no_reopen=True, plan=False, log_reopen=False, workers=12)
            with contextlib.redirect_stdout(io.StringIO()):
                return CF.select_units(con, args)

        selected = _run(True)
        assert captured, "a forced whole-corpus pass must run the wall seeder"
        assert wall in captured[0], captured[0]
        # #2272: the seeder still receives the wall (it is the lever that can publish a
        # new body), but the sweep no longer spends a slot on the terminal cell itself.
        assert wall not in {f"{r['module']}:{r['name']}" for r in selected}, selected
        captured.clear()
        _run(False)
        assert not captured, "plain --force keeps the old no-seed contract"
    finally:
        (CF._units_with_unchained_bodies, CF._wave_shuffle_key,
         CF.spendable_information_frontier_units, CF.stored_cell_lever_seed,
         CF.piece_lever_seed, CF._piece_corpus_seed_order, CF._wall_seed_order,
         CF._stored_cell_seed_order, CF.chronic_repeat_units, CF._fixer_mtimes,
         CF.gated_source_walls, CF.terminal_bag_source_walls,
         CF._ladder_saturated_units) = saved
    con.close()


def _forced_pass_fixture(wall: str = "main:__forced_skip_wall_2256_test"):
    """In-memory selection fixture shared by the #2256 regressions."""
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0, sha1 TEXT, path TEXT,"
        " built INT DEFAULT 0)",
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
    live: list[str] = []
    for i in range(3):
        name = f"__forced_skip_live_{i}_2256_test"
        con.execute("INSERT INTO unit VALUES ('main',?,'asm',100,1)", (name,))
        con.execute(
            "INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,installable,built) "
            "VALUES ('w1',?,?,0,90.0,1,0,1)", (f"main:{name}", now))
        con.execute("INSERT INTO candidate_wave VALUES ('w1',1,0,?,?,1.0)",
                    (now - 60, now))
        live.append(f"main:{name}")
    con.execute("INSERT INTO unit VALUES ('main',?,'asm',100,1)",
                (wall.split(":", 1)[1],))
    return CF, con, live, wall


def _forced_pass_stubs(CF, wall: str, published: list[str] | None = None):
    """Stub the probes a forced selection reads, and the two wall seeders.

    `published` is what the piece seeder publishes: [] keeps the wall unseeded, a list
    containing `wall` models the one case that must keep its last mile.
    """
    captured: list[list[str]] = []
    published = list(published or [])

    def _piece(connection, units, wave, log=True):
        captured.append(list(units))
        return list(published)

    saved = (CF._units_with_unchained_bodies, CF._wave_shuffle_key,
             CF.spendable_information_frontier_units, CF.stored_cell_lever_seed,
             CF.piece_lever_seed, CF._piece_corpus_seed_order, CF._wall_seed_order,
             CF._stored_cell_seed_order, CF.chronic_repeat_units, CF._fixer_mtimes,
             CF.gated_source_walls, CF.terminal_bag_source_walls,
             CF._ladder_saturated_units)
    CF._units_with_unchained_bodies = lambda con_: set()
    CF._wave_shuffle_key = lambda wave, unit: b"\0\0\0\0"
    CF.spendable_information_frontier_units = lambda con_, last, remeasured=None: set()
    CF.stored_cell_lever_seed = lambda *a, **k: []
    CF._stored_cell_seed_order = lambda con_, walls, bag_walls=None: []
    CF._wall_seed_order = lambda con_, walls: [wall] if wall in walls else []
    CF._piece_corpus_seed_order = lambda con_, units: list(units)
    CF.piece_lever_seed = _piece
    CF.chronic_repeat_units = lambda con_: set()
    CF.gated_source_walls = lambda con_, composition=None: {wall}
    CF.terminal_bag_source_walls = lambda con_, walls=None: set()
    CF._ladder_saturated_units = lambda con_: set()
    CF._fixer_mtimes = lambda: {"fake": 0.0}
    return saved, captured, _piece


def _restore_stubs(CF, saved) -> None:
    (CF._units_with_unchained_bodies, CF._wave_shuffle_key,
     CF.spendable_information_frontier_units, CF.stored_cell_lever_seed,
     CF.piece_lever_seed, CF._piece_corpus_seed_order, CF._wall_seed_order,
     CF._stored_cell_seed_order, CF.chronic_repeat_units, CF._fixer_mtimes,
     CF.gated_source_walls, CF.terminal_bag_source_walls,
     CF._ladder_saturated_units) = saved


def check_forced_pass_skips_last_mile_on_gated_wall_cells():
    """#2256/#2272: a forced sweep must not spend a slot on a gate-proved wall cell.

    auto249_075250 spent 17,231.3 CPU-s of `post` on 1,339 wall-cell trials for 0 installs
    (47,000 CPU-s across three passes) while `prior` cost 849.1 CPU-s for 715 adopts.
    #2256 carried the gate's verdict to the worker as a post/shape skip, but the SLOT was
    still spent: auto260 passes 1-3 selected 150 units of which 149 were live gated walls
    (144 on their own current body) for 2,884.7 CPU-s and 0 tuple gains.  #2272 therefore
    defers a live wall from the sweep.  The #1825 exemption survives: a wall cell that owns
    an unspent unchained body stays selectable and keeps the body-scoped skip.  An explicit
    unit is a decision, not a sweep, and keeps the full ladder.
    """
    import contextlib
    import io

    wall = "main:__forced_skip_wall_2256_test"
    CF, con, live, wall = _forced_pass_fixture(wall)
    saved, _, _ = _forced_pass_stubs(CF, wall)

    def _run(**kw):
        base = dict(
            status="all", class_=None, module=None, order="p",
            wave="forced_skip_2256", force=True, seed_wall=True,
            include_claimed=True, limit=0, no_reopen=True, plan=False,
            log_reopen=False, workers=12)
        base.update(kw)
        args = argparse.Namespace(**base)
        with contextlib.redirect_stdout(io.StringIO()):
            return CF.select_units(con, args)

    try:
        rows = {f"{r['module']}:{r['name']}": r for r in _run()}
        assert wall not in rows, rows          # live wall, no unchained body: deferred
        assert live[0] in rows, rows
        assert not rows[live[0]].get("skip_stages"), rows[live[0]]
        # An unspent unchained body is the lever a wall needs (#1825): stay selectable
        # and keep the #2256/#2269 body-scoped skip.
        CF._units_with_unchained_bodies = lambda con_: {wall}
        try:
            rows = {f"{r['module']}:{r['name']}": r for r in _run()}
        finally:
            CF._units_with_unchained_bodies = lambda con_: set()
        assert wall in rows, rows
        assert list(rows[wall].get("skip_stages") or []) == ["post", "shape"], rows[wall]
        # Plain --force (no --seed-wall) is still a forced whole-corpus sweep: same gate.
        rows = {f"{r['module']}:{r['name']}": r for r in _run(seed_wall=False)}
        assert wall not in rows, rows
        # An explicit request is a decision, not a sweep: no gate, no skip.
        rows = {f"{r['module']}:{r['name']}": r for r in _run(units=[wall, live[0]])}
        assert wall in rows and not rows[wall].get("skip_stages"), rows.get(wall)
    finally:
        _restore_stubs(CF, saved)
        con.close()


def check_forced_pass_never_exempts_a_wrong_bag_wall():
    """#2272 keeps #1825's exemption, so it must keep #2237's bag guard with it.

    An unchained body only re-opens a wall if it can.  For a terminal bag-source wall the
    body must already carry retail's opcode bag; a body COUNT is not evidence (#1825 was
    built before the factory could tell the two apart, and auto244 selected 41 terminal
    bag walls whose 21,263 unchained bodies all had the wrong bag).
    """
    import contextlib
    import io

    wall = "main:__forced_bag_wall_2272_test"
    CF, con, live, wall = _forced_pass_fixture(wall)
    saved, _, _ = _forced_pass_stubs(CF, wall)
    saved_bag_ok = CF._units_with_unchained_bag_ok_bodies
    CF._units_with_unchained_bodies = lambda con_: {wall}
    CF.terminal_bag_source_walls = lambda con_, walls=None: {wall}
    try:
        args = argparse.Namespace(
            status="all", class_=None, module=None, order="p",
            wave="forced_bag_2272", force=True, seed_wall=True,
            include_claimed=True, limit=0, no_reopen=True, plan=False,
            log_reopen=False, workers=12)
        CF._units_with_unchained_bag_ok_bodies = lambda con_: set()
        with contextlib.redirect_stdout(io.StringIO()):
            rows = {f"{r['module']}:{r['name']}": r
                    for r in CF.select_units(con, args)}
        assert wall not in rows, rows          # wrong bag: the body cannot re-open it
        assert live[0] in rows, rows
        # A bag-equal unchained body IS the lever, so the wall becomes selectable.
        CF._units_with_unchained_bag_ok_bodies = lambda con_: {wall}
        with contextlib.redirect_stdout(io.StringIO()):
            rows = {f"{r['module']}:{r['name']}": r
                    for r in CF.select_units(con, args)}
        assert wall in rows, rows
    finally:
        CF._units_with_unchained_bag_ok_bodies = saved_bag_ok
        _restore_stubs(CF, saved)
        con.close()


def check_forced_fresh_sweep_reports_the_gated_pool_as_exhausted():
    """#2272: the run-fresh exhaustion signal must count only WORKABLE units.

    The forced wall gate removes terminal cells from `rows` after `fresh_shuffled_rows`
    has already reported the fresh pool.  With the old bookkeeping a sweep whose only
    unworked units were terminal walls still said `run_fresh_pool > 0`, so
    `run_sweep_continues` would advance forever over units the gate always defers.
    A gated-out unit is not a unit this pass can spend, so the pool the supervisor reads
    must be the post-gate one; when it reaches zero the dry pass is real exhaustion.
    """
    import contextlib
    import io

    wall = "main:__gated_pool_wall_2272_test"
    CF, con, live, wall = _forced_pass_fixture(wall)
    saved, _, _ = _forced_pass_stubs(CF, wall)
    # Every live unit was already measured by this run; the wall is all that is left fresh.
    con.execute("UPDATE candidate SET wave='sweep2272_000002' WHERE wave='w1'")
    try:
        args = argparse.Namespace(
            status="all", class_=None, module=None, order="fresh",
            wave="sweep2272_000001", force=True, seed_wall=True,
            include_claimed=True, limit=50, no_reopen=True, plan=False,
            log_reopen=False, workers=12)
        with contextlib.redirect_stdout(io.StringIO()):
            out = CF.select_units(con, args)
        assert out == [], out
        assert getattr(args, "_run_fresh_skipped", None) == len(live), vars(args)
        assert getattr(args, "_run_fresh_pool", None) == 0, vars(args)
        assert getattr(args, "_run_fresh_empty", None) is True, vars(args)
    finally:
        _restore_stubs(CF, saved)
        con.close()


def check_forced_pass_still_drops_installable_handoffs():
    """#2270: a forced sweep must not re-spend a unit whose own body is already solved.

    The handed_off deduction was skipped whenever `--force` was set, and factory_loop
    --no-window forwards --force on every pass, so the deduction never ran in production.
    main:auto_fn_800D9878_text held 17 non-stale installable=1 rows and was re-measured
    in 17 consecutive waves for 0 installs while it sat in the land queue.  A solved cell
    is not a wall: force re-opens walls, not the land queue.  An explicit --units list is
    a decision and stays the operator override.
    """
    import contextlib
    import io

    wall = "main:__forced_handoff_wall_2270_test"
    CF, con, live, wall = _forced_pass_fixture(wall)
    saved, _, _ = _forced_pass_stubs(CF, wall)
    # The wall unit's own body is already byte-exact and waiting to land.
    con.execute(
        "INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,installable,"
        "asm_block,built) VALUES ('w1',?,?,0,100.0,1,1,0,1)", (wall, 1.0))
    con.execute("INSERT INTO installable_handoff VALUES (?)", (wall,))

    def _run(**kw):
        base = dict(
            status="all", class_=None, module=None, order="p",
            wave="forced_handoff_2270", force=True, seed_wall=True,
            include_claimed=True, limit=0, no_reopen=True, plan=False,
            log_reopen=False, workers=12)
        base.update(kw)
        with contextlib.redirect_stdout(io.StringIO()):
            rows = CF.select_units(con, argparse.Namespace(**base))
        return {f"{r['module']}:{r['name']}": r for r in rows}

    try:
        rows = _run()
        assert wall not in rows, rows.keys()
        assert live[0] in rows, rows.keys()
        # The explicit list is the operator's decision and overrides the deduction.
        rows = _run(units=[wall])
        assert wall in rows, rows.keys()
    finally:
        _restore_stubs(CF, saved)
        con.close()


def check_forced_pass_keeps_post_for_a_wall_cell_seeded_this_pass():
    """#2256: a seeder-published body is the one lever a wall cell needs, so keep its post.

    The skip is priced against the INCUMBENT body.  When `piece_lever_seed` publishes a new
    measured body for the cell in the same pass, the post chain has something new to work
    on and must run; skipping it would throw away the seeder's whole payload.
    """
    import contextlib
    import io

    wall = "main:__forced_skip_seeded_wall_2256_test"
    CF, con, live, wall = _forced_pass_fixture(wall)
    saved, captured, _ = _forced_pass_stubs(CF, wall, published=[wall])
    try:
        args = argparse.Namespace(
            status="all", class_=None, module=None, order="p",
            wave="forced_skip_seeded_2256", force=True, seed_wall=True,
            include_claimed=True, limit=0, no_reopen=True, plan=False,
            log_reopen=False, workers=12)
        with contextlib.redirect_stdout(io.StringIO()):
            rows = {f"{r['module']}:{r['name']}": r
                    for r in CF.select_units(con, args)}
        assert captured and wall in captured[0], captured
        assert wall in rows, rows
        assert not rows[wall].get("skip_stages"), rows[wall]
        assert not rows[live[0]].get("skip_stages"), rows[live[0]]
    finally:
        _restore_stubs(CF, saved)
        con.close()


def check_forced_pass_buys_the_wall_seed_budget_only_where_it_meets_the_pool():
    """#2257: 763 gated walls, 730 seedable, and an everyday budget of 8 (1.1% per pass).

    History: 13 published bodies / 150 piece seeder calls (8.7%); the ten cells ever
    seeded reached seq 54.3-92.5 and four now own a size-equal body, i.e. the published
    body is what lets the ladder climb at all.  A forced whole-corpus pass is the one
    sweep that meets the pool, so it buys FORCED_PIECE_SEED_MAX_UNITS attempts and hands
    the seeder a list sliced to that budget; any other pass keeps PIECE_SEED_MAX_UNITS.
    """
    import candidate_factory as CF

    assert CF._piece_seed_budget(True) == CF.FORCED_PIECE_SEED_MAX_UNITS
    assert CF._piece_seed_budget(False) == CF.PIECE_SEED_MAX_UNITS
    assert CF.FORCED_PIECE_SEED_MAX_UNITS > CF.PIECE_SEED_MAX_UNITS
    assert CF.FORCED_PIECE_SEED_MAX_UNITS >= 32, CF.FORCED_PIECE_SEED_MAX_UNITS
    assert CF._piece_seed_budget(False) == 8, CF.PIECE_SEED_MAX_UNITS


def check_forced_pass_hands_the_seeder_a_sliced_raised_budget():
    """#2257: selection must slice the wall pool to the forced budget before seeding."""
    import contextlib
    import io

    wall = "main:__forced_budget_wall_2257_test"
    CF, con, live, wall = _forced_pass_fixture(wall)
    saved, captured, _ = _forced_pass_stubs(CF, wall)
    bulk = [f"main:__bulk_wall_{i}_2257" for i in range(40)]
    try:
        for unit in bulk:
            con.execute("INSERT INTO unit VALUES ('main',?,'asm',100,1)",
                        (unit.split(":", 1)[1],))
        walls = set(bulk) | {wall}
        CF.gated_source_walls = lambda con_, composition=None: set(walls)
        CF._wall_seed_order = lambda con_, pool: [u for u in sorted(walls) if u in pool]
        CF._piece_corpus_seed_order = lambda con_, units: list(units)
        args = argparse.Namespace(
            status="all", class_=None, module=None, order="p",
            wave="forced_budget_2257", force=True, seed_wall=True,
            include_claimed=True, limit=0, no_reopen=True, plan=False,
            log_reopen=False, workers=12)
        with contextlib.redirect_stdout(io.StringIO()):
            CF.select_units(con, args)
        assert captured, "piece seeder never ran on the forced pass"
        handed = captured[-1]
        assert len(handed) == CF.FORCED_PIECE_SEED_MAX_UNITS, (
            len(handed), CF.FORCED_PIECE_SEED_MAX_UNITS, len(walls))
        assert set(handed) <= walls, handed

        # A non-forced pass never gets the forced budget: with no wall pool it seeds
        # nothing, so the forced slice above is the only path to 32 attempts.
        captured.clear()
        args.force = False
        args.seed_wall = False
        with contextlib.redirect_stdout(io.StringIO()):
            CF.select_units(con, args)
        assert not captured or len(captured[-1]) <= CF.PIECE_SEED_MAX_UNITS, captured
    finally:
        _restore_stubs(CF, saved)
        con.close()


def check_piece_lever_seed_prices_every_unit_it_is_given():
    """#2257: the seeder clamped to 8 internally, so a caller budget was unspendable.

    `piece_lever_seed` now prices exactly the list it is handed; the caller owns the
    budget (`select_units` slices to `_piece_seed_budget(force_seed)`).
    """
    import sys
    import types

    import candidate_factory as CF

    con = sqlite3.connect(":memory:")
    seen: list[str] = []

    def _analyse(unit):
        seen.append(unit)
        return {"error": "test: no cell"}

    fake = types.SimpleNamespace(analyse=_analyse)
    saved_btp = sys.modules.get("body_try_piece")
    sys.modules["body_try_piece"] = fake
    try:
        units = [f"main:__budget_seed_{i}_2257" for i in range(12)]
        assert CF.piece_lever_seed(con, units, "w", log=False) == []
        assert seen == units, seen
    finally:
        if saved_btp is not None:
            sys.modules["body_try_piece"] = saved_btp
        else:
            sys.modules.pop("body_try_piece", None)
        con.close()


def check_stage_skip_is_scoped_to_the_walled_body():
    """#2269: a body-scoped skip must disarm the moment a rung produces a new body.

    The predicate is the single place the band is defined: no sha keeps #2256's
    unconditional skip; a matching body skips; a DIFFERENT body runs the skipped stages
    (that new body is the whole point of the acquire/recipe/flags rungs on a wall cell);
    an empty body keeps the skip because there is nothing new to chain.
    """
    import cand_search as CS

    wall = "a" * 40
    assert CS.skip_still_holds("", {"src_sha1": wall}) is True
    assert CS.skip_still_holds("", None) is True
    assert CS.skip_still_holds(wall, {"src_sha1": wall}) is True
    assert CS.skip_still_holds(wall.upper(), {"src_sha1": wall}) is True
    assert CS.skip_still_holds(wall, {"sha1": wall}) is True
    assert CS.skip_still_holds(wall, {"src_sha1": "b" * 40}) is False
    assert CS.skip_still_holds(wall, {"sha1": "b" * 40}) is False
    assert CS.skip_still_holds(wall, None) is True
    assert CS.skip_still_holds(wall, {}) is True


def check_forced_pass_scopes_the_wall_skip_to_the_walled_body():
    """#2269: the selection must hand the worker the sha the wall was measured on.

    Without it the worker cannot tell the walled body from the new body an acquire/recipe
    rung just produced, and skips the last mile for the whole pass (auto258: post ran 1
    trial per 50-unit pass for three passes).
    """
    import contextlib
    import io
    import time

    wall = "main:__forced_skip_sha_wall_2269_test"
    CF, con, live, wall = _forced_pass_fixture(wall)
    saved, _, _ = _forced_pass_stubs(CF, wall)
    # #2272 defers a live wall; this regression is about the SHA handed to the worker
    # when the wall stays selectable because it owns an unspent unchained body.
    CF._units_with_unchained_bodies = lambda con_: {wall}
    wall_sha = "1" * 40
    try:
        con.execute(
            "INSERT OR REPLACE INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,"
            "installable,built,sha1) VALUES ('w1',?,?,0,88.0,1,0,1,?)",
            (wall, time.time(), wall_sha))
        con.commit()
        args = argparse.Namespace(
            status="all", class_=None, module=None, order="p",
            wave="forced_skip_sha_2269", force=True, seed_wall=True,
            include_claimed=True, limit=0, no_reopen=True, plan=False,
            log_reopen=False, workers=12)
        with contextlib.redirect_stdout(io.StringIO()):
            rows = {f"{r['module']}:{r['name']}": r
                    for r in CF.select_units(con, args)}
        assert list(rows[wall].get("skip_stages") or []) == ["post", "shape"], rows[wall]
        assert rows[wall].get("skip_stages_sha1") == wall_sha, rows[wall]
        assert not rows[live[0]].get("skip_stages_sha1"), rows[live[0]]
    finally:
        _restore_stubs(CF, saved)
        con.close()


def check_wall_body_shas_prefers_the_newer_evidence():
    """#2269: a wall's body is the newest evidence, not simply the handoff row.

    `source_wall_handoff.built_sha1` names the body a PUBLISHED wall was measured on.  A
    candidate row newer than the handoff is a genuine re-open (a fresh body), so it must win
    the comparison; a handoff newer than the candidate keeps the handoff body; a unit with
    only one side still gets a sha.
    """
    import sqlite3

    import candidate_factory as CF

    con = sqlite3.connect(":memory:")
    con.execute("CREATE TABLE source_wall_handoff(unit TEXT, ts REAL, built_sha1 TEXT)")
    con.execute("CREATE TABLE candidate(unit TEXT, ts REAL, sha1 TEXT)")
    old, mid, new = "a" * 40, "b" * 40, "c" * 40
    # handoff newer than candidate -> handoff body
    con.execute("INSERT INTO source_wall_handoff VALUES ('m:hh_new', 200.0, ?)", (old,))
    con.execute("INSERT INTO candidate VALUES ('m:hh_new', 100.0, ?)", (new,))
    # candidate newer than handoff -> candidate body
    con.execute("INSERT INTO source_wall_handoff VALUES ('m:cand_new', 100.0, ?)", (old,))
    con.execute("INSERT INTO candidate VALUES ('m:cand_new', 200.0, ?)", (new,))
    # handoff only / candidate only
    con.execute("INSERT INTO source_wall_handoff VALUES ('m:hh_only', 50.0, ?)", (mid,))
    con.execute("INSERT INTO candidate VALUES ('m:cand_only', 10.0, ?)", (new,))
    # two candidate rows: the newest wins
    con.execute("INSERT INTO candidate VALUES ('m:two', 10.0, ?)", (old,))
    con.execute("INSERT INTO candidate VALUES ('m:two', 20.0, ?)", (new,))
    got = CF.wall_body_shas(con)
    con.close()
    assert got.get("m:hh_new") == old, got
    assert got.get("m:cand_new") == new, got
    assert got.get("m:hh_only") == mid, got
    assert got.get("m:cand_only") == new, got
    assert got.get("m:two") == new, got
    assert got.get("m:absent") is None, got


def check_worker_forwards_skip_stages_to_run_unit():
    """#2256: the stage skip only pays if the ProcessPool worker passes it through."""
    import candidate_factory as CF

    seen: dict = {}

    def _fake_run_unit(unit, **kw):
        seen.update(kw)
        return {"unit": unit, "module": unit.split(":")[0],
                "name": unit.split(":", 1)[1], "built": False, "best": None,
                "ledger": [], "cost_s": 0.0}

    saved = CF.cand_search.run_unit
    CF.cand_search.run_unit = _fake_run_unit
    try:
        base = {"unit": "main:x", "wave": "w", "budget_s": 60.0, "shape_budget": 8,
                "spell_budget": 4, "deep": True, "jobs": 1, "rounds": 1}
        CF.worker({**base, "skip_stages": ["post", "shape"]})
        assert seen.get("skip_stages") == ["post", "shape"], seen.get("skip_stages")
        assert seen.get("skip_stages_sha1") == "", seen.get("skip_stages_sha1")
        # #2269: the wall's body sha must reach run_unit or the skip cannot disarm.
        CF.worker({**base, "skip_stages": ["post", "shape"], "skip_stages_sha1": "d" * 40})
        assert seen.get("skip_stages") == ["post", "shape"], seen.get("skip_stages")
        assert seen.get("skip_stages_sha1") == "d" * 40, seen.get("skip_stages_sha1")
        CF.worker(base)
        assert seen.get("skip_stages") is None, seen.get("skip_stages")
        assert seen.get("skip_stages_sha1") == "", seen.get("skip_stages_sha1")
    finally:
        CF.cand_search.run_unit = saved


def check_corpus_ranking_does_not_demote_selected_seed_cells():
    """#2229: the corpus-ranked piece pool must keep the selected cells at its head.

    auto235_223130 fired the #2228 seeders, but `piece_corpus_seed_order` put
    main:tu_d10/tu_d15/tu_c16 in all eight slots; they were memoized terminal SOURCE-wall
    cells, so `published: []`, and none of the ten selected units got a fresh lever.  The
    pass then spent 637 compiles and stopped dry.  Ranking is advisory for the tail only.
    """
    import contextlib
    import io
    import time

    import candidate_factory as CF

    def _seeded_key(wave, unit):
        acc = 0
        for ch in wave + unit:
            acc = (acc * 131 + ord(ch)) & 0x7fffffff
        return acc.to_bytes(4, "big")

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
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

    informed = []
    for i in range(12):
        name = f"__seedhead_{i}_2229_test"
        full = f"main:{name}"
        con.execute("INSERT INTO unit VALUES ('main',?,'asm',100,1)", (name,))
        for wave, ts in (("w0", now - 7200), ("w1", now)):
            con.execute(
                "INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,installable) "
                "VALUES (?,?,?,0,90.0,1,0)", (wave, full, ts))
        con.execute("INSERT INTO candidate_wave VALUES (?,1,0,?,?,1.0)",
                    ("w1", now - 60, now))
        if i < 10:
            informed.append(full)
    wall = "main:__seedhead_wall_2229_test"
    # #2245: the seed preflight drops units absent from the census.  A real wall cell always
    # owns a `unit` row (it was selected from that population), so the fixture must too - but
    # give it zero text so the pool query cannot select it instead of a seed-head cell.
    con.execute("INSERT INTO unit VALUES ('main','__seedhead_wall_2229_test','asm',0,1)")

    captured = []

    def _no_stored(connection, units, wave, log=True, bag_walls=None):
        return []

    def _piece(connection, units, wave, log=True):
        captured.append(list(units))
        return [sorted(informed)[0]]

    saved = (CF._ladder_saturated_units, CF._units_with_unchained_bodies,
             CF._wave_shuffle_key, CF.spendable_information_frontier_units,
             CF.stored_cell_lever_seed, CF.piece_lever_seed,
             CF._piece_corpus_seed_order, CF._wall_seed_order, CF._fixer_mtimes)
    CF._ladder_saturated_units = lambda con_: set(informed)
    CF._units_with_unchained_bodies = lambda con_: set()
    CF._wave_shuffle_key = _seeded_key
    CF.spendable_information_frontier_units = (
        lambda con_, last, remeasured: set(informed))
    CF.stored_cell_lever_seed = _no_stored
    CF.piece_lever_seed = _piece
    # Stand in for a corpus-rich wall cell: the real ranker would put it first.
    CF._piece_corpus_seed_order = lambda con_, units: list(reversed(units))
    CF._wall_seed_order = lambda con_, walls: [wall]
    CF._fixer_mtimes = lambda: {"fake": 0.0}
    try:
        args = argparse.Namespace(
            status="all", class_=None, module=None, order="shuffled",
            wave="seedhead_2229", force=False, include_claimed=True, limit=10,
            no_reopen=True, plan=False, log_reopen=False)
        with contextlib.redirect_stdout(io.StringIO()):
            rows = CF.select_units(con, args)
    finally:
        (CF._ladder_saturated_units, CF._units_with_unchained_bodies,
         CF._wave_shuffle_key, CF.spendable_information_frontier_units,
         CF.stored_cell_lever_seed, CF.piece_lever_seed,
         CF._piece_corpus_seed_order, CF._wall_seed_order, CF._fixer_mtimes) = saved

    selected = {f"{r['module']}:{r['name']}" for r in rows}
    # #2257: the caller slices the handoff to PIECE_SEED_MAX_UNITS.  With ten selected
    # cells the budget is spent on the selected head and the wall tail is cut, but the
    # corpus ranking may never jump a wall ahead of a selected cell.
    assert len(captured) == 1 and len(captured[0]) == CF.PIECE_SEED_MAX_UNITS, captured
    assert set(captured[0]) <= selected, captured[0]
    assert set(captured[0]) == set(sorted(selected)[:len(captured[0])]), captured[0]
    con.close()


def check_seeder_section_wall_units_are_deferred():
    """#2230: a proven non-.text section wall is lane work, not a shuffled slot.

    auto237_225528 spent ten slots on cells whose seeder memo already said `.sdata2` /
    `.data` / `.rodata` / `.sbss` needs a source change whatever .text does.  Text donor
    edits cannot move those sections, and all eight piece trials regressed.  Fifteen open
    units carry that verdict; a new incumbent sha1 reopens the cell.
    """
    import contextlib
    import io
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
        "CREATE TABLE candidate_wave(wave TEXT, units INT, installable INT, started REAL,"
        " finished REAL, cpu_s REAL)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, size_equal INT,"
        " ts REAL, size_cand INT, size_retail INT, post TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
        "CREATE TABLE installable_handoff(unit TEXT)",
        "CREATE TABLE best_candidate(unit TEXT, sha1 TEXT)",
        "CREATE TABLE seeder_failure_memo(unit TEXT, sig TEXT, detail TEXT, ts REAL)",
    ):
        con.execute(ddl)

    informed = []
    for i in range(12):
        name = f"__seederwall_{i}_2230_test"
        full = f"main:{name}"
        con.execute("INSERT INTO unit VALUES ('main',?,'asm',100,1)", (name,))
        for wave, ts in (("w0", now - 7200), ("w1", now)):
            con.execute(
                "INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,installable) "
                "VALUES (?,?,?,0,90.0,1,0)", (wave, full, ts))
        con.execute("INSERT INTO candidate_wave VALUES (?,1,0,?,?,1.0)",
                    ("w1", now - 60, now))
        if i < 11:
            informed.append(full)
    blocked = "main:__seederwall_proven_2230_test"
    con.execute("INSERT INTO unit VALUES ('main','__seederwall_proven_2230_test',"
                "'asm',100,1)")
    for wave, ts in (("w0", now - 7200), ("w1", now)):
        con.execute(
            "INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,installable) "
            "VALUES (?,?,?,0,90.0,1,0)", (wave, blocked, ts))
    con.execute("INSERT INTO best_candidate VALUES (?,?)", (blocked, "wallsha"))
    con.execute("INSERT INTO seeder_failure_memo VALUES (?,?,?,?)",
                (blocked, "wallsha|piece:4:0",
                 ".sdata2: candidate 16 B, not in retail  [SOURCE: needs a source "
                 "change whatever .text does]", now))

    assert CF.seeder_section_wall_units(con) == {blocked}

    def _shuffle(wave, unit):
        if unit == blocked:
            return b"\x00\x00\x00\x00"
        acc = 1
        for ch in wave + unit:
            acc = (acc * 131 + ord(ch)) & 0x7fffffff
        return acc.to_bytes(4, "big")

    def _no_stored(connection, units, wave, log=True, bag_walls=None):
        return []

    def _piece(connection, units, wave, log=True):
        return [sorted(informed)[0]]

    saved = (CF._ladder_saturated_units, CF._units_with_unchained_bodies,
             CF._wave_shuffle_key, CF.spendable_information_frontier_units,
             CF.stored_cell_lever_seed, CF.piece_lever_seed, CF._fixer_mtimes)
    CF._ladder_saturated_units = lambda con_: set(informed + [blocked])
    CF._units_with_unchained_bodies = lambda con_: set()
    CF._wave_shuffle_key = _shuffle
    CF.spendable_information_frontier_units = (
        lambda con_, last, remeasured: set(informed + [blocked]))
    CF.stored_cell_lever_seed = _no_stored
    CF.piece_lever_seed = _piece
    CF._fixer_mtimes = lambda: {"fake": 0.0}
    try:
        args = argparse.Namespace(
            status="all", class_=None, module=None, order="shuffled",
            wave="seederwall_2230", force=False, include_claimed=True, limit=10,
            no_reopen=True, plan=False, log_reopen=True)
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rows = CF.select_units(con, args)
        log = buf.getvalue()
    finally:
        (CF._ladder_saturated_units, CF._units_with_unchained_bodies,
         CF._wave_shuffle_key, CF.spendable_information_frontier_units,
         CF.stored_cell_lever_seed, CF.piece_lever_seed, CF._fixer_mtimes) = saved

    selected = {f"{r['module']}:{r['name']}" for r in rows}
    assert len(selected) == 10 and blocked not in selected, selected
    assert "proven source-section wall unit(s) deferred" in log, log[:500]
    # #2231: a factory body rewrite changes the sha1 but not the section declarations,
    # so the wall must still hold; only a lane installable body clears it.
    con.execute("UPDATE best_candidate SET sha1='newsha' WHERE unit=?", (blocked,))
    assert CF.seeder_section_wall_units(con) == {blocked}
    con.execute("INSERT INTO installable_handoff VALUES (?)", (blocked,))
    assert CF.seeder_section_wall_units(con) == set()
    con.close()


def check_fresh_seeder_wall_backfills_the_selected_cell():
    """#2232: a memo written BY this pass's seeder must not leave a dead sweep slot.

    auto239_234415 selected ten cells, then its piece seeder wrote four terminal
    SOURCE-section memos before the wave started.  The sweep paid 471.6 CPU-s running
    text-only levers on those cells for zero gains.  The final selected list must be
    re-gated after seeding and refilled from the already-gated pool.
    """
    import contextlib
    import io
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
        "CREATE TABLE candidate_wave(wave TEXT, units INT, installable INT, started REAL,"
        " finished REAL, cpu_s REAL)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, size_equal INT,"
        " ts REAL, size_cand INT, size_retail INT, post TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
        "CREATE TABLE installable_handoff(unit TEXT)",
        "CREATE TABLE best_candidate(unit TEXT, sha1 TEXT)",
        "CREATE TABLE seeder_failure_memo(key TEXT PRIMARY KEY, unit TEXT, seed TEXT,"
        " sig TEXT, ts REAL, detail TEXT)",
    ):
        con.execute(ddl)

    names = [f"__freshwall_{i}_2232_test" for i in range(12)]
    dooming = f"__freshwall_doom_2232_test"
    for name in names + [dooming]:
        full = f"main:{name}"
        con.execute("INSERT INTO unit VALUES ('main',?,'asm',100,1)", (name,))
        for wave, ts in (("w0", now - 7200), ("w1", now)):
            con.execute(
                "INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,installable) "
                "VALUES (?,?,?,0,90.0,1,0)", (wave, full, ts))
        con.execute("INSERT INTO candidate_wave VALUES (?,1,0,?,?,1.0)",
                    ("w1", now - 60, now))
    doomed = f"main:{dooming}"
    con.execute("INSERT INTO best_candidate VALUES (?,?)", (doomed, "doomsha"))
    assert CF.seeder_section_wall_units(con) == set()

    def _shuffle(wave, unit):
        if unit == doomed:
            return b"\x00\x00\x00\x00"
        acc = 1
        for ch in wave + unit:
            acc = (acc * 131 + ord(ch)) & 0x7fffffff
        return acc.to_bytes(4, "big")

    def _no_stored(connection, units, wave, log=True, bag_walls=None):
        return []

    def _piece_writes_memo(connection, units, wave, log=True):
        # Simulate the seeder's late verdict: it runs AFTER selection picked the cell.
        key = CF._seeder_memo_key(doomed, "doomsha|piece:4:0")
        CF._seeder_memo_put(connection, key, doomed, "doomsha|piece:4:0",
                            ".sdata2: candidate 16 B, not in retail  [SOURCE: needs a "
                            "source change whatever .text does]")
        return []

    saved = (CF._ladder_saturated_units, CF._units_with_unchained_bodies,
             CF._wave_shuffle_key, CF.spendable_information_frontier_units,
             CF.stored_cell_lever_seed, CF.piece_lever_seed, CF._fixer_mtimes)
    CF._ladder_saturated_units = lambda con_: {f"main:{n}" for n in names} | {doomed}
    CF._units_with_unchained_bodies = lambda con_: set()
    CF._wave_shuffle_key = _shuffle
    CF.spendable_information_frontier_units = (
        lambda con_, last, remeasured: {f"main:{n}" for n in names} | {doomed})
    CF.stored_cell_lever_seed = _no_stored
    CF.piece_lever_seed = _piece_writes_memo
    CF._fixer_mtimes = lambda: {"fake": 0.0}
    try:
        args = argparse.Namespace(
            status="all", class_=None, module=None, order="shuffled",
            wave="freshwall_2232", force=False, include_claimed=True, limit=10,
            no_reopen=True, plan=False, log_reopen=True)
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rows = CF.select_units(con, args)
        log = buf.getvalue()
    finally:
        (CF._ladder_saturated_units, CF._units_with_unchained_bodies,
         CF._wave_shuffle_key, CF.spendable_information_frontier_units,
         CF.stored_cell_lever_seed, CF.piece_lever_seed, CF._fixer_mtimes) = saved

    selected = {f"{r['module']}:{r['name']}" for r in rows}
    assert CF.seeder_section_wall_units(con) == {doomed}
    assert len(selected) == 10 and doomed not in selected, selected
    assert "cell(s) proved source-section walls by this pass's seeder replaced" in log, log[-600:]
    con.close()


def check_backfilled_cells_get_a_late_seeder_pass():
    """#2233: a cell replaced AFTER the dry seeders ran must still be seeded.

    auto240_082540 backfilled six cells at the end of selection; only two of the final
    ten cells had been offered to the piece seeder, and the sweep spent 1,990.87 CPU-s
    for zero gains.  The replacement cells must be sent through the same stored-cell /
    piece ladder before selection returns.
    """
    import contextlib
    import io
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
        "CREATE TABLE candidate_wave(wave TEXT, units INT, installable INT, started REAL,"
        " finished REAL, cpu_s REAL)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, size_equal INT,"
        " ts REAL, size_cand INT, size_retail INT, post TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
        "CREATE TABLE installable_handoff(unit TEXT)",
        "CREATE TABLE best_candidate(unit TEXT, sha1 TEXT)",
        "CREATE TABLE seeder_failure_memo(key TEXT PRIMARY KEY, unit TEXT, seed TEXT,"
        " sig TEXT, ts REAL, detail TEXT)",
    ):
        con.execute(ddl)

    names = [f"__lateseed_{i}_2233_test" for i in range(12)]
    dooming = "__lateseed_doom_2233_test"
    for name in names + [dooming]:
        full = f"main:{name}"
        con.execute("INSERT INTO unit VALUES ('main',?,'asm',100,1)", (name,))
        for wave, ts in (("w0", now - 7200), ("w1", now)):
            con.execute(
                "INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,installable) "
                "VALUES (?,?,?,0,90.0,1,0)", (wave, full, ts))
        con.execute("INSERT INTO candidate_wave VALUES (?,1,0,?,?,1.0)",
                    ("w1", now - 60, now))
    doomed = f"main:{dooming}"
    con.execute("INSERT INTO best_candidate VALUES (?,?)", (doomed, "doomsha"))
    assert CF.seeder_section_wall_units(con) == set()

    def _shuffle(wave, unit):
        if unit == doomed:
            return b"\x00\x00\x00\x00"
        acc = 1
        for ch in wave + unit:
            acc = (acc * 131 + ord(ch)) & 0x7fffffff
        return acc.to_bytes(4, "big")

    stored_calls: list[list[str]] = []
    piece_calls: list[list[str]] = []
    backfilled: set[str] = set()

    def _stored(connection, units, wave, log=True, bag_walls=None):
        stored_calls.append(list(units))
        return []

    def _piece(connection, units, wave, log=True):
        piece_calls.append(list(units))
        if len(piece_calls) == 1:
            # The first, pre-backfill seeder invocation proves the doomed cell dead.
            key = CF._seeder_memo_key(doomed, "doomsha|piece:4:0")
            CF._seeder_memo_put(connection, key, doomed, "doomsha|piece:4:0",
                                ".sdata2: candidate 16 B, not in retail  [SOURCE: needs a "
                                "source change whatever .text does]")
        return []

    _orig_backfill = CF.backfill_seeder_walls

    def _spy_backfill(out, rows, walls, skip, blocked):
        before = {f"{r['module']}:{r['name']}" for r in out}
        kept, doomed_cells = _orig_backfill(out, rows, walls, skip, blocked)
        backfilled.update(f"{r['module']}:{r['name']}" for r in kept
                          if f"{r['module']}:{r['name']}" not in before)
        return kept, doomed_cells

    saved = (CF._ladder_saturated_units, CF._units_with_unchained_bodies,
             CF._wave_shuffle_key, CF.spendable_information_frontier_units,
             CF.stored_cell_lever_seed, CF.piece_lever_seed, CF._fixer_mtimes,
             CF.backfill_seeder_walls)
    CF._ladder_saturated_units = lambda con_: {f"main:{n}" for n in names} | {doomed}
    CF._units_with_unchained_bodies = lambda con_: set()
    CF._wave_shuffle_key = _shuffle
    CF.spendable_information_frontier_units = (
        lambda con_, last, remeasured: {f"main:{n}" for n in names} | {doomed})
    CF.stored_cell_lever_seed = _stored
    CF.piece_lever_seed = _piece
    CF._fixer_mtimes = lambda: {"fake": 0.0}
    CF.backfill_seeder_walls = _spy_backfill
    try:
        args = argparse.Namespace(
            status="all", class_=None, module=None, order="shuffled",
            wave="lateseed_2233", force=False, include_claimed=True, limit=10,
            no_reopen=True, plan=False, log_reopen=True)
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rows = CF.select_units(con, args)
        log = buf.getvalue()
    finally:
        (CF._ladder_saturated_units, CF._units_with_unchained_bodies,
         CF._wave_shuffle_key, CF.spendable_information_frontier_units,
         CF.stored_cell_lever_seed, CF.piece_lever_seed, CF._fixer_mtimes,
         CF.backfill_seeder_walls) = saved

    selected = {f"{r['module']}:{r['name']}" for r in rows}
    assert len(selected) == 10 and doomed not in selected, selected
    assert len(backfilled) == 1, backfilled
    assert len(stored_calls) == 2 and len(piece_calls) == 2, (stored_calls, piece_calls)
    assert backfilled <= set(stored_calls[1]), (backfilled, stored_calls[1])
    assert backfilled <= set(piece_calls[1]), (backfilled, piece_calls[1])
    assert "received a fresh lever seeder body" not in log  # neither seeder published
    con.close()


def check_cadence_front_status_reports_exhaustion_in_one_query():
    """The 600 s snapshot must expose the exhaustion signal without bespoke SQL (defect 1601).

    auto138/141/143/144 all stopped on a 4-wave 0-net streak after the same front was drained,
    and every diagnosis needed hand-written SQL.  `front_status` puts unsearched-unit count,
    live dispatchable close cells and the text-exact handoff targets into each snapshot.  The
    live-cell helper is stubbed here: this pins the aggregation contract, not its internals.
    """
    import sqlite3 as _sq

    import cadence_check as CC
    import candidate_factory as CF

    con = _sq.connect(":memory:")
    con.row_factory = _sq.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT)",
        "CREATE TABLE candidate(unit TEXT, wave TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, size_equal INT)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
    ):
        con.execute(ddl)
    # Two open units, one matched; only one open unit has ever been searched.
    con.execute("INSERT INTO unit VALUES ('main','open_searched','asm')")
    con.execute("INSERT INTO unit VALUES ('main','open_unsearched','asm')")
    con.execute("INSERT INTO unit VALUES ('main','already_matched','matched')")
    con.execute("INSERT INTO candidate VALUES ('main:open_searched','w0',1.0)")
    # One open unit owns a text-exact sourced body -> a source-level handoff target.
    con.execute("INSERT INTO body_measure VALUES ('main:open_searched','abc',100.0,1)")
    con.execute("INSERT INTO w_cand_src VALUES ('main:open_searched','abc','void f(void){}')")

    saved = CF._live_close_cell_stats
    CF._live_close_cell_stats = lambda con, rows: {
        "main:open_searched": (3, 100.0)}
    try:
        st = CC.front_status(con)
    finally:
        CF._live_close_cell_stats = saved

    assert st["open_units"] == 2, st
    assert st["unsearched"] == 1, st
    assert st["close_units"] == 1, st
    assert st["dispatchable_close_cells"] == 3, st
    assert st["text_exact_open_units"] == ["main:open_searched"], st
    con.close()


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
    # The objective gate reads the cell's multiset/blocks/section_gap and the best candidate's
    # full tuple.  Keep the original nine positional INSERT values working with DEFAULTs, but
    # make the columns real so this test exercises the gate instead of its exception fallback.
    con.execute("CREATE TABLE body_measure(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT,"
                " post TEXT, seq_exact REAL, folded_exact REAL, size_equal INT, ts REAL,"
                " multiset_equal INT DEFAULT 0, blocks INT, section_gap INT DEFAULT 0)")
    con.execute("CREATE TABLE candidate(unit TEXT, sha1 TEXT, built INT, asm_block INT,"
                " path TEXT, size_equal INT DEFAULT 0, multiset_equal INT DEFAULT 0,"
                " seq_exact REAL DEFAULT -1, folded_exact REAL DEFAULT -1,"
                " residual_blocks INT, installable INT DEFAULT 0)")
    con.execute("CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)")
    for sha, seq in (("near", 98.5), ("far", 94.0)):
        con.execute("INSERT INTO body_measure(unit, sha1, compiler, flags, post, seq_exact,"
                    " folded_exact, size_equal, ts) VALUES (?, ?, 'GC/2.6', '-O4,p', '', ?, ?,"
                    " 1, 1)", ("main:__closeband_test", sha, seq, seq))
        con.execute("INSERT INTO w_cand_src VALUES (?, ?, 'int x;')",
                    ("main:__closeband_test", sha))
    saved = CS.advisory_connect
    CS.advisory_connect = lambda: con
    try:
        bodies = CS._closeable_bodies("main:__closeband_test", limit=2)
    finally:
        CS.advisory_connect = saved
    assert [b["sha1"] for b in bodies] == ["near"], bodies


def check_transplanted_bodies_are_renamed_and_compile_ready():
    """DEFECT #2273 (auto261_202740, 2026-12-04): the body-transplant materialisers were
    inert on both axes.

    The donor/twin/corpus bodies ended in the two characters backslash + `n` (`"\\\\n"`) and the
    donor rename used `r"\\\\b"`, a regex for a literal backslash.  The twin lookup also
    hardcoded `src/GF7E01/<name>.c`, so a `.cp` donor (160 of 205 `twin_proof` donors) never
    resolved at all.  Measured with the real compiler:
      * m4:fn_8_1CA14 twin body from m4:fn_8_1B42C: as written built=False ("Error:" at the
        final `}` line); renamed + real newline built=True [0,0,51.93,71.22].
      * main:auto_fn_800ED048_text body_corpus body: as written built=False; real newline
        built=True [1,0,18.02,41.28].
    """
    import body_corpus
    import cand_search as CS
    import twin_proof

    fixture = CS.ROOT / "scratch" / "tmp" / "tests" / "transplant2273"
    fixture.mkdir(parents=True, exist_ok=True)
    donor_src = fixture / "donor_one.cp"
    donor_src.write_text("void donor_one(void) { return; }\n")

    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE unit(module TEXT, name TEXT, status TEXT, c_path TEXT)")
    con.execute("INSERT INTO unit VALUES ('m4','donor_one','matched',?)",
                (str(donor_src),))

    # The census path is authoritative; a `.cp` donor must resolve even though the old
    # lookup only ever tried `src/GF7E01/<name>.c`.
    got, text = CS._donor_source(con, "m4:donor_one")
    assert got == donor_src, (got, donor_src)
    assert "donor_one" in text
    assert CS._donor_source(con, "m4:absent") == (None, "")
    # The rename is a real word-boundary substitution, not a literal-backslash regex.
    assert (CS._rename_body(text, "donor_one", "target_one")
            == "void target_one(void) { return; }\n")

    written: dict[str, str] = {}

    def fake_write(wave, module, name, body, suffix):
        p = fixture / f"{name}{suffix}"
        p.write_text(body)
        written[name] = body
        return p

    saved = (CS.advisory_connect, CS._stored_sources, CS._twin_source, CS._write,
             CS._corpus_bodies)
    saved_tp = twin_proof.donors_for
    saved_bc = body_corpus.corpus_for
    CS.advisory_connect = _reusable_connect(con)
    CS._stored_sources = lambda u: []
    CS._twin_source = lambda *a: None
    CS._write = fake_write
    CS._corpus_bodies = lambda *a, **k: []
    twin_proof.donors_for = lambda c, u: ["m4:donor_one"]
    body_corpus.corpus_for = lambda c, u, limit=8: [
        {"sha1": "beef", "path": str(donor_src), "compiler": "GC/2.6",
         "flags": "-O4,p"}]
    try:
        bodies = CS.acquire("m4:target_one", "__test2273")
    finally:
        (CS.advisory_connect, CS._stored_sources, CS._twin_source, CS._write,
         CS._corpus_bodies) = saved
        twin_proof.donors_for = saved_tp
        body_corpus.corpus_for = saved_bc

    twin = [b for b in bodies if b["kind"] == "twin"]
    assert twin, bodies
    assert twin[0]["suffix"] == ".cp", twin[0]["suffix"]
    assert twin[0]["text"] == "void target_one(void) { return; }\n", twin[0]["text"]
    corpus = [b for b in bodies if b["kind"] == "corpus"]
    assert corpus, bodies
    for body in bodies:
        # A literal `\\n` tail is a stray backslash to the compiler, and a recorded sha
        # that does not hash the written text makes the memo miss its own body.
        assert body["text"].endswith("\n") and not body["text"].endswith("\\n"), repr(
            body["text"][-8:])
        assert body["sha1"] == CS._sha(body["text"]), body["kind"]


def _reusable_connect(con):
    """advisory_connect() is called once per close query and closes its connection each time.

    An in-memory fixture cannot survive that close, so hand out a no-close proxy for the few
    cases that call _closeable_bodies twice (gate on / gate off).  Production still gets a
    fresh connection from the real advisory_connect.
    """
    class _NoClose:
        def execute(self, *args, **kwargs):
            return con.execute(*args, **kwargs)

        def close(self):
            pass

    return lambda: _NoClose()


def check_close_only_improving_cells_are_dispatched():
    """A close cell that still beats the stored best must stay dispatchable (auto142).

    The auto141 failure was NOT dispatch: close ran in all four waves.  It was spending every
    recompile on cells whose measured tuple was already matched or beaten by the unit's stored
    candidate.  This case pins the positive half of the new gate before the negative half.
    """
    import cand_search as CS

    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE body_measure(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT,"
                " post TEXT, seq_exact REAL, folded_exact REAL, size_equal INT, ts REAL,"
                " multiset_equal INT, blocks INT, section_gap INT)")
    con.execute("CREATE TABLE candidate(unit TEXT, sha1 TEXT, built INT, asm_block INT,"
                " path TEXT, size_equal INT, multiset_equal INT, seq_exact REAL,"
                " folded_exact REAL, residual_blocks INT, installable INT)")
    con.execute("CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)")
    unit = "main:__closeimprove_test"
    con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?,?,?,?,?)",
                (unit, "better", "GC/2.6", "-O4,p", "", 98.5, 98.5, 1, 1, 1, 0, 0))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?)", (unit, "better", "int x;"))
    con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                (unit, "oldbest", 1, 0, "", 1, 1, 85.0, 85.0, 5, 0))
    saved = CS.advisory_connect
    CS.advisory_connect = _reusable_connect(con)
    try:
        assert [b["sha1"] for b in CS._closeable_bodies(unit)] == ["better"]
        saved_gate = CS.CLOSE_ONLY_IMPROVING
        try:
            CS.CLOSE_ONLY_IMPROVING = False
            assert [b["sha1"] for b in CS._closeable_bodies(unit)] == ["better"]
        finally:
            CS.CLOSE_ONLY_IMPROVING = saved_gate
    finally:
        CS.advisory_connect = saved


def check_close_dominated_and_equal_cells_are_skipped():
    """158 live cells, 0 could improve the tuple: equal/dominated cells must not be compiled.

    Measured after auto141 stopped (2026-11-21, defect 1594): 54 units / 158 cells; 112 equal
    to the stored best seq, 46 dominated, 0 with higher folded_exact.  The sole exception is a
    text-exact cell on a unit with no installable row - all 24 historical closes with
    improved=0 had objective [1,1,100,100,0,0] and needed the close stage's tail ladder.
    """
    import cand_search as CS

    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE body_measure(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT,"
                " post TEXT, seq_exact REAL, folded_exact REAL, size_equal INT, ts REAL,"
                " multiset_equal INT, blocks INT, section_gap INT)")
    con.execute("CREATE TABLE candidate(unit TEXT, sha1 TEXT, built INT, asm_block INT,"
                " path TEXT, size_equal INT, multiset_equal INT, seq_exact REAL,"
                " folded_exact REAL, residual_blocks INT, installable INT)")
    con.execute("CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)")

    def put(unit, sha, seq, folded, blocks=0, installable=0):
        con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?,?,?,?,?)",
                    (unit, sha, "GC/2.6", "-O4,p", "", seq, folded, 1, 1, 1, blocks, 0))
        con.execute("INSERT INTO w_cand_src VALUES (?,?,?)", (unit, sha, "int x;"))
        con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                    (unit, "best-" + sha, 1, 0, "", 1, 1, seq, folded, blocks, installable))

    gate = "main:__closegate_test"
    put(gate, "dominated", 95.5, 95.5, blocks=9)
    put(gate, "equal", 98.5, 90.0)
    put(gate, "exact_equal", 98.5, 98.5)
    tail = "main:__closetail_test"
    put(tail, "tail", 100.0, 100.0)
    installed = "main:__closeinstalled_test"
    put(installed, "installed_tail", 100.0, 100.0, installable=1)
    saved = CS.advisory_connect
    CS.advisory_connect = _reusable_connect(con)
    try:
        assert CS._closeable_bodies(gate) == [], \
            "equal/dominated cells must not cost another recompile"
        assert [b["sha1"] for b in CS._closeable_bodies(tail)] == ["tail"], \
            "text-exact cells on uninstalled units own the only packaging path"
        assert CS._closeable_bodies(installed) == [], \
            "a unit that already has an installable row does not need tail repair"
        saved_gate = CS.CLOSE_ONLY_IMPROVING
        try:
            CS.CLOSE_ONLY_IMPROVING = False
            assert {b["sha1"] for b in CS._closeable_bodies(gate)} == {
                "dominated", "equal", "exact_equal"}, \
                "A/B: the old ungated behaviour must still return every cell"
        finally:
            CS.CLOSE_ONLY_IMPROVING = saved_gate
    finally:
        CS.advisory_connect = saved


def check_close_window_ranks_score_before_chain_cost():
    """The pre-gate LIMIT must hold high-score cells, not the cheapest no-chain ones (1599).

    Measured on auto142 (2026-11-21): with SFA_CLOSE_MIN_SEQ=70 the 12-row window for
    main:fn_80174A94 was twelve 77.48 no-chain cells and its seven 100.0 cells were never
    seen, so it owned 0 dispatchable close cells; at 95 the WHERE removed the 77.48 rows
    and all seven survived.  mb01b:fn_15_2570 showed 12x 86.x -> 0 versus 95.99 -> 4.
    Lowering the ladder therefore SHRANK the front and helped cause a 4-wave 0-net streak.
    A lower threshold must be a superset of a higher one, not a subset.
    """
    import cand_search as CS

    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE body_measure(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT,"
                " post TEXT, seq_exact REAL, folded_exact REAL, size_equal INT, ts REAL,"
                " multiset_equal INT, blocks INT, section_gap INT)")
    con.execute("CREATE TABLE candidate(unit TEXT, sha1 TEXT, built INT, asm_block INT,"
                " path TEXT, size_equal INT, multiset_equal INT, seq_exact REAL,"
                " folded_exact REAL, residual_blocks INT, installable INT)")
    con.execute("CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)")
    unit = "main:__closewindow_test"
    con.execute("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                (unit, "best", 1, 0, "", 1, 1, 80.0, 80.0, 0, 0))
    # Fifteen no-chain cells at 70, all dominated by the stored 80 best.  The old
    # `(post<>'')` order filled the whole 12-row window with these before the gate ran.
    for i in range(15):
        sha = f"filler{i}"
        con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?,?,?,?,?)",
                    (unit, sha, "GC/2.6", "-O4,p", "", 70.0, 70.0, 1, float(i), 1, 0, 0))
        con.execute("INSERT INTO w_cand_src VALUES (?,?,?)", (unit, sha, "int x;"))
    # Two improving cells that need a chain: mid is inside only the >=70 gate, high is in both.
    for sha, seq in (("mid", 85.0), ("high", 100.0)):
        con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?,?,?,?,?)",
                    (unit, sha, "GC/2.6", "-O4,p", "chain", seq, seq, 1, 1.0, 1, 0, 0))
        con.execute("INSERT INTO w_cand_src VALUES (?,?,?)", (unit, sha, "int x;"))
    saved = (CS.advisory_connect, CS.CLOSE_MIN_SEQ, CS.CLOSE_ONLY_IMPROVING)
    CS.advisory_connect = _reusable_connect(con)
    CS.CLOSE_ONLY_IMPROVING = True
    try:
        CS.CLOSE_MIN_SEQ = 70.0
        at70 = {b["sha1"] for b in CS._closeable_bodies(unit, limit=4)}
        CS.CLOSE_MIN_SEQ = 95.0
        at95 = {b["sha1"] for b in CS._closeable_bodies(unit, limit=4)}
    finally:
        (CS.advisory_connect, CS.CLOSE_MIN_SEQ, CS.CLOSE_ONLY_IMPROVING) = saved
    assert "high" in at70 and "mid" in at70, at70
    assert at95 == {"high"}, at95
    assert at95 <= at70, (at70, at95)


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
    con2.execute("CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)")
    con2.execute("CREATE TABLE candidate(unit TEXT, sha1 TEXT, path TEXT, "
                 "built INT, asm_block INT)")
    con2.execute("INSERT INTO body_measure VALUES('m:flat','a',100,100,'')")
    con2.execute("INSERT INTO body_measure VALUES('m:climbing','b',100,100,'all+close')")
    # DEFECT #1907: only the source-backed unchained body is a spendable experiment.
    con2.execute("INSERT INTO w_cand_src VALUES('m:flat','a','int x;')")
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


def check_shuffled_order_is_wave_seeded():
    """Operator requirement 2026-11-28: 50 shuffled units per pass, not a fixed sample.

    `--order sample` repeats the same pseudo-random order on every wave; the freshness
    window changes the slice but does not reshuffle it.  `_order_by_shuffle` must be stable
    for a wave (so a resumed pass keeps its order) and different for the next wave.
    """
    import candidate_factory as CF

    rows = [{"module": "main", "name": f"u{i:03d}"} for i in range(50)]
    a = [r["name"] for r in CF._order_by_shuffle(None, rows, "auto187_175150")]
    again = [r["name"] for r in CF._order_by_shuffle(None, rows, "auto187_175150")]
    b = [r["name"] for r in CF._order_by_shuffle(None, rows, "auto187_180000")]
    assert a == again
    assert a != b
    assert len(set(a)) == 50
    src = (ROOT / "tools" / "candidate_factory.py").read_text()
    start = src.index('ap.add_argument("--order", default="size-asc"')
    end = src.index("ap.add_argument", start + 1)
    assert '"shuffled"' in src[start:end]
    assert 'args.order != "sample" and not explicit' in src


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
    # auto147_132246 (2026-11-24): a body-tuple-only fallback swept 50 zero-cell units for
    # 678.4s wall / 4507.92 CPU-s / 2090 compiles and gained nothing while 10 open units
    # owned live 100% close cells.  A live cell must outrank the better body tuple.
    saved_stats = CF._live_close_cell_stats
    try:
        CF._live_close_cell_stats = lambda con_, rows_: {"main:far": (1, 100.0)}
        out = CF._order_by_probability(con, rows)
        assert out[0]["name"] == "far", out
    finally:
        CF._live_close_cell_stats = saved_stats
    # A FRESH snapshot is evidence and wins: p_install says `far`, so `far` goes first.
    con.execute("UPDATE smart_loop_unit_state SET updated=?",
                (__import__("time").time(),))
    out = CF._order_by_probability(con, rows)
    assert out[0]["name"] == "far", out
    src = (ROOT / "tools" / "candidate_factory.py").read_text()
    assert "_order_by_close_from(con, rows, _order_by_body_score" in src, \
        "the stale p fallback must spend live close cells before the body-tuple tail"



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


def check_corpus_window_regression_stop():
    """#2234/#2235: three below-incumbent, no-take chains must end the donor window.

    auto241_085820 paid 1,173.5 CPU-s for 62 corpus chains and got 0 installable bodies.
    The identical-objective guard cannot stop donors that regress by different amounts
    (86.23 -> 67.66 / 68.26 / 85.03).  auto242_092626 showed the one-point margin left
    shallow regressions alive (42.21 -> 41.68 / 41.51 / 42.03, nine chains each).  A
    strict below-incumbent streak stops both; an equal or improving result stays alive.
    """
    import cand_search as CS

    def row(seq, incumbent, took=False, obj=(1, 0, 0.0, 0.0)):
        return (obj, took, seq, incumbent)

    regressed = [row(88.0, 90.43), row(87.5, 90.43), row(86.0, 90.43)]
    assert not CS.corpus_window_regressed(regressed[:2], 3)
    assert CS.corpus_window_regressed(regressed, 3)
    # #2235: shallow but strictly worse results also stop the window.
    shallow = [row(41.68, 42.21), row(41.51, 42.21), row(42.03, 42.21)]
    assert CS.corpus_window_regressed(shallow, 3)
    # One take in the tail keeps the window alive: a chain state actually changed.
    assert not CS.corpus_window_regressed(regressed[:2] + [row(86.0, 90.43, True)], 3)
    # A genuine tie or an improvement resets the streak.
    assert not CS.corpus_window_regressed([row(90.43, 90.43)] * 4, 3)
    assert not CS.corpus_window_regressed([row(90.17, 90.43), row(91.0, 90.43),
                                           row(89.0, 90.43)], 3)
    # The old, weaker guard is still available when a caller asks for it explicitly.
    assert not CS.corpus_window_regressed(shallow, 3, margin=1.0)
    assert not CS.corpus_window_regressed(regressed * 2, 0), "0 disables the stop"
    # The legacy identical-objective predicate still accepts 4-field rows.
    t = (1, 0, 87.64, 87.64)
    assert CS.corpus_window_converged([(t, False, 80.0, 90.0)] * 3, 3)
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "corpus_window_regressed(_corpus_seen)" in src


def check_corpus_window_chain_cap():
    """#2236: cap a donor window at five chains even when every chain takes a gain.

    auto243_101202 worked all 87 eligible open units and stayed dry: the post stage paid
    7,056.6 CPU-s for 409 corpus chains and found zero installable bodies.  The #2234/#2235
    streak guards only fire on no-take runs, so a window that takes a micro gain mid-run
    reset them and kept paying ~17-25 s per donor.  Replaying all 13,920 corpus-chain rows:
    cap=5 saves 70,266 CPU-s with zero installable bodies lost; cap=4 loses one.
    """
    import re
    import cand_search as CS
    import handlers.protofast as PF

    orig = {}
    orig_pf = {}

    def save(name):
        orig[name] = getattr(CS, name, None)

    def restore():
        for k, v in orig.items():
            setattr(CS, k, v)
        for k, v in orig_pf.items():
            setattr(PF, k, v)

    def fake_measure(unit, src, compiler=None, flags=None, post="", reuse=True):
        s = str(src)
        m = re.search(r"cf_stored_(\d+)\.c", s)
        # Every stored donor is a strict improvement over the last one, so neither
        # streak guard can fire and the hard cap is the only possible stop.
        seq = 95.0 + float(m.group(1)) if m else 50.0
        return {"built": True, "size_equal": True, "multiset_equal": True,
                "seq_exact": seq, "folded_exact": seq, "residual_blocks": 30,
                "src": s, "src_sha1": "cfstored" if m else "cfprimary",
                "compiler": compiler or "GC/2.6", "flags": flags or "-O4,p",
                "post": post or "", "installable": False, "not_installable": [],
                "size": {"cand": 100, "retail": 100}}

    class _FakeCur:
        def fetchone(self):
            return None

        def fetchall(self):
            return []

    class _FakeCon:
        def execute(self, *a, **k):
            return _FakeCur()

        def close(self):
            pass

    def run_with_cap(cap):
        calls = []

        def fake_chain(unit, src, fixes=None, order="canonical",
                       compiler=None, flags=None, **kw):
            if "cf_stored_" in str(src):
                calls.append(str(src))
            return {"after_ok": False, "command": "noop", "after_pct": 95.0}

        bodies = [{"sha1": f"cfstored{i:08d}", "path": f"/scratch/tmp/cf_stored_{i}.c",
                   "compiler": "GC/2.6", "flags": "-O4,p", "src": "s\n"}
                  for i in range(9)]
        for n in ("resolve_unit", "acquire", "measure", "best_for", "prior_cells",
                  "_prior_best_body", "_closeable_bodies", "inputs_epoch",
                  "claimed_by_lane", "_tu_cluster", "pairing_oracle_held",
                  "advisory_connect", "_corpus_bodies", "compiler_ladder",
                  "flag_ladder", "compiler_installed", "post_chain",
                  "memoised_post_chain", "_structurally_near",
                  "CORPUS_WINDOW_MAX_CHAINS"):
            save(n)
        orig_pf["post_chain"] = getattr(PF, "post_chain", None)
        try:
            CS.CORPUS_WINDOW_MAX_CHAINS = cap
            CS.resolve_unit = lambda u: {"module": "main", "unit": "fn_cap",
                                         "row": {"status": "asm"}}
            CS.acquire = lambda u, w: [{"kind": "stored", "sha1": "cfprimary",
                                        "path": "/scratch/tmp/cf_primary.c",
                                        "text": "p\n", "suffix": ".c",
                                        "compiler": "GC/2.6", "flags": "-O4,p"}]
            CS.measure = fake_measure
            CS.best_for = lambda *a, **k: None
            CS.prior_cells = lambda *a, **k: set()
            CS._prior_best_body = lambda *a, **k: None
            CS._closeable_bodies = lambda *a, **k: []
            CS.inputs_epoch = lambda *a, **k: "ep"
            CS.claimed_by_lane = lambda *a, **k: ""
            CS._tu_cluster = lambda *a, **k: None
            CS.pairing_oracle_held = lambda *a, **k: None
            CS.advisory_connect = lambda: _FakeCon()
            CS._corpus_bodies = lambda *a, **k: bodies
            CS.compiler_ladder = lambda *a, **k: []
            CS.flag_ladder = lambda *a, **k: []
            CS.compiler_installed = lambda c: True
            CS._structurally_near = lambda row: False
            PF.post_chain = fake_chain
            out = CS.run_unit("main:fn_cap", wave="w", budget_s=60, deep=False,
                              rounds=1, stages=["post"])
        finally:
            restore()
        return calls, out

    calls, out = run_with_cap(5)
    corpus = [r for r in (out.get("ledger") or [])
              if str(r.get("strategy") or "").startswith("corpus-chain:")]
    # run_unit can re-chain the winning body after the window closes, so count distinct
    # donors, not raw calls: those extra calls all reuse the final donor.
    assert len({c for c in calls}) == 5, ("a window that keeps taking must still "
                                          f"stop at five donors: {calls}")
    assert len(corpus) == 5, corpus
    assert all(r.get("improved") for r in corpus), corpus
    unlimited, _ = run_with_cap(0)
    assert len({c for c in unlimited}) == 9, \
        f"SFA_CORPUS_WINDOW_CHAINS=0 must restore the old window: {unlimited}"
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "CORPUS_WINDOW_MAX_CHAINS <= len(_corpus_seen)" in src, \
        "the cap must be enforced at the donor loop, not only in the constant"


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
    """SUPERSEDED by #2243 (2026-12-01): the climb is ON, at the measured >=95 floor.

    The 2026-11-20 disable was measured against the OLD 80 floor: "138 climbs since auto56,
    0 improved" is the 85-95 band, which the band table in cand_search.py prices at 352
    trials / 0 installs, while every one of the climb's 5 installs came from a >=95 body.
    The kill switch still exists and must remove the lever from BOTH the post-stage budget
    reservation and the dispatch - one flag, no half-disable.  The default policy and the
    clock are covered by check_word_climb_is_on_by_default_and_priced_once.
    """
    import cand_search as CS

    assert CS.word_climb_enabled("0") is False
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "wc_pending = (WORD_CLIMB_ENABLED and word_climb_eligible" in src, \
        "the post-stage budget reservation must respect the kill switch"
    assert "_climb_here = (WORD_CLIMB_ENABLED" in src, \
        "the climb dispatch must respect the same kill switch"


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


def check_source_only_packaging_block_survives_fixer_registry_bumps():
    """DEFECT #1759: a SOURCE-tagged section mismatch must memoize across post_chain_sig.

    auto147_105329 spent 171.6 s + 116.9 s on two close tails whose own verdict said a
    section's byte count needs a source change.  The ordinary close_tail memo reopened
    each time a strategy was registered (1795532831 -> 1795535940 -> 1795536537).
    """
    import cand_search as CS

    src = (".init: candidate 168 B, retail 192 B  "
           "[SOURCE: needs a source change whatever .text does]")
    row = {"size_equal": 1, "seq_exact": 100.0, "src_sha1": "9bc5c738",
           "compiler": "GC/2.6", "not_installable": [src, "symbol table differs"]}
    assert CS.source_only_packaging_block(row) is True, row
    assert CS.source_only_packaging_block({**row, "not_installable": [
        ".sbss: candidate 64 B, not in retail  "
        "[DOWNSTREAM: resolves once .text is byte-exact]"]}) is False
    assert CS.source_only_packaging_block({**row, "seq_exact": 95.0}) is False
    assert CS.source_only_packaging_block({**row, "size_equal": 0}) is False

    # DEFECT #1786: unit_sections omits the tags entirely once .text is byte-exact.
    # The two surviving 100/100 cells in auto149_151754 are these untagged forms, and they
    # burned 65.4 + 27.8 CPU-s with zero installs.  A missing/extra section on a text-exact
    # body is terminal; a DOWNSTREAM-tagged one is not.
    untagged = {"size_equal": 1, "seq_exact": 100.0, "src_sha1": "0bbd666a",
                "compiler": "GC/2.0p1", "not_installable": [
                    ".sbss: candidate 64 B, not in retail",
                    "extra section(s) ['.sbss']"]}
    assert CS.terminal_section_wall(untagged) is True, untagged
    assert CS.source_only_packaging_block(untagged) is True, untagged
    assert ".sbss: candidate 64 B, not in retail" in CS.source_wall_reason(untagged)
    assert CS.terminal_section_wall({**untagged, "seq_exact": 95.0}) is False
    assert CS.terminal_section_wall({**untagged, "not_installable": [
        ".sbss: candidate 64 B, not in retail  "
        "[DOWNSTREAM: resolves once .text is byte-exact]"]}) is False

    unit = "main:__init_data"
    key = CS.source_block_key(unit, row)
    untagged_key = CS.source_block_key("main:auto_fn_80039250_text", untagged)
    ordinary = CS.lever_failure_key(unit, "close_tail", "sig")
    saved = CS.post_chain_sig
    try:
        CS.post_chain_sig = lambda: "a-fresh-fixer-registry"
        assert CS.source_block_key(unit, row) == key, "a new fixer reopened a source block"
        assert CS.source_block_key("main:auto_fn_80039250_text", untagged) == untagged_key
        assert CS.lever_failure_key(unit, "close_tail", "sig") != ordinary
    finally:
        CS.post_chain_sig = saved
    assert CS.source_block_key(unit, {**row, "src_sha1": "different-body"}) != key


def check_cycle_fallback_never_resweeps_installable_handoffs():
    """DEFECT #1827: the CYCLE must inherit the primary loop's handoff filter.

    auto154 passes 4/6/8/9 re-swept 36 units that had been installable since auto147/auto153
    (worker reported 12 new installables, supervisor netted 0) for >337 s.  `select_units()`
    dropped `handed_off` in the primary `out` loop but rebuilt `base` without it once `out`
    was empty, and the newer-ledger-evidence pool then ranked exactly those closed cells.
    """
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT,"
                " functions INT)")
    con.execute("CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT,"
                " installable INT DEFAULT 0, asm_block INT DEFAULT 0)")
    con.execute("CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL,"
                " size_equal INT, ts REAL)")
    con.execute("CREATE TABLE installable_handoff(unit TEXT, ts REAL, reason TEXT)")
    # DEFECT #1912: an older body re-measurement is bookkeeping, not a lever.  The
    # newer-ledger-evidence pool now needs SPENDABLE evidence; a lane finding is the
    # fixture for that (this test is about #1827's handoff filter, not about frontier
    # provenance, which check_spendable_frontier_requires_unspent_evidence covers).
    con.execute("CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL, topic TEXT,"
                " author TEXT, source TEXT)")
    for name in ("__handoff_cycle_test", "__open_cycle_test"):
        full = f"main:{name}"
        con.execute("INSERT INTO unit VALUES ('main', ?, 'asm', 100, 1)", (name,))
        con.execute("INSERT INTO candidate VALUES ('oldwave', ?, ?, 0, 0, 0)",
                    (full, now - 120))
        # Both units have newer ledger evidence, so both are in the cycle pool.
        con.execute("INSERT INTO body_measure VALUES (?, 'aaa111', 70.0, 0, ?)",
                    (full, now - 60))
        con.execute("INSERT INTO finding_unit VALUES ('main', ?, ?, 'lane_close',"
                    " 'laneX', '')", (name, now - 60))
    con.execute("INSERT INTO installable_handoff VALUES (?, ?, 'installable')",
                ("main:__handoff_cycle_test", now - 30))

    args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                              wave="handoff_cycle_wave", force=False, include_claimed=True,
                              limit=0, no_reopen=True)
    names = [r["name"] for r in CF.select_units(con, args)]
    assert "__open_cycle_test" in names, names
    assert "__handoff_cycle_test" not in names, names

    # DEFECT #2270: --force is NOT the override any more.  factory_loop --no-window
    # forwards --force on every pass, so a forced sweep is the everyday whole-corpus pass
    # and must keep the handoff filter; the explicit --units list is the operator decision.
    args.force = True
    assert "__handoff_cycle_test" not in [r["name"] for r in CF.select_units(con, args)]
    args.units = ["main:__handoff_cycle_test"]
    assert "__handoff_cycle_test" in [r["name"] for r in CF.select_units(con, args)]


def check_later_zero_row_does_not_unmask_a_solved_unit():
    """DEFECT #2198: a byte-exact body stays solved after a later memo skip.

    auto202_181808 selected two units whose best rows were 100%%/size_equal=1 and
    installable=0 (main:auto_fn_80030144_text, main:auto_fn_8010B99C_text).  Both owned an
    earlier non-asm installable body; a subsequent memo-suppressed `installable=0`
    re-measurement became the newest row and the latest-row-only `handed_off` filter let
    them back into the 50-unit wave.  The faster body must not un-solve the unit.
    """
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT,"
                " functions INT)")
    con.execute("CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT,"
                " installable INT DEFAULT 0, asm_block INT DEFAULT 0)")
    con.execute("CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL,"
                " size_equal INT, ts REAL)")
    con.execute("CREATE TABLE installable_handoff(unit TEXT, ts REAL, reason TEXT)")
    con.execute("CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL, topic TEXT,"
                " author TEXT, source TEXT)")
    solved = "main:__masked_solved_test"
    open_unit = "main:__masked_open_test"
    for full in (solved, open_unit):
        name = full.split(":", 1)[1]
        con.execute("INSERT INTO unit VALUES ('main', ?, 'asm', 100, 1)", (name,))
        con.execute("INSERT INTO candidate VALUES ('oldwave', ?, ?, 0, 0, 0)",
                    (full, now - 400))
        con.execute("INSERT INTO body_measure VALUES (?, 'aaa111', 70.0, 0, ?)",
                    (full, now - 300))
        con.execute("INSERT INTO finding_unit VALUES ('main', ?, ?, 'lane_close',"
                    " 'laneX', '')", (name, now - 300))
    # The installable body is old and stale=1; the later row carries the same sha1 but
    # skipped the install predicate on a memo hit, so it is NOT an invalidation.
    con.execute("INSERT INTO candidate VALUES ('seederwave', ?, ?, 1, 1, 0)",
                (solved, now - 200))
    con.execute("INSERT INTO candidate VALUES ('mainwave', ?, ?, 0, 0, 0)",
                (solved, now - 100))

    args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                              wave="masked_wave", force=False, include_claimed=True,
                              limit=0, no_reopen=True)
    names = [r["name"] for r in CF.select_units(con, args)]
    assert "__masked_open_test" in names, names
    assert "__masked_solved_test" not in names, names

    args.force = True
    assert "__masked_solved_test" not in [r["name"] for r in CF.select_units(con, args)]
    # DEFECT #2270: only an explicit request may re-verify a solved cell.
    args.units = [solved]
    assert "__masked_solved_test" in [r["name"] for r in CF.select_units(con, args)]


def check_source_wall_short_circuits_the_pre_close_ladder():
    """DEFECT #1782: a memoized SOURCE section wall must stop the whole ladder.

    auto148_142906 spent 3726.38 CPU-s / 3947 compiles for 0 gains after the close stage
    had already memoized that main:__init_data's 168B vs 192B .init mismatch needs a source
    edit.  The memo was consulted ONLY inside `close`, so acquire/lift/cpp/recipe/flags/
    spell/shape re-measured the same walled body every wave: 12754 tries, 9668 SOURCE
    verdicts and 11022 CPU-s on that one unit with zero installs.  No pre-close lever can
    change a section byte count, so the run must stop at the wall and name the source edit.
    """
    import cand_search as CS
    import handlers.permute as HP

    src = (".init: candidate 168 B, retail 192 B  "
           "[SOURCE: needs a source change whatever .text does]")
    orig = {}

    def save(name):
        orig[name] = getattr(CS, name, None)

    def restore():
        for k, v in orig.items():
            setattr(CS, k, v)

    calls = []

    def fake_acquire(unit, wave):
        return [{"kind": "stored", "sha1": "walled111", "path": "/tmp/cf_walled.c",
                 "text": "int x;\n", "suffix": ".c", "compiler": "GC/2.6",
                 "flags": "-O4,p"}]

    def fake_measure(unit, src_path, compiler=None, flags=None, post="", reuse=True):
        return {"built": True, "size_equal": True, "multiset_equal": True,
                "seq_exact": 100.0, "folded_exact": 100.0, "residual_blocks": 0,
                "src": str(src_path), "src_sha1": "walled111",
                "compiler": compiler or "GC/2.6", "flags": flags or "-O4,p",
                "post": post or "", "installable": False,
                "not_installable": [src], "size": {"cand": 168, "retail": 192}}

    def fake_permute_run(unit, s, strategies=None, budget=0, jobs=1, **kw):
        calls.append(("run", str(s)))
        return {"results": []}

    def fake_permute_spell(unit, s, budget=0, jobs=1, **kw):
        calls.append(("spell", str(s)))
        return {"results": []}

    post_calls = []
    for key in ("resolve_unit", "acquire", "measure", "source_blocked_close",
                "claimed_by_lane", "_prior_best_body", "_closeable_bodies",
                "_tu_cluster", "inputs_epoch", "advisory_connect",
                "pairing_oracle_held", "memoised_post_chain"):
        save(key)
    hp_run, hp_spell = HP.permute_run, HP.permute_spell
    try:
        CS.resolve_unit = lambda u: {"module": "main", "unit": "fn_walled",
                                     "row": {"status": "asm"}}
        CS.acquire = fake_acquire
        CS.measure = fake_measure
        CS.source_blocked_close = lambda unit, row: True
        CS.claimed_by_lane = lambda *a, **k: ""
        CS._prior_best_body = lambda unit: None
        CS._closeable_bodies = lambda unit: []
        CS._tu_cluster = lambda unit: None
        CS.inputs_epoch = lambda *a, **k: "epoch"
        CS.advisory_connect = lambda: (_ for _ in ()).throw(Exception("no db"))
        CS.pairing_oracle_held = lambda *a, **k: None
        CS.memoised_post_chain = lambda chain, hits: (post_calls.append("post") or chain)
        HP.permute_run = fake_permute_run
        HP.permute_spell = fake_permute_spell
        out = CS.run_unit("main:fn_walled", wave="w", budget_s=60, deep=True,
                          rounds=1, shape_budget=8, spell_budget=4,
                          skip_stages=["climb", "word_climb", "anneal", "close"])
    finally:
        HP.permute_run, HP.permute_spell = hp_run, hp_spell
        restore()

    assert calls == [], f"the memoized source wall still ran the pre-close ladder: {calls}"
    assert post_calls == [], f"the post stage ran a chain on a source-walled body: {post_calls}"
    wall = [r for r in (out.get("ledger") or []) if r.get("strategy") == "source-wall"]
    assert len(wall) == 1, out.get("ledger")
    assert wall[0]["stage"] == "close" and src in wall[0]["verdict"], wall
    lever = out.get("next_lever") or ""
    assert "SOURCE-LEVEL SECTION WALL" in lever, lever
    assert "168 B, retail 192 B" in lever, lever


def check_untagged_extra_section_wall_short_circuits_the_ladder():
    """DEFECT #1786: a text-exact body with an untagged extra section is terminal too.

    auto149_151754: main:auto_fn_80039250_text (100/100, '.sbss: candidate 64 B, not in
    retail; extra section(s) [.sbss]') burned 29 tries / 65.4 CPU-s and
    main:auto_fn_8004227C_text ('.sbss2: candidate 8 B, not in retail') 29 tries / 27.8
    CPU-s, zero installs.  unit_sections.py omits the SOURCE tag when .text is byte-exact,
    so the #1782 gate keyed on the literal tag missed them.  The fix must recognize the
    structural form, stop the ladder, and name the exact section in next_lever.
    """
    import cand_search as CS
    import handlers.permute as HP

    reasons = [".sbss: candidate 64 B, not in retail", "extra section(s) ['.sbss']"]
    orig = {}

    def save(name):
        orig[name] = getattr(CS, name, None)

    def restore():
        for k, v in orig.items():
            setattr(CS, k, v)

    calls = []
    post_calls = []

    def fake_acquire(unit, wave):
        return [{"kind": "stored", "sha1": "sbss1111", "path": "/tmp/cf_sbss.c",
                 "text": "int x;\n", "suffix": ".c", "compiler": "GC/2.0p1",
                 "flags": "-O4,p"}]

    def fake_measure(unit, src_path, compiler=None, flags=None, post="", reuse=True):
        return {"built": True, "size_equal": True, "multiset_equal": True,
                "seq_exact": 100.0, "folded_exact": 100.0, "residual_blocks": 0,
                "src": str(src_path), "src_sha1": "sbss1111",
                "compiler": compiler or "GC/2.0p1", "flags": flags or "-O4,p",
                "post": post or "", "installable": False, "not_installable": list(reasons),
                "size": {"cand": 128, "retail": 128}}

    for key in ("resolve_unit", "acquire", "measure", "source_blocked_close",
                "claimed_by_lane", "_prior_best_body", "_closeable_bodies",
                "_tu_cluster", "inputs_epoch", "advisory_connect",
                "pairing_oracle_held", "memoised_post_chain"):
        save(key)
    hp_run, hp_spell = HP.permute_run, HP.permute_spell
    try:
        CS.resolve_unit = lambda u: {"module": "main", "unit": "fn_sbss",
                                     "row": {"status": "asm"}}
        CS.acquire = fake_acquire
        CS.measure = fake_measure
        CS.source_blocked_close = lambda unit, row: True
        CS.claimed_by_lane = lambda *a, **k: ""
        CS._prior_best_body = lambda unit: None
        CS._closeable_bodies = lambda unit: []
        CS._tu_cluster = lambda unit: None
        CS.inputs_epoch = lambda *a, **k: "epoch"
        CS.advisory_connect = lambda: (_ for _ in ()).throw(Exception("no db"))
        CS.pairing_oracle_held = lambda *a, **k: None
        CS.memoised_post_chain = lambda chain, hits: (post_calls.append("post") or chain)
        HP.permute_run = lambda u, s, *a, **k: (calls.append(("run", str(s))) or {"results": []})
        HP.permute_spell = lambda u, s, *a, **k: (calls.append(("spell", str(s))) or {"results": []})
        out = CS.run_unit("main:fn_sbss", wave="w", budget_s=60, deep=True,
                          rounds=1, shape_budget=8, spell_budget=4,
                          skip_stages=["climb", "word_climb", "anneal", "close"])
    finally:
        HP.permute_run, HP.permute_spell = hp_run, hp_spell
        restore()

    assert calls == [], f"untagged section wall still ran the ladder: {calls}"
    assert post_calls == [], f"post chain ran on an untagged section wall: {post_calls}"
    wall = [r for r in (out.get("ledger") or []) if r.get("strategy") == "source-wall"]
    assert len(wall) == 1, out.get("ledger")
    assert reasons[0] in wall[0]["verdict"], wall
    lever = out.get("next_lever") or ""
    assert "SOURCE-LEVEL SECTION WALL" in lever, lever
    assert ".sbss" in lever, lever


def check_bag_wall_gets_a_source_rewrite_lever():
    """DEFECT #1797: a wrong opcode bag on a size-equal >=90 body is source-level work.

    auto150_160620 returned dry with 5903 CPU-s / 5302 compiles / 0 gains and ZERO close
    trials.  Its six size-equal >=90 units were ALL bag-blocked (multiset_equal=0, seq
    90.48-97.10, 13-56 residual blocks), yet next_lever named only post fixers that cannot
    add or remove an opcode.  The predicate must isolate that population and the run_unit
    advice must name the opcode census + source edit instead.
    """
    import cand_search as CS

    # The predicate: size-equal + wrong bag + near-exact + a real residual.
    wall = {"size_equal": 1, "multiset_equal": 0, "seq_exact": 97.1, "residual_blocks": 21}
    assert CS.bag_source_wall(wall) is True, wall
    assert CS.bag_source_wall({**wall, "multiset_equal": 1}) is False
    assert CS.bag_source_wall({**wall, "seq_exact": 89.99}) is False
    assert CS.bag_source_wall({**wall, "residual_blocks": 0}) is False
    assert CS.bag_source_wall({**wall, "size_equal": 0}) is False
    assert CS.bag_source_wall(None) is False
    # A terminal SECTION wall must NOT be relabelled as a bag wall.
    section = {"size_equal": 1, "seq_exact": 100.0,
               "not_installable": [".sbss: candidate 64 B, not in retail"]}
    assert CS.bag_source_wall(section) is False, section
    assert CS.source_only_packaging_block(section) is True

    advice = CS.bag_source_wall_lever(wall)
    assert "BAG SOURCE REWRITE" in advice, advice
    assert "21 residual block(s)" in advice, advice
    assert "w_hand_op_census" in advice, advice

    # Functional: run_unit must surface that advice, not the generic residual map.

    orig = {}

    def save(name):
        orig[name] = getattr(CS, name, None)

    for key in ("resolve_unit", "acquire", "measure", "source_blocked_close",
                "claimed_by_lane", "_prior_best_body", "_closeable_bodies",
                "_tu_cluster", "inputs_epoch", "advisory_connect",
                "pairing_oracle_held", "memoised_post_chain"):
        save(key)
    try:
        CS.resolve_unit = lambda u: {"module": "main", "unit": "fn_bag",
                                     "row": {"status": "asm"}}
        CS.acquire = lambda unit, wave: [
            {"kind": "stored", "sha1": "bag1111", "path": "/tmp/cf_bag.c",
             "text": "int x;\n", "suffix": ".c", "compiler": "GC/2.6",
             "flags": "-O4,p"}]
        CS.measure = lambda unit, src_path, compiler=None, flags=None, post="", reuse=True: {
            "built": True, "size_equal": True, "multiset_equal": False,
            "seq_exact": 97.1, "folded_exact": 97.1, "residual_blocks": 21,
            "src": str(src_path), "src_sha1": "bag1111",
            "compiler": compiler or "GC/2.6", "flags": flags or "-O4,p",
            "post": post or "", "installable": False,
            "not_installable": ["opcode multiset differs: extra/missing word"],
            "size": {"cand": 128, "retail": 128}}
        CS.source_blocked_close = lambda unit, row: False
        CS.claimed_by_lane = lambda *a, **k: ""
        CS._prior_best_body = lambda unit: None
        CS._closeable_bodies = lambda unit: []
        CS._tu_cluster = lambda unit: None
        CS.inputs_epoch = lambda *a, **k: "epoch"
        CS.advisory_connect = lambda: (_ for _ in ()).throw(Exception("no db"))
        CS.pairing_oracle_held = lambda *a, **k: None
        CS.memoised_post_chain = lambda chain, hits: chain
        out = CS.run_unit(
            "main:fn_bag", wave="w", budget_s=60, deep=True, rounds=1,
            shape_budget=0, spell_budget=0,
            skip_stages=["climb", "word_climb", "anneal", "close", "lift", "prior",
                         "recipe", "shape1", "spell1", "classlever", "walllever",
                         "cpp", "corpus", "scalarframe", "post"])
    finally:
        for k, v in orig.items():
            setattr(CS, k, v)

    lever = out.get("next_lever") or ""
    assert "BAG SOURCE REWRITE" in lever, lever
    assert "21 residual block(s)" in lever, lever
    assert "97.10%" in lever, lever


def check_chronic_bag_below_90_is_a_source_wall():
    """DEFECT #1839: history, not the 90% seq proxy, decides whether a bag is terminal.

    auto155_035048 spent 4,106 CPU-s on 39 size-equal bag cells at 16.51..87.84%.  Every
    one had never reached multiset_equal or installable in 53..212 candidate rows.  A fresh
    85% bag still deserves a relift; a chronic one is an opcode-census source edit.
    """
    import cand_search as CS

    chronic = {"size_equal": 1, "multiset_equal": 0, "seq_exact": 85.25,
               "residual_blocks": 22, "bag_attempts": 212, "bag_ever_equal": 0}
    assert CS.bag_source_wall(chronic) is True, chronic
    assert CS.bag_source_wall({**chronic, "bag_attempts": 19}) is False
    assert CS.bag_source_wall({**chronic, "bag_ever_equal": 1}) is False
    # A caller with only one row has no history annotation: the old proxy still applies.
    assert CS.bag_source_wall({k: v for k, v in chronic.items()
                               if k not in ("bag_attempts", "bag_ever_equal")}) is False
    assert "212 candidate rows" in CS.bag_source_wall_lever(chronic)


def check_source_wall_handoff_defers_stationary_walls_only():
    """DEFECT #1825: a published source wall is lane work until its ledger moves.

    auto153 spent 50 of 115 close trials on two section-source handoff walls (0 installs,
    324.2 CPU-s across 11 waves); auto152 proved that a wall CAN reopen when a newer
    100.0 body_measure arrives (main:auto_fn_8002731C_text closed at 100/100).  A/B in one
    sweep: a stationary wall must be deferred, a wall with newer evidence must still be
    selected, and an ordinary live cell must be unaffected.
    """
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT,"
                " functions INT)")
    con.execute("CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT)")
    con.execute("CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL,"
                " size_equal INT, ts REAL)")
    con.execute("CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)")
    con.execute("CREATE TABLE source_wall_handoff(unit TEXT, wall_class TEXT, ts REAL)")
    for name in ("__stationary_wall_test", "__informed_wall_test", "__plain_cell_test"):
        full = f"main:{name}"
        con.execute("INSERT INTO unit VALUES ('main', ?, 'asm', 100, 1)", (name,))
        con.execute("INSERT INTO candidate VALUES ('oldwave', ?, ?, 0)", (full, now - 120))
        con.execute("INSERT INTO w_cand_src VALUES (?, 'aaa111', 'int x;')", (full,))
    # All three own a >=95% close cell NEWER than their candidate row, so all three are
    # on the close frontier before the wall gate applies.  The stationary wall's body is
    # still OLDER than its wall row, exactly as the two auto153 section walls were
    # (body_measure 1795578345.7 vs handoff 1795578345.8); the informed wall's is newer.
    for full, ts in (("main:__stationary_wall_test", now - 90),
                     ("main:__plain_cell_test", now - 90),
                     ("main:__informed_wall_test", now - 30)):
        con.execute("INSERT INTO body_measure VALUES (?, 'aaa111', 98.0, 1, ?)", (full, ts))
    for full in ("main:__stationary_wall_test", "main:__informed_wall_test"):
        con.execute("INSERT INTO source_wall_handoff VALUES (?, 'section-source', ?)",
                    (full, now - 60))

    assert set(CF.source_wall_units(con)) == {
        "main:__stationary_wall_test", "main:__informed_wall_test"}
    assert CF.gated_source_walls(con) == {"main:__stationary_wall_test"}

    args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                              wave="sourcewall_gate_wave", force=False, include_claimed=True,
                              limit=0, no_reopen=True)
    # #2161: the age gate now requires a LIVE cell; stub that oracle so this test
    # isolates the separate source-wall decision.
    saved_live = CF._live_close_cell_stats
    live_cells = {f"main:{n}": (1, 98.0) for n in
                  ("__stationary_wall_test", "__informed_wall_test", "__plain_cell_test")}
    try:
        CF._live_close_cell_stats = lambda con_, rows: live_cells
        names = [r["name"] for r in CF.select_units(con, args)]
        assert "__stationary_wall_test" not in names, names
        assert "__informed_wall_test" in names, names
        assert "__plain_cell_test" in names, names

        # #2272: `--force` means "ignore the freshness window", not "ignore the wall
        # ledger".  The forced sweep defers a live wall exactly like an ordinary sweep;
        # only an unspent unchained body (#1825) or an explicit unit re-opens it.
        args.force = True
        assert "__stationary_wall_test" not in [r["name"] for r in CF.select_units(con, args)]
    finally:
        CF._live_close_cell_stats = saved_live


def check_seq_anchor_does_not_replace_size_equal_objective_best():
    """DEFECT #1848: a raw seq gap must not outrank size_equal.

    auto156_065157 promoted 16 non-size-equal bodies over size-equal bests (seq gaps
    11.22..61.31); pass_progress counted every one as a loss.  The anchor helper must
    refuse that promotion while still allowing a genuine objective gain.
    """
    import cand_search as CS

    obj = {"built": 1, "size_equal": 1, "multiset_equal": 0,
           "seq_exact": 28.97, "folded_exact": 57.94, "residual_blocks": 40,
           "asm_block": 0}
    seq = {"built": 1, "size_equal": 0, "multiset_equal": 0,
           "seq_exact": 68.15, "folded_exact": 68.15, "residual_blocks": 24,
           "asm_block": 0}
    assert CS._dominant_key(obj) > CS._dominant_key(seq)
    assert CS._objective_dominates(obj, seq) is True
    assert CS._objective_dominates(seq, obj) is False
    assert CS._better(seq, obj) is False
    assert CS._should_promote_seq_anchor(obj, seq) is False

    # Same size/bag, higher sequence: this is the case the 15-point anchor exists for.
    same_a = {**obj, "seq_exact": 50.0, "folded_exact": 50.0}
    same_b = {**same_a, "seq_exact": 70.0, "folded_exact": 70.0}
    assert CS._objective_dominates(same_b, same_a) is False
    assert CS._better(same_b, same_a) is True
    assert CS._should_promote_seq_anchor(same_a, same_b) is True


def check_run_unit_keeps_size_equal_prior_under_high_seq_anchor():
    """DEFECT #1848 end to end: the prior stage must not hand the ladder a regressed base.

    The objective-best body is size-equal at 28.97%; the seq-best body is not size-equal
    at 68.15%.  Before the fix the 39-point gap promoted the seq body, and the final row
    regressed the ledger's objective tuple.  The returned best must be the size-equal body.
    """
    import cand_search as CS

    obj_text = "// SEQ_ANCHOR_OBJ\n"
    seq_text = "// SEQ_ANCHOR_SEQ\n"

    def fake_prior(unit, mode="objective"):
        text = seq_text if mode == "seq" else obj_text
        return {"text": text, "sha1": CS._sha(text), "suffix": ".c",
                "compiler": "GC/1.3", "flags": "-O4,p", "post": ""}

    def fake_measure(unit, src, compiler=None, flags=None, post="", reuse=True):
        text = Path(str(src)).read_text(errors="replace")
        if "SEQ_ANCHOR_SEQ" in text:
            sha, se, seq, fold, blocks = "seqbody", 0, 68.15, 68.15, 24
        elif "SEQ_ANCHOR_OBJ" in text:
            sha, se, seq, fold, blocks = "objbody", 1, 28.97, 57.94, 40
        else:
            raise AssertionError(f"unexpected body text: {text[:80]!r}")
        return {"built": True, "size_equal": se, "multiset_equal": 0,
                "seq_exact": seq, "folded_exact": fold, "residual_blocks": blocks,
                "src": str(src), "src_sha1": sha,
                "compiler": compiler or "GC/1.3", "flags": flags or "-O4,p",
                "post": post or "", "installable": False, "not_installable": [],
                "size": {"cand": 128, "retail": 128}}

    orig = {}

    def save(name):
        orig[name] = getattr(CS, name, None)

    for key in ("resolve_unit", "acquire", "measure", "source_blocked_close",
                "claimed_by_lane", "_prior_best_body", "_closeable_bodies",
                "_tu_cluster", "inputs_epoch", "advisory_connect",
                "pairing_oracle_held", "memoised_post_chain", "prior_cells",
                "_residual", "stamp_compilers"):
        save(key)
    try:
        CS.resolve_unit = lambda u: {"module": "main", "unit": "fn_anchor",
                                     "row": {"status": "open"}}
        CS.acquire = lambda unit, wave: []
        CS.measure = fake_measure
        CS.source_blocked_close = lambda unit, row: False
        CS.claimed_by_lane = lambda *a, **k: ""
        CS._prior_best_body = fake_prior
        CS._closeable_bodies = lambda unit: []
        CS._tu_cluster = lambda unit: None
        CS.inputs_epoch = lambda *a, **k: "epoch"
        CS.advisory_connect = lambda: (_ for _ in ()).throw(Exception("no db"))
        CS.pairing_oracle_held = lambda *a, **k: None
        CS.memoised_post_chain = lambda chain, *a, **k: chain
        CS.prior_cells = lambda unit, epoch: set()
        CS._residual = lambda *a, **k: {"classes": {}}
        CS.stamp_compilers = lambda *a, **k: []
        out = CS.run_unit(
            "main:fn_anchor", wave="anchor_regression", budget_s=60, deep=True,
            rounds=1, shape_budget=0, spell_budget=0,
            skip_stages=["climb", "word_climb", "anneal", "close", "lift", "prior",
                         "recipe", "shape1", "spell1", "classlever", "walllever",
                         "cpp", "corpus", "scalarframe", "post", "flags"])
    finally:
        for key, value in orig.items():
            setattr(CS, key, value)

    best = out.get("best") or {}
    assert best.get("size_equal") == 1, best
    assert best.get("seq_exact") == 28.97, best
    assert best.get("src_sha1") == "objbody", best


def check_source_section_wall_blocks_the_compiler_ladder():
    """DEFECT #1902: a non-.text SOURCE section verdict is terminal for the ladder.

    auto164_185127 spent 1250.9 CPU-s / 111 trials / 32 units (55% of the pass) on
    bodies whose install verdict already said a source change was needed.  The two
    existing section guards only fire on TEXT-exact bodies, so a non-exact body with
    the same verdict kept getting re-compiled under every compiler in the ladder.
    main:fn_80170198 paid 143.6 CPU-s to learn the same .sdata2 wall three times.
    """
    import cand_search as CS

    def body(reason, seq=80.0, exact=False):
        return {"seq_exact": seq, "size_equal": 1 if exact else 0,
                "not_installable": [reason]}

    # The measured auto164 shapes: a data section the C source emits, on a body that
    # is NOT text-exact.  These used to fall straight through to the compiler ladder.
    assert CS.source_section_ladder_block(
        body(".sdata2: candidate 16 B, not in retail  [SOURCE: needs a source "
             "change whatever .text does]"))
    assert CS.source_section_ladder_block(
        body(".rodata: candidate 16 B, not in retail  [SOURCE: needs a source "
             "change whatever .text does]"))
    assert CS.source_section_ladder_block(
        body(".sdata2: candidate 8 B, not in retail"))
    assert CS.source_section_ladder_block(
        body("extra section(s) [.sbss]"))
    # A text-exact body is terminal too, even though the older guards own it already.
    assert CS.source_section_ladder_block(
        body(".sbss2: candidate 8 B, not in retail", seq=100.0, exact=True))

    # A .text-size reason is downstream of alignment work; the ladder may still help.
    assert not CS.source_section_ladder_block(
        body(".text: candidate 948 B, retail 756 B  [DOWNSTREAM: resolves once "
             ".text is byte-exact]"))
    assert not CS.source_section_ladder_block(
        body(".text: candidate 912 B, retail 1040 B  [SOURCE: needs a source change]"))
    assert not CS.source_section_ladder_block(body(""))
    assert not CS.source_section_ladder_block({})

    # The gate must actually consume the predicate, and must record the skip so the
    # next pass can price it from candidate_try.  Lifts still run: they can produce a
    # different body that does not emit the section.
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "not _recipe_source_block" in src, "the recipe ladder is not gated"
    assert '_note("recipe", "skipped-source-section-wall"' in src, \
        "the skip is invisible to the next pass"
    assert ('if source_section_ladder_block(row) and not _is_exact(row):\n'
            '            break') in src, \
        "the ladder keeps compiling after the first body reports the wall"


def check_priors_scopes_the_fixer_yield_scan():
    """DEFECT #1900: priors must not fetch the whole 1.35M-row body_measure ledger.

    The old call to reuse.fixer_yield() pulled every body_measure row into Python before
    dispatch.  Under a concurrent lane's writes that fetch sat in D folio_wait_bit_common
    past a 75 s SIGKILL, so the supervisor looked hung after the selection line.  Only
    this wave's units are needed for the prior, and `unit` is the leading PK column.
    """
    import candidate_factory as CF
    import reuse

    seen = {}
    orig = reuse.fixer_yield

    def fake(*args, **kwargs):
        seen["units"] = kwargs.get("units")
        seen["args"] = args
        return {"fixers": []}

    units = ["main:fn_80170198", "m2:fn_6_BBDC"]
    try:
        reuse.fixer_yield = fake
        CF.priors(units)
    finally:
        reuse.fixer_yield = orig
    assert seen.get("units") == units, seen
    assert seen.get("args") == (), seen

    src = (ROOT / "tools" / "reuse.py").read_text()
    assert "WHERE unit IN (%s)" in src, "the ledger scan is not indexed by unit"
    assert "def fixer_yield(limit: int = 40, units: list[str] | None = None)" in src


def check_unchained_body_scan_uses_a_covering_index():
    """DEFECT #1903: the per-pass unchained-body ranking must not scan 41 GB.

    select_units() calls _units_with_unchained_bodies() on every pass.  Its predicate
    (`post` empty, size_cand=size_retail) had no index and SQLite walked the whole
    body_measure table through body_measure_unit_ts; under a concurrent lane's I/O the
    query was SIGKILLed after 40 s.  The covering index declared in db.ensure_schema
    turns it into two indexed searches on (post, size_cand).
    """
    import db

    con = db.connect()
    try:
        db.ensure_schema(con)
        sql = ("SELECT DISTINCT unit FROM body_measure "
               "WHERE size_cand=size_retail AND size_cand>0 "
               "AND (post IS NULL OR post='')")
        plan = [r[3] for r in con.execute("EXPLAIN QUERY PLAN " + sql)]
        assert any("idx_bm_post_size" in row for row in plan), plan
        assert all("SCAN body_measure" not in row for row in plan), plan
        assert con.execute("SELECT COUNT(*) FROM sqlite_master WHERE type='index' "
                           "AND name='idx_bm_post_size'").fetchone()[0] == 1
    finally:
        con.close()


def check_stored_body_chains_run_when_primary_body_is_gated():
    """DEFECT #1906: `skipped-far` on the primary body must not suppress corpus chains.

    auto165_200700 spent 817.5 s on 50 asm units: 50/50 primary bodies had residual
    blocks>0, emitted one `skipped-far` row, and `continue`d past the stored-body chain
    lever, so 0 corpus chains ran and nothing improved.  The gate prices the primary
    body; a stored body is an independent experiment and must still be chained.
    """
    import sys
    import cand_search as CS
    import handlers.protofast as PF

    orig = {}
    orig_pf = {}

    def save(name):
        orig[name] = getattr(CS, name, None)

    def restore():
        for k, v in orig.items():
            setattr(CS, k, v)
        for k, v in orig_pf.items():
            setattr(PF, k, v)

    def fake_measure(unit, src, compiler=None, flags=None, post="", reuse=True):
        s = str(src)
        seq = 95.0 if "cf_stored" in s else 50.0
        return {"built": True, "size_equal": True, "multiset_equal": True,
                "seq_exact": seq, "folded_exact": seq, "residual_blocks": 30,
                "src": s, "src_sha1": "cfstored" if "cf_stored" in s else "cfprimary",
                "compiler": compiler or "GC/2.6", "flags": flags or "-O4,p",
                "post": post or "", "installable": False, "not_installable": [],
                "size": {"cand": 100, "retail": 100}}

    class _FakeCur:
        def fetchone(self):
            return None

        def fetchall(self):
            return []

    class _FakeCon:
        def execute(self, *a, **k):
            return _FakeCur()

        def close(self):
            pass

    try:
        for n in ("resolve_unit", "acquire", "measure", "best_for", "prior_cells",
                  "_prior_best_body", "_closeable_bodies", "inputs_epoch",
                  "claimed_by_lane", "_tu_cluster", "pairing_oracle_held",
                  "advisory_connect", "_corpus_bodies", "compiler_ladder",
                  "flag_ladder", "compiler_installed", "post_chain",
                  "memoised_post_chain", "_structurally_near"):
            save(n)
        orig_pf["post_chain"] = getattr(PF, "post_chain", None)
        CS.resolve_unit = lambda u: {"module": "main", "unit": "fn_gate",
                                     "row": {"status": "asm"}}
        CS.acquire = lambda u, w: [{"kind": "stored", "sha1": "cfprimary",
                                    "path": "/scratch/tmp/cf_primary.c",
                                    "text": "p\n", "suffix": ".c",
                                    "compiler": "GC/2.6", "flags": "-O4,p"}]
        CS.measure = fake_measure
        CS.best_for = lambda *a, **k: None
        CS.prior_cells = lambda *a, **k: set()
        CS._prior_best_body = lambda *a, **k: None
        CS._closeable_bodies = lambda *a, **k: []
        CS.inputs_epoch = lambda *a, **k: "ep"
        CS.claimed_by_lane = lambda *a, **k: ""
        CS._tu_cluster = lambda *a, **k: None
        CS.pairing_oracle_held = lambda *a, **k: None
        CS.advisory_connect = lambda: _FakeCon()
        CS._corpus_bodies = lambda *a, **k: [{
            "sha1": "cfstored112233", "path": "/scratch/tmp/cf_stored.c",
            "compiler": "GC/2.6", "flags": "-O4,p", "src": "s\n"}]
        CS.compiler_ladder = lambda *a, **k: []
        CS.flag_ladder = lambda *a, **k: []
        CS.compiler_installed = lambda c: True
        CS._structurally_near = lambda row: False
        PF.post_chain = lambda *a, **k: {"after_ok": False, "command": "noop",
                                         "after_pct": 95.0}
        out = CS.run_unit("main:fn_gate", wave="w", budget_s=60, deep=False,
                          rounds=1, stages=["post"])
    finally:
        restore()

    led = out.get("ledger") or []
    gate = [r for r in led if r.get("strategy") == "skipped-far"]
    corpus = [r for r in led if str(r.get("strategy") or "").startswith("corpus-chain:")]
    assert gate, "the primary body was not gated; the reproducer is not exercising #1906"
    assert corpus, ("a skipped-far primary body still suppressed every stored-body "
                    f"chain: {[(r.get('stage'), r.get('strategy')) for r in led]}")
    assert any(r.get("improved") for r in corpus), corpus
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "def _stored_body_chains(" in src
    assert "primary_gated = not post_allowed(body)" in src


def check_unchained_body_selection_requires_reachable_source():
    """DEFECT #1907: an unchained body with no source is not a spendable experiment.

    auto165_200700 ranked main:auto_fn_8010B99C_text from three size-equal bodies, but none
    had w_cand_src.src or candidate.path, so _corpus_bodies() returned [] and the gated post
    stage emitted skipped-far with zero corpus-chain rows.  Only 14 of the wave's 50 units
    had source-backed bodies.  The ranking must name the same bodies the worker can chain.
    """
    import sqlite3
    import candidate_factory as CF

    con = sqlite3.connect(":memory:")
    try:
        con.executescript(
            "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, post TEXT, "
            "  size_cand INTEGER, size_retail INTEGER); "
            "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT); "
            "CREATE TABLE candidate(unit TEXT, sha1 TEXT, path TEXT, "
            "  built INTEGER, asm_block INTEGER);")
        con.executemany(
            "INSERT INTO body_measure VALUES(?,?,?,?,?)",
            [("u:nosrc", "a", "", 100, 100),
             ("u:dbsrc", "b", "", 100, 100),
             ("u:pathsrc", "c", "", 100, 100),
             ("u:chained", "d", "fixers", 100, 100),
             ("u:asmsrc", "e", "", 100, 100),
             ("u:unequal", "f", "", 101, 100)])
        con.executemany("INSERT INTO w_cand_src VALUES(?,?,?)",
                        [("u:dbsrc", "b", "int x;\n"),
                         ("u:chained", "d", "int x;\n")])
        con.executemany("INSERT INTO candidate VALUES(?,?,?,?,?)",
                        [("u:pathsrc", "c", "/scratch/cand/u/pathsrc.c", 1, 0),
                         ("u:asmsrc", "e", "/scratch/cand/u/asmsrc.s", 1, 1)])
        got = CF._units_with_unchained_bodies(con)
        assert got == {"u:dbsrc", "u:pathsrc"}, got
        src = (ROOT / "tools" / "candidate_factory.py").read_text()
        assert "w_cand_src w" in src and "candidate c" in src, \
            "the source filter is not shared with _corpus_bodies"
    finally:
        con.close()


def check_unchained_source_filter_uses_partial_covering_indexes():
    """DEFECT #1908: source reachability must be an index probe, not a row fetch.

    The first #1907 implementation used COALESCE(src,'') and COALESCE(path,''), which
    could not use a partial index: all 9,563 unchained bodies fetched w_cand_src.src and
    candidate.path, taking 79.254 s on project.db under a live lane.  The predicates and
    db.ensure_schema's partial covering indexes must be spelled identically so every
    select_units() pass stays cheap.
    """
    cf = (ROOT / "tools" / "candidate_factory.py").read_text()
    db_src = (ROOT / "tools" / "db.py").read_text()
    assert "w.src IS NOT NULL AND w.src<>''" in cf
    assert "c.built=1 AND c.asm_block=0" in cf
    assert "c.path IS NOT NULL AND c.path<>''" in cf
    # The planner picked w_cand_src's PRIMARY KEY even with the partial index present,
    # fetching src for every body.  Name it explicitly, with a minimal-DB fallback.
    assert "INDEXED BY idx_src_unit_sha_nonempty" in cf
    assert "INDEXED BY idx_cand_unit_sha_path" in cf
    assert "COALESCE(w.src" not in cf and "COALESCE(c.path" not in cf
    assert "CREATE INDEX IF NOT EXISTS idx_src_unit_sha_nonempty" in db_src
    assert "ON w_cand_src(unit, sha1) WHERE src IS NOT NULL AND src<>''" in db_src
    assert "CREATE INDEX IF NOT EXISTS idx_cand_unit_sha_path" in db_src
    assert "ON candidate(unit, sha1) WHERE built=1 AND asm_block=0" in db_src
    assert "AND path IS NOT NULL AND path<>''" in db_src
    # The indexes are part of the stamped generation, so a live DB stamped with the
    # previous generation is upgraded on connect instead of paying 79.254 s forever.
    import sqlite3
    import db
    assert "HOT_PARTIAL_INDEXES" in db_src
    assert "HOT_PARTIAL_INDEXES" in db_src[db_src.index("def _schema_generation"):]
    con = sqlite3.connect(":memory:")
    try:
        con.executescript(
            "CREATE TABLE w_cand_src(unit TEXT, src TEXT, sha1 TEXT); "
            "CREATE TABLE candidate(unit TEXT, sha1 TEXT, path TEXT, "
            "  built INT, asm_block INT);")
        db._ensure_hot_partial_indexes(con)
        names = {r[0] for r in con.execute("SELECT name FROM sqlite_master "
                                           "WHERE type='index'")}
        assert "idx_src_unit_sha_nonempty" in names, names
        assert "idx_cand_unit_sha_path" in names, names
    finally:
        con.close()


def check_spendable_frontier_requires_unspent_evidence():
    """DEFECT #1912: a NEW ledger row is not automatically a NEW lever.

    auto166 pass 2 ranked six units whose only new evidence was a finding written by an
    earlier factory pass (`candidate-factory/*`, `factory-progress/*`) or a re-measurement
    of the incumbent tuple.  237 candidate_try rows / 78.2 CPU-s produced six stage=`prior`
    re-measurements, zero material gains and a dry stop.  The cycle must use the narrowed
    frontier: keep external findings, strictly improved source-backed bodies and measured
    wall rows; drop the factory's own bookkeeping and same-tuple re-measurements.
    """
    import time
    import sqlite3

    import candidate_factory as CF
    import db

    now = time.time()
    con = sqlite3.connect(":memory:")
    try:
        con.executescript(
            "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, seq_exact REAL, "
            "  folded_exact REAL, sha1 TEXT, path TEXT, built INT, asm_block INT); "
            "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL, topic TEXT, "
            "  author TEXT, source TEXT); "
            "CREATE TABLE body_measure(unit TEXT, ts REAL, sha1 TEXT, seq_exact REAL, "
            "  folded_exact REAL); "
            "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL, measured INT); "
            "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT);")
        db._ensure_hot_partial_indexes(con)
        units = ["u:self_topic", "u:self_author", "u:self_source", "u:external",
                 "u:remeasure", "u:improved_nosrc", "u:improved_src",
                 "u:improved_path", "u:wall", "u:unmeasured", "u:noevidence",
                 "u:operator_finding", "u:reserved_topic", "u:oldlast"]
        con.executemany(
            "INSERT INTO candidate(wave,unit,ts,seq_exact,folded_exact) "
            "VALUES('old',?,?,50,50)", [(u, now - 7200) for u in units[:-1]])
        # The global cutoff is the OLDEST candidate row, not each unit's own last row.
        con.execute(
            "INSERT INTO candidate(wave,unit,ts,seq_exact,folded_exact) "
            "VALUES('old','u:oldlast',?,50,50)", (now - 20000,))
        con.executemany(
            "INSERT INTO finding_unit(module,unit,ts,topic,author,source) "
            "VALUES('u',?,?,?,?,?)", [
                ("self_topic", now - 3600, "candidate-factory/source-section-ladder",
                 "mcp:wave_findings", ""),
                # An OLD external finding must not lend its topic/author to the newer
                # self-authored row through independent MAX() aggregation.
                ("self_topic", now - 10000, "orch_k_v5_lane_close", "orch_k_v5", ""),
                ("self_author", now - 3600, "factory-progress/residual-sentinel",
                 "candidate-factory-operator", ""),
                ("self_source", now - 3600, "lane:handoff", "laneX",
                 "mcp:candidate_factory"),
                # DEFECT #1923: the operator's own MCP finding and ANY author using a
                # reserved factory topic are bookkeeping, not external evidence.
                ("operator_finding", now - 3600, "candidate-factory/lift-repair",
                 "mcp:candidate-factory-operator", ""),
                ("reserved_topic", now - 3600, "factory-progress/residual-sentinel",
                 "laneX", ""),
                ("external", now - 3600, "orch_k_v5_lane_close", "orch_k_v5", "")])
        con.executemany(
            "INSERT INTO body_measure(unit,ts,sha1,seq_exact,folded_exact) "
            "VALUES(?,?,?,?,?)", [
                ("u:remeasure", now - 3600, "r" * 40, 50.0, 50.0),
                ("u:improved_nosrc", now - 3600, "n" * 40, 60.0, 50.0),
                ("u:improved_src", now - 3600, "s" * 40, 60.0, 50.0),
                ("u:improved_path", now - 3600, "p" * 40, 50.0, 61.0)])
        con.executemany("INSERT INTO w_cand_src VALUES(?,?,?)", [
            ("u:remeasure", "r" * 40, "int x;\n"),
            ("u:improved_src", "s" * 40, "int y;\n")])
        con.execute(
            "INSERT INTO candidate(unit,sha1,path,built,asm_block) "
            "VALUES('u:improved_path',?,'/scratch/cand/u/improved_path.c',1,0)",
            ("p" * 40,))
        con.executemany("INSERT INTO wall_atlas_unit VALUES('u',?,?,?)", [
            ("wall", now - 3600, 1), ("unmeasured", now - 3600, 0)])

        last = {u: now - 7200 for u in units[:-1]}
        last["u:oldlast"] = now - 20000
        broad = CF.information_frontier_units(con, last)
        assert broad == {
            "u:self_topic", "u:self_author", "u:self_source", "u:external",
            "u:remeasure", "u:improved_nosrc", "u:improved_src",
            "u:improved_path", "u:wall", "u:unmeasured", "u:operator_finding",
            "u:reserved_topic"}, broad
        got = CF.spendable_information_frontier_units(con, last)
        assert got == {"u:external", "u:improved_src", "u:improved_path",
                       "u:wall"}, got

        src = (ROOT / "tools" / "candidate_factory.py").read_text()
        assert "informed_pool = spendable_information_frontier_units(con, last, remeasured)" in src
    finally:
        con.close()


def check_repair_loop_finding_does_not_reopen_a_chronic_unit():
    """#2238: a repair note is not external evidence, whatever its topic is called.

    auto245_115821 selected nine units that the gate had already deferred as chronic
    no-net.  The cycle re-added them through `informed_pool`: the repair loop's own
    wave_findings rows for auto244 (author='mcp:wave_findings', source='', a novel topic
    'auto244-bag-exemption') were newer than their pre-pass candidate rows and bypassed
    all three SELF_FINDING predicates.  2,048 compiles / 3,816 CPU-s, 0 installable.
    """
    import sqlite3
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    try:
        con.executescript(
            "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, seq_exact REAL, "
            "  folded_exact REAL, sha1 TEXT, path TEXT, built INT, asm_block INT); "
            "CREATE TABLE candidate_wave(wave TEXT); "
            "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL, topic TEXT, "
            "  author TEXT, source TEXT, wave TEXT); "
            "CREATE TABLE body_measure(unit TEXT, ts REAL, sha1 TEXT, seq_exact REAL, "
            "  folded_exact REAL); "
            "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL, measured INT); "
            "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT);")
        con.execute("INSERT INTO candidate_wave VALUES('auto244_110302')")
        units = ["u:repair_dry", "u:repair_lift", "u:lane_same_wave",
                 "u:lane_other_wave", "u:repair_unknown_wave"]
        con.executemany(
            "INSERT INTO candidate(wave,unit,ts,seq_exact,folded_exact) "
            "VALUES('auto244_110302',?,?,50,50)", [(u, now - 7200) for u in units])
        # Every row is authored by the same MCP tool, but only the two that name a factory
        # wave with no source file are the repair loop's own bookkeeping.  The topic is
        # deliberately novel in all five: a topic denylist cannot tell them apart.
        con.executemany(
            "INSERT INTO finding_unit(module,unit,ts,topic,author,source,wave) "
            "VALUES('u',?,?,'auto244-bag-exemption','mcp:wave_findings',?,?)", [
                ("repair_dry", now - 3600, "", "auto244_110302"),
                ("repair_lift", now - 3600, "", "auto244_110302"),
                ("lane_same_wave", now - 3600, "scratch/work/lane/plans.json",
                 "auto244_110302"),
                ("lane_other_wave", now - 3600, "", "orch_r_v5_shard2_pass4"),
                ("repair_unknown_wave", now - 3600, "", "not_a_factory_wave")])
        last = {u: now - 7200 for u in units}
        broad = CF.information_frontier_units(con, last)
        assert broad == set(units), broad
        got = CF.spendable_information_frontier_units(con, last)
        assert got == {"u:lane_same_wave", "u:lane_other_wave",
                       "u:repair_unknown_wave"}, got
        src = (ROOT / "tools" / "candidate_factory.py").read_text()
        assert "str(wave or \"\") in factory_waves" in src
    finally:
        con.close()


def check_remeasured_body_signature_is_not_a_new_lever():
    """DEFECT #1922: a diagnostic re-emission of a spent body is not a new lever.

    auto170 pass 2 selected only main:auto_fn_800FE94C_text on an 89.16 body_report cell,
    spent 90 compiles / 382.46 CPU-s, and reproduced the 12-wave-old 77.53 tuple.  After
    the wave wrote its candidate row, insn_diff emitted the SAME (sha1, compiler, flags,
    post) signature with a newer ts.  The old gate read only ts > candidate.ts, so a fresh
    selection would pay for the identical failed experiment again.
    """
    import sqlite3
    import time

    import candidate_factory as CF
    import db

    now = time.time()
    con = sqlite3.connect(":memory:")
    try:
        con.executescript(
            "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, seq_exact REAL, "
            "  folded_exact REAL, sha1 TEXT, path TEXT, built INT, asm_block INT); "
            "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL, topic TEXT, "
            "  author TEXT, source TEXT); "
            "CREATE TABLE body_measure(unit TEXT, ts REAL, sha1 TEXT, seq_exact REAL, "
            "  folded_exact REAL, compiler TEXT, flags TEXT, post TEXT); "
            "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL, measured INT); "
            "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT);")
        db._ensure_hot_partial_indexes(con)
        units = ("u:repeat", "u:newbody", "u:newrecipe", "u:debugflag")
        for unit in units:
            con.execute("INSERT INTO candidate(wave,unit,ts,seq_exact,folded_exact) "
                        "VALUES('old',?,?,77.53,77.53)", (unit, now - 7200))
        sha_a, sha_b = "a" * 40, "b" * 40
        flags = "-O4,p -opt nocse -Cpp_exceptions on"

        def measure(unit, ts, sha, post, recipe=flags):
            con.execute(
                "INSERT INTO body_measure(unit,ts,sha1,seq_exact,folded_exact,"
                "compiler,flags,post) VALUES(?,?,?,?,?,?,?,?)",
                (unit, ts, sha, 89.16, 89.16, "GC/2.0", recipe, post))

        # The previous wave owned signature A and failed to reproduce it; a diagnostic
        # tool re-emits A after the candidate row.
        measure("u:repeat", now - 7300, sha_a, "post-A")
        measure("u:repeat", now - 60, sha_a, "post-A")
        # DEFECT #1924: the same re-emission with a debug flag added/removed is still A.
        measure("u:debugflag", now - 7300, sha_a, "post-A", flags + " -g")
        measure("u:debugflag", now - 60, sha_a, "post-A")
        # A genuinely new body and a new recipe on the old body are still spendable.
        measure("u:newbody", now - 60, sha_b, "post-A")
        measure("u:newrecipe", now - 7300, sha_a, "post-A")
        measure("u:newrecipe", now - 60, sha_a, "post-B")
        con.executemany("INSERT INTO w_cand_src VALUES(?,?,?)",
                        [(u, sha, "int x;\n")
                         for u, sha in (("u:repeat", sha_a), ("u:newbody", sha_b),
                                        ("u:newrecipe", sha_a),
                                        ("u:debugflag", sha_a))])

        assert CF._body_measure_sig(sha_a, "GC/2.0", flags + " -g", "post-A") == \
               CF._body_measure_sig(sha_a, "GC/2.0", flags, "post-A")
        # Normalising must not erase a real compile-recipe change.
        assert CF._body_measure_sig(sha_a, "GC/2.0", flags, "post-A") != \
               CF._body_measure_sig(sha_a, "GC/2.0", "-O2,p -Cpp_exceptions on", "post-A")

        last = {u: now - 7200 for u in units}
        assert set(units) <= CF.information_frontier_units(con, last)
        deferred: set[str] = set()
        got = CF.spendable_information_frontier_units(con, last, deferred)
        assert got == {"u:newbody", "u:newrecipe"}, got
        assert deferred == {"u:repeat", "u:debugflag"}, deferred
        # The old two-argument call keeps its contract.
        assert CF.spendable_information_frontier_units(con, last) == got
    finally:
        con.close()


def check_unchained_body_excludes_already_chained_corpus():
    """DEFECT #1912: a chained corpus body is not an untried experiment.

    `_corpus_bodies()`'s ledger (`corpus_chained_prefixes`) skips a body whose
    `corpus-chain:<sha8>` try row already exists, but body_measure keeps the post=''
    row forever.  auto166 pass 2 ranked main:fn_801BA460 over three bodies it had
    already chained (three x ~16 CPU-s, all 73.58 -> 73.58).  The exclusion must
    be part of the same index-only query, with a named covering index on the
    3.6M-row candidate_try table.
    """
    import sqlite3

    import candidate_factory as CF
    import db

    class _Recorder:
        def __init__(self, con):
            self.con = con
            self.sql: list[str] = []

        def execute(self, sql, *args):
            self.sql.append(sql)
            return self.con.execute(sql, *args)

    con = sqlite3.connect(":memory:")
    try:
        con.executescript(
            "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, post TEXT, "
            "  size_cand INTEGER, size_retail INTEGER); "
            "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT); "
            "CREATE TABLE candidate(unit TEXT, sha1 TEXT, path TEXT, "
            "  built INTEGER, asm_block INTEGER); "
            "CREATE TABLE candidate_try(unit TEXT, stage TEXT, strategy TEXT);")
        db._ensure_hot_partial_indexes(con)
        bodies = [("u:free", "a" * 40, ""), ("u:chained", "b" * 40, ""),
                  ("u:otherstrategy", "c" * 40, ""),
                  ("u:priorstage", "d" * 40, ""), ("u:nosrc", "e" * 40, ""),
                  ("u:postset", "f" * 40, "fixers")]
        con.executemany(
            "INSERT INTO body_measure VALUES(?,?,?,100,100)",
            [(u, sha, post) for u, sha, post in bodies])
        con.executemany("INSERT INTO w_cand_src VALUES(?,?,?)", [
            (u, sha, "int x;\n") for u, sha, _ in bodies if u != "u:nosrc"])
        con.executemany("INSERT INTO candidate_try VALUES(?,?,?)", [
            ("u:chained", "post", "corpus-chain:" + "b" * 8),
            ("u:otherstrategy", "post", "alt-chain:" + "c" * 8),
            ("u:priorstage", "acquire", "corpus-chain:" + "d" * 8)])

        rec = _Recorder(con)
        got = CF._units_with_unchained_bodies(rec)
        assert got == {"u:free", "u:otherstrategy", "u:priorstage"}, got
        indexed = [s for s in rec.sql
                   if "idx_ct_post_corpus" in s and "NOT EXISTS" in s]
        assert indexed, rec.sql
        plan = " ".join(str(r[3]) for r in
                        con.execute("EXPLAIN QUERY PLAN " + indexed[0]))
        assert "idx_ct_post_corpus" in plan, plan

        cf = (ROOT / "tools" / "candidate_factory.py").read_text()
        db_src = (ROOT / "tools" / "db.py").read_text()
        assert "INDEXED BY idx_ct_post_corpus" in cf
        assert "CREATE INDEX IF NOT EXISTS idx_ct_post_corpus" in db_src
        assert "ON candidate_try(unit, strategy) WHERE stage='post'" in db_src
    finally:
        con.close()


def check_claim_race_cancels_pending_jobs():
    """DEFECT #1927: a lane heartbeat mid-wave must stop queued work.

    auto172_004550 selected 50 units whose leases orch_q_v5 held idle.  The lane beat
    them 104 s into the wave; all 50 workers returned skipped_claimed and the wave
    spent 465 s at zero CPU-s of useful work.  Once one worker reports the race, the
    parent must cancel every still-queued job the lane now holds.
    """
    import candidate_factory as CF

    class FakeFuture:
        def __init__(self, state="pending"):
            self.state = state
            self.cancelled = 0

        def done(self):
            return self.state in ("finished", "cancelled")

        def cancel(self):
            if self.state != "pending":
                return False
            self.state = "cancelled"
            self.cancelled += 1
            return True

    running = FakeFuture("running")
    queued_claimed = FakeFuture()
    queued_free = FakeFuture()
    finished = FakeFuture("finished")
    futures = {
        running: {"unit": "main:claimed_a"},
        queued_claimed: {"unit": "main:claimed_b"},
        queued_free: {"unit": "main:free"},
        finished: {"unit": "main:claimed_c"},
    }
    assert CF.cancel_claimed_pending(futures, {"main:claimed_a", "main:claimed_b"}) == 1
    assert queued_claimed.cancelled == 1, queued_claimed.state
    assert queued_free.cancelled == 0, queued_free.state
    assert running.cancelled == 0 and finished.cancelled == 0
    # A second refresh must not double-count a job that was already cancelled.
    assert CF.cancel_claimed_pending(futures, {"main:claimed_a", "main:claimed_b"}) == 0

    src = (ROOT / "tools" / "candidate_factory.py").read_text()
    assert "except CancelledError" in src
    # #2167: cancellations are accumulated into `lost`, then both the counter and the
    # reactive reserve are fed from that one number (no double counting, no pre-queue).
    assert "lost += cancel_claimed_pending(" in src
    assert 'counts["skipped_claimed"] += lost' in src
    assert "reserve.note_loss(lost)" in src
    assert "now_live" in src


def check_stale_atlas_truth_superseded_by_factory_body():
    """DEFECT #1930: a newer, better factory body must unblock the lane lease gate.

    auto173_010226 selected zero units while lanes could not lease 293 open units that
    the factory had already improved to 80%+.  atlas_truth freezes a 2026-11-02..11-11
    measurement (main:auto_fn_80058A14_text: stated 66.45 / measured 0.65), so the default
    --allow-overstated=off gate refused them even though candidate rows from 2026-11-23
    scored 82.82.  The refusal is only valid while the atlas row is the newest evidence.
    """
    import claim

    con = sqlite3.connect(":memory:")
    try:
        con.executescript(claim.SCHEMA)
        con.execute("CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT)")
        con.execute("CREATE TABLE queue(module TEXT, unit TEXT, blocker TEXT)")
        con.execute("CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, bytes INT, wall TEXT,"
                    " words_off INT, best_pct REAL, best_src TEXT, best_compiler TEXT,"
                    " best_flags TEXT, first_diff_off INT, retail_insn TEXT, cand_insn TEXT,"
                    " mislabel TEXT)")
        con.execute("CREATE TABLE atlas_truth(module TEXT, unit TEXT, measured_pct REAL,"
                    " measured_words_off INT, ok INT, ts REAL)")
        con.execute("CREATE TABLE candidate(unit TEXT, seq_exact REAL, ts REAL, path TEXT,"
                    " sha1 TEXT)")
        con.executemany("INSERT INTO unit VALUES (?,?,?,?)",
                        [("main", u, "asm", 100) for u in
                         ("superseded", "older_body", "equal_body")])
        atlas = [(u, 600, "no-compiling-body", 93, pct, "", "", "", 0, "", "", "")
                 for u, pct in (("superseded", 66.45), ("older_body", 60.0),
                                ("equal_body", 60.0))]
        con.executemany("INSERT INTO wall_atlas_unit VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)",
                        [(("main",) + row) for row in atlas])
        con.executemany("INSERT INTO atlas_truth VALUES (?,?,?,?,?,?)", [
            ("main", "superseded", 0.65, 195, 0, 100.0),
            ("main", "older_body", 5.0, 190, 0, 300.0),
            ("main", "equal_body", 5.0, 190, 0, 100.0),
        ])
        con.executemany("INSERT INTO candidate VALUES (?,?,?,?,?)", [
            ("main:superseded", 82.82, 200.0, "scratch/cand/w/superseded.c", "aaa"),
            ("main:older_body", 40.0, 200.0, "scratch/cand/w/older.c", "bbb"),
            ("main:equal_body", 60.0, 200.0, "scratch/cand/w/equal.c", "ccc"),
        ])

        rows, refused = claim._eligible(con, None, 10000, None, None, 10, False, 0)
        got = {r["unit"]: r for r in rows}
        assert "superseded" in got, (refused, list(got))
        assert got["superseded"]["current_pct"] == 82.82, got["superseded"]
        assert got["superseded"]["current_path"] == "scratch/cand/w/superseded.c"
        assert "older_body" not in got, got
        assert "equal_body" not in got, got
        assert refused == 2, refused

        src = (ROOT / "tools" / "claim.py").read_text()
        assert "def _superseding_candidate(" in src
        assert "and not superseded" in src
    finally:
        con.close()


def check_age_only_fresh_pool_defers_to_spendable_cycle():
    """DEFECT #1932: an old candidate row is not a spendable lever.

    auto174 pass 4 selected 50 units whose newest candidate rows were old, but which owned
    no unchained body and no newer ledger evidence (900-4,380 prior tries each).  It spent
    1,850 trials / 404 s reproducing the incumbent tuple on all 50 and stopped dry.  The
    productive passes 1-3 owned unchained bodies in 47/50, 7/41 and 2/2 of their units.
    When the age-only fresh pool has no lever but the wider pool does, the factory must
    defer it to the cycle so the cycle ranks the lever-bearing unit instead.
    """
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT,"
                " functions INT)")
    con.execute("CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT,"
                " installable INT DEFAULT 0, asm_block INT DEFAULT 0, built INT DEFAULT 0,"
                " path TEXT, sha1 TEXT)")
    con.execute("CREATE TABLE body_measure(unit TEXT, sha1 TEXT, post TEXT, size_equal INT,"
                " size_cand INT, size_retail INT, seq_exact REAL, ts REAL)")
    con.execute("CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)")
    con.execute("CREATE TABLE candidate_try(wave TEXT, unit TEXT, stage TEXT,"
                " strategy TEXT)")
    con.execute("CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL, topic TEXT,"
                " author TEXT, source TEXT)")
    con.execute("CREATE TABLE installable_handoff(unit TEXT, ts REAL, reason TEXT)")
    for name in ("__age_only_test", "__lever_cycle_test"):
        con.execute("INSERT INTO unit VALUES ('main', ?, 'asm', 100, 1)", (name,))
    # The age-only unit is old enough to leave `done`; it owns no unspent experiment.
    con.execute("INSERT INTO candidate VALUES ('oldwave', 'main:__age_only_test',"
                " ?, 0, 0, 0, 1, '', '')", (now - 10 * 3600,))
    # The lever unit was searched recently (so it is in `done`, not the fresh pool) but owns
    # a size-equal measured body with source that has never been chained.
    con.execute("INSERT INTO candidate VALUES ('recentwave', 'main:__lever_cycle_test',"
                " ?, 0, 0, 0, 1, '', '')", (now - 60,))
    con.execute("INSERT INTO body_measure VALUES ('main:__lever_cycle_test', 'aaa111', '',"
                " 1, 100, 100, 75.0, ?)", (now - 120,))
    con.execute("INSERT INTO w_cand_src VALUES ('main:__lever_cycle_test', 'aaa111',"
                " 'int x;\\n')")
    # A newer lane finding is a spendable lever, and keeps the one-unit cycle from being
    # withheld as the #1926 starved fallback tail.
    con.execute("INSERT INTO finding_unit VALUES ('main', '__lever_cycle_test', ?,"
                " 'lane_close', 'laneX', '')", (now - 30,))

    args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                              wave="age_gate_wave", force=False, include_claimed=True,
                              limit=0, no_reopen=True)
    names = [r["name"] for r in CF.select_units(con, args)]
    assert names == ["__lever_cycle_test"], names
    assert "__age_only_test" not in names, names

    src = (ROOT / "tools" / "candidate_factory.py").read_text()
    assert "AGE IS NOT A LEVER" in src
    assert "age_deferred = _fresh_full - _gate_levers" in src
    con.close()


def check_stored_cell_seed_spends_a_different_signature():
    """DEFECT #1945: a dry pass must price an unspent stored size-equal cell.

    auto178_032041 ended with units=0 while 16 open units owned a better size-equal cell
    under a different (sha1, compiler, flags, post) signature.  cand_search never adopts a
    stored cell for a size-equal incumbent, so the factory must spend it itself.  A cell
    with the incumbent's exact recipe is a memo hit and must be skipped; so must an asm
    transcription.  The surviving cell is priced with ITS OWN recipe, not the unit default.
    """
    import candidate_factory as CF
    import handlers.candidate as HC

    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT)",
        "CREATE TABLE best_candidate(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT,"
        " post TEXT, path TEXT, suffix TEXT, seq_exact REAL, ts REAL, installable INT,"
        " asm_block INT)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT,"
        " post TEXT, seq_exact REAL, size_equal INT, ts REAL)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT, suffix TEXT)",
        "CREATE TABLE candidate(unit TEXT, sha1 TEXT, asm_block INT, path TEXT)",
    ):
        con.execute(ddl)
    unit = "main:__stored_seed_test"
    con.execute("INSERT INTO unit VALUES ('main', '__stored_seed_test', 'asm', 100)")
    base_text = "void f(void) { int a; a = 1; }\n"
    cell_text = "void f(void) { int a; a = 2; }\n"
    # A matched unit whose stale 'asm' best_candidate row still claims a 100 % cell must not
    # take a seed slot: the live unit census owns the open set.
    closed = "main:__closed_stale_test"
    con.execute("INSERT INTO unit VALUES ('main', '__closed_stale_test', 'matched', 100)")
    con.execute("INSERT INTO best_candidate VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                (closed, "ddd", "GC/1.3", "[]", "", "", None, 50.0, 1.0, 0, 0))
    con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?)",
                (closed, "eee", "GC/1.3", "-O4,p", "", 100.0, 1, 2.0))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?,NULL)", (closed, "eee", cell_text))
    con.execute("INSERT INTO best_candidate VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                (unit, "aaa", "GC/1.3", '["-O4,p", "-Cpp_exceptions", "off"]',
                 "post-all", "", None, 87.84, 1.0, 0, 0))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?,NULL)", (unit, "aaa", base_text))
    # Same recipe as the incumbent, even though the flags are encoded as a shell line:
    # a re-measured memo cell, not a new lever.
    con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?)",
                (unit, "aaa", "GC/1.3", "-O4,p -Cpp_exceptions off", "post-all",
                 99.0, 1, 2.0))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?,NULL)", (unit, "aaa", cell_text))
    # The real lever: a different compiler and a better score.
    con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?)",
                (unit, "bbb", "GC/1.0", '["-O4,p", "-Cpp_exceptions", "off"]',
                 "post-all", 89.19, 1, 3.0))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?,NULL)", (unit, "bbb", cell_text))
    # An asm transcription is not a repairable source cell even at 100 %.
    con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?)",
                (unit, "ccc", "GC/2.6", "-O4,p", "post-all", 100.0, 1, 4.0))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?,NULL)", (unit, "ccc", cell_text))
    con.execute("INSERT INTO candidate VALUES (?,?,?,NULL)", (unit, "ccc", 1))

    assert CF._stored_cell_seed_order(con, {unit}) == [unit]
    cells = CF._stored_size_equal_cells(con, unit, {
        "sig": CF._stored_cell_sig("aaa", "GC/1.3",
                                   '["-O4,p", "-Cpp_exceptions", "off"]', "post-all"),
        "se": 87.84})
    assert [c["sha1"] for c in cells] == ["bbb"], cells

    captured = {}

    def _fake_experiment(unit_arg, **kwargs):
        assert unit_arg == unit, unit_arg
        captured.update(kwargs)
        return {"published": {"published": True}}

    saved = HC.experiment
    HC.experiment = _fake_experiment
    try:
        assert CF.stored_cell_lever_seed(con, [unit], "seed_wave", log=False) == [unit]
    finally:
        HC.experiment = saved
    assert captured.get("compiler") == "GC/1.0", captured
    assert captured.get("flags") == ["-O4,p", "-Cpp_exceptions", "off"], captured
    assert captured.get("post") == "post-all", captured
    assert captured.get("text") == base_text, captured
    assert captured.get("wave") == "seed_wave-stored", captured
    trials = captured.get("trials") or []
    assert len(trials) == 1 and trials[0]["text"] == cell_text, trials
    con.close()


def check_stored_cell_seed_refuses_wrong_bag_on_terminal_wall():
    """DEFECT #1948: a terminal bag wall must not price a wrong-bag stored cell.

    auto180_041209 spent 339.8 s in `post` chaining four bag-wall units and got two
    micro gains / zero installs.  The dry seeder had published cells whose own verdict
    already said the emitted section was not in retail.  A fixer chain cannot change
    an opcode bag, so only an equal-bag cell is spendable on such a wall; non-bag
    walls and equal-bag cells must keep their existing behaviour.
    """
    import candidate_factory as CF
    import handlers.candidate as HC

    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT)",
        "CREATE TABLE best_candidate(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT,"
        " post TEXT, path TEXT, suffix TEXT, seq_exact REAL, ts REAL, installable INT,"
        " asm_block INT)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT,"
        " post TEXT, seq_exact REAL, size_equal INT, multiset_equal INT, ts REAL)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT, suffix TEXT)",
        "CREATE TABLE candidate(unit TEXT, sha1 TEXT, asm_block INT, path TEXT)",
        "CREATE TABLE source_wall_handoff(unit TEXT, wall_class TEXT, wave TEXT,"
        " ts REAL, seq_exact REAL, residual_blocks INT, built_sha1 TEXT, compiler TEXT,"
        " flags TEXT, lever TEXT)",
    ):
        con.execute(ddl)
    bag = "main:__bag_wall_stored_test"
    equal_bag = "main:__bag_equal_stored_test"
    section = "main:__section_wall_stored_test"
    for unit in (bag, equal_bag, section):
        module, name = unit.split(":", 1)
        con.execute("INSERT INTO unit VALUES (?,?,?,?)", (module, name, "asm", 100))
        cls = "section-source" if unit == section else "bag-source"
        con.execute(
            "INSERT INTO source_wall_handoff VALUES (?,?,?,?,?,?,?,?,?,?)",
            (unit, cls, "wall_wave", 10.0, 40.0, 5, "aaa", "GC/1.3", "[]", "wall"))
        con.execute(
            "INSERT INTO best_candidate VALUES (?,?,?,?,?,?,?,?,?,?,?)",
            (unit, "aaa", "GC/1.3", '["-O4,p"]', "", "", None, 40.0, 1.0, 0, 0))
        con.execute(
            "INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?,?)",
            (unit, "aaa", "GC/1.3", '["-O4,p"]', "", 40.0, 1, 0, 1.0))
        con.execute("INSERT INTO w_cand_src VALUES (?,?,?,NULL)",
                    (unit, "aaa", "void f(void) { int a; a = 1; }\n"))
    # Highest-scoring cell on the bag wall is a wrong-bag cell: it must be refused.
    con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?,?)",
                (bag, "bbb", "GC/1.0", "-O4,p", "", 90.0, 1, 0, 2.0))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?,NULL)",
                (bag, "bbb", "void f(void) { int a; a = 2; }\n"))
    # An equal-bag cell is still a lever on that same wall.
    con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?,?)",
                (equal_bag, "ccc", "GC/1.0", "-O4,p", "", 60.0, 1, 1, 2.0))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?,NULL)",
                (equal_bag, "ccc", "void f(void) { int a; a = 3; }\n"))
    # A non-bag wall keeps its old behaviour even when the cell's bag is wrong.
    con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?,?)",
                (section, "ddd", "GC/1.0", "-O4,p", "", 70.0, 1, 0, 2.0))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?,NULL)",
                (section, "ddd", "void f(void) { int a; a = 4; }\n"))

    walled = {bag, equal_bag, section}
    bag_walls = CF.terminal_bag_source_walls(con, walled)
    assert bag_walls == {bag, equal_bag}, bag_walls
    best = {"sig": CF._stored_cell_sig("aaa", "GC/1.3", '["-O4,p"]', ""),
            "se": 40.0}
    assert CF._stored_size_equal_cells(
        con, bag, best, bag_source_wall=True) == []
    assert [c["sha1"] for c in CF._stored_size_equal_cells(
        con, bag, best, bag_source_wall=False)] == ["bbb"]
    assert [c["sha1"] for c in CF._stored_size_equal_cells(
        con, equal_bag, best, bag_source_wall=True)] == ["ccc"]
    assert bag not in CF._stored_cell_seed_order(con, walled, bag_walls)
    assert equal_bag in CF._stored_cell_seed_order(con, walled, bag_walls)
    assert section in CF._stored_cell_seed_order(con, walled, bag_walls)

    seen = []

    def _fake_experiment(unit_arg, **kwargs):
        seen.append((unit_arg, kwargs["trials"][0]["label"]))
        return {"published": {"published": True}}

    saved = HC.experiment
    HC.experiment = _fake_experiment
    try:
        published = CF.stored_cell_lever_seed(
            con, [bag, equal_bag, section], "seed_wave", log=False,
            bag_walls=bag_walls)
    finally:
        HC.experiment = saved
    assert published == [equal_bag, section], published
    assert seen == [(equal_bag, "stored:ccc"), (section, "stored:ddd")], seen
    con.close()


def check_equal_bag_cell_at_exact_100_is_a_seed_lever():
    """DEFECT #1953: `se + 0.5` is unreachable at se=100.

    auto184_070550 stopped dry while main:auto_fn_800355F8_text owned 098d02ec28 /
    95f20ed0be and main:auto_fn_800672D8_text owned a new-sig 675885bb9a: equal-bag,
    size-equal cells at exactly seq=100 with a NEW recipe signature and zero prior
    tries.  The seeder must be able to price them - the lever is the recipe, not a
    sequence gain.  A wrong-bag cell at the same score must still be refused.
    """
    import candidate_factory as CF
    import handlers.candidate as HC

    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT)",
        "CREATE TABLE best_candidate(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT,"
        " post TEXT, path TEXT, suffix TEXT, seq_exact REAL, ts REAL, installable INT,"
        " asm_block INT)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT,"
        " post TEXT, seq_exact REAL, size_equal INT, multiset_equal INT, ts REAL)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT, suffix TEXT)",
        "CREATE TABLE candidate(unit TEXT, sha1 TEXT, asm_block INT, path TEXT)",
        "CREATE TABLE candidate_try(wave TEXT, unit TEXT, stage TEXT, strategy TEXT,"
        " improved INT, ts REAL)",
    ):
        con.execute(ddl)
    unit = "main:__exact100_seed_test"
    con.execute("INSERT INTO unit VALUES ('main','__exact100_seed_test','asm',100)")
    con.execute("INSERT INTO best_candidate VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                (unit, "aaa", "GC/1.3", '["-O4,p"]', "", "", None, 100.0, 1.0, 0, 0))
    con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?,?)",
                (unit, "aaa", "GC/1.3", '["-O4,p"]', "", 100.0, 1, 1, 1.0))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?,NULL)",
                (unit, "aaa", "void f(void) { int a; a = 1; }\n"))
    # Equal-bag cell at exactly 100 under a NEW recipe: the spendable lever.
    con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?,?)",
                (unit, "ccc", "GC/1.1p1", '["-O4,p"]', "", 100.0, 1, 1, 2.0))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?,NULL)",
                (unit, "ccc", "void f(void) { int a; a = 2; }\n"))
    # Same score but WRONG bag: still refused even without a wall gate.
    con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?,?)",
                (unit, "bbb", "GC/1.0", '["-O4,p"]', "", 100.0, 1, 0, 2.0))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?,NULL)",
                (unit, "bbb", "void f(void) { int a; a = 3; }\n"))
    # Equal bag below the incumbent is not a lever.
    con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?,?)",
                (unit, "ddd", "GC/1.2.5n", '["-O4,s"]', "", 99.0, 1, 1, 2.0))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?,NULL)",
                (unit, "ddd", "void f(void) { int a; a = 4; }\n"))

    best = {"sig": CF._stored_cell_sig("aaa", "GC/1.3", '["-O4,p"]', ""),
            "se": 100.0}
    cells = CF._stored_size_equal_cells(con, unit, best)
    assert [c["sha1"] for c in cells] == ["ccc"], cells
    assert unit in CF._stored_cell_seed_order(con, {unit})

    seen = []

    def _fake_experiment(unit_arg, **kwargs):
        seen.append((unit_arg, kwargs["trials"][0]["label"]))
        return {"published": {"published": True}}

    saved = HC.experiment
    HC.experiment = _fake_experiment
    try:
        published = CF.stored_cell_lever_seed(con, [unit], "seed_wave", log=False)
    finally:
        HC.experiment = saved
    assert published == [unit], published
    assert seen == [(unit, "stored:ccc")], seen
    con.close()


def check_stored_seed_memo_boxes_a_terminal_verdict():
    """DEFECT #1954: a terminal seeder verdict is priced once, not recompiled forever.

    auto185_072950 priced stored:098d02ec / stored:675885bb and got the same terminal
    `extab ... symbol .text ... metadata differs` the packaging tail already gave in
    auto181_050151 / auto174_012304.  Once seeder sub-waves count as lever spends, an
    unmemoized cell would buy an infinite productive loop on those two units.
    """
    import candidate_factory as CF
    import handlers.candidate as HC

    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE best_candidate(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT,"
        " post TEXT, path TEXT, suffix TEXT, seq_exact REAL, ts REAL, installable INT,"
        " asm_block INT)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT,"
        " post TEXT, seq_exact REAL, size_equal INT, multiset_equal INT, ts REAL)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT, suffix TEXT)",
        "CREATE TABLE candidate(unit TEXT, sha1 TEXT, asm_block INT, path TEXT)",
    ):
        con.execute(ddl)
    unit = "main:__seed_memo_test"
    con.execute("INSERT INTO best_candidate VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                (unit, "aaa", "GC/1.3", '["-O4,p"]', "", "", None, 100.0, 1.0, 0, 0))
    con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?,?)",
                (unit, "aaa", "GC/1.3", '["-O4,p"]', "", 100.0, 1, 1, 1.0))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?,NULL)",
                (unit, "aaa", "void f(void) { int a; a = 1; }\n"))
    con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?,?)",
                (unit, "ccc", "GC/1.1p1", '["-O4,p"]', "", 100.0, 1, 1, 2.0))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?,NULL)",
                (unit, "ccc", "void f(void) { int a; a = 2; }\n"))

    verdict = "extab: contents differ; symbol .text in .text metadata differs"
    calls: list[str] = []

    def _fake_experiment(unit_arg, **kwargs):
        calls.append(kwargs["trials"][0]["label"])
        return {"published": {"published": False},
                "rows": [{"not_installable": [verdict]}]}

    saved = HC.experiment
    HC.experiment = _fake_experiment
    try:
        assert CF.stored_cell_lever_seed(con, [unit], "seed_wave", log=False,
                                         bag_walls=set()) == []
        assert calls == ["stored:ccc"], calls
        assert con.execute("SELECT count(*) FROM seeder_failure_memo").fetchone()[0] == 1
        calls.clear()

        def _must_not_run(unit_arg, **kwargs):
            raise AssertionError("terminal stored cell was re-priced")

        HC.experiment = _must_not_run
        wave2_published = CF.stored_cell_lever_seed(con, [unit], "seed_wave2", log=False,
                                                    bag_walls=set())
    finally:
        HC.experiment = saved
    assert wave2_published == [], wave2_published
    assert calls == [], calls
    con.close()


def check_stored_seed_budget_reaches_live_cells_past_dead_units():
    """#2162: a dead wall cell must not consume a dry pass's seed budget.

    auto197_105753 selected only five terminal wall units.  Its six-slot stored seeder
    priced six dead cells (four memoized/refused, two wrong-bag) and published nothing,
    while 19 free units owned live unspent size-equal cells that were never attempted.
    Ranking must filter the seeder's exact memo key, and the spend loop must walk past
    dead units with a cap on REAL experiments, not a cap on list positions.
    """
    import candidate_factory as CF
    import handlers.candidate as HC

    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT)",
        "CREATE TABLE best_candidate(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT,"
        " post TEXT, path TEXT, suffix TEXT, seq_exact REAL, ts REAL, installable INT,"
        " asm_block INT)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT,"
        " post TEXT, seq_exact REAL, size_equal INT, multiset_equal INT, ts REAL)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT, suffix TEXT)",
        "CREATE TABLE candidate(unit TEXT, sha1 TEXT, asm_block INT, path TEXT)",
    ):
        con.execute(ddl)

    def _add(unit: str, cell_sha: str, seq: float) -> None:
        con.execute("INSERT INTO unit VALUES ('main', ?, 'asm', 100)",
                    (unit.split(":", 1)[1],))
        con.execute("INSERT INTO best_candidate VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                    (unit, "aaa", "GC/1.3", '["-O4,p"]', "", "", None, 50.0,
                     1.0, 0, 0))
        con.execute("INSERT INTO w_cand_src VALUES (?,?,?,NULL)",
                    (unit, "aaa", "void f(void) { int a; a = 1; }\n"))
        con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?,?)",
                    (unit, cell_sha, "GC/1.1", '["-O4,p"]', "", seq, 1, 1, 2.0))
        con.execute("INSERT INTO w_cand_src VALUES (?,?,?,NULL)",
                    (unit, cell_sha, "void f(void) { int a; a = 2; }\n"))

    dead = []
    for i in range(1, 7):
        name = f"__dead_seed_{i}"
        unit = f"main:{name}"
        cell = f"bbb{i}"
        _add(unit, cell, 100.0)   # a bigger gain than the live cell: ranked first
        sig = CF._stored_cell_sig(cell, "GC/1.1", '["-O4,p"]', "")
        CF._seeder_memo_put(con, CF._seeder_memo_key(unit, f"aaa|{sig}"),
                            unit, str(sig), "terminal stored seed verdict")
        dead.append(unit)
    live = "main:__live_seed"
    _add(live, "bbblive", 60.0)

    saved_budget = CF.STORED_SEED_MAX_UNITS
    saved = HC.experiment
    calls: list[str] = []
    try:
        CF.STORED_SEED_MAX_UNITS = 6
        assert CF._stored_cell_seed_order(con, set()) == [live], (
            CF._stored_cell_seed_order(con, set()))

        # One REAL experiment is allowed; the six dead units before it must cost none.
        CF.STORED_SEED_MAX_UNITS = 1

        def _fake_experiment(unit_arg, **kwargs):
            calls.append(kwargs["trials"][0]["label"])
            return {"published": {"published": True}}

        HC.experiment = _fake_experiment
        published = CF.stored_cell_lever_seed(con, dead + [live], "seed_wave",
                                              log=False, bag_walls=set())
    finally:
        HC.experiment = saved
        CF.STORED_SEED_MAX_UNITS = saved_budget
    assert published == [live], published
    assert calls == ["stored:bbblive"], calls
    con.close()


def check_zero_score_is_not_a_phantom_stored_cell():
    """#2163: a legitimate seq_exact of 0.0 must not become a missing score.

    auto198_113644 stopped dry with 19 units ranked as owning unspent stored
    size-equal cells.  Every one was a built=0/seq=0 incumbent whose only cell was
    the same sha1 under a different recipe at seq=0.  `float(best['se'] or -1.0)`
    turned the incumbent's 0.0 into -1.0, so the higher-cell predicate admitted
    those phantoms.  The seeder priced them, accumulated 38 memo rows and published
    nothing.  Keep seq=0.0 exact: only a wrong-bag equal score is inadmissible,
    while a genuinely higher cell and the #1953 equal-bag lever stay spendable.
    """
    import candidate_factory as CF

    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT)",
        "CREATE TABLE best_candidate(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT,"
        " post TEXT, path TEXT, suffix TEXT, seq_exact REAL, ts REAL, installable INT,"
        " asm_block INT)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT,"
        " post TEXT, seq_exact REAL, size_equal INT, multiset_equal INT, ts REAL)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT, suffix TEXT)",
        "CREATE TABLE candidate(unit TEXT, sha1 TEXT, asm_block INT, path TEXT)",
    ):
        con.execute(ddl)

    phantom = "main:__zero_score_phantom"
    live = "main:__zero_score_live"
    for unit in (phantom, live):
        module, name = unit.split(":", 1)
        con.execute("INSERT INTO unit VALUES (?,?,?,?)", (module, name, "asm", 100))
        con.execute("INSERT INTO best_candidate VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                    (unit, "aaa", "GC/1.3", '["-O4,p"]', "", "", None, 0.0, 1.0, 0, 0))
        con.execute("INSERT INTO w_cand_src VALUES (?,?,?,NULL)",
                    (unit, "aaa", "void f(void) { int a; a = 1; }\n"))
    # The phantom: same sha1 as the incumbent, different recipe, measured at the
    # incumbent's legitimate 0.0 with a wrong bag.  se=-1.0 used to admit it.
    con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?,?)",
                (phantom, "aaa", "GC/1.1", '["-O4,p"]', "", 0.0, 1, 0, 2.0))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?,NULL)",
                (phantom, "aaa", "void f(void) { int a; a = 2; }\n"))
    # A real higher cell and an equal-bag zero-score cell stay spendable at se=0.
    con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?,?)",
                (live, "bbb", "GC/1.1", '["-O4,p"]', "", 60.0, 1, 0, 3.0))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?,NULL)",
                (live, "bbb", "void f(void) { int a; a = 2; }\n"))
    con.execute("INSERT INTO body_measure VALUES (?,?,?,?,?,?,?,?,?)",
                (live, "ccc", "GC/1.2", '["-O4,p"]', "", 0.0, 1, 1, 4.0))
    con.execute("INSERT INTO w_cand_src VALUES (?,?,?,NULL)",
                (live, "ccc", "void f(void) { int a; a = 3; }\n"))

    assert CF._score_or_default(0.0) == 0.0
    assert CF._score_or_default(None) == -1.0
    assert CF._score_or_default("") == -1.0

    best = {"sig": CF._stored_cell_sig("aaa", "GC/1.3", '["-O4,p"]', ""),
            "se": 0.0}
    assert CF._stored_size_equal_cells(con, phantom, best) == []
    cells = CF._stored_size_equal_cells(con, live, best, limit=4)
    assert [c["sha1"] for c in cells] == ["bbb", "ccc"], cells

    rank = CF._stored_cell_seed_order(con, set(), set())
    assert phantom not in rank, rank
    assert live in rank, rank

    src = (ROOT / "tools" / "candidate_factory.py").read_text()
    assert 'float(best.get("se") or -1.0)' not in src
    con.close()


def check_claim_reserve_units_are_disjoint_and_quiet():
    """DEFECT #1947: a claim race must queue unclaimed replacements, not lose the slots.

    auto179_034220 selected 50 units and 45 were claimed before the workers ran; only 5
    units produced rows (2 micro gains, 0 material).  The reserve selection must exclude
    the primary units, keep the wave limit, and suppress duplicate reopen notices.
    """
    import argparse

    import candidate_factory as CF

    calls = {}

    def _fake_select(con, args):
        calls["exclude"] = set(getattr(args, "exclude", None) or ())
        calls["log_reopen"] = getattr(args, "log_reopen", None)
        calls["limit"] = getattr(args, "limit", None)
        calls["no_seed"] = getattr(args, "_no_seed", None)
        return [
            {"module": "main", "name": "a"},
            {"module": "main", "name": "b"},
            {"module": "main", "name": "a"},
        ]

    saved = CF.select_units
    CF.select_units = _fake_select
    args = argparse.Namespace(limit=50, include_claimed=False, units=None, plan=False,
                              wave="reserve_wave")
    try:
        out = CF.claim_reserve_units(None, args, ["main:a"])
    finally:
        CF.select_units = saved
    assert out == ["main:b"], out
    assert calls["exclude"] == {"main:a"}, calls
    assert calls["log_reopen"] is False, calls
    assert calls["limit"] == 50, calls
    # #2166: an advisory refill must not price a second seed budget for the same wave.
    assert calls["no_seed"] is True, calls

    args.include_claimed = True
    assert CF.claim_reserve_units(None, args, []) == []


def check_claim_reserve_is_lazy_and_one_for_one():
    """#2167: a 50-unit pass must not queue a second 50 before a claim race is seen.

    auto200_131437 and auto201_155450 both printed `selected=50, reserve=50, queued=100`
    with `skipped_claimed=0`, doubling every rolling pass.  The reserve must stay unpriced
    until a worker reports a loss, then supply exactly one disjoint replacement per slot.
    """
    import argparse

    import candidate_factory as CF

    calls: list[tuple] = []
    submitted: list[dict] = []

    def _fake_reserve(con, args, selected):
        calls.append((tuple(selected), args.limit))
        return ["main:r1", "main:r2", "main:r3"]

    saved = CF.claim_reserve_units
    CF.claim_reserve_units = _fake_reserve
    args = argparse.Namespace(limit=50, include_claimed=False, units=None, plan=False,
                              wave="reactive_wave")
    try:
        q = CF.ClaimReserveQueue(None, args, ["main:a", "main:b"],
                                 lambda u: {"unit": u}, submitted.append)
        assert (q.lost, q.submitted) == (0, 0)
        assert q.note_loss(1) == 1
        assert submitted == [{"unit": "main:r1"}], submitted
        assert q.note_loss(2) == 2
        assert submitted == [{"unit": "main:r1"}, {"unit": "main:r2"},
                             {"unit": "main:r3"}], submitted
        assert calls == [(("main:a", "main:b"), 50)], calls
        assert q.note_loss(1) == 0  # the single selection is exhausted, no second price
        assert len(calls) == 1 and len(submitted) == 3, (calls, submitted)

        args.include_claimed = True
        q2 = CF.ClaimReserveQueue(None, args, ["main:a"], lambda u: {"unit": u},
                                  submitted.append)
        assert q2.note_loss(5) == 0
        assert len(submitted) == 3 and len(calls) == 1
    finally:
        CF.claim_reserve_units = saved

    src = (ROOT / "tools" / "candidate_factory.py").read_text()
    assert "queued_full = full + reserve_full" not in src
    assert "ClaimReserveQueue(con, a, full" in src


def check_select_units_exclude_keeps_the_reserve_disjoint():
    """The reserve attribute must filter the real selection pool, not just the helper."""
    import argparse

    import candidate_factory as CF

    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT,"
                " functions INT)")
    con.execute("CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT)")
    for name in ("__keep_test", "__skip_test"):
        con.execute("INSERT INTO unit VALUES ('main', ?, 'asm', 100, 1)", (name,))
    args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                              wave="reserve_wave", force=False, include_claimed=True,
                              limit=0, exclude={"main:__skip_test"})
    names = {r["name"] for r in CF.select_units(con, args)}
    assert names == {"__keep_test"}, names
    con.close()


def check_experiment_publishes_a_ledger_gain_when_the_local_baseline_ties():
    """DEFECT #2145: an equal local tuple can still beat the LEDGER's best tuple.

    auto192_002952 priced m4:fn_8_1AEA0's stored size-equal cell under GC/1.3.  The trial
    and its in-call baseline both measured 100/100, so `improved` was false and the body was
    discarded - even though the published best was 89.86.  The starved tail then published
    nothing and the supervisor stopped on selected=0.  A ledger-level gain must publish.
    """
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import handlers.candidate as MOD
    import paths

    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE candidate(wave TEXT, unit TEXT, asm_block INT, size_equal INT,"
                " multiset_equal INT, seq_exact REAL, folded_exact REAL, residual_blocks INT,"
                " section_gap INT, ts REAL, path TEXT)")
    con.execute("CREATE TABLE candidate_try(wave TEXT, unit TEXT, stage TEXT, strategy TEXT,"
                " src_sha1 TEXT, built INT, objective TEXT, improved INT, installable INT,"
                " cost_s REAL, verdict TEXT, ts REAL)")
    con.execute("CREATE TABLE candidate_wave(wave TEXT, started REAL, finished REAL,"
                " units INT, exact INT, installable INT, params_json TEXT)")
    con.execute("INSERT INTO candidate VALUES ('old', 'm4:fn_8_1AEA0', 0, 1, 0, 89.86,"
                " 90.7, 40, 0, 100.0, 'scratch/cand/auto192_001220/m4/old.c')")
    # The current wave's row is NOT a prior reference: without the wave filter the trial
    # would be compared against its own measurement and every gain would look like a tie.
    con.execute("INSERT INTO candidate VALUES ('diag2145', 'm4:fn_8_1AEA0', 0, 1, 1, 100.0,"
                " 100.0, 3, 0, 200.0, 'scratch/cand/diag2145/m4/current.c')")

    captured: dict = {}

    def fake_publish(unit, text, **kwargs):
        captured["unit"] = unit
        captured.update(kwargs)
        return {"published": True, "exact": False}

    def fake_one(payload):
        _full, path, _compiler, _flags, _post, _record = payload
        row = {"built": 1, "installable": 0, "size_equal": 1, "multiset_equal": 1,
               "seq_exact": 100.0, "folded_exact": 100.0, "residual_blocks": 3,
               "section_gap": 0, "not_installable": [],
               "label": "base" if ".base" in str(path) else "stored:f1ca2869"}
        return row

    body_sweep = types.ModuleType("body_sweep")
    body_sweep.one = fake_one
    matcher = types.ModuleType("match")
    matcher.stage_suffix = lambda module, name, text, suffix=None: ".c"
    publisher = types.ModuleType("handlers.publish")
    publisher.publish_measured_body = fake_publish

    class _NoClose:
        """experiment() closes its connection; keep the fixture's in-memory DB alive."""

        def __init__(self, inner):
            self._inner = inner

        def __getattr__(self, name):
            return getattr(self._inner, name)

        def close(self):
            pass

    saved_modules = {name: sys.modules.get(name)
                     for name in ("body_sweep", "match", "handlers.publish")}
    saved_connect = MOD._connect
    saved_resolve = paths.resolve_unit
    saved_root = paths.ROOT
    try:
        sys.modules["body_sweep"] = body_sweep
        sys.modules["match"] = matcher
        sys.modules["handlers.publish"] = publisher
        MOD._connect = lambda: _NoClose(con)
        paths.ROOT = ROOT / "scratch" / "tmp" / "tests" / "diag2145"
        paths.resolve_unit = lambda name: {"module": "m4", "unit": "fn_8_1AEA0",
                                           "row": {"status": "asm"}}
        # `text=` also supplies the in-call baseline. The real seeder passes `base=`, so no
        # second _connect() is opened to find a path; the fake connection must stay usable.
        result = MOD.experiment("m4:fn_8_1AEA0",
                                trials=[{"label": "stored:f1ca2869", "text": "int x;"}],
                                text="int x;", compiler="GC/1.3", flags=[], post="",
                                wave="diag2145")
        # The trial ties its local baseline but beats the ledger: its provenance row must
        # say improved so pass_progress can tell this from a stored-body re-measurement.
        flags = [int(r[0]) for r in con.execute(
            "SELECT improved FROM candidate_try WHERE wave=? AND unit=?",
            ("diag2145", "m4:fn_8_1AEA0"))]
    finally:
        for name, value in saved_modules.items():
            if value is None:
                sys.modules.pop(name, None)
            else:
                sys.modules[name] = value
        MOD._connect = saved_connect
        paths.resolve_unit = saved_resolve
        paths.ROOT = saved_root
        con.close()

    assert result["improved"] is False, result
    assert result["ledger_gain"] is True, result
    assert result["publishable"] is True, result
    assert captured.get("unit") == "m4:fn_8_1AEA0", captured
    assert captured.get("row", {}).get("seq_exact") == 100.0, captured
    assert captured.get("previous", {}).get("seq_exact") == 89.86, captured
    assert result.get("prior", {}).get("objective") == [1, 0, 89.86, 90.7, -40, 0], result
    assert (result.get("published") or {}).get("published") is True, result
    assert flags == [1], flags


def check_publish_gate_refuses_an_equal_ledger_tuple():
    """A new recipe with the SAME tuple is a re-measurement, not a lever."""
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.candidate import publish_worthy

    row = {"built": 1, "installable": 0, "size_equal": 1, "multiset_equal": 1,
           "seq_exact": 100.0, "folded_exact": 100.0, "residual_blocks": 3,
           "section_gap": 0}
    tie = (1, 1, 100.0, 100.0, -3, 0)
    worse = (1, 1, 89.86, 90.7, -40, 0)
    assert publish_worthy(row, tie, tie) is False
    assert publish_worthy(row, tie, worse) is True
    assert publish_worthy(dict(row, installable=1), tie, tie) is True
    assert publish_worthy(dict(row, built=0), tie, worse) is False
    # DEFECT #2261: the ledger is the baseline once it owns the unit.  A body that ties the
    # published best is not a lever even when it beats a worse local base - that let the
    # piece seeder re-publish one 14.74 % body five times in 24 h.
    assert publish_worthy(row, worse, tie) is False
    # The local base decides only while the unit has no ledger row at all.
    assert publish_worthy(row, worse, None) is True
    assert publish_worthy(row, tie, None) is False


def _wall_gate_fixture(names):
    """Minimal open pool for the source-wall gate reproducers."""
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT,"
        " functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT,"
        " seq_exact REAL, size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
        "CREATE TABLE candidate_try(unit TEXT, wave TEXT, stage TEXT, strategy TEXT)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL,"
        " size_equal INT, ts REAL, size_cand INT, size_retail INT, post TEXT)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
        "CREATE TABLE installable_handoff(unit TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL, wall TEXT,"
        " size_match INT)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL, topic TEXT,"
        " author TEXT, source TEXT)",
    ):
        con.execute(ddl)
    for name in names:
        con.execute("INSERT INTO unit VALUES ('main',?,'asm',100,1)", (name,))
    return con


def check_source_wall_gate_exempts_units_that_own_an_unchained_body():
    """auto216: the source-wall gate emptied the whole 744-unit pool.

    `stagnant_tuple_units` grew to cover 715 of 744 open units, so `gated_source_walls`
    removed every candidate: `--limit 10` selected 1/2/4 units on three consecutive passes
    and seven of eight workers had nothing to run.  191 of those units still owned a
    source-backed, size-equal body that was MEASURED and never chained - the exact
    experiment the ladder exists to spend, and `_units_with_unchained_bodies` says
    saturation is "a reason to CHANGE the experiment, never to drop the unit".

    The lift is narrow: only the ROW filter may drop a gated unit that owns an unspent
    unchained body.  `wall_blocked` keeps full membership so the seeder gates, the close
    frontier and #2226's wrong-bag protection still see every wall.
    """
    import candidate_factory as CF

    names = [f"__gate_lift_{i}" for i in range(5)]
    pool = {f"main:{n}" for n in names}
    exempt = {f"main:{names[0]}", f"main:{names[1]}", f"main:{names[2]}"}
    con = _wall_gate_fixture(names)
    returned = set(pool)

    def fake_gate(con_, wall_ts=None, composition=None):
        # Mirror the real contract: the full wall set is the return value, and the pool
        # subset is reported through `composition` only.
        if composition is not None:
            composition.clear()
            composition.update({"stagnant_tuple": set(returned)})
        return set(returned)

    saved = (CF.gated_source_walls, CF.stagnant_tuple_units,
             CF._units_with_unchained_bodies, CF._ladder_saturated_units,
             CF.spendable_information_frontier_units)
    CF.gated_source_walls = fake_gate
    CF.stagnant_tuple_units = lambda con_: {u: 1.0 for u in pool}
    CF._units_with_unchained_bodies = lambda con_: set(exempt)
    CF._ladder_saturated_units = lambda con_: set()
    CF.spendable_information_frontier_units = lambda *a, **k: set()
    try:
        args = argparse.Namespace(
            status="all", class_=None, module=None, order="shuffled", wave="gate_lift_w",
            force=False, include_claimed=True, limit=10, no_reopen=True,
            log_reopen=False, _no_seed=True)
        out = CF.select_units(con, args)
    finally:
        (CF.gated_source_walls, CF.stagnant_tuple_units,
         CF._units_with_unchained_bodies, CF._ladder_saturated_units,
         CF.spendable_information_frontier_units) = saved
        con.close()

    got = {f"{r['module']}:{r['name']}" for r in out}
    assert got == exempt, (got, exempt)
    # The gate's own return value was never mutated: downstream seeder gates still see the
    # full wall set, so #2226 cannot regress into a wrong-bag seed.
    assert returned == pool, returned


def check_bag_source_walls_are_not_exempted_by_wrong_bag_bodies():
    """#2237: a terminal bag wall needs a bag-equal body, not just an unchained one.

    auto244_110302 selected 41 units; all 41 were terminal bag-source walls and all 21,263
    of their unchained bodies had multiset_equal=0.  The #1825 exemption admitted them and
    3,038.1 CPU-s of fixer chains produced zero installable bodies.  A bag wall is the one
    wall a chain cannot move, so only a bag-equal body may re-open it.
    """
    import contextlib
    import io

    import candidate_factory as CF

    names = [f"__bag_exempt_{i}" for i in range(3)]
    pool = {f"main:{n}" for n in names}
    bag_terminal = {f"main:{names[0]}", f"main:{names[1]}"}
    bag_ok = {f"main:{names[1]}"}          # this one owns a body that can move the wall
    want = {f"main:{names[1]}", f"main:{names[2]}"}
    con = _wall_gate_fixture(names)

    def fake_gate(con_, wall_ts=None, composition=None):
        if composition is not None:
            composition.clear()
            composition.update({"stagnant_tuple": set(pool)})
        return set(pool)

    saved = (CF.gated_source_walls, CF.stagnant_tuple_units,
             CF._units_with_unchained_bodies, CF._units_with_unchained_bag_ok_bodies,
             CF.terminal_bag_source_walls, CF._ladder_saturated_units,
             CF.spendable_information_frontier_units)
    CF.gated_source_walls = fake_gate
    CF.stagnant_tuple_units = lambda con_: {u: 1.0 for u in pool}
    CF._units_with_unchained_bodies = lambda con_: set(pool)
    CF._units_with_unchained_bag_ok_bodies = lambda con_: set(bag_ok)
    CF.terminal_bag_source_walls = lambda con_, walled=None: set(bag_terminal)
    CF._ladder_saturated_units = lambda con_: set()
    CF.spendable_information_frontier_units = lambda *a, **k: set()
    try:
        args = argparse.Namespace(
            status="all", class_=None, module=None, order="shuffled", wave="bag_exempt_w",
            force=False, include_claimed=True, limit=10, no_reopen=True,
            log_reopen=True, _no_seed=True)
        report = io.StringIO()
        with contextlib.redirect_stdout(report):
            out = CF.select_units(con, args)
    finally:
        (CF.gated_source_walls, CF.stagnant_tuple_units,
         CF._units_with_unchained_bodies, CF._units_with_unchained_bag_ok_bodies,
         CF.terminal_bag_source_walls, CF._ladder_saturated_units,
         CF.spendable_information_frontier_units) = saved
        con.close()

    got = {f"{r['module']}:{r['name']}" for r in out}
    assert got == want, (got, want)
    assert "1 terminal bag-source wall unit(s) kept deferred" in report.getvalue(), \
        report.getvalue()
    src = (ROOT / "tools" / "candidate_factory.py").read_text()
    assert "bag_ok = _units_with_unchained_bag_ok_bodies(con)" in src


def check_source_wall_exhaustion_names_the_gate_that_owns_the_pool():
    """A gate that owns the entire pool must say so, not just "cycle exhausted".

    auto216's stop row carried `selection_exhaustion` with `source_walls_deferred=803` and
    nothing about the 744-unit pool the gate had just removed, so the only visible symptom
    was `selected=1`.  Report pool-before / exempt / pool-after and the owning component.
    """
    import contextlib
    import io
    import json

    import candidate_factory as CF

    names = [f"__gate_owner_{i}" for i in range(4)]
    pool = {f"main:{n}" for n in names}
    con = _wall_gate_fixture(names)
    comp: dict[str, set[str]] = {}

    saved = (CF._units_with_unchained_bodies, CF._ladder_saturated_units,
             CF.spendable_information_frontier_units)
    CF._units_with_unchained_bodies = lambda con_: set()
    CF._ladder_saturated_units = lambda con_: set()
    CF.spendable_information_frontier_units = lambda *a, **k: set()
    try:
        # Exercise the REAL gate: a repeated tuple with no spendable newer evidence is
        # exactly the auto216 composition.  `stagnant_tuple_units` is the only component.
        saved_tuple = CF.stagnant_tuple_units
        CF.stagnant_tuple_units = lambda con_: {u: 1.0 for u in pool}
        try:
            gated = CF.gated_source_walls(con, composition=comp)
        finally:
            CF.stagnant_tuple_units = saved_tuple
        assert gated == pool, gated
        assert set(comp.get("stagnant_tuple") or ()) == pool, comp

        args = argparse.Namespace(
            status="all", class_=None, module=None, order="shuffled", wave="gate_owner_w",
            force=False, include_claimed=True, limit=10, no_reopen=True,
            log_reopen=True, _no_seed=True)
        CF.stagnant_tuple_units = lambda con_: {u: 1.0 for u in pool}
        try:
            report = io.StringIO()
            with contextlib.redirect_stdout(report):
                out = CF.select_units(con, args)
        finally:
            CF.stagnant_tuple_units = saved_tuple
    finally:
        (CF._units_with_unchained_bodies, CF._ladder_saturated_units,
         CF.spendable_information_frontier_units) = saved
        con.close()

    assert out == [], out
    payloads = [json.loads(line) for line in report.getvalue().splitlines()
                if line.strip().startswith("{")
                and '"selection_exhaustion"' in line]
    assert payloads, report.getvalue()
    payload = payloads[-1]
    assert payload["pool_before_wall_gate"] == 4, payload
    assert payload["wall_exempted"] == 0, payload
    assert payload["pool_after_wall_gate"] == 0, payload
    assert payload["wall_gate_composition"] == {"stagnant_tuple": 4}, payload
    assert payload["wall_gate_owner"] == "stagnant_tuple", payload
    assert payload["source_walls_deferred"] == 4, payload


def check_stagnant_gates_read_the_tool_clock():
    """#2242: a repeated tuple is an EXPERIMENT statement under the tool clock.

    Measured 2026-12-01 (operator probe op10_1): 723 open units were gated as
    `stagnant_tuple` and 2 more as `stagnant_close`, which left 2 of 744 open units
    selectable and dry-stopped every supervisor pass.  361 of those streaks ended before
    the newest fixer (2026-11-28 20:32 UTC) and twelve factory commits had landed since,
    so the tuple had never been measured under the current lever set.  `chronic_repeat_units`
    has always reopened on that clock; the two stagnation predicates must read the same one
    or the pool seals itself.
    """
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE candidate(unit TEXT, wave TEXT, ts REAL, seq_exact REAL,"
                " size_equal INT, multiset_equal INT, sha1 TEXT, installable INT)")
    old, new = "main:__clock_old_2242", "main:__clock_new_2242"
    for unit, base in ((old, 1000.0), (new, now - 300.0)):
        for i in range(CF.CHRONIC_REPEAT_WAVES):
            con.execute("INSERT INTO candidate VALUES (?,?,?,95.0,1,1,'sha',0)",
                        (unit, f"w{i}", base + i))

    saved = CF._fixer_mtimes
    try:
        # A fixer NEWER than the whole old streak reopens it; the recent streak is still
        # measured under the current tool set and stays gated.
        CF._fixer_mtimes = lambda: {"fake": 5000.0}
        assert old not in CF.stagnant_tuple_units(con)
        assert old not in CF.stagnant_close_units(con)
        assert new in CF.stagnant_tuple_units(con)
        assert new in CF.stagnant_close_units(con)
        # With no fixer known the clock holds for everything, exactly like chronic_repeat.
        CF._fixer_mtimes = lambda: {}
        assert old in CF.stagnant_tuple_units(con)
        assert old in CF.stagnant_close_units(con)
    finally:
        CF._fixer_mtimes = saved
        con.close()


def check_forced_explicit_selection_is_not_retargeted_by_seeder_walls():
    """#2242: --units/--force overrides the wall gate; the backfill must not shrink it.

    op10_1 named ten units with --force and swept five: two already carried seeder
    SOURCE-section memos, so `backfill_seeder_walls` dropped them and logged "replaced from
    the gated pool" although every replacement had to come from the same explicit list.
    A forced/explicit request already overrides this wall set at the gate above, so it must
    override it here too and pay the re-derivation instead of silently halving the pass.
    """
    import contextlib
    import io
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for ddl in (
        "CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT, functions INT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, asm_block INT DEFAULT 0,"
        " sha1 TEXT, path TEXT, built INT DEFAULT 0)",
        "CREATE TABLE candidate_wave(wave TEXT, units INT, installable INT, started REAL,"
        " finished REAL, cpu_s REAL)",
        "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL, size_equal INT,"
        " ts REAL, size_cand INT, size_retail INT, post TEXT)",
        "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
        "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
        "CREATE TABLE installable_handoff(unit TEXT)",
        "CREATE TABLE best_candidate(unit TEXT, sha1 TEXT)",
        "CREATE TABLE seeder_failure_memo(key TEXT PRIMARY KEY, unit TEXT, seed TEXT,"
        " sig TEXT, ts REAL, detail TEXT)",
    ):
        con.execute(ddl)

    named = [f"__forced_explicit_{i}_2242" for i in range(6)]
    for i, name in enumerate(named):
        full = f"main:{name}"
        con.execute("INSERT INTO unit VALUES ('main',?,'asm',100,1)", (name,))
        con.execute("INSERT INTO candidate(wave,unit,ts,stale,seq_exact,size_equal,"
                    "installable) VALUES (?,?,?,0,90.0,1,0)", ("w0", full, now - 7200))
        con.execute("INSERT INTO best_candidate VALUES (?,?)", (full, f"sha{i}"))
    # Two named cells already carry a proven SOURCE-section wall (auto239's memo shape).
    for name in named[:2]:
        con.execute(
            "INSERT INTO seeder_failure_memo VALUES (?,?,?,?,?,?)",
            (f"key-{name}", f"main:{name}", "seed", "sig", now,
             ".sdata2: candidate 16 B, not in retail  [SOURCE: needs a source change "
             "whatever .text does]"))
    walls = CF.seeder_section_wall_units(con)
    assert walls == {f"main:{n}" for n in named[:2]}, walls

    want = {f"main:{n}" for n in named}
    saved = (CF._units_with_unchained_bodies, CF._ladder_saturated_units,
             CF.stored_cell_lever_seed, CF.piece_lever_seed)
    CF._units_with_unchained_bodies = lambda con_: set()
    CF._ladder_saturated_units = lambda con_: set()
    CF.stored_cell_lever_seed = lambda *a, **k: []
    CF.piece_lever_seed = lambda *a, **k: []
    try:
        args = argparse.Namespace(
            status="all", class_=None, module=None, order="p", wave="forced_2242",
            units=sorted(want), force=True, include_claimed=True, limit=len(named),
            no_reopen=True, plan=False, log_reopen=True)
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rows = CF.select_units(con, args)
        log = buf.getvalue()
    finally:
        (CF._units_with_unchained_bodies, CF._ladder_saturated_units,
         CF.stored_cell_lever_seed, CF.piece_lever_seed) = saved
        con.close()

    selected = {f"{r['module']}:{r['name']}" for r in rows}
    assert selected == want, (selected, want)
    assert "replaced from the gated pool" not in log, log[-400:]


def check_word_climb_is_on_by_default_and_priced_once():
    """#2243: the climb is the only stage that edits the SOURCE from the word diff.

    It was switched off on 2026-11-20 against the OLD 80 floor ("zero gains in the 138
    tries since auto56"), while the band table that produced the 95 floor shows every one
    of its 5 installs came from a >=95 body.  With the floor raised, that population had
    gone unclimbed: 744 open units, 0 of them under the 2026-11-28 fixer set, and the
    op10_1 probe re-derived five >=93 bodies under the post chain for 1,463 CPU-s and zero
    tuple movement.  Default must be ON; only an explicit operator 0 may switch it off, and
    a zero-gain climb must write the failed-lever memo so the body is priced once per
    toolchain generation.
    """
    import cand_search as CS

    assert CS.word_climb_enabled("0") is False
    assert CS.word_climb_enabled("off") is False
    assert CS.word_climb_enabled("OFF") is False
    assert CS.word_climb_enabled("1") is True
    assert CS.word_climb_enabled("") is True
    assert CS.word_climb_enabled(None) is True
    # The shipped default (no env override in the factory command) leaves it on.
    assert CS.WORD_CLIMB_ENABLED is True
    # The bands the enable must respect: size-equal only, >= the measured 95 floor.
    assert CS.word_climb_eligible({"size_equal": 1, "seq_exact": 95.0}) is True
    assert CS.word_climb_eligible({"size_equal": 1, "seq_exact": 94.9}) is False
    assert CS.word_climb_eligible({"size_equal": 0, "seq_exact": 97.0}) is False
    src = (ROOT / "tools" / "cand_search.py").read_text()
    assert "if not _improved and not _climb_reachable:" in src, \
        "a zero-gain climb must be memoized (only a budget-cut word gain stays reachable)"


def check_repeated_section_source_verdict_seals_piece_seed_unit():
    """#2267: a donor-independent section/source blocker seals the BASE body.

    auto252_075814 spent 641.5 of 1,154.3 CPU-s (55.6%) on main:fn_800ACF04 after 80
    tier-3 donor trials across 19 waves (5,935.1 CPU-s total); 61 returned the identical
    `.data: candidate 84 B, not in retail [SOURCE: ...]` verdict.  The per-donor memo only
    retired four donors per wave, so the next wave advanced to four more and paid again.
    Two identical section/source verdicts from different donors must seal the unit until its
    base sha1 changes; a donor-dependent `.text` size verdict must not seal.
    """
    import sys
    import tempfile
    import types
    from pathlib import Path

    import candidate_factory as CF

    base = ("void f(void) {\n"
            "    int a;\n"
            "    float f;\n"
            "    a = 1;\n"
            "}\n")
    section = (".data: candidate 84 B, not in retail  [SOURCE: needs a source change "
               "whatever .text does]; .sdata2: candidate 24 B, not in retail  "
               "[SOURCE: needs a source change]")
    with tempfile.TemporaryDirectory() as td:
        src = Path(td) / "base.c"
        src.write_text(base)
        fake_btp = types.SimpleNamespace(
            analyse=lambda unit: {"unit": unit, "base": str(src)},
            glob_plan=lambda unit, plan: [{
                "line": 4, "text": "a = 1;",
                "variants": [f"a = {i};" for i in range(2, 10)],
                "words": [f"0x{i}" for i in range(8)]}])
        saved_btp = sys.modules.get("body_try_piece")
        sys.modules["body_try_piece"] = fake_btp
        import handlers.candidate as HC
        saved_exp = HC.experiment
        calls: list[tuple[str, list[str]]] = []

        def fake_exp(unit, **kwargs):
            trials = kwargs.get("trials") or []
            calls.append((unit, [str(t.get("replace") or "") for t in trials]))
            rows = []
            for i, trial in enumerate(trials):
                if unit == "main:y":
                    # Donor-dependent: the candidate .text size moves with the donor, so no
                    # two donors can produce an identical blocker.
                    text = (f".text: candidate {3716 - 4 * i} B, retail 3728 B  "
                            "[DOWNSTREAM: resolves once .text is byte-exact]")
                else:
                    text = section
                rows.append({"label": trial.get("label"), "not_installable": [text]})
            return {"published": {"published": False}, "rows": rows}

        HC.experiment = fake_exp
        con = sqlite3.connect(":memory:")
        con.row_factory = sqlite3.Row
        for ddl in (
            "CREATE TABLE body_measure(unit TEXT, sha1 TEXT, ts REAL, "
            "seq_exact REAL, size_equal INT)",
            "CREATE TABLE source_wall_handoff(unit TEXT, ts REAL)",
            "CREATE TABLE finding_unit(module TEXT, unit TEXT, ts REAL)",
            "CREATE TABLE wall_atlas_unit(module TEXT, unit TEXT, ts REAL)",
            "CREATE TABLE best_candidate(unit TEXT, sha1 TEXT, compiler TEXT, flags TEXT, "
            "post TEXT, suffix TEXT)",
            "CREATE TABLE w_cand_src(unit TEXT, sha1 TEXT, src TEXT)",
            "CREATE TABLE seeder_failure_memo(key TEXT PRIMARY KEY, unit TEXT, seed TEXT, "
            "sig TEXT, ts REAL, detail TEXT)",
        ):
            con.execute(ddl)
        con.execute("INSERT INTO best_candidate VALUES "
                    "('main:x','aaa','GC/1.3',?, 'post-all', NULL)",
                    ('["-O4,p", "-Cpp_exceptions", "off"]',))
        con.execute("INSERT INTO best_candidate VALUES "
                    "('main:y','ccc','GC/1.3',?, 'post-all', NULL)",
                    ('["-O4,p", "-Cpp_exceptions", "off"]',))
        for i in range(8):
            body = ("void f(void) {\n int a;\n float f;\n"
                    f" a = {i + 2};\n}}\n")
            donor_sha = f"d{i}"
            con.execute("INSERT INTO w_cand_src VALUES ('main:x',?,?)", (donor_sha, body))
            con.execute("INSERT INTO body_measure VALUES ('main:x',?,0,95.0,0)", (donor_sha,))
            con.execute("INSERT INTO w_cand_src VALUES ('main:y',?,?)", (donor_sha, body))
            con.execute("INSERT INTO body_measure VALUES ('main:y',?,0,95.0,0)", (donor_sha,))
        try:
            assert CF.piece_lever_seed(con, ["main:x"], "seal_wave1", log=False) == []
            assert len(calls) == 1, calls
            first_trials = len(calls[0][1])
            assert first_trials == CF.PIECE_SEED_MAX_TRIALS, calls
            # Four donors are now memoized with the identical section/source blocker.
            assert CF.piece_lever_seed(con, ["main:x"], "seal_wave2", log=False) == []
            assert len(calls) == 1, "a sealed section/source unit must not spend again"

            # A new base body is a new chance: the seal is keyed on the base sha1.
            con.execute("UPDATE best_candidate SET sha1='bbb' WHERE unit='main:x'")
            assert CF.piece_lever_seed(con, ["main:x"], "seal_wave3", log=False) == []
            assert len(calls) == 2, calls

            # A donor-dependent .text size verdict must NOT seal: another donor can move it.
            assert CF.piece_lever_seed(con, ["main:y"], "seal_wave1", log=False) == []
            assert len(calls) == 3, calls
            assert CF.piece_lever_seed(con, ["main:y"], "seal_wave2", log=False) == []
            assert len(calls) == 4, "a donor-dependent blocker must keep pricing donors"
        finally:
            HC.experiment = saved_exp
            if saved_btp is None:
                sys.modules.pop("body_try_piece", None)
            else:
                sys.modules["body_try_piece"] = saved_btp


def check_shuffled_sweep_is_run_fresh():
    """DEFECT #2269: `--order shuffled` must spend its 50 slots on units the run has not
    worked yet.

    Measured 2026-12-04 (auto254): 229 passes selected only 100 distinct units, so the same
    clique was re-measured ~114 times each while 644 open units were never reached.  A
    wave-seeded permutation of the whole pool stops being a covering walk as soon as the
    gated pool collapses to the units the factory keeps reopening.
    """
    import candidate_factory as CF

    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE candidate (wave TEXT, unit TEXT)")
    con.execute("CREATE TABLE candidate_try (wave TEXT, unit TEXT)")
    # Two units worked earlier in run `auto9`; one tried but unmeasured; one from another run.
    con.executemany("INSERT INTO candidate VALUES (?,?)",
                    [("auto9_100000", "main:a"), ("auto9_100100", "main:b"),
                     ("other_run_090000", "main:c")])
    con.execute("INSERT INTO candidate_try VALUES ('auto9_100100', 'main:d')")
    rows = [{"module": "main", "name": n} for n in "abcde"]

    fresh, skipped = CF.fresh_shuffled_rows(con, rows, "auto9_100200")
    assert skipped == 3, skipped
    assert [r["name"] for r in fresh] == ["c", "e"], fresh
    assert CF.run_prefix("auto254_161441-piece") == "auto254"
    assert CF.run_prefix("cf08") == ""

    # A resumed wave must not exclude its own units: they are the work it is resuming.
    fresh_resume, skipped_resume = CF.fresh_shuffled_rows(con, rows, "auto9_100000")
    assert skipped_resume == 2, skipped_resume
    assert [r["name"] for r in fresh_resume] == ["a", "c", "e"], fresh_resume

    # No run prefix (a lane wave) keeps the old behaviour: nothing is excluded.
    fresh_plain, skipped_plain = CF.fresh_shuffled_rows(con, rows, "cf08")
    assert skipped_plain == 0 and len(fresh_plain) == 5
    con.close()


def check_shuffled_selection_reports_the_run_fresh_pool():
    """DEFECT #2270: the child must report how many unworked units the sweep had.

    Without this the supervisor cannot tell a dry 50-unit sample from an exhausted run, so
    auto255 stopped after one pass with 694 open units untouched.  The pool is measured
    BEFORE the `--limit` slice; a later pass that cannot fill the limit selects nothing.
    """
    import argparse
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT,"
                " functions INT)")
    con.execute("CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT)")
    con.execute("CREATE TABLE candidate_try(wave TEXT, unit TEXT, ts REAL)")
    for name in "abcdef":
        con.execute("INSERT INTO unit VALUES ('main', ?, 'asm', 100, 1)", (name,))
        con.execute("INSERT INTO candidate VALUES ('old', ?, ?, 0)",
                    (f"main:{name}", now - 7200))
    # One unit measured and one only tried earlier in this run: both are spent.
    con.execute("INSERT INTO candidate VALUES ('auto9_000001', 'main:a', ?, 0)", (now - 60,))
    con.execute("INSERT INTO candidate_try VALUES ('auto9_000001', 'main:b', ?)", (now - 60,))
    con.commit()

    def _args(wave):
        return argparse.Namespace(status="all", class_=None, module=None, order="shuffled",
                                  wave=wave, force=False, include_claimed=True, limit=2,
                                  no_reopen=True, log_reopen=False, _no_seed=True)

    args = _args("auto9_100200")
    names = {r["name"] for r in CF.select_units(con, args)}
    assert names == {"d", "f"} or names == {"c", "e"}, names
    assert getattr(args, "_run_fresh_pool", None) == 4, vars(args)
    assert getattr(args, "_run_fresh_skipped", None) == 2, vars(args)

    for name in "cdef":
        con.execute("INSERT INTO candidate VALUES ('auto9_000002', ?, ?, 0)",
                    (f"main:{name}", now - 30))
    con.commit()
    args = _args("auto9_100300")
    assert CF.select_units(con, args) == []
    assert getattr(args, "_run_fresh_pool", None) == 0, vars(args)
    con.close()


def check_fresh_order_spends_the_run_fresh_pool_closest_first():
    """DEFECT #2271: the run-fresh pool is finite, so the only question is the order.

    auto256 swept 579 units in a uniformly random order: 250 unit-passes, ~4,700 compiles,
    zero tuple improvements, while the corpus held 224 size-equal units (29 at seq>=90, 8 at
    seq>=99).  A covering walk still has to decide which units go first; spend the pass where
    the install predicate is already nearly satisfied.  `--order fresh` = run-fresh exclusion,
    then live close cells, then the body-score order (size tier, bag, seq, folded).  A later
    pass cannot re-select what this run already measured, and an exhausted pool selects
    nothing so the supervisor can stop.
    """
    import argparse
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT,"
                " functions INT)")
    con.execute("CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT)")
    con.execute("CREATE TABLE candidate_try(wave TEXT, unit TEXT, ts REAL)")
    con.execute("CREATE TABLE best_candidate(module TEXT, name TEXT, unit TEXT,"
                " size_equal INT, multiset_equal INT, seq_exact REAL, folded_exact REAL)")
    tuples = {"__fresh_order_a": (1, 1, 100.0, 100.0),
              "__fresh_order_b": (1, 0, 99.0, 99.0),
              "__fresh_order_c": (1, 0, 90.0, 90.0),
              "__fresh_order_d": (0, 0, 95.0, 95.0),
              "__fresh_order_e": (0, 0, 10.0, 10.0)}
    for name, tup in tuples.items():
        unit = f"main:{name}"
        con.execute("INSERT INTO unit VALUES ('main', ?, 'asm', 100, 1)", (name,))
        con.execute("INSERT INTO candidate VALUES ('old', ?, ?, 0)", (unit, now - 7200))
        con.execute("INSERT INTO best_candidate VALUES ('main', ?, ?, ?, ?, ?, ?)",
                    (name, unit, *tup))
    con.commit()

    def _args(wave):
        # Force matches the operator's working sweep (`--no-window` forwards --force +
        # --seed-wall): the run-fresh exclusion, not the six-hour window, is what keeps
        # this run out of its own work.
        return argparse.Namespace(status="all", class_=None, module=None, order="fresh",
                                  wave=wave, force=True, include_claimed=True, limit=2,
                                  no_reopen=True, log_reopen=False, _no_seed=True)

    args = _args("auto9_200000")
    names = [r["name"] for r in CF.select_units(con, args)]
    assert names == ["__fresh_order_a", "__fresh_order_b"], names
    assert getattr(args, "_run_fresh_pool", None) == 5, vars(args)

    # The run keeps its own work out of the next draw, closest first.
    con.execute("INSERT INTO candidate VALUES ('auto9_200000', 'main:__fresh_order_a', ?, 0)",
                (now,))
    con.execute("INSERT INTO candidate VALUES ('auto9_200000', 'main:__fresh_order_b', ?, 0)",
                (now,))
    con.commit()
    args = _args("auto9_200001")
    names = [r["name"] for r in CF.select_units(con, args)]
    assert names == ["__fresh_order_c", "__fresh_order_d"], names
    assert getattr(args, "_run_fresh_pool", None) == 3, vars(args)

    # An exhausted pool selects nothing; the supervisor's short-selection stop owns it.
    for name in ("__fresh_order_c", "__fresh_order_d", "__fresh_order_e"):
        con.execute("INSERT INTO candidate VALUES ('auto9_200001', ?, ?, 0)",
                    (f"main:{name}", now))
    con.commit()
    args = _args("auto9_200002")
    assert CF.select_units(con, args) == []
    assert getattr(args, "_run_fresh_pool", None) == 0, vars(args)
    con.close()


def check_fresh_order_is_a_sweep_and_still_fills_a_cooled_pool():
    """DEFECT #2272: `--order fresh` must be the SAME sweep contract as `shuffled`.

    A non-forced fresh pass whose run-fresh units are all inside the six-hour window has an
    empty primary `out` (the window excludes them), so it reaches the new-info cycle.  The
    cycle is gated for non-sweep orders and the cooled top-up used to be reserved to
    `shuffled`, so such a pass selected ZERO units while its run-fresh pool still held
    units: the supervisor would read that as a completed sweep.  Both run-fresh orders must
    share the top-up, and the top-up must keep the run's own work out of the draw.
    """
    import argparse
    import time

    import candidate_factory as CF

    now = time.time()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT,"
                " functions INT)")
    con.execute("CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT)")
    con.execute("CREATE TABLE candidate_try(wave TEXT, unit TEXT, ts REAL)")
    con.execute("CREATE TABLE best_candidate(module TEXT, name TEXT, unit TEXT,"
                " size_equal INT, multiset_equal INT, seq_exact REAL, folded_exact REAL)")
    for name in "abcde":
        con.execute("INSERT INTO unit VALUES ('main', ?, 'asm', 100, 1)", (name,))
        # Inside SEARCH_FRESH_HOURS (6h): the freshness window excludes every one of them.
        con.execute("INSERT INTO candidate VALUES ('old', ?, ?, 0)",
                    (f"main:{name}", now - 7200))
        con.execute("INSERT INTO best_candidate VALUES ('main', ?, ?, 1, 0, 50.0, 50.0)",
                    (name, f"main:{name}"))
    # This run already worked `a`; the sweep owns that exclusion, not the time window.
    con.execute("INSERT INTO candidate VALUES ('auto9_300000', 'main:a', ?, 0)", (now - 60,))
    con.commit()

    args = argparse.Namespace(status="all", class_=None, module=None, order="fresh",
                              wave="auto9_300001", force=False, include_claimed=True,
                              limit=2, no_reopen=True, log_reopen=False, _no_seed=True)
    rows = CF.select_units(con, args)
    names = [r["name"] for r in rows]
    assert len(rows) == 2, names
    assert "a" not in names, names
    assert getattr(args, "_run_fresh_pool", None) == 4, vars(args)
    con.close()


def check_inputs_epoch_tracks_the_scorer_and_the_fixers():
    """DEFECT #2268: the repeat guard must reopen when the SCORER changes, not only when a
    maintainer remembers to bump GENERATOR_VERSION.

    auto257_183614 found the run's only gain by re-pricing a cell the ledger already held:
    main:fn_801A7764's body a253b11b, compiler GC/2.6, flags `-opt nopropagation,nocse`
    and the same post chain scored seq 58.28 / 107 blocks on 2026-12-03 and 59.48 / 102
    blocks on 2026-12-04 once the scorer had changed.  `lever_failure_memo` and
    `post_chain_memo` reopened because their keys carry `post_chain_sig()`; the dispatch
    guard kept serving the old verdicts, so 38,912 `lift` dispatches (1,014 units) and
    ~86k other stage dispatches stayed skipped as "generation is deterministic" under a
    scorer that had moved.  The epoch now includes the same fingerprint the chain trusts.
    """
    import cand_search as CS

    saved_post, saved_record = CS.post_chain_sig, CS._record_epoch
    saved_cache = dict(CS._EPOCH_CACHE)
    try:
        # `_record_epoch` writes the live project DB; a test must not publish a fake epoch
        # to `inputs_epoch`/`candidate_freshness`.
        CS._record_epoch = lambda _epoch: None
        CS._EPOCH_CACHE.clear()
        CS.post_chain_sig = lambda: "scorer-A"
        a = CS.inputs_epoch(("b1", "b2"))
        assert CS.inputs_epoch(("b1", "b2")) == a, "a cached epoch must be stable"
        assert CS.inputs_epoch(("b1", "b2")) == CS.inputs_epoch(("b1", "b2"))
        # A new process recomputes the epoch; model that with a cache clear.  The scorer
        # moved, so every dispatch settled under `a` is a verdict from a different tool.
        CS._EPOCH_CACHE.clear()
        CS.post_chain_sig = lambda: "scorer-B"
        b = CS.inputs_epoch(("b1", "b2"))
        assert b != a, ("a changed scorer kept the old epoch; every settled dispatch is "
                        f"stale: {a} == {b}")
        # Deterministic: the same inputs give the same epoch back.
        CS._EPOCH_CACHE.clear()
        CS.post_chain_sig = lambda: "scorer-A"
        assert CS.inputs_epoch(("b1", "b2")) == a
        # The budget tuple is still an input: a bigger budget is a different experiment.
        assert CS.inputs_epoch(("b1", "b2", "bigger")) != a
        # And the generator version must still answer for generator-only changes.
        CS._EPOCH_CACHE.clear()
        saved_version = CS.GENERATOR_VERSION
        try:
            CS.GENERATOR_VERSION = saved_version + "-next"
            assert CS.inputs_epoch(("b1", "b2")) != a
        finally:
            CS.GENERATOR_VERSION = saved_version
    finally:
        CS.post_chain_sig, CS._record_epoch = saved_post, saved_record
        CS._EPOCH_CACHE.clear()
        CS._EPOCH_CACHE.update(saved_cache)


def check_only_a_true_noop_post_is_handed_off():
    """A chain-backed `installable` row is an adoption and must not reach the hand-off queue.

    Measured on the live DB 2026-12-08: 881 installable rows over OPEN units - 741 explicit
    chain, 140 empty post (which resolves to the registered chain), and not one `true`. The
    lander refuses a chain-backed row, so every such hand-off came back as open work.

    `post_is_noop` is the predicate the writer now uses: only the literal `true` is a no-op,
    and `bare_exact` re-measures anything else through `measure(post='true')`.
    """
    import cand_search as CS

    assert CS.post_is_noop("true") is True
    for post in ("", " ", None, "$python tools/post_step.py --object x.o --name word_move -- ...",
                 "reg_split", "all"):
        assert CS.post_is_noop(post) is False, f"{post!r} must not count as a no-op post"

    # `bare_exact` on a no-op row is a fact about the row, not a measurement.
    assert CS.bare_exact("main:__noop_test", {"post": "true", "src": "/nonexistent.c"}) is True

    # On a chain row it must measure with post='true' and never answer True from the row's
    # own (chain) verdict.  Stub `measure` so the test does not compile anything: a chain row
    # whose body is not bare-exact must stay False, and the call must carry post='true'.
    saved = CS.measure
    calls = []

    def fake_measure(unit, src, compiler=None, flags=None, post="", reuse=True):
        calls.append(post)
        return {"built": True, "installable": post == "true" and src == "exact.c"}

    CS._BARE_PROOF.clear()
    try:
        CS.measure = fake_measure
        assert CS.bare_exact("main:__chain_test", {"post": "reg_split", "src": "nope.c",
                                                   "compiler": "GC/1.3"}) is False
        assert calls and calls[0] == "true", "a chain row must be re-measured with post='true'"
        calls.clear()
        assert CS.bare_exact("main:__chain_test2", {"post": "reg_split", "src": "exact.c",
                                                    "compiler": "GC/1.3"}) is True
        assert calls == ["true"]
        # The proof is cached: re-asking the same cell does not pay for another compile.
        calls.clear()
        assert CS.bare_exact("main:__chain_test2", {"post": "reg_split", "src": "exact.c",
                                                    "compiler": "GC/1.3"}) is True
        assert calls == [], "a proved cell must be cached, not recompiled"
    finally:
        CS.measure = saved
        CS._BARE_PROOF.clear()


def check_srcshape_stage_exists_and_is_bounded():
    """The factory must own the lanes' source-shape lever, priced and non-terminal.

    A dry pass that still owns a size-equal colouring-zone body is not information-exhausted:
    the residual is which register a value lives in, and a declaration/statement order edit
    moves it (fn_801FCA0C 21 -> 0 words). The stage must exist, be bounded by CLI knobs, and
    be switchable off.
    """
    import factory_loop as FL
    import factory_shape as FS

    assert callable(FL.shape_pass)
    assert callable(FS.search) and callable(FS.colouring_signature)
    # The signature rule: size-equal with nothing missing and nothing extra.
    assert FS.colouring_signature({"size_equal": 1}) is True
    assert FS.colouring_signature({"size_equal": 0}) is False
    assert FS.colouring_signature({"size_equal": 1, "missing_words": 2}) is False
    # Bounded: a declaration block of n lines must not yield more than `cap` bodies.
    text = ("int f(int x) {\n    int a;\n    int b;\n    int c;\n    int d;\n"
            "    a = x; b = 2; c = 3; d = 4;\n    return a+b+c+d;\n}\n")
    vs = FS._variants(text, 3)
    assert 0 < len(vs) <= 3
    # declare_block returns (ALL lines, start, end).  Reading the first value as the
    # declaration list permuted the entire file - includes and externs were shuffled into the
    # function body, every variant failed to compile, and the first run was OOM-killed on a
    # hundred-line permutation.  A variant must keep its line count and its header.
    for v in vs:
        assert len(v.splitlines()) == len(text.splitlines()), "a variant changed the line count"
        assert v.splitlines()[0] == text.splitlines()[0], "the file header moved"


def check_bare_handoff_requires_image_proof():
    """A body is not installable until the IMAGE proves it; a failed proof demotes it.

    `verdict` reads the object. The install stages the source, rebuilds the module and hashes
    the DOL/REL, so a body that passes the object predicate can still move the image. The
    factory must ask that question before queueing, and must demote (not queue) the ones that
    fail - otherwise the lander refuses them and the unit comes back after a spent pass.
    """
    import sqlite3
    import tempfile
    from pathlib import Path as P
    import factory_proof as FP

    tmp = P(tempfile.mkdtemp()) / "proof.db"
    con = sqlite3.connect(tmp)
    con.execute("CREATE TABLE installable_handoff(unit TEXT PRIMARY KEY, ts REAL, reason TEXT,"
                " detail TEXT, src TEXT, compiler TEXT, flags TEXT, folded REAL)")
    con.execute("CREATE TABLE candidate(unit TEXT, ts REAL, installable INTEGER)")
    con.execute("CREATE TABLE source_wall_handoff(unit TEXT, wall_class TEXT, wave TEXT,"
                " ts REAL, seq_exact REAL, residual_blocks INTEGER, built_sha1 TEXT,"
                " compiler TEXT, flags TEXT, lever TEXT, PRIMARY KEY(unit, wall_class))")
    con.commit()
    con.close()

    saved_db, saved_prove = FP.DB, FP.prove
    FP.DB = tmp
    try:
        # FAILED proof -> demoted, nothing queued.
        calls = {}
        FP.prove = lambda rows: {"safe": [], "bad": ["main:__p"], "note": "hash moved"}
        got = FP.handoff("main:__p", "x.c", "GC/1.3", ["-O4,p"], 100.0, "t")
        assert got["ok"] is False and got.get("demoted"), got
        con = sqlite3.connect(tmp)
        n = con.execute("SELECT COUNT(*) FROM installable_handoff").fetchone()[0]
        con.close()
        assert n == 0, "a failed proof must not queue the row"

        # SAFE proof -> queued with the proof in the reason.
        FP.prove = lambda rows: {"safe": ["main:__q"], "bad": [], "note": "batch SAFE"}
        got = FP.handoff("main:__q", "y.c", "GC/1.3", ["-O4,p"], 100.0, "t")
        assert got["ok"] is True, got
        con = sqlite3.connect(tmp)
        reason = con.execute("SELECT reason FROM installable_handoff WHERE unit='main:__q'"
                             ).fetchone()
        con.close()
        assert reason and reason[0] == "bare-exact+image", reason
    finally:
        FP.DB, FP.prove = saved_db, saved_prove


def check_close_stage_spends_its_budget_then_records_the_attempt():
    """Closing is a time budget per unit, not "first improvement wins".

    The session's closes came from spending minutes on one unit with source-shape levers and
    then proving the result. The stage must: try stored bodies, then decl/spell/stmt variants,
    stop early on an exact body, and when the budget expires keep the best improvement as a
    BARE row plus a close-attempt-exhausted wall row naming the axes spent.
    """
    import sqlite3
    import tempfile
    from pathlib import Path as P
    import factory_close as FC

    tmp = P(tempfile.mkdtemp())
    src = tmp / "body.c"
    src.write_text("int f(int x) {\n    int a;\n    int b;\n    return x;\n}\n")
    db = tmp / "c.db"
    con = sqlite3.connect(db)
    con.execute("CREATE TABLE unit(module TEXT, name TEXT, status TEXT)")
    con.execute("CREATE TABLE candidate(wave TEXT, unit TEXT, module TEXT, name TEXT, path TEXT,"
                " sha1 TEXT, compiler TEXT, flags TEXT, post TEXT, built INTEGER,"
                " size_equal INTEGER, seq_exact REAL, folded_exact REAL, installable INTEGER,"
                " ts REAL, residual_class TEXT, next_lever TEXT, cost_s REAL,"
                " PRIMARY KEY(wave, unit))")
    con.execute("CREATE TABLE source_wall_handoff(unit TEXT, wall_class TEXT, wave TEXT,"
                " ts REAL, seq_exact REAL, residual_blocks INTEGER, built_sha1 TEXT,"
                " compiler TEXT, flags TEXT, lever TEXT, PRIMARY KEY(unit, wall_class))")
    con.execute("INSERT INTO unit VALUES ('main','__c','asm')")
    con.execute("INSERT INTO candidate(wave,unit,module,name,path,sha1,compiler,flags,post,"
                "built,size_equal,seq_exact,folded_exact,installable,ts) VALUES "
                "('old','main:__c','main','__c',?,'x','GC/1.3','-O4,p','',1,1,50.0,50.0,0,1)",
                (str(src),))
    con.commit()
    con.close()

    saved_db, saved_measure, saved_variants = FC.DB, FC._measure, FC.FS._variants
    saved_spell, saved_stmt = FC.FS._spelling_variants, FC.FS._statement_variants
    calls = []
    try:
        FC.DB = db
        FC._measure = lambda unit, s, c, f: (calls.append(s) or
                                            {"built": True, "installable": False,
                                             "size_equal": True, "seq_exact": 50.0 + len(calls),
                                             "folded_exact": 60.0})
        FC.FS._variants = lambda text, cap: [text]
        FC.FS._spelling_variants = lambda text, cap: []
        FC.FS._statement_variants = lambda text, cap: []
        got = FC.close_unit("main:__c", budget_s=5)
        assert got["closed"] is False, got
        assert got["trials"] >= 2, f"only {got['trials']} trial(s): the stage must try variants"
        assert "decl" in got["axes"] and "stored-body" in got["axes"], got["axes"]
        con = sqlite3.connect(db)
        wall = con.execute("SELECT wall_class FROM source_wall_handoff WHERE unit='main:__c'"
                           ).fetchone()
        row = con.execute("SELECT post FROM candidate WHERE unit='main:__c' AND wave<>'old'"
                          ).fetchone()
        con.close()
        assert wall and wall[0] == "close-attempt-exhausted", wall
        assert row and row[0] == "true", "an improvement must be stored post='true', not chain"
    finally:
        FC.DB, FC._measure, FC.FS._variants = saved_db, saved_measure, saved_variants
        FC.FS._spelling_variants, FC.FS._statement_variants = saved_spell, saved_stmt


def check_spelling_tries_restrict_first():
    """The only close the factory has produced was one __restrict edit; try it first.

    main:auto_fn_8002AC24_text reached exact with `u8 *arg3` -> `u8 * __restrict arg3` after
    declaration order, line edits and statement order had all failed. Signedness/type toggles
    have never closed a unit on their own, so restrict leads the spelling axis, covers pointer
    parameters, pairs, pointer locals, and both spellings (__restrict and restrict).
    """
    import factory_shape as FS
    body = ("u32 f(u32 a, u32 *p, u8 *q, u8 *r) {\n"
            "    u8 *loc;\n    return 0;\n}\n")
    vs = FS._spelling_variants(body, 8)
    assert vs, "no spelling variants"
    assert "__restrict" in vs[0].splitlines()[0], vs[0].splitlines()[0]
    assert "* __restrict p" in vs[0].splitlines()[0]
    # pairs are covered
    assert any("* __restrict p" in v.splitlines()[0] and "* __restrict q" in v.splitlines()[0]
               for v in vs), "no two-pointer restrict variant"
    # the bare `restrict` spelling appears too (newer MWCC takes it)
    assert any(" restrict " in v and "__restrict" not in v for v in vs), "no restrict spelling"
