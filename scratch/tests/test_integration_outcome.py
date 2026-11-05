#!/usr/bin/env python3
"""An install must record its outcome per wave, and the wave's units must be attributable.

Journal defect (`audit_finding` 9): `integration.installed` is a literal 0 for 2,303 of
2,303 rows - `submit()` writes it before anything is installed and nothing ever updates
it - and `drain_pending.py` wrote no integration row at all. Separately the drain's
attribution compared bare manifest stems with the installer's `module:stem` reports, so
even a real install filed `installed=0`.
"""
from __future__ import annotations

import sqlite3
import tempfile
from pathlib import Path

import install_units
import integrate


def check_record_outcome_writes_a_row():
    path = Path(tempfile.mkdtemp(prefix="outc-")) / "t.db"
    install_units.record_outcome(
        wave="w_demo", manifest="/scratch/man.json",
        units=["main:fn_a", "m4:fn_b"], installed=["main:fn_a"],
        rejected=["m4:fn_b"], rc=0, path=path)
    conn = sqlite3.connect(path)
    row = conn.execute("select wave, units, installed, rejected, rc, verdict, head_commit "
                       "from integration_outcome").fetchone()
    assert row is not None, "no install outcome was recorded"
    assert row[0] == "w_demo"
    assert row[1] == 2 and row[2] == 1 and row[3] == 1, row
    assert row[5] == "partial", row          # one landed, one refused
    assert row[6], "the commit the install landed on is not recorded"


def check_record_outcome_is_idempotent_per_wave():
    path = Path(tempfile.mkdtemp(prefix="outc2-")) / "t.db"
    install_units.record_outcome("w", "m", ["main:a"], ["main:a"], [], 0, path=path)
    install_units.record_outcome("w", "m", ["main:a"], ["main:a"], [], 0, path=path)
    conn = sqlite3.connect(path)
    assert conn.execute("select count(*) from integration_outcome").fetchone()[0] == 1


def check_drain_attributes_qualified_units():
    """A bare manifest entry must match the installer's `module:stem` report."""
    provenance = {"fn_4_1FC0": ["20261104-120000-w_demo.json"]}
    ok_units = {"m4:fn_4_1FC0"}
    per_file = integrate.file_units(provenance, ok_units)
    assert per_file["20261104-120000-w_demo.json"] == ["m4:fn_4_1FC0"], per_file
    assert per_file["20261104-120000-w_demo.json"][0] in ok_units


def check_drain_key_is_canonical():
    assert integrate.canonical_unit_key("fn_x", "m4") == "m4:fn_x"
    assert integrate.canonical_unit_key("m4:fn_x", None) == "m4:fn_x"
    assert integrate.canonical_unit_key("fn_x", None) == "main:fn_x"
