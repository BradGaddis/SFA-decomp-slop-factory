#!/usr/bin/env python3
"""--while-progress must not compare a RESUMED wave against its own rows.

A wave adopted from a killed supervisor was written before the adopting supervisor stamped
`started`, so a `ts < started` prior-row filter included the wave's own closes and produced a
false 'nothing improved or closed' (auto147_101020, 2026-11-24: two real closes hidden).
"""
from __future__ import annotations

import argparse
import sqlite3
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))


def _seed(con: sqlite3.Connection) -> None:
    con.executescript("""
        CREATE TABLE candidate_wave (wave TEXT PRIMARY KEY, started REAL, finished REAL);
        CREATE TABLE candidate (
            wave TEXT, unit TEXT, ts REAL, seq_exact REAL, folded_exact REAL,
            installable INTEGER DEFAULT 0, built INTEGER DEFAULT 0,
            size_equal INTEGER DEFAULT 0, multiset_equal INTEGER DEFAULT 0,
            residual_blocks INTEGER, asm_block INTEGER DEFAULT 0,
            PRIMARY KEY (wave, unit));
    """)
    con.executemany(
        "INSERT INTO candidate_wave VALUES (?,?,?)",
        [("base", 0.0, 50.0), ("old", 100.0, 200.0), ("resumed", 300.0, None)])
    con.executemany(
        "INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?)",
        [("base", "u1", 50.0, 80.0, 80.0, 0, 1, 0, 0, 30, 0),
         ("base", "u2", 50.0, 50.0, 50.0, 0, 1, 0, 0, 20, 0),
         ("base", "u3", 50.0, 100.0, 100.0, 0, 1, 1, 1, 2, 0),
         ("old", "u1", 100.0, 80.0, 80.0, 0, 1, 0, 0, 30, 0),
         ("old", "u2", 100.0, 50.0, 50.0, 0, 1, 0, 0, 20, 0),
         # These two are written by the orphaned child BEFORE the adopt stamp (300).
         ("resumed", "u1", 290.0, 100.0, 100.0, 1, 1, 1, 1, 0, 0),
         ("resumed", "u2", 291.0, 50.0, 50.0, 0, 1, 0, 0, 20, 0),
         ("old", "u3", 100.0, 100.0, 100.0, 0, 1, 1, 1, 2, 0),
         ("resumed", "u3", 292.0, 100.0, 100.0, 0, 1, 1, 1, 2, 0)])


def check_resumed_wave_counts_its_own_closes() -> None:
    import factory_loop as FL

    with tempfile.TemporaryDirectory() as td:
        db = Path(td) / "p.db"
        con = sqlite3.connect(db)
        try:
            _seed(con)
            con.commit()
        finally:
            con.close()
        old = FL.DB
        FL.DB = db
        try:
            # 350 = the supervisor's `started`, later than the resumed rows at 290-292.
            p = FL.pass_progress("resumed", 350.0)
        finally:
            FL.DB = old
    assert p["progress"] is True, p
    assert p["new_installable"] == ["u1"], p
    assert [g[0] for g in p["gains"]] == ["u1"], p
    assert p["losses"] == [], p
    assert p["same"] == 2, p


def check_dry_wave_stays_dry() -> None:
    import factory_loop as FL

    with tempfile.TemporaryDirectory() as td:
        db = Path(td) / "p.db"
        con = sqlite3.connect(db)
        try:
            _seed(con)
            con.commit()
        finally:
            con.close()
        old = FL.DB
        FL.DB = db
        try:
            p = FL.pass_progress("old", 150.0)
        finally:
            FL.DB = old
    assert p["progress"] is False, p
    assert p["gains"] == [] and p["new_installable"] == [], p
    assert p["same"] == 3, p


def check_revival_flags_are_ignored_by_while_progress() -> None:
    """DEFECT #1885: a dry progress-gated pass must return, not repair and continue.

    auto162 printed nine `stop: no progress` rows but kept running because the supervisor
    rotated selection and released close memos inside the same campaign. The repair helpers
    are removed; the flags remain only so existing command lines keep parsing.
    """
    src = (ROOT / "tools" / "factory_loop.py").read_text()
    assert "def revive_after_dry" not in src
    assert "def claim_starved_repair" not in src
    start = src.index('ap.add_argument("--revive-on-dry"')
    middle = src.index('ap.add_argument("--max-dry-revives"', start)
    end = src.index('ap.add_argument("--prune-hours"', middle)
    assert "IGNORED under --while-progress" in src[start:middle]
    assert "IGNORED under --while-progress" in src[middle:end]


def _seed_material_threshold(con: sqlite3.Connection) -> None:
    """One micro gain (+0.08 seq, the auto147_122021 shape) plus three real gains."""
    con.executescript("""
        CREATE TABLE candidate_wave (wave TEXT PRIMARY KEY, started REAL, finished REAL);
        CREATE TABLE candidate (
            wave TEXT, unit TEXT, ts REAL, seq_exact REAL, folded_exact REAL,
            installable INTEGER DEFAULT 0, built INTEGER DEFAULT 0,
            size_equal INTEGER DEFAULT 0, multiset_equal INTEGER DEFAULT 0,
            residual_blocks INTEGER, asm_block INTEGER DEFAULT 0,
            PRIMARY KEY (wave, unit));
    """)
    # Both comparison waves start at 100 so neither sees the other's rows (ts=150).
    con.executemany("INSERT INTO candidate_wave VALUES (?,?,?)",
                    [("base", 0.0, 50.0), ("micro", 100.0, 200.0),
                     ("onlymicro", 100.0, 300.0)])
    base = [
        ("u_micro", 46.59, 69.21, 0, 0, 251, 0),
        ("u_big", 50.0, 50.0, 0, 0, 20, 0),
        ("u_size", 90.0, 90.0, 0, 0, 5, 0),
        ("u_adm", 100.0, 100.0, 0, 0, 2, 1),
        ("u_same", 70.0, 70.0, 0, 0, 8, 0),
    ]
    micro = [
        ("u_micro", 46.67, 69.29, 0, 0, 251, 0),   # +0.08 seq: micro
        ("u_big", 60.0, 60.0, 0, 0, 20, 0),        # +10 seq: material
        ("u_size", 90.0, 90.0, 1, 0, 5, 0),        # size_equal flip: material
        ("u_adm", 100.0, 100.0, 0, 0, 2, 0),       # asm -> real C, objective held: material
        ("u_same", 70.0, 70.0, 0, 0, 8, 0),
    ]
    only_micro = [
        ("u_micro", 46.67, 69.29, 0, 0, 251, 0),
        ("u_big", 50.0, 50.0, 0, 0, 20, 0),
        ("u_size", 90.0, 90.0, 0, 0, 5, 0),
        ("u_adm", 100.0, 100.0, 0, 0, 2, 1),
        ("u_same", 70.0, 70.0, 0, 0, 8, 0),
    ]
    rows = []
    for wave, data in (("base", base), ("micro", micro), ("onlymicro", only_micro)):
        ts = 50.0 if wave == "base" else 150.0
        for unit, seq, folded, size, bag, blocks, asm in data:
            rows.append((wave, unit, ts, seq, folded, 0, 1, size, bag, blocks, asm))
    con.executemany("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?)", rows)


def _progress_on(con: sqlite3.Connection, wave: str) -> dict:
    import factory_loop as FL
    db = Path(con.execute("PRAGMA database_list").fetchone()[2])
    con.commit()
    con.close()
    old = FL.DB
    FL.DB = db
    try:
        return FL.pass_progress(wave, 100.0 if wave != "base" else 0.0)
    finally:
        FL.DB = old


def check_micro_gain_does_not_count_as_progress() -> None:
    with tempfile.TemporaryDirectory() as td:
        con = sqlite3.connect(Path(td) / "p.db")
        _seed_material_threshold(con)
        p = _progress_on(con, "onlymicro")
    assert p["progress"] is False, p
    assert [g[0] for g in p["gains"]] == ["u_micro"], p  # still reported
    assert p["material_gains"] == 0 and p["micro_gains"] == 1, p


def check_material_gains_still_count() -> None:
    with tempfile.TemporaryDirectory() as td:
        con = sqlite3.connect(Path(td) / "p.db")
        _seed_material_threshold(con)
        p = _progress_on(con, "micro")
    assert p["progress"] is True, p
    assert [g[0] for g in p["gains"]] == ["u_adm", "u_big", "u_micro", "u_size"], p
    assert p["material_gains"] == 3 and p["micro_gains"] == 1, p


def _seed_gain_provenance(con: sqlite3.Connection, authored: bool) -> None:
    """One material size flip; its only improved trial is prior-best unless `authored`."""
    con.executescript("""
        CREATE TABLE candidate_wave (wave TEXT PRIMARY KEY, started REAL, finished REAL);
        CREATE TABLE candidate (
            wave TEXT, unit TEXT, ts REAL, seq_exact REAL, folded_exact REAL,
            installable INTEGER DEFAULT 0, built INTEGER DEFAULT 0,
            size_equal INTEGER DEFAULT 0, multiset_equal INTEGER DEFAULT 0,
            residual_blocks INTEGER, asm_block INTEGER DEFAULT 0,
            PRIMARY KEY (wave, unit));
        CREATE TABLE candidate_try (
            wave TEXT, unit TEXT, stage TEXT, strategy TEXT, improved INTEGER, ts REAL);
    """)
    con.executemany("INSERT INTO candidate_wave VALUES (?,?,?)",
                    [("base", 0.0, 50.0), ("w", 100.0, 200.0)])
    con.executemany("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                    [("base", "u1", 50.0, 90.0, 90.0, 0, 1, 0, 0, 5, 0),
                     ("w", "u1", 150.0, 90.0, 90.0, 0, 1, 1, 0, 5, 0)])
    trials = [("w", "u1", "prior", "prior-best", 1, 150.0),
              ("w", "u1", "acquire", "stored", 0, 150.0)]
    if authored:
        trials.append(("w", "u1", "post", "insdel_to_fixpoint", 1, 150.0))
    con.executemany("INSERT INTO candidate_try VALUES (?,?,?,?,?,?)", trials)


def check_prior_best_remeasurement_is_not_progress() -> None:
    """DEFECT #1898: auto163 passes 1 and 2 ran on re-measured stored bodies.

    auto163_180617 (13 units, installable=0, improved={seq:0,folded:0,size:0}) reported
    material_gains=1 for 41.46->77.54, but that 77.54/283 body already existed in
    auto162_125939.  auto163_181739 (50 units, installable=0) did the same for two more
    units.  Every winning trial was `stage=prior`, `strategy=prior-best`, `improved=1`.
    Such a row is the wave's first measurement, not new work; it must not keep the loop alive.
    """
    with tempfile.TemporaryDirectory() as td:
        con = sqlite3.connect(Path(td) / "p.db")
        _seed_gain_provenance(con, authored=False)
        p = _progress_on(con, "w")
    assert p["progress"] is False, p
    assert [g[0] for g in p["gains"]] == ["u1"], p  # still visible for diagnostics
    assert p["material_gains"] == 0 and p["remeasurements"] == 1, p
    assert p["micro_gains"] == 0 and p["new_installable"] == [], p


def check_wave_authored_gain_survives_provenance_gate() -> None:
    """The fix must not suppress a real improved trial from `post`/`lift`/`recipe`."""
    with tempfile.TemporaryDirectory() as td:
        con = sqlite3.connect(Path(td) / "p.db")
        _seed_gain_provenance(con, authored=True)
        p = _progress_on(con, "w")
    assert p["progress"] is True, p
    assert p["material_gains"] == 1 and p["remeasurements"] == 0, p


def _seed_authored_micro(con: sqlite3.Connection, *, authored: bool) -> None:
    """The auto253_085630 shape: a new body worth +0.14 seq, below the material floor."""
    _seed_material_threshold(con)
    con.executescript(
        "CREATE TABLE candidate_try (wave TEXT, unit TEXT, stage TEXT, strategy TEXT, "
        "improved INTEGER, ts REAL, verdict TEXT);")
    trials = [("onlymicro", "u_micro", "prior", "prior-best", 1, 150.0, "")]
    if authored:
        # The piece seeder published a measured body for this unit in the same pass.
        trials.append(("onlymicro", "u_micro", "experiment", "piece3:1:0", 1, 150.0, ""))
    con.executemany("INSERT INTO candidate_try VALUES (?,?,?,?,?,?,?)", trials)


def check_authored_micro_gain_keeps_while_progress_running() -> None:
    """#2268: auto253_085630 authored two new bodies (fn_801A7764, mb01a:fn_14_1F38).

    Their steps were +0.14 and +0.20 seq, below the material floor, so the pass stopped
    even though the seeder had just created two spendable bases.  A non-prior improved
    trial is authorship: keep the loop alive so the next pass can spend the new body.
    """
    with tempfile.TemporaryDirectory() as td:
        con = sqlite3.connect(Path(td) / "p.db")
        _seed_authored_micro(con, authored=True)
        p = _progress_on(con, "onlymicro")
    assert p["progress"] is True, p
    assert p["authored_gains"] == 1, p
    assert p["material_gains"] == 0 and p["micro_gains"] == 0, p


def check_prior_only_micro_gain_stays_dry() -> None:
    """The #1898 guard survives: a prior-best replay is never treated as authorship."""
    with tempfile.TemporaryDirectory() as td:
        con = sqlite3.connect(Path(td) / "p.db")
        _seed_authored_micro(con, authored=False)
        p = _progress_on(con, "onlymicro")
    assert p["progress"] is False, p
    assert p["authored_gains"] == 0 and p["micro_gains"] == 1, p


def _seed_source_walls(con: sqlite3.Connection) -> None:
    """auto151_172727's two real bag walls plus the decoys that must not be queued."""
    con.executescript("""
        CREATE TABLE candidate (
            wave TEXT, unit TEXT, ts REAL, seq_exact REAL, folded_exact REAL,
            installable INTEGER DEFAULT 0, built INTEGER DEFAULT 0,
            size_equal INTEGER DEFAULT 0, multiset_equal INTEGER DEFAULT 0,
            residual_blocks INTEGER, asm_block INTEGER DEFAULT 0,
            sha1 TEXT, compiler TEXT, flags TEXT, next_lever TEXT,
            not_installable TEXT, PRIMARY KEY (wave, unit));
    """)
    con.executemany(
        "INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
        [("w", "main:bag_wall", 10.0, 99.14, 99.14, 0, 1, 1, 0, 14, 0,
          "aaa111", "GC/2.6", "-O4,p", "indexed_disp / slot_perm",
          '["memo: text is not exact"]'),
         ("w", "main:section_wall", 11.0, 100.0, 100.0, 0, 1, 1, 1, 0, 0,
          "bbb222", "GC/1.3", "-O4,p", "SOURCE-LEVEL SECTION WALL: .sbss extra",
          '["memo: text is not exact", ".sbss: candidate 64 B, not in retail"]'),
         # size-equal but BELOW the source-wall band: still a mechanical lift target.
         ("w", "main:low_bag", 12.0, 89.99, 89.99, 0, 1, 1, 0, 30, 0,
          "ccc333", "GC/2.5", "-O4,p", "ins_word", "[]"),
         # exact bag: word order, not an opcode census, is the residual.
         ("w", "main:exact_bag", 13.0, 93.0, 93.0, 0, 1, 1, 1, 20, 0,
          "ddd444", "GC/1.3", "-O4,p", "slot_perm", "[]"),
         # already installable and an asm transcription are not hand-author work.
         ("w", "main:closed", 14.0, 100.0, 100.0, 1, 1, 1, 1, 0, 0,
          "eee555", "GC/1.3", "-O4,p", "none", "[]"),
         ("w", "main:asm", 15.0, 99.5, 99.5, 0, 1, 1, 0, 4, 1,
          "fff666", "GC/1.3", "-O4,p", "asm", "[]")])


def check_source_wall_handoff_records_only_terminal_source_walls() -> None:
    """DEFECT #1808: a terminal source wall must be claimable lane work, not lever TEXT.

    auto151_172727 returned dry with 44/50 units bag-blocked and two >=90 size-equal bag
    walls.  Both got the correct #1797 lever, but only as candidate.next_lever TEXT: a lane
    cannot query it and a unit the selection never picks has no current-wave row.  The
    handoff must carry exactly those two walls (plus 100/100 section walls), and nothing that
    a fixer sweep can still move.  Re-recording the same wave must not duplicate rows.
    """
    import factory_loop as FL

    with tempfile.TemporaryDirectory() as td:
        db = Path(td) / "p.db"
        con = sqlite3.connect(db)
        try:
            _seed_source_walls(con)
            con.commit()
        finally:
            con.close()
        old = FL.DB
        FL.DB = db
        try:
            first = FL.record_source_walls("w")
            second = FL.record_source_walls("w")
            con = sqlite3.connect(db)
            try:
                rows = [dict(zip(
                    ("unit", "wall_class", "wave", "ts", "seq_exact", "residual_blocks",
                     "built_sha1", "compiler", "flags", "lever"), r)) for r in con.execute(
                    "SELECT unit,wall_class,wave,ts,seq_exact,residual_blocks,"
                    "built_sha1,compiler,flags,lever FROM source_wall_handoff "
                    "ORDER BY unit")]
            finally:
                con.close()
        finally:
            FL.DB = old

    assert first["recorded"] == 2, first
    assert second["recorded"] == 2, second
    assert [(r["unit"], r["wall_class"]) for r in rows] == [
        ("main:bag_wall", "bag-source"), ("main:section_wall", "section-source")], rows
    bag = next(r for r in rows if r["wall_class"] == "bag-source")
    assert bag["seq_exact"] == 99.14 and bag["residual_blocks"] == 14, bag
    assert bag["built_sha1"] == "aaa111" and bag["compiler"] == "GC/2.6", bag
    assert "BAG SOURCE REWRITE" in bag["lever"] and "w_hand_op_census" in bag["lever"], bag
    section = next(r for r in rows if r["wall_class"] == "section-source")
    assert section["seq_exact"] == 100.0, section
    assert "SECTION WALL" in section["lever"], section


def check_source_wall_handoff_ts_includes_same_pass_evidence() -> None:
    """DEFECT #1825: same-pass evidence must not make a freshly recorded wall look stale.

    A wall is declared at the end of a pass; the body measures and findings produced by
    that pass are what PRODUCED the verdict.  Using the candidate row's ts instead made
    11/30 auto153 walls (including both section walls) appear to have newer evidence,
    so the selection gate reopened exactly the units it was meant to defer.
    """
    import factory_loop as FL

    with tempfile.TemporaryDirectory() as td:
        db = Path(td) / "p.db"
        con = sqlite3.connect(db)
        try:
            _seed_source_walls(con)
            con.execute("CREATE TABLE body_measure(unit TEXT, sha1 TEXT, seq_exact REAL,"
                        " size_equal INT, ts REAL)")
            con.execute("INSERT INTO body_measure VALUES (?, ?, ?, ?, ?)",
                        ("main:bag_wall", "aaa111", 99.14, 1, 20.0))
            con.commit()
        finally:
            con.close()
        old = FL.DB
        FL.DB = db
        try:
            FL.record_source_walls("w")
            con = sqlite3.connect(db)
            try:
                ts = con.execute(
                    "SELECT ts FROM source_wall_handoff WHERE unit='main:bag_wall'"
                ).fetchone()[0]
            finally:
                con.close()
        finally:
            FL.DB = old

    assert ts == 20.0, ts


def check_source_wall_handoff_records_untagged_source_walls() -> None:
    """DEFECT #1825: a tagged-SOURCE .init wall must be claimable, not just close-trialed.

    main:__init_data is 100/100 with '.init: candidate 168 B, retail 192 B [SOURCE: needs
    a source change whatever .text does]'.  unit_sections.py:540-550 tags SOURCE only when
    .text is NOT byte-exact, so terminal_section_wall() misses it and record_source_walls()
    never published it, while the close frontier kept spending 5 zero-yield trials on it
    in auto153's final dry wave.
    """
    import factory_loop as FL

    with tempfile.TemporaryDirectory() as td:
        db = Path(td) / "p.db"
        con = sqlite3.connect(db)
        try:
            _seed_source_walls(con)
            con.execute(
                "INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                ("w", "main:init_wall", 16.0, 100.0, 100.0, 0, 1, 1, 1, 0, 0,
                 "ggg777", "GC/2.6", "-O4,p", "source init edit",
                 '["[SOURCE: needs a source change whatever .text does]", '
                 '"relocations differ  [DOWNSTREAM: resolves once .text is byte-exact]"]'))
            con.commit()
        finally:
            con.close()
        old = FL.DB
        FL.DB = db
        try:
            result = FL.record_source_walls("w")
        finally:
            FL.DB = old

    assert ("main:init_wall", "source-section") in result["walls"], result
    assert ("main:bag_wall", "bag-source") in result["walls"], result
    assert ("main:section_wall", "section-source") in result["walls"], result


def check_source_wall_handoff_prunes_closed_units() -> None:
    """DEFECT #1816: a wall row must disappear once its unit closes.

    auto152 measured main:auto_fn_8002731C_text recorded as bag-source at 91.3 in
    auto152_190656 and closed at 100.0 in auto152_191415; the row survived and would send a
    lane to already-solved work.  Both close signals must be honoured -- an installable
    candidate in any wave, and unit.status='matched' in the tree -- while a live wall on
    the same pass stays claimable.
    """
    import factory_loop as FL

    with tempfile.TemporaryDirectory() as td:
        db = Path(td) / "p.db"
        con = sqlite3.connect(db)
        try:
            _seed_source_walls(con)
            # A third, genuinely open bag wall that must survive the prune.
            con.execute(
                "INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                ("w", "main:live_wall", 16.0, 95.2, 95.2, 0, 1, 1, 0, 11, 0,
                 "ggg777", "GC/2.6", "-O4,p", "insdel_word", "[]"))
            con.commit()
        finally:
            con.close()

        old = FL.DB
        FL.DB = db
        try:
            before = FL.record_source_walls("w")
            con = sqlite3.connect(db)
            try:
                # Simulate the two ways a unit closes after its wall was recorded.
                con.execute("UPDATE candidate SET installable=1 "
                            "WHERE unit='main:bag_wall'")
                con.executescript("""
                    CREATE TABLE unit (name TEXT, module TEXT, status TEXT);
                    INSERT INTO unit VALUES ('section_wall','main','matched');
                """)
                con.commit()
            finally:
                con.close()
            after = FL.record_source_walls("w")
            con = sqlite3.connect(db)
            try:
                surviving = [r[0] for r in con.execute(
                    "SELECT unit FROM source_wall_handoff ORDER BY unit")]
            finally:
                con.close()
        finally:
            FL.DB = old

    assert [w[0] for w in before["walls"]] == [
        "main:bag_wall", "main:live_wall", "main:section_wall"], before
    assert after["pruned"] == ["main:bag_wall", "main:section_wall"], after
    assert surviving == ["main:live_wall"], surviving


def check_source_wall_handoff_records_chronic_bag_below_90() -> None:
    """DEFECT #1839: a never-equal bag across many waves is handoff work at any seq.

    The seq>=90 proxy recorded zero walls for auto155_035048 although 39 of its 41
    bag-blocked cells had 53..212 rows, no equal bag and no install ever.  A single 85%
    bag is still a relift target; the historical invariant is what makes it terminal.
    """
    import factory_loop as FL

    with tempfile.TemporaryDirectory() as td:
        db = Path(td) / "p.db"
        con = sqlite3.connect(db)
        try:
            _seed_source_walls(con)
            for i in range(20):
                con.execute(
                    "INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                    (f"h{i}" if i else "w", "main:chronic_bag", 10.0 + i, 70.0, 70.0,
                     0, 1, 1, 0, 30, 0, "hhh888", "GC/2.6", "-O4,p", "ins_word", "[]"))
            con.commit()
        finally:
            con.close()
        old = FL.DB
        FL.DB = db
        try:
            result = FL.record_source_walls("w")
        finally:
            FL.DB = old

    walls = dict(result["walls"])
    assert walls.get("main:chronic_bag") == "bag-source", result
    assert walls.get("main:low_bag") is None, result   # one 89.99 row: relift it
    assert walls.get("main:bag_wall") == "bag-source", result


def check_stale_prior_rows_do_not_hide_a_new_close() -> None:
    """DEFECT #1850 + #2269: a stale body is still the best thing the unit measured.

    auto157_081145's stale size-equal main:auto_03_80067984_text tuple made a genuine body
    look like an objective regression, so #1850 dropped stale rows from the baseline.  That
    made the unit look BRAND NEW on every later pass: auto254 (2026-12-04) reported progress
    for 229 consecutive passes while re-deriving 101 distinct bodies, 99 of them already in
    the ledger.  A stale row means the scratch FILE was overwritten, not that the tuple was
    never measured, so it stays the baseline.  The digest gate keeps its real job: the row
    is marked stale so the factory re-derives it instead of spending a lever on the dead
    path.  Re-deriving a worse body is a loss, not a new unit and not a close.
    """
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
                    path TEXT, sha1 TEXT, stale INTEGER DEFAULT 0,
                    PRIMARY KEY (wave, unit));
            """)
            con.executemany(
                "INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                [
                    # Stale best bodies: the file was rewritten, the measurement stands.
                    ("old", "main:gain", 50.0, 100.0, 100.0, 0, 1, 1, 0, 5, 0,
                     "scratch/old/gain.c", "aaaaaaaaaaaa", 1),
                    ("fresh", "main:gain", 150.0, 80.0, 80.0, 0, 1, 0, 0, 20, 0,
                     None, "bbbbbbbbbbbb", 0),
                    ("old", "main:closed", 50.0, 100.0, 100.0, 1, 1, 1, 1, 0, 0,
                     "scratch/old/closed.c", "cccccccccccc", 1),
                    ("fresh", "main:closed", 150.0, 90.0, 90.0, 1, 1, 1, 1, 0, 0,
                     None, "dddddddddddd", 0),
                ])
            con.commit()
        finally:
            con.close()
        old = FL.DB
        FL.DB = db
        try:
            p = FL.pass_progress("fresh", 100.0)
        finally:
            FL.DB = old
    assert p["progress"] is False, p
    assert p["new"] == [], p
    assert p["new_installable"] == [], p
    assert [g[0] for g in p["gains"]] == [], p
    assert sorted(x[0] for x in p["losses"]) == ["main:closed", "main:gain"], p


def check_better_body_than_a_stale_best_is_progress() -> None:
    """The corrected baseline must still count a genuine improvement over a stale best."""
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
                    path TEXT, sha1 TEXT, stale INTEGER DEFAULT 0,
                    PRIMARY KEY (wave, unit));
            """)
            con.executemany(
                "INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                [("old", "main:u", 50.0, 60.0, 60.0, 0, 1, 0, 0, 40, 0,
                  "scratch/old/u.c", "aaaaaaaaaaaa", 1),
                 ("fresh", "main:u", 150.0, 70.0, 70.0, 0, 1, 0, 0, 30, 0,
                  "scratch/fresh/u.c", "bbbbbbbbbbbb", 0)])
            con.commit()
        finally:
            con.close()
        old = FL.DB
        FL.DB = db
        try:
            p = FL.pass_progress("fresh", 100.0)
        finally:
            FL.DB = old
    assert p["progress"] is True, p
    assert [g[0] for g in p["gains"]] == ["main:u"], p


def check_stored_body_rederivation_is_not_progress() -> None:
    """DEFECT #2269: the auto254 shape, pinned.

    main:fn_8018F520's best body (66.05/80.47, 26 blocks, sha 36e9309ca9) was in the ledger
    before the run but marked stale; every pass re-measured that same sha and reported
    65.62/65.62 -> 66.05/80.47 as a gain.  All 229 passes stayed green that way.  A body the
    unit already had is a re-measurement, whatever the pass measured it at.
    """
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
                    sha1 TEXT, stale INTEGER DEFAULT 0,
                    PRIMARY KEY (wave, unit));
                CREATE TABLE candidate_try (
                    wave TEXT, unit TEXT, stage TEXT, strategy TEXT, improved INTEGER,
                    ts REAL);
            """)
            con.executemany(
                "INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)",
                [
                    # The unit's true best, already measured long before this run.
                    ("auto128_200417", "main:fn_8018F520", 40.0, 66.05, 80.47, 0, 1, 0, 0, 26, 0,
                     "36e9309ca9", 1),
                    # A worse non-stale row from the same history.
                    ("auto88_105501", "main:fn_8018F520", 20.0, 65.62, 65.62, 0, 1, 0, 0, 51, 0,
                     "d461934157", 0),
                    # This pass re-derives the best body: same sha, same tuple.
                    ("auto254_100604", "main:fn_8018F520", 150.0, 66.05, 80.47, 0, 1, 0, 0, 26, 0,
                     "36e9309ca9", 0),
                ])
            con.execute("INSERT INTO candidate_try VALUES "
                        "('auto254_100604','main:fn_8018F520','post','stored',1,150.0)")
            con.commit()
        finally:
            con.close()
        old = FL.DB
        FL.DB = db
        try:
            p = FL.pass_progress("auto254_100604", 100.0)
        finally:
            FL.DB = old
    assert p["progress"] is False, p
    assert p["gains"] == [] and p["same"] == 1, p
    assert p["material_gains"] == 0 and p["authored_gains"] == 0, p


def check_new_body_below_material_floor_is_progress() -> None:
    """#2268 survives #2269: a body the unit never had is authorship even below the floor."""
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
                    sha1 TEXT, stale INTEGER DEFAULT 0,
                    PRIMARY KEY (wave, unit));
                CREATE TABLE candidate_try (
                    wave TEXT, unit TEXT, stage TEXT, strategy TEXT, improved INTEGER,
                    ts REAL);
            """)
            # +0.14 seq, a new sha: the auto253_085630 piece-seeder shape.
            con.executemany(
                "INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)",
                [("old", "main:u", 50.0, 58.14, 58.14, 0, 1, 0, 0, 30, 0,
                  "aaaaaaaaaaaa", 0),
                 ("piece", "main:u", 150.0, 58.28, 58.28, 0, 1, 0, 0, 30, 0,
                  "bbbbbbbbbbbb", 0)])
            con.execute("INSERT INTO candidate_try VALUES ('piece','main:u',"
                        "'experiment','piece3:1:0',1,150.0)")
            con.commit()
        finally:
            con.close()
        old = FL.DB
        FL.DB = db
        try:
            p = FL.pass_progress("piece", 100.0)
        finally:
            FL.DB = old
    assert p["progress"] is True, p
    assert p["authored_gains"] == 1 and p["material_gains"] == 0, p


def _progress_for_pair(before: tuple, after: tuple) -> dict:
    """Run pass_progress on one unit whose prior and current rows are explicit tuples."""
    import factory_loop as FL

    with tempfile.TemporaryDirectory() as td:
        db = Path(td) / "p.db"
        con = sqlite3.connect(db)
        try:
            con.executescript("""
                CREATE TABLE candidate_wave (wave TEXT PRIMARY KEY, started REAL, finished REAL);
                CREATE TABLE candidate (
                    wave TEXT, unit TEXT, ts REAL, seq_exact REAL, folded_exact REAL,
                    installable INTEGER DEFAULT 0, built INTEGER DEFAULT 0,
                    size_equal INTEGER DEFAULT 0, multiset_equal INTEGER DEFAULT 0,
                    residual_blocks INTEGER, asm_block INTEGER DEFAULT 0,
                    PRIMARY KEY (wave, unit));
            """)
            con.executemany("INSERT INTO candidate_wave VALUES (?,?,?)",
                            [("base", 0.0, 50.0), ("fresh", 100.0, 200.0)])
            for wave, ts, (adm, obj) in (("base", 50.0, before), ("fresh", 150.0, after)):
                con.execute(
                    "INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                    (wave, "main:pair", ts, obj[2], obj[3], 0, 1, obj[0], obj[1],
                     -obj[4], 0 if adm else 1))
            con.commit()
        finally:
            con.close()
        old = FL.DB
        FL.DB = db
        try:
            return FL.pass_progress("fresh", 100.0)
        finally:
            FL.DB = old


def check_regressed_dominant_flips_are_not_material() -> None:
    """DEFECT #1851: a lexicographic win is not progress if the distance regresses.

    auto158 passes 4 and 7 promoted an asm prior to a real C body at 36.18/51.62 points
    lower seq_exact, with two and twelve more residual blocks.  The old _material_gain
    counted those flips and --while-progress kept sweeping exhausted cells.
    """
    import factory_loop as FL

    a03 = ((0, (0, 0, 61.86, 61.86, -19, 0)),
           (1, (1, 0, 25.68, 61.2, -21, 0)))
    fn801B1968 = ((0, (0, 0, 87.1, 87.1, -21, 0)),
                  (1, (1, 0, 35.48, 85.81, -33, 0)))
    size_only = ((0, (0, 0, 90.0, 90.0, -5, 0)),
                 (0, (1, 0, 50.0, 90.0, -5, 0)))
    assert FL._material_gain(*a03) is False
    assert FL._material_gain(*fn801B1968) is False
    assert FL._material_gain(*size_only) is False

    p = _progress_for_pair(*a03)
    assert p["gains"] == [["main:pair", list(a03[0][1]), list(a03[1][1])]], p
    assert p["material_gains"] == 0 and p["micro_gains"] == 1, p
    assert p["progress"] is False, p


def check_residual_sentinel_recovery_is_material() -> None:
    """A -1000000 -> real residual count means the body became measurable and compilable.

    auto158 pass 1 reported main:auto_fn_80066988_text's -1000000 -> -57 move as micro
    because seq_exact and folded_exact were unchanged.  The residual sentinel is the only
    distance field that moved, and it moved by ~1e6 blocks; suppress it and the gate hides
    the one kind of progress the exit criterion can still see.
    """
    import factory_loop as FL

    pair = ((0, (0, 0, 32.94, 32.94, -1000000, 0)),
            (0, (0, 0, 32.94, 32.94, -57, 0)))
    assert FL._material_gain(*pair) is True
    p = _progress_for_pair(*pair)
    assert p["material_gains"] == 1 and p["micro_gains"] == 0, p
    assert p["progress"] is True, p


def _seed_lever_spend(con: sqlite3.Connection, kind: str) -> None:
    """One unchanged unit plus trials that either spent a lever or only replayed the ledger."""
    con.executescript("""
        CREATE TABLE candidate_wave (wave TEXT PRIMARY KEY, started REAL, finished REAL);
        CREATE TABLE candidate (
            wave TEXT, unit TEXT, ts REAL, seq_exact REAL, folded_exact REAL,
            installable INTEGER DEFAULT 0, built INTEGER DEFAULT 0,
            size_equal INTEGER DEFAULT 0, multiset_equal INTEGER DEFAULT 0,
            residual_blocks INTEGER, asm_block INTEGER DEFAULT 0,
            PRIMARY KEY (wave, unit));
        CREATE TABLE candidate_try (
            wave TEXT, unit TEXT, stage TEXT, strategy TEXT, improved INTEGER,
            verdict TEXT, cost_s REAL, ts REAL);
    """)
    con.executemany("INSERT INTO candidate_wave VALUES (?,?,?)",
                    [("base", 0.0, 50.0), ("w", 100.0, 200.0)])
    con.executemany("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                    [("base", "main:u1", 50.0, 78.59, 78.91, 0, 1, 0, 0, 59, 0),
                     ("w", "main:u1", 150.0, 78.59, 78.91, 0, 1, 0, 0, 59, 0)])
    if kind == "real":
        trials = [
            ("w", "main:u1", "post", "corpus-chain:01d3a177", 0,
             "stored body chained: ok=False seq 78.59 -> 78.27 (took=False)", 34.1, 150.0),
            ("w", "main:u1", "lift", "m2c:passes3", 0,
             "2 matrix row(s) from 2 mode(s)", 37.2, 150.0),
        ]
    else:
        trials = [
            ("w", "main:u1", "prior", "prior-best", 1,
             "memo: text is not exact, so the install predicate was not re-run", 1.0, 150.0),
            ("w", "main:u1", "acquire", "stored", 0,
             "memo: text is not exact, so the install predicate was not re-run", 0.1, 150.0),
        ]
    con.executemany("INSERT INTO candidate_try VALUES (?,?,?,?,?,?,?,?)", trials)


def check_lever_spend_without_gain_stops_the_factory() -> None:
    """Operator requirement 2026-11-28: no improvement or close is a dry pass.

    Lever spend is still counted and reported for diagnosis, but it no longer keeps the
    supervisor running.  auto182 pass 2 spent 569.2 CPU-s on 69 `post` corpus-chain trials,
    116 lift and 435 recipe trials across 59 units, improved nothing and kept running under
    the old gate.  The operator now wants control back so the blocker can be repaired.
    """
    with tempfile.TemporaryDirectory() as td:
        con = sqlite3.connect(Path(td) / "p.db")
        _seed_lever_spend(con, "real")
        p = _progress_on(con, "w")
    assert p["material_gains"] == 0 and p["new_installable"] == [], p
    assert p["gains"] == [] and p["same"] == 1, p
    assert p["lever_spend"] == 2, p
    assert p["material_gains"] == 0 and p["progress"] is False, p


def check_memo_only_wave_stays_dry_with_a_verdict_column() -> None:
    """The gate must still stop a wave whose only trials are memo/prior ledger replays."""
    with tempfile.TemporaryDirectory() as td:
        con = sqlite3.connect(Path(td) / "p.db")
        _seed_lever_spend(con, "memo")
        p = _progress_on(con, "w")
    assert p["lever_spend"] == 0, p
    assert p["material_gains"] == 0 and p["progress"] is False, p


def check_seeder_subwave_spend_without_gain_stops_the_factory() -> None:
    """DEFECT #1954: seeders price cells under `<wave>-stored` and `<wave>-piece`.

    auto185_072950 spent ten real trials in those sub-waves and pass_progress filtered
    `wave=?` exactly.  The sub-wave verdicts must still be counted in `lever_spend` so the
    stop row says where the budget went, but they no longer keep --while-progress running.
    """
    with tempfile.TemporaryDirectory() as td:
        con = sqlite3.connect(Path(td) / "p.db")
        _seed_lever_spend(con, "real")
        con.executemany("INSERT INTO candidate_try VALUES (?,?,?,?,?,?,?,?)", [
            ("w-stored", "main:u1", "experiment", "stored:098d02ec", 0,
             "extab: contents differ; symbol .text in .text metadata differs", 12.0, 160.0),
            ("w-piece", "main:u1", "experiment", "piece:159:1", 0,
             ".text: candidate 2884 B, retail 2896 B", 8.0, 170.0),
        ])
        p = _progress_on(con, "w")
    assert p["lever_spend"] == 4, p
    assert p["material_gains"] == 0 and p["progress"] is False, p


def check_seeder_subwave_memo_stays_dry() -> None:
    """A memo row in a seeder sub-wave is a replay, not a lever spend."""
    with tempfile.TemporaryDirectory() as td:
        con = sqlite3.connect(Path(td) / "p.db")
        _seed_lever_spend(con, "memo")
        con.executemany("INSERT INTO candidate_try VALUES (?,?,?,?,?,?,?,?)", [
            ("w-stored", "main:u1", "experiment", "stored:098d02ec", 0,
             "memo: terminal stored seed verdict", 0.0, 160.0),
        ])
        p = _progress_on(con, "w")
    assert p["lever_spend"] == 0, p
    assert p["progress"] is False, p


def check_claim_starved_retry_enables_claimed_units() -> None:
    """A claim-starved dry pass retries over lane-held units instead of stopping (defect #1959)."""
    import factory_loop as FL

    a = argparse.Namespace(include_claimed=False, prefix="auto", limit=50)
    notice = {"claim_starved": True, "live_claims": 800,
              "reason": "live lane claims dominate"}
    retry = FL.claim_starved_retry(a, notice)
    assert retry is not None, "claim starvation must retry, not stop"
    assert retry.include_claimed is True, retry
    assert retry.prefix == "auto", retry
    assert retry.limit == 50, retry
    assert a.include_claimed is False, "the original args must be untouched"


def check_claim_starved_retry_ignores_real_exhaustion() -> None:
    """A genuinely exhausted (non-claim-starved) dry pass must not retry."""
    import factory_loop as FL

    a = argparse.Namespace(include_claimed=False)
    assert FL.claim_starved_retry(a, {"claim_starved": False,
                                      "effective_exhaustion": True}) is None
    assert FL.claim_starved_retry(a, None) is None
    assert FL.claim_starved_retry(a, {}) is None


def check_claim_starved_retry_does_not_loop() -> None:
    """Already running with --include-claimed: a dry pass stops, no infinite retry."""
    import factory_loop as FL

    a = argparse.Namespace(include_claimed=True)
    notice = {"claim_starved": True, "live_claims": 800}
    assert FL.claim_starved_retry(a, notice) is None


def check_seeder_subwave_ledger_gain_credits_parent_pass() -> None:
    """DEFECT #2145: a publishable seeder gain must survive the --while-progress gate.

    auto192_002952 had no ledger gain at all.  Once experiment() publishes one, the body is
    written under `<wave>-stored` and re-run under the parent wave; counting only the parent
    row made it look like a self re-measurement and stopped the supervisor again.
    """
    with tempfile.TemporaryDirectory() as td:
        con = sqlite3.connect(Path(td) / "p.db")
        con.executescript("""
            CREATE TABLE candidate_wave (wave TEXT PRIMARY KEY, started REAL, finished REAL);
            CREATE TABLE candidate (
                wave TEXT, unit TEXT, ts REAL, seq_exact REAL, folded_exact REAL,
                installable INTEGER DEFAULT 0, built INTEGER DEFAULT 0,
                size_equal INTEGER DEFAULT 0, multiset_equal INTEGER DEFAULT 0,
                residual_blocks INTEGER, asm_block INTEGER DEFAULT 0,
                PRIMARY KEY (wave, unit));
            CREATE TABLE candidate_try (
                wave TEXT, unit TEXT, stage TEXT, strategy TEXT, improved INTEGER, ts REAL);
        """)
        con.executemany("INSERT INTO candidate_wave VALUES (?,?,?)",
                        [("base", 0.0, 50.0), ("w-stored", 100.0, 200.0)])
        con.executemany("INSERT INTO candidate VALUES (?,?,?,?,?,?,?,?,?,?,?)", [
            ("base", "u1", 50.0, 89.86, 90.7, 0, 1, 1, 0, 40, 0),
            ("w-stored", "u1", 150.0, 100.0, 100.0, 0, 1, 1, 0, 3, 0)])
        con.executemany("INSERT INTO candidate_try VALUES (?,?,?,?,?,?)", [
            ("w-stored", "u1", "experiment", "stored:f1ca2869", 1, 150.0)])
        p = _progress_on(con, "w")
    assert p["progress"] is True, p
    assert [g[0] for g in p["gains"]] == ["u1"], p
    assert p["material_gains"] == 1 and p["remeasurements"] == 0, p
    assert p["new_installable"] == [], p


if __name__ == "__main__":
    check_resumed_wave_counts_its_own_closes()
    check_dry_wave_stays_dry()
    check_dry_revival_rotates_to_close_and_releases_only_close_memos()
    check_micro_gain_does_not_count_as_progress()
    check_material_gains_still_count()
    check_authored_micro_gain_keeps_while_progress_running()
    check_prior_only_micro_gain_stays_dry()
    check_source_wall_handoff_records_only_terminal_source_walls()
    check_source_wall_handoff_ts_includes_same_pass_evidence()
    check_source_wall_handoff_records_untagged_source_walls()
    check_source_wall_handoff_prunes_closed_units()
    check_source_wall_handoff_records_chronic_bag_below_90()
    check_stale_prior_rows_do_not_hide_a_new_close()
    check_regressed_dominant_flips_are_not_material()
    check_residual_sentinel_recovery_is_material()
    check_lever_spend_without_gain_stops_the_factory()
    check_memo_only_wave_stays_dry_with_a_verdict_column()
    check_seeder_subwave_spend_without_gain_stops_the_factory()
    check_seeder_subwave_memo_stays_dry()
    check_seeder_subwave_ledger_gain_credits_parent_pass()
    check_claim_starved_retry_enables_claimed_units()
    check_claim_starved_retry_ignores_real_exhaustion()
    check_claim_starved_retry_does_not_loop()
    print("factory_progress_gate: 21 passed")
