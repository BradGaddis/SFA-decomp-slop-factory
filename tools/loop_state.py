#!/usr/bin/env python3
"""Shared state, features and score for the smart candidate-factory loop and its backtest.

WHY THIS FILE EXISTS
--------------------
`smart_candidate_factory_loop.py` decides *which unit, with how much budget, in what
order*, and `loop_backtest.py` claims the policy is better than the factory's ascending
sweep.  If the two built their features independently the backtest would be proving
something about code that never runs.  One feature builder, one cost model, one score.

MEASURED BASIS (2026-11-14, scratch/data/project.db)
----------------------------------------------------
  * 1,309 open code units; every one has been searched at least once, and 1,287 have
    been searched 13+ times.
  * a 12-hour global pass (auto_212659) searched 521 units for 16,063 CPU-s and produced
    ONE installable; those 521 units already carried 20,304 prior candidate rows.
  * lane-scoped passes the same day produced 3 installs from ~300 CPU-s: the yield per
    CPU-second differs by two orders of magnitude, and the difference is which units are
    chosen, not the budget.
  * 113,792 recorded improvements were followed by an installable row only 7.0% of the
    time, so "improved" is not the objective; P(install) is.

The score is deliberately a plain logistic model with stored weights: the backtest can
write `smart_loop_policy`, the loop reads it, and every decision is attributable to a
`policy_version` hash over the feature list and weights.
"""
from __future__ import annotations

import hashlib
import json
import math
import sqlite3
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"

# Feature order is PART OF THE CONTRACT: `score()` and the backtest both index by name, and
# `policy_version` hashes this list, so re-ordering it invalidates stored weights on purpose.
FEATURES = (
    "bias",
    "log_text_size",
    "best_seq",
    "best_size_equal",
    "best_multiset_equal",
    "log_attempts",
    "stagnation",
    "last_delta",
    "log_days",
    "n_classes",
    "tu_near",
    "lane_demand",
    # The install outcome is a three-state structure, not an additive effect.  Measured
    # P(install) on 30 days of candidate rows (2026-11-14):
    #     se=1 me=1  ->  19.5%   (343 rows, 67 installs)   "solved, waiting to install"
    #     se=1 me=0  ->   0.43%  (8,842 rows, 38 installs) "one edit from exact"
    #     se=0 me=0  ->   0.20%  (30,967 rows, 62 installs) the long tail
    # An additive model cannot express `size_equal` mattering ONLY when multiset is not
    # equal: it gave best_size_equal a weight of 0.06 and buried the whole 0.43% class.
    # These four interactions are what let it separate them (holdout AUC 0.9027 -> 0.9095).
    "solved",
    "near",
    "near_hi",
    "seq_mult_me",
    # Installs are concentrated by size: 132 of 147 holdout installs are 256-1024 byte
    # units and there is not ONE install above 2,048 bytes in 2,692 rows.  Size is not a
    # value signal here, it is a *hazard* signal, and it belongs in the probability.
    "mid_size",
)

DEFAULT_POLICY = "p"   # p=P(install); "ev" is the bytes-per-CPU variant
DEFAULT_WEIGHTS = {
    # Prior, not a fit: rounded from the 2-day time-split holdout fit of 2026-11-14
    # (AUC 0.9095, Brier 0.00705, 18,436 rows / 147 installs).  The live loop reads
    # whatever `loop_backtest --apply` stored; this is the fallback and the backtest's
    # baseline.  Intercept is deliberately NOT the fitted one: it is recalibrated to the
    # live base rate each time the snapshot is built (see `snapshot`).
    "bias": -5.45,
    "log_text_size": -0.01,
    "best_seq": 0.31,
    "best_size_equal": 0.02,
    "best_multiset_equal": 0.38,
    "log_attempts": 0.16,
    "stagnation": -0.04,
    "last_delta": 0.46,
    "log_days": -0.48,
    "n_classes": -0.24,
    "tu_near": 0.02,
    "lane_demand": 0.0,
    "solved": 0.38,
    "near": 0.0,
    "near_hi": 0.38,
    "seq_mult_me": 2.07,
    "mid_size": 0.08,
}

SCHEMA = """
CREATE TABLE IF NOT EXISTS smart_loop_run (
    id        INTEGER PRIMARY KEY AUTOINCREMENT,
    ts        REAL NOT NULL,
    finished  REAL,
    policy    TEXT NOT NULL DEFAULT 'ev',
    policy_version TEXT NOT NULL DEFAULT '',
    params_json TEXT NOT NULL DEFAULT '{}',
    seed      INTEGER,
    phase     TEXT NOT NULL DEFAULT 'running',
    tasks     INTEGER NOT NULL DEFAULT 0,
    attempts  INTEGER NOT NULL DEFAULT 0,
    built     INTEGER NOT NULL DEFAULT 0,
    published INTEGER NOT NULL DEFAULT 0,
    exact     INTEGER NOT NULL DEFAULT 0,
    compiles  INTEGER NOT NULL DEFAULT 0,
    cpu_s     REAL NOT NULL DEFAULT 0,
    note      TEXT
);

CREATE TABLE IF NOT EXISTS smart_loop_unit_state (
    unit             TEXT PRIMARY KEY,
    module           TEXT NOT NULL DEFAULT '',
    name             TEXT NOT NULL DEFAULT '',
    status           TEXT NOT NULL DEFAULT '',
    text_size        INTEGER NOT NULL DEFAULT 0,
    best_size_equal  INTEGER NOT NULL DEFAULT 0,
    best_multiset_equal INTEGER NOT NULL DEFAULT 0,
    best_seq         REAL NOT NULL DEFAULT -1,
    best_folded      REAL NOT NULL DEFAULT -1,
    best_ts          REAL NOT NULL DEFAULT 0,
    attempts         INTEGER NOT NULL DEFAULT 0,
    attempts_since_gain INTEGER NOT NULL DEFAULT 0,
    last_delta       REAL NOT NULL DEFAULT 0,
    prior_best_seq   REAL NOT NULL DEFAULT -1,
    residual_class   TEXT NOT NULL DEFAULT '',
    blocker          TEXT NOT NULL DEFAULT '',
    tu_distance      INTEGER NOT NULL DEFAULT -1,
    tu_cluster       TEXT,
    lane             TEXT NOT NULL DEFAULT '',
    p_install        REAL NOT NULL DEFAULT 0,
    ev               REAL NOT NULL DEFAULT 0,
    parked           INTEGER NOT NULL DEFAULT 0,
    park_reason      TEXT NOT NULL DEFAULT '',
    updated          REAL NOT NULL DEFAULT 0
);
CREATE INDEX IF NOT EXISTS smart_loop_state_ev ON smart_loop_unit_state(parked, ev DESC);

-- Live instrumentation, written at stage boundaries and read by factory_watch.  A
-- companion loop that shows no work while it runs is indistinguishable from a stuck one.
-- Held-out units for the CONTROL ARM: a deterministic fraction of repair candidates is
-- skipped and recorded, so the loop's effect can be compared against units the factory
-- worked without it.  Without this there is no counterfactual, only a productivity claim.
CREATE TABLE IF NOT EXISTS smart_control (
    unit TEXT PRIMARY KEY,
    ts   REAL NOT NULL DEFAULT 0,
    note TEXT NOT NULL DEFAULT ''
);

CREATE TABLE IF NOT EXISTS smart_loop_progress (
    ts      REAL NOT NULL,
    run_id  INTEGER,
    pid     INTEGER,
    unit    TEXT NOT NULL,
    slice   TEXT NOT NULL DEFAULT '',
    stage   TEXT NOT NULL DEFAULT '',
    note    TEXT NOT NULL DEFAULT '',
    tuple   TEXT NOT NULL DEFAULT '[]',
    cost_s  REAL NOT NULL DEFAULT 0,
    PRIMARY KEY (run_id, unit, stage, ts)
);
CREATE INDEX IF NOT EXISTS smart_loop_progress_ts ON smart_loop_progress(ts DESC);

CREATE TABLE IF NOT EXISTS smart_loop_result (
    id           INTEGER PRIMARY KEY AUTOINCREMENT,
    run_id       INTEGER,
    ts           REAL NOT NULL,
    unit         TEXT NOT NULL,
    slice        TEXT NOT NULL DEFAULT '',
    reason       TEXT NOT NULL DEFAULT '',
    parent_sha   TEXT NOT NULL DEFAULT '',
    child_sha    TEXT NOT NULL DEFAULT '',
    parent_tuple TEXT NOT NULL DEFAULT '[]',
    child_tuple  TEXT NOT NULL DEFAULT '[]',
    published    INTEGER NOT NULL DEFAULT 0,
    exact        INTEGER NOT NULL DEFAULT 0,
    accepted     INTEGER NOT NULL DEFAULT 0,
    adopted      INTEGER NOT NULL DEFAULT 0,
    adopted_ts   REAL,
    superseded   INTEGER NOT NULL DEFAULT 0,
    rejected     INTEGER NOT NULL DEFAULT 0,
    consumed_by_lane INTEGER NOT NULL DEFAULT 0,
    decision     TEXT NOT NULL DEFAULT '{}',
    cost_s       REAL NOT NULL DEFAULT 0,
    compiles     INTEGER NOT NULL DEFAULT 0,
    wave         TEXT NOT NULL DEFAULT '',
    UNIQUE(unit, child_sha, wave)
);
CREATE INDEX IF NOT EXISTS smart_loop_result_unit ON smart_loop_result(unit, ts DESC);
CREATE INDEX IF NOT EXISTS smart_loop_result_pending
    ON smart_loop_result(accepted, adopted, superseded);

CREATE TABLE IF NOT EXISTS smart_loop_metric (
    ts          REAL NOT NULL,
    policy      TEXT NOT NULL DEFAULT '',
    day         TEXT NOT NULL DEFAULT '',
    scope       TEXT NOT NULL DEFAULT '',
    installs    INTEGER NOT NULL DEFAULT 0,
    units       INTEGER NOT NULL DEFAULT 0,
    compiles    INTEGER NOT NULL DEFAULT 0,
    cpu_s       REAL NOT NULL DEFAULT 0,
    published   INTEGER NOT NULL DEFAULT 0,
    adopted     INTEGER NOT NULL DEFAULT 0,
    installs_per_1000s REAL NOT NULL DEFAULT 0,
    redundant_trials INTEGER NOT NULL DEFAULT 0,
    note        TEXT NOT NULL DEFAULT ''
);

CREATE TABLE IF NOT EXISTS smart_loop_heartbeat (
    ts     REAL NOT NULL,
    phase  TEXT NOT NULL,
    run_id INTEGER,
    pid    INTEGER,
    note   TEXT
);
CREATE INDEX IF NOT EXISTS smart_loop_heartbeat_ts ON smart_loop_heartbeat(ts DESC);

CREATE TABLE IF NOT EXISTS smart_loop_policy (
    policy  TEXT NOT NULL,
    feature TEXT NOT NULL,
    weight  REAL NOT NULL,
    ts      REAL NOT NULL,
    PRIMARY KEY (policy, feature)
);

CREATE TABLE IF NOT EXISTS loop_backtest (
    ts         REAL NOT NULL,
    study      TEXT NOT NULL,
    scope      TEXT NOT NULL DEFAULT '',
    bucket     TEXT NOT NULL DEFAULT '',
    n          INTEGER NOT NULL DEFAULT 0,
    installs   INTEGER NOT NULL DEFAULT 0,
    units      INTEGER NOT NULL DEFAULT 0,
    cpu_s      REAL NOT NULL DEFAULT 0,
    value      REAL NOT NULL DEFAULT 0,
    note       TEXT NOT NULL DEFAULT ''
);
"""


def connect() -> sqlite3.Connection:
    """The project connection policy (WAL, busy_timeout) without a second copy of it."""
    import db  # noqa: PLC0415 - imported here so this module is importable standalone
    return db.connect()


def ensure(con: sqlite3.Connection) -> None:
    con.executescript(SCHEMA)
    # `pid` was added after the first runs existed.  A killed run cannot clear its own
    # phase, so the row must carry the identity that lets a later process decide it is
    # dead; without it a crashed turn shows "running" forever and the next reader cannot
    # tell a live turn from a corpse.
    try:
        cols = {r[1] for r in con.execute("PRAGMA table_info(smart_loop_run)")}
        if "pid" not in cols:
            con.execute("ALTER TABLE smart_loop_run ADD COLUMN pid INTEGER")
    except sqlite3.Error:
        pass
    try:
        cols = {r[1] for r in con.execute("PRAGMA table_info(smart_loop_unit_state)")}
        if "close_score" not in cols:
            con.execute("ALTER TABLE smart_loop_unit_state ADD COLUMN "
                        "close_score REAL NOT NULL DEFAULT 0")
        if "unaccounted" not in cols:
            con.execute("ALTER TABLE smart_loop_unit_state ADD COLUMN "
                        "unaccounted INTEGER NOT NULL DEFAULT 0")
    except sqlite3.Error:
        pass
    con.commit()


def reap_runs(con: sqlite3.Connection, max_age: float = 3600.0) -> int:
    """Mark runs whose process is gone as interrupted.  Returns how many were reaped.

    A turn holds its lock and lease in-process; if it is killed (a supervisor timeout, a
    SIGKILL) neither is released, so the run row and any lease it held lie.  The check is
    the process, not the clock: a live pid is never reaped however long the turn runs.
    """
    import os  # noqa: PLC0415
    n = 0
    now = time.time()
    try:
        rows = con.execute("SELECT id, pid, ts FROM smart_loop_run WHERE phase='running'"
                           ).fetchall()
    except sqlite3.Error:
        return 0
    for run_id, pid, ts in rows:
        alive = False
        if pid:
            try:
                os.kill(int(pid), 0)
                alive = True
            except OSError:
                alive = False
        age = now - float(ts or 0)
        if alive:
            continue
        # No pid recorded (rows written before the column existed): only a run OLDER than
        # the max age is presumed dead, so a live legacy turn is never reaped mid-flight.
        if not pid and age < max_age:
            continue
        con.execute("UPDATE smart_loop_run SET phase='interrupted', finished=?, "
                    "note=COALESCE(note,'')||' [reaped: process gone]' WHERE id=?",
                    (now, run_id))
        n += 1
    try:
        con.execute("DELETE FROM lane_claim WHERE lane='smart_loop' AND expires_at < ?",
                    (now,))
    except sqlite3.Error:
        pass
    if n:
        con.commit()
    return n


def policy_version(policy: str = DEFAULT_POLICY,
                   weights: dict | None = None) -> str:
    """Hash of everything that can change a decision, so a result is never unattributable."""
    w = weights if weights is not None else load_weights(None, policy)
    blob = json.dumps({"features": list(FEATURES), "policy": policy,
                       "weights": {k: round(float(w.get(k, 0.0)), 6) for k in FEATURES}},
                      sort_keys=True)
    return hashlib.sha1(blob.encode()).hexdigest()[:16]


def hrand(key: str) -> float:
    """A deterministic uniform draw in [0,1) — the exploration sample without RNG state.

    The loop crashes and resumes; an RNG stream would replay the same draws or lose the
    sample.  `--order sample` already made this choice for the factory for the same
    reason, so exploration follows it: the draw is a function of the decision's identity.
    """
    return int.from_bytes(hashlib.sha256(key.encode()).digest()[:8], "big") / 2.0 ** 64


def load_weights(con: sqlite3.Connection | None, policy: str = DEFAULT_POLICY) -> dict:
    """Stored weights, falling back to the prior. A trained policy is evidence, a prior is not."""
    out = dict(DEFAULT_WEIGHTS)
    if con is None:
        return out
    try:
        for feature, weight in con.execute(
                "SELECT feature, weight FROM smart_loop_policy WHERE policy=?", (policy,)):
            if feature in out:
                out[feature] = float(weight)
    except sqlite3.Error:
        pass
    return out


def save_weights(con: sqlite3.Connection, weights: dict,
                 policy: str = DEFAULT_POLICY) -> int:
    now = time.time()
    n = 0
    for feature in FEATURES:
        if feature not in weights:
            continue
        con.execute("INSERT OR REPLACE INTO smart_loop_policy(policy, feature, weight, ts) "
                    "VALUES (?,?,?,?)", (policy, feature, float(weights[feature]), now))
        n += 1
    con.commit()
    return n


def sigmoid(x: float) -> float:
    if x >= 0:
        z = math.exp(-min(x, 60.0))
        return 1.0 / (1.0 + z)
    z = math.exp(max(x, -60.0))
    return z / (1.0 + z)


def cost_est(text_size: int) -> float:
    """Expected CPU-seconds for one unit search, measured, not assumed.

    Mean recorded `candidate.cost_s` per row by size band (30 days, 2026-11-14):
        <256 23.8s | 256-512 22.3s | 512-1024 21.7s | 1024-2048 34.5s | >2048 33.5s
    The cost is FLAT below 1 KB and roughly doubles above it; it does not climb with size
    the way a previous `22 + size/64` guessed.  That guess mattered: it made EV roughly
    size-independent for large units, which is exactly the direction the ledger says is
    wrong (no install above 2 KB in 2,692 rows).
    """
    size = max(0, int(text_size or 0))
    return 21.0 + (12.0 if size >= 1024 else 0.0) + min(6.0, size / 4096.0)


def tu_multiplier(tu_distance: int) -> float:
    """Mild value bump for a unit that closes more than itself.

    This was 3.0/2.0/1.4 on the hypothesis that TU-near units are worth more.  The ledger
    does not support it: `tu_near` fits to 0.02, i.e. no signal, and a 3x multiplier on an
    unvalidated feature is the same mistake as the size multiplier.  It stays as a small
    tie-break because closing a TU is still structurally preferable at equal probability.
    """
    if tu_distance is None or tu_distance < 0:
        return 1.0
    if tu_distance <= 1:
        return 1.15
    if tu_distance <= 2:
        return 1.10
    if tu_distance <= 4:
        return 1.05
    return 1.0


def value_of(text_size: int, tu_distance: int) -> float:
    return float(text_size or 0) * tu_multiplier(tu_distance)


def features(row: dict, now: float | None = None) -> dict:
    """The feature vector for one unit state. Missing values are the pivot, never -1.

    `log_days` is measured against the DECISION time, not the wall clock.  It used to read
    `time.time()`, which meant the same historical row produced a different feature every
    time it was scored: a row from 30 days ago was described as "0 days since a gain" when
    it happened and "30 days" when it was re-scored today.  That is a train/serve skew of
    the same magnitude as the feature itself, and it made two identical fits seconds apart
    disagree (found by `loop_model --self-test`, which compares two fits).
    """
    seq = max(0.0, min(100.0, float(row.get("best_seq") if row.get("best_seq") is not None
                                    else -1.0)))
    attempts = int(row.get("attempts") or 0)
    since_gain = int(row.get("attempts_since_gain") or 0)
    last_ts = float(row.get("best_ts") or 0.0)
    clock = float(now) if now is not None else float(row.get("ts") or time.time())
    days = max(0.0, (clock - last_ts) / 86400.0) if last_ts else 30.0
    classes = [c for c in str(row.get("residual_class") or "").split(",") if c.strip()]
    tu_distance = int(row.get("tu_distance") if row.get("tu_distance") is not None else -1)
    size = int(row.get("text_size") or 0)
    se = 1.0 if row.get("best_size_equal") else 0.0
    me = 1.0 if row.get("best_multiset_equal") else 0.0
    return {
        "bias": 1.0,
        "log_text_size": math.log1p(float(size)),
        "best_seq": seq / 100.0,
        "best_size_equal": se,
        "best_multiset_equal": me,
        "log_attempts": math.log1p(attempts) / 3.0,
        "stagnation": min(10.0, float(since_gain)) / 10.0,
        "last_delta": max(-1.0, min(1.0, float(row.get("last_delta") or 0.0) / 100.0)),
        "log_days": math.log1p(days) / 3.0,
        "n_classes": min(10, len(classes)) / 10.0,
        "tu_near": 1.0 if 0 <= tu_distance <= 2 else 0.0,
        "lane_demand": 1.0 if row.get("lane") else 0.0,
        # See the FEATURES block: `size_equal` only matters when `multiset` is not equal.
        "solved": 1.0 if (se and me) else 0.0,
        "near": 1.0 if (se and not me) else 0.0,
        "near_hi": 1.0 if (se and not me and seq >= 80.0) else 0.0,
        "seq_mult_me": (seq / 100.0) * me,
        "mid_size": 1.0 if 256 <= size < 1024 else 0.0,
    }


def score(row: dict, weights: dict) -> float:
    """P(install on the next search) for one unit state."""
    f = features(row)
    return sigmoid(sum(float(weights.get(k, 0.0)) * f[k] for k in FEATURES))


def expected_value(row: dict, weights: dict) -> float:
    """Expected installed bytes per CPU-second: P(install) * value / cost.

    The objective is bytes matched per second of the box, so the ranking is
    `p * text_size * tu_bump / cost`.  Both corrections above are load-bearing: with the
    old `cost = 22 + size/64`, the ratio cancelled the size term and EV became
    "probability x a constant", which is why it captured fewer bytes than a plain
    probability order at equal CPU.  With the measured flat cost it is a true
    bytes-per-second estimate.
    """
    p = score(row, weights)
    tu = int(row.get("tu_distance") if row.get("tu_distance") is not None else -1)
    return (p * value_of(int(row.get("text_size") or 0), tu)
            / cost_est(int(row.get("text_size") or 0)))


def _tuple_of(row: dict | None) -> tuple:
    """The project's progress tuple, in the order every gate uses."""
    if not row:
        return (0, 0, -1.0, -1.0)
    return (1 if row.get("size_equal") else 0,
            1 if row.get("multiset_equal") else 0,
            float(row.get("seq_exact") if row.get("seq_exact") is not None else -1.0),
            float(row.get("folded_exact") if row.get("folded_exact") is not None else -1.0))


def tuple_json(row: dict | None) -> str:
    return json.dumps(list(_tuple_of(row)))


def is_better(child: dict | None, parent: dict | None) -> bool:
    """STRICT improvement only.

    Ties are not published: the row would churn the ledger, displace nothing, and make the
    replacement rate look better than the policy is.  `cand_search._better` is the
    factory's own predicate; this mirrors it rather than importing a private function so a
    behaviour change there is visible here.
    """
    if not child:
        return False
    if child.get("asm_block"):
        return False
    c, p = _tuple_of(child), _tuple_of(parent)
    return c > p


def tu_map(con: sqlite3.Connection) -> dict[str, dict]:
    """unit -> nearest joinable TU and how many of its members are still open."""
    out: dict[str, dict] = {}
    try:
        for member, tu, open_members in con.execute(
                "SELECT m.member, m.tu, t.open_members FROM w_tujoin_tu_member m "
                "JOIN w_tujoin_tu t ON t.tu=m.tu "
                "WHERE t.members BETWEEN 2 AND 64"):
            prev = out.get(member)
            if prev is None or int(open_members) < prev["tu_distance"]:
                out[member] = {"tu_distance": int(open_members), "tu_cluster": tu}
    except sqlite3.Error:
        pass
    return out


def lane_map(con: sqlite3.Connection) -> dict[str, str]:
    """unit -> the live lane holding it (the smart loop's own leases are excluded)."""
    out: dict[str, str] = {}
    try:
        now = time.time()
        for unit, lane, expires in con.execute(
                "SELECT unit, lane, expires_at FROM lane_claim"):
            if lane == "smart_loop":
                continue
            try:
                live = expires is None or float(expires) > now
            except (TypeError, ValueError):
                live = False
            if live:
                out[unit] = lane
    except sqlite3.Error:
        pass
    return out


def searched_epoch(con: sqlite3.Connection, unit: str | None = None) -> tuple[str, set]:
    """(current inputs fingerprint, units already searched under it).

    THE HEADROOM SIGNAL.  Generation is deterministic: the same strategy set applied to
    the same body with the same tools produces the same variants.  Measured live on
    2026-11-14 (smart_loop run 4): 6 units, 276 CPU-s, and every returned body was equal
    to or worse than the unit's best -- four exact ties.  So "has this unit been searched
    under the CURRENT inputs?" is what decides whether a search can produce anything new;
    a stale-epoch unit is genuine work, a current-epoch unit with no gain is exhausted
    until the tools change.

    `candidate_try.epoch` carries the fingerprint; `candidate.inputs_epoch` carries a
    timestamp (a naming collision, filed as a tool defect), so this must read candidate_try.

    DEFECT #2271 (auto260, 2026-12-04): the fingerprint must be taken with the SAME search
    budgets the factory writes trials under, or the two can never match and this signal is
    dead.  `cand_search.current_wave_epoch` reads those budgets from the newest
    `candidate_wave.params_json`; asking `inputs_epoch()` with no budgets reported 0
    searched units while 96 of them had settled trials under the current child epoch.
    """
    try:
        import cand_search as CS  # noqa: PLC0415
        epoch = CS.current_wave_epoch(con)
    except Exception:  # noqa: BLE001 - no fingerprint means "cannot prove exhausted"
        return "", set()
    try:
        if unit is None:
            rows = con.execute("SELECT DISTINCT unit FROM candidate_try WHERE epoch=?",
                               (epoch,))
        else:
            rows = con.execute("SELECT DISTINCT unit FROM candidate_try "
                               "WHERE epoch=? AND unit=?", (epoch, unit))
        return epoch, {r[0] for r in rows}
    except sqlite3.Error:
        return epoch, set()


def history(con: sqlite3.Connection, since_ts: float = 0.0) -> dict[str, list[dict]]:
    """Per-unit candidate history, oldest first, for delta/stagnation features.

    One ordered scan beats a correlated subquery per unit: the factory writes this table
    while the loop reads it, so the read has to be cheap enough to hold the WAL slot
    briefly.
    """
    out: dict[str, list[dict]] = {}
    try:
        rows = con.execute(
            "SELECT unit, ts, COALESCE(seq_exact,-1) seq, COALESCE(folded_exact,-1) folded, "
            "       COALESCE(size_equal,0) se, COALESCE(multiset_equal,0) me, "
            "       COALESCE(installable,0) inst "
            "FROM candidate WHERE ts >= ? ORDER BY unit, ts", (since_ts,))
        for unit, ts, seq, folded, se, me, inst in rows:
            out.setdefault(unit, []).append(
                {"ts": ts, "seq": seq, "folded": folded, "se": se, "me": me, "inst": inst})
    except sqlite3.Error:
        pass
    return out


def derive_state(unit: str, text_size: int, status: str, best: dict | None,
                 hist: list[dict], tu: dict | None, lane: str | None) -> dict:
    """Turn a unit's measured history into the state the policy ranks on."""
    hist = hist or []
    attempts = len(hist)
    since_gain = 0
    last_delta = 0.0
    prior_best_seq = -1.0
    if hist:
        # Walk forward, recording the index of the last attempt that set a new best.
        # `last_delta` is the change the FINAL attempt bought, not the last gain: a unit
        # that gained 20 points four searches ago and nothing since must not look hot.
        best_so_far = -1.0
        last_gain = -1
        for i, row in enumerate(hist):
            seq = float(row["seq"])
            if seq > best_so_far + 1e-9:
                last_delta = seq - max(0.0, best_so_far)
                best_so_far = seq
                last_gain = i
            else:
                last_delta = seq - max(0.0, best_so_far)
        prior_best_seq = best_so_far
        since_gain = len(hist) - 1 - last_gain if last_gain >= 0 else attempts
    return {
        "unit": unit,
        "module": unit.split(":", 1)[0] if ":" in unit else "main",
        "name": unit.split(":", 1)[1] if ":" in unit else unit,
        "status": status or "",
        "text_size": int(text_size or 0),
        "best_size_equal": 1 if (best or {}).get("size_equal") else 0,
        "best_multiset_equal": 1 if (best or {}).get("multiset_equal") else 0,
        "best_seq": float((best or {}).get("seq_exact") if (best or {}).get("seq_exact")
                          is not None else -1.0),
        "best_folded": float((best or {}).get("folded_exact")
                             if (best or {}).get("folded_exact") is not None else -1.0),
        "best_ts": float((best or {}).get("ts") or (hist[-1]["ts"] if hist else 0.0)),
        "attempts": attempts,
        "attempts_since_gain": since_gain,
        "last_delta": round(last_delta, 4),
        "prior_best_seq": prior_best_seq,
        "residual_class": str((best or {}).get("residual_class") or ""),
        "blocker": str((best or {}).get("blocker") or ""),
        "tu_distance": int((tu or {}).get("tu_distance", -1)),
        "tu_cluster": (tu or {}).get("tu_cluster"),
        "lane": lane or "",
    }


def loop_misses(con: sqlite3.Connection) -> dict:
    """Searches THIS loop made since its last publication, per unit.

    The candidate ledger only records searches that produced a body, so a turn that came
    back with nothing leaves no trace there and the same unit is picked again next turn --
    measured over runs 4-14 (2026-11-14): four units absorbed nearly every search and
    never parked, because `attempts_since_gain` never moved.  This is the loop's own
    memory of its own misses, and it resets on the first publication for that unit.
    """
    try:
        return {r[0]: int(r[1] or 0) for r in con.execute(
            "SELECT r.unit, COUNT(*) FROM smart_loop_result r "
            "WHERE r.published=0 AND r.ts > COALESCE((SELECT MAX(p.ts) FROM "
            "  smart_loop_result p WHERE p.unit=r.unit AND p.published=1), 0) "
            "GROUP BY r.unit")}
    except sqlite3.Error:
        return {}


def unaccounted_bodies(con: sqlite3.Connection) -> dict:
    """Measured bodies newer than the unit's newest candidate row, per unit.

    THE HEADROOM SIGNAL, and the only one in this database that is BOTH mechanical and
    measured.  A body in `body_measure` with no candidate row after it was produced by
    some other tool (protofast, a lane, the monkey) and then never chained into the
    ladder, so `post`/`flags` have never seen it.  Measured on the 2-day holdout
    (2026-11-14): rows with at least one unaccounted body install at 0.44% (32 of 7,347)
    against 0.22% for rows with none (25 of 11,227); on the 30-day train split it is
    0.27% vs 0.06%.  The mechanism is real too: there is new material to score.

    Without this rule the loop re-searches the same exhausted units forever, because the
    ladder is deterministic and the best body is already its fixed point.
    """
    try:
        last = {r[0]: float(r[1] or 0) for r in con.execute(
            "SELECT unit, MAX(ts) FROM candidate GROUP BY unit")}
        out: dict[str, int] = {}
        for unit, ts in con.execute("SELECT unit, ts FROM body_measure"):
            if float(ts or 0) > last.get(unit, 0.0):
                out[unit] = out.get(unit, 0) + 1
        return out
    except sqlite3.Error:
        return {}


def closure_ready(con: sqlite3.Connection, limit: int = 40) -> list[dict]:
    """Units that are DONE and only need an install: the primary objective, first queue.

    A unit closes when its best body passes the install predicate; what it needs then is
    not another search but a hand-off.  The candidate factory writes the same
    `installable_handoff` row, so whichever process notices first wins and the lander is
    the only thing that installs.  Units whose hand-off is already newer than the body are
    excluded, so this queue drains.
    """
    try:
        rows = con.execute(
            "SELECT b.unit, b.src_sha1, b.compiler, b.flags, b.folded_exact, b.ts "
            "FROM best_candidate b JOIN unit u "
            "  ON u.module=b.module AND u.name=b.name "
            "WHERE COALESCE(b.installable,0)=1 AND b.asm_block=0 AND u.status<>'matched' "
            "  AND NOT EXISTS (SELECT 1 FROM installable_handoff h "
            "                  WHERE h.unit=b.unit AND COALESCE(h.ts,0) >= b.ts) "
            "ORDER BY b.text_size ASC LIMIT ?", (max(1, int(limit)),)).fetchall()
        return [dict(r) for r in rows]
    except sqlite3.Error:
        return []


def lever_yield(con: sqlite3.Connection, min_trials: int = 200) -> dict:
    """Measured install rate per ladder stage, per 1,000 trials.

    THIS IS THE AUTONOMY INPUT.  A companion that decides for itself which work to do must
    decide from observed yield, not from a plan written by hand.  Measured over the whole
    ledger (2026-11-14, 1.6 M rows):

        post        1.907 installs / 1k      flags   0.113 / 1k
        experiment 12.658 / 1k (474 rows)    recipe  0.081 / 1k
        acquire     0.591 / 1k (serving)     spell1  0.010 / 1k
        shape1      0.009 / 1k               lift / classlever / walllever / cpp /
                                             recombine: 0 installs in ~210 k trials

    The router uses this to spend on `post` (the fixer chain) and a little on flags/recipe,
    and to drop the zero-yield generation blocks entirely on units that already compile.
    """
    try:
        rows = con.execute(
            "SELECT stage, COUNT(*), COALESCE(SUM(installable),0) FROM candidate_try "
            "GROUP BY stage").fetchall()
    except sqlite3.Error:
        return {}
    out = {}
    for stage, n, inst in rows:
        if int(n or 0) >= min_trials:
            out[stage] = round(1000.0 * float(inst or 0) / float(n), 4)
    return out


def class_tokens(residual_class) -> list[str]:
    """The residual-class vocabulary of one unit, normalised for joining."""
    return [c.strip().lower() for c in str(residual_class or "").split(",") if c.strip()]


_CHAIN_CACHE: dict = {}


def chain_prior(con: sqlite3.Connection, residual_class=None, limit: int = 3,
                prefer_class: bool = True) -> list[str]:
    """Fixer chains that have INSTALLED, ranked by install count.

    THE MATCHED CORPUS AS A PRIOR.  Every `candidate_try` row with `installable=1` on a
    `post` dispatch is a recorded fact: that chain, on that body, produced a body that
    passed the install predicate.  Measured 2026-11-14: 138 such installs across 86 units,
    and they concentrate - the top chain closed 11 units, the next 8, then 5, 5, 4, 4, 4.
    The canonical `all` chain already contains most of these fixers, so the transferable
    information is the ORDER/VARIANT that worked, not the fixer set.

    Class conditioning is OFFERED but not trusted: installs are attributed to the unit's
    CURRENT residual class, and the stage-level class rates are degenerate (every
    mainstream stage shows ~0 installs per class).  So a chain that installed on a unit
    sharing at least one class token is preferred, with a global fallback by install
    count.  `min_installs=1` because the total population is 138, not 138,000.
    """
    # Ranked source rows are cached for 10 minutes: the query touches 1.6 M trial rows and
    # `repair_unit` asks once per unit.
    cache_ts = _CHAIN_CACHE.get("ts") or 0.0
    if time.time() - cache_ts > 600:
        try:
            _CHAIN_CACHE["rows"] = list(con.execute(
                "SELECT t.unit, t.strategy, COUNT(*) n, c.residual_class "
                "FROM candidate_try t LEFT JOIN best_candidate c ON c.unit=t.unit "
                "WHERE t.stage='post' AND t.installable=1 AND t.strategy<>'' "
                "  AND t.strategy<>'all' AND t.strategy NOT LIKE 'all+%' "
                "  AND t.strategy NOT LIKE 'acquire%' "
                "GROUP BY t.unit, t.strategy"))
            _CHAIN_CACHE["ts"] = time.time()
        except sqlite3.Error:
            return []
    rows = _CHAIN_CACHE.get("rows") or []
    tokens = set(class_tokens(residual_class)) if residual_class else set()
    scored: dict[str, list[int]] = {}
    for unit, strategy, n, klass in rows:
        slot = scored.setdefault(strategy, [0, 0])
        shared = 1 if (tokens and set(class_tokens(klass)) & tokens) else 0
        slot[0] += int(n or 1) * (3 if (prefer_class and shared) else 1)
        slot[1] += int(n or 1)
    ranked = sorted(scored.items(), key=lambda kv: (-kv[1][0], -kv[1][1], kv[0]))
    return [k for k, _ in ranked][:max(0, int(limit))]


def close_score(row: dict) -> float:
    """How close a unit is to CLOSING, in [0,1] - the secondary objective's ranking key.

    Closure is not the same as a good tuple: a body can be size-equal and multiset-equal
    and still be refused on relocations or the symbol table, and that is exactly the class
    that scored 2.7% fresh installs (12x the base rate).  The score is deliberately
    additive and small: it orders repair work, it is not a probability.
    """
    if row.get("installable"):
        return 1.0
    v = 0.0
    v += 0.45 if row.get("size_equal") else 0.0
    v += 0.20 if row.get("multiset_equal") else 0.0
    seq = float(row.get("seq_exact") if row.get("seq_exact") is not None else -1.0)
    if seq > 0:
        v += 0.30 * min(1.0, seq / 100.0)
    gap = row.get("section_gap")
    if gap is not None:
        v -= min(0.2, 0.05 * float(gap))
    return max(0.0, min(0.99, v))


def snapshot(con: sqlite3.Connection, days: float = 30.0,
             policy: str = DEFAULT_POLICY) -> dict:
    """Rebuild `smart_loop_unit_state` for every open code unit.

    The loop ranks from this table, not from a live join, so a task list is stable across
    a restart and cheap to re-read.  It is a snapshot by design: `updated` says when.
    """
    weights = load_weights(con, policy)
    cut = time.time() - days * 86400.0
    tu = tu_map(con)
    lanes = lane_map(con)
    hist = history(con, cut)
    try:
        best_rows = {r["unit"]: dict(r) for r in con.execute(
            "SELECT unit, size_equal, multiset_equal, seq_exact, folded_exact, ts, "
            "       residual_class, blocker, COALESCE(installable,0) AS installable "
            "FROM best_candidate")}
    except sqlite3.Error:
        best_rows = {}
    try:
        units = con.execute(
            "SELECT module, name, status, text_size FROM unit "
            "WHERE status<>'matched' AND text_size>0").fetchall()
    except sqlite3.Error:
        units = []
    now = time.time()
    written = 0
    parked = 0
    # Units that already have a candidate_try cell under the current inputs fingerprint.
    epoch, searched_now = searched_epoch(con)
    fresh_epoch = searched_now
    misses = loop_misses(con)
    unaccounted = unaccounted_bodies(con)
    for module, name, status, text_size in units:
        unit = f"{module}:{name}"
        st = derive_state(unit, text_size, status, best_rows.get(unit),
                          hist.get(unit) or [], tu.get(unit), lanes.get(unit))
        # The loop's own fruitless turns count as stagnation: the ledger cannot see them,
        # so without this the same few units are searched every turn forever.
        st["attempts_since_gain"] = max(int(st["attempts_since_gain"]),
                                        int(misses.get(unit) or 0))
        st["unaccounted"] = int(unaccounted.get(unit) or 0)
        st["close_score"] = round(close_score(best_rows.get(unit) or {}), 4)
        st["p_install"] = round(score(st, weights), 6)
        st["ev"] = round(expected_value(st, weights), 6)
        # A unit whose BEST body is already installable is not search work: the body is
        # done and what it needs is an install.  Measured 2026-11-14: the three open units
        # in that state scored P(install) 0.13-0.14, the top of the whole frontier, and a
        # search on them can only ever re-confirm the body.  This is the same population
        # the backtest had to relabel: 92 of 150 "installable" holdout rows were repeats.
        if (best_rows.get(unit) or {}).get("installable"):
            st["parked"] = 1
            st["park_reason"] = "best body is already installable; needs an install, not a search"
        # A unit already searched under the CURRENT inputs, with no gain since, is
        # exhausted: the ladder is deterministic for a fixed body/toolset, so another pass
        # returns the same tuple (measured 6/6 identical or worse, run 4).  This is the
        # precise form of the treadmill rule below and it is the one that survives a tool
        # upgrade: the epoch changes, `fresh_epoch` becomes empty, and every unit reopens
        # on the next snapshot without anyone having to unpark anything.
        elif (unit in fresh_epoch and st["attempts_since_gain"] >= 1
                and not st["lane"]):
            st["parked"] = 1
            st["park_reason"] = ("searched under the current inputs with no gain; "
                                 "exhausted until the toolchain changes")
            parked += 1
        # NOTHING ELSE IS PARKED, and that is a measured decision.  The audit
        # (tools/audit_smart_loop.py, 30 days, 2-day holdout) found that 43 of 56 fresh
        # installs happen on units with 3+ searches since their last gain, at 0.27% per
        # search against 0.34% for the population the old rules called "open".  Parking the
        # stagnation class therefore cut 77% of the install mass while improving the
        # per-search rate by nothing: it shrank the denominator.  The treadmill it was
        # meant to stop (re-running a settled cell) is already stopped by the per-epoch
        # repeat guard in cand_search, which is a correctness rule, not a yield heuristic.
        con.execute(
            "INSERT OR REPLACE INTO smart_loop_unit_state("
            "unit, module, name, status, text_size, best_size_equal, best_multiset_equal, "
            "best_seq, best_folded, best_ts, attempts, attempts_since_gain, last_delta, "
            "prior_best_seq, residual_class, blocker, tu_distance, tu_cluster, lane, "
            "p_install, ev, close_score, unaccounted, parked, park_reason, updated) "
            "VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
            (st["unit"], st["module"], st["name"], st["status"], st["text_size"],
             st["best_size_equal"], st["best_multiset_equal"], st["best_seq"],
             st["best_folded"], st["best_ts"], st["attempts"], st["attempts_since_gain"],
             st["last_delta"], st["prior_best_seq"], st["residual_class"], st["blocker"],
             st["tu_distance"], st["tu_cluster"], st["lane"], st["p_install"],
             st["ev"], float(st.get("close_score") or 0.0),
             int(st.get("unaccounted") or 0), st.get("parked", 0),
             st.get("park_reason", ""), now))
        written += 1
    con.commit()
    return {"units": written, "parked": parked, "policy": policy,
            "inputs_epoch": epoch, "searched_current_epoch": len(searched_now),
            "policy_version": policy_version(policy, weights),
            "lane_held": sum(1 for s in (lanes,) if s) and len(lanes),
            "tu_near": sum(1 for v in tu.values() if 0 <= v["tu_distance"] <= 2)}


def reopen(con: sqlite3.Connection, unit: str, why: str) -> None:
    """Un-park a unit because a fact changed, and record it.

    Parking is about missing information, not about a unit being impossible.  A finding, a
    new lever or a TU that moved one member closer all invalidate the reason it was parked.
    """
    con.execute("UPDATE smart_loop_unit_state SET parked=0, park_reason=?, updated=? "
                "WHERE unit=?", (why[:200], time.time(), unit))


def candidates(con: sqlite3.Connection, limit: int = 20, include_parked: bool = False,
               slice_: str = "frontier") -> list[dict]:
    """The ranked work list for one slice, read straight from the snapshot."""
    where = ["status<>'matched'", "text_size>0"]
    if not include_parked:
        where.append("parked=0")
    if slice_ == "lane":
        where.append("lane<>''")
        order = "p_install DESC, unit ASC"
    elif slice_ == "tu":
        where.append("tu_distance BETWEEN 0 AND 2")
        where.append("lane=''")
        order = "p_install DESC, unit ASC"
    else:
        where.append("lane=''")
        # The shipped policy is P(install).  This used to order by `ev`, which meant the
        # candidate set handed to `select` was chosen by a DIFFERENT policy than the one
        # that ordered it: with `limit=k+8`, the p-best unit could be excluded before the
        # sort ever ran.  A fetch ordered by the wrong key is a silent policy swap.
        order = "p_install DESC, unit ASC"
    sql = ("SELECT * FROM smart_loop_unit_state WHERE " + " AND ".join(where) +
           " ORDER BY " + order + " LIMIT ?")
    try:
        return [dict(r) for r in con.execute(sql, (max(1, int(limit)),))]
    except sqlite3.Error:
        return []


def _self_test() -> int:
    ok = True

    def check(name, cond, detail=""):
        nonlocal ok
        if not cond:
            ok = False
            print(json.dumps({"self_test": name, "ok": False, "detail": detail}))
        return cond

    # Deterministic draws: a resumed run must sample the same units.
    check("hrand_deterministic", hrand("v1:a") == hrand("v1:a"))
    check("hrand_range", all(0.0 <= hrand(f"k{i}") < 1.0 for i in range(100)))
    check("hrand_varies", len({round(hrand(f"k{i}"), 9) for i in range(100)}) == 100)

    # Strict improvement: a tie must not publish, an asm block never publishes.
    parent = {"size_equal": 1, "multiset_equal": 1, "seq_exact": 80.0, "folded_exact": 90.0}
    tie = dict(parent)
    better = dict(parent, seq_exact=81.0)
    check("tie_is_not_better", not is_better(tie, parent))
    check("better_is_better", is_better(better, parent))
    check("asm_block_never", not is_better(dict(better, asm_block=1), parent))
    check("parent_none", is_better(parent, None))

    # The score must order the two populations the way the project's evidence does.
    near = {"text_size": 400, "best_seq": 90.0, "best_size_equal": 1,
            "best_multiset_equal": 1, "attempts": 2, "attempts_since_gain": 0,
            "last_delta": 12.0, "best_ts": time.time(), "residual_class": "semantic",
            "tu_distance": 1, "lane": "lane1"}
    far = {"text_size": 400, "best_seq": 20.0, "best_size_equal": 0,
           "best_multiset_equal": 0, "attempts": 14, "attempts_since_gain": 14,
           "last_delta": 0.0, "best_ts": time.time() - 9 * 86400,
           "residual_class": "semantic, extra-word, register-home", "tu_distance": -1,
           "lane": ""}
    check("near_outranks_far", expected_value(near, DEFAULT_WEIGHTS) >
          expected_value(far, DEFAULT_WEIGHTS),
          f"{expected_value(near, DEFAULT_WEIGHTS)} vs {expected_value(far, DEFAULT_WEIGHTS)}")
    check("probabilities_in_range", 0.0 <= score(near, DEFAULT_WEIGHTS) <= 1.0)

    # feature/weight contract: every feature has a weight and vice versa.
    check("feature_contract", set(FEATURES) == set(DEFAULT_WEIGHTS), 
          f"{set(FEATURES) ^ set(DEFAULT_WEIGHTS)}")

    # policy_version must move when a weight moves.
    a = policy_version("ev", dict(DEFAULT_WEIGHTS, best_seq=2.0))
    b = policy_version("ev", dict(DEFAULT_WEIGHTS, best_seq=2.5))
    check("policy_version_sensitive", a != b)

    # derive_state on a synthetic history: a unit that gained then stalled is stagnant.
    hist = [{"ts": 1.0, "seq": 40.0, "folded": 50.0, "se": 0, "me": 0, "inst": 0},
            {"ts": 2.0, "seq": 60.0, "folded": 70.0, "se": 0, "me": 0, "inst": 0},
            {"ts": 3.0, "seq": 60.0, "folded": 70.0, "se": 0, "me": 0, "inst": 0},
            {"ts": 4.0, "seq": 60.0, "folded": 70.0, "se": 0, "me": 0, "inst": 0}]
    st = derive_state("main:fn_x", 128, "asm", {"seq_exact": 60.0, "folded_exact": 70.0,
                                                "ts": 4.0}, hist, None, None)
    check("stagnation_counted", st["attempts_since_gain"] == 2,
          f"since_gain={st['attempts_since_gain']}")
    check("delta_is_last_gain", abs(st["last_delta"] - 0.0) < 1e-9,
          f"delta={st['last_delta']}")

    # cost/value monotonicity.
    check("cost_monotone", cost_est(4096) > cost_est(128) >= 20.0)
    check("tu_value_monotone", tu_multiplier(1) > tu_multiplier(2) > tu_multiplier(9))

    print(json.dumps({"self_test": "loop_state", "ok": ok}))
    return 0 if ok else 1


if __name__ == "__main__":
    import sys
    if "--self-test" in sys.argv[1:]:
        sys.exit(_self_test())
    if "--snapshot" in sys.argv[1:]:
        con = connect()
        ensure(con)
        print(json.dumps(snapshot(con), indent=1))
        con.close()
        sys.exit(0)
    print(json.dumps({"usage": "loop_state.py --self-test | --snapshot"}))
