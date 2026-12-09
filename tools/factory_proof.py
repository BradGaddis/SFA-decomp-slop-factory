#!/usr/bin/env python3
"""Prove a candidate leaves the IMAGE green before the factory calls it installable.

WHY THIS EXISTS
---------------
`unit_sections.verdict` compares .text, sections, relocations and the symbol table, all from
the object.  It cannot see the thing the install actually does: stage the source, rebuild the
module and hash the DOL/REL.  A body can pass the object predicate and still move the image
(a symbol it defines collides with another unit's, a section lands at a different offset), and
the only place that shows up today is the orchestrator's lander, which refuses the row and
sends the unit back to the frontier after the factory has already spent the pass.

So the factory now proves the image itself, at hand-off time, and DEMOTES what fails: the
hand-off row is removed, the body's `installable` flag is cleared, an `image-proof-failed`
row is written to source_wall_handoff, and the unit stays open for the next pass.

The proof is `link_screen.screen_entries` - the same body `integrate.py` runs - which takes the
build lock, stages the row in the shared tree, builds, compares the image hash and restores.
It is expensive (minutes per row), which is why it runs ONLY on a body that already passed the
no-op-post predicate, never on the interior of a search.

    python3 tools/factory_proof.py --unit main:fn_X --src scratch/cand/.../x.c \
        --compiler GC/1.3 --flags "-O4,p" [--dry-run]
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"
IMAGED = {}

PROOF_SCHEMA = """
CREATE TABLE IF NOT EXISTS image_proof(
  unit TEXT, sha1 TEXT, result TEXT, ts REAL, note TEXT, PRIMARY KEY(unit, sha1))
"""

SCHEMA = """
CREATE TABLE IF NOT EXISTS candidate_proof_pending(
  unit TEXT PRIMARY KEY, sha1 TEXT, src TEXT, compiler TEXT, flags TEXT,
  wave TEXT, ts REAL, tried INTEGER DEFAULT 0, note TEXT)
"""


def ensure_schema(con: sqlite3.Connection | None = None) -> None:
    own = con is None
    if own:
        con = sqlite3.connect(DB, timeout=60)
    try:
        con.execute(SCHEMA)
        con.commit()
    finally:
        if own:
            con.close()


def _key(entry: dict) -> str:
    unit = entry.get("unit") or ""
    return unit if ":" in unit else f"{entry.get('module', 'main')}:{unit}"


def _src_sha(path: str) -> str:
    import hashlib  # noqa: PLC0415
    try:
        return hashlib.sha1(Path(path).read_bytes()).hexdigest()
    except OSError:
        return ""


def _proof_cache_load() -> dict[tuple, str]:
    try:
        con = sqlite3.connect(DB, timeout=20)
        con.execute(PROOF_SCHEMA)
        rows = con.execute("SELECT unit, sha1, result FROM image_proof").fetchall()
        con.close()
        return {(u, h): r for u, h, r in rows}
    except sqlite3.Error:
        return {}


def _proof_cache_save(entries: list[tuple]) -> None:
    if not entries:
        return
    try:
        con = sqlite3.connect(DB, timeout=20)
        con.execute(PROOF_SCHEMA)
        con.executemany(
            "INSERT OR REPLACE INTO image_proof(unit, sha1, result, ts, note) "
            "VALUES (?,?,?,?,?)", entries)
        con.commit()
        con.close()
    except sqlite3.Error:
        pass


def prove(rows: list[dict]) -> dict:
    """Return {'safe': [...], 'bad': [...]} for this batch, by image hash.

    A batch proof is tried first because a drain installs a batch together; only a batch that
    fails to hash falls back to the per-row screen, which names the culprit.  `screen_entries`
    raises ScreenError when the tree is not in its green baseline; that is reported as
    "unproven", never as safe.
    """
    import link_screen as LS  # noqa: PLC0415

    rows = [r for r in rows if r.get("unit") and r.get("src")]
    if not rows:
        return {"safe": [], "bad": [], "note": "no rows"}
    # PROOF-ONCE. A proof rebuilds the module; a body whose (unit, sha1) was already proved has
    # the same answer until the body changes, so a later pass pays nothing for it. Measured
    # 2026-12-09: a demoted body was re-proved on every pass.
    cache = _proof_cache_load()
    cached_safe = [r for r in rows if cache.get((_key(r), _src_sha(r["src"]))) == "safe"]
    cached_bad = [r for r in rows if cache.get((_key(r), _src_sha(r["src"]))) == "bad"]
    todo = [r for r in rows if r not in cached_safe and r not in cached_bad]
    if not todo:
        return {"safe": [_key(r) for r in cached_safe],
                "bad": [_key(r) for r in cached_bad], "note": "cached proof"}
    rows = todo
    try:
        safe_rows = LS.screen_batch(rows)
    except Exception as exc:  # noqa: BLE001
        return {"safe": [], "bad": [_key(r) for r in rows],
                "note": f"batch proof failed: {type(exc).__name__}: {exc}"[:300]}
    if safe_rows:
        _proof_cache_save([(_key(r), _src_sha(r["src"]), "safe", time.time(), "batch")
                           for r in rows])
        return {"safe": [_key(r) for r in cached_safe] + [_key(r) for r in safe_rows],
                "bad": [_key(r) for r in cached_bad], "note": "batch SAFE"}
    safe: list[str] = []
    bad: list[str] = []
    notes: list[str] = []
    for row in rows:
        try:
            got = LS.screen_entries([row])
        except Exception as exc:  # noqa: BLE001
            got = []
            notes.append(f"{_key(row)}: {type(exc).__name__}: {exc}"[:160])
        (safe if got else bad).append(_key(row))
    _proof_cache_save([(u, _src_sha(next((r["src"] for r in rows if _key(r) == u), "")),
                        "safe", time.time(), "per-row") for u in safe] +
                      [(u, _src_sha(next((r["src"] for r in rows if _key(r) == u), "")),
                        "bad", time.time(), "per-row") for u in bad])
    return {"safe": [_key(r) for r in cached_safe] + safe,
            "bad": [_key(r) for r in cached_bad] + bad,
            "note": "; ".join(notes)[:400] or "per-row screen"}


def demote(unit: str, why: str) -> dict:
    """Take a failed candidate out of the installable set and put the unit back to work."""
    con = sqlite3.connect(DB, timeout=120)
    try:
        con.execute("DELETE FROM installable_handoff WHERE unit=?", (unit,))
        con.execute(
            "UPDATE candidate SET installable=0 WHERE unit=? AND installable=1 "
            "AND ts=(SELECT MAX(ts) FROM candidate WHERE unit=? AND installable=1)",
            (unit, unit))
        con.execute(
            "INSERT OR REPLACE INTO source_wall_handoff(unit, wall_class, wave, ts, seq_exact, "
            "residual_blocks, built_sha1, compiler, flags, lever) VALUES (?,?,?,?,?,?,?,?,?,?)",
            (unit, "image-proof-failed", "factory", time.time(), None, None, "",
             "", "", (why or "")[:300]))
        con.commit()
    finally:
        con.close()
    return {"unit": unit, "demoted": True, "why": (why or "")[:300]}


def handoff(unit: str, src: str, compiler, flags, folded, detail: str) -> dict:
    """Prove, then queue. Returns {ok, safe, demoted}."""
    row = {"unit": unit, "src": str(src), "compiler": compiler or "", "flags": flags or [],
           "post": "true"}
    proof = prove([row])
    if unit in proof["safe"]:
        con = sqlite3.connect(DB, timeout=120)
        try:
            con.execute(
                "INSERT OR REPLACE INTO installable_handoff(unit, ts, reason, detail, src, "
                "compiler, flags, folded) VALUES (?,?,?,?,?,?,?,?)",
                (unit, time.time(), "bare-exact+image", detail[:400],
                 str(Path(src).resolve().relative_to(ROOT)) if Path(src).is_absolute()
                 else str(src), compiler or "", " ".join(flags or []), folded))
            con.commit()
        finally:
            con.close()
        return {"unit": unit, "ok": True, "safe": True}
    demoted = demote(unit, proof.get("note") or "image hash moved")
    return {"unit": unit, "ok": False, "safe": False, "demoted": demoted}


def handoff_many(rows: list[dict]) -> dict:
    """Prove a BATCH with one build, then queue or demote per row.

    The proof is a full rebuild of the shared module, ~70-140 s under the build lock. Proving
    one row at a time paid that cost per unit; `link_screen.screen_batch` proves the whole batch
    in one build and only falls back to per-row when the batch fails to hash, which is also
    what names the culprit. Measured 2026-12-08: the lander spends 137 s proving four rows
    together versus the same 137 s per single row.
    """
    rows = [r for r in rows if r.get("unit") and r.get("src")]
    if not rows:
        return {"safe": [], "demoted": []}
    proof = prove(rows)
    safe, demoted = [], []
    for row in rows:
        unit = _key(row)
        if unit in proof["safe"]:
            con = sqlite3.connect(DB, timeout=120)
            try:
                con.execute(
                    "INSERT OR REPLACE INTO installable_handoff(unit, ts, reason, detail, src, "
                    "compiler, flags, folded) VALUES (?,?,?,?,?,?,?,?)",
                    (unit, time.time(), "bare-exact+image",
                     "batch proof: " + (proof.get("note") or "")[:200],
                     str(Path(row["src"]).resolve().relative_to(ROOT))
                     if Path(row["src"]).is_absolute() else str(row["src"]),
                     row.get("compiler") or "",
                     " ".join(row.get("flags") or []), row.get("folded")))
                con.commit()
            finally:
                con.close()
            safe.append(unit)
        else:
            demoted.append(demote(unit, proof.get("note") or "image hash moved"))
    return {"safe": safe, "demoted": demoted, "note": proof.get("note")}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--src", required=True)
    ap.add_argument("--compiler")
    ap.add_argument("--flags", default="")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv)
    flags = a.flags
    if isinstance(flags, str) and flags.strip().startswith("["):
        flags = json.loads(flags)
    elif isinstance(flags, str):
        flags = flags.split()
    if a.dry_run:
        print(json.dumps(prove([{"unit": a.unit, "src": a.src, "compiler": a.compiler,
                                 "flags": flags, "post": "true"}]), indent=1))
    else:
        print(json.dumps(handoff(a.unit, a.src, a.compiler, flags, None,
                                 "single-unit proof"), indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
