#!/usr/bin/env python3
"""The sweep grades 'no source' by file existence, not by unit.status == 'asm'.

Journal defect (`audit_finding` 11): 103 of 123 `not-exact` rows are clusters where no
member has a source at all, so nothing was measured - yet `--report` printed them under
"these are body work, not declarations". The grading tested `status == 'asm'`, and a
`needs-tu` unit can also have no source file.
"""
from __future__ import annotations

import sqlite3
import tempfile

import tu_decls_sweep as S


def _db(status: str, text_size: int, source: bool) -> sqlite3.Connection:
    conn = sqlite3.connect(":memory:")
    conn.execute("create table unit(module text, name text, status text, text_size int)")
    conn.execute("insert into unit values ('m2','fn_6_6918',?,?)", (status, text_size))
    return conn


def check_needs_tu_without_source_is_not_body_work():
    """The exact shape of the 103 rows: a needs-tu member with no .c on disk."""
    states = [("m2:fn_6_6918", "needs-tu", 12348, False)]
    verdict = S.grade(states, exact=False, rc=0)
    assert verdict == "no-source", f"graded {verdict!r} - counted as body work"


def check_asm_without_source_is_not_measured():
    states = [("m2:fn_6_6918", "asm", 12348, False)]
    assert S.grade(states, exact=False, rc=0) == "no-source"


def check_partial_source_is_unmeasured_not_body_work():
    states = [("m2:a", "matched", 100, True), ("m2:b", "needs-tu", 500, False)]
    verdict = S.grade(states, exact=False, rc=0)
    assert verdict == "unmeasured", f"graded {verdict!r} - the missing member was not measured"


def check_body_work_requires_every_source():
    states = [("m2:a", "matched", 100, True), ("m2:b", "needs-tu", 500, True)]
    assert S.grade(states, exact=False, rc=0) == "not-exact"
    assert S.grade(states, exact=True, rc=0) == "closed"


def check_report_does_not_call_no_source_body_work():
    """The report sentence must only sit above rows where a body really was measured."""
    with tempfile.TemporaryDirectory() as td:
        db = f"{td}/t.db"
        conn = sqlite3.connect(db)
        conn.executescript(S.SCHEMA)
        conn.execute("insert into tu_decls_sweep values (?,?,?,?,?,?,?,?,?,?,?,?)",
                     ("m2:fn_6_65FC", "m2", 12348, "prototype-conflict between members",
                      2, 3, "no-source", "0", "no source: m2:fn_6_6918", "", "", 1.0))
        conn.commit()
        conn.close()
        text = S.report_text(db)
    head, _, tail = text.partition("body work")
    assert "body work" not in text.lower() or "fn_6_65FC" not in tail.split("\n\n")[0], text
    assert "no-source" in text and "12,348" in text, text
