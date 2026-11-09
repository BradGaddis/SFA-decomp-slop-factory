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
    from unit_sections import KNOWN_BUILD_BREAKING as KBB

    assert KBB, "the known-bad list is empty - the fixture lost its subject"
    bad = sorted(KBB)[0]
    module, name = bad.split(":", 1)
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE unit(module TEXT, name TEXT, status TEXT, text_size INT,"
                " functions INT)")
    con.execute("INSERT INTO unit VALUES (?,?, 'asm', 100, 1)", (module, name))
    con.execute("INSERT INTO unit VALUES ('main', '__ok_test', 'asm', 100, 1)")
    args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                              wave="unittest_wave", force=True, include_claimed=True,
                              limit=0)
    rows = CF.select_units(con, args)
    names = {f"{r['module']}:{r['name']}" for r in rows}
    assert bad not in names, names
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
    con.execute("CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL)")
    con.execute("INSERT INTO unit VALUES ('main', '__fresh_test', 'asm', 100, 1)")
    con.execute("INSERT INTO candidate VALUES ('oldwave', 'main:__fresh_test', ?)",
                (time.time() - 60,))
    args = argparse.Namespace(status="all", class_=None, module=None, order="size-asc",
                              wave="freshness_wave", force=False, include_claimed=True,
                              limit=0)
    rows = CF.select_units(con, args)
    assert "__fresh_test" not in {r["name"] for r in rows}, rows
    args.force = True
    rows = CF.select_units(con, args)
    assert "__fresh_test" in {r["name"] for r in rows}, rows
