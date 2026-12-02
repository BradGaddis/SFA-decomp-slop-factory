#!/usr/bin/env python3
"""Reproducer for tools/factory_pass_read.py: the pass read must not lie.

The read is what the operator acts on, so every number in it has to mean what the
next decision assumes:

  * an `installable` row that is a `stage=prior` / `strategy=prior-best` replay is
    NOT authored work (auto249_113537's only installable row was such a replay), while
    a first-ever installable row for a unit is;
  * the seeder sub-waves (`<wave>-piece`, `<wave>-stored`) own their own trial rows and
    a published body shows up as a parent-wave candidate row for the same unit;
  * selection size comes from `params_json.queued_units`, because `candidate_wave.units`
    is rewritten while the pass runs (551 -> 693 observed on auto249_113537).
"""
from __future__ import annotations

import json
import os
import sqlite3
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TOOL = ROOT / "tools" / "factory_pass_read.py"
PY = sys.executable


def _build(path: Path) -> None:
    con = sqlite3.connect(path)
    for ddl in (
        "CREATE TABLE candidate_wave(wave TEXT, units INT, installable INT, started REAL,"
        " finished REAL, cpu_s REAL, params_json TEXT)",
        "CREATE TABLE candidate(wave TEXT, unit TEXT, ts REAL, stale INT, seq_exact REAL,"
        " size_equal INT, installable INT, residual_blocks INT, path TEXT,"
        " asm_block INT DEFAULT 0, sha1 TEXT, built INT DEFAULT 0)",
        "CREATE TABLE candidate_try(wave TEXT, unit TEXT, stage TEXT, strategy TEXT,"
        " improved INT, installable INT, cost_s REAL, verdict TEXT)",
        "CREATE TABLE source_wall_handoff(unit TEXT, wall_class TEXT)",
    ):
        con.execute(ddl)
    con.execute(
        "INSERT INTO candidate_wave VALUES ('w_new', 693, 2, 100.0, 200.0, 300.0, ?)",
        (json.dumps({"queued_units": 744, "skip_stages_units": 547}),))
    con.execute(
        "INSERT INTO candidate_wave VALUES ('w_new-piece', 1, 0, 100.0, 100.0, 0.0, '{}')")
    # A genuine first-ever install for `fresh`, and a prior-best replay for `replay`
    # whose installable verdict was already held by an older wave.
    for unit, path, prov in (
            ("main:fresh", "scratch/cand/w_new/main/aa.c", ("experiment", "recipe3:1:2")),
            ("main:replay", "scratch/cand/w_new/main/bb.c", ("prior", "prior-best"))):
        con.execute(
            "INSERT INTO candidate VALUES ('w_new',?,150.0,0,100.0,1,1,0,?,-0,'',1)",
            (unit, path))
        con.execute(
            "INSERT INTO candidate_try VALUES ('w_new',?,?,?,1,1,1.0,'')",
            (unit, prov[0], prov[1]))
    con.execute(
        "INSERT INTO candidate VALUES ('w_old','main:replay',50.0,0,100.0,1,1,0,"
        "'scratch/cand/w_old/main/bb.c',0,'',1)")
    # A seeded wall: the seeder sub-wave priced it and the parent wave holds the body.
    con.execute(
        "INSERT INTO candidate VALUES ('w_new','m8:fn_seeded',140.0,0,54.32,0,0,9,"
        "'scratch/cand/w_new/m8/cc.c',0,'',1)")
    con.execute(
        "INSERT INTO candidate_try VALUES ('w_new-piece','m8:fn_seeded','experiment',"
        "'piece3:1:1',1,0,7.0,'')")
    con.execute(
        "INSERT INTO candidate_try VALUES ('w_new-piece','m8:fn_seeded','experiment',"
        "'piece3:2:2',0,0,7.0,'')")
    con.execute("INSERT INTO source_wall_handoff VALUES ('m8:fn_seeded','bag-source')")
    con.commit()
    con.close()


def check_pass_read_separates_authored_work_from_replays():
    tmp = Path(tempfile.mkdtemp(prefix="pass_read_", dir=str(ROOT / "scratch" / "tmp")))
    db = tmp / "snap.db"
    _build(db)
    try:
        env = dict(os.environ, FACTORY_PASS_DB=str(db))
        out = subprocess.run([PY, str(TOOL), "w_new"], capture_output=True,
                             text=True, check=True, env=env).stdout
        rep = json.loads(out)
    finally:
        db.unlink(missing_ok=True)
        tmp.rmdir()

    assert rep["wave"]["queued_units"] == 744, rep["wave"]
    assert rep["wave"]["skip_stages_units"] == 547, rep["wave"]
    authored = [r["unit"] for r in rep["authored"]["authored"]]
    replayed = [r["unit"] for r in rep["authored"]["replayed_or_prior"]]
    assert authored == ["main:fresh"], authored
    assert replayed == ["main:replay"], replayed
    assert rep["candidates"]["installable"] == 2, rep["candidates"]
    assert rep["seeders"]["piece"]["tries"] == 2, rep["seeders"]
    assert rep["seeders"]["piece"]["cells"] == 1, rep["seeders"]
    assert rep["seeders"]["piece"]["published"] == [
        {"unit": "m8:fn_seeded", "seq": 54.32, "size_equal": 0}], rep["seeders"]
    top = {r["unit"]: r for r in rep["top"]}
    assert top["m8:fn_seeded"]["wall_class"] == "bag-source", top["m8:fn_seeded"]
    assert rep["stages"]["experiment"]["tries"] == 3, rep["stages"]
