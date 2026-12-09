#!/usr/bin/env python3
"""Candidate factory: sweep open units and hand back repair-ready bodies.

WHAT IT DOES
------------
For every open unit it runs `cand_search.run_unit` (acquire -> compile repair ->
m2c reconstruction matrix -> C++ generation for vtable/extab/mangled units -> recipe
grid -> repeated source-shape rounds -> gated fixers -> residual classification), then
persists one best row:

  * `candidate`           the body, recipe, progress tuple and next lever;
  * `candidate_try`       one row per search stage (not per compile);
  * `candidate_frontier`  the units that still need a repair, with the reason;
  * `candidate_wave`      the run's cost and yield.

After the workers finish, one TU pass folds member-exactness into every needs-tu row:
a per-function body can never be installed alone, so the useful number is how many of
the translation unit's members are exact.

It NEVER writes `src/`, never changes `unit.status`, never touches the install queue
and NEVER runs a tree build.  There is no landing path: verified rows are handed to the
orchestrator, which calls `land_manifest` itself.  A wave ends with its report.

USAGE
    python3 tools/candidate_factory.py --plan --class ordinary-c --limit 200
    python3 tools/candidate_factory.py --wave w1 --class ordinary-c --status asm \
        --order sample --limit 200 --workers 8 --rounds 2
    python3 tools/candidate_factory.py --wave w2 --status needs-tu --order value
    python3 tools/candidate_factory.py --report w1
    python3 tools/candidate_factory.py --self-test
    python3 tools/candidate_factory.py --wave w1 --land      # opt-in, gated

Read the results with tools/mcp `candidate_frontier` (the work list, ranked by the
tuple) and `candidate_brief` (one unit: body, recipe, trail, next lever, TU).

DESIGN NOTES
    * Resumable: a (wave, unit) already present is skipped unless --force.
    * Ranked by the project's progress tuple
      (size_equal, multiset_equal, seq_exact, folded_exact), never by positional pct.
      An asm transcription ranks below any real body regardless of its tuple: the
      install predicate refuses it whatever the sections say.
    * Live lane claims are skipped: the factory must not race a working lane.
    * Measured on the same 80-unit ordinary-c sample: compile repair and the re-lift
      variants took unbuildable units from 15 to 8, and 6 units got a first
      compiling body from lift_scaffold.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import sqlite3
import sys
import time
from concurrent.futures import CancelledError, FIRST_COMPLETED, ProcessPoolExecutor, wait
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
for _p in (ROOT / "tools", ROOT / "tools" / "mcp"):
    if str(_p) not in sys.path:
        sys.path.insert(0, str(_p))

os.environ.setdefault("SFA_NO_RECORD", "1")
os.environ.setdefault("MWCC_TMP", str(ROOT / "build" / "scratch" / "cand" / "tmp"))

import db  # noqa: E402
import cand_search  # noqa: E402

CAND = ROOT / "scratch" / "cand"

# The last wave summary, so an MCP handler can run this module in-process (inside a
# job) and return the structured result instead of parsing its own stdout.
LAST_SUMMARY: dict = {}
CLASS_QUERY = {
    "ordinary-c": "ordinary-c",
    "asm-only": "asm-only",
    "psq": "psq-fpr-save",
    "needs-tu": "needs-tu",
    "unknown": "unknown",
}


def _score_or_default(value, default: float = -1.0) -> float:
    """Convert a ledger score to float, preserving a legitimate 0.0 (#2163).

    DEFECT #2163 (auto198_113644, 2026-11-29): `float(value or -1.0)` collapsed a
    real seq_exact of exactly 0.0 into -1.0.  In `_stored_size_equal_cells` that
    admitted the incumbent sha1 under a different recipe as a higher stored cell.
    The 19 units ranked by `_stored_cell_seed_order` were all built=0/seq=0
    phantoms, 38 seeder_failure_memo rows were accumulated, and the seeder
    published nothing.  Only None or an unparseable value is a missing score.
    """
    if value is None:
        return float(default)
    try:
        return float(value)
    except (TypeError, ValueError):
        return float(default)


def _blacklist() -> set[str]:
    """Units no producer may pursue: deny list + blacklist + build-breaking registry.

    This used to read only `blacklist.json` and return bare names while the selection
    compared `module:name`, so a bare blacklist entry did not match (the `name in blocked`
    test below is what made it work at all).  `blocked_units` returns both spellings and
    adds the two other surfaces, so the factory, `lane_pick` and the monkey cannot disagree
    about whether a unit is work.
    """
    try:
        from blocked_units import blocked_units  # noqa: PLC0415
        return blocked_units()
    except Exception:  # noqa: BLE001 - no registry is not an error
        return set()


def _claimed(con: sqlite3.Connection, idle_too: bool = False) -> set[str]:
    """Units a lane is ACTIVELY holding, so a sweep does not duplicate its work.

    Delegates to `cand_search.claimed_units` so selection and the in-search guard cannot
    drift apart.  This used to be "every lease that has not expired", which is not the
    same thing: measured on 2026-11-13, three lanes reserved 1,464 of the 1,474 open
    units in one bulk call with a 24-hour TTL and then never beat, so a default sweep
    selected nothing at all.  A reservation is intent; a heartbeat is work.
    """
    return cand_search.claimed_units(con, idle_too=idle_too)


def priors(units: list[str]) -> dict:
    """Precompute the evidence every worker needs, ONCE, in the parent.

    `reuse.fixer_yield()` scans the whole body_measure ledger; doing that inside a
    worker would repeat the same scan per unit.  The result is a plain dict so a
    process pool can pass it without a shared connection.
    """
    out: dict = {"by_unit": {}, "yield": {}}
    try:
        import reuse  # noqa: PLC0415
        # DEFECT #1900: scope the yield scan to this wave's units.  The unscoped form
        # fetched 1.35M body_measure rows into Python before any worker started and
        # blocked in uninterruptible I/O behind a concurrent lane's writes.  `unit` is
        # the leading PK column, so the scoped fetch is ~1.3k rows for the 50-unit
        # auto164 sweep and the prior remains advisory-quality for exactly those units.
        yield_rows = {r["fixer"]: r for r in
                      (reuse.fixer_yield(units=units).get("fixers") or [])}
    except Exception:  # noqa: BLE001 - priors are advisory
        yield_rows = {}
    out["yield"] = yield_rows
    try:
        con = db.connect()
        try:
            walls = {r[0]: r[1] for r in con.execute(
                "SELECT unit, wall FROM reuse_index WHERE wall IS NOT NULL")}
        finally:
            con.close()
    except Exception:  # noqa: BLE001
        walls = {}
    try:
        import reuse  # noqa: PLC0415
        wall_map = reuse.WALL_FIXERS
    except Exception:  # noqa: BLE001
        wall_map = {}
    for unit in units:
        wall = walls.get(unit)
        if not wall:
            continue
        fixers = []
        for fixer in wall_map.get(wall) or []:
            row = yield_rows.get(fixer) or {}
            gain = row.get("mean_seq_gain")
            if gain is not None and gain < 0:
                continue  # a fixer that regressed is not an advice
            fixers.append({"fixer": fixer,
                           "units_improved": row.get("units_improved") or 0,
                           "mean_seq_gain": gain})
        fixers.sort(key=lambda f: (-(f["units_improved"] or 0), -(f["mean_seq_gain"] or 0)))
        out["by_unit"][unit] = {"wall": wall,
                                "fixers": [f["fixer"] for f in fixers],
                                "measured": fixers[:4]}
    # Class-level prior: what actually closed units with the same residual class.  One
    # fix_index per distinct class, not per unit.  A class with no wall row still benefits.
    # The FIRST entries come from `closing_playbook`: fixers measured to have closed
    # units of this class in a `post` chain (tries/exact/precision from body_measure),
    # which is evidence about the chain itself rather than a hand-written wall map.
    try:
        con = db.connect()
        try:
            rows = con.execute(
                "SELECT unit, residual_class FROM candidate WHERE residual_class<>'' "
                "ORDER BY ts DESC").fetchall()
        finally:
            con.close()
        wanted = set(units)
        class_of: dict[str, str] = {}
        for u, k in rows:
            if u in wanted and u not in class_of:
                class_of[u] = k
        if class_of:
            import sys as _sys  # noqa: PLC0415
            _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
            from handlers.prior import fix_index  # noqa: PLC0415
            import closing_playbook as _PLAY  # noqa: PLC0415
            by_class: dict[str, list[str]] = {}
            # One read-only connection for every class: `playbook()` is a single indexed
            # query per class, and opening a fresh connection per class is the kind of
            # setup cost a wave pays hundreds of times.
            try:
                pcon = _PLAY._connect(readonly=True)
            except Exception:  # noqa: BLE001
                pcon = None
            cache: dict[tuple, list[str]] = {}
            try:
                for u, k in class_of.items():
                    sig = _PLAY.signature_for(pcon, u) if pcon is not None else ""
                    key = (k, sig)
                    if key not in cache:
                        measured: list[str] = []
                        if pcon is not None:
                            try:
                                measured = [r["fixer"] for r in
                                            _PLAY.playbook(pcon, k, signature=sig, limit=6)]
                            except Exception:  # noqa: BLE001 - no playbook is no prior
                                measured = []
                        try:
                            generic = [f["fixer"] for f in
                                       (fix_index(k, limit=8).get("fixers") or [])]
                        except Exception:  # noqa: BLE001
                            generic = []
                        cache[key] = measured + [f for f in generic if f not in measured]
                    cell = out["by_unit"].setdefault(u, {"wall": None, "fixers": [],
                                                         "measured": []})
                    fx = cell.setdefault("fixers", [])
                    for f in cache[key]:
                        if f not in fx:
                            fx.append(f)
            finally:
                if pcon is not None:
                    pcon.close()
    except Exception:  # noqa: BLE001 - priors are advisory
        pass
    return out


CLASS_STATUS = {"needs-tu": ["needs-tu"], "ordinary-c": ["asm"], "asm-only": ["asm"]}


# A unit searched within this window is not searched again by a new wave unless --force.
SEARCH_FRESH_HOURS = 6.0
# A unit whose latest completed wave yielded no net improvement is cooled down longer.
NO_GAIN_FRESH_HOURS = 18.0


def _fixer_mtimes() -> dict[str, float]:
    """Fixer name -> the mtime of the script that implements it.

    A fixer is knowledge: when one lands, every wall of its class becomes searchable again
    without re-deriving the body. The factory had no way to notice that, so a unit whose
    wall class gained a fixer stayed excluded by the freshness window for six hours (lane24's
    base_split could not reach the 146 units whose recorded lever named base_mat).
    """
    try:
        import sys  # noqa: PLC0415
        sys.path.insert(0, str(ROOT / "tools" / "mcp"))
        from handlers.protofast import FIXERS  # noqa: PLC0415
    except Exception:  # noqa: BLE001
        return {}
    out: dict[str, float] = {}
    for name, spec in FIXERS.items():
        script = spec[0] if isinstance(spec, (tuple, list)) else str(spec)
        path = ROOT / "tools" / script
        try:
            out[name] = path.stat().st_mtime
        except OSError:
            continue
    return out


def _newest_fixer_mtime() -> float:
    """The TOOL CLOCK: mtime of the newest fixer script this tree implements.

    MEASURED 2026-12-01 (operator probe op10_1).  `chronic_repeat_units` has always
    reopened a repeated tuple when a fixer newer than the streak lands, but the two
    stagnation gates that actually sealed the pool did not read the clock at all:
    `stagnant_tuple_units` gated 723 open units and `stagnant_close_units` 2 more, so
    `gated_source_walls()` left 2 of 744 open units selectable and every pass
    dry-stopped.  Of those 723 streaks, 361 ended before the newest fixer
    (insdel_word / extab_rename_adopt, 2026-11-28 20:32 UTC) and had therefore never
    been measured under it; twelve factory commits had landed since.  A repeated tuple
    is a statement about the EXPERIMENT under the current tool set, not about the unit.
    Single-sourced so the three predicates cannot drift apart.
    """
    return max(_fixer_mtimes().values(), default=0.0)


def reopened_by_new_information(con: sqlite3.Connection, done: set[str]) -> set[str]:
    """Units the freshness window should NOT exclude, because the knowledge changed.

    The directive is that the factory keeps sweeping the unmatched code as new information
    arrives. `done` is "searched in the last six hours", which was also "nothing can have
    changed" - that assumption is wrong every time a lane closes a unit. A unit is searched
    again when, since its last attempt:
      * wall_atlas_unit recorded a better body for it,
      * a finding was written about it,
      * a fixer named in its recorded lever was modified,
      * a fixer of its wall CLASS was modified (a new fixer applies to the whole class).
    The last case is what lets a single new materialiser reopen an entire family.
    """
    if not done:
        return set()
    try:
        last: dict[str, float] = {r[0]: r[1] for r in con.execute(
            "SELECT unit, MAX(ts) FROM candidate WHERE ts IS NOT NULL GROUP BY unit")}
        atlas: dict[str, float] = {r[0]: r[1] for r in con.execute(
            "SELECT module || ':' || unit, MAX(ts) FROM wall_atlas_unit "
            "WHERE ts IS NOT NULL GROUP BY 1")}
        found: dict[str, float] = {r[0]: r[1] for r in con.execute(
            "SELECT module || ':' || unit, MAX(ts) FROM finding_unit "
            "WHERE ts IS NOT NULL GROUP BY 1")}
        levers: dict[str, str] = {r[0]: r[1] or "" for r in con.execute(
            "SELECT unit, next_lever FROM candidate c JOIN ("
            "  SELECT unit u, MAX(ts) t FROM candidate GROUP BY unit"
            ") m ON m.u=c.unit AND m.t=c.ts")}
        walls: dict[str, str] = {r[0]: r[1] or "" for r in con.execute(
            "SELECT module || ':' || unit, wall FROM wall_atlas_unit "
            "WHERE wall IS NOT NULL AND wall <> ''")}
    except sqlite3.Error:
        return set()
    mtimes = _fixer_mtimes()
    newest_fixer_by_class: dict[str, float] = {}
    try:
        import sys  # noqa: PLC0415
        sys.path.insert(0, str(ROOT / "tools"))
        import reuse  # noqa: PLC0415
        for wall, fixers in reuse.WALL_FIXERS.items():
            newest_fixer_by_class[wall] = max(
                (mtimes.get(f, 0.0) for f in fixers), default=0.0)
    except Exception:  # noqa: BLE001
        pass
    out = set()
    for unit in done:
        stamp = last.get(unit)
        if not stamp:
            continue
        if (atlas.get(unit) or 0.0) > stamp or (found.get(unit) or 0.0) > stamp:
            out.add(unit)
            continue
        if any(mtimes.get(tok, 0.0) > stamp for tok in levers.get(unit, "").split()
               if tok in mtimes):
            out.add(unit)
            continue
        cls = walls.get(unit, "")
        if cls and newest_fixer_by_class.get(cls, 0.0) > stamp:
            out.add(unit)
    return out


CLOSE_MIN_SEQ = float(os.environ.get("SFA_CLOSE_MIN_SEQ") or 95.0)


def close_frontier_units(con: sqlite3.Connection, done: set[str],
                         last: dict[str, float]) -> set[str]:
    """Cooldown-excluded units that own an UNVERIFIED installable body.

    `reopened_by_new_information` watches atlas/findings/fixer mtimes but not `body_measure`,
    so a cell scored at retail's sequence does not reopen a unit that the 6 h / no-gain
    windows excluded.  `close` reverify is exactly the lever that turns such a cell into an
    installable candidate - it only needs the body text, which `w_cand_src` holds.  Measured
    2026-11-20: m5:fn_9_19B0 gained a 100 % size-equal cell at 09:10, was skipped by
    auto116-120, and a direct probe closed it in 8.3 s (candidate 84.84 -> 100.0).  The same
    measurement extended to the 95-99 band bought 4 objective gains over 11 open units, so
    the threshold is SFA_CLOSE_MIN_SEQ (default 95).  Unlike the broad reopen this one runs
    under --no-reopen: it is a ledger cell, not a tool mtime.

    Only non-matched units qualify - a matched unit is already in the build, and re-proving
    its cell buys nothing.  A failed reverify writes a fresh candidate row, so the unit leaves
    `done` on its own; a successful one is filtered by `handed_off`.
    """
    if not done:
        return set()
    stamps = [last[u] for u in done if u in last]
    if not stamps:
        return set()
    cutoff = min(stamps)
    try:
        rows = con.execute(
            "SELECT bm.unit, MAX(bm.ts) FROM body_measure bm "
            "JOIN w_cand_src w ON w.unit=bm.unit AND w.sha1=bm.sha1 "
            "JOIN unit u ON u.module||':'||u.name=bm.unit "
            "WHERE bm.size_equal=1 AND COALESCE(bm.seq_exact,0)>=? "
            "  AND bm.ts>? AND u.status<>'matched' "
            "GROUP BY bm.unit", (CLOSE_MIN_SEQ, cutoff,)).fetchall()
    except sqlite3.Error:
        return set()
    aged = {r[0] for r in rows
            if r[0] in done and (last.get(r[0]) or 0.0) < float(r[1] or 0.0)}
    if not aged:
        return set()
    # DEFECT #2161 (auto196_094926): age is not liveness.  The age gate force-selects
    # cooldown-excluded units, and five units whose only >=95% size-equal cells were
    # memoized close failures / objective-dominated wrong-bag bodies were reopened this
    # way.  They burned 590.5 s in `post` and 103.5 s in `lift` for ZERO improvements,
    # then produced terminal source walls.  `_live_close_cell_stats` applies the close
    # stage's exact cell identity, objective and memo predicate; a cell it cannot see is
    # not an owed install verdict, however recent its body_measure row is.
    probe = []
    for unit in sorted(aged):
        if ":" in unit:
            module, name = unit.split(":", 1)
            probe.append({"module": module, "name": name})
    try:
        live = set(_live_close_cell_stats(con, probe))
    except Exception:  # noqa: BLE001 - a reopen hint must never stop a sweep
        return aged
    return aged & live


def unmemoized_close_frontier_units(con: sqlite3.Connection,
                                    done: set[str]) -> set[str]:
    """Cooldown-excluded units owning an UNMEMOIZED >=CLOSE_MIN_SEQ cell, at ANY cell age.

    MEASURED 2026-11-21 (auto140).  `close_frontier_units` above only reopens a cell NEWER
    than the unit's last candidate row, but the live front held 191 open units with 711 live
    (stored-source, non-memoized) close cells: 1 at 100 %, 7 at 95+, 119 at 80+, 64 at 70+.
    A direct probe of main:__init_data found four 100.0 cells with bm.ts 1795272117.0710952
    against a last candidate row at 1795272117.4361298 - older_than_last=True,
    memo_failed=False; main:auto_fn_80072D9C_text and m8:fn_11_35E6C showed the same shape.
    `close` ran in only 1 of 7 auto140 waves (98 trials / 4 improvements / 256 CPU-s) and
    produced all 3 net gains, while the other waves spent ~100 CPU-s each on zero-yield lift.

    Liveness is delegated to `_live_close_cell_stats`, which applies the close stage's exact
    cell identity and memo test (cand_search.py:3930-3935).  A cell that already failed
    reverify is therefore NOT reopened: retries stay self-limiting, and this stays as narrow
    as the age-based gate it complements.  It runs under --no-reopen for the same reason.
    """
    if not done:
        return set()
    rows = []
    for full in sorted(done):
        if ":" in full:
            module, name = full.split(":", 1)
            rows.append({"module": module, "name": name})
    if not rows:
        return set()
    try:
        return set(_live_close_cell_stats(con, rows))
    except Exception:  # noqa: BLE001 - a reopen hint must never stop a sweep
        return set()


# auto122_125836 (2026-11-20) was 0-net: the fresh set was exhausted, all 13 reopened
# close-frontier units were claim-blocked, and the cycle fallback padded the sweep to
# --limit 50 with the least-recently-attempted units.  50/50 reproduced the identical
# objective tuple for 341.9 CPU-s and 0 installs.  Only 13 unclaimed open units had a
# finding newer than their last candidate row, and 0 a newer >=95 cell.  A resweep needs
# NEW ledger evidence, not just an old timestamp.  SFA_NEW_INFO_CYCLE_ONLY=0 restores
# the unconditional pad.
NEW_INFO_CYCLE_ONLY = (os.environ.get("SFA_NEW_INFO_CYCLE_ONLY") or "1") != "0"
# A cycle that can only reopen a handful of ledger-timestamped cells is exhausted in
# practice.  auto159 passes 2-4 selected 3/1/1 units, all informed re-sweeps with zero
# unchained stored bodies and zero progress; #1849's zero-selection notice never fired.
EFFECTIVE_EXHAUSTION_MAX_UNITS = max(
    1, int(os.environ.get("SFA_EFFECTIVE_EXHAUSTION_MAX_UNITS") or "3"))


def information_frontier_units(con: sqlite3.Connection,
                               last: dict[str, float]) -> set[str]:
    """Units whose ledger gained evidence AFTER their newest candidate row.

    `close_frontier_units` is the narrow, high-value case: one >=95 size-equal cell.
    This is the general form the CYCLE needs.  Re-sweeping a unit whose ledger has not
    moved re-derives the same tuple by construction - auto121 re-derived 49/50 prior
    sha1s and auto122 reproduced 50/50 objectives.  Evidence here is LEDGER state (a
    finding, a body measurement, a wall-atlas row), not a tool mtime, so this applies
    under --no-reopen for the same reason the close-frontier cell does.
    """
    if not last:
        return set()
    cutoff = min(float(t or 0.0) for t in last.values())
    out: set[str] = set()
    for sql in (
        "SELECT module||':'||unit, MAX(ts) FROM finding_unit "
        "WHERE ts IS NOT NULL AND ts>? GROUP BY 1",
        "SELECT unit, MAX(ts) FROM body_measure "
        "WHERE ts IS NOT NULL AND ts>? GROUP BY 1",
        "SELECT module||':'||unit, MAX(ts) FROM wall_atlas_unit "
        "WHERE ts IS NOT NULL AND ts>? GROUP BY 1",
    ):
        try:
            for unit, ts in con.execute(sql, (cutoff,)):
                if unit in last and float(ts or 0.0) > float(last[unit] or 0.0):
                    out.add(unit)
        except sqlite3.Error:
            continue
    return out


# DEFECT #1912: a ledger row can be NEW without being a LEVER.  auto166 pass 2 ranked six
# units from findings written by earlier factory passes (candidate-factory/*,
# factory-progress/*) and from its own re-measurements; 237 tries / 78.2 CPU-s produced six
# stage=`prior` re-measurements and ZERO material gains.  A self-authored diagnosis says
# "this wall is terminal", not "spend another sweep here".  Only a non-factory finding or a
# body measurement that strictly beats the last candidate's tuple may reopen a unit.
SELF_FINDING_SOURCES = {"mcp:candidate_factory"}
SELF_FINDING_AUTHORS = {"candidate-factory-operator",
                        "mcp:candidate-factory-operator"}
# DEFECT #1923: these prefixes are reserved for factory bookkeeping.  Checking them only
# for author='mcp:wave_findings' let an operator MCP finding written during the repair
# loop re-open the very unit the repaired gate had just deferred.
# DEFECT #2223: the repair loop's own `factory-lag/...` and `factory-lift-suggestion/...`
# findings are bookkeeping in the same sense; without them a defect note about a wall
# becomes fake new evidence and reopens the wall it just described.
SELF_FINDING_TOPIC_PREFIXES = ("candidate-factory/", "factory-progress/",
                               "factory-lag/", "factory-lift-suggestion/")
# DEFECT #2238 (auto245_115821): a topic denylist is open-ended.  The repair loop files
# findings through mcp:wave_findings with an EMPTY source and a factory wave, so a novel
# topic (`auto244-bag-exemption`) bypassed all three predicates above and reopened the
# nine chronic units it had just diagnosed.  Identify bookkeeping by where it came from.
REPAIR_FINDING_AUTHORS = {"mcp:wave_findings"}


def _factory_wave_names(con: sqlite3.Connection) -> set[str]:
    """Waves the factory itself ran; the repair loop names one of them in every finding.

    Kept separate from a prefix heuristic: a lane may legitimately file through the same
    MCP tool, and the supervisor's wave prefix is operator-chosen.
    """
    try:
        return {str(r[0]) for r in con.execute(
            "SELECT DISTINCT wave FROM candidate_wave") if r[0]}
    except sqlite3.Error:
        return set()


NEW_BODY_TUPLE_EPSILON = 0.5


def _present_columns(con: sqlite3.Connection, table: str) -> set[str]:
    try:
        return {r[1] for r in con.execute(f"PRAGMA table_info({table})")}
    except sqlite3.Error:
        return set()


def _body_has_reachable_source(con: sqlite3.Connection, unit: str,
                               sha1: str, cols: dict[str, set[str]]) -> bool:
    """Whether the worker can materialise this measured body's text."""
    w_cols, c_cols = cols.get("w_cand_src", set()), cols.get("candidate", set())
    have_src = "src" in w_cols
    have_path = "path" in c_cols and "built" in c_cols and "asm_block" in c_cols
    if not have_src and not have_path:
        return True  # a minimal test schema does not own the source stores
    args = (unit, sha1)
    if have_src:
        try:
            if con.execute(
                    "SELECT 1 FROM w_cand_src INDEXED BY idx_src_unit_sha_nonempty "
                    "WHERE unit=? AND sha1=? AND src IS NOT NULL AND src<>''", args).fetchone():
                return True
        except sqlite3.Error:
            if con.execute(
                    "SELECT 1 FROM w_cand_src WHERE unit=? AND sha1=? "
                    "AND src IS NOT NULL AND src<>''", args).fetchone():
                return True
    if have_path:
        try:
            if con.execute(
                    "SELECT 1 FROM candidate INDEXED BY idx_cand_unit_sha_path "
                    "WHERE unit=? AND sha1=? AND built=1 AND asm_block=0 "
                    "AND path IS NOT NULL AND path<>''", args).fetchone():
                return True
        except sqlite3.Error:
            if con.execute(
                    "SELECT 1 FROM candidate WHERE unit=? AND sha1=? "
                    "AND built=1 AND asm_block=0 AND path IS NOT NULL AND path<>''",
                    args).fetchone():
                return True
    return False


def _canonical_measure_flags(flags) -> str:
    """Flags that identify a compiled body, for ledger signatures only.

    DEFECT #1924: `-g` emits debug information but does not change the instruction
    recipe.  auto170_234828 measured this body with `-g` (ts 1795662558), failed to
    reproduce it, then insn_diff re-emitted the identical source/post without `-g`
    (ts 1795669162).  Comparing the raw flag strings made that look like a new lever
    and the unit was ranked again.  This deliberately does NOT change
    cand_search.normalise_flags(), which drives the live compiler ladder and must keep
    treating distinct -O/-opt values as distinct rungs.
    """
    toks = [t for t in str(flags or "").split() if t.lower() != "-g"]
    return cand_search.normalise_flags(" ".join(toks))


def _body_measure_sig(sha1, compiler, flags, post) -> tuple[str, str, str, str]:
    """Identity of a MEASURED BODY, including the recipe that produced the score.

    DEFECT #1922: a diagnostic tool can re-emit an old body with a new timestamp.  Source
    hash alone is not enough either - the same source with a different post chain is a
    different experiment - so the replay recipe is part of the signature.  DEFECT #1924:
    debug-only flags are not part of that recipe.
    """
    return (str(sha1 or ""), str(compiler or ""),
            _canonical_measure_flags(flags), str(post or ""))


def spendable_information_frontier_units(con: sqlite3.Connection,
                                         last: dict[str, float],
                                         deferred: set[str] | None = None) -> set[str]:
    """Subset of the information frontier whose new evidence the worker can spend.

    The cycle's new-information gate re-sweeps a unit when its ledger moved after the
    newest candidate row.  That is necessary but not sufficient: the move must name a
    lever the worker has not already spent.  Findings authored by the factory are the
    record of a previous spend; a re-measurement that does not beat the incumbent tuple
    is the same body again.  DEFECT #1922 extends that to a re-measurement that DOES beat
    the incumbent but repeats a signature the previous wave already owned: insn_diff
    re-emitted auto170's failed 89.16 body after the wave wrote its 77.53 row, and a fresh
    selection ranked that one unit again.  Keep external lane findings, genuinely NEW
    source-backed bodies, and newly measured wall-atlas rows.  Everything else stays closed
    until a tool or a lane actually changes, so a dry pass surfaces the blocker instead of
    paying for another re-derivation (measured auto166_213101, defect #1912).  Units rejected
    solely for a repeated measurement signature are added to ``deferred`` when supplied.

    DEFECT #2224 (auto213_113829): a terminal bag-source wall is not reopened by a higher
    seq/folded measurement that still has multiset_equal=0.  No fixer chain changes the
    opcode bag, so that cell is another unspendable re-derivation.  The body-measure path
    only reopens a bag-lag wall when the newer measured body actually reaches an equal bag.
    External findings, measured wall-atlas rows and explicit invalidation remain genuine
    reopen paths.
    """
    frontier = information_frontier_units(con, last)
    if not frontier:
        return set()
    cutoff = min(float(t or 0.0) for t in last.values())
    out: set[str] = set()
    cols = {t: _present_columns(con, t)
            for t in ("finding_unit", "body_measure", "candidate", "w_cand_src")}
    # DEFECT #2224: evaluate this once so all call sites inherit the same wall predicate.
    # A minimal schema with no candidate/multiset columns simply has no bag-lag gate.
    bag_walls = bag_source_lag_units(con)
    factory_waves = _factory_wave_names(con)

    # Do NOT aggregate (topic, author, source, wave) with MAX(): the four maxima can come
    # from three different rows, turning a factory-authored finding into an apparently external
    # one.  Evaluate each row independently; the first spendable row after the candidate
    # row is enough.
    f_extra = [name if name in cols["finding_unit"] else "''"
               for name in ("topic", "author", "source", "wave")]
    try:
        findings = con.execute(
            "SELECT module||':'||unit AS unit, ts, " + ", ".join(f_extra)
            + " FROM finding_unit WHERE ts IS NOT NULL AND ts>?",
            (cutoff,)).fetchall()
    except sqlite3.Error:
        findings = []
    for unit, ts, topic, author, source, wave in findings:
        if unit in out or unit not in frontier:
            continue
        if float(ts or 0.0) <= float(last.get(unit) or 0.0):
            continue
        if str(source or "") in SELF_FINDING_SOURCES:
            continue
        if str(author or "") in SELF_FINDING_AUTHORS:
            continue
        # DEFECT #2238: the repair loop's own diagnosis is bookkeeping whatever its topic
        # is called.  auto245 re-swept the nine units it had just filed findings for,
        # paying 3,816 CPU-s for 0 installable.  A lane finding has either a non-empty
        # source or a non-factory wave, so this does not withhold genuine lane evidence.
        if (str(author or "") in REPAIR_FINDING_AUTHORS
                and not str(source or "")
                and str(wave or "") in factory_waves):
            continue
        # DEFECT #1923: topic ownership is independent of author.  A repair-loop finding
        # filed with author='mcp:candidate-factory-operator' must not become "external
        # evidence" just because it did not use the wave_findings author spelling.
        if str(topic or "").startswith(SELF_FINDING_TOPIC_PREFIXES):
            continue
        out.add(unit)

    bcols = cols["body_measure"]
    if {"ts", "seq_exact", "folded_exact", "sha1"} <= bcols:
        best: dict[str, tuple[float, float]] = {}
        frontier_list = sorted(frontier)
        for i in range(0, len(frontier_list), 400):
            chunk = frontier_list[i:i + 400]
            q = ("SELECT unit, MAX(COALESCE(seq_exact,-1)), "
                 "MAX(COALESCE(folded_exact,-1)) FROM candidate WHERE unit IN (%s) "
                 "GROUP BY unit" % ",".join("?" * len(chunk)))
            try:
                for unit, seq, folded in con.execute(q, chunk):
                    best[unit] = (_score_or_default(seq), _score_or_default(folded))
            except sqlite3.Error:
                pass
        # DEFECT #1922: source hash alone is not the experiment - the post chain and
        # flags that produced the score are part of it.  A signature measured BEFORE the
        # last candidate row was already owned by the wave that wrote that row.  When a
        # diagnostic tool re-emits the identical signature afterwards, the only honest
        # reading is "the last wave tried this and could not reproduce it", not "new
        # lever".  auto170 pass 2 paid 90 compiles / 382.46 CPU-s to learn that.
        m_extra = [n if n in bcols else "''"
                   for n in ("compiler", "flags", "post")]
        m_cols = ", ".join(m_extra)
        # DEFECT #2224: keep the bag flag OUT of the measured-body signature - it is a
        # property of the cell, not part of the compiler/post recipe - but require it when
        # a terminal bag wall is being re-opened.
        bag_col = "COALESCE(multiset_equal,0)" if "multiset_equal" in bcols else "0"
        for unit in frontier:
            if unit in out or unit not in best:
                continue
            bseq, bfold = best[unit]
            unit_last = float(last.get(unit) or 0.0)
            try:
                rows = con.execute(
                    "SELECT ts, sha1, COALESCE(seq_exact,-1), COALESCE(folded_exact,-1), "
                    + m_cols + ", " + bag_col + " FROM body_measure "
                    "WHERE unit=? AND ts IS NOT NULL AND ts>? "
                    "ORDER BY ts DESC LIMIT 32", (unit, unit_last)).fetchall()
                prior = {_body_measure_sig(*r) for r in con.execute(
                    "SELECT sha1, " + m_cols + " FROM body_measure "
                    "WHERE unit=? AND ts IS NOT NULL AND ts<=?", (unit, unit_last))}
            except sqlite3.Error:
                rows = []
                prior = set()
            repeated = False
            for ts, sha1, seq, folded, *tail in rows:
                bag_equal = int(tail[-1] or 0)
                recipe = tail[:-1]
                if _body_measure_sig(sha1, *recipe) in prior:
                    repeated = True
                    continue
                if (_score_or_default(seq) > bseq + NEW_BODY_TUPLE_EPSILON
                        or _score_or_default(folded) > bfold + NEW_BODY_TUPLE_EPSILON):
                    if unit in bag_walls and bag_equal != 1:
                        continue
                    if _body_has_reachable_source(con, unit, str(sha1 or ""), cols):
                        out.add(unit)
                        break
            if repeated and unit not in out and deferred is not None:
                deferred.add(unit)

    try:
        walls = con.execute(
            "SELECT module||':'||unit, ts, COALESCE(measured,0) "
            "FROM wall_atlas_unit WHERE ts IS NOT NULL AND ts>?",
            (cutoff,)).fetchall()
    except sqlite3.Error:
        walls = []
    for unit, ts, measured in walls:
        if (unit in frontier and unit not in out and int(measured or 0) == 1
                and float(ts or 0.0) > float(last.get(unit) or 0.0)):
            out.add(unit)
    return out & frontier


def selection_exhaustion_payload(
        *, reason: str,
        close_frontier: set[str] | None = None,
        close_dropped: dict[str, list[str]] | None = None,
        wall_blocked: set[str] | None = None,
        handed_off: set[str] | None = None,
        live: set[str] | None = None,
        done: set[str] | None = None,
        informed: set[str] | None = None,
        unchained: set[str] | None = None,
        cycle_gated: bool = False,
        selected: set[str] | None = None,
        unchained_pool: set[str] | None = None,
        effective_exhaustion: bool = False,
        claim_starved: bool = False,
        chronic_repeat_deferred: set[str] | None = None,
        pool_before_wall_gate: int | None = None,
        wall_exempted: int | None = None,
        pool_after_wall_gate: int | None = None,
        wall_gate_composition: dict[str, set[str]] | None = None) -> dict:
    """Machine-readable reason a sweep had no productive cells left.

    auto157 passes 7-9 selected 0 units: 229-231 source-wall cells were deferred, four
    close-frontier cells were reopened and then dropped by lane/handoff gates, 364
    installable cells were excluded, and the new-info cycle had no informed or unchained
    open cell left.  The supervisor rotated through three dry revives before stopping.
    auto159 passes 2-4 selected only 3/1/1 informed re-sweeps with zero unchained bodies,
    so the zero-selection notice never fired.  One structured row - with
    `effective_exhaustion` when the populated tail is also empty of new work - lets the
    supervisor stop on the FIRST dry pass while keeping every closed cell closed.
    auto161 pass 2 instead had 900 live claims over a 929-unit pool: that is claim
    starvation, not information exhaustion, and it must be served by the lane-scoped
    pass rather than reported as a frontier stop.
    """
    dropped = {k: sorted(v) for k, v in sorted((close_dropped or {}).items()) if v}
    composition = {k: len(v) for k, v in sorted((wall_gate_composition or {}).items()) if v}
    owning_gate = (max(composition, key=composition.get) if composition else None)
    return {
        "kind": "selection_exhaustion",
        "reason": reason,
        "close_frontier_reopened": len(close_frontier or ()),
        "close_frontier_dropped": dropped,
        "source_walls_deferred": len(wall_blocked or ()),
        "installable_excluded": len(handed_off or ()),
        "live_claims": len(live or ()),
        "fresh_set": len(done or ()),
        "informed": len(informed or ()),
        "unchained": len(unchained or ()),
        "unchained_pool": len(unchained_pool or ()),
        "cycle_gated": bool(cycle_gated),
        "selected": len(selected or ()),
        "selected_units": sorted(selected or ())[:8],
        "effective_exhaustion": bool(effective_exhaustion),
        "claim_starved": bool(claim_starved),
        "chronic_repeat_deferred": sorted(chronic_repeat_deferred or ()),
        "pool_before_wall_gate": pool_before_wall_gate,
        "wall_exempted": wall_exempted,
        "pool_after_wall_gate": pool_after_wall_gate,
        "wall_gate_owner": owning_gate,
        "wall_gate_composition": composition,
    }


def built_body_units(con: sqlite3.Connection) -> set[str]:
    """Units that own at least one body that COMPILED.

    DEFECT #2253 (auto249, 2026-12-01): `wall_atlas.classify_unit` labels every diffuse or
    >12 B size residual `no-compiling-body`, then `record_source_walls` copies that label
    into the handoff.  The name lies: the body compiles, it just does not reproduce
    retail's .text length.  Measured on the live DB that day, the gate deferred 443 open
    nc handoffs, 617 atlas nc rows and 631 latest candidate nc rows; EVERY one of those
    units owned a built body (443/443, 603/617 newer-built + 12 unbuilt + 2 missing,
    631/631).  The gated pass selected 2 units while the forced sweep improved 831 of 744.
    An nc verdict is terminal only while it is TRUE: no body compiles.

    `best_candidate` is one row per unit (2,243 rows on the measured DB), so the built
    set is cheap and reflects the body the factory would actually start from.  Fall back
    to the candidate ledger only when that table/column is absent (older DB or a minimal
    test schema); with neither, no unit is declared built and the gate keeps its old
    behaviour.
    """
    try:
        if "built" in _present_columns(con, "best_candidate"):
            return {str(r[0]) for r in con.execute(
                "SELECT unit FROM best_candidate WHERE COALESCE(built,0)=1")}
    except sqlite3.Error:
        pass
    try:
        if "built" in _present_columns(con, "candidate"):
            return {str(r[0]) for r in con.execute(
                "SELECT DISTINCT unit FROM candidate WHERE COALESCE(built,0)=1")}
    except sqlite3.Error:
        pass
    return set()


def source_wall_units(con: sqlite3.Connection,
                      built_units: set[str] | None = None) -> dict[str, float]:
    """Units published as terminal SOURCE-wall lane work, with the wall row's ts.

    DEFECT #1825 (auto153_224322): 50 of 115 close trials went to two units that were
    already published as section-source handoff rows, with ZERO installs; the two recurred
    in 10-11 of 11 waves and spent 324.2 CPU-s.  A wall row is the factory's own declaration
    that no fixer chain can move the body, so selecting it again is a second, more expensive
    way of doing nothing.  A missing table (older DB or a minimal unit-test schema) simply
    means there is no gate.

    DEFECT #2253 (auto249, 2026-12-01): a `no-compiling-body` handoff is only terminal
    while no body compiles.  All 443 open nc handoffs on the measured DB owned a built
    best body, so the label was a size-mismatch note wearing a terminal name and the gate
    deferred them from the size-changing levers that are their only close path.  Built
    bodies now re-open that class; `bag-source` and `source-section` are untouched.
    """
    cols = _present_columns(con, "source_wall_handoff")
    if not {"unit", "ts"} <= cols:
        return {}
    select = "unit, ts" + (", wall_class" if "wall_class" in cols else "")
    try:
        rows = con.execute(f"SELECT {select} FROM source_wall_handoff").fetchall()
    except sqlite3.Error:
        return {}
    built = built_body_units(con) if built_units is None else built_units
    out: dict[str, float] = {}
    for row in rows:
        unit, ts = row[0], row[1]
        wall_class = row[2] if len(row) > 2 else ""
        u = str(unit or "")
        if not u:
            continue
        if str(wall_class or "") == "no-compiling-body" and u in built:
            continue
        out[u] = float(ts or 0.0)
    return out


def wall_body_shas(con: sqlite3.Connection) -> dict[str, str]:
    """The body each published wall was measured on, newest evidence wins.

    DEFECT #2269 (auto258, 2026-12-04): the forced-pass wall skip added for #2256 was
    priced at SELECTION time against the incumbent body and never re-read at the worker,
    so a wall cell whose `acquire`/`prior`/`recipe`/`flags` rung produced a NEW body in the
    same pass still arrived with `skip_stages=['post','shape']` armed.  The one body those
    rungs exist to create therefore never got the last-mile chain.  Measured: every forced
    pass from auto258_185302 on logged `units=50, stages=['post','shape']`, `post` ran 1
    trial per pass, and three passes closed 0 of 150 units while `lift` spent 257.1 CPU-s
    on pass 2 alone.

    A skip is only honest while the ladder is still working the body the wall was measured
    on.  `source_wall_handoff.built_sha1` names that body for the published classes
    (no-compiling-body / bag-source / source-section); for the live classes
    (`stagnant_tuple`, `bag_source_lag`, `section_source_lag`, `stagnant_close`) the
    newest `candidate.sha1` is it.  A later timestamp is a genuine re-open - a fresh body,
    not the walled one - so the newest row wins and the worker re-checks it at run time.
    """
    newest: dict[str, tuple[float, str]] = {}
    try:
        for unit, ts, sha in con.execute(
                "SELECT unit, ts, built_sha1 FROM source_wall_handoff "
                "WHERE built_sha1 IS NOT NULL AND built_sha1<>''"):
            u, s = str(unit or ""), str(sha or "")
            if u and s:
                newest[u] = (float(ts or 0.0), s)
    except sqlite3.Error:
        pass
    try:
        for unit, ts, sha in con.execute(
                "SELECT c.unit, c.ts, c.sha1 FROM candidate c "
                "JOIN (SELECT unit, MAX(ts) m FROM candidate GROUP BY unit) m "
                "ON c.unit=m.unit AND c.ts=m.m"):
            u, s = str(unit or ""), str(sha or "")
            if not u or not s:
                continue
            prev = newest.get(u)
            if prev is None or float(ts or 0.0) >= prev[0]:
                newest[u] = (float(ts or 0.0), s)
    except sqlite3.Error:
        pass
    return {u: sha for u, (_ts, sha) in newest.items()}


def bag_source_lag_units(con: sqlite3.Connection) -> dict[str, float]:
    """Latest candidate rows that already satisfy cand_search's bag-source wall.

    DEFECT #2222 (auto210_103614): `record_source_walls()` publishes a bag-source
    handoff only AFTER the sweep that discovered it.  Six selected cells were
    terminal bag walls by their newest candidate row -- size_equal=1,
    multiset_equal=0, seq>=90 with residual blocks -- but the lag guard only
    knew the `no-compiling-body` spelling, so the pass paid 133 lever trials /
    1,982.5 CPU-s for zero gains.  A long candidate history with no equal bag
    is the second proof used by `cand_search.bag_source_wall`; include it so
    low-seq chronic bags are deferred too.  A spendable finding or a genuinely
    better measured body reopens the cell through `spendable_information_frontier_units`.
    """
    need = {"unit", "ts", "size_equal", "multiset_equal", "installable",
            "asm_block", "seq_exact", "residual_blocks"}
    if not need <= _present_columns(con, "candidate"):
        return {}
    try:
        latest = con.execute(
            "SELECT c.unit, c.ts, c.size_equal, c.multiset_equal, "
            "c.installable, c.asm_block, c.seq_exact, c.residual_blocks "
            "FROM candidate c "
            "JOIN (SELECT unit, MAX(ts) mts FROM candidate GROUP BY unit) m "
            "ON c.unit=m.unit AND c.ts=m.mts").fetchall()
        history = {
            str(unit): (int(n or 0), int(ever or 0))
            for unit, n, ever in con.execute(
                "SELECT unit, COUNT(*), MAX(CASE WHEN COALESCE(multiset_equal,0)=1 "
                "THEN 1 ELSE 0 END) FROM candidate GROUP BY unit")
        }
    except sqlite3.Error:
        return {}
    out: dict[str, float] = {}
    for unit, ts, size_equal, multiset_equal, installed, asm_block, seq, residual in latest:
        u = str(unit or "")
        if not u or installed or asm_block or not size_equal or multiset_equal:
            continue
        attempts, ever_equal = history.get(u, (0, 0))
        near_close = (float(seq or 0.0) >= 90.0 and int(residual or 0) > 0)
        chronic_bag = (attempts >= 20 and not ever_equal)
        if near_close or chronic_bag:
            out[u] = float(ts or 0.0)
    return out


def section_source_lag_units(con: sqlite3.Connection) -> dict[str, float]:
    """Latest candidate rows that already carry a terminal SOURCE-section wall.

    DEFECT #2223 (auto212_111851): `record_source_walls()` writes a `source-section`
    handoff only AFTER the sweep that proved it.  main:__init_data has owned the exact
    packaged verdict ('SOURCE-LEVEL SECTION WALL ... .init: candidate 168 B, retail
    192 B', size_equal=1, multiset_equal=1, 100/100) since auto149_151754, yet every
    later sweep re-paid close trials: auto212 pass 2 spent 13 compiles / 10.6 CPU-s
    for zero installs because the handoff did not exist at selection time and the
    close fallback excluded only bag walls.  No fixer chain changes a section byte
    count, so gate the newest packaged row here.  A spendable finding or a genuinely
    better measured body reopens the cell through spendable_information_frontier_units.
    """
    need = {"unit", "ts", "size_equal", "installable", "asm_block",
            "seq_exact", "next_lever"}
    if not need <= _present_columns(con, "candidate"):
        return {}
    try:
        latest = con.execute(
            "SELECT c.unit, c.ts, c.size_equal, c.installable, c.asm_block, "
            "c.seq_exact, c.next_lever FROM candidate c "
            "JOIN (SELECT unit, MAX(ts) mts FROM candidate GROUP BY unit) m "
            "ON c.unit=m.unit AND c.ts=m.mts").fetchall()
    except sqlite3.Error:
        return {}
    out: dict[str, float] = {}
    for unit, ts, size_equal, installed, asm_block, seq, next_lever in latest:
        u = str(unit or "")
        if not u or installed or asm_block or not size_equal:
            continue
        if float(seq or 0.0) < 99.99:
            continue
        lever = str(next_lever or "")
        if "SOURCE-LEVEL SECTION WALL" not in lever or "DOWNSTREAM:" in lever:
            continue
        out[u] = float(ts or 0.0)
    return out


def gated_source_walls(con: sqlite3.Connection,
                       wall_ts: dict[str, float] | None = None,
                       composition: dict | None = None) -> set[str]:
    """Handoff walls whose ledger has NOT moved since the wall was recorded.

    Newer ledger evidence is a genuine re-open: auto152's main:auto_fn_8002731C_text was
    flagged as a 91.3 bag-source wall, then a 100.0 body_measure arrived and it closed at
    100/100.  Those units stay claim-and-verify; a stationary wall is deferred to the lane
    that owns the source edit.  Using the existing information-frontier predicate keeps the
    evidence definition (finding / body_measure / wall_atlas) single-sourced.

    DEFECT #2201/auto204_225731: record_source_walls publishes nc handoffs post-pass, so a
    size-unequal no-compiling-body wall burns one pass of budget before the handoff exists.
    Also gate latest candidate rows that already carry the nc wall signal (same predicate as
    cand_search.no_compiling_body_wall, size_equal==0) so the first encounter is deferred.
    """
    if composition is not None:
        composition.clear()
    built_units = built_body_units(con)
    wall_ts = dict(source_wall_units(con, built_units) if wall_ts is None else wall_ts)
    candidate_cols = _present_columns(con, "candidate")
    built_expr = "c.built" if "built" in candidate_cols else "0"
    # One-pass-lag guard: gate latest candidate rows already classified as nc wall.
    # DEFECT #2253: the nc label is written for any diffuse/>12 B size residual, so a row
    # that BUILT still carries it.  Adding `built` and skipping those keeps this guard
    # literal: only a row whose own compile failed can be a no-compiling-body wall.
    try:
        rows = con.execute(
            "SELECT c.unit, c.ts, c.next_lever, c.size_equal, c.installable, c.asm_block, "
            + built_expr + " "
            "FROM candidate c "
            "JOIN (SELECT unit, MAX(ts) mts FROM candidate GROUP BY unit) m "
            "ON c.unit=m.unit AND c.ts=m.mts "
            "WHERE COALESCE(c.installable,0)=0 AND COALESCE(c.asm_block,0)=0 "
            "AND COALESCE(c.size_equal,0)=0 "
            "AND c.next_lever LIKE '%no-compiling-body%'").fetchall()
        for unit, ts, next_lever, _se, _inst, _asm, built in rows:
            if 'wall no-compiling-body' in str(next_lever or ''):
                if int(built or 0):
                    continue   # #2253: this row built; the nc label is a size note
                wall_ts.setdefault(str(unit), float(ts or 0.0))
    except sqlite3.Error:
        pass
    # ATLAS GUARD (auto207_082249): a wall-atlas `no-compiling-body` unit whose
    # newest body is still size-unequal is terminal before any factory sweep.
    # Waiting for record_source_walls costs a full pass: auto207 spent 532 lever
    # trials / 4,700 CPU-s for 0 gains, with six first-encounter nc walls.  A
    # later size-equal body is a genuine re-open and is not gated here.
    atlas_blocked: set[str] = set()
    try:
        atlas = {
            f"{module}:{name}": float(ts or 0.0)
            for module, name, ts in con.execute(
                "SELECT module, unit, ts FROM wall_atlas_unit "
                "WHERE wall='no-compiling-body' AND COALESCE(size_match,0)=0")
        }
        latest = {
            str(unit): (float(ts or 0.0), int(size_equal or 0),
                        int(installable or 0), int(asm_block or 0), int(built or 0))
            for unit, ts, size_equal, installable, asm_block, built in con.execute(
                "SELECT c.unit, c.ts, c.size_equal, c.installable, c.asm_block, "
                + built_expr + " "
                "FROM candidate c "
                "JOIN (SELECT unit, MAX(ts) mts FROM candidate GROUP BY unit) m "
                "ON c.unit=m.unit AND c.ts=m.mts")
        }
        for unit, ats in atlas.items():
            row = latest.get(unit)
            if row is None:
                if unit in built_units:
                    continue   # #2253: a built best body disproves the atlas label
                atlas_blocked.add(unit)
                wall_ts.setdefault(unit, ats)
            else:
                cts, size_equal, installable, asm_block, built = row
                if built or unit in built_units:
                    continue   # #2253: the body compiles; size levers own this cell
                if not installable and not asm_block and not size_equal:
                    atlas_blocked.add(unit)
                    wall_ts.setdefault(unit, cts or ats)
    except sqlite3.Error:
        pass
    # NEAR-CLOSE STAGNATION (auto208_094450): repeated size/bag-equal tuple
    # with no install is a source/semantic wall, not a word-level lever.
    try:
        stagnant = stagnant_close_units(con)
    except Exception:  # noqa: BLE001 - a gate hint must never stop a sweep
        stagnant = set()
    # BAG-SOURCE LAG (auto210_103614): the newest candidate already proves an
    # opcode-bag wall, but the handoff row is written only after the sweep.
    try:
        bag_lag = bag_source_lag_units(con)
    except Exception:  # noqa: BLE001 - a gate hint must never stop a sweep
        bag_lag = {}
    # SECTION-SOURCE LAG (#2223/auto212_111851): same one-pass lag for the packaged
    # SOURCE-LEVEL SECTION WALL verdict, which the close fallback used to reopen.
    try:
        section_lag = section_source_lag_units(con)
    except Exception:  # noqa: BLE001 - a gate hint must never stop a sweep
        section_lag = {}
    # REPEATED TUPLE (auto210_103614): the three remaining dry-pass cells had
    # no atlas/handoff wall but re-derived seq/size/bag/sha across three waves.
    try:
        repeated = stagnant_tuple_units(con)
    except Exception:  # noqa: BLE001 - a gate hint must never stop a sweep
        repeated = {}
    if (not wall_ts and not atlas_blocked and not stagnant and not bag_lag
            and not section_lag and not repeated):
        return set()
    try:
        informed = information_frontier_units(con, wall_ts)
    except Exception:  # noqa: BLE001 - a gate hint must never stop a sweep
        informed = set()
    try:
        bag_informed = spendable_information_frontier_units(con, bag_lag) if bag_lag else set()
    except Exception:  # noqa: BLE001 - a gate hint must never stop a sweep
        bag_informed = set()
    try:
        repeated_informed = (spendable_information_frontier_units(con, repeated)
                             if repeated else set())
    except Exception:  # noqa: BLE001 - a gate hint must never stop a sweep
        repeated_informed = set()
    try:
        section_informed = (spendable_information_frontier_units(con, section_lag)
                            if section_lag else set())
    except Exception:  # noqa: BLE001 - a gate hint must never stop a sweep
        section_informed = set()
    parts = {
        "source_wall": set(wall_ts) - informed,
        "atlas_no_compiling_body": set(atlas_blocked),
        "stagnant_close": set(stagnant),
        "bag_source_lag": set(bag_lag) - bag_informed,
        "section_source_lag": set(section_lag) - section_informed,
        "stagnant_tuple": set(repeated) - repeated_informed,
    }
    if composition is not None:
        composition.update(parts)
    return set().union(*parts.values())


def terminal_bag_source_walls(con: sqlite3.Connection,
                              wall_blocked: set[str] | None = None) -> set[str]:
    """Un-reopened handoffs whose declared lever is a source opcode-bag rewrite.

    DEFECT #1948 (auto180_041209): the dry-pass stored-cell seeder ranked terminal
    `bag-source` walls by seq gain and priced cells whose own body_measure says
    `multiset_equal=0`.  auto180's four walls then burned 339.8 s in `post` on 22
    `corpus-chain` trials for two micro gains and ZERO installs; 50 lifetime chains on
    those units also produced ZERO installs.  No fixer chain changes an opcode bag, so a
    wrong-bag cell is not a spendable lever on a wall declared terminal for that reason.
    Intersect with the normal wall gate so a newer body/finding that reopens the wall
    still lets the seeder try it.
    """
    if wall_blocked is None:
        wall_blocked = gated_source_walls(con)
    if not wall_blocked:
        return set()
    try:
        rows = con.execute(
            "SELECT unit, wall_class, ts FROM source_wall_handoff "
            "WHERE ts IS NOT NULL ORDER BY ts DESC").fetchall()
    except sqlite3.Error:
        return set()  # a minimal test schema has no handoff table
    latest: dict[str, str] = {}
    for unit, cls, _ts in rows:
        u = str(unit or "")
        if u and u not in latest:
            latest[u] = str(cls or "")
    return {u for u, cls in latest.items()
            if cls == "bag-source" and u in wall_blocked}


def terminal_section_source_walls(con: sqlite3.Connection,
                                  wall_blocked: set[str] | None = None) -> set[str]:
    """Un-reopened source-section walls, by handoff or by the candidate lag verdict.

    DEFECT #2223: `close_reverify_fallback_units()` used to exclude only bag walls, so a
    100/100 body with a proven `.init` section mismatch (a wall no fixer chain can move)
    was spent again on the next dry pass.  Intersect with the normal wall gate so a
    newer body/finding that reopens the wall remains spendable.
    """
    if wall_blocked is None:
        wall_blocked = gated_source_walls(con)
    if not wall_blocked:
        return set()
    handoffs: set[str] = set()
    try:
        rows = con.execute(
            "SELECT unit, wall_class, ts FROM source_wall_handoff "
            "WHERE ts IS NOT NULL ORDER BY ts DESC").fetchall()
        latest: dict[str, str] = {}
        for unit, cls, _ts in rows:
            u = str(unit or "")
            if u and u not in latest:
                latest[u] = str(cls or "")
        handoffs = {u for u, cls in latest.items() if cls == "source-section"}
    except sqlite3.Error:
        pass  # a minimal test schema has no handoff table
    try:
        lag = set(section_source_lag_units(con))
    except Exception:  # noqa: BLE001 - a gate hint must never stop a sweep
        lag = set()
    return (handoffs | lag) & wall_blocked


def seeder_section_wall_units(con: sqlite3.Connection) -> set[str]:
    """Cells whose incumbent has a proven non-.text section wall; lane work, not a lever.

    DEFECT #2230 (auto237_225528): a full shuffled pass selected ten cells whose
    `seeder_failure_memo` already said `.sdata2/.data/.rodata/.sbss` needs a source change
    "whatever .text does".  Both dry seeders priced text-only donor lines and published
    nothing; the ladder then spent 778 compiles / 2,329 CPU-s / 241 levers for zero gains.
    DEFECT #2231 (auto238_232751): a factory body rewrite changes the sha1 but NOT the
    section declarations, so an exact-sha gate let the same walls back in.  The gate is
    unit-level and clears only when a lane records an installable body/handoff.
    """
    try:
        locked = {str(u) for (u,) in con.execute(
            "SELECT DISTINCT unit FROM seeder_failure_memo "
            "WHERE detail LIKE '%SOURCE: needs a source change whatever .text does%'")}
    except sqlite3.Error:
        return set()
    # DEFECT #2231: the memo's sha1 is NOT the right key.  Section declarations survive a
    # factory body rewrite: m8:fn_11_2C394 carried the same .data/.rodata SOURCE wall under
    # two old shas while its incumbent was a third, and auto238_232751 selected it again
    # after the #2230 exact-sha gate deferred 13 other cells.  Only a LANE source change -
    # recorded as an installable body/handoff - can clear the wall.
    try:
        locked -= {str(u) for (u,) in con.execute(
            "SELECT unit FROM installable_handoff")}
    except sqlite3.Error:
        pass
    try:
        locked -= {str(u) for (u,) in con.execute(
            "SELECT DISTINCT unit FROM candidate WHERE installable=1")}
    except sqlite3.Error:
        pass
    return locked


def backfill_seeder_walls(out: list[dict], rows: list[dict],
                          walls: set[str], skip: set[str],
                          blocked: set[str]) -> tuple[list[dict], set[str]]:
    """Replace cells the seeders just proved to be source-section walls.

    DEFECT #2232 (auto239_234415): the #2230/#2231 gate runs once, before the
    seeders, but `piece_lever_seed` writes its terminal memo DURING selection.  Six
    memos landed at 04:47-04:49 UTC in that pass, before the wave started at 04:49:18;
    four proved SOURCE walls on cells already in `out`, and the sweep still spent
    471.6 of 1,921 CPU-s running text-only levers on them for zero gains.  Refill the
    freed slots from the already-gated pool with the fresh-selection skip rules, so
    the pass keeps its full --limit of work that a factory lever can actually move.
    """
    def _full(row: dict) -> str:
        return f"{row['module']}:{row['name']}"

    doomed = {_full(r) for r in out} & walls
    if not doomed:
        return out, set()
    kept = [r for r in out if _full(r) not in doomed]
    have = {_full(r) for r in kept}
    target = len(out)
    for row in rows:
        if len(kept) >= target:
            break
        full = _full(row)
        if (full in have or full in walls or full in skip
                or row.get("name") in blocked):
            continue
        kept.append(row)
        have.add(full)
    return kept, doomed


def reseed_backfilled_units(con: sqlite3.Connection, units: list[str], wave: str,
                            bag_walls: set[str] | None = None,
                            log: bool = True) -> list[str]:
    """Give #2232 replacements the same dry-lever chance as the original selection.

    DEFECT #2233 (auto240_082540): the two dry seeders run BEFORE `backfill_seeder_walls`
    replaces cells that those same seeders proved to be source-section walls.  In that pass
    only two of the final ten cells had been offered to the piece seeder; the other eight
    were swept with no fresh body for 1,990.87 CPU-s and zero gains.  Re-run the same
    stored-cell-then-piece ladder on the late replacements only.
    """
    if not units:
        return []
    try:
        published = stored_cell_lever_seed(con, list(units), wave, log=log,
                                           bag_walls=bag_walls)
    except Exception:  # noqa: BLE001 - a seeder must never stop selection
        published = []
    if published:
        return published
    try:
        # These cells are already in the final selected list.  Keep their selection order
        # rather than letting corpus rank demote them (#2229).
        return piece_lever_seed(con, list(units)[:PIECE_SEED_MAX_UNITS], wave, log=log)
    except Exception:  # noqa: BLE001
        return []


def matched_frontier_units(con) -> list[str]:
    """Frontier units whose `unit` row is now matched, compared as strings.

    The obvious SQL joins `unit` to `module||':'||name`, an expression SQLite cannot index
    (before unit_full_name) and re-evaluates per row: 3.3 s for 7k x 7k.  This is O(n).
    """
    matched = {f"{m}:{n}" for m, n in con.execute(
        "SELECT module, name FROM unit WHERE status='matched'")}
    return [u for (u,) in con.execute("SELECT unit FROM candidate_frontier")
            if u in matched]


def orphan_frontier_units(con) -> list[str]:
    """Frontier rows whose unit no longer exists - merged into a joined TU, or renamed.

    A frontier row is a work item a lane reads, so one naming a symbol with no `unit` row is a
    promise nobody can keep.  `main:__init_cpp_exceptions.cpp` sat in the frontier after its
    unit row was gone: the `.cpp` had leaked into the key and the real unit was matched under
    `__init_cpp_exceptions`.  The matched-unit prune could not see it because the join is on
    an exact key.
    """
    have = {f"{m}:{n}" for m, n in con.execute("SELECT module, name FROM unit")}
    return [u for (u,) in con.execute("SELECT unit FROM candidate_frontier") if u not in have]


def stale_frontier_units(con) -> list[str]:
    """Every frontier row that is no longer work: matched, or naming a unit that is gone."""
    seen: dict[str, None] = {}
    for u in matched_frontier_units(con) + orphan_frontier_units(con):
        seen[u] = None
    return list(seen)


def _delete_frontier_units(con, units: list[str]) -> int:
    total = 0
    for i in range(0, len(units), 500):
        chunk = units[i:i + 500]
        cur = con.execute(
            "DELETE FROM candidate_frontier WHERE unit IN (%s)"
            % ",".join("?" * len(chunk)), chunk)
        total += cur.rowcount
    return total


def _factory_window(con) -> set[str]:
    """The LOCKED WINDOW: units the operator asked the sweep to hammer.

    Persisted (not a process variable) so every pass of the supervisor and every restart
    works the same batch, and pruned of units that have since closed.  Empty set = no
    window, normal frontier behaviour.
    """
    try:
        con.execute("CREATE TABLE IF NOT EXISTS factory_meta(k TEXT PRIMARY KEY, v REAL)")
        con.execute("CREATE TABLE IF NOT EXISTS factory_window("
                    " unit TEXT PRIMARY KEY, added REAL NOT NULL DEFAULT 0,"
                    " note TEXT NOT NULL DEFAULT '')")
        row = con.execute("SELECT v FROM factory_meta WHERE k='window_active'").fetchone()
        if not row or not int(row[0]):
            return set()
        con.execute(
            "DELETE FROM factory_window WHERE unit IN ("
            "  SELECT w.unit FROM factory_window w JOIN unit u "
            "    ON u.module||':'||u.name=w.unit WHERE u.status='matched'"
            "  UNION SELECT w.unit FROM factory_window w JOIN best_candidate b "
            "    ON b.unit=w.unit WHERE COALESCE(b.installable,0)=1)")
        con.commit()
        return {r[0] for r in con.execute("SELECT unit FROM factory_window")}
    except sqlite3.Error:
        return set()


def window_state(con) -> dict:
    try:
        con.execute("CREATE TABLE IF NOT EXISTS factory_meta(k TEXT PRIMARY KEY, v REAL)")
        con.execute("CREATE TABLE IF NOT EXISTS factory_window("
                    " unit TEXT PRIMARY KEY, added REAL NOT NULL DEFAULT 0,"
                    " note TEXT NOT NULL DEFAULT '')")
        row = con.execute("SELECT v FROM factory_meta WHERE k='window_active'").fetchone()
        active = bool(row and int(row[0]))
        units = [r[0] for r in con.execute(
            "SELECT unit FROM factory_window ORDER BY added")]
        return {"active": active, "size": len(units), "units": units[:10]}
    except sqlite3.Error:
        return {"active": False, "size": 0, "units": []}


# The body score the monkey queue uses, so "best"/"worst" mean the same thing in both
# factories: size/multiset equality dominate, then sequence, folded, and a capped size term.
_BODY_SCORE = ("(1000.0*COALESCE(size_equal,0) + 300.0*COALESCE(multiset_equal,0) + "
               "3.0*COALESCE(seq_exact,0) + 2.0*COALESCE(folded_exact,0) + "
               "min(text_size/1024.0, 100.0))")


def make_window(con, n: int = 30, order: str = "worst", module: str | None = None) -> dict:
    """Lock the sweep onto the N best- or worst-scoring open units."""
    where = ["u.status IN ('asm','needs-tu')", "u.kind='code'", "u.text_size>0"]
    args: list = []
    if module:
        where.append("u.module=?")
        args.append(module)
    direction = "DESC" if order == "best" else "ASC"
    rows = con.execute(
        "SELECT u.module||':'||u.name unit, u.text_size FROM unit u "
        "LEFT JOIN best_candidate b ON b.unit=u.module||':'||u.name "
        "WHERE " + " AND ".join(where) +
        f" ORDER BY {_BODY_SCORE.replace('size_equal','b.size_equal').replace('multiset_equal','b.multiset_equal').replace('seq_exact','b.seq_exact').replace('folded_exact','b.folded_exact').replace('text_size/','u.text_size/')} {direction},"
        " unit LIMIT ?", args + [max(1, int(n))]).fetchall()
    con.execute("CREATE TABLE IF NOT EXISTS factory_meta(k TEXT PRIMARY KEY, v REAL)")
    con.execute("CREATE TABLE IF NOT EXISTS factory_window("
                " unit TEXT PRIMARY KEY, added REAL NOT NULL DEFAULT 0,"
                " note TEXT NOT NULL DEFAULT '')")
    con.execute("DELETE FROM factory_window")
    con.executemany("INSERT OR REPLACE INTO factory_window(unit, added, note) VALUES (?,?,?)",
                    [(r[0], time.time(), f"size={r[1]}") for r in rows])
    con.execute("INSERT OR REPLACE INTO factory_meta(k, v) VALUES('window_active', 1)")
    con.commit()
    return {"window": len(rows), "order": order,
            "units": [r[0] for r in rows[:10]]}


def clear_window(con) -> int:
    n = con.execute("SELECT COUNT(*) FROM factory_window").fetchone()[0]
    con.execute("DELETE FROM factory_window")
    con.execute("INSERT OR REPLACE INTO factory_meta(k, v) VALUES('window_active', 0)")
    con.commit()
    return n


def _size_gaps(con, units: list[str]) -> dict[str, int]:
    """unit -> |size_cand - size_retail| from the NEWEST body_measure row.

    The sweep order needs it to put the bodies a size-fixing chain can actually bridge ahead
    of the ones it cannot: 530 of 763 open size-unequal units are within 32 B of retail's
    length, and no word-level fixer makes a body installable while its .text is the wrong
    length.  One bounded query over the units being ordered (MAX(ts) per unit), not a scan of
    the 900 k-row table.
    """
    if not units:
        return {}
    out: dict[str, int] = {}
    try:
        q = ",".join("?" * len(units))
        rows = con.execute(
            "SELECT b.unit, b.size_cand, b.size_retail FROM body_measure b "
            "JOIN (SELECT unit, MAX(ts) ts FROM body_measure WHERE unit IN (%s) "
            "      GROUP BY unit) m ON m.unit=b.unit AND m.ts=b.ts" % q, list(units))
        for unit, cand, retail in rows:
            try:
                if cand and retail:
                    out[unit] = abs(int(cand) - int(retail))
            except (TypeError, ValueError):
                continue
    except sqlite3.Error:
        return {}
    return out


def _wave_shuffle_key(wave: str, unit: str) -> bytes:
    """Stable per-wave permutation key for the operator's 50-unit shuffled passes."""
    return hashlib.sha256(f"{wave}\0{unit}".encode()).digest()


def _order_by_shuffle(con, rows: list[dict], wave: str) -> list[dict]:
    """Permute the pool by (wave, unit), so every pass draws a different 50.

    Measured against the operator requirement on wave auto187_175150 (2026-11-28):
    `--order sample` uses a fixed name/size/functions hash, so the freshness window changed
    the slice but did not reshuffle it.  A wave-seeded SHA-256 key makes each pass a fresh
    permutation while keeping a pass deterministic when it is resumed.
    """
    return sorted(rows, key=lambda r: (
        _wave_shuffle_key(wave, f"{r['module']}:{r['name']}"),
        f"{r['module']}:{r['name']}"))


def run_prefix(wave: str) -> str:
    """`auto254_161441` and `auto254_161441-piece` both belong to run `auto254`."""
    match = re.match(r"^(.*)_\d{6}(?:-.*)?$", str(wave or ""))
    return match.group(1) if match else ""


def units_worked_in_run(con: sqlite3.Connection, wave: str) -> set[str]:
    """Units this RUN already spent a pass on, excluding the wave being resumed.

    `candidate` is the measured body; `candidate_try` is the spend.  A unit that was tried
    but produced no row was still worked, so both tables count.
    """
    prefix = run_prefix(wave)
    if not prefix:
        return set()
    pattern = prefix + "_[0-9][0-9][0-9][0-9][0-9][0-9]"
    worked: set[str] = set()
    for sql in ("SELECT DISTINCT unit FROM candidate WHERE wave GLOB ? "
                "AND wave<>? AND wave NOT LIKE ?||'-%'",
                "SELECT DISTINCT unit FROM candidate_try WHERE wave GLOB ? "
                "AND wave<>? AND wave NOT LIKE ?||'-%'"):
        try:
            worked |= {r[0] for r in con.execute(sql, (pattern, wave, wave)) if r[0]}
        except sqlite3.Error:
            continue
    return worked


# Orders that promise a covering walk over the RUN's unworked units (#2269/#2271).
# `shuffled` draws a uniformly random sample of the unworked pool; `fresh` spends the same
# pool in install-predicate order (live close cells, then body score).  Both report
# `run_fresh_pool`, which is the only signal that a dry pass is mid-sweep.
RUN_FRESH_ORDERS = ("shuffled", "fresh")


def fresh_shuffled_rows(con, rows: list[dict], wave: str) -> tuple[list[dict], int]:
    """`--order shuffled` is a RUN-FRESH sweep: 50 units this run has not touched yet.

    MEASURED 2026-12-04 (auto254): 229 passes selected only 100 distinct units, so the same
    clique was re-measured 114 times each while 644 open units were never reached.  A
    wave-seeded permutation of the whole pool draws a different 50 only while the pool is
    larger than one pass; once the gated pool collapses to the units the factory keeps
    reopening, the permutation redefines itself around that clique every pass.  Excluding
    the run's own work makes the sweep a covering walk: every open unit is measured once,
    then the pass has nothing fresh and goes dry, which is exactly the point at which
    `--while-progress` should hand control back to the operator.
    """
    worked = units_worked_in_run(con, wave)
    if not worked:
        return rows, 0
    fresh = [r for r in rows if f"{r['module']}:{r['name']}" not in worked]
    return fresh, len(rows) - len(fresh)


def _order_by_body_score(con, rows: list[dict], direction: str = "worst") -> list[dict]:
    """Order by the same body score the monkey queue uses.

    `best` = the units closest to retail first; `worst` = the ones furthest away, which is
    the "throw shit at the leftovers" ordering.  One definition in both factories, so the
    two processes cannot disagree about what "worst" means.

    THE SIZE-GAP TIER IS NEW (2026-11-17).  After the size-equal units, a size-unequal body
    inside 32 B of retail's length is the next closest thing to installable, because the
    fixpoint chain can trade its words; a body 128 B off needs a re-lift lottery.  Ordering
    the whole size-unequal pool by sequence alone spent passes on bodies no chain could
    make installable (788 of 1,042 open units are size-unequal; 530 are inside 32 B).
    """
    feats: dict[str, tuple] = {}
    try:
        for unit, se, me, seq, fold, size in con.execute(
                "SELECT b.unit, COALESCE(b.size_equal,0), COALESCE(b.multiset_equal,0), "
                "       COALESCE(b.seq_exact,0), COALESCE(b.folded_exact,0), "
                "       COALESCE(u.text_size,0) FROM best_candidate b "
                "LEFT JOIN unit u ON u.module=b.module AND u.name=b.name"):
            feats[unit] = (int(se), int(me), float(seq), float(fold), float(size))
    except sqlite3.Error:
        return rows
    gaps = _size_gaps(con, [f"{r['module']}:{r['name']}" for r in rows])
    import cand_search as _CS  # noqa: PLC0415 - one constant, shared with the post gate

    def _key(r):
        unit = f"{r['module']}:{r['name']}"
        se, me, seq, fold, size = feats.get(unit, (0, 0, 0.0, 0.0, 0.0))
        gap = gaps.get(unit)
        tier = 0 if se else (1 if gap is not None and gap <= _CS.POST_SMALL_GAP_BYTES else 2)
        return (tier, -me, -round(seq, 2), -round(fold, 2),
                -min(size / 1024.0, 100.0), (gap if gap is not None else 10 ** 9))

    return sorted(rows, key=_key, reverse=(direction != "best"))


# Consecutive identical attempts after which a unit is considered ladder_saturated (see below).
SATURATED_STREAK = 3
# DEFECT #1921: consecutive chained waves that reproduced the identical best tuple after
# which a unit's UNCHAINED-BODY lever is spent.  Ranking its next body is a repeat spend,
# not new work (auto166..auto169: 3 chains/wave, 73.58 every time, zero material gains).
CHRONIC_REPEAT_WAVES = max(2, int(os.environ.get("SFA_CHRONIC_REPEAT_WAVES") or "3"))


def _units_with_unchained_bodies(con, *, bag_ok: bool = False) -> set[str]:
    """Units that own a size-equal body which was MEASURED and never chained.

    `bag_ok=True` narrows this to bodies whose opcode bag already matches retail.
    DEFECT #2237: a terminal bag-source wall cannot be moved by a fixer chain, so its
    wrong-bag bodies are not a spendable experiment even though they are unchained.

    This is the largest untried experiment the ledger owns: 101,392 size-equal bodies over
    2,030 units (2026-11-18), against 12,731 bodies that have ever had a fixer chain run on
    them.  A chain is ~25 s and needs no compile, because the body is already measured.  A
    unit that is saturated for the current chain usually still owns one - 289 of the 1,027
    units in the wall atlas own at least one, 281 of them own ten or more - which is why
    saturation is a reason to CHANGE the experiment, never to drop the unit.
    """
    try:
        # DEFECT #1907: a body with no reachable source text is not an experiment the
        # worker can run.  auto165_200700 ranked main:auto_fn_8010B99C_text from three
        # unchained size-equal bodies, but none had w_cand_src.src or candidate.path, so
        # _corpus_bodies() returned [] and the post stage emitted skipped-far with zero
        # corpus-chain rows.  Only 14 of that wave's 50 units had source-backed bodies.
        # Require the same two sources _corpus_bodies() reads (DB text, then candidate
        # path) so a ranked unchained experiment is always spendable.
        #
        # DEFECT #1908: keep that check index-only.  COALESCE(src,'')<>'' / path<>'' with
        # COALESCE flags forced a row fetch for every one of 9,563 unchained bodies (79.254 s
        # under a concurrent lane).  The predicates match the partial covering indexes
        # db.ensure_schema declares.  Even with the indexes present the planner chose the
        # full PRIMARY KEY for w_cand_src and still fetched src (64.838 s); name the index
        # explicitly and fall back only where a test/minimal DB has not built it.
        # DEFECT #1912: a corpus-chain row is the ledger's record that this exact body
        # was ALREADY chained.  body_measure keeps the post='' row after the chain, so
        # counting it as "unchained" ranks a unit whose lever the worker then skips via
        # corpus_chained_prefixes().  Only 1,055 of 3.6M try rows are corpus chains; the
        # partial index keeps this exclusion indexed.
        chain_clause = ""
        ct_cols = _present_columns(con, "candidate_try")
        if {"unit", "stage", "strategy"} <= ct_cols:
            indexed_ct = con.execute(
                "SELECT 1 FROM sqlite_master WHERE type='index' "
                "AND name='idx_ct_post_corpus'").fetchone()
            t_from = ("candidate_try t INDEXED BY idx_ct_post_corpus" if indexed_ct
                      else "candidate_try t")
            chain_clause = (
                " AND NOT EXISTS (SELECT 1 FROM " + t_from
                + " WHERE t.unit=b.unit AND t.stage='post' "
                  "AND t.strategy LIKE 'corpus-chain:%' "
                  "AND substr(t.strategy,14)=substr(b.sha1,1,8))")

        # #2237: bag_ok bodies are the only ones that can re-open a declared bag wall.
        bag_clause = " AND COALESCE(b.multiset_equal,0)=1" if bag_ok else ""

        def _sql(w_from: str, c_from: str) -> str:
            return ("SELECT DISTINCT b.unit FROM body_measure b "
                    "WHERE b.size_cand=b.size_retail AND b.size_cand>0 "
                    "  AND (b.post IS NULL OR b.post='') "
                    + bag_clause +
                    f"  AND (EXISTS (SELECT 1 FROM {w_from} "
                    "              WHERE w.unit=b.unit AND w.sha1=b.sha1 "
                    "                AND w.src IS NOT NULL AND w.src<>'') "
                    f"       OR EXISTS (SELECT 1 FROM {c_from} "
                    "                  WHERE c.unit=b.unit AND c.sha1=b.sha1 "
                    "                    AND c.built=1 AND c.asm_block=0 "
                    "                    AND c.path IS NOT NULL AND c.path<>''))"
                    + chain_clause)

        indexed = _sql("w_cand_src w INDEXED BY idx_src_unit_sha_nonempty",
                       "candidate c INDEXED BY idx_cand_unit_sha_path")
        plain = _sql("w_cand_src w", "candidate c")
        try:
            rows = con.execute(indexed)
        except sqlite3.OperationalError:
            rows = con.execute(plain)
        return {r[0] for r in rows}
    except sqlite3.Error:
        return set()


def _units_with_unchained_bag_ok_bodies(con) -> set[str]:
    """#2237: units with an unchained body whose opcode bag can actually match retail.

    Kept as a separate entry point so callers that intentionally price all unchained bodies
    (including the seeders' diagnostic counts) do not have to change their signature.
    """
    return _units_with_unchained_bodies(con, bag_ok=True)


def _ladder_saturated_units(con, streak: int = SATURATED_STREAK) -> set[str]:
    """Units on which the CURRENT chain reproduces the same tuple.

    This is a statement about the experiment, not about the unit.  When the ladder is
    deterministic and nothing in `tools/` has changed, a unit whose last `streak` attempts
    produced an identical (size_equal, multiset_equal, seq_exact, folded_exact) tuple has
    nothing new to try *on the body the chain keeps being handed* - and the ledger owns the
    next experiment: 101,392 size-equal bodies measured and never chained.  So this set is
    used to RANK a pass (unchained-body owners first, see `_units_with_unchained_bodies`),
    never to drop a unit.

    Measured 2026-11-18: five full sweeps of 1,027 units (auto63_231417.._061828) bought 15,
    5, 2 then 1 unit-level seq gains; the four units auto64 then re-selected had each been
    swept 6-7 times at their best-ever tuple (100.00, 90.48, 86.93, 86.22).  A pass over
    untouched units yields ~2.7 % gains (auto63 pass 1: 15/563); a repeat pass over the same
    bodies yields 0.1 % (1/1,027).

    The tool clock is what makes this safe: the classification only holds while the newest
    fixer mtime is OLDER than the oldest attempt in the streak, so touching any fixer
    re-classifies the whole population.
    """
    try:
        newest_fixer = max(_fixer_mtimes().values(), default=0.0)
        rows = con.execute(
            "SELECT unit, ts, size_equal, multiset_equal, seq_exact, folded_exact "
            "FROM candidate WHERE ts IS NOT NULL ORDER BY unit, ts DESC").fetchall()
    except sqlite3.Error:
        return set()
    out: set[str] = set()
    cur_unit = None
    seen: list[tuple] = []
    for unit, ts, se, me, seq, folded in rows:
        if unit != cur_unit:
            cur_unit = unit
            seen = []
        if len(seen) >= streak:
            continue
        seen.append((round(float(seq or 0.0), 2), round(float(folded or 0.0), 2),
                     int(se or 0), int(me or 0), float(ts or 0.0)))
        if len(seen) == streak:
            tuples = {s[:4] for s in seen}
            oldest = min(s[4] for s in seen)
            # Same result every time, and no fixer has been touched since the first of them.
            if len(tuples) == 1 and newest_fixer <= oldest:
                out.add(unit)
    return out


def chronic_repeat_units(con: sqlite3.Connection,
                         streak: int | None = None) -> set[str]:
    """Units whose last N chained waves reproduced the identical best tuple.

    DEFECT #1921.  `_units_with_unchained_bodies` names the largest untried experiment
    the ledger owns, but "never chained" is not the same as "spendable": six consecutive
    waves chained three DIFFERENT source-backed size-equal bodies of main:fn_801BA460
    (auto166_211607, auto166_213101, auto167_220837, auto167_222601, auto168_225857,
    auto169_231122) and every one reproduced 73.58 / size_equal=1 / sha1 42d9784f for
    40-78 CPU-s and zero material gains.  The dominant tuple never moved, so the next
    equivalent body cannot move it either; the unit needs a source edit, not another
    post chain.  cand_search's wall predicates do not tag it, `source_wall_handoff` has
    no row, and `gated_source_walls()` therefore cannot defer it, so selection ranked it
    first on every pass.  auto169_231122 had a gate-filtered unchained pool of exactly
    this one unit and paid 43.1 CPU-s for it.

    Like `_ladder_saturated_units`, this is a statement about the EXPERIMENT while the
    tool clock holds, not about the unit: a new fixer or a moved tuple re-opens it.  The
    corpus-chain waves are read from the partial index `idx_ct_post_corpus`, so the
    guard costs 0.18 s against 3.6 M try rows (2026-11-25).  A unit with no chain rows
    is never classified: a stale candidate row alone is not evidence that the lever
    was spent.
    """
    streak = CHRONIC_REPEAT_WAVES if streak is None else streak
    try:
        cols = _present_columns(con, "candidate_try")
        if not {"unit", "wave", "stage", "strategy"} <= cols:
            return set()
        indexed = con.execute(
            "SELECT 1 FROM sqlite_master WHERE type='index' "
            "AND name='idx_ct_post_corpus'").fetchone()
        t_from = ("candidate_try t INDEXED BY idx_ct_post_corpus" if indexed
                  else "candidate_try t")
        chain_waves: dict[str, set[str]] = {}
        for unit, wave in con.execute(
                "SELECT DISTINCT t.unit, t.wave FROM " + t_from
                + " WHERE t.stage='post' AND t.strategy LIKE 'corpus-chain:%'"):
            chain_waves.setdefault(str(unit), set()).add(str(wave))
        newest_fixer = _newest_fixer_mtime()
        rows = con.execute(
            "SELECT unit, wave, ts, ROUND(COALESCE(seq_exact,-1),2), "
            "COALESCE(size_equal,0), COALESCE(sha1,'') FROM candidate "
            "WHERE ts IS NOT NULL ORDER BY unit, ts DESC").fetchall()
    except sqlite3.Error:
        return set()
    out: set[str] = set()
    cur = None
    seen: list[tuple] = []
    for unit, wave, ts, seq, se, sha in rows:
        if unit != cur:
            cur = unit
            seen = []
        if len(seen) >= streak:
            continue
        seen.append((str(wave), float(seq or 0.0), int(se or 0),
                     str(sha or ""), float(ts or 0.0)))
        if len(seen) == streak:
            tuples = {(s[1], s[2], s[3]) for s in seen}
            oldest = min(s[4] for s in seen)
            waves = {s[0] for s in seen}
            spent = len(waves & chain_waves.get(str(unit), set()))
            if (len(tuples) == 1 and newest_fixer <= oldest
                    and spent >= max(1, streak - 1)):
                out.add(str(unit))
    return out


def stagnant_close_units(con: sqlite3.Connection,
                         streak: int | None = None,
                         min_seq: float = 90.0) -> set[str]:
    """Near-close size/bag-equal cells whose best tuple never moved.

    auto208_094450 selected m0:fn_4_A20 and main:auto_fn_8004DB24_text at
    96.26 / 96.75% with size_equal=1 and multiset_equal=1, re-derived the
    identical sha/score for the third consecutive wave, and spent 934 CPU-s
    for zero gains.  Those cells no longer have a word-level lever: the bag
    and length are right, so the residual is a source/semantic edit.  Defer
    them like other terminal walls until a NEW body tuple arrives.

    Unlike `chronic_repeat_units`, this does not need a corpus-chain `post`
    row: the repeated candidate tuple itself is the evidence, and a changed
    tuple reopens the cell.  It DOES read the same tool clock: a fixer newer than
    the whole streak is knowledge the streak was measured without (2026-12-01).
    """
    streak = CHRONIC_REPEAT_WAVES if streak is None else streak
    newest_fixer = _newest_fixer_mtime()
    try:
        cols = _present_columns(con, "candidate")
        if not {"unit", "wave", "ts", "seq_exact", "size_equal",
                "multiset_equal", "sha1", "installable"} <= cols:
            return set()
        rows = con.execute(
            "SELECT unit, wave, ts, ROUND(COALESCE(seq_exact,-1),2), "
            "COALESCE(size_equal,0), COALESCE(multiset_equal,0), "
            "COALESCE(sha1,''), COALESCE(installable,0) FROM candidate "
            "WHERE ts IS NOT NULL ORDER BY unit, ts DESC").fetchall()
    except sqlite3.Error:
        return set()
    out: set[str] = set()
    cur = None
    seen: list[tuple] = []
    for unit, wave, ts, seq, se, me, sha, installed in rows:
        unit = str(unit)
        if unit != cur:
            cur = unit
            seen = []
        if len(seen) >= streak:
            continue
        seen.append((str(wave), float(seq or 0.0), int(se or 0),
                     int(me or 0), str(sha or ""), int(installed or 0),
                     float(ts or 0.0)))
        if len(seen) == streak:
            tuples = {(s[1], s[2], s[3], s[4]) for s in seen}
            oldest = min(s[6] for s in seen)
            if (len(tuples) == 1 and seen[0][2] == 1 and seen[0][3] == 1
                    and seen[0][1] >= float(min_seq)
                    and newest_fixer <= oldest
                    and not any(s[5] for s in seen)):
                out.add(unit)
    return out


def stagnant_tuple_units(con: sqlite3.Connection,
                         streak: int | None = None) -> dict[str, float]:
    """Any uninstallable cell whose last N waves re-derived the identical tuple.

    auto210_103614 still had three size-unequal cells (main:auto_fn_800C6980_text
    62.32%, main:auto_fn_80107A70_text 66.49%, main:double2hex 38.86%) after the
    bag-source gate: no wall-atlas row, no handoff, and the same seq/size/bag/sha
    in three distinct waves.  Re-sweeping them with unchanged source cannot
    produce a new tuple; they are source-level lane work until the body changes.
    `stagnant_close_units` is the high-value size/bag-equal subset; this is the
    general no-new-information gate, reopened by spendable evidence OR by a fixer newer
    than the whole streak (the tool clock, as in `chronic_repeat_units`).
    """
    streak = CHRONIC_REPEAT_WAVES if streak is None else streak
    newest_fixer = _newest_fixer_mtime()
    need = {"unit", "wave", "ts", "seq_exact", "size_equal", "multiset_equal",
            "sha1", "installable"}
    if not need <= _present_columns(con, "candidate"):
        return {}
    try:
        rows = con.execute(
            "SELECT unit, wave, ts, ROUND(COALESCE(seq_exact,-1),2), "
            "COALESCE(size_equal,0), COALESCE(multiset_equal,0), "
            "COALESCE(sha1,''), COALESCE(installable,0) FROM candidate "
            "WHERE ts IS NOT NULL ORDER BY unit, ts DESC").fetchall()
    except sqlite3.Error:
        return {}
    out: dict[str, float] = {}
    cur = None
    seen: list[tuple] = []
    for unit, wave, ts, seq, se, me, sha, installed in rows:
        unit = str(unit)
        if unit != cur:
            cur = unit
            seen = []
        if len(seen) >= streak:
            continue
        seen.append((str(wave), float(seq or 0.0), int(se or 0), int(me or 0),
                     str(sha or ""), int(installed or 0), float(ts or 0.0)))
        if len(seen) == streak:
            tuples = {(s[1], s[2], s[3], s[4]) for s in seen}
            waves = {s[0] for s in seen}
            oldest = min(s[6] for s in seen)
            if (len(tuples) == 1 and len(waves) >= streak
                    and newest_fixer <= oldest
                    and not any(s[5] for s in seen)):
                out[unit] = seen[0][6]
    return out


def _order_by_probability(con, rows: list[dict]) -> list[dict]:
    """Rank a sweep by the smart loop's P(install) snapshot.

    MEASURED, NOT ASSERTED.  `tools/audit_smart_loop.py` on 30 days of decision rows
    (2-day holdout, 56 first-time installs) puts the size-ascending order at 29,801 CPU-s
    to reach 4 KB of fresh installable bytes, against 6,338 for this order - and at
    32,000 CPU-s the size order has captured 15 installs / 4,380 B against 22 / 11,424.
    That is the largest single lever measured in this audit, and it lives in the factory's
    own sweep rather than in the companion loop.

    The snapshot carries the score.  When it is missing or older than two hours this used to
    return the rows UNCHANGED, i.e. the size-ascending order the paragraph above measures as
    the worst of the three - silently, because `--order p` still looked like it had been
    honoured.  Measured 2026-11-17 (wave factory10d): the snapshot was 3.5 h old, so the
    operator's `--order p` was really `--order size-asc` and the wave opened the ten
    smallest units.  A stale ranking is not evidence, but size is not the only live evidence:
    the body tuple in `best_candidate` is CURRENT and it is the same structure the snapshot
    is built from (19.5 % install for size+multiset equal, 0.43 % for size-equal only).
    Measured 2026-11-24 (wave auto147_132246): body-score-only fallback spent 678.4s wall /
    4507.92 CPU-s / 2090 compiles on 50 zero-cell units while 10 open units owned live 100%
    close cells.  So the fallback is the live body-score order, filtered through the live
    close-cell rank, and it says so out loud.
    """
    try:
        state = {r[0]: (float(r[1] or 0.0), float(r[2] or 0.0))
                 for r in con.execute("SELECT unit, p_install, updated "
                                      "FROM smart_loop_unit_state")}
    except sqlite3.Error:
        state = {}
    stale = True
    if state:
        newest = max(ts for _, ts in state.values())
        stale = time.time() - newest > 2 * 3600
    if stale:
        print("order p: smart-loop snapshot is missing or stale; ranking by the live "
              "body tuple and live close cells instead of size-ascending (the measured "
              "worst order)", flush=True)
        return _order_by_close_from(con, rows, _order_by_body_score(con, rows, "best"))
    return sorted(rows, key=lambda r: (
        -state.get(f"{r['module']}:{r['name']}", (0.0, 0.0))[0], r["text_size"],
        r["name"]))


def _live_close_cell_stats(con, rows: list[dict]) -> dict[str, tuple[int, float]]:
    """Unit -> (UN-MEMOIZED close-cell count, best seq_exact among those cells).

    MEASURED, NOT ASSERTED.  auto136 (2026-11-21) stopped on a 5-wave 0-net streak while 108
    open units still owned 366 live close cells: `--order p` ranked by P(install) with no
    term for owning a cell, so a 50-unit sweep spent only 62 cells and gained +2 over 10
    waves.  Counting cells (auto137) lifted that to +9 gains / 1 loss over 7 waves - 4x the
    yield - with 90-158 close trials per wave.  But auto137 then hit a 4-wave 0-net streak:
    the high-yield cells were consumed first (366 -> 120 live cells; only 3 cells at 100,
    1 at 96, 1 at 95 remain, the rest 70-80).  A pure COUNT rank treats four 75% cells as
    better than one 100% cell, so the neutral tail kept getting swept.  Ranking by the BEST
    live cell's seq_exact first spends the few high-yield cells before the tail; count is the
    tiebreak.  Cell identity and memo check mirror the close stage exactly
    (cand_search.py:3930); no cell is invented and no memoized cell is recounted.
    """
    stats: dict[str, tuple[int, float]] = {}
    try:
        units = {f"{r['module']}:{r['name']}" for r in rows}
        if not units:
            return stats
        # One SQL pass over the ledger finds which of the sweep's units own a qualifying
        # stored body; _closeable_bodies then applies the SAME limit/order the close stage
        # uses, and the memo check mirrors cand_search.py:3930-3935 exactly.
        placeholders = ",".join("?" * len(units))
        owning = {r[0] for r in con.execute(
            "SELECT DISTINCT bm.unit FROM body_measure bm "
            "JOIN w_cand_src w ON w.unit=bm.unit AND w.sha1=bm.sha1 "
            f"WHERE bm.size_equal=1 AND COALESCE(bm.seq_exact,0)>=? "
            f"AND bm.unit IN ({placeholders})",
            [cand_search.CLOSE_MIN_SEQ, *sorted(units)])}
        for unit in sorted(owning):
            n = 0
            best = 0.0
            for hb in cand_search._closeable_bodies(unit):
                sig = "|".join([
                    str(hb.get("sha1") or ""), str(hb.get("compiler") or ""),
                    cand_search.normalise_flags(
                        " ".join(cand_search._flags(hb.get("flags")) or [])),
                    str(hb.get("post") or "")])
                if not cand_search._lever_failure_get(
                        cand_search.lever_failure_key(unit, "close", sig)):
                    n += 1
                    best = max(best, float(hb.get("seq_exact") or 0))
            if n:
                stats[unit] = (n, best)
    except Exception:  # noqa: BLE001 - ranking is a hint; never fail a sweep on it
        pass
    return stats


def _live_close_cell_counts(con, rows: list[dict]) -> dict[str, int]:
    """Count-only view of _live_close_cell_stats, kept for simple callers."""
    return {unit: pair[0] for unit, pair in _live_close_cell_stats(con, rows).items()}


def close_reverify_fallback_units(con: sqlite3.Connection, rows: list[dict],
                                  handed_off: set[str], live: set[str],
                                  blocked: set[str], wall_blocked: set[str],
                                  bag_walls: set[str],
                                  section_walls: set[str] | None = None) -> set[str]:
    """Unspent close cells that survive a dry pass even when the unit is wall-deferred.

    DEFECT #2158 (auto194_031827).  A `close` stage can stop at its 4-cell reverify limit
    and write a SOURCE wall from the cells it did try; the untried cells are still live in
    the ledger.  The source-wall gate then removes the whole unit from the next wave, and
    the dry seeders only price size-equal cells against the incumbent, so they cannot name
    those cells either.  auto194 pass 1 tried two of __init_data's four 100% cells and
    wrote a source-section wall; pass 2 ran ZERO units while two cells stayed live, although
    `close` is the project's highest-yield stage (6.3182 installs/1000s).

    Terminal BAG-source walls stay excluded (#1948 proved no fixer chain changes an
    opcode bag), and so do un-reopened SOURCE-section walls (#2223/auto212_111851: the
    `.init` byte count is set by the source, not by the close stage's fixers).  Other
    non-bag source walls describe only the cells already priced; they are not proof
    about a cell the worker has never packaged.  Memoized and objective-equal cells are
    already removed by _live_close_cell_stats, so this cannot invent work.
    """
    section_walls = set(section_walls or ())
    stats = _live_close_cell_stats(con, rows)
    out = set()
    for unit, (count, _best) in stats.items():
        if not count or unit in handed_off or unit in live or unit in blocked:
            continue
        if unit in section_walls:
            continue
        # Only a SOURCE WALL can hide an untried cell from normal selection.  Outside that
        # gate the existing cooldown/frontier A/B rules stay authoritative; a fallback that
        # fired on any live cell would reopen cooldown-excluded units the ledger says are
        # already spent (test_select_units_reopens_an_old_live_close_cell_without_new_info).
        if unit not in wall_blocked or unit in bag_walls:
            continue
        short = unit.split(":", 1)[-1]
        if short in blocked:
            continue
        out.add(unit)
    return out


def _order_by_close_from(con, rows: list[dict], base: list[dict]) -> list[dict]:
    """Apply the live close-cell rank to an ALREADY-RANKED list.

    auto147_132246 (2026-11-24) swept 50 zero-cell units for 678.4s wall / 4507.92 CPU-s and
    gained nothing while 10 open units held live 100% close cells.  The rank belongs on any
    fallback order, not only on `--order close`; taking `base` keeps this a pure reorder that
    can be reused by the stale `--order p` path without recursing into _order_by_probability.
    """
    stats = _live_close_cell_stats(con, rows)
    if not stats:
        return base
    return sorted(base, key=lambda r: (
        -stats.get(f"{r['module']}:{r['name']}", (0, 0.0))[1],
        -stats.get(f"{r['module']}:{r['name']}", (0, 0.0))[0]))


def _order_by_close(con, rows: list[dict]) -> list[dict]:
    """Rank by best live close-cell seq first, then count, keeping P(install) last.

    A stable sort over the P(install) order means units with equal (best, count) keep their
    measured P(install) position, and units with no live cell are still in the sweep - they
    need the lift/repair levers too.  Only the ORDER changes; no unit is dropped and no cell
    is fabricated.
    """
    return _order_by_close_from(con, rows, _order_by_probability(con, rows))


def _stop_forkserver(wave: str | None = None) -> None:
    """Kill THIS process's forkserver.  A wave that ends must not leave it running.

    DEFECT #980: every finished wave left its forkserver alive with ~6 worker children.
    259 of them were alive at once (oldest 16 h), each holding the project database open,
    which is what made `begin immediate` time out for every other writer - including the
    MCP tools that record findings.  `ProcessPoolExecutor` shuts its WORKERS down; the
    forkserver is a separate process that only dies with `_stop()` or with the parent.
    """
    try:
        from multiprocessing import forkserver  # noqa: PLC0415
        srv = getattr(forkserver, "_forkserver", None)
        if srv is not None:
            srv._stop()
    except Exception:  # noqa: BLE001 - cleanup must never fail a wave
        pass
    # The singleton stop is not sufficient on this box: the workers' server survived it
    # (verified: a finished wave still had its forkserver processes).  Sweep /proc for any
    # forkserver carrying THIS wave's command line and terminate it.  Bounded to our own
    # wave, so a concurrent pass is never touched.
    if not wave:
        return
    try:
        import os as _os  # noqa: PLC0415
        import signal as _sig  # noqa: PLC0415
        for pid in _os.listdir("/proc"):
            if not pid.isdigit():
                continue
            try:
                with open(f"/proc/{pid}/cmdline", "rb") as fh:
                    cmd = fh.read().replace(b"\0", b" ").decode("utf-8", "replace")
            except OSError:
                continue
            # Match the forkserver's own bootstrap line, not the phrase: a shell running
            # `ps | grep multiprocessing.forkserver` is not a forkserver, and an earlier
            # version of this sweep SIGKILLed a test wrapper that mentioned both strings.
            if "from multiprocessing.forkserver import main" not in cmd:
                continue
            if f"--wave {wave}" not in cmd:
                continue
            # SIGTERM is ignored by the forkserver main; SIGKILL is required, and it is
            # safe because the match is exact on this wave's command line.
            try:
                _os.kill(int(pid), _sig.SIGKILL)
            except OSError:
                pass
    except Exception:  # noqa: BLE001
        pass


# DEFECT #1933.  auto175 pass 1 gained a material improvement and 2 source-wall handoffs;
# pass 2 then selected ZERO units.  The gate-filtered pool was not empty - 209 units were
# deferred by `source_wall_handoff` and 199 of the 236 units owning an unchained body were
# behind one of those walls - but every lever the ladder could spend was either claimed,
# handed off, cooled, or the same tuple it had already spent.  Re-ranking that pool cannot
# help: the factory's only source-editing stage is disabled, so a "bag source rewrite"
# handoff is not a lever this worker can spend (the user's rule: never rank a unit whose
# advertised lever the worker cannot spend).  The repair is to CREATE a spendable lever on
# a dry/starved pass rather than stop: `body_try_piece` maps each residual word to the
# source line that owns it and pulls a replacement line from the matched-body corpus;
# `experiment` measures those edits and publishes any better body.  The published row has
# a new sha1 and a newer `body_measure` timestamp, which both gives the next wave an
# unchained body and re-opens the wall through `gated_source_walls()`.
# DEFECT #2160 (auto195_034751): a three-unit budget spent entirely on age-only cells
# cannot create a lever when those cells own no donor line, even while 161 wall-deferred
# units own size-equal donor bodies.  Raise the unit budget and interleave the two sources
# below; the per-unit memo keeps a terminal verdict from being recompiled next pass.
PIECE_SEED_MAX_UNITS = max(3, int(os.environ.get("SFA_PIECE_SEED_MAX_UNITS", "8")))
# DEFECT #2257 (auto249_113537): the forced whole-corpus pass is the only sweep that meets
# the entire wall population at once, and its seed lever was still priced as an everyday
# top-up.  Measured on the live DB: 763 gated source walls, 730 pass the buildable-incumbent
# preflight and the piece corpus order, the stored seeder can price 1, and the piece seeder
# attempts PIECE_SEED_MAX_UNITS=8 per forced pass - 1.1% of the pool.  The lever is real: the
# 10 wall cells a piece seed ever published reached best seq 54.3-92.5 and four now own a
# size-equal body, i.e. the published body is what lets the ladder climb at all; the whole
# history is 13 published bodies / 150 seeder calls (8.7%).  A forced pass therefore buys
# FORCED_PIECE_SEED_MAX_UNITS attempts (~3 new near-miss walls at ~7 CPU-s per trial).
FORCED_PIECE_SEED_MAX_UNITS = max(
    PIECE_SEED_MAX_UNITS, int(os.environ.get("SFA_FORCED_PIECE_SEED_MAX_UNITS", "32")))


def _piece_seed_budget(force_seed: bool) -> int:
    """Attempts the piece seeder may spend: the big budget only on a forced wall pass."""
    return FORCED_PIECE_SEED_MAX_UNITS if force_seed else PIECE_SEED_MAX_UNITS
# DEFECT #2245: the seeder memoised the WHOLE trial SET, so a terminal verdict named four
# donors and sealed the unit.  mb10a:fn_18_28C0 owns 221 identifier-compatible corpus donors
# and main:auto_03_8001EBF4_text owns 107, but the old selector only ever built 4 trials and
# never advanced: the next pass rebuilt the same four (same slot lines, same label indices)
# and hit its own memo.  Every trial is an INDEPENDENT single-line edit, so the verdict
# belongs to the donor, not to the set it travelled in.  Price donors one at a time and let
# the next pass take the next untried donors in rank order.
PIECE_SEED_MAX_TRIALS = max(1, int(os.environ.get("SFA_PIECE_SEED_MAX_TRIALS", "4")))
# DEFECT #2165: tier 1 is the proven size-equal donor set.  On terminal bag/source walls it
# is often empty while the same unit owns near-exact bodies with the same source shape.
# `PIECE_TIER2_MAX_BODIES` bounds how many donor bodies that second tier is read from.
PIECE_TIER2_MAX_BODIES = max(3, int(os.environ.get("SFA_PIECE_TIER2_MAX_BODIES", "12")))
# DEFECT #2225: tier 1/2 are both same-unit pools.  On a terminal bag/source wall those
# pools are often entirely memoized while the cross-unit `body_piece` corpus still knows a
# line that emits retail's differing word.  Tier 3 is priced under its own label and donor
# signature, so a terminal verdict cannot hide a genuinely new donor.
PIECE_CORPUS_MAX_LINES = max(2000, int(os.environ.get("SFA_PIECE_CORPUS_MAX_LINES", "12000")))
# DEFECT #2262 (auto249_161932): the piece seeder's ranking is corpus-overlap first and
# sequence only as a tiebreak, so a 14.74 % / 51-residual-block body with familiar lines
# outranked bodies at 92 % that one donor line can actually close.  A single-line donor edit
# moves a handful of instructions; below this band the plan cannot approach the close gate
# no matter which line it replaces.  These units are DEMOTED, never dropped - a pass whose
# whole pool is below the band still prices them (the lever must stay reachable), but a pass
# with any closer unit spends its budget there first.
PIECE_SEED_MIN_SEQ = float(os.environ.get("SFA_PIECE_SEED_MIN_SEQ", "45"))
PIECE_SEED_HOPELESS_BLOCKS = max(
    1, int(os.environ.get("SFA_PIECE_SEED_HOPELESS_BLOCKS", "40")))


def _interleave_seed_units(*sequences: list[str]) -> list[str]:
    """Round-robin seed candidates so a small budget sees every source class.

    DEFECT #2160: `age_deferred + wall` put 50 age-only cells ahead of 204 source-wall
    cells; a three-unit piece budget therefore never reached a wall unit with a donor
    body.  The withheld/selected cells stay first (defect #1951); this orders only the
    tail that competes for the same limited budget.
    """
    out: list[str] = []
    seen: set[str] = set()
    longest = max((len(s) for s in sequences), default=0)
    for index in range(longest):
        for seq in sequences:
            if index >= len(seq):
                continue
            unit = str(seq[index])
            if unit in seen:
                continue
            seen.add(unit)
            out.append(unit)
    return out


def _wall_seed_order(con: sqlite3.Connection,
                     wall_blocked: set[str]) -> list[str]:
    """Nearest-to-install first: a wall at 92 % is worth a source-line trial before 61 %."""
    if not wall_blocked:
        return []
    try:
        rows = con.execute(
            "SELECT unit, wall_class, COALESCE(residual_blocks,0) AS rb, "
            "COALESCE(seq_exact,0) AS se FROM source_wall_handoff "
            "WHERE ts IS NOT NULL "
            "ORDER BY (wall_class='bag-source' AND COALESCE(residual_blocks,0)>0) DESC, "
            "CAST(se AS REAL) DESC, ts DESC").fetchall()
    except sqlite3.Error:
        return sorted(wall_blocked)
    # A section-size wall has no residual WORD for a donor line to fix: main:__init_data
    # was the highest-seq wall in auto175 but `analyse()` found residual_words=0.  Try
    # opcode-bag walls first; other wall classes remain a fallback, never a hard drop.
    ordered = [str(u) for u, cls, rb, _ in rows
               if str(u) in wall_blocked and cls == "bag-source" and int(rb or 0) > 0]
    seen = set(ordered)
    ordered.extend(str(u) for u, _, _, _ in rows
                   if str(u) in wall_blocked and str(u) not in seen)
    seen = set(ordered)
    ordered.extend(sorted(u for u in wall_blocked if u not in seen))
    return ordered


def _seal_analysis_evidence(con: sqlite3.Connection, unit: str) -> None:
    """Declare this pass's own `-g` analysis measurements accounted for at the wall.

    `body_try_piece.analyse()` compiles through `handlers.lanes.prepare_candidate`, which
    writes a `body_measure` row for the INCUMBENT body.  That is not a lever: it is the
    same sha1 the wall was recorded from.  Without sealing it, `gated_source_walls()`
    reopens the wall on the next pass and the factory re-sweeps a tuple it already spent
    (the auto122/#1912 failure this gate exists to prevent).  Only the newest local
    body_measure timestamp is folded in; a later lane finding still reopens the wall.
    """
    try:
        row = con.execute("SELECT MAX(ts) FROM body_measure WHERE unit=?",
                          (unit,)).fetchone()
        newest = float(row[0] or 0.0) if row and row[0] else 0.0
        if newest:
            con.execute(
                "UPDATE source_wall_handoff SET ts=? WHERE unit=? AND ts<?",
                (newest, unit, newest))
            con.commit()
    except sqlite3.Error:
        pass  # a minimal schema has no handoff table; the gate is advisory there


_PIECE_IDENT = re.compile(r"\b[A-Za-z_]\w*\b")
_PIECE_KEYWORDS = {"if", "else", "for", "while", "switch", "case", "default",
                   "do", "return", "break", "continue", "goto", "sizeof"}


def _compatible_piece_donor(base_text: str, base_line: str, donor: str) -> bool:
    """Whether a donor line can replace a base line without inventing identifiers.

    auto176_025339-piece spent eight compiles on eight donor lines that all failed to
    build: `res = fn_801DA92C(p, len)` replaced a line that names `var_f1_2`,
    `fn_801FF870`, `var_r26` and `lbl_8038B568`, so `res`, `p` and `len` were undeclared.
    A donor line from another body of the SAME unit is only transplantable when every
    identifier it names already exists in the base body and when it is the same kind of
    statement (a statement for a statement, a control header for a control header).  A
    bare brace is never a replacement: it changes block structure, not an opcode.
    """
    d = str(donor or "").strip()
    b = str(base_line or "").strip()
    if not d or not b or d == b:
        return False
    if d in ("{", "}", "{;", "};") or d.endswith(("//", "/*")):
        return False
    if not d.endswith((";", "{")) or not b.endswith((";", "{")):
        return False
    if d.endswith("{") != b.endswith("{"):
        return False
    return (set(_PIECE_IDENT.findall(d)) - _PIECE_KEYWORDS
            <= set(_PIECE_IDENT.findall(base_text)))


def _size_equal_donor_lines(con: sqlite3.Connection, unit: str,
                            base_sha: str, limit: int = 12) -> set[str]:
    """Source lines from measured SIZE-EQUAL bodies of the same unit.

    auto176_025339-piece's compatible donors built, but all four moved a size-equal
    94.22 % incumbent to size-unequal 52 % bodies, so `experiment` correctly refused to
    publish them.  A line borrowed from a body that already matched retail's section size
    is the only donor that can plausibly preserve that invariant; this set is the
    provenance filter for the seeder, not a new scoring rule.
    """
    try:
        rows = con.execute(
            """SELECT w.src FROM w_cand_src w
               JOIN body_measure m ON m.unit=w.unit AND m.sha1=w.sha1
               WHERE w.unit=? AND w.sha1<>? AND COALESCE(m.size_equal,0)=1
                 AND COALESCE(m.seq_exact,0)>=60 AND w.src IS NOT NULL AND w.src<>''
               GROUP BY w.sha1
               ORDER BY MAX(m.seq_exact) DESC LIMIT ?""",
            (unit, base_sha, limit)).fetchall()
    except sqlite3.Error:
        return set()
    out: set[str] = set()
    for (src,) in rows:
        out.update(line.strip() for line in str(src or "").splitlines()
                   if line.strip())
    return out


def _piece_line_count(src: str) -> int:
    """Non-empty source lines, the same unit `_size_equal_donor_lines` emits."""
    return sum(1 for line in str(src or "").splitlines() if line.strip())


def _tier2_donor_lines(con: sqlite3.Connection, unit: str, base_sha: str,
                       base_lines: int, limit: int = PIECE_TIER2_MAX_BODIES) -> set[str]:
    """Lines from same-unit, near-exact bodies with the SAME source line count.

    DEFECT #2165 (auto199_123648, 2026-11-29): tier 1 only admits donor lines from measured
    size-equal bodies.  diag_2163 found 891 identifier-compatible corpus variants across 40
    slots but only 46 in that tier, with 845 excluded across 39 units.  On a terminal
    bag/source wall no fixer chain changes an opcode bag, so those excluded lines are the
    last mechanical lever.  A donor body that is near-exact AND has the same source shape is
    the tightest safe second tier: it cannot silently change the statement count, and
    `experiment` still refuses any line that regresses the incumbent.
    """
    if not base_lines:
        return set()
    try:
        rows = con.execute(
            """SELECT w.src FROM w_cand_src w
               JOIN body_measure m ON m.unit=w.unit AND m.sha1=w.sha1
               WHERE w.unit=? AND w.sha1<>? AND COALESCE(m.size_equal,0)=0
                 AND COALESCE(m.seq_exact,0)>=90 AND w.src IS NOT NULL AND w.src<>''
               GROUP BY w.sha1
               ORDER BY MAX(m.seq_exact) DESC, w.sha1 LIMIT ?""",
            (unit, base_sha, int(limit))).fetchall()
    except sqlite3.Error:
        return set()
    out: set[str] = set()
    for (src,) in rows:
        text = str(src or "")
        if _piece_line_count(text) != base_lines:
            continue
        out.update(line.strip() for line in text.splitlines() if line.strip())
    return out


def _corpus_donor_lines(con: sqlite3.Connection, lang: str = "") -> set[str]:
    """Statement lines known to emit a retail word somewhere in the project corpus.

    DEFECT #2225 (auto214_120319): after the #2224 wall gate, seven of eight piece seed
    slots were memoized terminal verdicts from the same-unit pools.  `body_piece` is the
    independent evidence store: each row is a source line observed to produce one retail
    instruction word in a measured body.  This helper returns the distinguishable lines
    only; `_compatible_piece_donor()` still rejects any line whose identifiers or
    statement kind cannot be transplanted, and `experiment()` still refuses a regression.
    """
    cols = _present_columns(con, "body_piece")
    if not cols:
        return set()
    clauses = ["text IS NOT NULL", "text<>''"]
    params: list = []
    if "kind" in cols:
        clauses.append("kind='body'")
    if "lang" in cols and lang:
        clauses.append("(lang=? OR lang='')")
        params.append(lang)
    order = "MAX(ts) DESC" if "ts" in cols else "text"
    try:
        rows = con.execute(
            "SELECT text FROM body_piece WHERE " + " AND ".join(clauses) +
            " GROUP BY text ORDER BY " + order + " LIMIT ?",
            tuple(params) + (PIECE_CORPUS_MAX_LINES,)).fetchall()
    except sqlite3.Error:
        return set()
    return {str(r[0]).strip() for r in rows if str(r[0] or "").strip()}


def _piece_corpus_seed_order(con: sqlite3.Connection, units: list[str]) -> list[str]:
    """Rank dry piece-seed units by incumbent lines the project corpus can donate.

    DEFECT #2226 (auto215_121723): the piece seeder inherits the stored-cell order, so all
    eight slots went to high-seq terminal-bag cells while the seed pool already contained
    units whose incumbents had 168-304 lines present in `body_piece`.  Ranking by that cheap
    overlap puts the corpus tier where a donor line exists; the seeder still applies the
    identifier/statement compatibility gate, the incumbent recipe and the ledger regression
    gate, so this only changes which cells are priced first on a dry pass.
    """
    if not units:
        return []
    try:
        import body_try_piece as BTP  # noqa: PLC0415 - optional lever generator
    except Exception:  # noqa: BLE001 - a missing tool must not stop selection
        return list(units)
    cols = _present_columns(con, "best_candidate")
    if "path" not in cols:
        return list(units)
    seq_expr = "b.seq_exact" if "seq_exact" in cols else "0.0"
    blocks_expr = "b.residual_blocks" if "residual_blocks" in cols else "NULL"
    size_expr = "b.size_equal" if "size_equal" in cols else "0"
    suffix = getattr(BTP, "_suffix", None)
    corpus_cache: dict[str, set[str]] = {}
    ranked: list[tuple[int, int, int, float, str]] = []
    try:
        for unit in units:
            # DEFECT #2259: rank from the body compiled into `path`, not from the 40 KB
            # `w_cand_src` blob.  The blob is the durable copy (a scratch path can be
            # rewritten or deleted) so it stays as the fallback, but reading it for every
            # unit in the pool cost ~0.15 s/unit on top of the view's sort - and this loop
            # ranks the WHOLE pool to spend 32 seed slots.
            row = con.execute(
                "SELECT b.path," + seq_expr + ",b.sha1," + blocks_expr + "," + size_expr +
                " FROM best_candidate b WHERE b.unit=? LIMIT 1", (unit,)).fetchone()
            text = ""
            seq = 0.0
            blocks = None
            size_equal = 0
            if row is not None:
                path = str(row[0] or "")
                if path:
                    body = Path(path)
                    if not body.is_absolute():
                        body = ROOT / body
                    if body.is_file():
                        try:
                            text = body.read_text(errors="replace")
                        except OSError:
                            text = ""
                if not text and row[2]:
                    blob = con.execute(
                        "SELECT src FROM w_cand_src WHERE unit=? AND sha1=? LIMIT 1",
                        (unit, str(row[2]))).fetchone()
                    text = str(blob[0] or "") if blob is not None else ""
                try:
                    seq = float(row[1] or 0.0)
                except (TypeError, ValueError):
                    seq = 0.0
                blocks = row[3]
                size_equal = int(row[4] or 0)
            lang = str(suffix(text) or "") if suffix else ""
            if lang not in corpus_cache:
                corpus_cache[lang] = _corpus_donor_lines(con, lang)
            corpus = corpus_cache[lang]
            score = 0
            for line in text.splitlines():
                stripped = line.strip()
                if stripped and stripped in corpus:
                    score += 1
            # DEFECT #2245: a `tu_*` row is a JOIN of many member functions, so its body is
            # large and a single-line donor edit is measured over every member at once.  It
            # also scores highest on raw line overlap, which is why four of eight piece slots
            # in auto248_171143 went to TUs that published nothing.  They are legitimate
            # cells, so demote rather than drop them: the small per-unit donors go first.
            is_tu = 1 if str(unit).partition(":")[2].startswith("tu_") else 0
            # #2262: a one-line donor edit cannot carry a body this far from close.  Demote,
            # never drop, so a pool made only of these still seeds something.
            hopeless = 0
            if not size_equal and seq < PIECE_SEED_MIN_SEQ:
                if blocks is None or int(blocks or 0) >= PIECE_SEED_HOPELESS_BLOCKS:
                    hopeless = 1
            ranked.append((is_tu, hopeless, -score, seq, unit))
    except Exception:  # noqa: BLE001 - ranking is advisory; keep the old order
        return list(units)
    return [unit for _is_tu, _hopeless, _neg_score, _seq, unit in sorted(ranked)]


# DEFECT #1954: `handlers.candidate.experiment()` has no memo.  Once #1953 admitted the
# equal-bag seq=100 cells, auto185_072950 priced stored:098d02ec / stored:675885bb and got
# the SAME terminal `extab: contents differ; symbol .text in .text metadata differs` that
# auto181_050151 / auto174_012304 already got from the packaging tail.  Counting seeder
# sub-waves as lever spends without a memo would recompile those cells on every dry pass
# forever and never advance to the other 800 open units.  Key on the incumbent body, the
# exact cell recipe (or the exact donor-line labels) and cand_search's post-chain epoch, so
# a NEW body or a toolchain change reopens the cell but an unchanged verdict does not.
SEEDER_MEMO_LEVER = "seeder"


def _seeder_memo_key(unit: str, sig: str) -> str:
    return cand_search.lever_failure_key(unit, SEEDER_MEMO_LEVER, sig)


def _seeder_memo_get(con: sqlite3.Connection, key: str) -> bool:
    try:
        return con.execute("SELECT 1 FROM seeder_failure_memo WHERE key=?",
                           (key,)).fetchone() is not None
    except sqlite3.Error:
        return False


def _seeder_memo_put(con: sqlite3.Connection, key: str, unit: str,
                     sig: str, detail: str) -> None:
    try:
        con.execute("CREATE TABLE IF NOT EXISTS seeder_failure_memo ("
                    "key TEXT PRIMARY KEY, unit TEXT, seed TEXT, sig TEXT, "
                    "ts REAL, detail TEXT)")
        con.execute("INSERT OR REPLACE INTO seeder_failure_memo VALUES (?,?,?,?,?,?)",
                    (key, unit, SEEDER_MEMO_LEVER, sig, time.time(), str(detail)[:240]))
        con.commit()
    except sqlite3.Error:
        pass


_PIECE_TIER_LABEL = {1: "piece", 2: "piece2", 3: "piece3"}


def _piece_trial_ranking(slots: list[dict], base_text: str,
                         size_lines: set[str], tier2_lines: set[str],
                         corpus_lines: set[str]) -> list[dict]:
    """Every compatible (slot line, donor line) edit, ranked by tier then words fixed.

    DEFECT #2245 (auto248_171143, 2026-12-01): the old builder appended donors slot by
    slot and stopped at `PIECE_SEED_MAX_TRIALS`, so only the FIRST one or two plan slots
    were ever priced.  On mb10a:fn_18_28C0 that meant 4 of 221 compatible corpus donors;
    the rest could not be reached by any later pass because the memo key was the label
    list of those same four.  Rank the whole plan instead: tier 1 (proven size-equal
    bodies) before tier 2 (near-exact, same source shape) before tier 3 (cross-unit
    corpus), and inside a tier the donor that repairs the most differing words first.
    """
    out: list[dict] = []
    # `glob_plan` records ONE hex-offset string per variant, so `len(slot["words"][i])` is
    # the width of an address, not a count of repaired words.  A donor line's real strength
    # is how many DISTINCT residual words it is recalled for across the plan: a line the
    # corpus maps to three differing offsets is stronger evidence than one mapped to one.
    answered: dict[str, set[str]] = {}
    for slot in slots or []:
        variants = slot.get("variants") or []
        words = slot.get("words") or []
        for i, variant in enumerate(variants):
            rep = str(variant).strip()
            if not rep:
                continue
            offset = str(words[i]).strip() if i < len(words) else str(i)
            answered.setdefault(rep, set()).add(offset)
    seen: set[tuple] = set()
    for slot in slots or []:
        base_line = str(slot.get("text") or "").strip()
        if not base_line or base_text.count(base_line) != 1:
            continue  # `experiment` requires the find text to occur exactly once
        try:
            line_no = int(slot.get("line") or 0)
        except (TypeError, ValueError):
            line_no = 0
        for i, variant in enumerate(slot.get("variants") or []):
            rep = str(variant).strip()
            if not _compatible_piece_donor(base_text, base_line, rep):
                continue
            if rep in size_lines:
                tier = 1
            elif rep in tier2_lines:
                tier = 2
            elif rep in corpus_lines:
                tier = 3
            else:
                continue
            # A donor is identified by the EDIT it makes: the slot line it replaces, the
            # replacement text, and which proven pool it came from.  The digest is what
            # makes a refreshed corpus reopen a unit the old donor set sealed.
            digest = hashlib.sha1(rep.encode()).hexdigest()[:16]
            key = (tier, line_no, digest)
            if key in seen:
                continue
            seen.add(key)
            out.append({"tier": tier, "fixed": len(answered.get(rep) or (rep,)),
                        "line": line_no, "find": base_line, "replace": rep,
                        "sig": f"donor:{tier}:{line_no}:{digest}"})
    out.sort(key=lambda c: (c["tier"], -c["fixed"], c["line"], c["sig"]))
    counters = {1: 0, 2: 0, 3: 0}
    for cand in out:
        tier = cand["tier"]
        cand["label"] = f"{_PIECE_TIER_LABEL[tier]}:{cand['line']}:{counters[tier]}"
        counters[tier] += 1
    return out


def _piece_tried_donors(con: sqlite3.Connection, unit: str,
                        base_sha: str) -> set[str]:
    """Donor signatures already measured terminal on THIS incumbent body.

    The key includes the base sha1, so a published or adopted body starts a fresh donor
    set, and the signature includes the donor text digest, so a refreshed corpus reopens
    the unit without any operator action.  Legacy set-level seeder memos (sig without
    `donor:`) are intentionally NOT consulted: they name label lists, not donors, so they
    cannot say which single-line edit was actually priced.  A bounded one-time re-price of
    at most `PIECE_SEED_MAX_TRIALS` donors per unit is the price of moving to the right
    granularity.
    """
    prefix = f"{base_sha}|"
    try:
        rows = con.execute(
            "SELECT sig FROM seeder_failure_memo WHERE unit=? AND seed=?",
            (unit, SEEDER_MEMO_LEVER)).fetchall()
    except sqlite3.Error:
        return set()
    return {str(sig or "")[len(prefix):] for (sig,) in rows
            if str(sig or "").startswith(prefix)}


def _piece_donor_memo(con: sqlite3.Connection, unit: str, base_sha: str,
                      donor_sig: str, detail: str) -> None:
    sig = f"{base_sha}|{donor_sig}"
    _seeder_memo_put(con, _seeder_memo_key(unit, sig), unit, sig, detail)
  # a memo write must never fail a seeder pass


def _seeder_verdict(result: dict) -> str:
    """The terminal verdict of a seeder experiment, for the memo's detail column."""
    for row in (result.get("rows") or []):
        text = "; ".join(str(x) for x in (row.get("not_installable") or [])[:2]).strip()
        if text:
            return text
    return ""


# DEFECT #2267 (auto252_075814, 2026-12-04): a per-DONOR memo is not enough when the
# blocker is a section/source fact that no single-line donor can change.  main:fn_800ACF04
# paid 80 tier-3 donor trials across 19 waves (5,935.1 CPU-s); 61 of them returned the
# byte-identical verdict `.data: candidate 84 B, not in retail [SOURCE: needs a source
# change whatever .text does]`.  Because each wave marked only its four donors terminal,
# the next wave advanced to the next four donors and paid ~150-250 CPU-s each again.  The
# wave in question spent 641.5 of its 1,154.3 CPU-s (55.6%) on that one unit and published
# nothing.  A section/source blocker repeated on the SAME base body is unit-level: seal the
# base until a published/adopted body changes its sha1.  A donor-dependent verdict (e.g.
# `.text: candidate 3716 B` vs `3712 B`) must NOT seal, because another donor can move it.
_PIECE_SECTION_SOURCE = re.compile(r"^\.([A-Za-z0-9_]+):.*\[SOURCE:", re.I)


def _piece_terminal_detail(con: sqlite3.Connection, unit: str, base_sha: str,
                           minimum: int = 2) -> str:
    """A section/source blocker repeated on this exact base body, or "".

    The donor memo already keys on `base sha1|donor sig`; grouping its rows by their
    FIRST blocker makes the donor-independent ones visible without another compile.  Two
    identical observations are required so one donor's unique side effect cannot seal the
    unit.  The text must name a section and a `[SOURCE:` fix, which is precisely the class
    a one-line .text donor cannot repair.
    """
    if not base_sha:
        return ""
    prefix = f"{base_sha}|"
    try:
        rows = con.execute(
            "SELECT sig, detail FROM seeder_failure_memo WHERE unit=? AND seed=?",
            (unit, SEEDER_MEMO_LEVER)).fetchall()
    except sqlite3.Error:
        return ""
    counts: dict[str, int] = {}
    for sig, detail in rows:
        if not str(sig or "").startswith(prefix):
            continue
        first = str(detail or "").split(";", 1)[0].strip()
        if not _PIECE_SECTION_SOURCE.match(first):
            continue
        counts[first] = counts.get(first, 0) + 1
    for detail, seen in counts.items():
        if seen >= minimum:
            return detail
    return ""


def _seedable_units(con: sqlite3.Connection, units: list[str]) -> list[str]:
    """Drop seed candidates whose incumbent best body was never built.

    DEFECT #2133.  auto189_183302 stopped dry after spending its whole seed budget on
    m4:fn_8_16BE0 / fn_8_31388 / fn_8_3B7DC: their `best_candidate` rows were recorded
    with `built=0` and `seq_exact=0`, so `body_try_piece.analyse()` answered "base does
    not compile" on all three, and `stored_cell_lever_seed` published nothing for six
    more of the same kind.  Both seeders price a cell FROM the incumbent body; when
    that body never built there is no experiment to spend, so skip those units before
    the budget is paid and let the next buildable unit take the first slots.  A minimal
    schema without `built`/`seq_exact` keeps the original behaviour.
    """
    cols = _present_columns(con, "best_candidate")
    exprs: list[str] = []
    names: list[str] = []
    if "built" in cols:
        exprs.append("COALESCE(built,0)")
        names.append("b")
    if "asm_block" in cols:
        exprs.append("COALESCE(asm_block,0)")
        names.append("ab")
    if "seq_exact" in cols:
        exprs.append("seq_exact")
        names.append("se")
    if "path" in cols:
        exprs.append("path")
        names.append("p")
    # DEFECT #2245: `BTP.analyse` only reads `best_candidate`, so a unit that is not in the
    # census (a renamed/merged symbol, e.g. main:fn_801F2A4C) raises "unknown unit" after
    # the seeder has already paid `experiment`'s bookkeeping.  Those rows are 46 of the
    # `best_candidate` population; drop them at preflight instead of spending a slot.
    have_census = bool(_present_columns(con, "unit"))
    if not exprs and not have_census:
        return list(units)
    sql = ("SELECT " + (", ".join(exprs) or "NULL")
           + " FROM best_candidate WHERE unit=? LIMIT 1")
    keep: list[str] = []
    for unit in units:
        if have_census:
            try:
                if not con.execute(
                        "SELECT 1 FROM unit WHERE module||':'||name=? LIMIT 1",
                        (unit,)).fetchone():
                    continue
            except sqlite3.Error:
                pass
        if not exprs:
            keep.append(unit)
            continue
        try:
            row = con.execute(sql, (unit,)).fetchone()
        except sqlite3.Error:
            keep.append(unit)  # no ledger row: let the seeder report the reason
            continue
        if row is None:
            continue  # no incumbent body: `BTP.analyse` has nothing to edit
        vals = dict(zip(names, row))
        if "b" in vals and not int(vals["b"] or 0):
            continue
        if "ab" in vals and int(vals["ab"] or 0):
            continue
        if "se" in vals and (vals["se"] is None or float(vals["se"]) <= 0):
            continue
        if "p" in vals and not str(vals["p"] or "").strip():
            continue
        keep.append(unit)
    return keep


def piece_lever_seed(con: sqlite3.Connection, units: list[str], wave: str,
                     log: bool = True) -> list[str]:
    """Spend a dry pass on source-line donors; return units with a newly published body.

    Every failure is data, never a fatal selection error: the corpus may not know a word,
    a donor line may not compile in the target dialect, and neither tool is guaranteed to
    be importable in a minimal test schema.  A unit is reported only when `experiment`
    actually published a measured body, so a "seed" row is always a new spendable lever,
    never a re-measurement of the incumbent tuple.

    The CALLER owns the budget: every unit in `units` is priced.  A forced whole-corpus
    pass slices its pool to FORCED_PIECE_SEED_MAX_UNITS (#2257); every other pass slices to
    PIECE_SEED_MAX_UNITS.  The old internal clamp to PIECE_SEED_MAX_UNITS made a raised
    caller budget unspendable.
    """
    if not units:
        return []
    try:
        import body_try_piece as BTP  # noqa: PLC0415 - optional lever generator
        from handlers.candidate import experiment as _experiment  # noqa: PLC0415
    except Exception as exc:  # noqa: BLE001 - a missing tool must not stop selection
        if log:
            print(json.dumps({"kind": "piece_lever_seed", "wave": str(wave or ""),
                              "error": f"{type(exc).__name__}: {exc}"[:200]}), flush=True)
        return []
    published: list[str] = []
    attempts: list[dict] = []
    for unit in units:
        ok = False
        try:
            # DEFECT #1944.  auto177_031107 spent 8 seeder trials / 6 builds measuring donor
            # edits under the UNIT DEFAULT recipe while the incumbent was measured under its
            # own tuple.  m8:fn_11_3EDB4 owns a size-equal 92.5 % GC/1.3 body, but the seeder
            # reported 1520/1452/1596 B against retail's 1600 B and 60-69.5 % sequence.  Size
            # equality belongs to the recipe, so price every trial with the exact incumbent
            # compiler/flags/post/suffix before deciding that a donor line regressed.
            #
            # Read the incumbent recipe BEFORE `analyse()`: the #2267 section/source seal is
            # keyed on this body, and a sealed unit must not pay `analyse()`'s compile either.
            try:
                brow = con.execute(
                    "SELECT sha1, compiler, flags, post, suffix FROM best_candidate "
                    "WHERE unit=?", (unit,)).fetchone()
                base_sha = str(brow[0] or "") if brow else ""
                base_compiler = str(brow[1] or "") if brow else ""
                base_flags = brow[2] if brow else None
                if isinstance(base_flags, str):
                    try:
                        base_flags = json.loads(base_flags)
                    except (TypeError, ValueError):
                        base_flags = []
                base_flags = list(base_flags or [])
                base_post = str(brow[3] or "") if brow else ""
                base_suffix = str(brow[4] or "") if brow else ""
            except sqlite3.Error:
                base_sha = ""
                base_compiler = ""
                base_flags = []
                base_post = ""
                base_suffix = ""
            sealed = _piece_terminal_detail(con, unit, base_sha)
            if sealed:
                attempts.append({"unit": unit, "sealed": sealed[:160]})
                continue
            plan = BTP.analyse(unit)
            if plan.get("error"):
                attempts.append({"unit": unit, "error": str(plan["error"])[:160]})
                continue
            trials: list[dict] = []
            base_path = str(plan.get("base") or "")
            base_text = (Path(base_path).read_text(errors="replace")
                         if base_path and Path(base_path).is_file() else "")
            size_lines = _size_equal_donor_lines(con, unit, base_sha)
            tier2_lines = _tier2_donor_lines(
                con, unit, base_sha, _piece_line_count(base_text))
            _suffix = getattr(BTP, "_suffix", None)
            corpus_lang = str(_suffix(base_text) or "") if _suffix else ""
            corpus_lines = _corpus_donor_lines(con, corpus_lang)
            ranking = _piece_trial_ranking(BTP.glob_plan(unit, plan) or [], base_text,
                                           size_lines, tier2_lines, corpus_lines)
            if not ranking:
                attempts.append({"unit": unit, "error": "no compatible donor line"})
                continue
            tried = _piece_tried_donors(con, unit, base_sha)
            untried = [c for c in ranking if c["sig"] not in tried]
            chosen = untried[:PIECE_SEED_MAX_TRIALS]
            if not chosen:
                # Honest exhaustion: every compatible single-line donor this unit owns has
                # been measured terminal on THIS incumbent body.  A new body (published,
                # adopted or lifted) or a refreshed `body_piece` corpus changes the base
                # sha1 or the donor digest and reopens it automatically.
                attempts.append({"unit": unit,
                                 "error": f"all {len(ranking)} compatible donor line(s) "
                                          "already priced"})
                continue
            trials = [{"label": c["label"], "find": c["find"], "replace": c["replace"]}
                      for c in chosen]
            result = _experiment(unit, trials=trials,
                                 base=plan.get("base"), compiler=base_compiler or None,
                                 flags=base_flags, post=base_post,
                                 suffix=base_suffix or None, wave=f"{wave}-piece")
            ok = bool((result.get("published") or {}).get("published"))
            verdict = _seeder_verdict(result) or "no ledger gain"
            winner = str((result.get("best") or {}).get("label") or "")
            # DEFECT #2267: a call's rows are per donor, and storing the FIRST row's verdict
            # on every donor hid donor-independent blockers behind donor-dependent ones (and
            # vice versa).  Map by trial label so the #2267 section/source seal only fires
            # when two DIFFERENT donors produced the byte-identical blocker.
            row_verdicts: dict[str, str] = {}
            for row in (result.get("rows") or []):
                label = str(row.get("label") or "")
                text = "; ".join(str(x) for x in (row.get("not_installable") or [])[:2]).strip()
                if label and text:
                    row_verdicts[label] = text
            # Each trial is an independent single-line edit of the same base body, so an
            # unwon donor's verdict belongs to that donor alone.  Memoise per donor (#2245)
            # and let the next pass take the next untried donors in rank order.  A failed
            # call memoises EVERY donor in it - including the best-scoring one: it still
            # published nothing, and skipping it re-priced the rank-0 donor on every call
            # (observed on main:auto_03_8001EBF4_text as a repeated `piece3:91:0`).
            for cand in chosen:
                if ok and cand["label"] == winner:
                    continue
                _piece_donor_memo(con, unit, base_sha, cand["sig"],
                                  row_verdicts.get(cand["label"], verdict))
            tier3 = sum(1 for c in chosen if c["tier"] == 3)
            attempts.append({"unit": unit, "trials": len(trials),
                             "tier3": tier3,
                             # Count donors this unit has NEVER priced, not donors this
                             # call happened to skip: reporting `len(ranking) -
                             # len(chosen)` said "209 left" on every call of a unit whose
                             # memo was growing by 4 each time, so a pass read could not
                             # tell an advancing seeder from a stuck one (#2245).
                             "donors_left": len(untried) - len(chosen),
                             "published": ok})
            if ok:
                published.append(unit)
            else:
                _seal_analysis_evidence(con, unit)
        except Exception as exc:  # noqa: BLE001 - one bad unit is data for the next pass
            attempts.append({"unit": unit,
                             "error": f"{type(exc).__name__}: {exc}"[:160]})
            _seal_analysis_evidence(con, unit)
    if log:
        print(json.dumps({"kind": "piece_lever_seed", "wave": str(wave or ""),
                          "attempts": attempts, "published": published}), flush=True)
    return published


# DEFECT #1945 (auto178_032041, 2026-11-26).  A dry pass used to spend its seed budget only
# on donor-line edits, while 16 OPEN size-equal units already owned a BETTER stored
# size-equal cell under a different (sha1, compiler, flags, post) signature.  cand_search's
# corpus adoption is gated on `best and not best.get("size_equal")`, so a size-equal incumbent
# can never adopt one of those cells; the factory must spend them itself on a dry pass.
STORED_SEED_MAX_UNITS = max(6, int(os.environ.get("SFA_STORED_SEED_MAX_UNITS") or "24"))


def _stored_cell_sig(sha1, compiler, flags, post) -> tuple:
    """Recipe identity across the two flag encodings in the ledger.

    `best_candidate.flags` is stored as a JSON array string while `body_measure.flags` is
    a shell line.  `_body_measure_sig` compares body_measure to body_measure and splits the
    raw string, so using it across those tables would call an identical recipe "new" and
    spend a memo hit.  Normalise both through cand_search._flags first (#1944, #1922).
    """
    toks = cand_search._flags(flags) or []
    return (str(sha1 or ""), str(compiler or ""),
            _canonical_measure_flags(" ".join(toks)), str(post or ""))


def _stored_size_equal_cells(con: sqlite3.Connection, unit: str, best: dict,
                             limit: int = 1,
                             bag_source_wall: bool = False) -> list[dict]:
    """Stored, non-asm, higher-scoring size-equal cells with a NEW recipe signature.

    On a terminal `bag-source` wall (#1948) only a cell whose own measurement has an
    equal opcode bag can be installed; a wrong-bag cell just buys another 20 s chain.
    """
    bcols = _present_columns(con, "body_measure")
    source_kind = "b.source_kind" if "source_kind" in bcols else "''"
    has_multiset = "multiset_equal" in bcols
    if bag_source_wall and not has_multiset:
        return []  # cannot prove an equal bag; do not spend a wrong one
    bag_clause = " AND COALESCE(b.multiset_equal,0)=1 " if bag_source_wall else ""
    # DEFECT #1953: `se + 0.5` is unreachable at se=100, so a 100 % bag-source wall could
    # never be seeded even though it owns equal-bag cells carrying a NEW recipe signature.
    # auto184_070550 stopped dry with main:auto_fn_800355F8_text (098d02ec28, 95f20ed0be)
    # and main:auto_fn_800672D8_text (new-sig 675885bb9a): all at seq=100, equal bag, zero
    # prior tries, with source text.  On that wall the lever being priced is "does this
    # equal-bag recipe install?", not a seq gain, so admit an equal-bag cell at seq==se.
    # A minimal test schema without `multiset_equal` keeps the original strict gate.
    se = _score_or_default(best.get("se"))
    if has_multiset:
        score_clause = (" AND (COALESCE(b.seq_exact,0)>? OR "
                        "(COALESCE(b.multiset_equal,0)=1 AND COALESCE(b.seq_exact,0)>=?)) ")
        score_params = (se + 0.5, se)
    else:
        score_clause = " AND COALESCE(b.seq_exact,0)>? "
        score_params = (se + 0.5,)
    try:
        rows = con.execute(
            "SELECT b.sha1, b.compiler, b.flags, b.post, b.seq_exact, b.ts, w.src, "
            "       COALESCE(c.asm_block,0) ab, c.path, " + source_kind + " sk "
            "FROM body_measure b "
            "JOIN w_cand_src w ON w.unit=b.unit AND w.sha1=b.sha1 "
            "     AND w.src IS NOT NULL AND w.src<>'' "
            "LEFT JOIN candidate c ON c.unit=b.unit AND c.sha1=b.sha1 "
            "WHERE b.unit=? AND COALESCE(b.size_equal,0)=1 " + bag_clause + score_clause +
            "ORDER BY b.seq_exact DESC, b.ts DESC LIMIT ?",
            (unit,) + score_params + (int(limit) * 16,)).fetchall()
    except sqlite3.Error:
        return []
    out: list[dict] = []
    seen: set[tuple] = set()
    for r in rows:
        if r["ab"] or str(r["sk"] or "").lower() == "asm":
            continue  # an asm transcription is not a repairable C body
        sig = _stored_cell_sig(r["sha1"], r["compiler"], r["flags"], r["post"])
        if sig == best.get("sig") or sig in seen:
            continue  # the same cell under the same recipe is a memo hit, not a lever
        seen.add(sig)
        out.append({"sha1": str(r["sha1"] or ""), "compiler": str(r["compiler"] or ""),
                    "flags": r["flags"], "post": str(r["post"] or ""),
                    "seq_exact": float(r["seq_exact"] or 0.0),
                    "src": str(r["src"] or ""), "path": str(r["path"] or "")})
        if len(out) >= limit:
            break
    return out


def _stored_cell_seed_order(con: sqlite3.Connection,
                            wall_blocked: set[str] | None = None,
                            bag_walls: set[str] | None = None) -> list[str]:
    """Walled units first, ranked by the gain of an unspent stored size-equal cell.

    Drive from `best_candidate` and use the indexed per-unit probe below.  A single
    body_measure JOIN best_candidate query materialises the whole view (a window over
    every candidate row) for each of 1.5M measurements; measured 2026-11-26 it had not
    finished after two minutes.  The per-unit form is ~1.3k indexed lookups and shares
    the exact cell predicate with the seeder, so the rank cannot name a cell the
    seeder will refuse to spend.
    """
    wall_blocked = set(wall_blocked or set())
    if bag_walls is None:
        bag_walls = terminal_bag_source_walls(con, wall_blocked)
    # `best_candidate.unit_status` is a SNAPSHOT from the row's wave: m3:fn_7_3AD0 still
    # says 'asm' although the unit is now 'matched', and its stale 100 % asm-era cell
    # dominated this ranking.  The live `unit` table is the only open-set truth.
    try:
        open_units = {str(r[0]) for r in con.execute(
            "SELECT module||':'||name FROM unit "
            "WHERE status IN ('asm','needs-tu') AND text_size>0")}
    except sqlite3.Error:
        open_units = None  # a minimal test schema has no census
    try:
        best_rows = con.execute(
            "SELECT unit, sha1, compiler, flags, post, seq_exact FROM best_candidate "
            "WHERE COALESCE(installable,0)=0 AND COALESCE(asm_block,0)=0").fetchall()
    except sqlite3.Error:
        return []
    ranked: list[tuple] = []
    for row in best_rows:
        unit = str(row[0] or "")
        if not unit or (open_units is not None and unit not in open_units):
            continue
        se = float(row[5] if row[5] is not None else -1.0)
        best = {"sig": _stored_cell_sig(row[1], row[2], row[3], row[4]), "se": se}
        cells = _stored_size_equal_cells(con, unit, best,
                                         bag_source_wall=unit in bag_walls)
        # DEFECT #2162 (auto197_105753): a memoized terminal verdict is not a spendable
        # lever.  Ranking ignored `seeder_failure_memo`, so all SIX budget slots went to
        # wall units whose cells were already priced or refused, while 19 free units
        # with live unspent cells were never reached and the pass stopped dry.  Apply
        # the seeder's exact memo key here so the rank cannot name a cell the spend
        # step will reject.
        live_cells = []
        for cell in cells:
            cell_sig = _stored_cell_sig(cell["sha1"], cell["compiler"],
                                        cell["flags"], cell["post"])
            if _seeder_memo_get(con, _seeder_memo_key(
                    unit, f"{str(row[1] or '')}|{cell_sig}")):
                continue
            live_cells.append(cell)
        cells = live_cells
        if not cells:
            continue
        gain = cells[0]["seq_exact"] - se
        ranked.append((0 if unit in wall_blocked else 1, -gain, unit))
    return [u for _, _, u in sorted(ranked)[:STORED_SEED_MAX_UNITS]]


def stored_cell_lever_seed(con: sqlite3.Connection, units: list[str], wave: str,
                           log: bool = True,
                           bag_walls: set[str] | None = None) -> list[str]:
    """Price a stored size-equal cell under its OWN recipe; publish only a new lever."""
    if not units:
        return []
    if bag_walls is None:
        bag_walls = terminal_bag_source_walls(con)
    try:
        from handlers.candidate import experiment as _experiment  # noqa: PLC0415
    except Exception as exc:  # noqa: BLE001 - an optional tool must not stop selection
        if log:
            print(json.dumps({"kind": "stored_cell_lever_seed", "wave": str(wave or ""),
                              "error": f"{type(exc).__name__}: {exc}"[:200]}), flush=True)
        return []
    published: list[str] = []
    attempts: list[dict] = []
    # DEFECT #2162: dead units (no cell, or a memoized terminal verdict) cost no compile
    # and must not burn a slot.  Walk the whole ranked pool and cap the number of REAL
    # experiments instead: auto197_105753 spent all six old slots on dead wall cells.
    spent = 0
    for unit in units:
        if spent >= STORED_SEED_MAX_UNITS:
            break
        try:
            brow = con.execute(
                "SELECT sha1, compiler, flags, post, path, seq_exact FROM best_candidate "
                "WHERE unit=? AND COALESCE(installable,0)=0 "
                "ORDER BY ts DESC LIMIT 1", (unit,)).fetchone()
            if brow is None:
                attempts.append({"unit": unit, "error": "no non-installable incumbent"})
                continue
            base_text = ""
            bpath = Path(str(brow[4] or ""))
            for candidate_path in (bpath, ROOT / bpath):
                try:
                    if str(candidate_path) and candidate_path.is_file():
                        base_text = candidate_path.read_text(errors="replace")
                        break
                except OSError:
                    pass
            if not base_text:
                sw = con.execute(
                    "SELECT src FROM w_cand_src WHERE unit=? AND sha1=?",
                    (unit, str(brow[0] or ""))).fetchone()
                base_text = str(sw[0] or "") if sw else ""
            if not base_text:
                attempts.append({"unit": unit, "error": "no incumbent body text"})
                continue
            best = {"sig": _stored_cell_sig(brow[0], brow[1], brow[2], brow[3]),
                    "se": float(brow[5] if brow[5] is not None else -1.0)}
            is_bag_wall = unit in bag_walls
            cells = _stored_size_equal_cells(con, unit, best,
                                             bag_source_wall=is_bag_wall)
            if not cells:
                attempts.append({
                    "unit": unit,
                    "error": ("refused wrong-bag cell on terminal bag-source wall"
                              if is_bag_wall else "no unspent stored size-equal cell")})
                continue
            cell = cells[0]
            cell_sig = _stored_cell_sig(cell["sha1"], cell["compiler"],
                                        cell["flags"], cell["post"])
            seed_sig = f"{str(brow[0] or '')}|{cell_sig}"
            memo_key = _seeder_memo_key(unit, seed_sig)
            if _seeder_memo_get(con, memo_key):
                attempts.append({"unit": unit, "sha1": cell["sha1"][:8],
                                 "error": "memo: terminal stored seed verdict"})
                continue
            # #1924: -g emits debug info but is not part of the instruction recipe; spend
            # the cell's real recipe, not a diagnostic re-measure of it.
            flags = [t for t in (cand_search._flags(cell["flags"]) or [])
                     if str(t).lower() != "-g"]
            spent += 1
            result = _experiment(
                unit, trials=[{"label": f"stored:{cell['sha1'][:8]}", "text": cell["src"]}],
                text=base_text, compiler=cell["compiler"] or None,
                flags=flags, post=cell["post"], wave=f"{wave}-stored")
            ok = bool((result.get("published") or {}).get("published"))
            if not ok:
                verdict = _seeder_verdict(result)
                if verdict:
                    _seeder_memo_put(con, memo_key, unit, seed_sig, verdict)
            attempts.append({"unit": unit, "sha1": cell["sha1"][:8],
                             "compiler": cell["compiler"], "published": ok})
            if ok:
                published.append(unit)
        except Exception as exc:  # noqa: BLE001 - one bad cell is data, not a fatal sweep
            attempts.append({"unit": unit,
                             "error": f"{type(exc).__name__}: {exc}"[:160]})
    if log:
        print(json.dumps({"kind": "stored_cell_lever_seed", "wave": str(wave or ""),
                          "attempts": attempts, "published": published}), flush=True)
    return published


def select_units(con: sqlite3.Connection, args) -> list[dict]:
    statuses = ["asm", "needs-tu"]
    if args.status and args.status != "all":
        statuses = [args.status]
    elif getattr(args, "class_", None) in CLASS_STATUS:
        # `--class needs-tu` selected units whose CENSUS says needs-tu while still
        # running the asm ones too (10 of 40 in the first needs-tu wave), which is a
        # different population from the name.  A class filter implies its status.
        statuses = CLASS_STATUS[args.class_]
    q = ("SELECT module, name, status, text_size, functions FROM unit "
         f"WHERE status IN ({','.join('?' * len(statuses))}) AND text_size>0")
    params: list = list(statuses)
    # A known build-breaking unit can never pass the install predicate, so spending a search
    # slot on it is pure loss (auto_03_801ED3EC_text came back size-equal 100% and still
    # uninstallable in the first pilot). Same list every gate uses.
    try:
        from unit_sections import KNOWN_BUILD_BREAKING as _KBB  # noqa: PLC0415
        if _KBB:
            # The deny table is keyed by BARE unit names (with the occasional qualified
            # one).  Comparing `module||':'||name` against bare keys excluded NOTHING, so
            # the first size-ascending plan always opened the known build-breaking
            # auto_03_801ED3EC_text.  Match each key in the form it is written.
            _bare = sorted({str(k) for k in _KBB if ":" not in str(k)})
            _full = sorted({str(k) for k in _KBB if ":" in str(k)})
            _clauses = []
            if _bare:
                _clauses.append("name NOT IN (%s)" % ",".join("?" * len(_bare)))
                params.extend(_bare)
            if _full:
                _clauses.append("(module || ':' || name) NOT IN (%s)"
                                % ",".join("?" * len(_full)))
                params.extend(_full)
            if _clauses:
                q += " AND " + " AND ".join(_clauses)
    except Exception:  # noqa: BLE001 - never fail a sweep because the list moved
        pass
    _window = _factory_window(con)
    windowed = bool(_window)
    if windowed:
        # A LOCKED WINDOW: only those units, and the freshness window does not apply -
        # the operator asked for this batch to be hammered, not for it to be waited out.
        q += " AND (module || ':' || name) IN (%s)" % ",".join("?" * len(_window))
        params.extend(sorted(_window))
    explicit = [u.strip() for u in (getattr(args, "units", None) or []) if u.strip()]
    if explicit:
        # An explicit unit list is a decision, not a filter: `spend` and a repairing
        # agent both name the exact units they mean, and the freshness window must not
        # silently drop half of them.
        q += " AND (module || ':' || name) IN (%s)" % ",".join("?" * len(explicit))
        params.extend(explicit)
    if getattr(args, "name", None):
        # Select by RECOVERED identity: a canonical symbol, a map annotation
        # (Vehicle_Arwing_...), or a class from class_evidence.  This is how a wave is
        # aimed at "all Arwing units" instead of a hand-written address list.
        pattern = f"%{args.name}%"
        q += (" AND (module||':'||name) IN ("
              "  SELECT unit FROM symbol WHERE unit<>'' AND name LIKE ?"
              "  UNION SELECT unit FROM class_evidence WHERE class LIKE ?"
              "  UNION SELECT unit FROM unit_string WHERE text LIKE ?)")
        params.extend([pattern, pattern, pattern])
    if args.module:
        q += " AND module=?"
        params.append(args.module)
    if args.class_:
        # unit_class.db is a separate census; join it by name when requested.
        wanted = CLASS_QUERY.get(args.class_, args.class_)
        try:
            cc = sqlite3.connect(f"file:{ROOT / 'scratch/data/unit_class.db'}?mode=ro",
                                 uri=True)
            try:
                rows = {r[0] for r in cc.execute(
                    "SELECT module || ':' || name FROM unit_class WHERE verdict=?",
                    (wanted,))}
            finally:
                cc.close()
            if rows:
                q += " AND (module || ':' || name) IN (%s)" % ",".join("?" * len(rows))
                params.extend(sorted(rows))
        except sqlite3.Error:
            pass
    if args.order in ("best", "worst"):
        # The body score needs best_candidate columns; ordering in SQL would force a join
        # that makes every bare column ambiguous. Sort the selected rows afterwards.
        q += " ORDER BY module, name"
    elif args.order == "value":
        q += " ORDER BY (text_size * text_size * text_size) DESC"
    elif args.order == "size-desc":
        q += " ORDER BY text_size DESC"
    elif args.order == "sample":
        # Reproducible pseudo-random: a stratified validation must be repeatable, and
        # `random()` would give a different sample (and a different yield) on each run.
        q += (" ORDER BY ((length(name)*7919 + text_size*104729 + "
              "functions*31) % 10007)")
    else:
        q += " ORDER BY text_size ASC"
    rows = [dict(r) for r in con.execute(q, params)]
    # DEFECT #1946 (auto179_034220).  Selection snapshots `_claimed()` once, then the
    # ProcessPoolExecutor starts; a lane can claim 45 of 50 units in that gap.  The worker
    # reports `skipped_claimed` and the wave loses those slots with no replacement.  A
    # reserve pass with the already-selected units excluded supplies queued work that is
    # unclaimed at selection time; the existing claim guard still drops any unit taken
    # later.  The attribute is set only on the reserve Namespace, never on a normal wave.
    _exclude = set(getattr(args, "exclude", None) or ())
    if _exclude:
        rows = [r for r in rows
                if f"{r['module']}:{r['name']}" not in _exclude]
    if getattr(args, "order", None) in ("best", "worst"):
        rows = _order_by_body_score(con, rows, args.order)
    if getattr(args, "order", None) == "p":
        rows = _order_by_probability(con, rows)
    if getattr(args, "order", None) == "close":
        rows = _order_by_close(con, rows)
    if getattr(args, "order", None) == "model":
        try:
            import stat_ranker as _SR  # noqa: PLC0415
            _c = _SR._connect() if False else None
            import sqlite3 as _sq  # noqa: PLC0415
            _cc = _sq.connect("file:scratch/data/project.db?mode=ro", uri=True)
            _cc.row_factory = _sq.Row
            rows.sort(key=lambda r: _SR.score(_cc, f"{r['module']}:{r['name']}"),
                      reverse=True)
            _cc.close()
        except Exception:  # noqa: BLE001
            pass
    if getattr(args, "order", None) in RUN_FRESH_ORDERS:
        # #2269: a run-fresh order is a covering sweep.  Apply the exclusion before the
        # order tiers and before `--limit` so the selected units are all ones this run has
        # not measured.
        _order = str(getattr(args, "order"))
        rows, _run_worked = fresh_shuffled_rows(con, rows, str(getattr(args, "wave", "") or ""))
        try:
            args._run_fresh_skipped = _run_worked
            args._run_fresh_empty = bool(_run_worked and not rows)
            # #2270: the pool size BEFORE the limit slice is what tells the supervisor a
            # dry pass is one sample mid-sweep rather than the end of the run.  A child that
            # cannot fill `--limit` from this pool has covered every selectable unit.
            args._run_fresh_pool = len(rows)
        except Exception:  # noqa: BLE001 - a Namespace always accepts attributes
            pass
        if _run_worked and getattr(args, "log_reopen", True):
            print(f"selection: --order {_order} is run-fresh: {_run_worked} unit(s) already "
                  f"worked in this run excluded, {len(rows)} fresh remain", flush=True)
        if _order == "fresh":
            # DEFECT #2271 (auto256, 2026-12-04): a random 50-unit sample of the unworked
            # pool reached 250 units over five passes and improved none of them, while the
            # corpus held 224 size-equal units, 29 of them at seq>=90 and 8 at seq>=99.
            # Uniform sampling spends a pass's ~900 compiles on units whose levers are
            # already at their fixed point.  The fresh pool is finite and will be covered;
            # the only decision is WHICH units go first.  Spend the pass where the install
            # predicate is already nearly satisfied: live close cells first, then the
            # body-score order the monkey queue uses (size tier, bag, seq, folded).
            rows = _order_by_close_from(con, rows, _order_by_body_score(con, rows, "best"))
        else:
            rows = _order_by_shuffle(con, rows, str(getattr(args, "wave", "") or ""))
    # #2271: both run-fresh orders are ONE sweep contract (a covering walk of the units this
    # run has not measured), so every later branch that behaves differently for a sweep -
    # the cycle's headroom rotation, the lever-first tiers and the cooled top-up - must see
    # `fresh` exactly as it sees `shuffled`.  Without this `--order fresh` hit the cycle's
    # informed tail (which is gated for non-sweep orders) and selected NOTHING while the
    # run-fresh pool still held units.
    run_fresh_order = bool(getattr(args, "order", None) in RUN_FRESH_ORDERS)
    # DEFECT #1825: a terminal SOURCE wall is claimable lane work, not another factory
    # sweep.  Filter the whole pool (not just `done`) so neither the fresh set nor the cycle
    # fallback can re-derive a body a fixer chain cannot change.  Explicit units, --force
    # and locked windows are operator decisions and still override the gate.
    #
    # THE LEVER THIS GATE WITHHELD (auto216): `stagnant_tuple_units` grew until it covered
    # 715 of the 744 open units, so the gate emptied the pool, `select_units` returned 1
    # unit against `--limit 10`, and seven of eight workers had nothing to do for three
    # consecutive dry passes.  The units it removed still owned the experiment the ladder
    # exists to spend: 191 of them had a source-backed, size-equal body that was measured
    # and never chained.  A stale tuple is a reason to CHANGE the experiment, not to drop
    # the unit (that is `_units_with_unchained_bodies`' own contract), so exempt exactly
    # those units from the ROW filter.  `wall_blocked` keeps its full membership for the
    # seeder gates, the close frontier and the exhaustion payload, because #2226's wrong-bag
    # protection is built on it.
    wall_blocked: set[str] = set()
    wall_exempted: set[str] = set()
    wall_gate_composition: dict[str, set[str]] = {}
    # DEFECT #2254 (auto249_075250, 2026-12-02): `--force` deliberately drops the wall
    # gate so a whole-corpus sweep can re-derive every unit, but it also dropped BOTH
    # lever seeders.  The returned pass selected 737 open units, spent 59,397.9 CPU-s /
    # 28,360 compiles, and produced 0 installs; 492 units were published source walls and
    # 458 still owned a seedable incumbent body.  The seeders are the only mechanism that
    # can CREATE the new body a walled cell needs, so a forced whole-corpus pass may ask
    # for them explicitly.  The gate itself stays off: this set only feeds the seeders.
    force_seed = bool(getattr(args, "seed_wall", False) and getattr(args, "force", False))
    # DEFECT #2256 (auto249_075250): the forced whole-corpus pass drops the wall gate for
    # every stage, so the per-unit ladder still reaches the expensive last mile on cells the
    # gate already proved terminal.  Measured: `post` ran 1,339 trials on gated wall cells
    # for 17,231.3 CPU-s and 0 installs, the whole pass was 19,600 CPU-s of wall work for 0
    # installs, and across auto249_201643/214241/075250 post spent ~47,000 CPU-s on wall
    # cells for 0 installs while `prior` cost ~2,200 CPU-s and produced the only 2 installs.
    # Keep the gate OFF (the operator asked for the sweep) but carry its verdict to the
    # worker as a stage skip: a wall cell still pays prior/acquire/recipe/flags, which can
    # produce a new body, and it does not pay the post chain or the shape/permute ladder
    # unless a seeder published a body for it in THIS pass.  Explicit units and locked
    # windows are decisions, not sweeps, and never get the skip.
    forced_pass = bool(getattr(args, "force", False)) and not explicit and not windowed
    wall_cells: set[str] = set()
    if forced_pass:
        try:
            wall_cells = gated_source_walls(con)
        except Exception:  # noqa: BLE001 - a skip hint must never stop a forced sweep
            wall_cells = set()
    seed_wall_pool: set[str] = wall_cells if force_seed else set()
    pool_before_wall_gate = len(rows)
    pool_after_wall_gate = len(rows)
    pool_names_wall = {f"{r['module']}:{r['name']}" for r in rows}
    # Hoisted: the gate lift and the ranking below need the same repeat-spend verdict, and
    # every non-force pass already paid for it at the ranking step.
    chronic = set() if getattr(args, "force", False) else chronic_repeat_units(con)
    _uch_all = _units_with_unchained_bodies(con)
    if forced_pass and wall_cells:
        # DEFECT #2272 (auto260, 2026-12-04): #2254/#2256 dropped the wall gate on a
        # forced pass and carried only a post/shape skip, so the sweep still SPENT a slot
        # on a cell whose own body the ledger had already proved terminal.  Measured on
        # the run-fresh sweep: auto260 passes 1-3 selected 150 units of which 149 were in
        # the live gated wall set (144 gated on their OWN current best sha), and the three
        # passes spent 2,884.7 CPU-s for 0 tuple gains.  On the live DB 737 of the 744
        # open units are gated, 482 of them on their exact current body, and 173 own an
        # unspent unchained body (#1825's exemption) - so the gate keeps 180 selectable
        # against 744, and each pass's 50 slots reach work instead of four fifths walls.
        #
        # `gated_source_walls()` is LIVE EVIDENCE, not the freshness window that --force
        # exists to bypass: it re-opens a unit when a newer body/finding arrives or a
        # fixer/scorer changes, which is exactly the re-derivation a forced sweep wants
        # after a tools change.  Re-deriving an un-reopened wall under the same tool clock
        # is the repeat spend the `candidate_try` guard exists to prevent.  Explicit units
        # and locked windows never take this path (they are not `forced_pass`).
        #
        # The seeder pool is still the full wall set (`seed_wall_pool`), so `--seed-wall`
        # can publish a new body for a deducted cell; that body has a new sha and re-opens
        # the unit on the next selection.
        wall_exempted = _uch_all & wall_cells & pool_names_wall
        bag_terminal = terminal_bag_source_walls(con, wall_cells)
        if bag_terminal:
            bag_ok = _units_with_unchained_bag_ok_bodies(con)
            wall_exempted = (wall_exempted - bag_terminal) | (wall_exempted & bag_ok)
        row_gate = wall_cells - wall_exempted
        deferred = row_gate & pool_names_wall
        rows = [r for r in rows
                if f"{r['module']}:{r['name']}" not in row_gate]
        pool_after_wall_gate = len(rows)
        if getattr(args, "log_reopen", True):
            exempt_note = (f" ({len(wall_exempted)} exempt: unspent unchained body)"
                           if wall_exempted else "")
            print(f"selection: forced sweep defers {len(deferred)} live source-wall "
                  f"unit(s) to lane work{exempt_note}; "
                  f"{len(rows)} of {pool_before_wall_gate} selectable", flush=True)
    if not explicit and not getattr(args, "force", False) and not windowed:
        wall_blocked = gated_source_walls(con, composition=wall_gate_composition)
        pool_names = pool_names_wall
        if wall_blocked:
            wall_exempted = (_uch_all - chronic) & wall_blocked & pool_names
            # DEFECT #2237 (auto244_110302): all 41 selected units were terminal
            # bag-source walls, and their 21,263 unchained bodies all had the wrong
            # opcode bag.  A fixer chain cannot change a bag, so #1825's exemption
            # must not admit a terminal bag wall on body COUNT alone.  Only a body
            # whose bag already matches retail can re-open that particular wall.
            bag_terminal = terminal_bag_source_walls(con, wall_blocked)
            bag_rejected: set[str] = set()
            if bag_terminal:
                bag_ok = _units_with_unchained_bag_ok_bodies(con)
                bag_rejected = (wall_exempted & bag_terminal) - bag_ok
                wall_exempted = (wall_exempted - bag_terminal) | (wall_exempted & bag_ok)
            row_gate = wall_blocked - wall_exempted
            rows = [r for r in rows
                    if f"{r['module']}:{r['name']}" not in row_gate]
            pool_after_wall_gate = len(rows)
            if getattr(args, "log_reopen", True):
                exempt_note = (f" ({len(wall_exempted)} exempt: unspent unchained body)"
                               if wall_exempted else "")
                print(f"selection: {len(wall_blocked)} source-wall handoff unit(s) "
                      f"deferred to lane work{exempt_note}", flush=True)
                if bag_rejected:
                    print(f"selection: {len(bag_rejected)} terminal bag-source wall "
                          "unit(s) kept deferred: no unchained bag-equal body", flush=True)
        # DEFECT #2230: the seeder memo already measured these cells as source-section
        # walls on the incumbent body.  Text donor lines and fixer chains cannot change a
        # .sdata2/.data/.rodata/.sbss mismatch, so spending a shuffled slot on one is a
        # guaranteed dry trial.  Defer them to lane work, like the source-wall gate above;
        # a published body has a new sha1 and reopens the cell automatically.
        seeder_walls = (set() if explicit or getattr(args, "force", False) or windowed
                        else seeder_section_wall_units(con) & pool_names_wall)
        if seeder_walls:
            rows = [r for r in rows
                    if f"{r['module']}:{r['name']}" not in seeder_walls]
            pool_after_wall_gate = len(rows)
            if getattr(args, "log_reopen", True):
                print(f"selection: {len(seeder_walls)} proven source-section wall unit(s) "
                      "deferred to lane work", flush=True)
    if run_fresh_order:
        # #2272: the run-fresh sweep's own exhaustion signal must see the GATED pool.  The
        # bookkeeping above ran before the wall gate, so the gated cells still counted as
        # "fresh work remaining": a sweep whose only unworked units were terminal walls
        # would retry forever (pool>0, zero selection).  Report the workable remainder, so
        # `run_sweep_continues` advances through real units and a dry pass with none left
        # ends the run on `effective_exhaustion` instead of spinning.
        try:
            args._run_fresh_pool = len(rows)
            args._run_fresh_empty = bool(getattr(args, "_run_fresh_skipped", 0)
                                         and not rows)
        except Exception:  # noqa: BLE001 - a Namespace always accepts attributes
            pass
    done = set()
    try:
        # Explicit invalidation (factory_invalidate): the row says its inputs changed, so
        # the unit is eligible again whatever the freshness window says.  This is the
        # operator's half of `reopened_by_new_information`, which infers the same thing
        # from timestamps; a tool that knows exactly what changed does not have to infer.
        # A unit is stale only while its NEWEST candidate row is stale.  The flag was
        # global across waves, so a unit invalidated once stayed in this set forever: 2,217
        # units were "stale" although only 254 had a newest row that was still stale, and a
        # resumed wave re-opened its own fresh work.  The re-search writes stale=0, which
        # supersedes the old flag.
        stale_units = {r[0] for r in con.execute(
            "SELECT c.unit FROM candidate c WHERE c.stale=1 "
            "  AND c.ts = (SELECT MAX(c2.ts) FROM candidate c2 WHERE c2.unit=c.unit)")}
    except sqlite3.Error:
        stale_units = set()
    reopened: set[str] = set()
    resume_mode = bool(getattr(args, "resume", False))
    done: set[str] = set()
    no_gain: set[str] = set()
    if resume_mode:
        # Continue an existing wave: only the units it has NOT written are left.  A pass
        # killed at unit 900 of 1000 must resume, not restart under a new wave name and
        # re-derive everything the freshness window now excludes.
        try:
            done = {r[0] for r in con.execute(
                "SELECT unit FROM candidate WHERE wave=?", (args.wave,))}
        except sqlite3.Error:
            done = set()
    elif (not args.force and not explicit and not getattr(args, "name", None)
          and not windowed):
        try:
            done = {r[0] for r in con.execute(
                "SELECT unit FROM candidate WHERE wave=?", (args.wave,))}
            # A unit searched RECENTLY has already spent a budget today; re-running the same
            # walls in a new wave produced 12 units of which 8 were the previous wave's
            # (factory2 repeated factory1). Tools change, so the exclusion is a freshness
            # window, not forever: --force re-searches anything.
            cutoff = time.time() - SEARCH_FRESH_HOURS * 3600
            done |= {r[0] for r in con.execute(
                "SELECT DISTINCT unit FROM candidate WHERE ts IS NOT NULL AND ts > ? "
                "AND stale=0", (cutoff,))}
            # A completed pass with no net improvement for a unit is still a recent spend:
            # cool it down longer so selection rotates to other units with headroom.
            no_gain_cutoff = time.time() - NO_GAIN_FRESH_HOURS * 3600
            try:
                no_gain = {r[0] for r in con.execute(
                    """WITH latest AS (
                           SELECT c.unit, c.wave,
                                  MAX(COALESCE(c.seq_exact,-1)) seq,
                                  MAX(COALESCE(c.size_equal,0)) se,
                                  MAX(COALESCE(c.installable,0)) inst,
                                  MAX(cw.finished) finished
                           FROM candidate c JOIN candidate_wave cw ON cw.wave=c.wave
                           WHERE cw.finished IS NOT NULL
                           GROUP BY c.unit, c.wave
                       ),
                       ranked AS (
                           SELECT *, ROW_NUMBER() OVER (
                               PARTITION BY unit ORDER BY finished DESC, wave DESC) rn
                           FROM latest
                       ),
                       lastw AS (SELECT * FROM ranked WHERE rn=1),
                       prev AS (
                           SELECT l.unit,
                                  MAX(COALESCE(c.seq_exact,-1)) pseq,
                                  MAX(COALESCE(c.size_equal,0)) pse,
                                  MAX(COALESCE(c.installable,0)) pinst
                           FROM lastw l JOIN candidate c ON c.unit=l.unit AND c.wave<>l.wave
                           GROUP BY l.unit
                       )
                       SELECT lastw.unit FROM lastw
                       LEFT JOIN prev ON prev.unit=lastw.unit
                       WHERE lastw.finished > ?
                         AND lastw.seq <= COALESCE(prev.pseq,-1) + 0.005
                         AND lastw.se <= COALESCE(prev.pse,0)
                         AND lastw.inst <= COALESCE(prev.pinst,0)""",
                    (no_gain_cutoff,))}
                done |= no_gain
            except sqlite3.Error:
                no_gain = set()
        except sqlite3.Error:
            done = set()
            no_gain = set()
    if windowed:
        # Nothing already-searched is excluded inside a window.
        done = set()
        stale_units |= _window
    if done and not getattr(args, "no_reopen", False):
        # New knowledge re-opens old walls: the freshness window is about cost, not truth.
        # It must NOT re-open a RESUMED wave's own written units: inferred new information
        # (a newer strategy/measure row) was subtracting 306 of 1,031 done units, so a
        # resumed pass redid ~30% of its work.  Explicit invalidation still re-opens them.
        if not resume_mode:
            try:
                reopened = reopened_by_new_information(con, done)
                done -= reopened
            except Exception:  # noqa: BLE001 - a reopen query must never stop a sweep
                reopened = set()
        done -= stale_units
    # THE CLOSE FRONTIER.  A newly measured >=SFA_CLOSE_MIN_SEQ body with stored source is an untried
    # INSTALL verdict, not a repeat spend: close reverify turns it into a candidate in ~8 s
    # (m5:fn_9_19B0, 2026-11-20, 84.84 -> 100.0).  The general reopen is off under
    # --no-reopen to avoid fixer-mtime churn; this cell-based reopen is deliberately narrow
    # and applies in both modes.  It must happen before `done` filters the pool.
    close_frontier: set[str] = set()
    if done and not resume_mode and not getattr(args, "force", False) and not explicit:
        try:
            _last_close = {r[0]: r[1] for r in con.execute(
                "SELECT unit, MAX(ts) FROM candidate WHERE ts IS NOT NULL GROUP BY unit")}
        except sqlite3.Error:
            _last_close = {}
        close_frontier = close_frontier_units(con, done, _last_close)
        # MEASURED 2026-11-21 (auto140): the age-based gate above hid 711 live cells on 191
        # units because their body_measure rows predate the last candidate row.  Union the
        # age-blind, memo-respecting view so an old-but-untried install verdict is still owed;
        # a memoized failure is excluded by _live_close_cell_stats, so this cannot spin.
        close_frontier |= unmemoized_close_frontier_units(con, done)
        # A 100/100 extra-section wall and a tagged-SOURCE .init wall both look like a
        # live >=95% install cell.  They are not: the install verdict is blocked by source
        # work that has already been handed to a lane.  Keep them in `done` (and out of
        # the close stage) unless newer ledger evidence re-opened them above.
        close_frontier -= wall_blocked
        if close_frontier:
            done -= close_frontier
            if getattr(args, "log_reopen", True):
                print(f"selection: {len(close_frontier)} close-frontier unit(s) reopened "
                      "by a >=%.0f%% measured body with stored source" % CLOSE_MIN_SEQ,
                      flush=True)
    blocked = _blacklist()
    live = _claimed(con) if not args.include_claimed else set()
    # THE LADDER, NOT THE UNIT.  `_ladder_saturated_units` names units on which the CURRENT
    # chain reproduces the same tuple.  That is a statement about one experiment, not about the
    # unit, and it is not a reason to drop it: the ledger holds 101,392 size-equal bodies that
    # were MEASURED and never chained (2,030 units own one; only 291 units have a body that has
    # ever been chained).  So a saturated unit is not skipped - it is ranked by which untried
    # experiment it still owns: one with an UNCHAINED stored body goes first, one without goes
    # last (never dropped), and a non-saturated unit keeps its requested position in between.
    # Measured 2026-11-18.
    saturated = set() if getattr(args, "force", False) else _ladder_saturated_units(con)
    unchained = set(_uch_all) if saturated else set()
    # DEFECT #1921: an unchained body whose last N chained waves all reproduced the
    # identical best tuple is not a spendable lever.  Remove those units from the
    # unchained ranking (they fall to the last tier if other live evidence selects them)
    # and report them so the supervisor can publish ONE source handoff.  `_uch` is
    # subtracted below too: its `or` fallback would otherwise re-introduce them.
    # `chronic` is computed once, above the wall gate, which needs the same verdict.
    chronic_deferred: set[str] = set()
    if chronic:
        unchained -= chronic
        if getattr(args, "log_reopen", True):
            print(f"selection: {len(chronic)} repeat-spend unit(s) with a spent "
                  "unchained-body lever deferred to a source handoff", flush=True)
    # Units already handed off as installable (or already globally installable in candidate
    # rows) are not worth re-spending factory budget on unless explicitly requested.
    # Measured auto95_135540: m8:fn_11_22D0 was re-found installable via close-reverify
    # but was already in installable_handoff/global installable state => 0 net improvement.
    #
    # DEFECT #2270 (auto259, 2026-12-04): this deduction was skipped whenever `--force` was
    # set, i.e. on every forced whole-corpus pass (factory_loop --no-window always forwards
    # it).  A solved cell is not a wall: main:auto_fn_800D9878_text held 17 non-stale
    # installable=1 rows and was re-verified installable at 1.1 h and again at 33-45 h, yet
    # the factory re-selected and re-measured it in 17 consecutive waves for 0 installs and
    # 0 gains while it sat in the land queue.  Force exists to re-open WALLS, so the
    # deduction now applies to a forced pass too; an explicit `--units` list stays the
    # operator override (it is a decision, not a sweep).
    handed_off = set()
    if not explicit:
        try:
            handed_off = {r[0] for r in con.execute(
                "SELECT unit FROM installable_handoff")}
            # DEFECT #2198: a non-asm byte-exact body is a permanent solution.  The old
            # query recognised it only when it was the NEWEST row by timestamp, so a later
            # memo-suppressed `installable=0` re-measurement re-admitted a solved unit to
            # the next wave.  auto202_181808 spent two of its 50 slots that way
            # (main:auto_fn_80030144_text, main:auto_fn_8010B99C_text).  17 units are
            # masked; 8 have no installable_handoff row and were the ones re-selected.
            # ONLY A BARE-EXACT ROW PROVES A UNIT SOLVED.  `installable` is measured through
            # the cell's fixer chain, so a historical installable row usually means "a chain
            # reached the predicate" - an adoption.  Counting those as solved excluded 1,562
            # of 1,697 open units from every sweep (measured autoF11 pass 8:
            # installable_excluded=1562, selected=0, "no eligible unit in fresh or cycle
            # pool").  A bare row (post='true') is the only historical claim worth honouring;
            # the proof stage owns everything else.
            handed_off |= {r[0] for r in con.execute(
                "SELECT DISTINCT unit FROM candidate WHERE installable=1 "
                "AND COALESCE(asm_block,0)=0 "
                "AND LOWER(REPLACE(TRIM(COALESCE(post,'')),' ',''))='true'")}
        except sqlite3.Error:
            handed_off = set()
    out = []
    cycle_gated = False
    # DEFECT #2228: hoisted out of the cycle branch so the dry-lever gate can see it on
    # a pass that filled its whole --limit from the exhausted resweep pool.
    _exhausted_resweep = False
    informed_pool: set[str] = set()
    _uch: set[str] = set()
    pool_full = {f"{r['module']}:{r['name']}" for r in rows}
    # DEFECT #2239 (auto246_124121): `pool_full` still contains lane claims, installable
    # handoffs and blacklisted cells.  The zero-selection notice and the effective-exhaustion
    # test must count only cells the ladder can actually spend: auto246 reported one
    # unchained frontier cell whose sole survivor was already solved and handed off.
    spendable_pool = {f"{r['module']}:{r['name']}" for r in rows
                      if f"{r['module']}:{r['name']}" not in blocked
                      and f"{r['module']}:{r['name']}" not in live
                      and f"{r['module']}:{r['name']}" not in handed_off}
    # DEFECT #2155 (auto193_020049).  The close-frontier reopen only inspects units already
    # in `done`, so a FRESH age-only unit can own a live >=95% close cell that no gate
    # recognises as a lever.  The age guard then defers it and the top-up skips deferred
    # cells: __init_data and auto_fn_800B0074_text each held 4 live 100% cells while the
    # wave spent 467 levers on saturated bodies and ran ZERO close trials (the only stage
    # with a measured install yield).  Use the worker's own cell predicate and memo test,
    # via the same helper that ranks `--order close`, so no memoized or objective-equal
    # cell is invented as work.
    try:
        live_close_units = set(_live_close_cell_stats(con, rows)) & pool_full
    except Exception:  # noqa: BLE001 - a ranking hint must never stop a sweep
        live_close_units = set()
    blocked_full = {f"{r['module']}:{r['name']}" for r in rows
                    if r["name"] in blocked}
    for row in rows:
        full = f"{row['module']}:{row['name']}"
        if full in done or row["name"] in blocked or full in live or full in handed_off:
            continue
        out.append(row)
    # DEFECT #1921: report the deferral on a PRODUCTIVE pass too.  auto167 pass 1 made
    # gains while the same chronic unit was deferred; auto169 pass 2 selected it alone and
    # stopped dry.  The supervisor must publish the handoff in both cases, so the row is a
    # standalone notice rather than a field that only exists on a zero-selection pass.
    chronic_deferred = chronic & {f"{r['module']}:{r['name']}" for r in out}
    # DEFECT #1849: the close-frontier reopen used to print "4 reopened" and then silently
    # lose all four to the gates below.  Report which gate owns each dropped cell: a lane
    # claim or an installable handoff is a closed cell, not a failed reopen.
    close_dropped = {u for u in close_frontier & pool_full
                     if u not in {f"{r['module']}:{r['name']}" for r in out}}
    close_dropped_reasons = {
        "live_claim": sorted(close_dropped & live),
        "installable_handoff": sorted(close_dropped & handed_off),
        "source_wall": sorted(close_dropped & wall_blocked),
        "blacklist": sorted(close_dropped & blocked_full),
    }
    close_dropped_reasons = {k: v for k, v in close_dropped_reasons.items() if v}
    if close_dropped and getattr(args, "log_reopen", True):
        print("selection: %d close-frontier unit(s) dropped by gates: %s"
              % (len(close_dropped),
                 ", ".join(f"{k}={len(v)}" for k, v in close_dropped_reasons.items())),
              flush=True)
    # DEFECT #1932: AGE IS NOT A LEVER.  The fresh pool treats any candidate row older than
    # SEARCH_FRESH_HOURS as new work, but a re-derived body is not a new experiment.  auto174
    # passes 1-3 gained 7 material improvements and 3 installable handoffs, and their selected
    # sets owned unchained bodies in 47/50, 7/41 and 2/2 cases.  Pass 4 selected 50 units with
    # ZERO unchained bodies and ZERO spendable ledger evidence (900-4,380 prior tries each),
    # spent 1,850 trials / 404 s and reproduced the incumbent tuple on all 50.  The cycle
    # already applies NEW_INFO_CYCLE_ONLY; the primary pool must not bypass it.  When no fresh
    # unit owns a spendable lever but the wider pool does, hand the whole fresh slice to the
    # cycle so it ranks the informed/unchained units instead of re-deriving age-only work.
    age_deferred: set[str] = set()
    # DEFECT #2131 (auto188_181015): keep the units that own a SPENDABLE lever for the
    # shuffled top-up.  The age guard already computes them; without carrying the set forward
    # the top-up filled the remaining slots with cooled saturated units and re-derived tuples.
    shuffle_levers: set[str] = set()
    if (out and done and not explicit and not getattr(args, "force", False) and not windowed):
        try:
            _gate_last = {r[0]: r[1] for r in con.execute(
                "SELECT unit, MAX(ts) FROM candidate GROUP BY unit")}
            _gate_remeasured: set[str] = set()
            _gate_spendable = spendable_information_frontier_units(
                con, _gate_last, _gate_remeasured)
            _gate_levers = (((unchained or _units_with_unchained_bodies(con)) - chronic)
                            | _gate_spendable | (close_frontier & pool_full)
                            | live_close_units) & pool_full
            shuffle_levers = set(_gate_levers)
            _fresh_full = {f"{r['module']}:{r['name']}" for r in out}
            # A unit with NO candidate row is genuinely unsearched, not an age-only re-derivation.
            # auto143's top-up relies on that one fresh cell leading a small wave; deferring it
            # would send the whole wave into the cycle and break the cooled top-up rotation.
            _age_only = _fresh_full <= set(_gate_last)
            if _age_only:
                # DEFECT #1949: this was all-or-nothing.  auto181 pass 3 had exactly TWO
                # spendable unchained bodies in a 50-unit fresh slice; the old guard saw
                # `not (_fresh_full & _gate_levers)` fail and kept all 50, so 48 age-only
                # units were re-derived for 3,288.94 CPU-s / 1,478 compiles and 0 gains.
                # Keep only the cells that own a lever the worker can actually spend.
                age_deferred = _fresh_full - _gate_levers
                if age_deferred:
                    out = [r for r in out
                           if f"{r['module']}:{r['name']}" not in age_deferred]
                    if getattr(args, "log_reopen", True):
                        print(f"selection: {len(age_deferred)} age-only fresh unit(s) "
                              "withheld: no unspent body or ledger evidence; "
                              f"{len(out)} spendable unit(s) kept", flush=True)
        except Exception:  # noqa: BLE001 - a ranking guard must never stop a sweep
            pass
    # DEFECT #2241 (auto247_131757): `--limit 0` means "no rolling cap", not "one cell".
    # The cooled top-up below only ran for a POSITIVE limit, and the cycle branch below only
    # runs when `out` is EMPTY.  A pass whose primary pool held a single fresh cell therefore
    # never reached the informed/unchained frontier: auto247 selected 1 of the 5 units a
    # wall lane had just reopened, worked it, and stopped dry while the other four still
    # owned measurement-backed findings newer than their candidate row.  An uncapped pass
    # must spend the whole spendable frontier, so union it in beside the fresh head.  Age
    # is still not a lever: only spendable findings and unspent unchained bodies qualify,
    # and `done` keeps a recently searched unit out unless a newer finding re-opened it.
    if (out and not args.limit and not explicit and not windowed
            and not getattr(args, "force", False)):
        try:
            _ext_last = {r[0]: r[1] for r in con.execute(
                "SELECT unit, MAX(ts) FROM candidate GROUP BY unit")}
            _ext_informed = spendable_information_frontier_units(con, _ext_last)
        except Exception:  # noqa: BLE001 - an extension hint must never stop a sweep
            _ext_informed = set()
        _ext_unchained = (_uch_all - chronic) - done
        _gated_pool = {f"{r['module']}:{r['name']}" for r in rows}
        _ext_want = (((_ext_informed | _ext_unchained) & _gated_pool)
                     - handed_off - live)
        _ext_want = {u for u in _ext_want
                     if u.partition(":")[2] not in blocked}
        have = {f"{r['module']}:{r['name']}" for r in out}
        _ext_want -= have
        if _ext_want:
            by_unit = {f"{r['module']}:{r['name']}": r for r in rows}
            _ext_seed = str(getattr(args, "wave", "") or "")
            extra = [by_unit[u] for u in sorted(
                _ext_want, key=lambda u: _wave_shuffle_key(_ext_seed, u))]
            out = extra + out
            if getattr(args, "log_reopen", True):
                print(f"selection: {len(extra)} unspent informed/unchained unit(s) "
                      "added to the uncapped sweep", flush=True)
    if not out and done and not args.force and not explicit:
        # THE CYCLE. The freshness window exists so a pass does not re-spend on units it just
        # searched, but when it exhausts the fresh set the factory went idle at 33% matched
        # ("units: 0" passes) while thousands of units were still open. Sweep continuously:
        # drop the window and take the LEAST-recently-attempted units, still size-ascending
        # within the same age bucket, so the whole frontier is re-covered with whatever the
        # tools know now (yield ordering, new fixers, new priors). Respect no-net cooldown
        # units when possible so 0-net batches do not immediately recur.
        try:
            last = {r[0]: r[1] for r in con.execute(
                "SELECT unit, MAX(ts) FROM candidate GROUP BY unit")}
        except sqlite3.Error:
            last = {}
        # DEFECT #1827: the primary loop above drops `handed_off` units, but the cycle
        # rebuilt `base` from all rows.  auto154 passes 4/6/8/9 then re-swept 36 units
        # that had been installable since auto147/auto153 (worker reported 12 new
        # installables, the supervisor correctly netted 0) for >337 s and stalled.
        # A handoff is a closed cell, not an untried experiment: keep it out of the
        # fallback too, including the informed pool it ranks from.  --force and an
        # explicit unit leave `handed_off` empty and still override.
        base = [r for r in rows
                if f"{r['module']}:{r['name']}" not in blocked
                and f"{r['module']}:{r['name']}" not in live
                and f"{r['module']}:{r['name']}" not in handed_off]
        # A claimed or installable unit is a closed cell with its own gate: never hand
        # it off as repeat-unchained.  The cycle rebuilds `base` after the fresh pool,
        # so union instead of replacing the productive-pass deferrals above.
        chronic_deferred |= chronic & {
            f"{r['module']}:{r['name']}" for r in base}
        if handed_off and getattr(args, "log_reopen", True):
            print(f"cycle: {len(handed_off)} installable handoff unit(s) excluded "
                  "from the resweep", flush=True)
        aged = [r for r in base if f"{r['module']}:{r['name']}" not in no_gain]
        if not aged:
            aged = base
            cooled_msg = " (no non-cooled units available)"
        else:
            cooled_msg = f", excluding {len(no_gain & {f'{r['module']}:{r['name']}' for r in base})} no-net-cooled" if no_gain else ""
        # NEW-EVIDENCE GATE.  The cycle is a fallback for an exhausted fresh set, not a
        # licence to re-derive known tuples.  Keep only units whose ledger moved after
        # their last candidate row; when none moved, surface the exhaustion instead of
        # padding the wave (measured auto122_125836: 50/50 same tuple, 341.9 CPU-s,
        # 0 installs).  --force still re-sweeps everything by skipping this branch.
        if NEW_INFO_CYCLE_ONLY:
            cycle_gated = True
            # UNCHAINED-BODY EXPERIMENTS.  A size-equal body that was MEASURED and never
            # chained is already an untried ladder experiment, not a weaker second-class
            # tail behind timestamp-only re-sweeps.  auto160 pass 1 selected 3 informed
            # cells while 39 unchained bodies were eligible; the ladder below ranks the
            # unchained ones first once they are actually in the pool.  Exclude
            # installable handoffs: re-finding one is measured 0 net (auto95_135540).
            try:
                _uch = (unchained or _units_with_unchained_bodies(con)) - chronic
            except Exception:  # noqa: BLE001 - a fallback probe must never stop a sweep
                _uch = set()
            fresh = [r for r in base
                     if f"{r['module']}:{r['name']}" in _uch
                     and f"{r['module']}:{r['name']}" not in handed_off]
            # DEFECT #1912: rank only evidence the worker can spend.  The broad frontier
            # includes factory-authored findings and its own re-measurements; those rows
            # re-ranked the same six units in auto166 pass 2 for 78.2 CPU-s and no gain.
            remeasured: set[str] = set()
            informed_pool = spendable_information_frontier_units(con, last, remeasured)
            if remeasured and getattr(args, "log_reopen", True):
                print(f"selection: {len(remeasured)} unit(s) with a re-measured body "
                      "signature deferred (already spent by the previous wave)",
                      flush=True)
            # DEFECT #1919: `aged` is base minus no_gain.  The old code applied this gate
            # to `aged` first and only fell back to `base` when aged held NO informed unit,
            # so one non-cooled informed cell hid every cooled-but-spendable cell.  auto167
            # pass 2 had 28 spendable open units, 27 of them no-net-cooled, but selected
            # only 2 and stopped dry after 653.48 CPU-s.  Cooldown is a cost guard, not a
            # truth guard: spendable evidence newer than the last candidate row re-opens
            # the wall whether or not another uncooled informed unit exists.  Rank the
            # whole spendable base and report how many required the cooldown override.
            informed = [r for r in base
                        if f"{r['module']}:{r['name']}" in informed_pool]
            cooled_informed = [r for r in informed
                               if f"{r['module']}:{r['name']}" in no_gain]
            if cooled_informed:
                cooled_msg += (f" ({len(cooled_informed)} cooled by no-net but overridden "
                               "by spendable ledger evidence)")
            if informed:
                aged = list(informed)
                cooled_msg += f", {len(informed)} with newer ledger evidence"
                # DEFECT #1853: keep both kinds of new work.  Only add unchained bodies
                # that were not already selected by their newer ledger evidence.
                have = {f"{r['module']}:{r['name']}" for r in aged}
                extra = [r for r in fresh
                         if f"{r['module']}:{r['name']}" not in have]
                if extra:
                    aged.extend(extra)
                    cooled_msg += f", {len(extra)} unchained-body experiments"
            elif fresh:
                # UNCHAINED-BODY FALLBACK.  Measured auto125: after the informed OPEN pool
                # was consumed, 304 open units still owned unchained bodies and the sole
                # pass-1 gain (m9:tu_12_E8CC) came from one of them.
                aged = fresh
                cooled_msg += f", {len(fresh)} unchained-body experiments"
            else:
                aged = []
                if getattr(args, "log_reopen", True):
                    print("cycle: no unclaimed unit has newer ledger evidence "
                          "or unchained stored body; exhaustion surfaced "
                          "(SFA_NEW_INFO_CYCLE_ONLY=0 pads the sweep)", flush=True)
        # Exhausted/near-exhausted resweeps (few or no non-cooled units left) get deeper
        # budgets so repeat dispatches can try a different epoch instead of the same search.
        # Rotate order by wave to avoid re-selecting the same cooled slice in the same order.
        try:
            non_cooled = [r for r in base if f"{r['module']}:{r['name']}" not in no_gain]
            if (not aged) or (getattr(args, "limit", None) and len(non_cooled) < int(args.limit)):
                setattr(args, "_resweep_boost", True)
                _exhausted_resweep = True
        except Exception:
            _exhausted_resweep = False
        # DEFECT #2131: a wave-seeded permutation must survive the cycle even when the
        # non-cooled pool is large enough to skip the exhausted-resweep path.  Without this,
        # `shuffled` fell through to oldest-first/name order and every pass re-derived the
        # same lowest-name slice.
        if _exhausted_resweep or run_fresh_order:
            _wseed = getattr(args, "wave", "") or ""
            _best_seq = {}
            try:
                units_full = [f"{r['module']}:{r['name']}" for r in aged]
                # fetch in chunks to avoid overly large SQL
                for i in range(0, len(units_full), 400):
                    chunk = units_full[i:i+400]
                    q = "SELECT unit, MAX(COALESCE(seq_exact,-1)) FROM candidate WHERE unit IN (%s) GROUP BY unit" % (",".join("?"*len(chunk)))
                    for u, s in con.execute(q, chunk).fetchall():
                        _best_seq[u] = float(s if s is not None else -1.0)
            except Exception:
                _best_seq = {}
            def _headroom_tier(r):
                u = f"{r['module']}:{r['name']}"
                s = _best_seq.get(u, -1.0)
                # prefer mid/high-headroom units over near-ceiling in exhausted resweeps
                if s < 0:
                    return 0
                if s < 80.0:
                    return 0
                if s < 90.0:
                    return 1
                if s < 95.0:
                    return 2
                return 3
            aged.sort(key=lambda r: (
                _headroom_tier(r),
                _wave_shuffle_key(_wseed, f"{r['module']}:{r['name']}"),
                last.get(f"{r['module']}:{r['name']}", 0.0), r["text_size"], r["name"]))
            _order_msg = ("wave-rotated-headroom" if _exhausted_resweep
                          else "wave-shuffled")
        else:
            aged.sort(key=lambda r: (last.get(f"{r['module']}:{r['name']}", 0.0),
                                     r["text_size"], r["name"]))
            _order_msg = "oldest-first"
        out = aged
        if getattr(args, "log_reopen", True):
            print(f"cycle: fresh set searched ({len(done)}); re-sweeping {len(out)} units "
                  f"{_order_msg}{cooled_msg}", flush=True)
    if saturated and out:
        # Stable re-rank: keep the caller's order inside each tier.  DEFECT #2131: under
        # --order shuffled, a unit with a spendable ledger/body lever outranks the static
        # saturated tiers; the wave key still decides order inside that first tier.
        def _lever_tier(row):
            full = f"{row['module']}:{row['name']}"
            if run_fresh_order and full in shuffle_levers:
                return 0
            if full in saturated:
                return 0 if full in unchained else 2
            return 1
        out.sort(key=_lever_tier)
        n_first = sum(1 for r in out
                      if f"{r['module']}:{r['name']}" in saturated
                      and f"{r['module']}:{r['name']}" in unchained)
        print(f"selection: {len(saturated)} unit(s) saturated for the current chain; "
              f"{n_first} start from an UNCHAINED stored body and are ranked first "
              f"({len(unchained)} units own one)", flush=True)

    # Knowledge that arrived since the last pass goes first WITHIN the requested order:
    # the order is still ascending size (or the caller's value/sample), but a unit that
    # an explicit invalidation or a lane finding reopened is spent before more of the same.
    # `reopened_by_new_information` used to only subtract from `done`, so a finding put the
    # unit back in the pool but behind every smaller unit; six findings sat at sweep
    # positions 112-677.  A unit whose newest body is already exact is deferred: installing
    # it is the orchestrator's step, and sweeping it again only re-derives a green body.
    pending_exact: set[str] = set()
    try:
        pending_exact = {r[0] for r in con.execute(
            "SELECT c.unit FROM candidate c JOIN unit u "
            "  ON u.module=c.module AND u.name=c.name "
            "WHERE c.installable=1 AND u.status!='matched' "
            "  AND c.ts=(SELECT MAX(c2.ts) FROM candidate c2 WHERE c2.unit=c.unit)")}
    except sqlite3.Error:
        pending_exact = set()
    # A TU that is one or two members from closing is worth finishing before another
    # unrelated small function: the whole TU source becomes installable at once.  The
    # w_tujoin tables carry the joinable clusters (the 4,804-member ARAlloc pseudo-cluster
    # is excluded by the size bound).
    near_tu: set[str] = set()
    try:
        members: dict[str, list[str]] = {}
        for tu, member in con.execute(
                "SELECT m.tu, m.member FROM w_tujoin_tu_member m "
                "JOIN w_tujoin_tu t ON t.tu=m.tu "
                "JOIN unit u ON u.module||':'||u.name=m.member "
                "WHERE t.members BETWEEN 2 AND 64 AND u.status!='matched'"):
            members.setdefault(tu, []).append(member)
        for tu, mems in members.items():
            if len(mems) <= 2:
                near_tu.update(mems)
    except sqlite3.Error:
        near_tu = set()
    priority = stale_units | reopened | close_frontier | live_close_units
    if priority or pending_exact or near_tu:
        # DEFECT #2131: `shuffled` is a permutation WITHIN evidence tiers, not an excuse to
        # spend a slot on an age-only unit ahead of a finding/invalidation/close-frontier cell.
        # `--order sample` stays untouched because it is the repeatable validation sample.
        if args.order != "sample" and not explicit:
            def _tier(row):
                full = f"{row['module']}:{row['name']}"
                if full in priority:
                    return 0
                if full in near_tu:
                    return 1
                return 3 if full in pending_exact else 2
            out.sort(key=_tier)
    # DEFECT #2166: remember which slots the top-up had to fill from the cooled/saturated
    # fallback.  A shuffled pass with those cells has no fresh lever of its own; like a
    # starved tail it must CREATE a lever before spending the sweep, not stop dry after it.
    cooled_fill: set[str] = set()
    if (args.limit and len(out) < args.limit and not explicit and not windowed
            and (run_fresh_order or not cycle_gated)):
        # A pass with very few eligible units (e.g. 1 after installable/fresh filtering)
        # wastes supervisor cycles and triggers stop/restart churn on 0-net tiny passes.
        # Top up from the ordered pool, preferring units not in the freshness/no-net
        # cooldown sets, then allowing them as fallback; still exclude this-wave results,
        # installable/handed-off, live claims, blocked.
        # DEFECT #2164 (auto199_123648): the cycle used to bypass this branch entirely, so a
        # shuffled pass with a five-cell informed tail selected 5 of the requested 50 units
        # and stopped dry after 302 compiles on terminal walls.  Shuffled is the operator's
        # fresh-50 rolling contract; keep the cycle's informed/unchained rows at the front
        # and fill the rest through the wave-keyed rotation below.  Non-shuffled passes keep
        # the old small informed tail and its effective-exhaustion notice.
        try:
            wave_done = {r[0] for r in con.execute(
                "SELECT unit FROM candidate WHERE wave=?", (args.wave,))}
        except sqlite3.Error:
            wave_done = set()
        have = {f"{r['module']}:{r['name']}" for r in out}
        # DEFECT 1600 (auto143, 2026-11-22).  This top-up used to walk `rows` in the caller's
        # STATIC P(install) order, so every wave re-added the same highest-P cooled units:
        # 33 of 50 were identical across the four dry waves and 0 owned an unchained stored
        # body even though 2,064 open units do.  The unchained/rotation logic lives only in
        # the `if not out` cycle branch, which never runs while any fresh unit remains.
        # Put untried unchained-body experiments first (measured auto125: the sole pass-1
        # gain was one of them), then rotate the rest by wave seed so successive passes
        # spend different cooled units instead of re-deriving the same tuples.
        _wseed = getattr(args, "wave", "") or ""
        # DEFECT #2131: the old cooled top-up only preferred unchained bodies.  auto188 pass 1
        # had 2 spendable units and 47 age-only units, then filled the rest by raw wave key and
        # spent 6,748.63 CPU-s re-deriving saturated tuples for 0 gains.  Under `shuffled`, put
        # every unit with a live body/ledger lever first, then unchained bodies, then the rotated
        # remainder.  This preserves a fresh 50 each pass without spending slots on age-only work.
        def _topup_tier(row):
            full = f"{row['module']}:{row['name']}"
            if full in shuffle_levers:
                return 0
            if full in unchained:
                return 1
            return 2
        cooled_rows = sorted(rows, key=lambda r: (
            _topup_tier(r), _wave_shuffle_key(_wseed, f"{r['module']}:{r['name']}")))
        def _append_topup(allow_cooled: bool) -> None:
            # NON-SHUFFLED keeps the original two-pass contract: uncooled rows keep the
            # caller's static order, only the cooled fallback rotates by wave (defect 1600).
            # SHUFFLED uses the tiered, wave-keyed order for both passes so a dry wave cannot
            # refill itself with insertion-order saturated units (defect #2131).
            for row in (cooled_rows if (allow_cooled or run_fresh_order) else rows):
                if len(out) >= args.limit:
                    return
                full = f"{row['module']}:{row['name']}"
                if full in have or full in wave_done or row["name"] in blocked or full in live:
                    continue
                if full in handed_off or full in age_deferred:
                    continue
                if not allow_cooled and (full in done or full in no_gain):
                    continue
                out.append(row)
                have.add(full)
                if allow_cooled:
                    cooled_fill.add(full)
        _append_topup(False)
        if len(out) < args.limit:
            _append_topup(True)
    if not out and getattr(args, "log_reopen", True):
        # DEFECT #1849/#1855: one machine-readable row, not three silent dry revives.
        # auto161 pass 2 had 900 live claims over a 929-unit pool: the information
        # frontier was fine, the CLAIM gate owned every cell.  Name it so the supervisor
        # can serve the lane-scoped pass instead of blaming the frontier.
        claimed_pool = live & pool_full
        claim_starved = (bool(claimed_pool)
                         and len(claimed_pool) >= max(1, len(pool_full) // 2)
                         and len(claimed_pool) >= len(handed_off & pool_full))
        reason = ("live lane claims dominate" if claim_starved else
                  ("new-info cycle exhausted" if cycle_gated
                   else "no eligible unit in fresh or cycle pool"))
        # #2269: an exhausted run-fresh pool means the run has covered every open unit.
        # Name it so the supervisor stops cleanly instead of retrying a lever seed against
        # work this run already did.  Name the ORDER too: both `shuffled` and `fresh` are
        # covering walks, and the operator reads this line to pick the next prefix.
        run_fresh_empty = bool(getattr(args, "_run_fresh_empty", False))
        if run_fresh_empty:
            reason = (f"run sweep complete (--order {getattr(args, 'order', 'fresh')}): "
                      f"all {int(getattr(args, '_run_fresh_skipped', 0) or 0)} "
                      "eligible unit(s) were already worked in this run; "
                      "start a new --prefix to sweep them again")
        print(json.dumps(selection_exhaustion_payload(
            reason=reason,
            close_frontier=close_frontier,
            close_dropped=close_dropped_reasons,
            wall_blocked=wall_blocked,
            handed_off=handed_off,
            live=live,
            done=done,
            informed=informed_pool & spendable_pool,
            unchained=_uch & spendable_pool,
            unchained_pool=_uch & spendable_pool,
            cycle_gated=cycle_gated,
            selected=set(),
            claim_starved=claim_starved,
            effective_exhaustion=run_fresh_empty,
            chronic_repeat_deferred=chronic_deferred,
            pool_before_wall_gate=pool_before_wall_gate,
            wall_exempted=len(wall_exempted),
            pool_after_wall_gate=pool_after_wall_gate,
            wall_gate_composition={
                k: v & pool_names_wall for k, v in wall_gate_composition.items()})), flush=True)
    if args.limit:
        out = out[:args.limit]
    # DEFECT #1852/#1853: a populated pass can still be effectively exhausted, but ONLY
    # when the eligible pool has no untried experiment left.  auto160 pass 1 selected a
    # 3-unit informed tail while `unchained_pool=39`; stopping there would have discarded
    # 39 measured bodies that had never been chained.  Require BOTH the selected tail and
    # the whole eligible unchained pool to be empty of new work.  A gain in the pass is
    # still judged by pass_progress, so this never suppresses real progress.
    selected_full = {f"{r['module']}:{r['name']}" for r in out}
    eligible_informed = informed_pool & spendable_pool
    eligible_unchained = unchained & spendable_pool
    selected_unchained = unchained & selected_full
    # DEFECT #1920: the #1852/#1853 guard only recognized a tail selected from the
    # INFORMED pool.  auto167/auto168 pass 2 selected 2/1 units from the UNCHAINED-BODY
    # FALLBACK with zero gate-filtered informed cells and published no notice, so the
    # supervisor's dry stop row said selection_exhaustion=null.  main:fn_801BA460 paid
    # 40 tries / 45.9 CPU-s for the same 73.58 tuple it already had in seven waves.
    # Rank the gate-filtered cycle pools, not the broad pool that still contains wall,
    # handoff and claim cells: a fallback-only tail is exhaustion only when there were
    # no spendable informed cells and the entire gate-filtered unchained pool fit in
    # the tail.  A pass with 39 eligible bodies (auto160) stays open under this test.
    cycle_informed = ({f"{r['module']}:{r['name']}" for r in informed}
                      if cycle_gated else set())
    cycle_fresh = ({f"{r['module']}:{r['name']}" for r in fresh}
                   if cycle_gated else set())
    informed_tail = (
        selected_full <= eligible_informed
        and not selected_unchained
        and not eligible_unchained
    )
    selected_fresh = cycle_fresh & selected_full
    starved_tail = (
        not cycle_informed
        and bool(selected_fresh)
        and len(cycle_fresh) <= EFFECTIVE_EXHAUSTION_MAX_UNITS
    )
    effective_exhaustion = (
        cycle_gated
        and bool(out)
        and len(out) <= EFFECTIVE_EXHAUSTION_MAX_UNITS
        and (informed_tail or starved_tail)
    )
    # DEFECT #1926: emitting the notice was too late - auto171 pass 2 still handed the
    # sole 1-of-1 fallback unit to the worker and paid 543.2 s / 211 tries to reproduce
    # the same 82.80 tuple it already owned in four earlier waves.  A starved tail has
    # no spendable experiment: withhold it, and publish it as one lane handoff BEFORE
    # any compile budget is paid.  The informed-tail case (#1852) is left alone; its
    # newer ledger evidence is still a live re-sweep and the supervisor's dry stop
    # already handles repeated zero-net passes.
    withheld_tail = bool(effective_exhaustion and starved_tail)
    # DEFECT #2166 (auto200_131437): the seeder gate only saw `not out` and a <=3-unit
    # starved tail.  A shuffled pass that TOPPED UP to the requested 50 from 313 no-net-cooled
    # cells therefore swept 100 units, spent 844 real levers and 1,410 memo hits, published
    # zero gains, and stopped dry - while the wall units still owned 176-598 unspent tier-1
    # donor lines.  Filling the rolling 50 from cooled cells is the same starvation signal:
    # seed the cells about to be swept before the budget is paid.  Non-shuffled passes keep
    # the old small-tail contract and its effective-exhaustion notice.
    # DEFECT #2228: the same starvation signal arrives WITHOUT a cooled top-up when the
    # fresh set is exhausted and the cycle fills a full --limit from its informed/unchained
    # tail in wave-rotated-headroom mode.  auto231/232/233 each selected 10 such cells,
    # spent 125-156 levers re-deriving the same tuples under an unchanged inputs_epoch,
    # and stopped dry; the seeders existed but were never called because `out` was full
    # and `cooled_fill` was empty.  An exhausted resweep has no fresh experiment to spend,
    # so it must create one before the budget is paid, exactly like a cooled fill.
    need_lever_seed = (run_fresh_order
                       and (bool(cooled_fill) or _exhausted_resweep))
    # DEFECT #2252 (auto249_200211, 2026-12-01): the signals above are both "the pass has
    # nothing worth sweeping", but the wall gate can starve a pass that still has cells.
    # Measured on the live DB that pass: 748 units deferred as source-wall handoffs,
    # `wall_exempted` 0 (no OPEN unit owned an UNSPENT unchained body - 154 were chronic
    # repeat-spend and every non-chronic unchained owner was already spent or handed off),
    # 44 cells survived the gate, and the pass selected 2 while 692 of those wall cells had
    # a seedable incumbent body and `_stored_cell_seed_order` returned none.  The piece
    # seeder is the ONLY lever that can create a body for them, and it never ran: `out` was
    # not empty and the order was not shuffled.  An UNCAPPED pass (`--limit 0`) declares
    # capacity for the whole frontier, so a selection smaller than the worker pool is
    # starvation - and starvation is when a lever must be CREATED, not when the pass is
    # allowed to call itself exhausted.
    if (not args.limit and not explicit and not getattr(args, "force", False)
            and not windowed):
        _starve_floor = max(4, int(getattr(args, "workers", 1) or 1))
        if len(out) < _starve_floor:
            need_lever_seed = True
    # The forced whole-corpus pass is never "starved" by cell count (it selects every
    # open unit), but it is starved of LEVERS: the wall gate that would have deferred a
    # terminal cell is off, so the sweep re-derives the same tuple.  Seed the wall cells
    # explicitly before that budget is paid.
    if force_seed and seed_wall_pool:
        need_lever_seed = True
    # DEFECT #1933: a dry pass is the moment to CREATE a lever, not to declare the pool
    # exhausted.  auto175 pass 2 selected 0 units while 209 wall-deferred units still
    # owned residual bodies; none of those levers was spendable by the ladder, but the
    # piece corpus can name a source line that fixes a residual word and `experiment`
    # can publish the resulting body.  Seed only on a dry/starved pass, never on a
    # productive one, and never for an explicit/forced/plan request.
    seeded: list[str] = []
    # #2233: hoisted out of the seed branch so the late backfill below can reuse them.
    wave_name = str(getattr(args, "wave", "") or "")
    # A forced whole-corpus pass keeps `wall_blocked` empty (the gate is deliberately
    # off), so the seeders must use the separately computed wall pool.  A normal pass
    # keeps the exact same set the selection gate withheld.
    seed_pool = seed_wall_pool if force_seed else wall_blocked
    bag_walls = terminal_bag_source_walls(con, seed_pool)
    if ((withheld_tail or not out or need_lever_seed) and not explicit
            and (not getattr(args, "force", False) or force_seed)
            and not getattr(args, "plan", False)
            and not getattr(args, "_no_seed", False)):
        # DEFECT #2257: a forced whole-corpus pass meets the whole wall population, so it
        # buys the larger seed budget; every other pass keeps the everyday top-up.
        piece_budget = _piece_seed_budget(force_seed)
        seed_units = _stored_cell_seed_order(con, seed_pool, bag_walls)
        # DEFECT #1951: a starved tail is withheld because it has no spendable lever, but
        # the seed pool was built ONLY from wall/age cells - never from `selected_full`.
        # auto183_063717 withheld 3 unchained-body units, then spent its seed budget on 3
        # DIFFERENT wall units that published nothing, so selected=0 and the pass was dry.
        # Seed the withheld units FIRST: they are the cells this pass wants to work, and a
        # published donor-line body is the lever that lets the next pass spend them.  They
        # also get the first PIECE_SEED_MAX_UNITS slots, which is the whole piece budget.
        if withheld_tail or (need_lever_seed and not force_seed) or _exhausted_resweep:
            # #1951: seed the withheld tail first.  #2166/#2228: seed the slots of a filled
            # shuffled pass with no fresh lever first - cooled top-ups and exhausted-resweep
            # cells are the same thing from the ladder's point of view.  #2252: a starved
            # UNCAPPED pass has the same claim - the two cells it did select are the cells
            # it wants to work, so they take the first seed slots too.  A forced whole-corpus
            # pass does not come through here: its selected set is the entire corpus and
            # would swamp the wall ranking built below.
            preferred = (selected_full if (withheld_tail or _exhausted_resweep
                                           or (need_lever_seed and not force_seed))
                         else cooled_fill)
            seed_units = [u for u in sorted(preferred) if u not in set(seed_units)] + seed_units
        have_seed = set(seed_units)
        # DEFECT #1949: the 48 leverless cells withheld above must not be stranded.  A wall
        # already has a lane handoff; an age-only withheld cell has none, so give it the
        # first piece-seed trials on a dry pass.  `piece_lever_seed` publishes a new body,
        # which is the lever that makes the next pass able to spend that unit.
        # DEFECT #2160: the old `age_deferred ++ wall` order let a three-unit budget
        # spend every piece trial on age-only cells with no compatible donor while the
        # source-wall tail owned 161 units with size-equal donor bodies.  Interleave
        # the two sources so the raised PIECE_SEED_MAX_UNITS budget reaches both.
        _age_seed = [u for u in sorted(age_deferred) if u not in have_seed]
        _wall_seed = [u for u in _wall_seed_order(con, seed_pool)
                      if u not in have_seed]
        seed_units.extend(_interleave_seed_units(_age_seed, _wall_seed))
        have_seed = set(seed_units)
        # DEFECT #2133: preflight the pool before either seeder spends a slot.  A dry wave
        # must not re-pay compiles on an incumbent that never built; auto189's first six
        # stored cells and first three piece trials were all built=0 / seq=0 m4 bodies.
        preflighted = _seedable_units(con, seed_units)
        if len(preflighted) != len(seed_units):
            print(f"selection: seed preflight skipped "
                  f"{len(seed_units) - len(preflighted)} unit(s) with an unbuildable "
                  f"incumbent body", flush=True)
        seed_units = preflighted
        # A stored cell is a memo hit on its own recipe: spend it FIRST, then fall back to
        # donor-line edits.  Both publish through `experiment`, so a seeded unit is always
        # a new measured body, never a re-derivation of the incumbent tuple.
        seeded = stored_cell_lever_seed(con, seed_units, wave_name,
                                        bag_walls=bag_walls)
        if not seeded:
            # #2226: the stored seeder failed, so price the units whose incumbent source
            # actually shares lines with the cross-unit corpus first.  A bare stored-cell
            # order spends the whole piece budget on terminal wrong-bag walls.
            piece_units = _piece_corpus_seed_order(con, seed_units)
            # DEFECT #2229: the corpus ranking must not demote the cells this pass already
            # selected.  #2228 prepends them to `seed_units`, but auto235_223130 then ranked
            # main:tu_d10/tu_d15/tu_c16 into all eight piece slots; those cells were memoized
            # terminal SOURCE-wall verdicts, so the seeder published nothing and the ten
            # selected cells were swept with no new lever at all (637 compiles, dry).  A
            # stable partition keeps the selected/cooled head ahead of the corpus-ranked
            # tail; the corpus order inside the tail is unchanged.
            if (withheld_tail or need_lever_seed) and not force_seed:
                _seed_head = [u for u in seed_units
                              if u in selected_full or u in cooled_fill]
                if _seed_head:
                    _head_set = set(_seed_head)
                    piece_units = _seed_head + [u for u in piece_units
                                                if u not in _head_set]
            if piece_units != seed_units:
                print(json.dumps({"kind": "piece_corpus_seed_order",
                                  "wave": wave_name,
                                  "budget": piece_budget,
                                  "units": piece_units[:piece_budget]}), flush=True)
            # DEFECT #2257: the slice IS the budget (`piece_lever_seed` prices what it is
            # given), so a forced pass can buy 32 attempts instead of 8.
            piece_units = piece_units[:piece_budget]
            seeded = piece_lever_seed(con, piece_units, wave_name)
    if seeded:
        seeded_set = set(seeded)
        seeded_rows: list[dict] = []
        for unit in seeded:
            try:
                module, name = unit.split(":", 1)
                row = con.execute(
                    "SELECT module, name, status, text_size, functions FROM unit "
                    "WHERE module=? AND name=?", (module, name)).fetchone()
            except (sqlite3.Error, ValueError):
                row = None
            if row is not None:
                seeded_rows.append(dict(row))
        out = seeded_rows + [r for r in out
                             if f"{r['module']}:{r['name']}" not in seeded_set]
        # #2166: a seeded wall cell outside the selected set must not inflate a full pass
        # beyond the operator's rolling limit.  Seeded rows are at the front, so truncation
        # drops the oldest unseeded work, never the new lever.
        if args.limit and len(out) > args.limit:
            out = out[:args.limit]
        # The new body is a real lever: don't publish the old tail as spent work and
        # don't emit a starvation notice for a pass that now has work to do.
        withheld_tail = False
        effective_exhaustion = False
    # DEFECT #2232: the seeders write their terminal memos AFTER the top-of-selection
    # gate ran.  Four cells selected by auto239 were proved to be source-section walls
    # during that selection and still consumed 471.6 CPU-s of text-only levers.  Refill
    # those slots from the already-gated pool using the same skip rules as the fresh
    # selection (done / claims / handoffs / deferred levers / blacklist).  This sits at
    # the outer level: a seeder that publishes nothing still writes its verdict memo.
    # DEFECT #2242 (op10_1, 2026-12-01): an EXPLICIT/FORCED request is a decision, and it
    # already overrides this same wall set at the gate above.  Honouring it only at the
    # gate dropped 5 of the operator's 10 named cells (the pass ran 5, logged "replaced
    # from the gated pool" although every replacement had to come from the same explicit
    # list) and left the wave unattributable.  A forced request pays the re-derivation so
    # the operator learns the wall still holds under the current tool clock.
    fresh_walls = (set() if explicit or getattr(args, "force", False)
                   else seeder_section_wall_units(con))
    # `done` and `no_gain` are freshness/cooldown hints, not hard gates: the cycle already
    # overrode both to fill `out`, so a replacement drawn from the same gated `rows` pool
    # must be allowed to use them too (otherwise a shuffled pass loses the freed slot).
    _wall_skip = (set(live) | set(handed_off) | set(age_deferred)
                  | set(chronic_deferred))
    _before_backfill = {f"{r['module']}:{r['name']}" for r in out}
    out, fresh_wall_doomed = backfill_seeder_walls(
        out, rows, fresh_walls, _wall_skip, blocked)
    if fresh_wall_doomed and getattr(args, "log_reopen", True):
        print(f"selection: {len(fresh_wall_doomed)} cell(s) proved source-section "
              "walls by this pass's seeder replaced from the gated pool", flush=True)
    # DEFECT #2233: a replacement that arrives after the seeders ran is an unseeded cell.
    # auto240_082540 backfilled six cells and then swept eight of ten cells with no fresh
    # body.  Offer the late cells the same stored-cell/seed ladder before returning.
    _late = [f"{r['module']}:{r['name']}" for r in out
             if f"{r['module']}:{r['name']}" not in _before_backfill]
    _late_published: list[str] = []
    if _late:
        _late_published = reseed_backfilled_units(
            con, _late, wave_name, bag_walls,
            log=bool(getattr(args, "log_reopen", True)))
        if _late_published and getattr(args, "log_reopen", True):
            print(f"selection: {len(_late_published)} late backfill cell(s) "
                  "received a fresh lever seeder body", flush=True)
    # DEFECT #2158: a source wall from cells the close stage ALREADY priced must not hide
    # cells it did not reach.  Both dry seeders only publish donor-line bodies; when they
    # publish nothing they used to leave a 0-unit wave while live 100% close cells were
    # still in the ledger.  Spend those cells directly instead of stopping dry.
    close_fallback: set[str] = set()
    close_stats: dict[str, tuple[int, float]] = {}
    all_rows: list[dict] = []
    if (not seeded and (withheld_tail or not out) and not explicit
            and not getattr(args, "force", False) and not getattr(args, "plan", False)):
        try:
            all_rows = [dict(r) for r in con.execute(
                "SELECT module, name, status, text_size, functions FROM unit "
                "WHERE status IN ('asm','needs-tu') AND text_size>0")]
            close_stats = _live_close_cell_stats(con, all_rows)
            close_fallback = close_reverify_fallback_units(
                con, all_rows, handed_off, live, blocked, wall_blocked,
                terminal_bag_source_walls(con, wall_blocked),
                terminal_section_source_walls(con, wall_blocked))
        except Exception:  # noqa: BLE001 - a fallback hint must never stop a sweep
            close_fallback = set()
        if close_fallback:
            by_unit = {f"{r['module']}:{r['name']}": r for r in all_rows}
            extra = [by_unit[u] for u in sorted(
                close_fallback,
                key=lambda u: (-close_stats.get(u, (0, 0.0))[1],
                               -close_stats.get(u, (0, 0.0))[0], u))
                if u in by_unit]
            out = extra + [r for r in out
                           if f"{r['module']}:{r['name']}" not in close_fallback]
            withheld_tail = False
            effective_exhaustion = False
            if getattr(args, "log_reopen", True):
                print(json.dumps({
                    "kind": "live_close_reverify_fallback",
                    "wave": str(getattr(args, "wave", "") or ""),
                    "units": sorted(close_fallback),
                    "cells": {u: list(close_stats[u]) for u in sorted(close_fallback)},
                }, indent=1, default=str), flush=True)
    if withheld_tail:
        chronic_deferred |= selected_full
        out = []
    if effective_exhaustion and getattr(args, "log_reopen", True):
        print(json.dumps(selection_exhaustion_payload(
            reason=("tiny unchained-body fallback with no informed lever"
                    if starved_tail else
                    "tiny informed cycle tail with no unchained body"),
            close_frontier=close_frontier,
            close_dropped=close_dropped_reasons,
            wall_blocked=wall_blocked,
            handed_off=handed_off,
            live=live,
            done=done,
            informed=cycle_informed if starved_tail else eligible_informed,
            unchained=selected_fresh if starved_tail else selected_unchained,
            unchained_pool=cycle_fresh if starved_tail else eligible_unchained,
            cycle_gated=True,
            selected=selected_full,
            effective_exhaustion=True,
            chronic_repeat_deferred=chronic_deferred,
            pool_before_wall_gate=pool_before_wall_gate,
            wall_exempted=len(wall_exempted),
            pool_after_wall_gate=pool_after_wall_gate,
            wall_gate_composition={
                k: v & pool_names_wall for k, v in wall_gate_composition.items()})), flush=True)
    if chronic_deferred and getattr(args, "log_reopen", True):
        # DEFECT #1921: independent of exhaustion.  A productive pass (auto167 pass 1:
        # 7 material gains and 29 selected) is the common case and must still publish
        # the one-shot handoff, or the next pass ranks the same spent lever again.
        print(json.dumps({"kind": "chronic_repeat_deferred",
                          "units": sorted(chronic_deferred),
                          "wave": str(getattr(args, "wave", "") or "")}), flush=True)
    # DEFECT #2256: hand the gate's wall verdict to the worker as a stage skip for the
    # cells it proved terminal.  The seeder is the only mechanism that can CREATE the body
    # a wall needs, so a cell whose body was published this pass (early, late backfill, or
    # the seeded rows prepended above) keeps the full ladder and its last mile.
    #
    # DEFECT #2269: the skip is now scoped to the body the wall was measured on.  #2256
    # priced it against the selection body and never re-read it, so a cell whose
    # acquire/prior/recipe/flags rung produced a NEW body in this pass still skipped the
    # last mile - the only body those rungs exist to create.  The worker re-checks
    # `skip_stages_sha1` against its live best body and disarms the skip when they differ;
    # a unit with no known wall body keeps the unconditional skip.
    if forced_pass and wall_cells:
        _fresh_bodies = set(seeded or ()) | set(_late_published or ())
        _skip_stages = ["post", "shape"]
        try:
            _wall_sha = wall_body_shas(con)
        except Exception:  # noqa: BLE001 - a skip hint must never stop a forced sweep
            _wall_sha = {}
        _skipped_units: list[str] = []
        _scoped_units = 0
        for row in out:
            full = f"{row['module']}:{row['name']}"
            if full in wall_cells and full not in _fresh_bodies:
                row["skip_stages"] = list(_skip_stages)
                sha = _wall_sha.get(full) or ""
                if sha:
                    row["skip_stages_sha1"] = sha
                    _scoped_units += 1
                _skipped_units.append(full)
        if _skipped_units and getattr(args, "log_reopen", True):
            print(json.dumps({"kind": "forced_pass_wall_stage_skip",
                              "wave": wave_name,
                              "units": len(_skipped_units),
                              "stages": _skip_stages,
                              "scoped_to_wall_body": _scoped_units}), flush=True)
    return out


def claim_reserve_units(con: sqlite3.Connection, args,
                        selected: list[str]) -> list[str]:
    """A disjoint second selection, queued behind `selected` for claim-race losses.

    auto179_034220 selected 50 units, but a lane claimed 45 before the workers reached
    them; only 5 units ran (2 micro gains, 0 material, 747.5 s).  The existing
    `cancel_claimed_pending` guard stops wasted worker startups once a race is seen, but
    it does not refill the queue.  Re-running selection with the primary units excluded
    gives the executor unclaimed replacements without touching lane leases or the primary
    wave's attribution.
    """
    if (getattr(args, "include_claimed", False) or getattr(args, "units", None)
            or getattr(args, "plan", False) or not getattr(args, "limit", 0)):
        return []
    try:
        reserve_args = argparse.Namespace(**vars(args))
        reserve_args.exclude = set(selected)
        reserve_args.log_reopen = False
        # #2166: the reserve is an advisory refill, not a second dry-pass recovery.  Without
        # this the same wave priced two independent seed budgets (stored + piece) and could
        # publish bodies for units outside the primary 50.
        reserve_args._no_seed = True
        reserve = select_units(con, reserve_args)
    except Exception as exc:  # noqa: BLE001 - reserve work is advisory, never fatal
        print(json.dumps({"kind": "claim_reserve",
                          "error": f"{type(exc).__name__}: {exc}"[:200]}), flush=True)
        return []
    have = set(selected)
    out: list[str] = []
    for row in reserve:
        full = f"{row['module']}:{row['name']}"
        if full in have:
            continue
        have.add(full)
        out.append(full)
    if out:
        print(json.dumps({"kind": "claim_reserve", "selected": len(selected),
                          "queued": len(out), "wave": str(getattr(args, "wave", "") or "")}),
              flush=True)
    return out


class ClaimReserveQueue:
    """Refill lost slots from one lazy, disjoint reserve selection.

    DEFECT #2167: the old executor queued a full second `args.limit` selection BEFORE any
    worker ran.  auto200_131437 and auto201_155450 both recorded `selected=50, reserve=50,
    queued=100` with `skipped_claimed=0`, so a "50 rolling units" pass swept 100 and paid
    double the compile budget.  DEFECT #1947 still needs replacements when a lane takes a
    selected unit mid-wave: queue them one-for-one against observed losses instead.

    The reserve selection is made once, on the first loss.  Each later loss consumes the
    next unclaimed unit from that same pool, so the wave measures at most `limit` distinct
    units even under a claim race, and a no-race pass never prices a second selection.
    """

    def __init__(self, con: sqlite3.Connection, args, selected: list[str],
                 job_for, submit) -> None:
        self.con = con
        self.args = args
        self.selected = list(selected)
        self.job_for = job_for
        self.submit = submit
        self.disabled = bool(getattr(args, "include_claimed", False)
                             or getattr(args, "units", None)
                             or getattr(args, "plan", False)
                             or not getattr(args, "limit", 0))
        self.pool: list[str] = []
        self.next = 0
        self.lost = 0
        self.submitted = 0
        self._selected_pool = False

    def note_loss(self, count: int = 1) -> int:
        """Record claim losses and submit that many replacements; return submissions."""
        if self.disabled or count <= 0:
            return 0
        self.lost += count
        added = 0
        while self.submitted < self.lost:
            if not self._selected_pool:
                self._selected_pool = True
                try:
                    self.pool = claim_reserve_units(self.con, self.args, self.selected)
                except Exception:  # noqa: BLE001 - advisory: already guarded in the helper
                    self.pool = []
            if self.next >= len(self.pool):
                break
            unit = self.pool[self.next]
            self.next += 1
            self.submit(self.job_for(unit))
            self.submitted += 1
            added += 1
        return added


def _rel(path: str | None) -> str | None:
    if not path:
        return path
    p = Path(path)
    try:
        return str(p.resolve().relative_to(ROOT))
    except (ValueError, OSError):
        return str(p)


def _retry_write(fn, attempts: int = 4):
    """Run a small DB write, retrying a locked/busy database instead of failing the worker."""
    for i in range(attempts):
        try:
            return fn()
        except sqlite3.OperationalError as exc:
            if i == attempts - 1 or not any(k in str(exc).lower()
                                           for k in ("locked", "busy")):
                raise
            time.sleep(0.5 * (i + 1))
    return None


def persist(con: sqlite3.Connection, wave: str, out: dict) -> None:
    best = out.get("best") or {}
    unit = out["unit"]
    now = time.time()
    _retry_write(lambda: _persist_once(con, wave, out, best, unit, now))


def _persist_once(con, wave, out, best, unit, now) -> None:
    # A transcript is never installable, whatever the predicate returned: the submit
    # guard refuses it, and a row that says otherwise is handed to an installer.
    installable = bool(best.get("installable")) and not best.get("asm_block")
    # A candidate row is the wave's BEST answer for the unit, not its last attempt.  A retry
    # inside one wave re-measures the same source under a different chain and can come back
    # worse, and the upsert below takes `excluded.*` unconditionally - so the later attempt
    # won.  Measured on proof_bag100b: 16 of 100 rows persisted a body worse than one the
    # same wave had already measured from the SAME source (same sha1, higher seq/folded).
    # Those rows are what the drain and the next wave start from, so the loss compounds.
    # Keep the better row and update only the bookkeeping that is about the attempt.
    if best:
        prior = con.execute(
            "SELECT size_equal, multiset_equal, seq_exact, folded_exact, residual_blocks "
            "FROM candidate WHERE wave=? AND unit=?", (wave, unit)).fetchone()
        if prior is not None:
            old = cand_search.objective({"size_equal": prior[0], "multiset_equal": prior[1],
                                         "seq_exact": prior[2], "folded_exact": prior[3],
                                         "residual_blocks": prior[4]})
            new = cand_search.objective(best)
            if new < old or (new == old and not installable):
                # Worse than what this wave already holds: keep the stored tuple, record
                # only that the attempt happened (trials/cost/ts drive the freshness window).
                con.execute(
                    "UPDATE candidate SET trials=?, cost_s=?, ts=? WHERE wave=? AND unit=?",
                    (len(out.get("ledger") or []), out.get("cost_s") or 0.0, now, wave, unit))
                skip_upsert = True
            else:
                skip_upsert = False
        else:
            skip_upsert = False
    else:
        skip_upsert = False
    if not skip_upsert:
        # MONOTONICITY: never record this wave's unit result below the best candidate
        # already known globally. Regressions (e.g. measured in auto92_125754/auto93_131428
        # for units whose prior global best was higher) waste waves and hide progress.
        # Carry forward the global best row's core fields when it is better than `best`.
        if best:
            try:
                g = con.execute(
                    "SELECT path, sha1, suffix, compiler, flags, post, built, size_equal, "
                    "multiset_equal, seq_exact, folded_exact, positional_pct, residual_blocks, "
                    "installable, not_installable, residual_json, residual_class, blocker, "
                    "asm_block, source_kind FROM candidate WHERE unit=? "
                    "ORDER BY size_equal DESC, COALESCE(multiset_equal,-1) DESC, "
                    "COALESCE(seq_exact,-1) DESC, COALESCE(folded_exact,-1) DESC, "
                    "COALESCE(residual_blocks,1000000) ASC, installable DESC, ts DESC LIMIT 1",
                    (unit,)).fetchone()
                if g is not None:
                    g_obj = cand_search.objective({
                        "size_equal": g[7], "multiset_equal": g[8],
                        "seq_exact": g[9], "folded_exact": g[10],
                        "residual_blocks": g[12]})
                    cur_obj = cand_search.objective(best)
                    g_path = g[0]
                    g_ok = bool(g_path) and (Path(g_path).is_file() or (ROOT / g_path).is_file() if not Path(g_path).is_absolute() else Path(g_path).is_file())
                    _seq_anchor = out.get("seq_anchor")
                    _keep_seq_anchor = False
                    if _seq_anchor is not None and not bool(g[13]):
                        try:
                            _keep_seq_anchor = (_score_or_default(best.get("seq_exact")) >= _score_or_default(_seq_anchor) - 0.5
                                                and _score_or_default(best.get("seq_exact")) >= _score_or_default(g[9]) + 10.0)
                        except Exception:
                            _keep_seq_anchor = False
                    if g_obj > cur_obj and g_ok and not _keep_seq_anchor:
                        best = dict(best)
                        best["src"] = g_path
                        best["src_sha1"] = g[1] or ""
                        best["compiler"] = g[3] or best.get("compiler")
                        try:
                            best["flags"] = json.loads(g[4]) if g[4] else (best.get("flags") or [])
                        except Exception:
                            best["flags"] = best.get("flags") or []
                        best["post"] = g[5] or ""
                        best["size_equal"] = bool(g[7])
                        best["multiset_equal"] = bool(g[8])
                        best["seq_exact"] = g[9]
                        best["folded_exact"] = g[10]
                        best["positional_pct"] = g[11]
                        best["residual_blocks"] = g[12]
                        installable = bool(g[13]) and not bool(g[18])
                        try:
                            best["not_installable"] = json.loads(g[14]) if g[14] else []
                        except Exception:
                            pass
                        out = dict(out)
                        out["residual"] = json.loads(g[15]) if g[15] else (out.get("residual") or {})
                        out["residual_class"] = g[16] or out.get("residual_class") or ""
                        out["blocker"] = g[17] or out.get("blocker") or ""
                        out["source_kind"] = g[19] or "carry-forward-global-best"
                        out["built"] = bool(g[6]) or out.get("built")
            except Exception:  # noqa: BLE001 - monotonicity guard must not break persistence
                pass
        con.execute(
        """INSERT INTO candidate(wave, unit, module, name, unit_status, path, sha1, suffix,
               compiler, flags, post, built, size_equal, multiset_equal, seq_exact,
               folded_exact, positional_pct, residual_blocks, installable, not_installable,
               residual_json, residual_class, blocker, asm_block, tu_cluster, tu_members,
               tu_ready, next_lever, source_kind, trials, cost_s, stale, inputs_epoch, ts)
           VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)
           ON CONFLICT(wave, unit) DO UPDATE SET
               path=excluded.path, sha1=excluded.sha1, suffix=excluded.suffix,
               compiler=excluded.compiler, flags=excluded.flags, post=excluded.post,
               built=excluded.built, size_equal=excluded.size_equal,
               multiset_equal=excluded.multiset_equal, seq_exact=excluded.seq_exact,
               folded_exact=excluded.folded_exact, positional_pct=excluded.positional_pct,
               residual_blocks=excluded.residual_blocks, installable=excluded.installable,
               not_installable=excluded.not_installable, residual_json=excluded.residual_json,
               residual_class=excluded.residual_class, blocker=excluded.blocker,
               asm_block=excluded.asm_block,
               tu_cluster=excluded.tu_cluster, tu_members=excluded.tu_members,
               tu_ready=excluded.tu_ready, next_lever=excluded.next_lever,
               source_kind=excluded.source_kind, trials=excluded.trials,
               cost_s=excluded.cost_s, stale=excluded.stale,
               inputs_epoch=excluded.inputs_epoch, ts=excluded.ts""",
        (wave, unit, out["module"], out["name"], out.get("unit_status") or "",
         _rel(best.get("src")), best.get("src_sha1") or best.get("sha1") or "",
         Path(best.get("src") or "").suffix or ".c",
         best.get("compiler") or best.get("effective_compiler"),
         json.dumps(best.get("flags") or best.get("effective_flags") or []),
         best.get("post") or "",
         1 if out.get("built") else 0,
         1 if best.get("size_equal") else 0,
         1 if best.get("multiset_equal") else 0,
         best.get("seq_exact"), best.get("folded_exact"), best.get("positional_pct"),
         best.get("residual_blocks"),
         1 if installable else 0,
         json.dumps(best.get("not_installable")
                    or ([best["error"]] if best.get("error") else [])),
         # 20 KB of residual JSON per unit bloated the WAL: the classes and the first words
         # are what any reader uses, and the body itself is stored separately.
         json.dumps(out.get("residual") or {}, default=str)[:4000],
         out.get("residual_class") or "",
         ("asm-block" if best.get("asm_block") and not installable
          else out.get("blocker") or ""),
         1 if best.get("asm_block") else 0,
         out.get("tu_cluster"), int((out.get("tu_ready") or {}).get("members") or 0),
         int((out.get("tu_ready") or {}).get("ready") or 0),
         out.get("next_lever") or "",
         out.get("source_kind") or "", len(out.get("ledger") or []),
         out.get("cost_s") or 0.0,
         # A completed search is fresh by definition: it used every input current now.
         0, now, now))
    for row in out.get("ledger") or []:
        con.execute(
            """INSERT OR REPLACE INTO candidate_try(wave, unit, stage, strategy, src_sha1,
                   built, objective, improved, installable, cost_s, verdict, ts, epoch)
               VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)""",
            (wave, unit, row.get("stage") or "", row.get("strategy") or "",
             row.get("src_sha1") or "", 1 if row.get("built") else 0,
             json.dumps(row.get("objective") or []), 1 if row.get("improved") else 0,
             1 if row.get("installable") else 0, row.get("cost_s") or 0.0,
             (row.get("verdict") or "")[:400], now,
             # The search's own fingerprint: what makes "this cell was already settled"
             # a true statement rather than a guess (see cand_search.inputs_epoch).
             row.get("epoch") or out.get("epoch") or ""))
    if installable:
        # IMAGE PROOF IS NOT THE FACTORY'S JOB.  link_screen rebuilds the shared tree, so the
        # factory must never call it: a pass that drives the build leaves the tree dirty and
        # every unit stale.  The install gate (orchestrator-owned) runs image_proof on the
        # candidate at landing time, which is the same check without touching the tree here.
        # Hand-off queue for the gated lander (D2).  Writing it here keeps the factory
        # and the installer decoupled: the factory only ever produces installable rows,
        # and the supervisor is the only thing that calls install_units.py.
        #
        # A row is only handed off when its body reproduces retail with a NO-OP post.  The
        # factory's own `installable` is measured through the cell's fixer chain, and a
        # chain-backed row is an ADOPTION: the lander refuses it, the unit stays open, and
        # the next pass pays for it again.  Measured on the live DB (2026-12-08): 881
        # installable rows over open units, 741 of them carrying an explicit chain and 140
        # an empty post (which also resolves to the chain), and NOT ONE with post='true'.
        # So the queue was handing the orchestrator rows it could never install.
        # CLASSIFY ONLY - never measure here. `_persist_once` runs INSIDE the pass's write
        # transaction, and `cand_search.bare_exact` calls `measure`, which compiles and then
        # writes the object cache and the candidate store. That nested write waits on the lock
        # the persist transaction itself holds: measured 2026-12-08, the parent sat in
        # object_cache.put/one/measure/bare_exact while all eight workers blocked on
        # cand_store._write_with_retry and the pass produced zero compiles in 38 minutes.
        # A chain row is an adoption until a stage re-measures it outside this transaction
        # (factory_bare --harvest, factory_shape, or the proof stage).
        bare = cand_search.post_is_noop(best.get("post"))
        # A BARE-EXACT BODY IS NOT INSTALLABLE UNTIL THE IMAGE PROVES IT.
        # `verdict` reads the object; the install stages the source, rebuilds the module and
        # hashes the DOL/REL, and a body that passes the object predicate can still move the
        # image (a colliding definition, a section at another offset). Only the lander saw
        # that, and it sent the unit back after the pass had been spent. So a bare row is left
        # in the frontier here and `factory_loop`'s proof stage resolves it: prove -> hand off,
        # or fail -> demote (clear installable, record image-proof-failed) and keep working.
        if bare:
            try:
                con.execute(
                    "INSERT OR REPLACE INTO candidate_proof_pending(unit, sha1, src, compiler, "
                    "flags, wave, ts) VALUES (?,?,?,?,?,?,?)",
                    (unit, best.get("sha1") or "", _rel(best.get("src")),
                     best.get("compiler") or best.get("effective_compiler") or "",
                     " ".join(best.get("flags") or best.get("effective_flags") or []),
                     wave, now))
            except sqlite3.Error:
                pass
        else:
            # Record the adoption where the orchestrator will not mistake it for work it can
            # land: it is evidence (a chain reached the predicate), not a close.
            try:
                con.execute(
                    "INSERT OR REPLACE INTO source_wall_handoff(unit, wall_class, wave, ts, "
                    "seq_exact, residual_blocks, built_sha1, compiler, flags, lever) "
                    "VALUES (?,?,?,?,?,?,?,?,?,?)",
                    (unit, "adoption-only", wave, now, best.get("seq_exact"),
                     best.get("residual_blocks"), best.get("sha1") or "",
                     best.get("compiler") or best.get("effective_compiler") or "",
                     " ".join(best.get("flags") or best.get("effective_flags") or []),
                     "measure post='true' before handing off"))
            except sqlite3.Error:
                pass
        # A unit an image-proofed hand-off covers must LEAVE the frontier; a bare-but-unproved
        # body stays in it, because the requirement is to keep working until the image proves.
        if not bare:
            con.execute("DELETE FROM candidate_frontier WHERE wave=? AND unit=?", (wave, unit))
    else:
        # A unit another lane matched after this wave selected it is not work.  The
        # candidate row written above is history and stays; the frontier is a work list,
        # so a now-matched unit must never appear in it.  This was the recurring
        # `frontier-is-open-only` warn (8 units x 5 waves of rows naming matched units):
        # selection saw them open, the installer closed them while the wave ran.
        cur = con.execute(
            "SELECT status FROM unit WHERE module||':'||name=?", (unit,)).fetchone()
        if cur and cur[0] == "matched":
            con.execute("DELETE FROM candidate_frontier WHERE unit=?", (unit,))
            return
        con.execute(
            """INSERT OR REPLACE INTO candidate_frontier(wave, unit, best_path, objective,
                   installable, residual_class, blocker, next_lever, needs_new_fixer,
                   tu_cluster, tu_members, tu_ready, stale, note, ts)
               VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)""",
            (wave, unit, _rel(best.get("src")),
             json.dumps(list(cand_search.objective(best)) if best else []),
             0, out.get("residual_class") or "", out.get("blocker") or "",
             out.get("next_lever") or "", 1 if out.get("needs_new_fixer") else 0,
             out.get("tu_cluster"),
             int((out.get("tu_ready") or {}).get("members") or 0),
             int((out.get("tu_ready") or {}).get("ready") or 0), 0,
             ((best.get("not_installable") or
               ([best["error"]] if best.get("error") else [""]))[0] if best else
              out.get("error") or "")[:400], now))


def worker(job: dict) -> dict:
    try:
        return cand_search.run_unit(
            job["unit"], wave=job["wave"], budget_s=job["budget_s"],
            shape_budget=job["shape_budget"], spell_budget=job["spell_budget"],
            flag_budget=job.get("flag_budget", 5),
            compiler_budget=job.get("compiler_budget", 4),
            deep=job["deep"], jobs=job["jobs"], rounds=job.get("rounds", 2),
            skip_stages=job.get("skip_stages") or None,
            skip_stages_sha1=job.get("skip_stages_sha1") or "",
            priors=job.get("priors") or {},
            allow_claimed=bool(job.get("allow_claimed")))
    except Exception as exc:  # noqa: BLE001 - one bad unit must not kill the wave
        return {"unit": job["unit"], "module": job["unit"].split(":", 1)[0],
                "name": job["unit"].split(":", 1)[1], "built": False, "best": None,
                "ledger": [], "error": f"{type(exc).__name__}: {exc}"[:600],
                "cost_s": 0.0, "residual_class": "", "blocker": "crash",
                "next_lever": "inspect crash", "needs_new_fixer": False,
                "tu_cluster": None, "tu_ready": {"tu": None}, "source_kind": "",
                "residual": {}, "compiles": 0}


def tu_profile(wave: str) -> dict:
    """Member-exactness per TU, computed ONCE for the whole wave.

    A needs-tu unit cannot be installed alone; its translation unit closes as one
    source.  Doing this per unit would run a 4804-member query inside every worker,
    so it is one GROUP BY here and then joined back onto the candidate rows.
    """
    con = db.connect()
    try:
        db.init(con)
        db.ensure_schema(con)
        rows = [dict(r) for r in con.execute(
            """SELECT m.tu AS tu,
                      COUNT(*) AS members,
                      COUNT(DISTINCT m.member) AS distinct_members,
                      SUM(CASE WHEN u.status='matched' THEN 1
                               WHEN c.size_equal=1 AND c.seq_exact>=99.99 THEN 1
                               ELSE 0 END) AS ready
               FROM w_tujoin_tu_member m
               LEFT JOIN unit u ON u.module||':'||u.name = m.member
               LEFT JOIN candidate c ON c.wave=? AND c.unit = m.member
               GROUP BY m.tu""", (wave,))]
        return {r["tu"]: r for r in rows}
    except sqlite3.Error as exc:
        return {"__error__": {"error": f"{type(exc).__name__}: {exc}"}}
    finally:
        con.close()


def tu_note(profile: dict, members: int, ready: int, cluster: str | None) -> str:
    if not cluster:
        return "no TU cluster row: run w_tujoin_plan"
    if not members:
        return f"TU {cluster}: no member list; run w_tujoin_plan"
    if ready >= members:
        return f"TU complete ({ready}/{members}): assemble with w_tujoin_asm --cluster {cluster}"
    if members <= 64:
        return (f"TU {cluster}: {ready}/{members} members exact, "
                f"{members - ready} to go; w_tujoin_plan --cluster {cluster}")
    return (f"TU {cluster} is large ({ready}/{members} members exact): this member's body "
            f"is the lever, not the join")


def apply_tu_profile(wave: str) -> dict:
    """Fold the TU profile back into the wave's candidate + frontier rows."""
    profile = tu_profile(wave)
    if "__error__" in profile:
        return profile
    con = db.connect()
    try:
        rows = [dict(r) for r in con.execute(
            "SELECT unit, tu_cluster, next_lever FROM candidate "
            "WHERE wave=? AND tu_cluster IS NOT NULL AND unit_status='needs-tu'",
            (wave,))]
        for row in rows:
            prof = profile.get(row["tu_cluster"]) or {}
            members = prof.get("distinct_members") or prof.get("members") or 0
            ready = prof.get("ready") or 0
            note = tu_note(profile, members, ready, row["tu_cluster"])
            con.execute(
                "UPDATE candidate SET tu_members=?, tu_ready=?, next_lever=? "
                "WHERE wave=? AND unit=?", (members, ready, note, wave, row["unit"]))
            con.execute(
                "UPDATE candidate_frontier SET tu_members=?, tu_ready=?, next_lever=? "
                "WHERE wave=? AND unit=?", (members, ready, note, wave, row["unit"]))
        con.commit()
        return {"clusters": len(profile),
                "complete": sum(1 for p in profile.values()
                                if p.get("members")
                                and (p.get("ready") or 0) >= p["members"])}
    finally:
        con.close()


def self_test(a) -> int:
    """Every part of the wave that can be wrong without a compile.

    Selection, the blocker taxonomy, the TU note and the persist round-trip are
    where a wave silently loses units; a compile proves the body, not the bookkeeping.
    """
    import cand_search  # noqa: PLC0415
    failures = []
    con = db.connect()
    db.init(con)
    db.ensure_schema(con)
    try:
        for class_ in list(CLASS_QUERY) + [None]:
            for status in ("all", "asm", "needs-tu"):
                # include_claimed=True on purpose: this loop tests the class/status
                # FILTERS, and with it False the result depends on which lanes happen to
                # hold leases right now - three lanes reserving 1,464 of the 1,474 open
                # units made all 11 of these report "empty" with the filters working
                # perfectly.  The claim predicate gets its own deterministic check below.
                #
                # The expectation is CORPUS-DRIVEN, not "always non-empty": the unit
                # table's status vocabulary moved (it held 385 `needs-tu` rows and now
                # holds none; 1,468 `asm` and 5,825 `matched`), so asserting a fixed
                # status would fail a working filter forever.  What must hold is that the
                # STATUS filter returns what its predicate names, and that the CLASS
                # filter returns only members of that class.
                ap = argparse.Namespace(status=status, module=None, class_=class_,
                                        order="sample", limit=25, force=True,
                                        wave="__selftest__", include_claimed=True)
                try:
                    rows = select_units(con, ap)
                except Exception as exc:  # noqa: BLE001
                    failures.append(f"select {class_}/{status}: {exc}")
                    continue
                got = [f"{r['module']}:{r['name']}" for r in rows]
                # (a) the status filter, verifiable without the class join
                if class_ is None:
                    want = (con.execute("SELECT COUNT(*) FROM unit WHERE status!='matched'"
                                        ).fetchone()[0] if status == "all" else
                            con.execute("SELECT COUNT(*) FROM unit WHERE status=?",
                                        (status,)).fetchone()[0])
                    if bool(got) != bool(want):
                        failures.append(
                            f"select {class_}/{status}: got {len(got)} row(s) but the unit "
                            f"table holds {want} candidate row(s) for that filter")
                # (b) the class filter: every row it returns must be a member
                if class_ is not None and got:
                    verdict = CLASS_QUERY[class_]
                    try:
                        cc = sqlite3.connect(
                            f"file:{ROOT / 'scratch/data/unit_class.db'}?mode=ro", uri=True)
                        try:
                            members = {r[0] for r in cc.execute(
                                "SELECT module || ':' || name FROM unit_class "
                                "WHERE verdict=?", (verdict,))}
                        finally:
                            cc.close()
                    except sqlite3.Error:
                        members = set()
                    stray = [u for u in got if u not in members]
                    if stray:
                        failures.append(
                            f"select {class_}/{status}: returned non-members {stray[:3]}")
        # A LIVE claim must be skipped (a lane is mid-unit and a factory candidate row
        # could be submitted over its work); a reservation whose holder has gone silent
        # must NOT starve the sweep.  Probed on a synthetic unit name so this can never
        # touch a real lane's lease.
        probe = "__selftest__:__claim_probe__"
        now = time.time()
        try:
            con.execute("DELETE FROM lane_claim WHERE unit=? AND lane='__selftest__'",
                        (probe,))
            con.execute(
                "INSERT INTO lane_claim(unit, lane, ts, ttl, expires_at, beat, token, fence) "
                "VALUES (?,?,?,?,?,?,?,?)",
                (probe, "__selftest__", now, 3600.0, now + 3600.0, now, "__selftest__", 1))
            con.commit()
            if probe not in cand_search.claimed_units(con):
                failures.append("claim: a beating lease is not reported as live")
            if cand_search.claimed_by_lane(probe) != "__selftest__":
                failures.append("claim: claimed_by_lane missed a live lease")
            if cand_search.claimed_by_lane(probe, own_lane="__selftest__"):
                failures.append("claim: a lane was refused its own unit")
            con.execute("UPDATE lane_claim SET beat=? WHERE unit=? AND lane='__selftest__'",
                        (now - cand_search.claim_stale_seconds() - 60.0, probe))
            con.commit()
            if probe in cand_search.claimed_units(con):
                failures.append("claim: a silent reservation still counts as live, so a "
                                "bulk 24h reservation would idle the whole sweep")
            if probe not in cand_search.claimed_units(con, idle_too=True):
                failures.append("claim: idle_too must still respect an unexpired lease")
        except sqlite3.Error as exc:
            failures.append(f"claim probe: {exc}")
        finally:
            try:
                con.execute("DELETE FROM lane_claim WHERE unit=? AND lane='__selftest__'",
                            (probe,))
                con.commit()
            except sqlite3.Error:
                pass
        # Blocker taxonomy: the pilot mislabelled a size-equal body at 19% seq as
        # `sections`, which sends it to the packaging levers instead of its residual.
        cases = [
            ({"built": True, "size_equal": 1, "seq_exact": 19.4}, "asm", "bag"),
            ({"built": True, "size_equal": 1, "seq_exact": 100.0}, "asm", "sections"),
            ({"built": True, "size_equal": 0, "seq_exact": 90.0}, "asm", "text"),
            ({"built": False}, "asm", "compile"),
            ({"built": True, "size_equal": 1, "seq_exact": 100.0}, "needs-tu", "tu"),
            ({"built": True, "size_equal": 1, "seq_exact": 100.0,
              "not_installable": ["known build-breaking unit: the drain refuses it "
                                  "with 'breaks the build'"]},
             "asm", "build-config"),
        ]
        for row, status, want in cases:
            got = cand_search._blocker(row, status)
            if got != want:
                failures.append(f"blocker {row} -> {got}, want {want}")
        counters = new_counts()
        for key in ("done", "built", "installable", "new_installable", "failed",
                    "no_body", "cost_s", "compiles", "skipped_claimed"):
            if key not in counters:
                failures.append(f"wave counter missing: {key}")
        note = tu_note({}, 5, 5, "main:x")
        if "assemble" not in note:
            failures.append(f"tu_note complete: {note}")
        if "large" not in tu_note({}, 4804, 3161, "main:ARAlloc"):
            failures.append("tu_note large")
        # Persist round-trip, then remove every row it wrote.
        out = {"unit": "main:__selftest__", "module": "main", "name": "__selftest__",
               "unit_status": "asm", "built": True,
               "best": {"src": "scratch/cand/__selftest__/x.c", "sha1": "deadbeef",
                        "size_equal": 1, "multiset_equal": 1, "seq_exact": 100.0,
                        "folded_exact": 100.0, "installable": 1, "compiler": "GC/2.6",
                        "flags": ["-O4,p"], "post": "", "positional_pct": 100.0},
               "ledger": [{"stage": "acquire", "strategy": "stored", "built": True,
                           "objective": [1, 1, 100.0, 100.0], "improved": True,
                           "installable": True, "verdict": "installable", "cost_s": 0.1,
                           "src_sha1": "deadbeef"}],
               "cost_s": 0.1, "residual_class": "", "blocker": "", "next_lever": "",
               "tu_cluster": None, "tu_ready": {"tu": None}, "needs_new_fixer": False,
               "source_kind": "stored", "residual": {}}
        persist(con, "__selftest__", out)
        read = con.execute("SELECT installable, seq_exact, trials FROM candidate "
                           "WHERE wave='__selftest__' AND unit='main:__selftest__'").fetchone()
        if not read or not read[0] or read[1] != 100.0 or read[2] != 1:
            failures.append(f"persist round-trip: {dict(read) if read else None}")
        for table in ("candidate", "candidate_try", "candidate_frontier"):
            con.execute(f"DELETE FROM {table} WHERE wave='__selftest__'")
        con.commit()
    finally:
        con.close()
    print(json.dumps({"self_test": "fail" if failures else "ok", "failures": failures},
                     indent=1))
    return 1 if failures else 0


def cancel_claimed_pending(futures: dict, live: set[str]) -> int:
    """Cancel queued jobs for units a lane has claimed since selection.

    DEFECT #1927: selection filters only ACTIVE leases (beat within the 900 s idle
    window).  auto172_004550 selected 50 units that orch_q_v5 had bulk-reserved but
    not beaten; the lane beat that block 104 s into the wave and all 50 workers
    returned `skipped_claimed` for 465 s with zero CPU-s of useful work.  A worker
    reporting a claim race is proof the lease set moved, so the parent refreshes it
    and cancels every still-queued job the lane now holds.  `--include-claimed` lane
    passes keep their units: they are supposed to search what their lane holds.
    """
    n = 0
    for fut, job in futures.items():
        if fut.done() or job.get("unit") not in live:
            continue
        if fut.cancel():
            n += 1
    return n


def new_counts() -> dict:
    """The wave counters, in one place: a key added here cannot miss an initialiser.

    The first version of `new_installable` was added to the increments and the summary
    but not to the dict literal, so a wave that did all its work crashed at the summary
    with KeyError after persisting every row.
    """
    return {"done": 0, "built": 0, "installable": 0, "new_installable": 0,
            # `failed` is a CRASH, not "the body did not compile".  A unit with no compiling
            # body is a known, permanent state of this corpus (~1,881 units) and counting it as
            # a wave failure makes a healthy run report `failed: 4` - the operator cannot tell
            # a real traceback from a refusal, so the counter stops being read at all.
            "failed": 0, "no_body": 0,
            "cost_s": 0.0, "compiles": 0, "skipped_claimed": 0,
            # What the two Wave-A levers saved, so the wave summary can price them
            # instead of leaving the saving invisible inside a lower cost_s.
            "skipped_repeat": 0, "memo_hits": 0, "cache_hits": 0,
            # post_chain cells served from post_chain_memo (a whole fixer chain not re-run)
            "chain_memo_hits": 0}


def stage_yield(con, wave: str) -> dict:
    """Per-stage cost and yield: this wave, all-time, and the advice that follows.

    WHY ALL-TIME AND NOT ONLY THE WAVE: a wave is a few hundred trials, and no stage
    that installs one body in 2,000 trials can be judged from forty of them.  Every
    decision that now gates the ladder (lift restricted to units with no compiling
    body, recombine off, the generic shape sweep gated) was taken from the all-time
    ledger, so the report has to show the same figures the decisions were made from -
    otherwise the next operator re-derives them by hand or trusts the sparse view.

    WHY COST AND NOT ONLY TRIALS: trial counts cannot rank a stage.  `post` has 39,708
    trials and 36,119 s of stage cost for 62 installs - 582.6 s per install, 1.72 per
    1000 s, the best of any stage with enough trials to judge.  `lift` has 139,536
    trials and 136,091 s for ZERO installs.  Both look busy on a trial count; only
    seconds-per-install separates them, which is why every row here carries cost.

    `installs_per_1000s` treats a free install as +inf rather than dropping the row:
    the `experiment`/`repair` stages install at zero recorded cost and are the highest
    yield per CPU-second the project has, so a NULLIF that ranked them last would have
    pointed the budget at exactly the wrong place.
    """
    cols = """stage, COUNT(*) trials, SUM(built) built, SUM(improved) improved,
              SUM(installable) installable, ROUND(SUM(cost_s),1) cost_s,
              ROUND(SUM(cost_s)*1.0/COUNT(*),3) sec_per_trial,
              ROUND(SUM(cost_s)*1.0/NULLIF(SUM(installable),0),1) sec_per_install"""
    rate = ("ROUND(CASE WHEN SUM(cost_s)>0 THEN 1000.0*SUM(installable)/SUM(cost_s) "
            "WHEN SUM(installable)>0 THEN 1e9 ELSE 0.0 END, 4) installs_per_1000s")
    order = "GROUP BY stage ORDER BY installs_per_1000s DESC, trials DESC"
    wave_rows = [dict(r) for r in con.execute(
        f"SELECT {cols}, {rate} FROM candidate_try WHERE wave=? {order}", (wave,))]
    alltime = [dict(r) for r in con.execute(
        f"SELECT {cols}, {rate} FROM candidate_try {order}")]

    # The post-on-alternates lever is new, so its own yield is reported separately from
    # day one instead of after someone wonders whether it was worth the extra chains.
    # `altN+...` is the tag cand_search writes for a non-primary body.
    post_split = [dict(r) for r in con.execute(
        """SELECT CASE WHEN strategy LIKE 'alt%' THEN 'alternate-body'
                       ELSE 'best-body' END body,
                  COUNT(*) chains, SUM(installable) installable,
                  ROUND(SUM(cost_s),1) cost_s,
                  ROUND(SUM(cost_s)*1.0/NULLIF(SUM(installable),0),1) sec_per_install
           FROM candidate_try
           WHERE stage='post' AND cost_s>0
             AND COALESCE(strategy,'') NOT LIKE 'skipped%' AND strategy<>'error'
           GROUP BY body ORDER BY chains DESC""")]

    advice = _budget_advice(alltime, post_split)
    # The repeat-avoidance levers are not stages: they are work the ladder DID NOT do,
    # so they can never appear as a candidate_try row.  Their yield is reported from the
    # wave counters, and all-time is a SUM over the wave table.  `compiles_saved` is the
    # honest way to read them: a memo hit would otherwise have been a compile, and a
    # skipped dispatch would otherwise have been a whole permute/m2c run.
    repeat_saving = [dict(r) for r in con.execute(
        """SELECT wave, memo_hits, chain_memo_hits, skipped_repeat, compiles,
                  ROUND(cpu_s,1) cpu_s
           FROM candidate_wave ORDER BY started DESC LIMIT 12""")]
    repeat_total = dict(con.execute(
        """SELECT COALESCE(SUM(memo_hits),0) memo_hits,
                  COALESCE(SUM(chain_memo_hits),0) chain_memo_hits,
                  COALESCE(SUM(skipped_repeat),0) skipped_repeat,
                  COALESCE(SUM(cache_hits),0) cache_hits,
                  COALESCE(SUM(compiles),0) compiles
           FROM candidate_wave""").fetchone())
    return {"wave": wave_rows, "alltime": alltime,
            "post_bodies": post_split, "budget_advice": advice,
            "repeat_saving": repeat_saving, "repeat_total": repeat_total}


# Judging a stage needs enough trials to see a 1-in-2000 event, and enough cost for the
# seconds-per-install figure to mean anything.  Below these the advice stays silent:
# telling an operator to cut a stage that ran nine times is how a report earns itself
# being ignored.
_YIELD_MIN_TRIALS = 1000
_YIELD_MIN_COST_S = 5000.0


def _budget_advice(alltime: list, post_split: list) -> list:
    """Where the next hour of CPU should go, computed from the ledger, not asserted.

    Three statements, each carrying its own numbers so the advice can be checked
    against the rows it came from:
      * `fund`   - the best installs-per-1000s among stages with real evidence;
      * `cut`    - a stage that spent real CPU and installed nothing;
      * `measure`- the new post lever, until it has enough chains to judge.
    """
    out = []
    judged = [r for r in alltime
              if int(r.get("trials") or 0) >= _YIELD_MIN_TRIALS]
    funded = [r for r in judged if int(r.get("installable") or 0) > 0]
    if funded:
        best = max(funded, key=lambda r: float(r.get("installs_per_1000s") or 0.0))
        out.append(
            f"fund `{best['stage']}`: {best['installable']} installs from "
            f"{best['trials']} trials at {best['sec_per_trial']} s/trial "
            f"({best['sec_per_install']} s per install) - the best measured rate of any "
            f"stage with >= {_YIELD_MIN_TRIALS} trials")
    for r in judged:
        if int(r.get("installable") or 0) == 0 and float(r.get("cost_s") or 0) >= _YIELD_MIN_COST_S:
            out.append(
                f"cut `{r['stage']}`: {r['trials']} trials, {r['cost_s']} s of stage cost, "
                f"{r['improved']} improvements and ZERO installs ever")
    alt = next((r for r in post_split if r["body"] == "alternate-body"), None)
    if alt is None:
        out.append("measure post-on-alternate-bodies: no chains recorded yet "
                   "(SFA_POST_EXTRA_BODIES, default 1)")
    elif int(alt.get("chains") or 0) < _YIELD_MIN_TRIALS // 10:
        out.append(f"measure post-on-alternate-bodies: only {alt['chains']} chains so far, "
                   f"{alt['installable']} installs - not yet enough to judge")
    else:
        best_body = next((r for r in post_split if r["body"] == "best-body"), None)
        cmp_txt = (f"; best-body chains install {best_body['installable']}/{best_body['chains']}"
                   if best_body else "")
        out.append(f"post-on-alternate-bodies: {alt['installable']} installs from "
                   f"{alt['chains']} chains at {alt['cost_s']} s{cmp_txt}")
    return out


def report(wave: str) -> dict:
    con = db.connect()
    try:
        db.init(con)
        db.ensure_schema(con)
        row = con.execute("SELECT * FROM candidate_wave WHERE wave=?", (wave,)).fetchone()
        rows = con.execute(
            """SELECT COUNT(*) n,
                      SUM(built) built,
                      SUM(size_equal) size_equal,
                      SUM(installable) installable,
                      AVG(seq_exact) avg_seq,
                      AVG(cost_s) avg_cost,
                      SUM(cost_s) cost,
                      SUM(trials) trials
               FROM candidate WHERE wave=?""", (wave,)).fetchone()
        blockers = [dict(r) for r in con.execute(
            "SELECT f.blocker, COUNT(*) n, "
            "       SUM(CASE WHEN c.unit_status='needs-tu' THEN 1 ELSE 0 END) needs_tu "
            "FROM candidate_frontier f LEFT JOIN candidate c "
            "  ON c.wave=f.wave AND c.unit=f.unit "
            "JOIN unit u ON u.module||':'||u.name=f.unit AND u.status<>'matched' "
            "WHERE f.wave=? GROUP BY f.blocker ORDER BY n DESC",
            (wave,))]
        classes = [dict(r) for r in con.execute(
            "SELECT residual_class, COUNT(*) n FROM candidate_frontier "
            "WHERE wave=? AND residual_class<>'' GROUP BY residual_class "
            "ORDER BY n DESC LIMIT 15", (wave,))]
        levers = [dict(r) for r in con.execute(
            "SELECT next_lever, COUNT(*) n FROM candidate_frontier WHERE wave=? "
            "GROUP BY next_lever ORDER BY n DESC LIMIT 15", (wave,))]
        gaps = [r[0] for r in con.execute(
            "SELECT unit FROM candidate_frontier WHERE wave=? AND needs_new_fixer=1",
            (wave,))]
        # The factory is not only a closer: it must also IMPROVE a unit it cannot close.
        # Before this, a wave that moved twenty bodies from 40% to 80% looked identical to a
        # wave that changed nothing, so the score work was invisible and could not be steered.
        improved = con.execute(
            """SELECT
                 SUM(CASE WHEN c.seq_exact > COALESCE(p.seq, -1) THEN 1 ELSE 0 END) seq,
                 SUM(CASE WHEN c.folded_exact > COALESCE(p.folded, -1) THEN 1 ELSE 0 END) folded,
                 SUM(CASE WHEN c.size_equal=1 AND COALESCE(p.size_equal,0)=0 THEN 1 ELSE 0 END)
                   size,
                 SUM(CASE WHEN c.seq_exact > COALESCE(p.seq, -1)
                          THEN c.seq_exact - COALESCE(p.seq, 0) ELSE 0 END) seq_gain
               FROM candidate c
               LEFT JOIN (SELECT unit, MAX(seq_exact) seq, MAX(folded_exact) folded,
                                 MAX(size_equal) size_equal
                          FROM candidate WHERE wave<>? GROUP BY unit) p
                      ON p.unit=c.unit
               WHERE c.wave=?""", (wave, wave)).fetchone()
        improved = {k: (int(v or 0)) if k != "seq_gain" else round(float(v or 0.0), 2)
                    for k, v in zip(("seq", "folded", "size", "seq_gain"), improved or (0,) * 4)}
        # The tuple is the ranking, so the report must show it, not a pct average.
        buckets = [dict(r) for r in con.execute(
            """SELECT CASE
                   WHEN installable THEN 'installable'
                   WHEN NOT built THEN 'no-build'
                   WHEN size_equal=1 AND seq_exact>=99.99 THEN 'text-exact/packaging'
                   WHEN size_equal=1 THEN 'size-equal/bag'
                   WHEN seq_exact>=75 THEN 'seq 75-99'
                   WHEN seq_exact>=50 THEN 'seq 50-75'
                   WHEN seq_exact>0 THEN 'seq 1-50'
                   ELSE 'seq 0' END bucket,
                  COUNT(*) n, ROUND(AVG(seq_exact),2) avg_seq
               FROM candidate WHERE wave=? GROUP BY bucket ORDER BY n DESC""",
            (wave,))]
        # Per-stage cost and yield, this wave AND all-time, plus the advice that follows.
        # The wave rows are a superset of the old (stage, trials, improved, installable)
        # table, so they replace it rather than being queried twice: candidate_try is
        # 1.2M rows and report() runs at every wave end.
        yield_ = stage_yield(con, wave)
        stages = yield_["wave"]
        # A needs-tu unit only closes with its whole translation unit.  Report the
        # clusters whose members are now all exact, because those are the next
        # joins to assemble rather than more per-function repair.
        tus = [dict(r) for r in con.execute(
            """SELECT tu_cluster, tu_members, tu_ready, COUNT(*) members_in_wave
               FROM candidate WHERE wave=? AND tu_cluster IS NOT NULL
               GROUP BY tu_cluster HAVING tu_members>0
               ORDER BY (CAST(tu_ready AS REAL)/tu_members) DESC, tu_ready DESC
               LIMIT 15""", (wave,))]
        tu_complete = [r[0] for r in con.execute(
            "SELECT DISTINCT tu_cluster FROM candidate WHERE wave=? AND tu_members>0 "
            "AND tu_ready>=tu_members", (wave,))]
        new_installable = con.execute(
            "SELECT COALESCE(SUM(CASE WHEN c.installable=1 AND u.status<>'matched' THEN 1 "
            "ELSE 0 END),0) FROM candidate c LEFT JOIN unit u "
            "ON u.module||':'||u.name=c.unit WHERE c.wave=?", (wave,)).fetchone()[0]
        cpp_suffix = [dict(r) for r in con.execute(
            "SELECT suffix, COUNT(*) n, COALESCE(SUM(installable),0) installable "
            "FROM candidate WHERE wave=? GROUP BY 1 ORDER BY 2 DESC", (wave,))]
        cpp_classes = con.execute(
            "SELECT COUNT(DISTINCT class) FROM class_evidence").fetchone()[0]
        named_units = con.execute(
            "SELECT COUNT(DISTINCT unit) FROM symbol WHERE unit<>''").fetchone()[0]
        cpp_units = con.execute(
            "SELECT COUNT(DISTINCT unit) FROM class_evidence").fetchone()[0]
        cpp_stage = [r for r in stages if r["stage"] in ("cpp", "cxx")]
        # Where the wave's work actually is, by measured residual class x module x size
        # band.  The stage table says what was TRIED; this says which wall the untried
        # bodies are against, so the next wave can be aimed instead of re-derived.
        try:
            from handlers.diffkit import residual_census  # noqa: PLC0415
            residual_cells = residual_census(wave=wave, scan=8000, limit=8)["cells"]
        except Exception:  # noqa: BLE001 - a report must not fail on an optional view
            residual_cells = []
        return {"wave": dict(row) if row else None,
                "improved": improved,
                "units": dict(rows) if rows else {},
                "new_installable": new_installable,
                "cpp": {"suffixes": cpp_suffix, "stage": cpp_stage,
                        "classes_recovered": cpp_classes,
                        "units_with_a_class": cpp_units,
                        "units_with_a_symbol": named_units},
                "tuple_buckets": buckets, "stage_yield": stages,
                "stage_yield_alltime": yield_["alltime"],
                "post_bodies": yield_["post_bodies"],
                "budget_advice": yield_["budget_advice"],
                "blockers": blockers, "residual_classes": classes,
                "next_levers": levers, "new_fixer_gaps": gaps,
                "residual_cells": residual_cells,
                "tu_progress": tus, "tu_complete": tu_complete}
    finally:
        con.close()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--wave", default="pilot")
    ap.add_argument("--module")
    ap.add_argument("--name",
                    help="select units by recovered name: a canonical symbol, a map "
                         "annotation, a class, or a string label (LIKE match)")
    ap.add_argument("--units",
                    help="comma-separated explicit units (module:name); overrides the "
                         "class/status/freshness selection")
    ap.add_argument("--status", default="all",
                    choices=["all", "asm", "needs-tu"])
    ap.add_argument("--class", dest="class_",
                    choices=list(CLASS_QUERY) + [None], default=None)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--workers", type=int, default=max(2, (os.cpu_count() or 4) // 2))
    ap.add_argument("--budget-seconds", type=float, default=600.0)
    ap.add_argument("--shape-budget", type=int, default=48)
    ap.add_argument("--spell-budget", type=int, default=24)
    ap.add_argument("--flag-budget", type=int, default=5,
                    help="flag-ladder attempts per unit. Measured on full_sweep8: 1,210 flag "
                         "tries produced 116 improvements (9.6%%), the second-best stage after "
                         "post, so raising this buys more per try than spell/classlever")
    ap.add_argument("--compiler-budget", type=int, default=4,
                    help="compiler-ladder attempts per unit")
    ap.add_argument("--jobs", type=int, default=None,
                    help="threads inside one unit search (default: auto, so that "
                         "--workers * --jobs fills the machine exactly once)")
    ap.add_argument("--shallow", action="store_true")
    ap.add_argument("--rounds", type=int, default=2,
                    help="shape-ladder rounds on the winner (default 2; 1 = old behaviour)")
    ap.add_argument("--force", action="store_true")
    ap.add_argument("--seed-wall", action="store_true", dest="seed_wall",
                    help="with --force, still spend the wall-lever seeders before the "
                         "whole-corpus sweep: the gate stays off, but terminal wall cells "
                         "get a chance to publish a new measured body")
    ap.add_argument("--resume", action="store_true",
                    help="continue an existing wave: only units it has not written are "
                         "selected, and the freshness window is not applied")
    ap.add_argument("--no-reopen", action="store_true",
                    help="keep the six-hour freshness window even when new knowledge landed")
    ap.add_argument("--include-claimed", action="store_true")
    ap.add_argument("--window", type=int, metavar="N",
                    help="lock this sweep onto the N best/worst open units and exit")
    ap.add_argument("--window-order", choices=["best", "worst"], default="worst")
    ap.add_argument("--window-clear", action="store_true")
    ap.add_argument("--order", default="size-asc",
                    choices=["size-asc", "size-desc", "value", "sample", "shuffled",
                             "fresh", "model", "p", "close", "best", "worst"],
                    help="p = rank by the smart loop's P(install) (measured 4.7x better "
                         "per fresh byte than size-asc); close = live close-cell count with "
                         "P(install) tiebreak (auto136: 366 live cells unspent); "
                         "model = stat_ranker; shuffled = wave-seeded permutation of the "
                         "whole pool (50 fresh shuffled units per pass); fresh = the same "
                         "run-fresh pool spent in install-predicate order (live close "
                         "cells first, then size/bag/seq/folded)")
    ap.add_argument("--report", metavar="WAVE", help="print a wave report and exit")
    ap.add_argument("--plan", action="store_true",
                    help="print the selection (counts by status/module) and exit")
    ap.add_argument("--self-test", action="store_true",
                    help="exercise selection, TU notes and the persist round-trip")
    a = ap.parse_args(argv)
    if isinstance(getattr(a, "units", None), str):
        a.units = [u for u in a.units.split(",") if u.strip()]
    if a.jobs is None:
        # One knob, derived: `--workers` is processes and `--jobs` is the compile pool
        # inside each, so the box sees workers*jobs concurrent compiles. A fixed
        # `--jobs 2` meant lowering --workers silently idled half the cores.
        a.jobs = cand_search.auto_jobs(a.workers)

    if a.self_test:
        return self_test(a)

    # LOCKED WINDOW: set or clear it and exit.  The supervisor (and the operator) can
    # retarget a running sweep from outside; the next pass reads the table.
    if a.window or a.window_clear:
        _con = db.connect()
        db.init(_con)
        db.ensure_schema(_con)
        try:
            if a.window_clear:
                print(json.dumps({"window": "cleared", "released": clear_window(_con)},
                                 indent=1))
            if a.window:
                print(json.dumps(make_window(_con, a.window, a.window_order,
                                             module=a.module), indent=1))
        finally:
            _con.close()
        return 0

    if a.report:
        print(json.dumps(report(a.report), indent=1, default=str))
        return 0

    con = db.connect()
    db.init(con)
    db.ensure_schema(con)
    # A unit a lane matched since the last pass must not stay in the work list.  The
    # frontier is pruned at wave end, but a long resumed wave can run for an hour; prune
    # again at the start so a reader never sees a matched unit as open work.  A --plan run
    # is read-only and must not mutate.
    if not a.plan:
        pruned = _delete_frontier_units(con, stale_frontier_units(con))
        if pruned:
            print(json.dumps({"frontier_pruned_matched": pruned}), flush=True)
        con.commit()
    units = select_units(con, a)
    _resweep_boost = bool(getattr(a, "_resweep_boost", False))
    if _resweep_boost and not a.plan:
        a.rounds = max(int(getattr(a, "rounds", 2) or 2), 6)
        a.shape_budget = max(int(getattr(a, "shape_budget", 48) or 48), 160)
        a.spell_budget = max(int(getattr(a, "spell_budget", 16) or 16), 64)
        a.flag_budget = max(int(getattr(a, "flag_budget", 5) or 5), 8)
        a.compiler_budget = max(int(getattr(a, "compiler_budget", 4) or 4), 6)
        a.budget_seconds = max(float(getattr(a, "budget_seconds", 420.0) or 420.0), 600.0)
        print(json.dumps({"wave": a.wave, "resweep_boost": True,
                          "rounds": a.rounds, "shape_budget": a.shape_budget,
                          "spell_budget": a.spell_budget, "flag_budget": a.flag_budget,
                          "compiler_budget": a.compiler_budget,
                          "budget_seconds": a.budget_seconds}), flush=True)
    if a.plan:
        by_status: dict = {}
        by_module: dict = {}
        for u in units:
            by_status[u["status"]] = by_status.get(u["status"], 0) + 1
            by_module[u["module"]] = by_module.get(u["module"], 0) + 1
        print(json.dumps({"wave": a.wave, "would_run": len(units),
                          "by_status": by_status, "by_module": by_module,
                          "order": a.order, "class": a.class_,
                          "first": [f"{u['module']}:{u['name']}" for u in units[:10]],
                          "estimate": {
                              "compiles_per_unit": 20,
                              "note": "budget_seconds is a CEILING per unit, not a cost"}},
                         indent=1))
        return 0
    if not units:
        print(json.dumps({"wave": a.wave, "selected": 0,
                          "note": "no units left for this wave/filter"}, indent=1))
        return 0
    # A wave name is an ATTRIBUTION, not a scratch space. Two runs using one name mixed 100
    # rows from an earlier experiment into a later 8-unit run, and `tools/land_handoff.py`
    # selects installable=1 rows BY WAVE - it would have submitted the other run's candidates.
    # (This tool has no landing path at all; that is the orchestrator's call.) Refuse to
    # reopen a wave that already holds rows unless the caller says --force.
    existing = con.execute("SELECT COUNT(*) FROM candidate WHERE wave=?", (a.wave,)).fetchone()
    existing = int(existing[0] if existing else 0)
    if existing and not (a.force or getattr(a, "resume", False)):
        print(json.dumps({
            "wave": a.wave, "selected": 0, "error": "wave already holds rows",
            "rows": existing,
            "note": ("pick a new --wave name (attribution and land_handoff's wave report "
                     "are keyed by wave), or pass --force to append to this one on purpose")}, indent=1))
        return 2
    full = [f"{u['module']}:{u['name']}" for u in units]
    # DEFECT #2167: the rolling pass is exactly `limit` units.  #1947's replacements are
    # selected lazily by ClaimReserveQueue when a worker actually reports a claim race, so
    # a no-race pass never doubles its queue.
    queued_full = full
    # DEFECT #2256: the selection tags the gate-verified wall cells it wants swept WITHOUT
    # the last-mile chain (see select_units).  The tag has to survive the trip through the
    # ProcessPoolExecutor, so carry it on the job rather than on the row.
    # DEFECT #2269: the tag now also carries the body sha the wall was measured on, so the
    # worker can disarm the skip the moment a rung produces a different body.
    _skip_by_unit = {
        f"{u['module']}:{u['name']}": {"stages": list(u.get("skip_stages") or []),
                                       "sha1": str(u.get("skip_stages_sha1") or "")}
        for u in units if u.get("skip_stages")}
    now = time.time()
    con.execute(
        "INSERT INTO candidate_wave(wave, started, units, params_json) VALUES (?,?,?,?) "
        "ON CONFLICT(wave) DO UPDATE SET started=excluded.started, units=excluded.units, "
        "params_json=excluded.params_json",
        (a.wave, now, len(units),
         json.dumps({"status": a.status, "module": a.module, "class": a.class_,
                     "budget_s": a.budget_seconds, "shape_budget": a.shape_budget,
                     "spell_budget": a.spell_budget, "workers": a.workers,
                     "flag_budget": a.flag_budget, "compiler_budget": a.compiler_budget,
                     # `jobs` is the derived compile pool per worker; recording the
                     # product makes the box utilisation auditable after the fact.
                     "jobs": a.jobs, "concurrent_compiles": a.workers * a.jobs,
                     "order": a.order, "rounds": a.rounds,
                     "resweep_boost": bool(getattr(a, "_resweep_boost", False)),
                     # Record the deliberate claim override so the audit can tell a
                     # lane-scoped pass (which WANTS claimed units) from a default sweep.
                     "include_claimed": bool(getattr(a, "include_claimed", False)),
                     "reserve_units": 0, "reserve_mode": "reactive",
                     "skip_stages_units": len(_skip_by_unit),
                     "queued_units": len(queued_full)})))
    con.commit()

    prior = priors(queued_full)
    print(json.dumps({"priors": {"units_with_wall": len(prior.get("by_unit") or {}),
                                 "fixers_measured": len(prior.get("yield") or {})}}),
          flush=True)
    def _job_for(unit: str, prior_map=None) -> dict:
        p = prior_map if prior_map is not None else priors([unit])
        return {"unit": unit, "wave": a.wave,
                "budget_s": a.budget_seconds, "shape_budget": a.shape_budget,
                "spell_budget": a.spell_budget, "deep": not a.shallow,
                "flag_budget": a.flag_budget, "compiler_budget": a.compiler_budget,
                "jobs": a.jobs, "rounds": a.rounds,
                # --include-claimed means the caller WANTS claimed units searched (a
                # lane-scoped pass lifts a body for the unit a lane is working on). Without
                # this the worker answered "claimed by lane X" and a 4-unit scoped pass
                # did nothing.
                "allow_claimed": bool(a.include_claimed),
                # DEFECT #2256: gate-verified wall cells on a forced pass skip the
                # last-mile stages (and the shape/permute ladder) unless a seeder
                # published a new body for them in this pass.
                # DEFECT #2269: and only while the ladder still works the walled body.
                "skip_stages": list((_skip_by_unit.get(unit) or {}).get("stages") or []),
                "skip_stages_sha1": str((_skip_by_unit.get(unit) or {}).get("sha1") or ""),
                "priors": {"by_unit": {unit: (p.get("by_unit") or {}).get(unit, {})},
                           "yield": p.get("yield") or {}}}

    jobs = [_job_for(unit, prior) for unit in queued_full]
    print(json.dumps({"wave": a.wave, "selected": len(units),
                      "reserve": 0, "queued": len(queued_full),
                      "reserve_mode": "reactive",
                      "workers": a.workers,
                      "jobs": a.jobs, "concurrent_compiles": a.workers * a.jobs,
                      "cores": os.cpu_count(), "order": a.order}), flush=True)
    # Record the SELECTION so a watcher can show real progress. Without this the only trace
    # of "how far along is the sweep" is the wave log's stdout, and a dashboard can count
    # finished rows but not the denominator. `wave_plan` is one row per wave; the watcher
    # reads the newest.
    try:
        _pc = db.connect()
        try:
            _pc.execute("CREATE TABLE IF NOT EXISTS wave_plan("
                        "wave TEXT PRIMARY KEY, ts REAL, selected INTEGER, workers INTEGER,"
                        " budget_s REAL, rounds TEXT, order_ TEXT, module TEXT)")
            _pc.execute("INSERT OR REPLACE INTO wave_plan VALUES (?,?,?,?,?,?,?,?)",
                        (a.wave, time.time(), len(units), a.workers, a.budget_seconds,
                         str(a.rounds), a.order, a.module or ""))
            _pc.commit()
        finally:
            _pc.close()
    except sqlite3.Error:
        pass

    counts = new_counts()
    t0 = time.time()
    claim_refresh_ts = 0.0
    reserve = None  # #2167: defined even if the executor never starts
    # The forkserver is stopped in the `finally` below, whatever happens to the wave.
    try:
        with ProcessPoolExecutor(max_workers=a.workers) as pool:
            futures: dict = {}
            pending: set = set()

            def _submit(job: dict) -> None:
                fut = pool.submit(worker, job)
                futures[fut] = job
                pending.add(fut)

            # DEFECT #2167: replacements are submitted only against measured claim losses.
            # The executor loop uses a mutable pending set so futures added by a refill are
            # awaited in the same wave (as_completed snapshots its iterable at construction).
            reserve = ClaimReserveQueue(con, a, full, _job_for, _submit)
            for j in jobs:
                _submit(j)
            while pending:
                ready, pending = wait(pending, return_when=FIRST_COMPLETED)
                for fut in ready:
                    try:
                        out = fut.result()
                    except CancelledError:
                        # DEFECT #1927: cancelled by the claim-race guard below.  Counted
                        # where the cancellation happened, not here, to avoid double counting.
                        continue
                    counts["done"] += 1
                    if out.get("skipped_claimed"):
                        # A lane claimed the unit after selection: no measurement happened, so there
                        # is nothing to persist and it must not count as a failed unit.
                        lost = 1
                        # DEFECT #1927: the first race means the claim set moved.  Refresh it at
                        # most once every 5 s and drop every queued job the lane has since taken,
                        # instead of paying worker startup and a lease check for each one (auto172
                        # paid 465 s for 50 all-skipped jobs).
                        if (not getattr(a, "include_claimed", False)
                                and time.time() - claim_refresh_ts >= 5.0):
                            claim_refresh_ts = time.time()
                            try:
                                _cc = db.connect()
                                try:
                                    now_live = cand_search.claimed_units(_cc)
                                finally:
                                    _cc.close()
                                lost += cancel_claimed_pending(futures, now_live)
                            except Exception:  # noqa: BLE001 - a stale claim check is advisory
                                pass
                        counts["skipped_claimed"] += lost
                        # #2167: one replacement per slot actually lost to a claim race.
                        reserve.note_loss(lost)
                        continue
                    # Close the race between the worker's last boundary check and this write: a lane
                    # can take the unit while the result is queued.  One indexed SELECT per completed
                    # unit is cheap, and a claimed unit must not gain a candidate row.
                    if not getattr(a, "include_claimed", False) and \
                            cand_search.claimed_by_lane(out["unit"]):
                        counts["skipped_claimed"] += 1
                        reserve.note_loss(1)
                        continue
                    counts["built"] += 1 if out.get("built") else 0
                    installable = 1 if (out.get("best") or {}).get("installable") else 0
                    counts["installable"] += installable
                    # A matched unit that a wave re-discovers is predicate-true but not work for
                    # the installer.  Count the open subset separately; `--land` uses it.
                    if installable and (out.get("unit_status") or "") != "matched":
                        counts["new_installable"] += 1
                    if not out.get("built"):
                        if out.get("error"):
                            counts["failed"] += 1        # a crash/traceback: loud, and rare
                        else:
                            counts["no_body"] += 1       # refused: no body of this unit compiles
                    counts["cost_s"] += out.get("cost_s") or 0.0
                    counts["compiles"] += out.get("compiles") or 0
                    counts["skipped_repeat"] += out.get("skipped_repeat") or 0
                    counts["memo_hits"] += out.get("memo_hits") or 0
                    counts["chain_memo_hits"] += out.get("chain_memo_hits") or 0
                    counts["cache_hits"] = counts.get("cache_hits", 0) + (out.get("cache_hits") or 0)
                    try:
                        persist(con, a.wave, out)
                        con.commit()
                    except Exception as exc:  # noqa: BLE001 - persistence failure is loud
                        print(json.dumps({"persist_error": out.get("unit"),
                                          "error": f"{type(exc).__name__}: {exc}"}), flush=True)
                    if counts["done"] % 10 == 0:
                        print(json.dumps({"done": counts["done"], "of": len(units),
                                          "installable": counts["installable"],
                                          "new_installable": counts["new_installable"],
                                          "failed": counts["failed"],
                                          "no_body": counts["no_body"],
                                          "elapsed_s": round(time.time() - t0, 1)}), flush=True)
                    # A live wave's row used to read `units` from the selection (715) while 1,852
                    # units had candidate rows, and exact/cpu stayed 0 until finish.  Keep the row
                    # honest as work lands so the audit and the loop's own stats agree with
                    # `--report`.
                    if counts["done"] % 50 == 0:
                        con.execute(
                            "UPDATE candidate_wave SET units=(SELECT COUNT(DISTINCT unit) FROM "
                            "  candidate WHERE wave=?), exact=?, installable=?, new_installable=?, "
                            "  cpu_s=? WHERE wave=?",
                            (a.wave, counts["installable"], counts["installable"],
                             counts["new_installable"], round(counts["cost_s"], 2), a.wave))
                        con.commit()
    finally:
        _stop_forkserver(a.wave)

    con.execute(
        "UPDATE candidate_wave SET finished=?, units=(SELECT COUNT(DISTINCT unit) FROM "
        "  candidate WHERE wave=?), exact=?, installable=?, new_installable=?, "
        "frontier=?, compiles=?, cpu_s=?, memo_hits=?, chain_memo_hits=?, "
        "skipped_repeat=?, cache_hits=? WHERE wave=?",
        (time.time(), a.wave, counts["installable"], counts["installable"],
         counts["new_installable"], counts["done"] - counts["installable"],
         counts.get("compiles", 0), round(counts["cost_s"], 2),
         counts.get("memo_hits", 0), counts.get("chain_memo_hits", 0),
         counts.get("skipped_repeat", 0), counts.get("cache_hits", 0), a.wave))
    # A unit a lane matched while this wave was running is not work: drop its frontier row
    # now, so the next reader never sees a matched unit as open.  The persist guard above
    # already skips the row at write time; this catches a unit matched after its row landed.
    pruned = _delete_frontier_units(con, stale_frontier_units(con))
    if pruned:
        print(json.dumps({"frontier_pruned_matched": pruned}), flush=True)
    # #2167: record how many reactive replacements were actually consumed. A no-race pass
    # must report reserve_units=0 and queued_units=selected, not a phantom second 50.
    try:
        _pj = con.execute("SELECT params_json FROM candidate_wave WHERE wave=?",
                          (a.wave,)).fetchone()
        if _pj and _pj[0]:
            _params = json.loads(_pj[0])
            _submitted = int(getattr(reserve, "submitted", 0) or 0)
            _params["reserve_units"] = _submitted
            _params["queued_units"] = len(full) + _submitted
            _params["reserve_mode"] = "reactive"
            con.execute("UPDATE candidate_wave SET params_json=? WHERE wave=?",
                        (json.dumps(_params), a.wave))
    except (sqlite3.Error, ValueError, TypeError):  # advisory audit field
        pass
    con.commit()
    # One TU pass for the whole wave, after the per-unit search: a needs-tu member is
    # only as close as its whole translation unit, and that answer is a GROUP BY.
    tu = apply_tu_profile(a.wave)
    print(json.dumps({"tu_profile": tu}), flush=True)

    # NO LANDING.  A wave ends here: the report and `installable_ready` are the hand-off;
    # the orchestrator calls land_manifest itself.  Keeping any landing path in the factory
    # drove configure/ninja and dirtied the whole build on every pass.
    summary = {"wave": a.wave, "selected": len(units), **counts,
               "elapsed_s": round(time.time() - t0, 1),
               "report": report(a.wave)}
    # #2270: run-fresh coverage.  `None` for every other pass, so the supervisor's sweep
    # continuation cannot fire on an order that does not promise a covering walk.
    if getattr(a, "order", None) in ("shuffled", "fresh"):
        summary["run_fresh_pool"] = getattr(a, "_run_fresh_pool", None)
        summary["run_fresh_skipped"] = getattr(a, "_run_fresh_skipped", 0)
    global LAST_SUMMARY
    LAST_SUMMARY = summary
    print(json.dumps(summary, indent=1, default=str))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
