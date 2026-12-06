#!/usr/bin/env python3
"""Three advisory reads over evidence the project already measured but never exposed.

`savereg_advise`  -- prologue / callee-saved set: retail vs candidate, and the registers to
                     add or drop. 282 open units have rescore rows; the prologue wall shows
                     up in almost every lane report.
`variant_rank`    -- stored variants ranked by relocation equality, size and DIFF WORDS (not
                     by positional pct, which is what misled the m4 family).
`wall_advisor`    -- the lever for a residual: measured fixer yield, the wall's known fixers,
                     the documented order, and prior findings from the same wall class.

    python3 tools/lane_advise.py savereg m9:fn_12_156AC
    python3 tools/lane_advise.py variants m4:fn_8_42A3C
    python3 tools/lane_advise.py wall main:fn_801DAABC
    python3 tools/lane_advise.py seed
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
DB = ROOT / "scratch" / "data" / "project.db"

LEVER_SCHEMA = """CREATE TABLE IF NOT EXISTS lever (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    wall TEXT NOT NULL, signature TEXT, lever TEXT NOT NULL, tool TEXT,
    evidence_unit TEXT, closed_units INTEGER, mean_seq_gain REAL,
    source TEXT, ts REAL, UNIQUE(wall, lever, evidence_unit))"""


def connect() -> sqlite3.Connection:
    con = sqlite3.connect(DB, timeout=60)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=60000")
    return con


def _split(key: str) -> tuple[str, str]:
    module, _, name = key.partition(":")
    return (module, name) if name else ("main", module)


# ------------------------------------------------------------------ savereg

def _prologue(unit: str, src: str, compiler: str | None, flags: list[str] | None) -> dict:
    """Compare the prologue/callee-saved set of a SUPPLIED body with retail, no census."""
    import match as M  # noqa: PLC0415
    from pathlib import Path as _P  # noqa: PLC0415
    sys.path.insert(0, str(Path(__file__).resolve().parent / "mcp"))
    import handlers.lanes as L  # noqa: PLC0415
    out = L.prepare_candidate(unit, src, compiler, flags, "")
    if not out.get("built"):
        return {"census": False, "error": (out.get("error") or "")[-400:]}

    def saved(obj):
        text = (M.section_bytes(_P(obj)) or {}).get(".text", b"")
        words = [int.from_bytes(text[i:i + 4], "big") for i in range(0, len(text), 4)]
        regs = set()
        for w in words[:24]:
            op = w >> 26
            if op == 47:                       # stmw
                start = (w >> 21) & 31
                regs.update(range(start, 32))
            elif op == 36 and ((w >> 16) & 31) in (1,):
                regs.add((w >> 21) & 31)       # stw rX,off(r1)
        return [f"r{r}" for r in sorted(regs)], [f"{w:08X}" for w in words[:12]]

    cand_regs, cand_pro = saved(out["obj"])
    retail_regs, retail_pro = saved(out["retail"])
    return {"unit": unit, "census": False, "measured": True,
            "candidate_saved": cand_regs, "retail_saved": retail_regs,
            "candidate_prologue": cand_pro, "retail_prologue": retail_pro,
            "prologue_equal": cand_pro == retail_pro,
            "saved_equal": cand_regs == retail_regs,
            "advice": ("callee-saved set matches" if cand_regs == retail_regs else
                       f"candidate saves {len(cand_regs)} vs retail {len(retail_regs)}: "
                       f"extra {sorted(set(cand_regs) - set(retail_regs))}, missing "
                       f"{sorted(set(retail_regs) - set(cand_regs))}")}


def savereg(unit: str, src: str | None = None, compiler: str | None = None,
            flags: list[str] | None = None) -> dict:
    module, name = _split(unit)
    full = f"{module}:{name}"
    if src:
        # A caller with a body in hand wants advice about THAT body, not the census row.
        return _prologue(full, src, compiler, flags)
    con = connect()
    try:
        best = con.execute(
            "SELECT * FROM savereg_rescore WHERE unit=? "
            "ORDER BY exact DESC, prologue_eq DESC, pct DESC, ts DESC LIMIT 1",
            (full,)).fetchone()
        if best is None:
            best = con.execute(
                "SELECT * FROM savereg_rescore WHERE unit=? ORDER BY ts DESC LIMIT 1",
                (name,)).fetchone()
        latest = con.execute("SELECT * FROM savereg_pop WHERE unit=? ORDER BY ts DESC LIMIT 1",
                             (name,)).fetchone()
        from collections import Counter
        profiles: dict[str, list] = {}
        for row in con.execute("SELECT profile, pct, delta, prologue_eq FROM savereg_rescore "
                               "WHERE unit=? ORDER BY pct DESC LIMIT 40", (full,)):
            profiles.setdefault(row["profile"], []).append(dict(row))
    finally:
        con.close()
    if best is None and latest is None:
        return {"unit": full, "census": False,
                "error": ("no saved-register measurement for this unit (a) - it is not in the "
                          "savereg_rescore census; measure a candidate body first. The census "
                          "covers 282 open units, so absence is not evidence about the "
                          "prologue")}
    window = None
    try:
        import handlers.units as U  # noqa: PLC0415
        import match as M  # noqa: PLC0415
        frame = U._parse(M.unit_paths(module, name)["asm"].read_text(errors="ignore"))
        window = frame.get("save_windows") or None
    except Exception:  # noqa: BLE001 - the advice below does not depend on the asm
        window = None
    row = dict(best) if best else (dict(latest) if latest else {})
    retail = row.get("retail_saves")
    cand = row.get("cand_saves")
    delta = row.get("delta")
    advice = []
    if delta is None:
        advice.append("no saved-register delta recorded; compile a candidate first")
    elif delta < 0:
        advice.append(f"the candidate saves {abs(delta)} FEWER callee-saved register(s) than "
                      f"retail: keep {abs(delta)} more value(s) live across a call, or use a "
                      f"local the compiler cannot fold")
    elif delta > 0:
        advice.append(f"the candidate saves {delta} MORE register(s) than retail: shorten a "
                      f"live range or recompute instead of holding")
    else:
        advice.append("saved-register count matches retail")
    if row.get("prologue_eq") == 0:
        advice.append("the prologue differs even where the count matches: check the save "
                      "window's starting register and the frame size (`unit_frame`)")
    if window:
        advice.append("retail save window: " + "; ".join(
            f"{w['mnemonic']} r{w['first']}..r31 at {w['base_off']}" for w in window))
    best_profile = max(profiles.items(), key=lambda kv: max(p["pct"] or 0 for p in kv[1])
                       ) [0] if profiles else None
    return {"unit": full, "measurement": row,
            "retail_saves": retail, "candidate_saves": cand, "delta": delta,
            "prologue_equal": row.get("prologue_eq"),
            "profile": row.get("profile"), "best_profile": best_profile,
            "save_window": window, "advice": advice}


# ------------------------------------------------------------------ variants

def variants(unit: str, limit: int = 15) -> dict:
    module, name = _split(unit)
    full = f"{module}:{name}"
    con = connect()
    try:
        rows = [dict(r) for r in con.execute(
            "SELECT stem, compiler, flags, homes, diff_words, bytes, retail_bytes, reloc_ok, "
            "source, ts FROM variant_home WHERE unit=? OR stem=? ORDER BY ts DESC LIMIT 400",
            (full, name))]
    finally:
        con.close()
    if not rows:
        return {"unit": full, "variants": [],
                "error": "no variant_home rows; the permuter has not measured this unit"}
    def score(row):
        return (0 if row["reloc_ok"] else 1,
                abs((row["bytes"] or 0) - (row["retail_bytes"] or 0)),
                row["diff_words"] if row["diff_words"] is not None else 10 ** 6)
    rows.sort(key=score)
    seen = set()
    picked = []
    for row in rows:
        key = (row["stem"], row["compiler"], row["flags"])
        if key in seen:
            continue
        seen.add(key)
        picked.append(row)
        if len(picked) >= limit:
            break
    return {"unit": full, "count": len(picked), "of_rows": len(rows), "variants": picked,
            "ranking": "relocation equality, then |size - retail|, then diff_words - not pct",
            "note": "`homes` names the ONE operand-home the variant changed (op/cast/offset/"
                    "site); a family that differs only there is a spelling permutation"}


# ------------------------------------------------------------------ wall

def _seed(con: sqlite3.Connection) -> int:
    import reuse  # noqa: PLC0415
    con.execute(LEVER_SCHEMA)
    posts = reuse._recipes()
    yield_rows = {r["fixer"]: r for r in reuse.fixer_yield()["fixers"]}
    script_of = {fixer: script for script, fixer in reuse.FIXER_SCRIPTS.items()}
    evidence: dict[str, list[tuple[str, str]]] = {}
    for key, post in posts.items():
        fixers = reuse._fixers_in(post)
        for fixer in fixers:
            evidence.setdefault(fixer, []).append((key, post))
    walls = {f"{m}:{u}": w for m, u, w in con.execute(
        "SELECT module, unit, wall FROM wall_atlas_unit")}
    added = 0
    now = time.time()
    for fixer, rows in evidence.items():
        rows.sort(key=lambda kr: kr[0])
        for unit, _post in rows[:3]:
            wall = walls.get(unit) or "unknown"
            y = yield_rows.get(fixer) or {}
            con.execute(
                "INSERT OR IGNORE INTO lever(wall, signature, lever, tool, evidence_unit, "
                "closed_units, mean_seq_gain, source, ts) VALUES (?,?,?,?,?,?,?,?,?)",
                (wall, "", fixer, f"tools/{script_of.get(fixer, '')}", unit,
                 y.get("units_improved"), y.get("mean_seq_gain"),
                 "registered post chain", now))
            added += 1
    con.commit()
    return added


def _best_seq(con, full: str) -> dict | None:
    """The best body_measure row for the unit, with its recipe and ts.

    `reuse_index.seq_exact` and `lane_brief` could disagree (93.86 vs 95.61) because they
    came from different rows; report this one with its recipe so the disagreement is
    inspectable instead of two bare numbers.
    """
    row = con.execute("SELECT seq_exact, compiler, flags, post, ts FROM body_measure "
                      "WHERE unit=? ORDER BY size_equal DESC, seq_exact DESC, pct DESC "
                      "LIMIT 1", (full,)).fetchone()
    return dict(row) if row else None


def wall(unit: str, seq_exact: float | None = None) -> dict:
    module, name = _split(unit)
    full = f"{module}:{name}"
    import reuse  # noqa: PLC0415
    con = connect()
    try:
        # DEFECT #2240 (wall-lift-2239): `wall_advisor` is declared a READ, and it took 300 s
        # per unit under a running factory.  Two causes, both removed here:
        #   1. `con.execute(LEVER_SCHEMA)` + `_seed(con)` made an advisory call WRITE.  The
        #      CREATE TABLE and the seed both queue behind the factory's writers; the seed
        #      additionally rebuilt the whole lever table.  The table is now optional: if it
        #      is absent the advice degrades to the wall map, and `lane_advise.py seed` (an
        #      explicit operator command) is the only path that creates it.
        #   2. `reuse.fixer_yield()` pulled every body_measure row into Python (1,348,649
        #      rows, 113.5 s measured idle on 2026-11-30) to fill `yield_rows`, of which
        #      only the handful of fixers in `reuse.WALL_FIXERS[wall]` is ever read.  That is
        #      the same cost DEFECT #1900 already recorded for `priors()`.  `permute_effect`
        #      is the aggregate the `_wall_units` handler uses for exactly this question and
        #      answers in 0.01 s.
        has_lever = bool(con.execute(
            "SELECT 1 FROM sqlite_master WHERE type='table' AND name='lever'").fetchone())
        row = con.execute("SELECT wall, classes, seq_exact, size_equal, next_action, best_ts "
                          "FROM reuse_index WHERE unit=?", (full,)).fetchone()
        # The index is a snapshot. A lane that measures a NEW body and then asks for advice
        # gets the old verdict ("asm transcription, needs a real C body" for a unit that now
        # compiles) unless it is told the snapshot is older than its measurement.
        index_ts = con.execute("SELECT MAX(ts) FROM reuse_index").fetchone()[0]
        newest = con.execute("SELECT seq_exact, ts FROM body_measure WHERE unit=? "
                             "ORDER BY ts DESC LIMIT 1", (full,)).fetchone()
        stale = bool(row and newest and index_ts and newest["ts"] > index_ts + 60)
        stale_reason = ""
        if stale:
            stale_reason = (f"the index was built at {index_ts:.0f}; a measurement at "
                            f"{newest['ts']:.0f} (seq {newest['seq_exact']}) is newer - run "
                            f"reuse_build before trusting next_action/status")
        wall_name = row["wall"] if row else None
        levers = [dict(r) for r in con.execute(
            "SELECT lever, tool, evidence_unit, closed_units, mean_seq_gain, source FROM lever "
            "WHERE wall=? ORDER BY closed_units DESC, mean_seq_gain DESC LIMIT 8",
            (wall_name,))] if (wall_name and has_lever) else []
        for lev in levers:
            # A lever whose measured mean gain is negative is a REGRESSION on the units it
            # was measured on; presenting it as the next action sends a lane backwards.
            lev["regression"] = bool(lev.get("mean_seq_gain") is not None
                                     and lev["mean_seq_gain"] < 0)
        levers.sort(key=lambda l: (l.get("regression"), -(l.get("closed_units") or 0),
                                   -(l.get("mean_seq_gain") or 0)))
        known = reuse.WALL_FIXERS.get(wall_name or "", [])
        try:
            yield_rows = {r["strategy"]: dict(r) for r in con.execute(
                "SELECT strategy, SUM(fixed) AS fixed, SUM(broke) AS broke, "
                "SUM(tries) AS tries FROM permute_effect GROUP BY strategy")}
        except sqlite3.Error:
            yield_rows = {}
        for fixer in known:
            if not any(l["lever"] == fixer for l in levers):
                y = yield_rows.get(fixer) or {}
                levers.append({"lever": fixer, "tool": None, "evidence_unit": None,
                               "closed_units": (y.get("fixed") if y else None),
                               "mean_seq_gain": None, "fixed": y.get("fixed"),
                               "broke": y.get("broke"), "tries": y.get("tries"),
                               "regression": False, "source": "permute_effect"})
        levers.sort(key=lambda l: (bool(l.get("regression")),
                                   -(l.get("closed_units") or 0),
                                   -(l.get("mean_seq_gain") or 0)))
        findings = [dict(r) for r in con.execute(
            "SELECT klass, claim, evidence, confidence, wave FROM finding_unit "
            "WHERE (module=? AND unit=?) OR (module=? AND unit='' AND klass=?) "
            "ORDER BY (unit=?) DESC, ts DESC LIMIT 4",
            (module, name, module, ((row and row["classes"]) and "wall") or "wall",
             full))]
        seq_measured = _best_seq(con, full)
        # DEFECT #2240: this read used to sit AFTER `con.close()` for the 4-of-5 units whose
        # wall is `no-compiling-body` - a ProgrammingError, not advice.  Read it while the
        # connection is open, under the same guard as the caller below.
        stored_body = None
        if wall_name == "no-compiling-body" and not (seq_measured
                                                     and (seq_measured.get("seq_exact") or 0) > 0):
            try:
                stored_body = con.execute("SELECT MAX(pct) FROM w_cand_src WHERE unit=?",
                                          (full,)).fetchone()[0]
            except sqlite3.Error:      # an absent cache table is not an error in advice
                stored_body = None
    finally:
        con.close()
    advice = []
    if index_ts:
        advice.append(f"verdict source: reuse_index snapshot built at {index_ts:.0f}; "
                      f"run reuse_build after measuring a new body")
    if (wall_name == "no-compiling-body" and
            ((seq_measured and (seq_measured.get("seq_exact") or 0) > 0)
             or (stored_body or 0) > 0)):
        # The atlas label says nothing compiles; a stored body measured above zero says
        # otherwise. Do not present a contradicting wall.
        measured = (f"{seq_measured['seq_exact']:.2f}% seq" if seq_measured
                    and seq_measured.get("seq_exact") is not None
                    else f"a stored body at {stored_body:.2f}% positional")
        advice.append(f"atlas wall 'no-compiling-body' is stale: {measured}, so the unit "
                      f"DOES compile")
        atlas_wall, wall_name = wall_name, None
    else:
        atlas_wall = wall_name
    if wall_name:
        advice.append(f"wall: {wall_name}")
    if row and row["next_action"]:
        advice.append(f"next action: {row['next_action']}")
    if levers:
        top = [l for l in levers if l.get("closed_units") and not l.get("regression")]
        if top:
            best = top[0]
            if best.get("source") == "permute_effect":
                # `permute_effect` counts fixed BODIES, not units; say so rather than
                # dressing a strategy aggregate up as a measured per-unit gain.
                advice.append(f"measured strategy: {best['lever']} fixed {best.get('fixed')} "
                              f"bod(ies) and broke {best.get('broke')} of "
                              f"{best.get('tries')} tries (permute_effect)")
            else:
                gain = best.get("mean_seq_gain")
                advice.append(f"measured lever: {best['lever']} improved "
                              f"{best['closed_units']} unit(s)"
                              + (f" (mean seq gain {gain})" if gain is not None else "")
                              + f"; evidence {best['evidence_unit']}")
    if wall_name == "instruction-placement":
        advice.append("order matters for a pool pair: objcopy rename the private symbol -> "
                      "reg_split -> pool_sym (pool_sym refuses while .text differs)")
    return {"unit": full, "wall": wall_name,
            "classes": (row["classes"] if row else None),
            "seq_exact": (seq_exact if seq_exact is not None
                          else (row["seq_exact"] if row else None)),
            "seq_exact_source": ("caller" if seq_exact is not None else "reuse_index"),
            "stale": stale, "stale_reason": stale_reason,
            "index_built_at": index_ts,
            "seq_exact_measured": seq_measured,
            "levers": levers, "findings": findings, "advice": advice}


# ------------------------------------------------------------------ CLI

def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("savereg"); s.add_argument("unit")
    v = sub.add_parser("variants"); v.add_argument("unit"); v.add_argument("--limit", type=int, default=15)
    w = sub.add_parser("wall"); w.add_argument("unit")
    w.add_argument("--seq-exact", type=float, default=None)
    sub.add_parser("seed")
    a = ap.parse_args(argv)
    if a.cmd == "savereg":
        out = savereg(a.unit)
    elif a.cmd == "variants":
        out = variants(a.unit, a.limit)
    elif a.cmd == "wall":
        out = wall(a.unit, a.seq_exact)
    else:
        con = connect()
        try:
            out = {"levers_added": _seed(con)}
        finally:
            con.close()
    print(json.dumps(out, indent=1, default=str))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
