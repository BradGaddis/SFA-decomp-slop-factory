#!/usr/bin/env python3
"""The `best_candidate` ranking must be an index search, not a sort per unit.

DEFECT #2259 (auto249_161932): `_piece_corpus_seed_order` ranks the seed pool by asking
`best_candidate` for ONE row per unit.  Every one of those calls paid
`USE TEMP B-TREE FOR LAST 6 TERMS OF ORDER BY` over all of the unit's candidate rows (the
ledger keeps up to ~290 per unit, each with a large `residual_json`).  py-spy put 20 of the
pass's 22 selection minutes in that loop before a single unit was searched.

The index has to be built from the view's own ORDER BY expressions, so the test takes the
view text from `tools/db.py` instead of restating it: if either side drifts, the plan loses
the index and this fails.  The view's answer must also be unchanged by the index - it is a
ranking index, not a cheaper definition.
"""
from __future__ import annotations

import random
import re
import sqlite3
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import db  # noqa: E402

HOT_QUERY = ("SELECT b.path,b.seq_exact,w.src FROM best_candidate b "
             "LEFT JOIN w_cand_src w ON w.unit=b.unit AND w.sha1=b.sha1 "
             "WHERE b.unit=? LIMIT 1")


def _view_ddl() -> str:
    """The `best_candidate` view exactly as db.py defines it (`_EXTRA_SCHEMA`, not SCHEMA)."""
    src = db._EXTRA_SCHEMA
    start = src.index("CREATE VIEW IF NOT EXISTS best_candidate")
    end = src.index(";", start) + 1
    return src[start:end]


def _bench(units: int = 12, rows: int = 40, seed: int = 2259) -> sqlite3.Connection:
    """A miniature `candidate` table shaped like the live one.

    `residual_json` is padded because the live row is wide: the cost being removed is
    sorting whole rows, not sorting keys.
    """
    con = sqlite3.connect(":memory:")
    con.executescript(
        "CREATE TABLE candidate ("
        " wave TEXT NOT NULL, unit TEXT NOT NULL, module TEXT NOT NULL,"
        " name TEXT NOT NULL, path TEXT, sha1 TEXT NOT NULL DEFAULT '',"
        " built INTEGER NOT NULL DEFAULT 1, size_equal INTEGER NOT NULL DEFAULT 0,"
        " multiset_equal INTEGER NOT NULL DEFAULT 0, seq_exact REAL, folded_exact REAL,"
        " residual_blocks INTEGER, installable INTEGER NOT NULL DEFAULT 0,"
        " not_installable TEXT NOT NULL DEFAULT '[]',"
        " residual_json TEXT NOT NULL DEFAULT '{}', ts REAL NOT NULL,"
        " asm_block INTEGER NOT NULL DEFAULT 0, PRIMARY KEY (wave, unit));"
        "CREATE TABLE w_cand_src (unit TEXT, sha1 TEXT, src TEXT,"
        " PRIMARY KEY (unit, sha1));")
    con.executescript(_view_ddl())
    rng = random.Random(seed)
    wide = "r" * 4000
    for u in range(units):
        unit = f"main:fn_{u:08X}"
        for r in range(rows):
            con.execute(
                "INSERT INTO candidate (wave,unit,module,name,path,sha1,size_equal,"
                "multiset_equal,seq_exact,folded_exact,installable,residual_json,ts,"
                "asm_block) VALUES (?,?,?,?,?,?,?,?,?,?,0,?,?,?)",
                (f"w{r}", unit, "main", f"fn_{u:08X}", f"scratch/cand/{unit}.c",
                 f"{u:04x}{r:04x}",
                 rng.choice((0, 1)), rng.choice((0, 1)),
                 # NULLs are legal and must keep sorting last, as COALESCE(-1) did.
                 None if r % 17 == 0 else round(rng.uniform(40, 100), 2),
                 None if r % 23 == 0 else round(rng.uniform(40, 100), 2),
                 wide,
                 # ts is the last ORDER BY term and the ledger writes it as a wall clock,
                 # so it is unique per row - that is what makes the winner well defined.
                 float(r) + u / 1000.0,
                 rng.choice((0, 0, 0, 1))))
        con.execute("INSERT INTO w_cand_src VALUES (?,?,?)", (unit, "0000" + "00", "int x;\n"))
    con.commit()
    return con


def _best(con) -> list[tuple]:
    return [tuple(r) for r in con.execute(
        "SELECT unit, rn, sha1, seq_exact FROM best_candidate ORDER BY unit")]


def _plan(con, unit: str) -> list[str]:
    return [r[3] for r in con.execute("EXPLAIN QUERY PLAN " + HOT_QUERY, (unit,))]


def check_hot_lookup_is_indexed_and_unchanged():
    con = _bench()
    without = _best(con)
    before = _plan(con, "main:fn_00000001")
    assert any("TEMP B-TREE" in step for step in before), (
        "reproducer is stale: the unfixed view should sort. Plan was %r" % (before,))

    db._ensure_hot_partial_indexes(con)
    names = {r[0] for r in con.execute(
        "SELECT name FROM sqlite_master WHERE type='index'")}
    assert "candidate_rank" in names, "the rank index was not created: %r" % (names,)

    after = _plan(con, "main:fn_00000001")
    assert "candidate_rank" in " ".join(after), (
        "the rank index is not used: %r" % (after,))
    assert not any("TEMP B-TREE" in step for step in after), (
        "the view still sorts with the rank index in place: %r" % (after,))
    con.row_factory = None
    assert _best(con) == without, (
        "the rank index changed which row wins rn=1 - it must only accelerate the view")


def check_rank_index_is_in_the_stamped_generation():
    """An existing project.db never re-runs DDL unless the stamp moves (#1908)."""
    assert "candidate_rank" in db._schema_payload(), (
        "HOT_RANK_INDEXES is not part of the schema generation: a live database that is "
        "already stamped would keep sorting best_candidate forever")


def check_ranking_loop_does_not_fetch_the_source_blob_per_unit():
    """The 40 KB `w.src` fetch is the other half of the per-unit cost (#2259).

    Ranking needs the incumbent's TEXT.  Reading it from the candidate's own path is a
    local read; `w_cand_src` is the durable copy and is only needed when that path is gone.
    Fetching the blob for every unit in the pool cost ~0.15 s/unit on a cold page cache.
    """
    import candidate_factory as CF  # noqa: PLC0415 - heavy module, only this case needs it

    con = _bench(units=2, rows=3)
    tmp = Path(tempfile.mkdtemp(prefix="rank_", dir=str(ROOT / "scratch" / "tmp")))
    live = tmp / "body.c"
    live.write_text("void fn(void) {\n    return;\n}\n")
    con.execute("UPDATE candidate SET path=? WHERE unit='main:fn_00000000'", (str(live),))
    con.execute("UPDATE candidate SET path=? WHERE unit='main:fn_00000001'",
                (str(tmp / "gone.c"),))
    con.commit()

    seen: list[str] = []

    class Rec:
        def __init__(self, inner):
            self._inner = inner

        def execute(self, sql, *a, **kw):
            seen.append(sql)
            return self._inner.execute(sql, *a, **kw)

    order = CF._piece_corpus_seed_order(Rec(con), ["main:fn_00000000", "main:fn_00000001"])
    assert sorted(order) == ["main:fn_00000000", "main:fn_00000001"], order
    first = [s for s in seen if "best_candidate" in s]
    assert first, "the ranking never queried best_candidate"
    assert "w_cand_src" not in first[0], (
        "the first ranking query still joins w_cand_src, so it pays the source blob for "
        "every unit in the pool: %r" % (first[0],))
    blobs = [s for s in seen if "w_cand_src" in s]
    assert len(blobs) == 1, (
        "the blob must be fetched only for the unit whose body file is gone, saw %r"
        % (blobs,))
    assert "main:fn_00000001" in blobs[0] or "?" in blobs[0], blobs
