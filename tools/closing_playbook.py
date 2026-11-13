#!/usr/bin/env python3
"""Learn which fixer chains actually CLOSE units, per residual class.

WHY THIS EXISTS
---------------
`wall_levers` answers "which permute strategy closed units of this class".  The `post`
stage asks a different question - "which FIXER chain packages this body" - and until now
it answered it from `reuse.WALL_FIXERS`, a hand-written wall->fixer map, plus a per-fixer
gain aggregate that never conditions on the class.  Neither is a measurement of what the
chain did on units like this one.

`body_measure` already holds that measurement: every row is (unit, body, recipe, post
chain) with the resulting seq/size.  Joining it to `finding_unit` gives, per class and per
fixer, how many chained bodies were tried and how many came out exact.  That is a
playbook: for a `prologue` wall, `frame_grow` has 71 attempts and 12 closes; for a
`register-home` wall something else does.

The consumer is `candidate_factory.priors`: it prepends the class' most precise fixers to
the chain, so a unit with no history of its own starts from the class' measured playbook
instead of the generic canonical order.

NOT A PRUNE, NOT A GUESS
------------------------
Rows are only recorded where the chain names at least one known fixer (the script-name ->
fixer map in `reuse.FIXER_SCRIPTS`), and `exact` means the packaged object was
size-equal AND at the exact sequence bar.  A chain that ran and did nothing is a `tries`
with no `exact`, which is exactly the evidence that keeps a bad fixer out.

    python3 tools/closing_playbook.py                # dry run
    python3 tools/closing_playbook.py --apply        # rebuild the table
    python3 tools/closing_playbook.py --class prologue --limit 8
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import time
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"

# The exact bar `_is_exact` and `tu_readiness` use for "the sequence is retail's".
EXACT_SEQ = 99.99

SCHEMA = """
CREATE TABLE IF NOT EXISTS closing_playbook (
    klass      TEXT NOT NULL DEFAULT '',
    fixer      TEXT NOT NULL DEFAULT '',
    tries      INTEGER NOT NULL DEFAULT 0,
    exact      INTEGER NOT NULL DEFAULT 0,
    improved   INTEGER NOT NULL DEFAULT 0,
    precision  REAL NOT NULL DEFAULT 0,
    baseline   REAL NOT NULL DEFAULT 0,
    lift       REAL NOT NULL DEFAULT 0,
    last_ts    REAL NOT NULL DEFAULT 0,
    PRIMARY KEY (klass, fixer)
);
CREATE INDEX IF NOT EXISTS closing_playbook_klass ON closing_playbook(klass, lift DESC);
CREATE TABLE IF NOT EXISTS closing_chain (
    klass      TEXT NOT NULL DEFAULT '',
    chain      TEXT NOT NULL DEFAULT '',
    tries      INTEGER NOT NULL DEFAULT 0,
    exact      INTEGER NOT NULL DEFAULT 0,
    precision  REAL NOT NULL DEFAULT 0,
    last_ts    REAL NOT NULL DEFAULT 0,
    PRIMARY KEY (klass, chain)
);
"""


def _ensure(con) -> None:
    """Create the tables, then add any column a previous build lacked.

    `CREATE TABLE IF NOT EXISTS` never changes an existing table, so a rebuild against a
    table written before `baseline`/`lift` existed would fail at the INSERT.  ALTER is
    idempotent here because it is driven by the actual column list.
    """
    con.executescript(SCHEMA)
    for table, cols in (
            ("closing_playbook", {"baseline": "REAL NOT NULL DEFAULT 0",
                                  "lift": "REAL NOT NULL DEFAULT 0"}),
            ("closing_chain", {})):
        present = {r[1] for r in con.execute(f"PRAGMA table_info({table})")}
        for name, decl in cols.items():
            if name not in present:
                con.execute(f"ALTER TABLE {table} ADD COLUMN {name} {decl}")
    con.commit()


def _connect(readonly: bool = False) -> sqlite3.Connection:
    uri = f"file:{DB}?mode=ro" if readonly else str(DB)
    con = sqlite3.connect(uri, uri=readonly, timeout=120)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=120000")
    return con


def _fixers_in(text: str) -> list[str]:
    """Known fixer names named by a post chain string, in the order they appear."""
    import reuse  # noqa: PLC0415
    out, pos = [], []
    for script, fixer in reuse.FIXER_SCRIPTS.items():
        at = (text or "").find(script)
        if at >= 0:
            out.append(fixer)
            pos.append(at)
    return [f for _, f in sorted(zip(pos, out))]


def dominant_classes(con) -> dict[str, str]:
    """unit -> its most frequent residual class, straight from the findings."""
    out: dict[str, str] = {}
    for module, unit, klass, n in con.execute(
            "SELECT module, unit, klass, COUNT(*) n FROM finding_unit "
            "WHERE klass<>'' GROUP BY module, unit, klass"):
        u = f"{module}:{unit}"
        cur = out.get(u)
        if cur is None or n > cur[1]:
            out[u] = (klass, n)
    return {u: v[0] for u, v in out.items()}


def scan(con) -> dict:
    """Aggregate chained body_measure rows by (class, fixer).

    `precision` alone is misleading here and the first build of this table proved it: the
    canonical chain names nearly every fixer, so all of them accumulate the same `tries`
    and the same handful of `exact` rows, and the ordering ends up reflecting chain
    LENGTH rather than fixer value (prologue's best fixer scored 0.058 - exactly the
    class' overall success rate).  So each cell also carries the class BASELINE and the
    `lift` over it.  A fixer that closed 50% of `extab` chains while `extab` closes 10%
    overall is doing work; one that matches the baseline is riding along.
    """
    klass_of = dominant_classes(con)
    per: dict[tuple, dict] = {}
    chains: dict[tuple, dict] = {}
    class_total: dict[str, dict] = {}
    rows = con.execute(
        "SELECT unit, post, size_equal, seq_exact, ts FROM body_measure "
        "WHERE COALESCE(post,'')<>''")
    seen = 0
    for r in rows:
        text = r["post"] or ""
        fixers = _fixers_in(text)
        if not fixers:
            continue
        klass = klass_of.get(r["unit"] or "") or ""
        if not klass:
            continue
        seen += 1
        exact = 1 if (r["size_equal"] and (r["seq_exact"] or 0) >= EXACT_SEQ) else 0
        improved = 1 if (r["seq_exact"] or 0) >= EXACT_SEQ else 0
        ts = float(r["ts"] or 0.0)
        tot = class_total.setdefault(klass, {"tries": 0, "exact": 0})
        tot["tries"] += 1
        tot["exact"] += exact
        for f in fixers:
            slot = per.setdefault((klass, f), {"tries": 0, "exact": 0, "improved": 0,
                                               "last_ts": 0.0})
            slot["tries"] += 1
            slot["exact"] += exact
            slot["improved"] += improved
            slot["last_ts"] = max(slot["last_ts"], ts)
        key = (klass, "+".join(fixers))
        c = chains.setdefault(key, {"tries": 0, "exact": 0, "last_ts": 0.0})
        c["tries"] += 1
        c["exact"] += exact
        c["last_ts"] = max(c["last_ts"], ts)
    return {"per": per, "chains": chains, "rows": seen, "klasses": len(klass_of),
            "class_total": class_total}


def apply(con, agg: dict) -> dict:
    con.execute("DELETE FROM closing_playbook")
    con.execute("DELETE FROM closing_chain")
    totals = agg["class_total"]
    rows = []
    for (k, f), v in agg["per"].items():
        tot = totals.get(k) or {"tries": 0, "exact": 0}
        prec = v["exact"] / v["tries"] if v["tries"] else 0.0
        base = tot["exact"] / tot["tries"] if tot["tries"] else 0.0
        rows.append((k, f, v["tries"], v["exact"], v["improved"], round(prec, 4),
                     round(base, 4), round(prec - base, 4), v["last_ts"]))
    con.executemany(
        "INSERT OR REPLACE INTO closing_playbook(klass, fixer, tries, exact, improved, "
        "precision, baseline, lift, last_ts) VALUES (?,?,?,?,?,?,?,?,?)", rows)
    chrows = [(k, c, v["tries"], v["exact"],
               round(v["exact"] / v["tries"], 4) if v["tries"] else 0.0, v["last_ts"])
              for (k, c), v in agg["chains"].items()]
    con.executemany(
        "INSERT OR REPLACE INTO closing_chain(klass, chain, tries, exact, precision, "
        "last_ts) VALUES (?,?,?,?,?,?)", chrows)
    con.commit()
    return {"fixer_rows": len(rows), "chain_rows": len(chrows)}


def playbook(con, klass: str, limit: int = 8, min_tries: int = 12,
             min_lift: float = 0.02) -> list[dict]:
    """The class' fixers that beat the class' own success rate, best lift first.

    `min_tries` keeps a fixer that closed one lucky chain out of two out of the list, and
    `min_lift` keeps the ones that merely rode a long canonical chain.  Both thresholds
    are deliberately conservative: a wrong fixer in the first chain costs the post stage
    its whole budget on that body.
    """
    rows = con.execute(
        "SELECT fixer, tries, exact, improved, precision, baseline, lift FROM closing_playbook "
        "WHERE klass=? AND tries>=? AND exact>0 AND lift>=? "
        "ORDER BY lift DESC, exact DESC, tries DESC LIMIT ?",
        (klass, min_tries, min_lift, limit)).fetchall()
    return [dict(r) for r in rows]


def main(argv) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--class", dest="klass", default="")
    ap.add_argument("--limit", type=int, default=8)
    ap.add_argument("--min-tries", type=int, default=3)
    a = ap.parse_args(argv)

    if a.klass:
        con = _connect(readonly=True)
        try:
            print(json.dumps({"klass": a.klass,
                              "fixers": playbook(con, a.klass, a.limit, a.min_tries),
                              "chains": [dict(r) for r in con.execute(
                                  "SELECT chain, tries, exact, precision FROM closing_chain "
                                  "WHERE klass=? ORDER BY precision DESC, exact DESC LIMIT ?",
                                  (a.klass, a.limit))]}, indent=1))
        finally:
            con.close()
        return 0

    con = _connect()
    try:
        _ensure(con)
        t0 = time.time()
        agg = scan(con)
        elapsed = round(time.time() - t0, 1)
        summary = {"chained_rows_with_class": agg["rows"],
                   "classes": agg["klasses"],
                   "fixer_cells": len(agg["per"]), "chain_cells": len(agg["chains"]),
                   "scan_s": elapsed}
        if not a.apply:
            summary["applied"] = False
            summary["note"] = "dry run: pass --apply to write the playbook"
            print(json.dumps(summary, indent=1))
            return 0
        summary.update(apply(con, agg))
        summary["applied"] = True
        print(json.dumps(summary, indent=1))
        return 0
    finally:
        con.close()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))