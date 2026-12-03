#!/usr/bin/env python3
"""DEFECT #2262: the piece plan is a pure function, so paying for it twice is a defect.

Measured on `auto249_161932`: the selection/seed phase spent ~15,330 CPU-s that no
`candidate_try` row recorded.  The piece seeder analyses 32 units per forced pass and every
analysis compiles the base body plus up to four donors through the incumbent's full post
chain (~5 builds), then throws the answer away.  The next pass rebuilds the same plan from
the same inputs: `m3:fn_7_3CF8` was re-planned and re-published at the identical sha1
`1264e15d...` on at least five waves in 24 h.

A plan is a pure function of (base text, donor set, recipe, post chain, retail object), so
it is memoised on exactly that key.  These reproducers pin:

* the second `analyse` of an unchanged unit performs ZERO builds and says `memo: true`;
* an edited base body (new text) re-derives instead of serving the stale plan;
* a database without the memo table degrades to re-deriving, never to an exception, so the
  seeder cannot be broken by a schema that has not been created yet.

The DB and the body file live under `scratch/tmp/tests`; nothing here touches
`scratch/data/project.db`.
"""
from __future__ import annotations

import sqlite3
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import body_try_piece as BTP  # noqa: E402


def _words(*values: int) -> bytes:
    return b"".join(v.to_bytes(4, "big") for v in values)


def _fixture(text: str):
    """A temp DB with one incumbent and a temp body file holding `text`."""
    tmp = Path(tempfile.mkdtemp(prefix="pieceplan_", dir=ROOT / "scratch" / "tmp" / "tests"))
    body = tmp / "body.c"
    body.write_text(text)
    db = tmp / "in.db"
    con = sqlite3.connect(str(db))
    con.execute("CREATE TABLE best_candidate(unit TEXT, sha1 TEXT, path TEXT, "
                "compiler TEXT, flags TEXT, post TEXT)")
    con.execute("INSERT INTO best_candidate VALUES (?,?,?,?,?,?)",
                ("main:fn_1", "aaa", str(body),
                 "GC/1.3.2", '["-O4,p"]', ""))
    con.commit()
    con.close()
    return tmp, body, db


class _Patched:
    """Patch BTP's DB factory, its two build/query entry points and the retail digest."""

    def __init__(self, db: Path, base_words: bytes, retail: bytes, donor_text: str):
        self.db = db
        self.base_words = base_words
        self.retail = retail
        self.donor_text = donor_text
        self.compiles = 0
        self.saved = {}

    def __enter__(self):
        self.saved = {
            "_db": BTP._db,
            "_pmap": BTP._pmap,
            "_donors_on": BTP._donors_on,
            "_retail_digest": BTP._retail_digest,
        }

        def _db():
            con = sqlite3.connect(str(self.db), timeout=30)
            con.row_factory = sqlite3.Row
            return con

        def _pmap(text, unit, compiler, flags, suffix, tag, post=""):
            self.compiles += 1
            donor = tag == "donortry"
            return {"spans": {1: (0, 4), 2: (4, 8)},
                    "words": self.base_words if not donor else _words(0x1000, 0x3000),
                    "retail": self.retail, "pieces": [], "obj": None}, ""

        def _donors_on(con, unit, base_sha, limit):
            return [{"sha1": "donor1", "src": self.donor_text,
                     "compiler": "GC/1.3.2", "flags": None, "post": ""}]

        BTP._db = _db
        BTP._pmap = _pmap
        BTP._donors_on = _donors_on
        BTP._retail_digest = lambda _unit: "retail-digest"
        return self

    def __exit__(self, *exc):
        for name, value in self.saved.items():
            setattr(BTP, name, value)
        return False


BASE = "void f(void) {\n    return 1;\n}\n"
DONOR = "void f(void) {\n    return 2;\n}\n"


def check_second_analysis_of_an_unchanged_unit_spends_no_build():
    tmp, body, db = _fixture(BASE)
    try:
        with _Patched(db, _words(0x1000, 0x2000), _words(0x1000, 0x3000), DONOR) as p:
            first = BTP.analyse("main:fn_1")
            assert "error" not in first, first
            assert first["residual_words"] == 1, first
            assert first["plan"] and first["plan"][0]["variants"] == ["return 2;"], first
            first_cost = p.compiles
            assert first_cost == 2, p.compiles  # base + one donor

            second = BTP.analyse("main:fn_1")
            assert "error" not in second, second
            assert p.compiles == first_cost, (p.compiles, first_cost)
            assert second.get("memo") is True, second
            assert second["plan"] == first["plan"], second
    finally:
        _cleanup(tmp)


def check_an_edited_base_body_reopens_the_plan():
    tmp, body, db = _fixture(BASE)
    try:
        with _Patched(db, _words(0x1000, 0x2000), _words(0x1000, 0x3000), DONOR) as p:
            assert "error" not in BTP.analyse("main:fn_1")
            before = p.compiles
            body.write_text("void f(void) {\n    return 9;\n}\n")
            again = BTP.analyse("main:fn_1")
            assert "error" not in again, again
            assert again.get("memo") is None, again
            assert p.compiles == before + 2, (p.compiles, before)
    finally:
        _cleanup(tmp)


def check_a_missing_memo_table_only_disables_the_memo():
    """A DB that refuses the DDL must degrade to re-deriving, never to an exception."""
    tmp, _body, db = _fixture(BASE)
    try:
        con = sqlite3.connect(str(db))
        con.row_factory = sqlite3.Row
        try:
            # No `piece_plan_memo` table: a read and a write both surface as sqlite3.Error
            # and are swallowed, which is the read-only/locked-DB path.
            assert BTP._plan_memo_get(con, "nope") is None
            BTP._plan_memo_put(con, "k", "main:fn_1", "aaa", [], {"unit": "main:fn_1"})
        finally:
            con.close()
        BTP._PLAN_MEMO_READY.clear()

        saved = BTP._ensure_plan_memo
        BTP._ensure_plan_memo = lambda _con: None   # the DDL refused
        try:
            with _Patched(db, _words(0x1000, 0x2000), _words(0x1000, 0x3000), DONOR) as p:
                assert "error" not in BTP.analyse("main:fn_1")
                assert "error" not in BTP.analyse("main:fn_1")
                # Without the memo both calls derive: 2 builds each, and no failure.
                assert p.compiles == 4, p.compiles
        finally:
            BTP._ensure_plan_memo = saved
    finally:
        _cleanup(tmp)


def check_the_memo_table_is_created_lazily_on_the_hot_path():
    """`analyse` uses a lean connection, so it must still be able to memoise."""
    tmp, _body, db = _fixture(BASE)
    try:
        BTP._PLAN_MEMO_READY.clear()
        with _Patched(db, _words(0x1000, 0x2000), _words(0x1000, 0x3000), DONOR) as p:
            assert "error" not in BTP.analyse("main:fn_1")
            assert "error" not in BTP.analyse("main:fn_1")
            assert p.compiles == 2, p.compiles
    finally:
        _cleanup(tmp)


def _cleanup(tmp: Path) -> None:
    BTP._PLAN_MEMO_READY.clear()
    for path in sorted(tmp.rglob("*"), reverse=True):
        try:
            path.unlink() if path.is_file() else path.rmdir()
        except OSError:
            pass
    try:
        tmp.rmdir()
    except OSError:
        pass
