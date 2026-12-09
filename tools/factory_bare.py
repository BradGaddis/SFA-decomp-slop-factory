#!/usr/bin/env python3
"""Harvest SOURCE-EXACT bodies the factory already owns, and queue them honestly.

WHY THIS EXISTS
---------------
The factory's install predicate is measured through the cell's recipe, and most cells carry a
fixer chain.  A chain-backed row passes `unit_sections.verdict`, the factory calls it
`installable`, and it lands in `installable_handoff` - where the orchestrator's lander refuses
it, because a close is a body that reproduces retail with a NO-OP post.  The unit then returns
to the frontier and the next pass pays for the same body again.

Measured on the live DB (2026-12-08): 881 installable rows over open units - 741 carried an
explicit chain, 140 carried an empty post (which every tool resolves to the registered chain),
and NOT ONE carried `post='true'`.  So the hand-off queue could not hand off a close.

WHAT THIS DOES
--------------
Takes every open unit that owns an installable candidate row, re-measures that body with
`post='true'` under its own compiler/flags, and writes `installable_handoff` ONLY for the ones
that are still installable with no chain.  Everything else is left where it is; the body is
still evidence, it is just an adoption.

It NEVER installs, never edits src/, never runs the build: `prepare_candidate` compiles in
scratch and `unit_sections.verdict` reads the object.  The orchestrator lands.

    python3 tools/factory_bare.py --harvest --limit 200
    python3 tools/factory_bare.py --harvest --dry-run
    python3 tools/factory_bare.py --unit main:fn_801D66D8 \
        --src scratch/cand/<wave>/main/<sha>.c --compiler GC/2.6 --flags "-O4,p"
"""
from __future__ import annotations

import argparse
import contextlib
import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"

GATE_FILES = (ROOT / "build" / "scratch" / "queue" / "CAMPAIGN",
              ROOT / "build" / "scratch" / "queue" / "drain.lock")


@contextlib.contextmanager
def quiet_measurement():
    """Suppress the candidate store and the memo for the duration of one search.

    Doing this at import time would leak into the PROCESS: factory_loop imports this module
    to run the dry-pass stage, so a module-level env var would switch the supervisor's own
    memo off for its whole campaign. Set it around the measurements and restore it.
    """
    keys = ("SFA_NO_CAND", "SFA_NO_MEMO", "SFA_NO_RECORD")
    saved = {k: _os.environ.get(k) for k in keys}
    for k in keys:
        _os.environ[k] = "1"
    try:
        yield
    finally:
        for k, v in saved.items():
            if v is None:
                _os.environ.pop(k, None)
            else:
                _os.environ[k] = v


def wait_for_gate(seconds: float = 90.0) -> bool:
    """Hold a compile until the orchestrator's landing window is over.

    The factory shares one tree with the lanes and the lander: `prepare_candidate` runs mwcc,
    and a compile that overlaps a drain makes the drain report "the build or a gate failed"
    and skip its rows. A stage that ignores the gate is not a stage, it is a race.
    """
    import time as _t
    end = _t.monotonic() + seconds
    while _t.monotonic() < end:
        if not any(p.exists() for p in GATE_FILES):
            return True
        _t.sleep(5)
    return not any(p.exists() for p in GATE_FILES)


# A harvest/shape run measures throwaway variants; the candidate store would persist one
# row per compile and fight the orchestrator for the database (measured: 900 s timeout
# with 'not persisted (database is locked)'). The tools record only what they mean to.
import os as _os  # noqa: E402

import cand_search as CS  # noqa: E402
import unit_sections as US  # noqa: E402
from handlers.lanes import prepare_candidate  # noqa: E402


def _abs(path: str | None) -> str:
    p = Path(path or "")
    if not str(p):
        return ""
    return str(p if p.is_absolute() else ROOT / p)


def _flags(row) -> list[str]:
    raw = row["flags"] if not isinstance(row, dict) else row.get("flags")
    if isinstance(raw, str):
        try:
            return US.parse_flags(raw)
        except Exception:  # noqa: BLE001
            return raw.split()
    return list(raw or [])


def _verify(unit: str, src: str, compiler: str | None, flags, post: str = "true") -> dict:
    if not wait_for_gate():
        return {"ok": False, "why": "gate held"}
    out = prepare_candidate(unit, src, compiler, flags, post)
    if not out.get("built"):
        return {"ok": False, "why": "does not compile"}
    ok, reasons = US.verdict(unit, src, out, post)
    return {"ok": bool(ok), "why": "" if ok else "; ".join(reasons[:3]),
            "obj": out.get("obj"), "size_equal": out.get("size_equal"),
            "folded": out.get("folded_exact"), "seq": out.get("seq_exact")}


def _handoff(con: sqlite3.Connection, unit: str, src: str, compiler, flags, folded,
             detail: str) -> None:
    con.execute(
        "INSERT OR REPLACE INTO installable_handoff(unit, ts, reason, detail, src, compiler, "
        "flags, folded) VALUES (?,?,?,?,?,?,?,?)",
        (unit, time.time(), "bare-exact", detail[:400], _rel(src), compiler or "",
         " ".join(flags or []), folded))
    con.commit()


def _rel(path: str) -> str:
    p = Path(path)
    try:
        return str(p.relative_to(ROOT))
    except ValueError:
        return str(p)


def harvest(limit: int, dry_run: bool, proof: bool = True) -> dict:
    with quiet_measurement():
        return _harvest(limit, dry_run, proof)


def _harvest(limit: int, dry_run: bool, proof: bool = True) -> dict:
    con = sqlite3.connect(DB, timeout=120)
    # Newest installable row per OPEN unit.  A unit the tree already holds is not work.
    rows = con.execute(
        """SELECT c.unit, c.path, c.compiler, c.flags, c.post, c.folded_exact, c.seq_exact
           FROM candidate c
           JOIN unit u ON u.module || ':' || u.name = c.unit
           WHERE c.installable = 1 AND u.status = 'asm'
             AND c.ts = (SELECT MAX(c2.ts) FROM candidate c2
                         WHERE c2.unit = c.unit AND c2.installable = 1)
           ORDER BY c.seq_exact DESC LIMIT ?""", (limit,)).fetchall()
    exact, adoption, broken = [], [], []
    for unit, path, compiler, flags_raw, post, folded, seq in rows:
        src = _abs(path)
        if not Path(src).is_file():
            broken.append((unit, "body file is gone"))
            continue
        if CS.post_is_noop(post):
            exact.append({"unit": unit, "src": src, "compiler": compiler,
                          "flags": _flags({"flags": flags_raw}), "folded": folded,
                          "detail": "row already measured with post='true'"})
            continue
        got = _verify(unit, src, compiler, _flags({"flags": flags_raw}))
        if got["ok"]:
            exact.append({"unit": unit, "src": src, "compiler": compiler,
                          "flags": _flags({"flags": flags_raw}),
                          "folded": got.get("folded"),
                          "detail": (f"re-measured post='true': size_equal=1, "
                                     f"seq={got.get('seq')}")})
        else:
            adoption.append({"unit": unit, "why": got["why"], "post": (post or "")[:60]})
    demoted = []
    if not dry_run and exact:
        import factory_proof as FP  # noqa: PLC0415
        for row in exact:
            if proof:
                got = FP.handoff(row["unit"], row["src"], row["compiler"], row["flags"],
                                 row.get("folded"), row["detail"])
                if not got.get("ok"):
                    demoted.append(row["unit"])
                    continue
            else:
                _handoff(con, row["unit"], row["src"], row["compiler"], row["flags"],
                         row.get("folded"), row["detail"])
    con.close()
    return {"checked": len(rows), "exact": exact, "adoption": adoption,
            "broken": broken, "demoted": demoted,
            "wrote": 0 if dry_run else len(exact) - len(demoted)}


def reclassify(dry_run: bool = False) -> dict:
    """Move every unprovable hand-off row out of the landing queue.

    `installable_handoff` was fed by the old predicate, so it contains rows whose body was
    measured through a fixer chain (reason 'installable') or is an asm transcription
    ('unproven-asm'). The lander refuses all of them. They belong in source_wall_handoff as
    evidence, not in a queue the orchestrator reads as work it can install. Rows with
    reason containing 'image' have passed the proof stage and are left alone.
    """
    # Fail fast: this runs next to a live factory pass, and a 120 s busy-wait only makes the
    # operator think the tool hung. The caller retries.
    try:
        con = sqlite3.connect(DB, timeout=10)
        rows = con.execute("SELECT unit, reason, src, compiler, flags FROM installable_handoff"
                           ).fetchall()
    except sqlite3.OperationalError as exc:
        return {"error": f"database busy: {exc}", "checked": 0, "moved": [], "kept": 0}
    moved = []
    dropped = []
    for unit, reason, src, compiler, flags in rows:
        st = con.execute("SELECT status FROM unit WHERE module||':'||name=?", (unit,)).fetchone()
        if st and st[0] == "matched":
            # Already in the tree: a queue row for it is stale, not evidence.
            dropped.append(unit)
            if not dry_run:
                con.execute("DELETE FROM installable_handoff WHERE unit=?", (unit,))
            continue
        if (reason or "").startswith("bare-exact"):
            continue
        moved.append(unit)
        if dry_run:
            continue
        con.execute("DELETE FROM installable_handoff WHERE unit=?", (unit,))
        con.execute(
            "INSERT OR REPLACE INTO source_wall_handoff(unit, wall_class, wave, ts, seq_exact, "
            "residual_blocks, built_sha1, compiler, flags, lever) VALUES (?,?,?,?,?,?,?,?,?,?)",
            (unit, "adoption-only" if reason == "installable" else (reason or "unproven"),
             "factory", time.time(), None, None, "", compiler or "", flags or "",
             "not image-proven; keep working"))
    if not dry_run:
        con.commit()
    con.close()
    return {"checked": len(rows), "moved": moved, "dropped_matched": dropped,
            "kept": len(rows) - len(moved) - len(dropped)}


def one(unit: str, src: str, compiler: str | None, flags, dry_run: bool) -> dict:
    got = _verify(unit, src, compiler, _flags({"flags": flags}))
    if not got["ok"]:
        return {"unit": unit, "ok": False, "why": got["why"]}
    if not dry_run:
        con = sqlite3.connect(DB, timeout=120)
        _handoff(con, unit, _abs(src), compiler, _flags({"flags": flags}),
                 got.get("folded"), "single-unit verification, post='true'")
        con.close()
    return {"unit": unit, "ok": True, "folded": got.get("folded"), "seq": got.get("seq")}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--harvest", action="store_true")
    ap.add_argument("--reclassify", action="store_true",
                    help="move unprovable hand-off rows to the wall table")
    ap.add_argument("--unit")
    ap.add_argument("--src")
    ap.add_argument("--compiler")
    ap.add_argument("--flags", default="")
    ap.add_argument("--limit", type=int, default=200)
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--proof", dest="proof", action="store_true", default=True,
                    help="prove the image before queueing a body (default)")
    ap.add_argument("--no-proof", dest="proof", action="store_false")
    a = ap.parse_args(argv)
    if a.reclassify:
        print(json.dumps(reclassify(a.dry_run), indent=1))
        return 0
    if a.harvest:
        out = harvest(a.limit, a.dry_run, proof=a.proof)
        print(json.dumps({"checked": out["checked"], "wrote": out["wrote"],
                          "exact": [r["unit"] for r in out["exact"]],
                          "adoption": len(out["adoption"]),
                          "demoted": out["demoted"],
                          "broken": out["broken"]}, indent=1, default=str))
        return 0
    if a.unit and a.src:
        print(json.dumps(one(a.unit, a.src, a.compiler, a.flags, a.dry_run), indent=1))
        return 0
    ap.print_help()
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
