#!/usr/bin/env python3
"""DEFECT #2263: the donor corpus only learned the flat `main` sources.

`body_piece_index` builds the cross-unit word -> source-line corpus the piece seeder
spends, from every MATCHED body.  Its source resolver guessed `src/GF7E01/<name>.c`,
but every overlay body lives at `src/GF7E01/<module>/<name>.c`, so the corpus held
200 of the 5 170 indexable matched units.  The seeder then answered "no compatible
donor line" on exactly the open units whose only remaining lift is a corpus donor.

The fix reads `unit.c_path` - the census's own answer - and falls back to the flat and
module-subdir guesses only when the census does not know.  These cases pin both halves.
"""
from __future__ import annotations

import sqlite3
import tempfile
from pathlib import Path


def _fixture(td: str) -> tuple[Path, Path]:
    """A tree with one overlay body and a census that names it."""
    root = Path(td)
    overlay = root / "src" / "GF7E01" / "m5" / "fn_7_A20.c"
    overlay.parent.mkdir(parents=True)
    overlay.write_text("/* overlay body */\n")
    db = root / "fixture.db"
    con = sqlite3.connect(db)
    con.execute("CREATE TABLE unit(module TEXT, name TEXT, c_path TEXT)")
    con.execute("INSERT INTO unit VALUES ('m5','fn_7_A20','src/GF7E01/m5/fn_7_A20.c')")
    con.commit()
    con.close()
    return root, db


def check_source_resolves_an_overlay_body_from_the_census():
    """The defect: an overlay body under `src/GF7E01/<module>/` was invisible."""
    import body_piece_index as BPI

    with tempfile.TemporaryDirectory() as td:
        root, db = _fixture(td)
        overlay = root / "src" / "GF7E01" / "m5" / "fn_7_A20.c"

        # The old implementation guessed only the flat path; it must not see this body.
        def old_source(name: str) -> Path | None:
            for suffix in (".c", ".cp"):
                p = root / "src" / "GF7E01" / f"{name}{suffix}"
                if p.is_file():
                    return p
            return None

        assert old_source("fn_7_A20") is None
        got = BPI._source("m5:fn_7_A20", root=root, db=db)
        assert got == overlay, (got, overlay)


def check_census_path_wins_over_a_stale_flat_duplicate():
    """`c_path` is authoritative: a flat copy must not shadow the installed body."""
    import body_piece_index as BPI

    with tempfile.TemporaryDirectory() as td:
        root, db = _fixture(td)
        overlay = root / "src" / "GF7E01" / "m5" / "fn_7_A20.c"
        stale = root / "src" / "GF7E01" / "fn_7_A20.c"
        stale.write_text("/* stale flat body */\n")
        assert stale.is_file() and overlay.is_file()
        assert BPI._source("m5:fn_7_A20", root=root, db=db) == overlay


def check_missing_census_falls_back_to_the_module_subdir_guess():
    """A census row with no c_path still resolves the overlay by the module convention."""
    import body_piece_index as BPI

    with tempfile.TemporaryDirectory() as td:
        root, db = _fixture(td)
        sub = root / "src" / "GF7E01" / "m6" / "fn_8_B00.c"
        sub.parent.mkdir(parents=True)
        sub.write_text("x")
        con = sqlite3.connect(db)
        con.execute("INSERT INTO unit VALUES ('m6','fn_8_B00','')")
        con.commit()
        con.close()
        assert BPI._source("m6:fn_8_B00", root=root, db=db) == sub


def check_bare_census_degrades_to_the_name_guess_not_a_crash():
    """No census table is not an error: fall back to the guesses, resolve or return None."""
    import body_piece_index as BPI

    with tempfile.TemporaryDirectory() as td:
        root, db = _fixture(td)
        overlay = root / "src" / "GF7E01" / "m5" / "fn_7_A20.c"
        bare = root / "bare.db"
        # The overlay is still reachable through the module-subdir guess.
        assert BPI._source("m5:fn_7_A20", root=root, db=bare) == overlay
        # And a body that does not exist anywhere is a clean None, never an exception.
        assert BPI._source("m9:fn_9_nope", root=root, db=bare) is None


def check_main_module_body_resolves():
    """`main` bodies keep the flat path, which the census also names explicitly."""
    import body_piece_index as BPI

    with tempfile.TemporaryDirectory() as td:
        root = Path(td)
        mainf = root / "src" / "GF7E01" / "fn_x.c"
        mainf.parent.mkdir(parents=True)
        mainf.write_text("x")
        db = root / "fixture.db"
        con = sqlite3.connect(db)
        con.execute("CREATE TABLE unit(module TEXT, name TEXT, c_path TEXT)")
        con.execute("INSERT INTO unit VALUES ('main','fn_x','src/GF7E01/fn_x.c')")
        con.commit()
        con.close()
        assert BPI._source("main:fn_x", root=root, db=db) == mainf
