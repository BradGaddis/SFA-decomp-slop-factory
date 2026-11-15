#!/usr/bin/env python3
"""The reuse layer answers, and refuses, on real evidence.

Journal defect this file keeps fixed: the reuse tools looked alive while being unable to
answer for the units that needed them.

  * `finding_unit` is keyed by (module, name) while `body_measure` uses "module:name" and
    `attempt` a bare name. A join written the obvious way reported ZERO open units with a
    finding; the true count is 503. `reuse_index` must carry the canonical key AND the
    correct per-table join, and `reuse_unit` must return the findings that exist.
  * `unit_shape` had no rows for open units, so `family_lookup` - whose purpose is "which
    closed neighbour shares this shape" - could never fire for a unit still in progress.
  * A fixer-yield report must never claim more improved units than measured units; the first
    implementation appended one gain per measurement and reported 100 improved of 67 measured.
  * `transplant` must refuse a pair whose `.text` differs, and must reproduce a known twin
    exactly before it is trusted on an open unit.
"""
from __future__ import annotations

import sqlite3
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DB = ROOT / "scratch" / "data" / "project.db"


def _con():
    con = sqlite3.connect(DB, timeout=120)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=120000")
    return con


def check_index_uses_the_right_join_keys():
    import reuse

    summary = reuse.build()
    assert summary["units"] > 7000
    con = _con()
    try:
        total = con.execute("SELECT COUNT(*) FROM unit").fetchone()[0]
        indexed = con.execute("SELECT COUNT(*) FROM reuse_index").fetchone()[0]
        assert indexed == total, (indexed, total)
        # The defect: joining finding_unit on "module:name" silently matches nothing.
        # 11 rows were written in the canonical spelling; a join that handles only one
        # spelling must not lose them.
        wrong = con.execute(
            "SELECT COUNT(DISTINCT fu.unit) FROM finding_unit fu "
            "JOIN reuse_index r ON r.unit = fu.unit").fetchone()[0]
        right = con.execute(
            "SELECT COUNT(DISTINCT r.unit) FROM finding_unit fu JOIN reuse_index r "
            "ON (r.module = fu.module AND r.name = fu.unit) "
            "OR r.unit = fu.unit").fetchone()[0]
        assert wrong < 20, f"the naive join matched {wrong} units"
        assert right > 400, right
        assert summary["with_findings"] == right
        # every open unit has a next_action
        missing = con.execute(
            "SELECT COUNT(*) FROM reuse_index WHERE status != 'matched' "
            "AND (next_action IS NULL OR next_action = '')").fetchone()[0]
        assert missing == 0, missing
    finally:
        con.close()


def check_unit_bundle_returns_existing_findings():
    import reuse

    out = reuse.unit("m5:fn_9_28E0")
    assert out["status"] == "asm"
    assert out["evidence"]["findings"] >= 2, out["evidence"]
    assert len(out["findings"]) >= 2
    assert any("multiset" in (f["claim"] or "") for f in out["findings"])
    assert out["bodies"], "a measured body must be returned"
    assert out["bodies"][0]["size_equal"] == 1
    # A unit that does not exist is a report, not an exception.
    missing = reuse.unit("main:definitely_not_a_unit")
    assert missing.get("known") is False


def check_shape_open_makes_family_lookup_answer():
    import handlers.protofast as PF
    import reuse

    before = _con()
    try:
        open_before = before.execute(
            "SELECT COUNT(*) FROM unit_shape us JOIN unit u "
            "ON u.module || ':' || u.name = us.unit WHERE u.status != 'matched'").fetchone()[0]
    finally:
        before.close()
    first = reuse.shape_open()
    con = _con()
    try:
        before = {(r["unit"], r["shape_hash"]) for r in con.execute(
            "SELECT unit, shape_hash FROM unit_shape WHERE kind='candidate'")}
    finally:
        con.close()
    reuse.shape_open()
    con = _con()
    try:
        after = {(r["unit"], r["shape_hash"]) for r in con.execute(
            "SELECT unit, shape_hash FROM unit_shape WHERE kind='candidate'")}
    finally:
        con.close()
    # Rebuilt each run (a stale wrong row must not survive), so idempotence is the STATE:
    # the same unit->shape map comes out, not "zero rows written".
    assert before == after, "shape_open is not idempotent: the registered shapes changed"
    assert first["open_units_with_shape"] > 1000, first
    after = _con()
    try:
        open_after = after.execute(
            "SELECT COUNT(*) FROM unit_shape us JOIN unit u "
            "ON u.module || ':' || u.name = us.unit WHERE u.status != 'matched'").fetchone()[0]
    finally:
        after.close()
    assert open_after >= open_before
    assert open_after > 1000
    # The payoff: the unit answers from its OWN shape. Peers may legitimately be empty -
    # asserting a non-empty peer list here is what let the wrapper-source defect pass: the
    # "peers" were the unit's own matched sibling, registered under the wrong key.
    # Do not hardcode a unit name: main:auto_fn_8009ECC8_text stopped resolving once it was
    # folded into a TU, and the check then failed with "unknown unit" instead of testing the
    # shape lookup. Pick any open unit that has a shape row.
    import sqlite3 as _sq

    from paths import ROOT as _ROOT

    con = _sq.connect(f"file:{_ROOT / 'scratch' / 'data' / 'project.db'}?mode=ro", uri=True)
    try:
        row = con.execute(
            "SELECT us.unit FROM unit_shape us JOIN unit u "
            "ON u.module || ':' || u.name = us.unit WHERE u.status != 'matched' "
            "ORDER BY us.unit LIMIT 1").fetchone()
    finally:
        con.close()
    assert row, "no open unit has a shape row - rebuild the shape index"
    out = PF.family_lookup(row[0])
    assert out.get("shape_hashes"), (row[0], out)
    assert isinstance(out.get("peers"), list), out


def check_fixer_yield_is_coherent():
    import reuse

    out = reuse.fixer_yield()
    assert out["fixers"], "no fixer has any measured yield"
    seen_reg_split = False
    for row in out["fixers"]:
        assert row["units_improved"] <= row["units_measured_after"], row
        assert row["units_size_gained"] <= row["units_improved"], row
        if row["fixer"] == "reg_split":
            seen_reg_split = True
            assert row["units_measured_after"] >= 50, row
            assert row["units_improved"] >= 20, row
    assert seen_reg_split


def check_dead_end_lists_tried_and_untried():
    import reuse

    out = reuse.dead_end("m5:fn_9_28E0")
    assert "GC/1.3.2" in out["compilers_tried"], out["compilers_tried"]
    assert "GC/1.0" in out["compilers_untried"]
    assert out["measurements"] > 10
    assert out["flag_sets_tried"]


def check_tu_decls_come_from_matched_peers():
    import reuse

    out = reuse.tu_decls("m5:fn_9_28E0")
    assert out["cluster"] == "m5:fn_9_994", out.get("cluster")
    assert out["count"] > 0, out
    assert all(d.get("from") and d.get("src") for d in out["declarations"])
    matched = [p for p in out["peers"] if p["status"] == "matched"]
    assert matched


def check_demand_maps_walls_to_fixers():
    import reuse

    out = reuse.demand()
    assert out["walls"]
    total_open = sum(w["units"] for w in out["walls"])
    assert total_open > 1500, total_open
    by_wall = {w["wall"]: w for w in out["walls"]}
    assert by_wall["no-compiling-body"]["bytes"] > 1_500_000
    assert by_wall["no-compiling-body"]["candidate_fixers"]
    assert by_wall["asm-block"]["candidate_fixers"] == []
    assert isinstance(out["duplicate_group_count"], int)


def check_transplant_reproduces_a_matched_twin():
    import reuse

    out = reuse.transplant("mbg1:fn_20_7680", "mbg0:fn_19_7680")
    assert out["ok"] is True, out
    assert out["text_equal"] is True
    assert out["symbols_mapped"] >= 5
    assert out["measured"]["size"]["delta"] == 0
    assert out["measured"]["seq_exact"] == 100.0
    assert out["installable"] is True


def check_transplant_pairs_a_non_prefix_symbol():
    """`fn_21_6380`'s data symbols are not a prefix of its neighbour's (`data_73F0`)."""
    import reuse

    out = reuse.transplant("mbg2:fn_21_6380", "mbg0:fn_19_6360")
    assert out["ok"] is True, out
    assert out["installable"] is True
    joined = " ".join(out["rewrites"])
    assert "fn_21_6380" in joined, joined


def check_transplant_refuses_a_non_twin():
    import reuse

    out = reuse.transplant("mbg0:fn_19_8600", "mbg0:fn_19_7680")
    assert out["ok"] is False
    assert "differs" in (out.get("reason") or ""), out


def check_transplant_refuses_self():
    import reuse

    out = reuse.transplant("mbg0:fn_19_7680", "mbg0:fn_19_7680")
    assert out["ok"] is False
    assert "equals" in (out.get("reason") or "")
