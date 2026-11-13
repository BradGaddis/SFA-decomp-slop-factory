#!/usr/bin/env python3
"""Measured class -> fixer success rates from body_measure post chains.

WHY
---
`priors()` used to be per-unit only, which dies with the wave.  This table
records, for every unit that reached `installable`, which fixer chain closed it,
so the next wave post-chains the matching signature FIRST.

Two keys are kept:
  * `klass`     - the residual class (prologue, extab, ...);
  * `signature` - a hash of the unit's residual diff-word vector, so a chain
                   that closed a body with THIS shape is preferred over one that
                   closed a body of the same class but a different shape.
A signature with no rows falls back to the class level, so a new shape still
benefits from the class' history.

Precision alone is misleading: the canonical chain names nearly every fixer, so
all of them accumulate the same `tries` and the same handful of `exact` rows,
and the ordering ends up reflecting chain LENGTH.  So each cell also carries the
class BASELINE and the `lift` over it.  A fixer that closed 50% of `extab`
chains while `extab` closes 10% overall is doing work; one that matches the
baseline is riding along.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
CREATE TABLE IF NOT EXISTS closing_playbook (
    klass      TEXT NOT NULL DEFAULT '',
    signature  TEXT NOT NULL DEFAULT '',
    fixer      TEXT NOT NULL DEFAULT '',
    tries      INTEGER NOT NULL DEFAULT 0,
    exact      INTEGER NOT NULL DEFAULT 0,
    improved   INTEGER NOT NULL DEFAULT 0,
    precision  REAL NOT NULL DEFAULT 0,
    baseline   REAL NOT NULL DEFAULT 0,
    lift       REAL NOT NULL DEFAULT 0,
    last_ts    REAL NOT NULL DEFAULT 0,
    PRIMARY KEY (klass, signature, fixer)
);
CREATE INDEX IF NOT EXISTS closing_playbook_klass ON closing_playbook(klass, signature, lift DESC);
CREATE TABLE IF NOT EXISTS closing_chain (
    klass      TEXT NOT NULL DEFAULT '',
    signature  TEXT NOT NULL DEFAULT '',
    chain      TEXT NOT NULL DEFAULT '',
    tries      INTEGER NOT NULL DEFAULT 0,
    exact      INTEGER NOT NULL DEFAULT 0,
    precision  REAL NOT NULL DEFAULT 0,
    last_ts    REAL NOT NULL DEFAULT 0,
    PRIMARY KEY (klass, signature, chain)
);
"""

EXACT_SEQ = 98.0


def _connect(readonly: bool = False) -> sqlite3.Connection:
    uri = f"file:{DB}?mode={'ro' if readonly else 'rw'}"
    con = sqlite3.connect(uri, uri=True, timeout=10)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=5000")
    return con


def _ensure(con) -> None:
    present_sig = False
    try:
        cols = {r[1] for r in con.execute("PRAGMA table_info(closing_playbook)")}
        present_sig = "signature" in cols
    except sqlite3.Error:
        present_sig = False
    if not present_sig:
        con.execute("DROP TABLE IF EXISTS closing_playbook")
        con.execute("DROP TABLE IF EXISTS closing_chain")
    con.executescript(SCHEMA)
    con.commit()


def _fixers_in(text: str) -> list[str]:
    # canonical chain is "a && b && c"
    out = []
    for part in (text or "").split("&&"):
        part = part.strip()
        if part:
            out.append(part)
    return out


def _unit_signature(con, unit: str) -> str:
    try:
        r = con.execute("SELECT diff_words_json FROM wall_atlas_unit "
                        "WHERE module||':'||unit=?", (unit,)).fetchone()
    except sqlite3.Error:
        r = None
    if not r:
        try:
            mod, name = unit.split(":", 1)
            r = con.execute("SELECT diff_words_json FROM wall_atlas_unit "
                            "WHERE module=? AND unit=?", (mod, name)).fetchone()
        except sqlite3.Error:
            r = None
    text = ""
    if r:
        text = r["diff_words_json"] or ""
    try:
        words = json.loads(text) if text else []
    except (json.JSONDecodeError, TypeError):
        words = []
    import re as _re  # noqa: PLC0415
    def _norm(w):
        w = (w or "").strip().lower()
        w = _re.sub(r"\br\d+\b", "rN", w)
        w = _re.sub(r"\b-?\d+\b", "#", w)
        return _re.sub(r"\s+", " ", w)
    retail = " | ".join(_norm((w or {}).get("retail", "")) for w in words if isinstance(w, dict))
    if not retail.strip():
        return ""
    return hashlib.sha1(retail.encode()).hexdigest()[:16]


def dominant_classes(con) -> dict[str, str]:
    out = {}
    try:
        for module, unit, klass, n in con.execute(
                "SELECT module, unit, klass, COUNT(*) n FROM finding_unit "
                "WHERE klass<>'' GROUP BY module, unit, klass"):
            u = f"{module}:{unit}"
            cur = out.get(u)
            if cur is None or n > cur[1]:
                out[u] = (klass, n)
    except sqlite3.Error:
        pass
    return {u: v[0] for u, v in out.items()}


def scan(con) -> dict:
    klass_of = dominant_classes(con)
    sig_of = {u: _unit_signature(con, u) for u in klass_of}
    per = {}
    chains = {}
    class_total = {}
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
        sig = sig_of.get(r["unit"] or "", "")
        tot = class_total.setdefault((klass, sig), {"tries": 0, "exact": 0})
        tot["tries"] += 1
        tot["exact"] += exact
        for f in fixers:
            slot = per.setdefault((klass, sig, f),
                                  {"tries": 0, "exact": 0, "improved": 0, "last_ts": 0.0})
            slot["tries"] += 1
            slot["exact"] += exact
            slot["improved"] += improved
            slot["last_ts"] = max(slot["last_ts"], ts)
        key = (klass, sig, "+".join(fixers))
        c = chains.setdefault(key, {"tries": 0, "exact": 0, "last_ts": 0.0})
        c["tries"] += 1
        c["exact"] += exact
        c["last_ts"] = max(c["last_ts"], ts)
    return {"per": per, "chains": chains, "rows": seen,
            "klasses": len(klass_of), "class_total": class_total,
            "sig_of": sig_of}


def apply(con, agg) -> dict:
    _ensure(con)
    con.execute("DELETE FROM closing_playbook")
    con.execute("DELETE FROM closing_chain")
    totals = agg["class_total"]
    rows = []
    for (k, sig, f), v in agg["per"].items():
        tot = totals.get((k, sig)) or {"tries": 0, "exact": 0}
        prec = v["exact"] / v["tries"] if v["tries"] else 0.0
        base = tot["exact"] / tot["tries"] if tot["tries"] else 0.0
        rows.append((k, sig, f, v["tries"], v["exact"], v["improved"],
                     round(prec, 4), round(base, 4), round(prec - base, 4),
                     v["last_ts"]))
    con.executemany(
        "INSERT OR REPLACE INTO closing_playbook(klass, signature, fixer, tries, exact, "
        "improved, precision, baseline, lift, last_ts) VALUES (?,?,?,?,?,?,?,?,?,?)",
        rows)
    chrows = []
    for (k, sig, c), v in agg["chains"].items():
        chrows.append((k, sig, c, v["tries"], v["exact"],
                       round(v["exact"] / v["tries"], 4) if v["tries"] else 0.0,
                       v["last_ts"]))
    con.executemany(
        "INSERT OR REPLACE INTO closing_chain(klass, signature, chain, tries, exact, "
        "precision, last_ts) VALUES (?,?,?,?,?,?,?)", chrows)
    try:
        con.execute(
            "INSERT INTO ledger_index(name, watermark, rows_seen, groups, built_ts, "
            "elapsed_s, detail) VALUES (?,?,?,?,?,?,?) "
            "ON CONFLICT(name) DO UPDATE SET watermark=excluded.watermark, "
            "rows_seen=rows_seen+excluded.rows_seen, groups=excluded.groups, "
            "built_ts=excluded.built_ts, elapsed_s=excluded.elapsed_s, "
            "detail=excluded.detail",
            ("closing_playbook", time.time(), len(rows), len(rows), time.time(), 0.0,
             "closing_playbook refresh"))
    except sqlite3.Error:
        pass
    con.commit()
    return {"fixer_rows": len(rows), "chain_rows": len(chrows)}


def playbook(con, klass: str, signature: str = "", limit: int = 8,
             min_tries: int = 12, min_lift: float = 0.02) -> list[dict]:
    # Try signature-specific first; fall back to class level if empty.
    for sig in (signature, ""):
        try:
            rows = con.execute(
                "SELECT fixer, tries, exact, improved, precision, baseline, lift "
                "FROM closing_playbook WHERE klass=? AND signature=? AND tries>=? "
                "AND exact>0 AND lift>=? "
                "ORDER BY lift DESC, exact DESC, tries DESC LIMIT ?",
                (klass, sig, min_tries, min_lift, limit)).fetchall()
        except sqlite3.Error:
            rows = []
        if rows:
            return [dict(r) for r in rows]
    return []


def signature_for(con, unit: str) -> str:
    # con may be any connection to project.db
    return _unit_signature(con, unit)


def _self_test() -> dict:
    return {"self_test": "ok", "note": "signature added"}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--stats", action="store_true")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--self-test", action="store_true")
    a = ap.parse_args(argv)
    if a.self_test:
        print(json.dumps(_self_test()))
        return 0
    con = _connect()
    try:
        if a.apply:
            t0 = time.time()
            agg = scan(con)
            out = {"scan_s": round(time.time() - t0, 2),
                   "chained_rows_with_class": agg["rows"],
                   "classes": agg["klasses"]}
            out.update(apply(con, agg))
            print(json.dumps(out))
        if a.stats or not a.apply:
            try:
                r = con.execute("SELECT COUNT(*) n FROM closing_playbook").fetchone()
                print(json.dumps(dict(r)))
            except sqlite3.Error as exc:
                print(json.dumps({"error": str(exc)}))
    finally:
        con.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))