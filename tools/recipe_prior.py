#!/usr/bin/env python3
"""Infer a unit's build recipe from the MATCHED corpus, and record what the corpus uses.

WHY
---
`resolve_recipe` reads the build graph and `unit_post.json`, so a unit that is in the
build already has a recipe.  The failures come from units whose recorded recipe cannot
reproduce the tuple stored for them: measured on 2026-11-14, `main:auto_fn_800EA548_text`
re-measured at 0.0 positional under the flags the candidate row carried, and
`main:parse_format` compiles only under GC/3.0a3, a compiler outside retail's family -
its body can never install and any work spent on it is wasted.  Those are exactly the
units where the 5,821-unit matched corpus is the best evidence available: every matched
unit is a proof that (compiler, flags) produced an installable object for a function of
that size in that module.

WHAT THIS DOES
--------------
  * `build` aggregates the recipe of every matched unit's best body into `relm_recipe`
    (`recipe`, `units_best`, `units_hit`), so the table stops being empty and the corpus
    can be ranked by "how much of the project runs on this recipe";
  * `infer(unit)` returns the majority recipe among the matched units in the same module
    whose size is nearest, which is the prior a searcher should fall back to when its
    stored recipe does not reproduce the stored measurement.

    python3 tools/recipe_prior.py --apply          # populate relm_recipe from matched units
    python3 tools/recipe_prior.py --show
    python3 tools/recipe_prior.py --unit m9:fn_12_1FAD8
    python3 tools/recipe_prior.py --self-test
"""
from __future__ import annotations

import argparse
import collections
import json
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
for _p in (ROOT / "tools",):
    if str(_p) not in sys.path:
        sys.path.insert(0, str(_p))

import db  # noqa: E402

SCHEMA = """
CREATE TABLE IF NOT EXISTS relm_recipe (
    recipe TEXT PRIMARY KEY,
    units_best INTEGER NOT NULL DEFAULT 0,
    units_hit  INTEGER NOT NULL DEFAULT 0,
    ts REAL NOT NULL DEFAULT 0);
"""


def connect():
    con = db.connect()
    db.init(con)
    db.ensure_schema(con)
    con.executescript(SCHEMA)
    return con


def _flags(value) -> str:
    if value is None:
        return ""
    if isinstance(value, str):
        try:
            parsed = json.loads(value)
        except ValueError:
            return value
        if isinstance(parsed, list):
            return " ".join(str(x) for x in parsed)
        return value
    return " ".join(str(x) for x in value)


def recipe_of(row) -> str:
    """`compiler|flags` for a row or sqlite3.Row (both are used by callers)."""
    get = row.get if hasattr(row, "get") else (lambda k, d=None: row[k] if k in row.keys()
                                               else d)
    return f"{get('compiler') or ''}|{_flags(get('flags'))}"


def build(con) -> dict:
    """Populate `relm_recipe` from the best body of every MATCHED unit."""
    rows = list(con.execute(
        "SELECT b.compiler, b.flags, b.post FROM best_candidate b "
        "JOIN unit u ON u.module=b.module AND u.name=b.name "
        "WHERE u.status='matched' AND COALESCE(b.built,0)=1"))
    counts = collections.Counter(recipe_of(r) for r in rows)
    now = time.time()
    con.execute("DELETE FROM relm_recipe")
    con.executemany("INSERT OR REPLACE INTO relm_recipe(recipe, units_best, units_hit, ts) "
                    "VALUES (?,?,?,?)",
                    [(recipe, n, n, now) for recipe, n in counts.most_common()])
    con.commit()
    return {"matched_units": len(rows), "distinct_recipes": len(counts),
            "top": counts.most_common(5)}


def infer(con, unit: str, near: int = 20) -> dict | None:
    """The majority recipe among size-nearest MATCHED units in the same module.

    Size is the discriminator because the recipe is a module fact in this project (the
    build graph already pins it per unit); what varies is the flag set the winning body
    needed, and small functions and large ones do not share that.
    """
    row = con.execute("SELECT u.module, u.text_size FROM unit u "
                      "WHERE u.module||':'||u.name=?", (unit,)).fetchone()
    if not row:
        return None
    module, size = row[0], int(row[1] or 0)
    rows = list(con.execute(
        "SELECT b.compiler, b.flags, ABS(u.text_size - ?) d FROM best_candidate b "
        "JOIN unit u ON u.module=b.module AND u.name=b.name "
        "WHERE u.status='matched' AND u.module=? AND COALESCE(b.built,0)=1 "
        "ORDER BY d ASC LIMIT ?", (size, module, max(1, int(near)))))
    if not rows:
        return None
    counts = collections.Counter(recipe_of(r) for r in rows)
    recipe, n = counts.most_common(1)[0]
    comp, _, flags = recipe.partition("|")
    return {"unit": unit, "module": module, "recipe": recipe, "compiler": comp,
            "flags": flags.split() if flags else [],
            "support": n, "of": len(rows)}


def _self_test() -> int:
    ok = True

    def check(name, cond, detail=""):
        nonlocal ok
        if not cond:
            ok = False
            print(json.dumps({"self_test": name, "ok": False, "detail": detail}))

    import sqlite3  # noqa: PLC0415
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.executescript(SCHEMA)
    con.execute("CREATE TABLE unit(module TEXT, name TEXT, text_size INT, status TEXT)")
    con.execute("CREATE TABLE best_candidate(module TEXT, name TEXT, compiler TEXT, "
                "flags TEXT, post TEXT, built INT)")
    con.executemany("INSERT INTO unit VALUES(?,?,?,?)",
                    [("m", "a", 400, "matched"), ("m", "b", 420, "matched"),
                     ("m", "c", 9000, "matched"), ("m", "d", 410, "asm")])
    con.executemany("INSERT INTO best_candidate VALUES(?,?,?,?,?,?)",
                    [("m", "a", "GC/1.3", '["-O4,p"]', "", 1),
                     ("m", "b", "GC/1.3", '["-O4,p"]', "", 1),
                     ("m", "c", "GC/2.6", '["-O4,s"]', "", 1),
                     ("m", "d", "GC/2.6", '["-O4,s"]', "", 1)])
    check("recipe_of_joins_flags", recipe_of({"compiler": "GC/1.3",
                                              "flags": '["-O4,p","-sdata","0"]'})
          == "GC/1.3|-O4,p -sdata 0",
          recipe_of({"compiler": "GC/1.3", "flags": '["-O4,p"]'}))
    b = build(con)
    check("build_counts_matched_only", b["matched_units"] == 3, json.dumps(b))
    check("build_ranks_by_use", b["top"][0][0] == "GC/1.3|-O4,p", json.dumps(b["top"]))
    got = infer(con, "m:d")
    check("infer_prefers_nearest_size", got and got["compiler"] == "GC/1.3",
          json.dumps(got))
    check("infer_unknown_unit_is_none", infer(con, "m:zzz") is None)
    con.close()
    print(json.dumps({"self_test": "recipe_prior", "ok": ok}))
    return 0 if ok else 1


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--apply", action="store_true", help="rebuild relm_recipe")
    ap.add_argument("--show", action="store_true")
    ap.add_argument("--unit")
    ap.add_argument("--self-test", action="store_true")
    a = ap.parse_args(argv)
    if a.self_test:
        return _self_test()
    con = connect()
    try:
        if a.apply:
            print(json.dumps(build(con), indent=1))
        if a.unit:
            print(json.dumps(infer(con, a.unit), indent=1))
        if a.show:
            rows = [dict(r) for r in con.execute(
                "SELECT recipe, units_best, units_hit FROM relm_recipe "
                "ORDER BY units_best DESC LIMIT 20")]
            print(json.dumps(rows, indent=1))
        if not (a.apply or a.unit or a.show):
            print(json.dumps(infer(con, "main:auto_fn_80041BC8_text"), indent=1))
        return 0
    finally:
        con.close()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
