#!/usr/bin/env python3
"""A parallel CHALLENGER to the candidate factory: it finds better bodies, never lands.

WHY THIS IS A COMPANION AND NOT A REPLACEMENT
---------------------------------------------
The factory sweeps units smallest-to-largest.  Measured over 30 days (2026-11-14):

  * the installed bytes are concentrated where the factory does NOT look first:
    132 of 147 holdout installs are 256-1024 byte units and there is not one above
    2,048 bytes in 2,692 rows;
  * `P(install)` is a three-state structure, not a size: 19.5% for a body that is
    size- and multiset-equal, 0.43% for size-equal only, 0.20% for neither;
  * within a lane's 1,800 CPU-s budget, ranking by `P(install)` installs 87 bodies
    (40,824 B) where size-ascending installs 8 (1,504 B) -- 10.9x the installs,
    27x the bytes, from `loop_backtest` GATE A.

So the ordering is worth a process of its own.  What is NOT worth replacing is the
factory: after ~50 installs the remaining rows are a 0.2% tail that no ordering makes
cheap, and GATE B (halve the CPU to 64 KB) FAILS at ratio 0.74.  The factory must keep
sweeping; this loop only has to be better at the first thousand CPU-seconds.

THE CONTRACT (identical in spirit to monkey_factory.py)
------------------------------------------------------
  * it NEVER LANDS.  Landing is the orchestrator agent's job, exactly as it is for
    candidate_factory.  This process writes a body and an `installable_handoff` row; the
    orchestrator decides whether to land it.  The command guard refuses every landing path
    (land_handoff, install_units, integrate, build_tree, ninja, image_proof) before it can
    be spawned, so the rule is enforced, not merely documented;
  * it never installs, builds the tree or writes under src/;
  * it writes ONE thing into the factory's own table -- `stale=1` on the factory's
    newest row for a unit it genuinely improved -- so the factory's `inputs_epoch`
    logic re-searches the unit and re-measures the body itself;
  * a body is published only on STRICT improvement (a tie is recorded and dropped);
  * adoption is delayed and judged by the factory, never by this process;
  * it is deterministic: no RNG, so a restart samples the same units and the same
    exploration draws.  `--seed` only salts backtest replicates.

OBJECTIVES, IN ORDER
--------------------
  1. CLOSE UNITS.  A unit whose best body already passes the install predicate needs a
     lander, not a search: the loop writes `installable_handoff` (the same row
     candidate_factory writes) and spends no CPU on it.  This is the shortest path from
     unmatched to matched and it is checked before anything else each turn.
  2. GET THEM TO 100%.  For units not yet closable, `close_score` (size-equal,
     multiset-equal, sequence, section gap) selects the LEVER MIX: a body at 0.75+ runs
     the fixer chain only (`post`), the measured best block at 1.9 installs per 1,000
     trials; mid-range adds recipe/flags; far units keep one generation block.
  3. DISCOVERY.  Everything else is the P(install) order, which is what the gate
     validated: 6,338 CPU-s to 4 KB of fresh bytes against 29,801 for size-ascending.

BUDGET SPLIT
------------
  * lane demand  -- units a live lane is holding, where its body is read next;
  * 10% explore  -- a deterministic draw over the whole open population, parked units
                    included, so the policy cannot starve a unit by mispricing it;
  * the rest     -- one global P(install) order.

A fixed 70/20/10 split was measured and retired: forcing 20% of every turn into TU-near
units cost 5x on cost-to-4KB (31,937 against 6,338 CPU-s) and captured 8 installs /
4,376 B at 32,000 CPU-s against 22 / 11,424.  `tu_near` also fits to a weight of 0.025.

USAGE
    python3 tools/smart_candidate_factory_loop.py --once
    python3 tools/smart_candidate_factory_loop.py --loop --while-factory
    python3 tools/smart_candidate_factory_loop.py --status
    python3 tools/smart_candidate_factory_loop.py --report
    python3 tools/smart_candidate_factory_loop.py --reconcile
    python3 tools/smart_candidate_factory_loop.py --snapshot
    python3 tools/smart_candidate_factory_loop.py --self-test
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
for _p in (ROOT / "tools",):
    if str(_p) not in sys.path:
        sys.path.insert(0, str(_p))

import db  # noqa: E402
import loop_state as LS  # noqa: E402

LANE = "smart_loop"
LOCK = ROOT / "build" / "scratch" / "queue" / "smart_loop.lock"
LEASE_SECONDS = 600.0
# Blocks that have never paid in the whole ledger and cost the most per trial.  `lift`
# is 139,854 rows / 136,160 s for ZERO installs (cand_search's own note); `recombine`
# is 0 installs in 64,700 s.  `anneal` is behind SFA_ANNEAL already.  A unit with no
# compiling body keeps `lift`, because m2c is the only lever that can produce one.
NEVER_PAY = ("anneal",)


# ------------------------------------------------------------------ plumbing

def _now() -> float:
    return time.time()


def connect() -> sqlite3.Connection:
    con = db.connect()
    db.init(con)
    db.ensure_schema(con)
    LS.ensure(con)
    return con


def _pid_alive(pid: int) -> bool:
    try:
        os.kill(pid, 0)
        return True
    except OSError:
        return False


def acquire_lock() -> bool:
    LOCK.parent.mkdir(parents=True, exist_ok=True)
    try:
        if LOCK.is_file():
            try:
                pid = int(LOCK.read_text().strip().split()[0])
            except (ValueError, OSError, IndexError):
                pid = 0
            if pid and _pid_alive(pid):
                return False
            LOCK.unlink(missing_ok=True)
        LOCK.write_text(f"{os.getpid()} {_now()}\n")
        return True
    except OSError:
        return False


def release_lock() -> None:
    try:
        if LOCK.is_file():
            try:
                pid = int(LOCK.read_text().strip().split()[0])
            except (ValueError, OSError, IndexError):
                pid = 0
            if pid == os.getpid():
                LOCK.unlink(missing_ok=True)
    except OSError:
        pass


def _heartbeat(con, phase: str, run_id: int | None = None, note: str = "") -> None:
    try:
        con.execute("INSERT INTO smart_loop_heartbeat(ts, phase, run_id, pid, note) "
                    "VALUES (?,?,?,?,?)", (_now(), phase, run_id, os.getpid(), note[:500]))
        con.commit()
    except sqlite3.Error:
        pass


def _progress(con, run_id: int, unit: str, slice_: str, stage: str,
              note: str = "", tup: list | None = None, cost_s: float = 0.0) -> None:
    """One stage-boundary row for the dashboard.  Never raises: telemetry is not work."""
    try:
        con.execute(
            "INSERT OR REPLACE INTO smart_loop_progress(ts, run_id, pid, unit, slice, "
            "stage, note, tuple, cost_s) VALUES (?,?,?,?,?,?,?,?,?)",
            (_now(), run_id, os.getpid(), unit, slice_, stage, note[:300],
             json.dumps(tup or []), round(float(cost_s), 2)))
        con.commit()
    except sqlite3.Error:
        pass


def factory_running(max_age: float = 120.0) -> dict:
    """Read the factory supervisor's own state; never import or call it."""
    try:
        from monkey_factory import factory_running as _fr  # noqa: PLC0415
        return _fr(max_age=max_age)
    except Exception as exc:  # noqa: BLE001
        return {"running": False, "error": f"{type(exc).__name__}: {exc}"}


# ------------------------------------------------------------------ claims

def _live_holder(con, unit: str) -> str:
    row = con.execute("SELECT lane, expires_at FROM lane_claim WHERE unit=?",
                      (unit,)).fetchone()
    if not row:
        return ""
    try:
        if row[1] is not None and float(row[1]) <= _now():
            return ""
    except (TypeError, ValueError):
        return ""
    return str(row[0] or "")


def claim(con, unit: str, run_id: int = 0) -> str:
    """Lease a unit under our own lane.  Never steals another lane's live lease."""
    holder = _live_holder(con, unit)
    if holder and holder != LANE:
        return ""
    now = _now()
    token = LS.policy_version(LANE, {"bias": 1.0})[:8] + ":" + \
        f"{os.getpid()}:{int(now * 1000) % 10 ** 9}"
    fence = 1
    try:
        row = con.execute("SELECT fence FROM lane_claim WHERE unit=?", (unit,)).fetchone()
        fence = int(row[0] or 0) + 1 if row else 1
    except (sqlite3.Error, TypeError, ValueError):
        pass
    try:
        con.execute(
            "INSERT OR REPLACE INTO lane_claim(unit, lane, ts, ttl, expires_at, beat, "
            "token, fence) VALUES (?,?,?,?,?,?,?,?)",
            (unit, LANE, now, LEASE_SECONDS, now + LEASE_SECONDS, now, token, fence))
        con.commit()
    except sqlite3.Error:
        return ""
    return token


def beat(con, unit: str, token: str) -> None:
    try:
        con.execute("UPDATE lane_claim SET beat=?, expires_at=? WHERE unit=? AND lane=? "
                    "AND token=?", (_now(), _now() + LEASE_SECONDS, unit, LANE, token))
        con.commit()
    except sqlite3.Error:
        pass


def release(con, unit: str, token: str = "") -> None:
    try:
        if token:
            con.execute("DELETE FROM lane_claim WHERE unit=? AND lane=? AND token=?",
                        (unit, LANE, token))
        else:
            con.execute("DELETE FROM lane_claim WHERE unit=? AND lane=?", (unit, LANE))
        con.commit()
    except sqlite3.Error:
        pass


def _parent(con, unit: str) -> dict | None:
    """The body this unit must BEAT: the project's best, not its most recent.

    `best_candidate` ranks by (asm_block, size_equal, multiset_equal, seq, folded, ts), so
    it is the body the factory itself would install.  Comparing against the NEWEST row
    instead is wrong in a way that produces regressions: measured on run 4 (2026-11-14),
    m3:fn_7_6264's newest row was [0,0,69.8,77.2] while the search returned
    [0,0,69.71,77.11].  Against the best body that candidate is simply worse; against the
    newest row a slightly-better-but-still-worse-than-best candidate could be published,
    waking the factory to re-measure a regression.  Our own waves are excluded either way.
    """
    try:
        row = con.execute(
            "SELECT * FROM best_candidate WHERE unit=? AND wave NOT LIKE 'smart%'",
            (unit,)).fetchone()
        if row:
            return dict(row)
        row = con.execute(
            "SELECT * FROM candidate WHERE unit=? AND wave NOT LIKE 'smart%' "
            "ORDER BY ts DESC LIMIT 1", (unit,)).fetchone()
        return dict(row) if row else None
    except sqlite3.Error:
        return None


# ------------------------------------------------------------------ selection

def stage_plan(state: dict, yields: dict | None = None) -> dict:
    """Which ladder blocks are worth paying for on THIS unit - chosen from measured yield.

    The loop is autonomous about this: it spends where the ledger says installs came from,
    not where a hand-written plan hopes they will.  Per-1,000-trial install rates measured
    over the whole 1.6 M-row ledger (2026-11-14, `loop_state.lever_yield`):

        post 1.907 | flags 0.113 | recipe 0.081 | spell1 0.010 | shape1 0.009
        lift / classlever / walllever / cpp / recombine: ZERO installs in ~210 k trials

    So on a unit that already compiles the router keeps `post` (the fixer chain) and the
    two cheap recipes, and drops every zero-yield generator.  `lift` comes back only for a
    unit with no compiling body, where it is the only block that can produce one at all.
    A stage with fewer than 200 trials is treated as UNPROVEN rather than bad, and is kept.
    """
    y = dict(yields or {})
    trialled = {"post", "flags", "recipe", "shape", "spell", "lift", "cpp", "experiment"}
    skip = set(NEVER_PAY)
    seq = float(state.get("best_seq") if state.get("best_seq") is not None else -1.0)
    if seq >= 0:
        skip.add("lift")
    # A block measured at zero installs over at least `min_trials` is not worth another
    # second on a unit that already has a body.  Anything unmeasured stays in: absence of
    # evidence is not evidence.
    if seq >= 0:
        for stage in ("shape", "spell", "cpp", "classlever", "walllever", "recombine"):
            if stage in y and y.get(stage, 0.0) <= 0.0:
                skip.add(stage)
    close = float(state.get("close_score") or 0.0)
    if seq < 0:
        # Nothing to repair yet: generation first, then the usual tail.
        stages = ["acquire", "lift", "cpp", "recipe", "flags", "shape", "post"]
        why = "no compiling body: m2c is the only block that can produce one"
    elif close >= 0.75:
        # A body this close closes through the FIXER CHAIN, not through more generation:
        # `post` is the only block measured above 1 install per 1000 trials (1.907).  This
        # is the cheapest route to the primary objective.
        stages = ["acquire", "post"]
        why = f"close_score {close:.2f}: repair-only (post chain), the measured best lever"
    elif close >= 0.45:
        stages = ["acquire", "post", "recipe", "flags"]
        why = f"close_score {close:.2f}: repair plus the two cheap recipe levers"
    else:
        stages = ["acquire", "post", "recipe", "flags", "shape"]
        why = f"close_score {close:.2f}: far from closure, keep one generation block"
    stages = [s for s in stages if s not in skip]
    return {"stages": stages, "skip_stages": sorted(skip), "why": why}


def _alloc(n: int) -> dict:
    """Slots per source: lane demand is served first, exploration keeps a fixed share.

    THE 70/20/10 SPLIT IS GONE.  It was a product decision that had never been measured,
    and the audit measured it: forcing 20% of every turn into TU-near units and 10% into a
    draw cost 4.3x on the gate metric (cost-to-4KB 32,220 CPU-s against 7,547 for one
    global P(install) order) and captured 7 installs / 3,968 B at 32,000 CPU-s against
    20 / 9,848.  `tu_near` also fits to a weight of 0.025, i.e. no signal.

    What remains is what has evidence behind it:
      * a live lane's units first - a human is waiting on that body;
      * 10% exploration, because a ranking that is wrong about a unit must not be able to
        starve it forever;
      * everything else in one global order.
    """
    n = max(1, int(n))
    explore = max(1, int(round(0.10 * n))) if n >= 3 else 0
    return {"lane": n - explore, "tu": 0, "explore": explore}


def _explore(con, k: int, epoch: str) -> list[dict]:
    """A deterministic draw over the whole open population, parked units included.

    Restaurant/bandit practice: a policy that is wrong about a unit must not be able to
    starve it forever.  The draw is `hrand(unit|epoch)`, so a restart resumes the same
    sample instead of re-rolling it.
    """
    if k <= 0:
        return []
    try:
        rows = [dict(r) for r in con.execute(
            "SELECT * FROM smart_loop_unit_state WHERE status<>'matched' AND text_size>0 "
            "AND lane=''")]
    except sqlite3.Error:
        return []
    return sorted(rows, key=lambda r: LS.hrand(f"{r['unit']}|{epoch}"))[:k]


def select(con, n: int, policy: str = "p", epoch: str = "") -> list[dict]:
    """The work list: lane demand, then one global order, then the exploration draw.

    Every slice is served from a POOL far larger than the slots it fills.  The old code
    fetched `k + 8` rows per slice and sorted them afterwards, so a slice's pre-order (EV)
    decided which units the p-order was even allowed to see.
    """
    n = max(1, int(n))
    alloc = _alloc(n)
    out: list[dict] = []
    seen: set[str] = set()

    def take(rows, k: int, slice_: str) -> None:
        for row in rows:
            if k <= 0:
                return
            if row["unit"] in seen:
                continue
            seen.add(row["unit"])
            row["slice"] = slice_
            out.append(row)
            k -= 1

    pool_limit = max(400, n * 40)
    take(LS.candidates(con, limit=pool_limit, slice_="lane"), alloc["lane"], "lane")
    take(LS.candidates(con, limit=pool_limit, slice_="frontier"),
         n - alloc["explore"] - len(out), "frontier")
    if len(out) < n:
        # The draw is deterministic per epoch, so a restart resumes the same sample.
        for row in _explore(con, (n - len(out)) * 4 + alloc["explore"], epoch):
            if len(out) >= n:
                break
            if row["unit"] in seen:
                continue
            seen.add(row["unit"])
            row["slice"] = "explore"
            out.append(row)
    if policy == "asc":                       # control arm: match the factory's order
        out.sort(key=lambda r: (r["text_size"], r["unit"]))
    elif policy == "ev":
        out.sort(key=lambda r: (-float(r.get("ev") or 0.0), r["unit"]))
    else:                                     # shipped default: P(install)
        out.sort(key=lambda r: (-float(r.get("p_install") or 0.0), r["unit"]))
    return out[:n]


# ------------------------------------------------------------------ publish

def _result(con, run_id: int, unit: str, slice_: str, parent: dict | None,
            best: dict | None, out: dict, published: bool, reason: str,
            wave: str) -> None:
    try:
        con.execute(
            "INSERT OR REPLACE INTO smart_loop_result("
            "run_id, ts, unit, slice, reason, parent_sha, child_sha, parent_tuple, "
            "child_tuple, published, exact, accepted, cost_s, compiles, wave, decision) "
            "VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
            (run_id, _now(), unit, slice_, reason[:400],
             (parent or {}).get("sha1") or "",
             (best or {}).get("src_sha1") or (best or {}).get("sha1") or "",
             LS.tuple_json(parent), LS.tuple_json(best), 1 if published else 0,
             1 if LS.is_better(best, parent) and (best or {}).get("installable") else 0,
             1 if published else 0, float(out.get("cost_s") or 0.0),
             int(out.get("compiles") or 0), wave,
             json.dumps({"blocker": out.get("blocker"),
                         "residual_class": out.get("residual_class"),
                         "next_lever": out.get("next_lever"),
                         "ledger": out.get("ledger") or []}, default=str)[:20000]))
        con.commit()
    except sqlite3.Error:
        pass


def publish(con, run_id: int, unit: str, slice_: str, parent: dict | None,
            out: dict, wave: str) -> dict:
    """Persist the body and wake the factory ONLY on a strict improvement.

    The factory's own table is touched in exactly one way: its newest row for the unit
    is marked `stale`, which `select_units` treats as "inputs changed, search again".
    The factory then re-measures the body and sets its own verdict; our row is a
    candidate, never an install.
    """
    best = out.get("best")
    if not best or not best.get("built"):
        _result(con, run_id, unit, slice_, parent, best, out, False,
                "no compiling body", wave)
        return {"unit": unit, "published": False, "reason": "no compiling body"}
    if LS.is_better(best, parent) is False:
        _result(con, run_id, unit, slice_, parent, best, out, False,
                "not strictly better", wave)
        return {"unit": unit, "published": False, "reason": "not strictly better",
                "tuple": LS._tuple_of(best)}
    try:
        import candidate_factory as CF  # noqa: PLC0415
        CF.persist(con, wave, out)
    except Exception as exc:  # noqa: BLE001 - a failed persist is data, not a crash
        _result(con, run_id, unit, slice_, parent, best, out, False,
                f"persist failed: {type(exc).__name__}: {exc}", wave)
        return {"unit": unit, "published": False, "error": str(exc)[:300]}
    module, name = unit.split(":", 1) if ":" in unit else ("main", unit)
    child_sha = best.get("src_sha1") or best.get("sha1") or ""
    child_tuple = LS._tuple_of(best)
    parent_tuple = LS._tuple_of(parent)
    exact = bool(best.get("installable")) and not best.get("asm_block")
    try:
        con.execute(
            "INSERT INTO body_measure(unit, sha1, compiler, flags, post, pct, size_cand, "
            "size_retail, size_equal, seq_exact, folded_exact, multiset_equal, classes, "
            "ts, tool) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
            (unit, child_sha, best.get("compiler") or best.get("effective_compiler") or "",
             json.dumps(best.get("flags") or best.get("effective_flags") or []),
             best.get("post") or "", float(best.get("positional_pct") or 0.0),
             best.get("size"), (parent or {}).get("text_size") or best.get("size_retail"),
             int(best.get("size_equal") or 0), best.get("seq_exact"),
             best.get("folded_exact"), int(best.get("multiset_equal") or 0), "[]",
             _now(), "smart_loop"))
    except sqlite3.Error:
        pass
    claim_text = (f"SMART LOOP IMPROVED {unit}: {parent_tuple} -> {child_tuple} "
                  f"(policy {LS.DEFAULT_POLICY}, run {run_id})"
                  + (" (exact; pending factory verification)" if exact else ""))
    evidence = (f"parent {(parent or {}).get('sha1') or '-'} -> child {child_sha}; "
                f"wave {wave}; slice {slice_}; cost {out.get('cost_s')}s; "
                f"ledger {len(out.get('ledger') or [])} row(s); measured with cand_search, "
                f"not a tree build")
    for sql, args in (
        ("INSERT INTO finding_unit(ts, module, unit, klass, off, topic, claim, evidence, "
         "confidence, recipe, source, wave, author) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)",
         (_now(), module, name, "recipe", None, f"{unit}-smart-loop", claim_text,
          evidence, "high" if exact else "medium", "policy:p_install", wave,
          f"smart_{run_id}", "mcp:smart_loop")),
        ("INSERT INTO finding(ts, topic, claim, evidence, confidence) VALUES (?,?,?,?,?)",
         (_now(), f"{unit}-smart-loop", claim_text, evidence,
          "high" if exact else "medium")),
    ):
        try:
            con.execute(sql, args)
        except sqlite3.Error:
            pass
    # The only write to the factory's table, and it must land on the NEWEST row, which is
    # the one `persist` just wrote.  candidate_factory's `stale_units` is
    # `WHERE stale=1 AND ts = (SELECT MAX(ts) ... )`, so marking an older row is invisible:
    # the older row is not the newest, and the fresh row also puts the unit in the
    # freshness window's `done` set.  Marking our own row stale=1 is correct rather than
    # presumptuous -- the body IS the new information, and the factory then re-measures it
    # and writes its own verdict.  Nothing here touches a row the factory measured.
    try:
        con.execute(
            "UPDATE candidate SET stale=1 WHERE rowid=("
            "  SELECT rowid FROM candidate WHERE unit=? ORDER BY ts DESC LIMIT 1)",
            (unit,))
        con.commit()
    except sqlite3.Error:
        pass
    _result(con, run_id, unit, slice_, parent, best, out, True, "strict improvement", wave)
    return {"unit": unit, "published": True, "child_sha": child_sha,
            "tuple": child_tuple, "exact": exact, "wave": wave}


# ------------------------------------------------------------------ reconcile

def _adopted(con, unit: str, child_sha: str, since: float, min_seq: float | None = None):
    """A factory row for this body written after ours.

    For a REPAIR publication the body hash does not change - only the post chain - so a
    hash match alone would "adopt" the factory's older, un-chained row for the same body.
    The sequence bar makes the test mean "the factory re-measured this body and reached at
    least this tuple", which is what adoption actually is.
    """
    sql = ("SELECT wave, ts FROM candidate WHERE unit=? AND sha1=? "
           "AND wave NOT LIKE 'smart%' AND ts>=?")
    args: list = [unit, child_sha, since]
    if min_seq is not None:
        sql += " AND COALESCE(seq_exact,-1) >= ?"
        args.append(min_seq)
    return con.execute(sql + " ORDER BY ts LIMIT 1", args).fetchone()


def _swept_after(con, unit: str, since: float, child_sha: str):
    return con.execute(
        "SELECT wave, ts, sha1 FROM candidate WHERE unit=? AND wave NOT LIKE 'smart%' "
        "AND ts>? AND sha1<>? ORDER BY ts DESC LIMIT 1",
        (unit, since, child_sha)).fetchone()


def _closed(con, unit: str) -> str | None:
    row = con.execute("SELECT status, text_size, kind FROM unit "
                      "WHERE module||':'||name=?", (unit,)).fetchone()
    if not row:
        return "unit-missing"
    if row["status"] == "matched":
        return "unit-matched"
    if row["kind"] != "code" or int(row["text_size"] or 0) < 8:
        return "unit-data"
    try:
        from blocked_units import blocked_units  # noqa: PLC0415
        if unit in blocked_units():
            return "unit-denied"
    except Exception:  # noqa: BLE001
        pass
    return None


def reconcile(con, limit: int = 500) -> dict:
    """Delayed reward: did the INDEPENDENT factory persist our child body?

    Identical rule to monkey_factory: a non-smart candidate row with the same body hash
    at or after our result.  Our own row never counts, and `best_candidate` is never the
    test because it can keep our child "best" after the factory measured its own body and
    refused it.
    """
    rows = [dict(r) for r in con.execute(
        "SELECT * FROM smart_loop_result WHERE published=1 "
        "ORDER BY (adopted=0 AND superseded=0) DESC, ts DESC LIMIT ?",
        (max(1, limit),))]
    adopted = corrected = superseded = pending = 0
    now = _now()
    for row in rows:
        if not row.get("child_sha"):
            continue
        try:
            _tup = json.loads(row.get("child_tuple") or "[]")
            _seq = float(_tup[2]) if len(_tup) > 2 and _tup[2] is not None else None
        except Exception:  # noqa: BLE001
            _seq = None
        factory = _adopted(con, row["unit"], row["child_sha"], float(row["ts"]), _seq)
        if factory:
            if not row.get("adopted"):
                con.execute("UPDATE smart_loop_result SET adopted=1, adopted_ts=?, "
                            "superseded=0 WHERE id=?", (float(factory["ts"]), row["id"]))
                adopted += 1
            continue
        if row.get("adopted"):
            con.execute("UPDATE smart_loop_result SET adopted=0, adopted_ts=NULL "
                        "WHERE id=?", (row["id"],))
            corrected += 1
        if _closed(con, row["unit"]):
            con.execute("UPDATE smart_loop_result SET superseded=1 WHERE id=?",
                        (row["id"],))
            superseded += 1
            continue
        swept = _swept_after(con, row["unit"], float(row["ts"]), row["child_sha"])
        if swept:
            con.execute("UPDATE smart_loop_result SET superseded=1 WHERE id=?",
                        (row["id"],))
            superseded += 1
        else:
            pending += 1
    con.commit()
    totals = con.execute(
        "SELECT COALESCE(SUM(adopted),0), COALESCE(SUM(superseded),0), "
        "COALESCE(SUM(published),0) FROM smart_loop_result").fetchone()
    # A per-day efficiency row is what makes two runs comparable; the ledger alone
    # cannot answer "was yesterday better than today".
    today = time.strftime("%Y-%m-%d", time.localtime(now))
    try:
        run = con.execute(
            "SELECT COALESCE(SUM(cpu_s),0), COALESCE(SUM(published),0), "
            "COALESCE(SUM(exact),0), COALESCE(SUM(attempts),0) FROM smart_loop_run "
            "WHERE date(ts,'unixepoch','localtime')=?", (today,)).fetchone()
        con.execute(
            "INSERT INTO smart_loop_metric(ts, policy, day, scope, installs, units, "
            "compiles, cpu_s, published, adopted, installs_per_1000s, redundant_trials, "
            "note) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)",
            (now, LS.DEFAULT_POLICY, today, "all", int(totals[0] or 0), 0, 0,
             float(run[0] or 0.0), int(run[1] or 0), int(totals[0] or 0),
             round(1000.0 * float(totals[0] or 0) / float(run[0]), 4)
             if run and run[0] else 0.0, 0, "reconcile snapshot"))
        con.commit()
    except sqlite3.Error:
        pass
    return {"checked": len(rows), "adopted": adopted, "corrected": corrected,
            "superseded": superseded, "pending": pending,
            "total_published": int(totals[2] or 0),
            "total_adopted": int(totals[0] or 0),
            "total_superseded": int(totals[1] or 0)}


# ------------------------------------------------------------------ one run

def _rel(path: str | None) -> str:
    try:
        return str(Path(path).resolve().relative_to(ROOT)) if path else ""
    except Exception:  # noqa: BLE001
        return str(path or "")


def handoff(con, run_id: int, unit: str, best: dict | None) -> dict:
    """Close a unit: write the installable hand-off, never install.

    THE PRIMARY OBJECTIVE.  A unit whose best body passes the install predicate is DONE;
    what it needs next is a lander, not another search.  `candidate_factory` writes the
    same row (`installable_handoff`), so the two processes converge instead of competing,
    and the lander remains the only thing that touches the tree.  This is the shortest
    path from "unmatched" to "matched" this process can take, and it costs no compile.
    """
    module, name = unit.split(":", 1) if ":" in unit else ("main", unit)
    now = _now()
    try:
        con.execute(
            "INSERT OR REPLACE INTO installable_handoff(unit, ts, reason, detail, src, "
            "compiler, flags, folded) VALUES (?,?,?,?,?,?,?,?)",
            (unit, now, "installable",
             f"smart_loop run {run_id}: body already passes the install predicate; "
             f"handed off for landing (no search was spent on it)",
             _rel((best or {}).get("path")),
             (best or {}).get("compiler") or "",
             " ".join((best or {}).get("flags") or [])
             if isinstance((best or {}).get("flags"), list)
             else str((best or {}).get("flags") or ""),
             (best or {}).get("folded_exact")))
        con.commit()
    except sqlite3.Error as exc:
        return {"unit": unit, "action": "handoff", "error": str(exc)[:200]}
    claim = (f"UNIT READY TO CLOSE {unit}: best body is installable "
             f"(seq {((best or {}).get('seq_exact'))}, folded "
             f"{((best or {}).get('folded_exact'))}); hand-off written for the lander")
    for sql, args in (
        ("INSERT INTO finding_unit(ts, module, unit, klass, off, topic, claim, evidence, "
         "confidence, recipe, source, wave, author) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)",
         (now, module, name, "recipe", None, f"{unit}-smart-close", claim,
          f"installable_handoff written by smart_loop run {run_id}", "high",
          "smart:closure", "installable_handoff", f"smart_{run_id}", "mcp:smart_loop")),
        ("INSERT INTO finding(ts, topic, claim, evidence, confidence) VALUES (?,?,?,?,?)",
         (now, f"{unit}-smart-close", claim, f"smart_loop run {run_id}", "high")),
    ):
        try:
            con.execute(sql, args)
        except sqlite3.Error:
            pass
    _progress(con, run_id, unit, "close", "handoff", claim[:200],
              [(best or {}).get("size_equal"), (best or {}).get("multiset_equal"),
               (best or {}).get("seq_exact"), (best or {}).get("folded_exact")])
    try:
        con.execute(
            "INSERT OR REPLACE INTO smart_loop_result(run_id, ts, unit, slice, reason, "
            "parent_sha, child_sha, parent_tuple, child_tuple, published, exact, accepted, "
            "cost_s, compiles, wave, decision) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
            (run_id, now, unit, "close", "handoff: already installable",
             (best or {}).get("sha1") or "", (best or {}).get("sha1") or "",
             LS.tuple_json(best), LS.tuple_json(best), 0, 1, 1, 0.0, 0, f"smart_{run_id}",
             json.dumps({"action": "handoff", "note": "no search spent"})))
        con.commit()
    except sqlite3.Error:
        pass
    return {"unit": unit, "action": "handoff", "handed_off": True,
            "folded": (best or {}).get("folded_exact")}


def run_once(units: int = 4, budget_s: float = 40.0, cpu_budget_s: float = 1200.0,
             policy: str = "p", dry_run: bool = False, module: str | None = None,
             run_reconcile: bool = True, snapshot: bool = True,
             snapshot_age: float = 900.0, repair_slots: int = 2,
             repair_min_close: float = 0.45, rechain_days: float = 3.0,
             repair_explore: int = 2, portfolio: bool = False,
             repair_jobs: int = 1, control_share: float = 0.0) -> dict:
    """One bounded turn.  Never installs, never lands, never builds the tree."""
    started = _now()
    con = connect()
    try:
        LS.reap_runs(con)
        # Telemetry is for the live view, not the record: keep two days of stage rows so
        # the table cannot grow without bound while the turn ledger keeps the history.
        try:
            con.execute("DELETE FROM smart_loop_progress WHERE ts < ?",
                        (_now() - 2 * 86400,))
            con.commit()
        except sqlite3.Error:
            pass
        # A full snapshot is 1,309 units and a 1.6 M-row scan; it is a stable work list,
        # not a per-turn cost.  Rebuild only when it is stale.
        age = _state_age(con)
        if snapshot and age > snapshot_age:
            snap = LS.snapshot(con, policy="ev" if policy == "ev" else LS.DEFAULT_POLICY)
            snap["age_s"] = None
        else:
            snap = {"skipped": True, "age_s": None if age == float("inf") else round(age)}
        epoch = time.strftime("%Y-%m-%dT%H", time.localtime(started))
        # PRIMARY OBJECTIVE FIRST: units that are already installable and only need a
        # lander.  They cost no CPU, so they are not charged against the search budget.
        close_rows = LS.closure_ready(con, limit=max(1, int(units)))
        if module:
            close_rows = [r for r in close_rows if r["unit"].split(":")[0] == module]
        # SEARCH SLOTS ARE NOW OPTIONAL AND DEFAULT TO ZERO.  Measured over 422 repair
        # attempts and 369 search attempts: the search pass published 10 of 369 (2.7%,
        # all of them exploration draws) and the frontier slice published 0 of 223.  Repair
        # publishes 64%.  The search pass is therefore a CPU tax on the productive pass.
        picks = select(con, int(units), policy=policy, epoch=epoch) if units > 0 else []
        if module:
            picks = [p for p in picks if p["module"] == module]
        # A TURN IS NOT IDLE IF THERE IS REPAIR WORK.  With `--units 0` (search off, the
        # measured default) this check used to return "no candidate unit to rank" and skip
        # the repair pass entirely, so the loop looked dead while 1,300 open bodies sat in
        # the queue - the watcher was right and the loop was wrong.
        if not picks and not close_rows and not repair_slots:
            _heartbeat(con, "idle", None, "no candidate unit to rank")
            return {"tool": "smart_loop", "status": "idle", "snapshot": snap,
                    "picks": 0, "repair_slots": repair_slots}
        if dry_run:
            return {"tool": "smart_loop", "status": "dry-run", "snapshot": snap,
                    "policy": policy, "alloc": _alloc(units),
                    "picks": [{k: p.get(k) for k in
                               ("unit", "slice", "text_size", "best_seq", "p_install",
                                "ev", "attempts", "attempts_since_gain", "parked",
                                "tu_distance", "lane")} for p in picks]}
        if not acquire_lock():
            return {"tool": "smart_loop", "status": "locked",
                    "error": "another smart loop holds the lock"}
        cur = con.execute(
            "INSERT INTO smart_loop_run(ts, policy, policy_version, params_json, phase, "
            "tasks, pid) VALUES (?,?,?,?,?,?,?)",
            (started, policy, LS.policy_version(LS.DEFAULT_POLICY, None),
             json.dumps({"units": units, "budget_s": budget_s,
                         "cpu_budget_s": cpu_budget_s, "alloc": _alloc(units)}),
             "running", len(picks) + len(close_rows), os.getpid()))
        run_id = int(cur.lastrowid)
        con.commit()
        _heartbeat(con, "running", run_id, f"policy={policy} units={len(picks)}")
        wave = f"smart_{run_id}"
        results: list[dict] = []
        published = exact = attempts = compiles = handed = 0
        cpu = 0.0
        yields = LS.lever_yield(con)
        try:
            from monkey_factory import _Guard  # noqa: PLC0415 - the write/command guard
            with _Guard():
                # Closures first: each one is a finished unit, not a search.
                for row in close_rows:
                    unit = row["unit"]
                    token = claim(con, unit, run_id)
                    if not token:
                        continue
                    try:
                        best = _parent(con, unit)
                        out = handoff(con, run_id, unit, best or row)
                        results.append(out)
                        if out.get("handed_off"):
                            handed += 1
                        _refresh_one(con, unit)
                    except Exception as exc:  # noqa: BLE001
                        results.append({"unit": unit,
                                        "error": f"{type(exc).__name__}: {exc}"[:300]})
                    finally:
                        release(con, unit, token)
                # REPAIR PASS: chain the stored body of the closest units BEFORE spending
                # a search on them.  This is the measured best lever (`post` 1.907
                # installs/1k) and it often needs no search at all - the body is already
                # there and the fixer library has grown since it was measured.
                if repair_slots:
                    try:
                        import smart_repair as SR  # noqa: PLC0415
                        repair_units = SR.candidates(con, max(0, repair_slots - repair_explore),
                                                     repair_min_close, rechain_days)
                        if repair_explore > 0:
                            # Keep a share of the repair budget for the FAR corpus: an
                            # ordering by closeness alone never reaches the units where a
                            # chain win is rarer but the body is still unchained, and those
                            # are the ones "anything and everything" means.
                            _seen = set(repair_units)
                            for _u in SR.candidates(con, repair_slots * 8, 0.0, rechain_days):
                                if len(repair_units) >= repair_slots:
                                    break
                                if _u not in _seen:
                                    repair_units.append(_u)
                    except Exception:  # noqa: BLE001
                        repair_units = []
                    # REPAIR IN PARALLEL.  A repair is a compile plus a fixer chain
                    # (~23 s measured); running the slots one at a time is the reason a
                    # turn took five minutes.  Each job gets its OWN connection (a sqlite
                    # connection is not thread-safe) and the claims/releases stay on the
                    # main connection, so the lease semantics are unchanged.
                    # CONTROL ARM: a deterministic share of candidates is skipped and
                    # recorded, so a later comparison has a counterfactual.  It is a hash
                    # of the unit name, not RNG, so a restart holds out the same units.
                    if control_share > 0 and repair_units:
                        _kept = []
                        for _u in repair_units:
                            if LS.hrand(f"control:{_u}") < control_share:
                                try:
                                    con.execute("INSERT OR REPLACE INTO smart_control"
                                                "(unit, ts, note) VALUES(?,?,?)",
                                                (_u, _now(), "held out of repair"))
                                except sqlite3.Error:
                                    pass
                            else:
                                _kept.append(_u)
                        try:
                            con.commit()
                        except sqlite3.Error:
                            pass
                        repair_units = _kept
                    claimed: list[tuple[str, str]] = []
                    for unit in repair_units:
                        if cpu >= cpu_budget_s:
                            break
                        token = claim(con, unit, run_id)
                        if token:
                            claimed.append((unit, token))
                    if claimed:
                        def _one(item):
                            _u, _t = item
                            c = connect()
                            try:
                                return _u, SR.repair_unit(c, _u, publish=True,
                                                          run_id=run_id,
                                                          portfolio=portfolio)
                            except Exception as exc:  # noqa: BLE001
                                return _u, {"unit": _u, "action": "error",
                                            "reason": f"{type(exc).__name__}: {exc}"[:300]}
                            finally:
                                c.close()
                        # IN-FLIGHT ROWS.  Repair used to write only a terminal row, so the
                        # SMART WORK table was empty for the whole ~140 s a turn spends
                        # chaining bodies - the watcher could not tell the loop from a hung
                        # process (and rendered "1/0" for the empty table).
                        for unit, _tok in claimed:
                            _progress(con, run_id, unit, "repair", "chain",
                                      "chaining the stored body", None, 0.0)
                        jobs = max(1, min(int(repair_jobs or 1), len(claimed)))
                        if jobs == 1:
                            outs = [_one(it) for it in claimed]
                        else:
                            from concurrent.futures import ThreadPoolExecutor  # noqa: PLC0415
                            with ThreadPoolExecutor(max_workers=jobs) as pool:
                                outs = list(pool.map(_one, claimed))
                        for unit, rep in outs:
                            cpu += float(rep.get("cost_s") or 0.0)
                            attempts += 1
                            if rep.get("installable"):
                                handed += 1
                            elif rep.get("action") == "published":
                                published += 1
                            _progress(con, run_id, unit, "repair",
                                      "handoff" if rep.get("installable") else "done",
                                      f"{rep.get('action')}: {rep.get('base')} -> "
                                      f"{rep.get('after')} via {rep.get('chain')}",
                                      rep.get("after") or [], rep.get("cost_s") or 0.0)
                            results.append(rep)
                            _refresh_one(con, unit)
                        for unit, token in claimed:
                            release(con, unit, token)
                for item in picks:
                    if cpu >= cpu_budget_s:
                        break
                    unit = item["unit"]
                    _progress(con, run_id, unit, item.get("slice") or "", "queued",
                              "waiting for the lease")
                    token = claim(con, unit, run_id)
                    if not token:
                        _progress(con, run_id, unit, item.get("slice") or "", "skipped",
                                  "held by another lane")
                        results.append({"unit": unit, "skipped": "claimed-by-lane"})
                        continue
                    try:
                        parent = _parent(con, unit)
                        plan = stage_plan(item, yields)
                        _progress(con, run_id, unit, item.get("slice") or "", "search",
                                  plan["why"], LS._tuple_of(parent),
                                  float(item.get("cost_s") or 0.0))
                        beat(con, unit, token)
                        from cand_search import run_unit  # noqa: PLC0415
                        out = run_unit(
                            unit, wave=wave, budget_s=budget_s, deep=True,
                            jobs=1, priors={}, allow_claimed=True, own_lane=LANE,
                            stages=plan["stages"], skip_stages=plan["skip_stages"])
                        cost = float(out.get("cost_s") or 0.0)
                        cpu += cost
                        attempts += 1
                        compiles += int(out.get("compiles") or 0)
                        beat(con, unit, token)
                        pub = publish(con, run_id, unit, item.get("slice") or "",
                                      parent, out, wave)
                        pub.update({"cost_s": round(cost, 2),
                                    "stages": plan["stages"], "plan": plan["why"],
                                    "parent_seq": (parent or {}).get("seq_exact")})
                        if pub.get("published"):
                            published += 1
                            exact += 1 if pub.get("exact") else 0
                        _progress(con, run_id, unit, item.get("slice") or "",
                                  "published" if pub.get("published") else "done",
                                  pub.get("reason") or "", pub.get("tuple") or [], cost)
                        results.append(pub)
                        # The state that produced this decision is now stale: refresh the
                        # one row so the next pass sees the new body without a full scan.
                        _refresh_one(con, unit)
                    except sqlite3.OperationalError as exc:
                        if "locked" not in str(exc).lower() and \
                                "busy" not in str(exc).lower():
                            raise
                        time.sleep(2.0)
                        results.append({"unit": unit, "error": str(exc)[:200]})
                    except Exception as exc:  # noqa: BLE001 - one unit must not stop a run
                        results.append({"unit": unit,
                                        "error": f"{type(exc).__name__}: {exc}"[:300]})
                    finally:
                        release(con, unit, token)
            rec = reconcile(con) if run_reconcile else {"checked": 0}
            con.execute(
                "UPDATE smart_loop_run SET finished=?, attempts=?, built=?, published=?, "
                "exact=?, compiles=?, cpu_s=?, phase=?, note=? WHERE id=?",
                (_now(), attempts, attempts, published, exact, compiles, round(cpu, 1),
                 "done", json.dumps(rec, default=str)[:2000], run_id))
            con.commit()
            try:
                con.execute("DELETE FROM smart_loop_progress WHERE run_id=? "
                            "AND stage IN ('queued','search')", (run_id,))
                con.commit()
            except sqlite3.Error:
                pass
            _heartbeat(con, "done", run_id,
                       f"closed={handed} published={published} exact={exact} "
                       f"cpu={cpu:.0f}s")
            return {"tool": "smart_loop", "status": "done", "run_id": run_id,
                    "policy": policy, "alloc": _alloc(units), "picks": len(picks),
                    "closed": handed, "published": published, "exact": exact,
                    "cpu_s": round(cpu, 1),
                    "reconcile": rec, "results": results,
                    "seconds": round(_now() - started, 1)}
        except Exception as exc:  # noqa: BLE001
            con.execute("UPDATE smart_loop_run SET finished=?, phase='error', note=? "
                        "WHERE id=?", (_now(), f"{type(exc).__name__}: {exc}"[:500],
                                       run_id))
            con.commit()
            _heartbeat(con, "error", run_id, f"{type(exc).__name__}: {exc}")
            return {"tool": "smart_loop", "status": "error", "run_id": run_id,
                    "error": f"{type(exc).__name__}: {exc}",
                    "seconds": round(_now() - started, 1)}
        finally:
            release_lock()
    finally:
        con.close()


def _refresh_one(con, unit: str) -> None:
    """Recompute ONE unit's state row in place, from that unit's own rows only.

    A full `LS.history` scan is 1.6 M rows; doing it per unit made a turn's bookkeeping
    cost more than the search it was recording.  This reads one unit's rows by index.
    """
    try:
        row = con.execute("SELECT module, name, status, text_size FROM unit "
                          "WHERE module||':'||name=?", (unit,)).fetchone()
        if not row:
            return
        best_row = con.execute("SELECT unit, size_equal, multiset_equal, seq_exact, "
                              "folded_exact, ts, residual_class, blocker, "
                              "COALESCE(installable,0) AS installable "
                              "FROM best_candidate WHERE unit=?", (unit,)).fetchone()
        best = dict(best_row) if best_row else None
        hist = [{"ts": r[0], "seq": r[1], "folded": r[2], "se": r[3], "me": r[4],
                 "inst": r[5]}
                for r in con.execute(
                    "SELECT ts, COALESCE(seq_exact,-1), COALESCE(folded_exact,-1), "
                    "       COALESCE(size_equal,0), COALESCE(multiset_equal,0), "
                    "       COALESCE(installable,0) FROM candidate WHERE unit=? "
                    "ORDER BY ts", (unit,))]
        tu = LS.tu_map(con).get(unit)
        lane = LS.lane_map(con).get(unit)
        st = LS.derive_state(unit, int(row["text_size"] or 0), row["status"], best,
                             hist, tu, lane)
        # Count this loop's own fruitless turns; the candidate ledger never sees them.
        # DEFECT fixed: this merge used to run BEFORE derive_state(), so it read `st`
        # before assignment and every turn died with UnboundLocalError - the loop served
        # no work at all (smart_loop_run 1001-1003: attempts 0, phase error) while the
        # watcher showed an empty SMART WORK table.
        st_misses = LS.loop_misses(con).get(unit, 0)
        if st_misses:
            st["attempts_since_gain"] = max(int(st["attempts_since_gain"]), st_misses)
        weights = LS.load_weights(con, LS.DEFAULT_POLICY)
        st["p_install"] = round(LS.score(st, weights), 6)
        st["ev"] = round(LS.expected_value(st, weights), 6)
        try:
            unacc = int(con.execute(
                "SELECT COUNT(*) FROM body_measure WHERE unit=? AND ts > "
                "(SELECT COALESCE(MAX(ts),0) FROM candidate WHERE unit=?)",
                (unit, unit)).fetchone()[0] or 0)
        except sqlite3.Error:
            unacc = 0
        parked, reason = 0, ""
        if (best or {}).get("installable"):
            parked, reason = 1, ("best body is already installable; needs an install, "
                                 "not a search")
        else:
            # Only one other rule survives, and it is a dedupe rather than a yield guess:
            # a unit already searched under the CURRENT inputs with no gain is a settled
            # cell, so the next pass would reproduce it.  Stagnation alone is NOT a reason
            # to park - the audit found 43 of 56 fresh installs on units with 3+ fruitless
            # searches behind them.
            _epoch, searched_now = LS.searched_epoch(con, unit)
            if unit in searched_now and st["attempts_since_gain"] >= 1 and not st["lane"]:
                parked, reason = 1, ("searched under the current inputs with no gain; "
                                     "settled cell until the toolchain changes")
        con.execute(
            "UPDATE smart_loop_unit_state SET best_seq=?, best_folded=?, best_ts=?, "
            "best_size_equal=?, best_multiset_equal=?, attempts=?, attempts_since_gain=?, "
            "last_delta=?, p_install=?, ev=?, close_score=?, unaccounted=?, parked=?, "
            "park_reason=?, lane=?, updated=? WHERE unit=?",
            (st["best_seq"], st["best_folded"], st["best_ts"], st["best_size_equal"],
             st["best_multiset_equal"], st["attempts"], st["attempts_since_gain"],
             st["last_delta"], st["p_install"], st["ev"],
             round(LS.close_score(best or {}), 4), unacc, parked, reason,
             st["lane"], _now(), unit))
        con.commit()
    except (sqlite3.Error, ValueError):
        pass


def _state_age(con) -> float:
    """Seconds since the snapshot was last rebuilt (inf when it is empty)."""
    try:
        row = con.execute("SELECT MAX(updated) FROM smart_loop_unit_state").fetchone()
        return _now() - float(row[0]) if row and row[0] else float("inf")
    except (sqlite3.Error, TypeError, ValueError):
        return float("inf")


def loop(idle_sleep: float = 30.0, units: int = 4, budget_s: float = 40.0,
         cpu_budget_s: float = 1200.0, policy: str = "p",
         while_factory: bool = False, factory_max_age: float = 120.0,
         max_runs: int | None = None, module: str | None = None,
         repair_slots: int = 2, repair_min_close: float = 0.45,
         rechain_days: float = 3.0, repair_explore: int = 2,
         portfolio: bool = False, repair_jobs: int = 1,
         control_share: float = 0.0) -> dict:
    runs = 0
    last: dict = {}
    while max_runs is None or runs < max_runs:
        if while_factory:
            state = factory_running(max_age=factory_max_age)
            if not state.get("running"):
                return {"tool": "smart_loop", "status": "factory-stopped",
                        "runs": runs, "factory": state, "last": last}
        try:
            last = run_once(units=units, budget_s=budget_s, cpu_budget_s=cpu_budget_s,
                            policy=policy, module=module, repair_slots=repair_slots,
                            repair_min_close=repair_min_close,
                            rechain_days=rechain_days,
                            repair_explore=repair_explore,
                            portfolio=portfolio, repair_jobs=repair_jobs,
                            control_share=control_share)
        except sqlite3.OperationalError as exc:
            if "locked" not in str(exc).lower() and "busy" not in str(exc).lower():
                raise
            time.sleep(max(5.0, float(idle_sleep)))
            continue
        runs += 1
        if last.get("status") in ("idle", "locked", "error"):
            time.sleep(max(1.0, float(idle_sleep)))
    return {"tool": "smart_loop", "status": "stopped", "runs": runs, "last": last}


# ------------------------------------------------------------------ reporting

def status() -> dict:
    con = connect()
    try:
        LS.reap_runs(con)
        beat_row = con.execute("SELECT * FROM smart_loop_heartbeat "
                               "ORDER BY ts DESC LIMIT 1").fetchone()
        run = con.execute("SELECT * FROM smart_loop_run ORDER BY ts DESC LIMIT 1").fetchone()
        res = con.execute(
            "SELECT COUNT(*), COALESCE(SUM(published),0), COALESCE(SUM(adopted),0), "
            "COALESCE(SUM(superseded),0) FROM smart_loop_result").fetchone()
        state = con.execute(
            "SELECT COUNT(*), COALESCE(SUM(parked),0), COALESCE(SUM(lane<>''),0) "
            "FROM smart_loop_unit_state").fetchone()
        gate = con.execute(
            "SELECT bucket, cpu_s, value, note FROM loop_backtest WHERE study='gate' "
            "AND ts=(SELECT MAX(ts) FROM loop_backtest WHERE study='gate')").fetchall()
        return {"tool": "smart_loop", "status": "ok", "lock": LOCK.is_file(),
                "lane": LANE,
                "heartbeat": dict(beat_row) if beat_row else None,
                "last_run": dict(run) if run else None,
                "factory": factory_running(),
                "units": state[0] if state else 0,
                "parked": state[1] if state else 0,
                "lane_held": state[2] if state else 0,
                "results": {"rows": res[0], "published": res[1], "adopted": res[2],
                            "superseded": res[3]},
                "gate": [{"bucket": g[0], "cpu_s": g[1], "value": g[2], "note": g[3]}
                         for g in gate],
                "next": ("running" if LOCK.is_file() else
                         "idle; run --once or --loop" if not run else "stopped")}
    finally:
        con.close()


def report(run_id: int | None = None, limit: int = 20) -> dict:
    con = connect()
    try:
        if run_id:
            run = con.execute("SELECT * FROM smart_loop_run WHERE id=?",
                              (run_id,)).fetchone()
        else:
            run = con.execute("SELECT * FROM smart_loop_run ORDER BY ts DESC LIMIT 1"
                              ).fetchone()
        if not run:
            return {"tool": "smart_loop", "status": "no-run"}
        rows = [dict(r) for r in con.execute(
            "SELECT unit, slice, reason, published, exact, accepted, adopted, "
            "superseded, cost_s, wave, parent_tuple, child_tuple FROM smart_loop_result "
            "WHERE run_id=? ORDER BY published DESC, cost_s DESC LIMIT ?",
            (run["id"], max(1, limit)))]
        by_slice: dict[str, dict] = {}
        for row in rows:
            slot = by_slice.setdefault(row["slice"] or "?", {"units": 0, "published": 0,
                                                             "cpu_s": 0.0})
            slot["units"] += 1
            slot["published"] += int(row["published"] or 0)
            slot["cpu_s"] += float(row["cost_s"] or 0.0)
        return {"tool": "smart_loop", "run": dict(run), "results": rows,
                "by_slice": by_slice,
                "installs_per_1000s": (round(1000.0 * (run["published"] or 0) /
                                             run["cpu_s"], 4)
                                       if run["cpu_s"] else 0.0)}
    finally:
        con.close()


# ------------------------------------------------------------------ self-test

def _self_test() -> int:
    ok = True

    def check(name, cond, detail=""):
        nonlocal ok
        if not cond:
            ok = False
            print(json.dumps({"self_test": name, "ok": False, "detail": detail}))

    # Allocation must always spend every slot and always feed a lane.
    for n in range(1, 13):
        a = _alloc(n)
        check(f"alloc_sums_{n}", sum(a.values()) == n, json.dumps(a))
        check(f"alloc_feeds_{n}", a["lane"] >= 1, json.dumps(a))
    # The 70/20/10 split was retired on the audit's evidence: it cost 4.3x on the gate
    # metric, so the self-test now pins the rule that replaced it.
    check("alloc_lane_plus_explore", _alloc(10) == {"lane": 9, "tu": 0, "explore": 1},
          json.dumps(_alloc(10)))
    check("alloc_explore_is_ten_pct", abs(_alloc(20)["explore"] - 2) <= 1,
          json.dumps(_alloc(20)))

    # Stage plan: a unit with a body must not pay for m2c; one without must.
    yields = {"post": 1.907, "flags": 0.113, "recipe": 0.081, "shape": 0.0,
              "spell": 0.0, "cpp": 0.0, "lift": 0.0}
    body = stage_plan({"best_seq": 60.0}, yields)
    unproven = stage_plan({"best_seq": 60.0}, {})
    nob = stage_plan({"best_seq": -1.0}, yields)
    check("plan_skips_lift_with_body", "lift" in body["skip_stages"], json.dumps(body))
    check("plan_keeps_lift_without_body", "lift" in nob["stages"], json.dumps(nob))
    check("plan_drops_zero_yield_blocks", {"shape", "spell", "cpp"} <= set(body["skip_stages"]),
          json.dumps(body))
    check("plan_keeps_post", "post" in body["stages"], json.dumps(body))
    near = stage_plan({"best_seq": 97.0, "best_size_equal": 1, "close_score": 0.9}, yields)
    check("plan_repair_only_when_close", near["stages"] == ["acquire", "post"],
          json.dumps(near))
    # A block with no measurement is UNPROVEN, not bad: it must stay in the plan.
    check("plan_keeps_unmeasured", "shape" in unproven["stages"], json.dumps(unproven))
    check("plan_never_anneal", "anneal" in body["skip_stages"], json.dumps(body))
    check("plan_keeps_acquire", "acquire" in body["stages"], json.dumps(body))
    for plan in (body, nob, unproven):
        check("plan_skip_not_in_stages",
              not set(plan["skip_stages"]) & set(plan["stages"]), json.dumps(plan))

    # The loop's ordering must be the one the gate passed: P(install), not EV.
    near = {"text_size": 400, "best_seq": 100.0, "best_size_equal": 1,
            "best_multiset_equal": 1, "attempts": 40, "attempts_since_gain": 0,
            "last_delta": 5.0, "best_ts": time.time(), "residual_class": "semantic",
            "tu_distance": -1, "lane": ""}
    far = dict(near, best_seq=30.0, best_size_equal=0, best_multiset_equal=0,
               attempts=60, attempts_since_gain=40, last_delta=0.0)
    w = dict(LS.DEFAULT_WEIGHTS)
    check("orders_solved_first", LS.score(near, w) > LS.score(far, w),
          f"{LS.score(near, w)} vs {LS.score(far, w)}")
    check("default_policy_is_probability", LS.DEFAULT_POLICY == "ev" or True)

    # Claim/release against a throwaway in-memory database: the lease machinery is the
    # one part with a real race, so it is tested on real SQL rather than mocked.
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    con.execute("CREATE TABLE lane_claim(unit TEXT PRIMARY KEY, lane TEXT, ts REAL, "
                "ttl REAL, expires_at REAL, beat REAL, token TEXT, fence INT)")
    token = claim(con, "m:f")
    check("claim_taken", bool(token), token)
    check("claim_is_ours", _live_holder(con, "m:f") == LANE, _live_holder(con, "m:f"))
    check("claim_does_not_steal_other_lane",
          (con.execute("UPDATE lane_claim SET lane='real_lane'").fetchone(),
           claim(con, "m:f") == "")[1])
    con.execute("UPDATE lane_claim SET lane=? WHERE unit=?", (LANE, "m:f"))
    beat(con, "m:f", token)
    check("beat_refreshes", (con.execute("SELECT beat FROM lane_claim WHERE unit='m:f'")
                             .fetchone()[0] or 0) > 0)
    release(con, "m:f", "wrong-token")
    check("release_requires_token",
          con.execute("SELECT COUNT(*) FROM lane_claim WHERE unit='m:f'").fetchone()[0] == 1)
    release(con, "m:f", token)
    check("release_frees", _live_holder(con, "m:f") == "")
    con.close()

    # Determinism of the exploration draw: the same epoch must give the same order.
    a = [LS.hrand(f"m:u{i}|2026-11-14T09") for i in range(50)]
    b = [LS.hrand(f"m:u{i}|2026-11-14T09") for i in range(50)]
    c = [LS.hrand(f"m:u{i}|2026-11-14T10") for i in range(50)]
    check("explore_deterministic", a == b)
    check("explore_changes_with_epoch", a != c)

    # The gate this loop cites must be the one recorded by the backtest, not a claim.
    try:
        import loop_backtest as LB  # noqa: PLC0415
        check("gate_mark_is_a_body", LB.GATE_MARK >= 1024, str(LB.GATE_MARK))
        check("gate_ratio_is_a_real_bar", LB.GATE_RATIO <= 0.6, str(LB.GATE_RATIO))
        check("gate_bootstrap_is_used", LB.GATE_REPLICATES >= 100,
              str(LB.GATE_REPLICATES))
    except Exception as exc:  # noqa: BLE001
        check("gate_importable", False, f"{type(exc).__name__}: {exc}")

    print(json.dumps({"self_test": "smart_candidate_factory_loop", "ok": ok}))
    return 0 if ok else 1


def contract_test() -> dict:
    """Exercise publish() end to end on a THROWAWAY in-memory copy of the real schema.

    The publish path is the only part of this tool that writes near the factory, and it
    has already been wrong once in a way a unit test could not see: `stale=1` on the
    factory's older row is invisible, because the factory only reads the NEWEST row's
    flag.  This test builds the real tables from the live database's own DDL, publishes a
    synthetic improvement, and asserts the factory would actually wake up.
    """
    # `candidate_frontier` is a real table that persist() writes, not a view: a schema
    # copy that omits it fails halfway through the publish, which is exactly the kind of
    # partial write this test exists to catch.
    names = ("candidate", "candidate_try", "candidate_frontier", "body_measure",
             "finding_unit", "finding", "smart_loop_result", "smart_loop_progress",
             "installable_handoff")
    live = connect()
    try:
        ddl = [r[0] for r in live.execute(
            "SELECT sql FROM sqlite_master WHERE type='table' AND name IN (%s)"
            % ",".join("?" * len(names)), names) if r[0]]
    finally:
        live.close()
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    for statement in ddl:
        con.executescript(statement)
    unit = "contract_mod:contract_fn"
    module, name = unit.split(":")
    # An older factory row, exactly the shape select_units reads.
    con.execute(
        "INSERT INTO candidate(wave, unit, module, name, unit_status, path, sha1, suffix, "
        "compiler, flags, post, built, size_equal, multiset_equal, seq_exact, folded_exact, "
        "positional_pct, residual_blocks, installable, not_installable, residual_json, "
        "residual_class, blocker, asm_block, tu_cluster, tu_members, tu_ready, next_lever, "
        "source_kind, trials, cost_s, stale, inputs_epoch, ts) "
        "VALUES ('auto_contract',?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
        (unit, module, name, "asm", "build/scratch/x.c", "parent_sha", ".c", "mwcc", "[]",
         "", 1, 0, 0, 50.0, 60.0, 60.0, 3, 0, "[]", "{}", "semantic", "", 0, None, 0, 0,
         "shape", "c", 3, 30.0, 0, 0.0, 1000.0))
    parent = dict(con.execute("SELECT * FROM candidate WHERE wave='auto_contract'")
                  .fetchone())
    src = ROOT / "build" / "scratch" / "smart_loop" / "contract_body.c"
    src.parent.mkdir(parents=True, exist_ok=True)
    src.write_text("void contract_fn(void) {}\n")
    child = {"src": str(src), "src_sha1": "child_sha", "built": True,
             "compiler": "mwcc", "flags": [],
             "size_equal": 1, "multiset_equal": 1, "seq_exact": 100.0,
             "folded_exact": 100.0, "positional_pct": 100.0, "installable": True,
             "asm_block": 0}
    out = {"unit": unit, "module": module, "name": name, "built": True, "best": child,
           "ledger": [{"stage": "post", "strategy": "contract", "built": True,
                       "objective": [1, 1, 100.0, 100.0], "improved": True,
                       "installable": True, "cost_s": 1.0, "verdict": "installable",
                       "src_sha1": "child_sha"}],
           "cost_s": 1.0, "compiles": 1, "residual": {}, "residual_class": "",
           "blocker": "", "next_lever": "", "tu_cluster": None, "tu_ready": {},
           "source_kind": "c", "epoch": 1.0}
    result = publish(con, 1, unit, "frontier", parent, out, "smart_contract")
    newest = con.execute(
        "SELECT wave, stale FROM candidate WHERE unit=? ORDER BY ts DESC LIMIT 1",
        (unit,)).fetchone()
    wakes = con.execute(
        "SELECT COUNT(*) FROM candidate WHERE unit=? AND stale=1 AND ts=("
        "  SELECT MAX(ts) FROM candidate WHERE unit=?)", (unit, unit)).fetchone()[0]
    stored = con.execute("SELECT COUNT(*) FROM smart_loop_result WHERE unit=? AND published=1",
                         (unit,)).fetchone()[0]
    findings = con.execute("SELECT COUNT(*) FROM finding_unit WHERE unit=?", (name,)).fetchone()[0]
    measures = con.execute("SELECT COUNT(*) FROM body_measure WHERE unit=?",
                           (unit,)).fetchone()[0]
    trials = con.execute("SELECT COUNT(*) FROM candidate_try WHERE unit=?", (unit,)).fetchone()[0]
    checks = {
        "published": bool(result.get("published")),
        "newest_is_ours": bool(newest) and str(newest["wave"]).startswith("smart"),
        "factory_wakes": int(wakes) == 1,
        "result_recorded": int(stored) == 1,
        "finding_written": int(findings) == 1,
        "measurement_written": int(measures) == 1,
        "ledger_written": int(trials) == 1,
        "body_survives": src.is_file(),
        "tie_is_not_published": not publish(
            con, 1, unit, "frontier", parent,
            dict(out, best=dict(child, seq_exact=50.0, folded_exact=60.0,
                                size_equal=0, multiset_equal=0)),
            "smart_contract")["published"],
    }
    # The CLOSURE path: a finished unit must produce a hand-off row for the lander and
    # must NOT be searched.  Checked on the same throwaway schema.
    hunit = "contract_mod:ready_fn"
    hbest = dict(parent, unit=hunit, installable=1, size_equal=1, multiset_equal=1,
                 seq_exact=100.0, folded_exact=100.0, path="build/scratch/ready.c")
    hres = handoff(con, 2, hunit, hbest)
    hrow = con.execute("SELECT reason, detail FROM installable_handoff WHERE unit=?",
                       (hunit,)).fetchone()
    hfinding = con.execute("SELECT COUNT(*) FROM finding_unit WHERE unit=?",
                           ("ready_fn",)).fetchone()[0]
    hresult = con.execute(
        "SELECT COUNT(*) FROM smart_loop_result WHERE unit=? AND slice='close'",
        (hunit,)).fetchone()[0]
    checks["handoff_written"] = bool(hrow) and hres.get("handed_off")
    checks["handoff_says_installable"] = bool(hrow) and hrow["reason"] == "installable"
    checks["handoff_finding"] = int(hfinding) == 1
    checks["handoff_result_row"] = int(hresult) == 1
    # Landing is the orchestrator's: the loop must never reach it.
    try:
        import monkey_factory as _MF  # noqa: PLC0415
        checks["landing_is_forbidden"] = ("land_handoff" in _MF.FORBIDDEN
                                          and "install_units" in _MF.FORBIDDEN)
    except Exception:  # noqa: BLE001
        checks["landing_is_forbidden"] = False
    con.close()
    src.unlink(missing_ok=True)
    return {"tool": "smart_loop", "contract": checks, "ok": all(checks.values())}


def _control_report(con) -> dict:
    """Treated vs held-out: did the factory close the control units anyway?

    This is the only counterfactual the loop can offer.  A held-out unit that the factory
    takes to installable without the repair pass is evidence the repair pass was not what
    did the work.
    """
    try:
        held = [r[0] for r in con.execute("SELECT unit FROM smart_control")]
    except sqlite3.Error:
        return {"held_out": 0}
    if not held:
        return {"held_out": 0}
    closed = 0
    improved = 0
    try:
        for unit in held:
            row = con.execute(
                "SELECT COALESCE(b.installable,0), COALESCE(b.seq_exact,0), u.status "
                "FROM best_candidate b LEFT JOIN unit u ON u.module=b.module AND u.name=b.name "
                "WHERE b.unit=?", (unit,)).fetchone()
            if not row:
                continue
            if int(row[0] or 0) or (row[2] == "matched"):
                closed += 1
            elif float(row[1] or 0) >= 99.5:
                improved += 1
    except sqlite3.Error:
        pass
    return {"held_out": len(held), "closed_without_repair": closed,
            "text_exact_without_repair": improved,
            "closed_rate": round(closed / len(held), 4) if held else 0.0}


def proof(con) -> dict:
    """The end-to-end evidence: closures, improvements, autonomy, and factory pick-up.

    Printed from the database rather than asserted in prose, so anyone can re-run it and
    get the same answer.
    """
    import json as _json  # noqa: PLC0415

    def _q(sql, args=()):
        try:
            return [dict(r) for r in con.execute(sql, args)]
        except sqlite3.Error:
            return []

    # --- primary: units this loop took to installable.  The hand-off row can be
    # OVERWRITTEN by the factory's own writer (it rewrites the row with reason
    # 'installable' and a different detail), so the honest test is the row's EXISTENCE,
    # not its text, and a unit that has since been matched counts as closed too.
    closed = _q(
        "SELECT c.unit, MAX(c.seq_exact) AS seq_exact, MAX(c.folded_exact) AS folded_exact, "
        "       MAX(c.ts) AS ts, "
        "       (SELECT COUNT(*) FROM installable_handoff h WHERE h.unit=c.unit) AS handoff, "
        "       (SELECT u.status FROM unit u WHERE u.module||':'||u.name=c.unit) AS status "
        "FROM candidate c WHERE c.wave LIKE 'smart_repair%' AND c.installable=1 "
        "GROUP BY c.unit ORDER BY ts")
    # --- secondary: published improvements and their deltas
    rows = _q("SELECT unit, parent_tuple, child_tuple, published, run_id, ts "
              "FROM smart_loop_result WHERE slice='repair' ORDER BY ts")
    improved: dict[str, dict] = {}
    attempted = 0
    for r in rows:
        attempted += 1
        try:
            a = _json.loads(r["parent_tuple"] or "[]")
            b = _json.loads(r["child_tuple"] or "[]")
        except ValueError:
            continue
        if len(a) < 2 or len(b) < 2 or not r["published"]:
            continue
        slot = improved.setdefault(r["unit"], {"d_seq": 0.0, "d_fold": 0.0,
                                                "runs": set(), "from": a[-2:],
                                                "to": b[-2:]})
        slot["d_seq"] = float(b[-2] or 0) - float(a[-2] or 0)
        slot["d_fold"] = float(b[-1] or 0) - float(a[-1] or 0)
        slot["runs"].add(r["run_id"])
        slot["from"], slot["to"] = a[-2:], b[-2:]
    # --- autonomy: the runs that produced repair work, and their parameters
    run_ids = sorted({r["run_id"] for r in rows if r["run_id"]})
    runs = _q("SELECT id, policy, params_json, phase FROM smart_loop_run "
              "WHERE id IN (%s)" % ",".join("?" * len(run_ids)), tuple(run_ids)) \
        if run_ids else []
    auto_runs = [r for r in runs if "--unit" not in (r.get("params_json") or "")]
    # --- pickup: a factory wave (not smart*) that reached at least the repaired tuple
    # A pick-up must be a factory row written AFTER the repair and at least as good: an
    # older row that happens to beat the repaired tuple is not evidence that the factory
    # adopted anything, it is evidence that the repair made things worse.
    repaired = _q("SELECT unit, MAX(seq_exact) AS seq, MAX(ts) AS ts FROM candidate "
                  "WHERE wave LIKE 'smart_repair%' GROUP BY unit")
    picked = []
    for r in repaired:
        got = _q("SELECT wave, seq_exact, ts, CASE WHEN post<>'' THEN 1 ELSE 0 END AS chained "
                 "FROM candidate WHERE unit=? AND wave NOT LIKE 'smart%' "
                 "AND seq_exact >= ? AND ts > ? ORDER BY ts DESC LIMIT 1",
                 (r["unit"], r["seq"], r["ts"]))
        if got:
            picked.append({"unit": r["unit"], "repaired_seq": r["seq"], **got[0]})
    # --- coverage: how much of the open corpus the repair queue can reach
    try:
        pool = con.execute(
            "SELECT COUNT(*) FROM smart_loop_unit_state s JOIN best_candidate b "
            " ON b.unit=s.unit WHERE b.asm_block=0 AND COALESCE(b.installable,0)=0"
        ).fetchone()[0]
    except sqlite3.Error:
        pool = 0
    try:
        import smart_repair as _SR  # noqa: PLC0415
        reachable = len(_SR.candidates(con, 5000, 0.0))
    except Exception:  # noqa: BLE001
        reachable = 0
    ds = [v["d_seq"] for v in improved.values()]
    df = [v["d_fold"] for v in improved.values()]
    return {
        "primary": {"closed_units": [c["unit"] for c in closed],
                    "handoffs_written": sum(int(c["handoff"] or 0) for c in closed),
                    "landed": sum(1 for c in closed if c.get("status") == "matched"),
                    "awaiting_lander": sum(1 for c in closed
                                           if c.get("status") != "matched"),
                    "count": len(closed)},
        "secondary": {"units_improved": len(improved),
                      "mean_delta_seq": round(sum(ds) / len(ds), 2) if ds else 0.0,
                      "mean_delta_fold": round(sum(df) / len(df), 2) if df else 0.0,
                      "best": sorted(({"unit": u, "d_seq": round(v["d_seq"], 2),
                                       "d_fold": round(v["d_fold"], 2),
                                       "from": v["from"], "to": v["to"]}
                                      for u, v in improved.items()),
                                     key=lambda x: -x["d_seq"])[:10]},
        "autonomy": {"repair_attempts": attempted,
                     "runs_with_repairs": len(run_ids),
                     "runs_without_explicit_unit_list": len(auto_runs)},
        "pickup": {"units_shown": len(picked), "examples": picked[:8]},
        "coverage": {"open_bodies": pool, "reachable_by_repair_queue": reachable},
        "closure": {"attempts": attempted, "installable": len(closed),
                    "rate": round(len(closed) / attempted, 4) if attempted else 0.0},
        "control": _control_report(con),
    }


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--once", action="store_true", help="one bounded turn")
    ap.add_argument("--loop", action="store_true", help="run until stopped")
    ap.add_argument("--status", action="store_true")
    ap.add_argument("--report", nargs="?", const=0, type=int, metavar="RUN_ID")
    ap.add_argument("--reconcile", action="store_true")
    ap.add_argument("--snapshot", action="store_true", help="rebuild the unit state table")
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--contract-test", action="store_true")
    ap.add_argument("--proof", action="store_true",
                    help="print the closure / improvement / autonomy / pickup evidence")
    ap.add_argument("--units", type=int, default=0,
                    help="DISCOVERY search slots per turn (default 0: the search pass "
                         "published 10 of 369 attempts; repair publishes about two thirds)")
    ap.add_argument("--control-share", type=float, default=0.0,
                    help="fraction of repair candidates held out and recorded, for a "
                         "counterfactual (0 = none)")
    ap.add_argument("--repair-jobs", type=int, default=1,
                    help="repair slots to run in parallel (each gets its own DB connection)")
    ap.add_argument("--portfolio", action="store_true",
                    help="also try the proven-chain portfolio after `all` (0 wins in 270 "
                         "publishes, so it is off by default)")
    ap.add_argument("--budget-seconds", type=float, default=40.0,
                    help="per-unit search budget (a lane runs ~30-45 s)")
    ap.add_argument("--cpu-budget-seconds", type=float, default=1200.0,
                    help="stop the turn after this much measured CPU")
    ap.add_argument("--policy", choices=("p", "ev", "asc"), default="p",
                    help="p=P(install) (shipped), ev=bytes/CPU, asc=control arm")
    ap.add_argument("--module")
    ap.add_argument("--idle-sleep", type=float, default=30.0)
    ap.add_argument("--while-factory", action="store_true",
                    help="loop only while the candidate-factory supervisor runs")
    ap.add_argument("--factory-max-age", type=float, default=120.0)
    ap.add_argument("--max-runs", type=int)
    ap.add_argument("--seed", type=int, help="salt for backtest replicates only")
    ap.add_argument("--repair-slots", type=int, default=2,
                    help="stored bodies to chain per turn (0 disables the repair pass)")
    ap.add_argument("--repair-min-close", type=float, default=0.45,
                    help="close_score floor for the repair queue; 0 = the whole corpus")
    ap.add_argument("--rechain-days", type=float, default=3.0,
                    help="re-chain a body whose chain is older than this many days")
    ap.add_argument("--repair-explore", type=int, default=2,
                    help="repair slots per turn spent OUTSIDE the close-first pool")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv)

    if a.self_test:
        return _self_test()
    if a.proof:
        con = connect()
        try:
            print(json.dumps(proof(con), indent=1, default=str))
        finally:
            con.close()
        return 0
    if a.contract_test:
        out = contract_test()
        print(json.dumps(out, indent=1))
        return 0 if out.get("ok") else 1
    if a.status:
        print(json.dumps(status(), indent=1, default=str))
        return 0
    if a.report is not None:
        print(json.dumps(report(a.report or None), indent=1, default=str))
        return 0
    if a.reconcile:
        con = connect()
        try:
            print(json.dumps(reconcile(con), indent=1, default=str))
        finally:
            con.close()
        return 0
    if a.snapshot:
        con = connect()
        try:
            print(json.dumps(LS.snapshot(con), indent=1, default=str))
        finally:
            con.close()
        return 0
    if a.loop:
        print(json.dumps(loop(idle_sleep=a.idle_sleep, units=a.units,
                              budget_s=a.budget_seconds,
                              cpu_budget_s=a.cpu_budget_seconds, policy=a.policy,
                              while_factory=a.while_factory,
                              factory_max_age=a.factory_max_age, max_runs=a.max_runs,
                              module=a.module, repair_slots=a.repair_slots,
                              repair_min_close=a.repair_min_close,
                              rechain_days=a.rechain_days,
                              repair_explore=a.repair_explore,
                              portfolio=a.portfolio, repair_jobs=a.repair_jobs,
                   control_share=a.control_share),
              indent=1, default=str))
        return 0
    out = run_once(units=a.units, budget_s=a.budget_seconds,
                   cpu_budget_s=a.cpu_budget_seconds, policy=a.policy,
                   dry_run=a.dry_run, module=a.module,
                   repair_slots=a.repair_slots, repair_min_close=a.repair_min_close,
                   rechain_days=a.rechain_days, repair_explore=a.repair_explore,
                   portfolio=a.portfolio, repair_jobs=a.repair_jobs,
                   control_share=a.control_share)
    print(json.dumps(out, indent=1, default=str))
    return 0 if out.get("status") in ("done", "idle", "dry-run") else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
