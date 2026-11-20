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
import json
import os
import sqlite3
import sys
import time
from concurrent.futures import ProcessPoolExecutor, as_completed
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
        yield_rows = {r["fixer"]: r for r in (reuse.fixer_yield().get("fixers") or [])}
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
    return {r[0] for r in rows
            if r[0] in done and (last.get(r[0]) or 0.0) < float(r[1] or 0.0)}


# auto122_125836 (2026-11-20) was 0-net: the fresh set was exhausted, all 13 reopened
# close-frontier units were claim-blocked, and the cycle fallback padded the sweep to
# --limit 50 with the least-recently-attempted units.  50/50 reproduced the identical
# objective tuple for 341.9 CPU-s and 0 installs.  Only 13 unclaimed open units had a
# finding newer than their last candidate row, and 0 a newer >=95 cell.  A resweep needs
# NEW ledger evidence, not just an old timestamp.  SFA_NEW_INFO_CYCLE_ONLY=0 restores
# the unconditional pad.
NEW_INFO_CYCLE_ONLY = (os.environ.get("SFA_NEW_INFO_CYCLE_ONLY") or "1") != "0"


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


def _units_with_unchained_bodies(con) -> set[str]:
    """Units that own a size-equal body which was MEASURED and never chained.

    This is the largest untried experiment the ledger owns: 101,392 size-equal bodies over
    2,030 units (2026-11-18), against 12,731 bodies that have ever had a fixer chain run on
    them.  A chain is ~25 s and needs no compile, because the body is already measured.  A
    unit that is saturated for the current chain usually still owns one - 289 of the 1,027
    units in the wall atlas own at least one, 281 of them own ten or more - which is why
    saturation is a reason to CHANGE the experiment, never to drop the unit.
    """
    try:
        return {r[0] for r in con.execute(
            "SELECT DISTINCT unit FROM body_measure "
            "WHERE size_cand=size_retail AND size_cand>0 "
            "  AND (post IS NULL OR post='')")}
    except sqlite3.Error:
        return set()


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
    is built from (19.5 % install for size+multiset equal, 0.43 % for size-equal only).  So
    the fallback is the live body-score order, and it says so out loud.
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
              "body tuple instead of size-ascending (the measured worst order)",
              flush=True)
        return _order_by_body_score(con, rows, "best")
    return sorted(rows, key=lambda r: (
        -state.get(f"{r['module']}:{r['name']}", (0.0, 0.0))[0], r["text_size"],
        r["name"]))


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
    if getattr(args, "order", None) in ("best", "worst"):
        rows = _order_by_body_score(con, rows, args.order)
    if getattr(args, "order", None) == "p":
        rows = _order_by_probability(con, rows)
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
    unchained = _units_with_unchained_bodies(con) if saturated else set()
    # Units already handed off as installable (or already globally installable in candidate
    # rows) are not worth re-spending factory budget on unless explicitly requested.
    # Measured auto95_135540: m8:fn_11_22D0 was re-found installable via close-reverify
    # but was already in installable_handoff/global installable state => 0 net improvement.
    handed_off = set()
    if not explicit and not getattr(args, "force", False):
        try:
            handed_off = {r[0] for r in con.execute(
                "SELECT unit FROM installable_handoff")}
            handed_off |= {r[0] for r in con.execute(
                "SELECT c.unit FROM candidate c WHERE c.installable=1 "
                "AND COALESCE(c.asm_block,0)=0 "
                "AND c.ts=(SELECT MAX(c2.ts) FROM candidate c2 WHERE c2.unit=c.unit)")}
        except sqlite3.Error:
            handed_off = set()
    out = []
    cycle_gated = False
    for row in rows:
        full = f"{row['module']}:{row['name']}"
        if full in done or row["name"] in blocked or full in live or full in handed_off:
            continue
        out.append(row)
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
        base = [r for r in rows
                if f"{r['module']}:{r['name']}" not in blocked
                and f"{r['module']}:{r['name']}" not in live]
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
            informed_pool = information_frontier_units(con, last)
            informed = [r for r in aged
                        if f"{r['module']}:{r['name']}" in informed_pool]
            if not informed:
                # NEW EVIDENCE OVERRIDES COOLDOWN. `aged` is base minus no_gain, so when
                # every open unit is cooled the informed units are filtered out BEFORE this
                # gate sees them: auto124 passes 2-6 selected 0 units while 1,134 units had
                # ledger evidence newer than their last candidate row. A finding/measurement
                # newer than that row is a fresh experiment, not a repeat spend - the window
                # is a cost guard, not a truth guard (same rule as reopened_by_new_information
                # and the close frontier). Fall back to the whole base so informed-but-cooled
                # units re-enter the cycle instead of the factory spinning on empty waves.
                informed = [r for r in base
                            if f"{r['module']}:{r['name']}" in informed_pool]
                if informed:
                    cooled_msg += " (cooldown overridden by newer ledger evidence)"
            if informed:
                aged = informed
                cooled_msg += f", {len(informed)} with newer ledger evidence"
            else:
                # UNCHAINED-BODY FALLBACK.  An unchained stored body (size-equal body that was
                # MEASURED and never chained) is already an untried experiment in the ladder:
                # "a saturated unit is not skipped - it is ranked by which untried experiment
                # it still owns" (see the saturated/unchained comment above).  A NEW-info gate
                # that counts ONLY ledger rows newer than the last candidate row drops those
                # units once the informed open pool is consumed, and the factory spins at 0
                # selected.  Measured auto125: after passes 1-2, 1,100 units still had newer
                # ledger evidence but ALL were matched (0 open) while 304 open units owned an
                # unchained body - and the sole pass-1 objective gain (m9:tu_12_E8CC) was one
                # of the 34 unchained-body units selected.  Falling back to them is a fresh
                # experiment, not a re-derivation of a known tuple.  Exclude installable
                # handoffs: re-finding one is measured 0 net (auto95_135540).
                try:
                    _uch = unchained or _units_with_unchained_bodies(con)
                except Exception:  # noqa: BLE001 - a fallback probe must never stop a sweep
                    _uch = set()
                fresh = [r for r in base
                         if f"{r['module']}:{r['name']}" in _uch
                         and f"{r['module']}:{r['name']}" not in handed_off]
                if fresh:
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
        _exhausted_resweep = False
        try:
            non_cooled = [r for r in base if f"{r['module']}:{r['name']}" not in no_gain]
            if (not aged) or (getattr(args, "limit", None) and len(non_cooled) < int(args.limit)):
                setattr(args, "_resweep_boost", True)
                _exhausted_resweep = True
        except Exception:
            _exhausted_resweep = False
        if _exhausted_resweep:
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
                (hash((_wseed, f"{r['module']}:{r['name']}")) & 0x7fffffff),
                last.get(f"{r['module']}:{r['name']}", 0.0), r["text_size"], r["name"]))
            _order_msg = "wave-rotated-headroom"
        else:
            aged.sort(key=lambda r: (last.get(f"{r['module']}:{r['name']}", 0.0),
                                     r["text_size"], r["name"]))
            _order_msg = "oldest-first"
        out = aged
        if getattr(args, "log_reopen", True):
            print(f"cycle: fresh set searched ({len(done)}); re-sweeping {len(out)} units "
                  f"{_order_msg}{cooled_msg}", flush=True)
    if saturated and out:
        # Stable re-rank: keep the caller's order inside each tier.
        def _lever_tier(row):
            full = f"{row['module']}:{row['name']}"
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
    priority = stale_units | reopened | close_frontier
    if priority or pending_exact or near_tu:
        if args.order != "sample" and not explicit:
            def _tier(row):
                full = f"{row['module']}:{row['name']}"
                if full in priority:
                    return 0
                if full in near_tu:
                    return 1
                return 3 if full in pending_exact else 2
            out.sort(key=_tier)
    if (args.limit and len(out) < args.limit and not explicit and not windowed
            and not cycle_gated):
        # A pass with very few eligible units (e.g. 1 after installable/fresh filtering)
        # wastes supervisor cycles and triggers stop/restart churn on 0-net tiny passes.
        # Top up from the ordered pool, preferring units not in the freshness/no-net
        # cooldown sets, then allowing them as fallback; still exclude this-wave results,
        # installable/handed-off, live claims, blocked.
        try:
            wave_done = {r[0] for r in con.execute(
                "SELECT unit FROM candidate WHERE wave=?", (args.wave,))}
        except sqlite3.Error:
            wave_done = set()
        have = {f"{r['module']}:{r['name']}" for r in out}
        def _append_topup(allow_cooled: bool) -> None:
            for row in rows:
                if len(out) >= args.limit:
                    return
                full = f"{row['module']}:{row['name']}"
                if full in have or full in wave_done or row["name"] in blocked or full in live:
                    continue
                if full in handed_off:
                    continue
                if not allow_cooled and (full in done or full in no_gain):
                    continue
                out.append(row)
                have.add(full)
        _append_topup(False)
        if len(out) < args.limit:
            _append_topup(True)
    if args.limit:
        out = out[:args.limit]
    return out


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
                            _keep_seq_anchor = (float(best.get("seq_exact") or -1.0) >= float(_seq_anchor) - 0.5
                                                and float(best.get("seq_exact") or -1.0) >= float(g[9] or -1.0) + 10.0)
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
    if installable and os.environ.get("SFA_IMAGE_SCREEN", "1") != "0":
        # THE IMAGE PROOF BELONGS TO THE UNIT THAT CLAIMS INSTALLABILITY.  A body can pass
        # every per-unit check and still move the linked artifact: two units differed from
        # retail only in four REL relocation-record fields (0x44 vs 0x3C, a symbol 8 bytes
        # off, same file size) with all unit gates green.  Screening here means the factory
        # never hands off a unit the drain will reject - the same proof, one step earlier.
        _why = ""
        try:
            import link_screen as _LS  # noqa: PLC0415
            _row = {"unit": unit, "src": best.get("src"),
                    "compiler": best.get("compiler") or best.get("effective_compiler") or "",
                    "flags": list(best.get("flags") or best.get("effective_flags") or []),
                    "post": best.get("post") or ""}
            _kept = _LS.screen_entries([_row])
            if not _kept:
                _why = _LS.LAST_ERRORS.get(unit) or "image hash differs"
                if "NOT-ATTRIBUTABLE" in _why:
                    # The image moved outside this unit: the tree is not at its green
                    # baseline, so the screen cannot judge the candidate. Do not hand it a
                    # blocker it did not earn.
                    print(f"  image screen: {unit} not screened (tree moved outside the "
                          f"unit): {_why[:120]}", file=sys.stderr, flush=True)
                    _why = ""
        except Exception as exc:  # noqa: BLE001 - a screen that cannot run must not block
            _why = ""
            print(f"  image screen unavailable for {unit}: {type(exc).__name__}: {exc}",
                  file=sys.stderr, flush=True)
        if _why:
            installable = False
            con.execute(
                "INSERT OR REPLACE INTO candidate_frontier(wave, unit, best_path, objective, "
                "installable, residual_class, blocker, next_lever, needs_new_fixer, tu_cluster, "
                "note, ts, tu_members, tu_ready, stale) "
                "VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                (wave, unit, _rel(best.get("src")), "[]", 1, "image", "image",
                 f"image: {_why}"[:400], 0, out.get("tu_cluster"), "", now, 0, 0, 0))
            con.commit()
            print(f"  image screen refused {unit}: {_why}", file=sys.stderr, flush=True)
    if installable:
        # Hand-off queue for the gated lander (D2).  Writing it here keeps the factory
        # and the installer decoupled: the factory only ever produces installable rows,
        # and the supervisor is the only thing that calls install_units.py.
        try:
            con.execute(
                "INSERT OR REPLACE INTO installable_handoff(unit, ts, reason, detail, src, "
                "compiler, flags, folded) VALUES (?,?,?,?,?,?,?,?)",
                (unit, now, "installable", out.get("next_lever") or "",
                 _rel(best.get("src")),
                 best.get("compiler") or best.get("effective_compiler") or "",
                 " ".join(best.get("flags") or best.get("effective_flags") or []),
                 best.get("folded_exact")))
        except sqlite3.Error:
            pass
        # A unit that becomes installable on a re-run must LEAVE the frontier.  The old
        # row was never deleted, so a wave could list a 100% body as open work (and
        # `spend` ranked it by the candidate's empty blocker).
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
                    choices=["size-asc", "size-desc", "value", "sample", "model", "p",
                             "best", "worst"],
                    help="p = rank by the smart loop's P(install) (measured 4.7x better "
                         "per fresh byte than size-asc); model = stat_ranker")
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
                     "include_claimed": bool(getattr(a, "include_claimed", False))})))
    con.commit()

    full = [f"{u['module']}:{u['name']}" for u in units]
    prior = priors(full)
    print(json.dumps({"priors": {"units_with_wall": len(prior.get("by_unit") or {}),
                                 "fixers_measured": len(prior.get("yield") or {})}}),
          flush=True)
    jobs = [{"unit": unit, "wave": a.wave,
             "budget_s": a.budget_seconds, "shape_budget": a.shape_budget,
             "spell_budget": a.spell_budget, "deep": not a.shallow,
             "flag_budget": a.flag_budget, "compiler_budget": a.compiler_budget,
             "jobs": a.jobs, "rounds": a.rounds,
             # --include-claimed means the caller WANTS claimed units searched (a lane-scoped
             # pass lifts a body for the unit a lane is working on). Without this the worker
             # answered "claimed by lane X" and a 4-unit scoped pass did nothing.
             "allow_claimed": bool(a.include_claimed),
             "priors": {"by_unit": {unit: (prior.get("by_unit") or {}).get(unit, {})},
                        "yield": prior.get("yield") or {}}}
            for unit in full]
    print(json.dumps({"wave": a.wave, "selected": len(units), "workers": a.workers,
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
    # The forkserver is stopped in the `finally` below, whatever happens to the wave.
    try:
        with ProcessPoolExecutor(max_workers=a.workers) as pool:
            futures = {pool.submit(worker, j): j for j in jobs}
            for fut in as_completed(futures):
                out = fut.result()
                counts["done"] += 1
                if out.get("skipped_claimed"):
                    # A lane claimed the unit after selection: no measurement happened, so there
                    # is nothing to persist and it must not count as a failed unit.
                    counts["skipped_claimed"] += 1
                    continue
                # Close the race between the worker's last boundary check and this write: a lane
                # can take the unit while the result is queued.  One indexed SELECT per completed
                # unit is cheap, and a claimed unit must not gain a candidate row.
                if not getattr(a, "include_claimed", False) and \
                        cand_search.claimed_by_lane(out["unit"]):
                    counts["skipped_claimed"] += 1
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
    global LAST_SUMMARY
    LAST_SUMMARY = summary
    print(json.dumps(summary, indent=1, default=str))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
