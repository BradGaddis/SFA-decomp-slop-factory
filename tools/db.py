#!/usr/bin/env python3
"""Project database: the single record of tools, units, attempts and findings.

AGENTS.md forbids ledgers outside git; measurements live here instead. The file
is scratch/data/project.db (gitignored, regenerable from the shipped objects by
`python3 tools/db.py sync`).

Usage:
    python3 tools/db.py init
    python3 tools/db.py sync            # units + functions from build config.json
    python3 tools/db.py status          # progress summary
    python3 tools/db.py units [--module M] [--limit N] [--order size]
    python3 tools/db.py funcs <unit>
    python3 tools/db.py mcp-sync         # tools/mcp/tools.json -> mcp_tool table
    python3 tools/db.py mcp-check        # manifest, handlers and database must agree
    python3 tools/db.py mcp-tools
    python3 tools/db.py tool-add NAME --kind K --path P --purpose T [--version V]
    python3 tools/db.py tools
    python3 tools/db.py attempt UNIT --approach A --pct P [--ok] [--notes N]
    python3 tools/db.py finding --topic T --claim C --evidence E [--confidence C]
    python3 tools/db.py findings
    python3 tools/db.py metric --name N --value V [--unit U]
    python3 tools/db.py metrics
    python3 tools/db.py query "SQL"
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB_PATH = ROOT / "scratch" / "data" / "project.db"
BUILD_CONFIG = ROOT / "build" / "GF7E01" / "config.json"
MCP_MANIFEST = ROOT / "tools" / "mcp" / "tools.json"

SCHEMA = """
CREATE TABLE IF NOT EXISTS tool (
    name TEXT PRIMARY KEY,
    kind TEXT NOT NULL,
    path TEXT,
    version TEXT,
    purpose TEXT NOT NULL,
    status TEXT NOT NULL DEFAULT 'ready',
    notes TEXT
);
CREATE TABLE IF NOT EXISTS unit (
    name TEXT NOT NULL,
    module TEXT NOT NULL,
    kind TEXT NOT NULL,
    text_size INTEGER NOT NULL DEFAULT 0,
    data_size INTEGER NOT NULL DEFAULT 0,
    functions INTEGER NOT NULL DEFAULT 0,
    status TEXT NOT NULL DEFAULT 'asm',
    match_pct REAL NOT NULL DEFAULT 0,
    c_path TEXT,
    notes TEXT,
    PRIMARY KEY (module, name)
);
CREATE TABLE IF NOT EXISTS function (
    module TEXT NOT NULL,
    unit TEXT NOT NULL,
    name TEXT NOT NULL,
    address INTEGER NOT NULL,
    size INTEGER NOT NULL,
    kind TEXT NOT NULL DEFAULT 'Function',
    status TEXT NOT NULL DEFAULT 'asm',
    match_pct REAL NOT NULL DEFAULT 0,
    PRIMARY KEY (module, name)
);
CREATE TABLE IF NOT EXISTS attempt (
    ts REAL NOT NULL,
    unit TEXT NOT NULL,
    approach TEXT NOT NULL,
    tool TEXT,
    match_pct REAL NOT NULL DEFAULT 0,
    bytes_equal INTEGER NOT NULL DEFAULT 0,
    notes TEXT
);
CREATE TABLE IF NOT EXISTS finding (
    ts REAL NOT NULL,
    topic TEXT NOT NULL,
    claim TEXT NOT NULL,
    evidence TEXT NOT NULL,
    confidence TEXT NOT NULL DEFAULT 'medium'
);
CREATE TABLE IF NOT EXISTS diff_sig (
    unit TEXT PRIMARY KEY,
    module TEXT NOT NULL,
    words INTEGER NOT NULL,
    diff_words INTEGER NOT NULL,
    extra_words INTEGER NOT NULL,
    first_off INTEGER NOT NULL,
    retail_insn TEXT,
    cand_insn TEXT,
    sig TEXT NOT NULL,
    ts REAL NOT NULL
);
CREATE INDEX IF NOT EXISTS diff_sig_sig ON diff_sig(sig);
CREATE TABLE IF NOT EXISTS metric (
    ts REAL NOT NULL,
    name TEXT NOT NULL,
    value REAL NOT NULL,
    unit TEXT
);
CREATE TABLE IF NOT EXISTS hint (
    unit TEXT PRIMARY KEY,
    compiler TEXT NOT NULL,
    flags TEXT NOT NULL,
    pct REAL NOT NULL,
    source TEXT,
    ts REAL NOT NULL
);
-- Every scored candidate body, content-addressed. The score tables keep the residual,
-- this keeps the source that produced it: a 97 % draft must survive a /tmp clean.
CREATE TABLE IF NOT EXISTS w_cand_src (
    unit     TEXT NOT NULL,
    src      TEXT NOT NULL,
    compiler TEXT NOT NULL DEFAULT '',
    flags    TEXT NOT NULL DEFAULT '',
    pct      REAL NOT NULL DEFAULT 0,
    ts       REAL NOT NULL,
    sha1     TEXT NOT NULL,
    suffix   TEXT NOT NULL DEFAULT '.c',
    PRIMARY KEY (unit, sha1)
);
CREATE INDEX IF NOT EXISTS w_cand_src_unit ON w_cand_src(unit, pct DESC);
CREATE INDEX IF NOT EXISTS unit_module ON unit(module);
CREATE INDEX IF NOT EXISTS unit_status ON unit(status);
CREATE INDEX IF NOT EXISTS function_unit ON function(unit);
CREATE TABLE IF NOT EXISTS reloclass (
    ts REAL NOT NULL,
    unit TEXT NOT NULL,
    module TEXT NOT NULL,
    src TEXT NOT NULL,
    compiler TEXT,
    flags TEXT,
    pct REAL NOT NULL DEFAULT 0,
    text_ok INTEGER NOT NULL DEFAULT 0,
    reloc_ok INTEGER NOT NULL DEFAULT 0,
    extra TEXT,
    classes TEXT,
    verdict TEXT NOT NULL,
    PRIMARY KEY (unit, src)
);
CREATE TABLE IF NOT EXISTS mcp_tool (
    name TEXT PRIMARY KEY,
    impl TEXT NOT NULL,
    side_effect TEXT NOT NULL,
    job INTEGER NOT NULL DEFAULT 0,
    timeout_s REAL,
    description TEXT NOT NULL,
    schema TEXT NOT NULL,
    ts REAL NOT NULL
);
CREATE TABLE IF NOT EXISTS mcp_resource (
    uri TEXT PRIMARY KEY,
    name TEXT NOT NULL,
    impl TEXT NOT NULL,
    mime_type TEXT NOT NULL,
    description TEXT NOT NULL,
    ts REAL NOT NULL
);
CREATE TABLE IF NOT EXISTS variant_home (
    ts REAL NOT NULL,
    unit TEXT NOT NULL,
    stem TEXT NOT NULL,
    compiler TEXT NOT NULL,
    flags TEXT NOT NULL,
    homes TEXT NOT NULL,
    diff_words INTEGER NOT NULL,
    bytes INTEGER NOT NULL,
    retail_bytes INTEGER NOT NULL,
    reloc_ok INTEGER NOT NULL,
    source TEXT,
    PRIMARY KEY (unit, stem, compiler, flags)
);
-- ---------------------------------------------------------------------------
-- Candidate factory (tools/candidate_factory.py + tools/cand_search.py).
-- One row per (wave, unit): the best body the automatic search reached, with
-- the progress tuple and everything a repair agent needs to continue. The
-- search never writes src/ or unit.status; `installable` is the install
-- predicate's verdict and is only set after the full section/reloc proof.
CREATE TABLE IF NOT EXISTS candidate (
    wave            TEXT NOT NULL,
    unit            TEXT NOT NULL,
    module          TEXT NOT NULL,
    name            TEXT NOT NULL,
    unit_status     TEXT NOT NULL DEFAULT '',
    path            TEXT,
    sha1            TEXT NOT NULL DEFAULT '',
    suffix          TEXT NOT NULL DEFAULT '.c',
    compiler        TEXT,
    flags           TEXT,
    post            TEXT,
    built           INTEGER NOT NULL DEFAULT 0,
    size_equal      INTEGER NOT NULL DEFAULT 0,
    multiset_equal  INTEGER NOT NULL DEFAULT 0,
    seq_exact       REAL,
    folded_exact    REAL,
    positional_pct  REAL,
    residual_blocks INTEGER,
    installable     INTEGER NOT NULL DEFAULT 0,
    not_installable TEXT NOT NULL DEFAULT '[]',
    residual_json   TEXT NOT NULL DEFAULT '{}',
    residual_class  TEXT NOT NULL DEFAULT '',
    blocker         TEXT NOT NULL DEFAULT '',
    asm_block       INTEGER NOT NULL DEFAULT 0,
    tu_cluster      TEXT,
    tu_members      INTEGER NOT NULL DEFAULT 0,
    tu_ready        INTEGER NOT NULL DEFAULT 0,
    next_lever      TEXT NOT NULL DEFAULT '',
    source_kind     TEXT NOT NULL DEFAULT '',
    trials          INTEGER NOT NULL DEFAULT 0,
    cost_s          REAL NOT NULL DEFAULT 0,
    -- `stale` means the inputs this row was computed from have changed (a finding, a
    -- mined rule, a new fixer, a recipe edit).  Selection takes stale units FIRST, so
    -- "new information" actually reaches the search instead of waiting out the
    -- freshness window the factory uses to avoid re-searching everything.
    stale           INTEGER NOT NULL DEFAULT 0,
    inputs_epoch    REAL NOT NULL DEFAULT 0,
    ts              REAL NOT NULL,
    PRIMARY KEY (wave, unit)
);
CREATE INDEX IF NOT EXISTS candidate_unit ON candidate(unit, ts DESC);
CREATE INDEX IF NOT EXISTS candidate_wave_idx ON candidate(wave, installable);
-- Nearly every tool joins `unit` to a "module:name" string
-- (`ON u.module||':'||u.name = f.unit`).  Without an index on that EXPRESSION SQLite
-- cannot use the unit indexes and re-evaluates the concatenation for every pair; the
-- factory_audit frontier check alone measured 3.3 s over 7k x 7k rows.  The expression
-- index turns those joins into index lookups.
CREATE INDEX IF NOT EXISTS unit_full_name ON unit(module || ':' || name);
-- One row per search stage, not per compile: a full trial ledger already lives
-- in permute_try; this keeps the factory's own decisions reviewable.
CREATE TABLE IF NOT EXISTS candidate_try (
    wave       TEXT NOT NULL,
    unit       TEXT NOT NULL,
    stage      TEXT NOT NULL,
    strategy   TEXT NOT NULL DEFAULT '',
    src_sha1   TEXT NOT NULL DEFAULT '',
    built      INTEGER NOT NULL DEFAULT 0,
    objective  TEXT NOT NULL DEFAULT '[]',
    improved   INTEGER NOT NULL DEFAULT 0,
    installable INTEGER NOT NULL DEFAULT 0,
    cost_s     REAL NOT NULL DEFAULT 0,
    verdict    TEXT NOT NULL DEFAULT '',
    -- Fingerprint of the tools/strategy-library/budgets that produced this row
    -- (cand_search.inputs_epoch).  The repeat guard only treats a cell as settled when
    -- the epoch matches, so a change to a generator re-opens every unit exactly once.
    epoch      TEXT NOT NULL DEFAULT '',
    ts         REAL NOT NULL,
    PRIMARY KEY (wave, unit, stage, strategy, src_sha1)
);
CREATE TABLE IF NOT EXISTS candidate_frontier (
    wave            TEXT NOT NULL,
    unit            TEXT NOT NULL,
    best_path       TEXT,
    objective       TEXT NOT NULL DEFAULT '[]',
    installable     INTEGER NOT NULL DEFAULT 0,
    residual_class  TEXT NOT NULL DEFAULT '',
    blocker         TEXT NOT NULL DEFAULT '',
    next_lever      TEXT NOT NULL DEFAULT '',
    needs_new_fixer INTEGER NOT NULL DEFAULT 0,
    tu_cluster      TEXT,
    tu_members      INTEGER NOT NULL DEFAULT 0,
    tu_ready        INTEGER NOT NULL DEFAULT 0,
    stale           INTEGER NOT NULL DEFAULT 0,
    note            TEXT NOT NULL DEFAULT '',
    ts              REAL NOT NULL,
    PRIMARY KEY (wave, unit)
);
CREATE TABLE IF NOT EXISTS candidate_wave (
    wave       TEXT PRIMARY KEY,
    started    REAL NOT NULL,
    finished   REAL,
    units      INTEGER NOT NULL DEFAULT 0,
    exact      INTEGER NOT NULL DEFAULT 0,
    installable INTEGER NOT NULL DEFAULT 0,
    -- `installable` is the predicate verdict for every row the wave produced;
    -- `new_installable` is the subset whose unit was still OPEN.  The two differ by
    -- exactly the already-matched units a wave re-discovers, and only the second is
    -- work for the installer.
    new_installable INTEGER NOT NULL DEFAULT 0,
    frontier   INTEGER NOT NULL DEFAULT 0,
    compiles   INTEGER NOT NULL DEFAULT 0,
    cpu_s      REAL NOT NULL DEFAULT 0,
    -- What the two repeat-avoidance levers saved in this wave, so their yield is a
    -- stored measurement rather than a number that only existed on stdout once.
    -- `memo_hits` counts measurements served from body_measure instead of compiled;
    -- `skipped_repeat` counts dispatches (m2c matrix, permute) the guard declined to
    -- re-run because this epoch already settled them.
    memo_hits  INTEGER NOT NULL DEFAULT 0,
    -- `chain_memo_hits` counts post_chain RESULTS served from post_chain_memo instead of
    -- re-running the fixer chain (each plan chain measured ~94 CPU-s on cf07).  Stored
    -- separately from memo_hits so the chain memo's payoff is a measurement, not a claim.
    chain_memo_hits INTEGER NOT NULL DEFAULT 0,
    skipped_repeat INTEGER NOT NULL DEFAULT 0,
    cache_hits INTEGER NOT NULL DEFAULT 0,
    params_json TEXT NOT NULL DEFAULT '{}'
);
-- Lanes report broken tools; the orchestrator fixes them in a batch.  The table
-- lives in `_EXTRA_SCHEMA` so an existing database receives it.
"""

# Tables that must exist on a database built before them.  `init` only executes SCHEMA
# on an EMPTY database, so a table added later is invisible to every existing tree;
# this script is idempotent and is applied on every `ensure_schema` call.
_EXTRA_SCHEMA = """
CREATE TABLE IF NOT EXISTS tool_defect (
    id       INTEGER PRIMARY KEY AUTOINCREMENT,
    ts       REAL NOT NULL,
    tool     TEXT NOT NULL,
    severity TEXT NOT NULL DEFAULT 'warn',
    detail   TEXT NOT NULL,
    unit     TEXT,
    wave     TEXT,
    repro    TEXT,
    status   TEXT NOT NULL DEFAULT 'open',
    fixed_ts REAL
);
CREATE INDEX IF NOT EXISTS tool_defect_open ON tool_defect(status, ts DESC);
-- Structured findings sidecar created by the MCP database handler; also created
-- here so a disposable schema (monkey self-test, fresh init) has it.
CREATE TABLE IF NOT EXISTS finding_unit (
    ts REAL, module TEXT, unit TEXT, klass TEXT, off INTEGER, topic TEXT, claim TEXT,
    evidence TEXT, confidence TEXT, recipe TEXT, source TEXT, wave TEXT, author TEXT
);
CREATE INDEX IF NOT EXISTS idx_finding_unit_unit ON finding_unit(module, unit);
-- DEFECT #1098: `candidate.installable=1` is a property of a BODY, not of a unit: 166 of 317
-- installable rows over one 30-day window re-recorded a body the unit already had, so any
-- analysis that counted them as installs was inflated ~3x. One row per (unit, sha1) - the
-- earliest - is the distinct installable-body set; the extra rows are re-measurements.
CREATE VIEW IF NOT EXISTS candidate_installable_distinct AS
SELECT c.* FROM candidate c
WHERE c.installable = 1
  AND c.ts = (SELECT MIN(x.ts) FROM candidate x
              WHERE x.unit = c.unit AND x.sha1 = c.sha1 AND x.installable = 1);
-- Lane leases are normally created lazily by the MCP claim handler; a disposable
-- schema (monkey self-test, fresh init) needs them so selection can prove it skips
-- claimed and matched work.
CREATE TABLE IF NOT EXISTS lane_claim (
    unit TEXT PRIMARY KEY, lane TEXT, ts REAL, ttl REAL, expires_at REAL,
    beat REAL, token TEXT, fence INTEGER DEFAULT 1
);
CREATE TABLE IF NOT EXISTS lane_claim_event (
    ts REAL, unit TEXT, lane TEXT, kind TEXT, detail TEXT, fence INTEGER
);
CREATE TABLE IF NOT EXISTS mcp_call (
    id          INTEGER PRIMARY KEY AUTOINCREMENT,
    ts          REAL NOT NULL,
    tool        TEXT NOT NULL,
    side_effect TEXT,
    workers     INTEGER NOT NULL DEFAULT 1,
    queued_ms   REAL NOT NULL DEFAULT 0,
    ran_ms      REAL NOT NULL DEFAULT 0,
    ok          INTEGER NOT NULL DEFAULT 1,
    error       TEXT,
    -- What the call produced, not just that it ran: the unit, the body hash, the progress
    -- tuple and the install verdict the handler returned (NULL when the tool produces no
    -- body).  Without these the ledger measured traffic, never value.
    unit        TEXT,
    body_sha    TEXT,
    objective   TEXT,
    verdict     INTEGER
);
CREATE INDEX IF NOT EXISTS mcp_call_ts ON mcp_call(ts DESC);
CREATE INDEX IF NOT EXISTS mcp_call_tool ON mcp_call(tool, ts DESC);
-- The efficacy loop: a tool proposes an action, and the INDEPENDENT oracle records what
-- happened.  A tool never grades its own suggestion; body_sweep.one / unit_sections write
-- the outcome.
CREATE TABLE IF NOT EXISTS tool_suggestion (
    id            INTEGER PRIMARY KEY AUTOINCREMENT,
    ts            REAL NOT NULL,
    tool          TEXT NOT NULL,
    unit          TEXT,
    action        TEXT,
    payload       TEXT NOT NULL DEFAULT '{}',
    expected_gain REAL NOT NULL DEFAULT 0,
    cost          REAL NOT NULL DEFAULT 1,
    wave          TEXT
);
CREATE INDEX IF NOT EXISTS tool_suggestion_tool ON tool_suggestion(tool, ts DESC);
CREATE INDEX IF NOT EXISTS tool_suggestion_unit ON tool_suggestion(unit, ts DESC);
CREATE TABLE IF NOT EXISTS tool_outcome (
    id            INTEGER PRIMARY KEY AUTOINCREMENT,
    suggestion_id INTEGER NOT NULL,
    ts            REAL NOT NULL,
    measured_by   TEXT,
    unit          TEXT,
    objective     TEXT NOT NULL DEFAULT '[]',
    delta         TEXT,
    improved      INTEGER NOT NULL DEFAULT 0,
    closed        INTEGER NOT NULL DEFAULT 0,
    path          TEXT
);
CREATE INDEX IF NOT EXISTS tool_outcome_sugg ON tool_outcome(suggestion_id);
CREATE INDEX IF NOT EXISTS tool_outcome_unit ON tool_outcome(unit, ts DESC);
-- A diff session holds the base/current object so each step is one compile and one diff,
-- never a full re-analysis; no tree build.
CREATE TABLE IF NOT EXISTS diff_session (
    id            INTEGER PRIMARY KEY AUTOINCREMENT,
    ts            REAL NOT NULL,
    updated       REAL NOT NULL,
    ended         REAL,
    unit          TEXT NOT NULL,
    level         TEXT NOT NULL DEFAULT 'fields',
    base_obj      TEXT,
    base_tuple    TEXT NOT NULL DEFAULT '[]',
    base_source   TEXT,
    current_obj   TEXT,
    current_tuple TEXT NOT NULL DEFAULT '[]'
);
CREATE TABLE IF NOT EXISTS diff_step (
    id            INTEGER PRIMARY KEY AUTOINCREMENT,
    session_id    INTEGER NOT NULL,
    ts            REAL NOT NULL,
    step          INTEGER NOT NULL,
    obj           TEXT,
    tuple         TEXT NOT NULL DEFAULT '[]',
    delta         TEXT,
    summary       TEXT,
    diagnostics   TEXT
);
CREATE INDEX IF NOT EXISTS diff_step_session ON diff_step(session_id, step);
-- Instruction corpus for insn_glob: one row per instruction of an indexed object, so a
-- pattern query is an index scan instead of a decode of 7,142 objects. `scope` is retail or
-- candidate; `sha1` is the object/body identity the rows came from, so a changed object is
-- re-indexed and nothing else is.
CREATE TABLE IF NOT EXISTS insn_corpus (
    scope    TEXT NOT NULL,
    unit     TEXT NOT NULL,
    module   TEXT NOT NULL,
    name     TEXT NOT NULL DEFAULT '',
    sha1     TEXT NOT NULL,
    off      INTEGER NOT NULL,
    mnemonic TEXT NOT NULL,
    operands TEXT NOT NULL,
    text     TEXT NOT NULL,
    ts       REAL NOT NULL,
    PRIMARY KEY (scope, unit, off)
);
CREATE INDEX IF NOT EXISTS insn_corpus_mnem ON insn_corpus(scope, mnemonic);
CREATE INDEX IF NOT EXISTS insn_corpus_unit ON insn_corpus(scope, unit);
CREATE INDEX IF NOT EXISTS insn_corpus_module ON insn_corpus(module, scope);
CREATE TABLE IF NOT EXISTS insn_index_state (
    scope        TEXT NOT NULL,
    unit         TEXT NOT NULL,
    sha1         TEXT NOT NULL,
    instructions INTEGER NOT NULL DEFAULT 0,
    ts           REAL NOT NULL,
    PRIMARY KEY (scope, unit)
);
-- A pattern is a query the corpus answered. Recording it lets a repeat be a lookup and lets
-- the tool learn which shapes actually led to a better body.
CREATE TABLE IF NOT EXISTS insn_pattern (
    pattern  TEXT PRIMARY KEY,
    compiled TEXT,
    first_ts REAL NOT NULL,
    last_ts  REAL NOT NULL,
    uses     INTEGER NOT NULL DEFAULT 0,
    author   TEXT
);
CREATE TABLE IF NOT EXISTS insn_pattern_hit (
    pattern  TEXT NOT NULL,
    scope    TEXT NOT NULL,
    unit     TEXT NOT NULL,
    matches  INTEGER NOT NULL DEFAULT 0,
    first_ts REAL NOT NULL,
    last_ts  REAL NOT NULL,
    PRIMARY KEY (pattern, scope, unit)
);
CREATE INDEX IF NOT EXISTS insn_pattern_hit_unit ON insn_pattern_hit(unit);
-- ---------------------------------------------------------------------------
-- The monkey factory's own record.  None of these tables is read by the
-- candidate factory: the two sides learn from each other only through the
-- shared evidence tables (candidate, w_cand_src, body_measure, finding_unit,
-- permute_*) and through the narrow `candidate.stale` re-open signal.
-- ---------------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS monkey_run (
    id       INTEGER PRIMARY KEY AUTOINCREMENT,
    ts       REAL NOT NULL,
    finished REAL,
    seed     INTEGER,
    targets  TEXT NOT NULL DEFAULT 'engine',
    units    INTEGER NOT NULL DEFAULT 0,
    attempts INTEGER NOT NULL DEFAULT 0,
    improved INTEGER NOT NULL DEFAULT 0,
    exact    INTEGER NOT NULL DEFAULT 0,
    compiles INTEGER NOT NULL DEFAULT 0,
    seconds  REAL NOT NULL DEFAULT 0,
    pid      INTEGER,
    status   TEXT NOT NULL DEFAULT 'running',
    note     TEXT
);
CREATE INDEX IF NOT EXISTS monkey_run_ts ON monkey_run(ts DESC);
-- One row per (unit, parent, mutation).  `accepted` is the monkey's own
-- measurement; `adopted` is set only when the independent factory later
-- selects the same body hash as its best candidate.
CREATE TABLE IF NOT EXISTS monkey_result (
    id                INTEGER PRIMARY KEY AUTOINCREMENT,
    run_id            INTEGER,
    ts                REAL NOT NULL,
    unit              TEXT NOT NULL,
    parent_sha        TEXT NOT NULL DEFAULT '',
    child_sha         TEXT NOT NULL DEFAULT '',
    mutation_hash     TEXT NOT NULL DEFAULT '',
    parent_tuple      TEXT NOT NULL DEFAULT '[]',
    child_tuple       TEXT NOT NULL DEFAULT '[]',
    parent_installable INTEGER NOT NULL DEFAULT 0,
    child_installable  INTEGER NOT NULL DEFAULT 0,
    accepted          INTEGER NOT NULL DEFAULT 0,
    adopted           INTEGER NOT NULL DEFAULT 0,
    adopted_ts        REAL,
    superseded        INTEGER NOT NULL DEFAULT 0,
    operator          TEXT NOT NULL DEFAULT '',
    scope             TEXT NOT NULL DEFAULT '',
    mutation          TEXT NOT NULL DEFAULT '{}',
    seed              INTEGER,
    src_path          TEXT,
    compiler          TEXT,
    flags             TEXT,
    post              TEXT,
    cost_s            REAL NOT NULL DEFAULT 0,
    reason            TEXT,
    UNIQUE(unit, parent_sha, mutation_hash)
);
CREATE INDEX IF NOT EXISTS monkey_result_unit ON monkey_result(unit, ts DESC);
CREATE INDEX IF NOT EXISTS monkey_result_adopted ON monkey_result(adopted, ts DESC);
CREATE INDEX IF NOT EXISTS monkey_result_sha ON monkey_result(child_sha);
-- The persistent work queue, so a restarted monkey continues instead of
-- re-deriving the same parents.  `parent_sha` is reset when the factory
-- publishes a different best body.
CREATE TABLE IF NOT EXISTS monkey_queue (
    unit       TEXT PRIMARY KEY,
    module     TEXT NOT NULL DEFAULT '',
    parent_sha TEXT NOT NULL DEFAULT '',
    priority   REAL NOT NULL DEFAULT 0,
    reason     TEXT NOT NULL DEFAULT '',
    attempts   INTEGER NOT NULL DEFAULT 0,
    improvements INTEGER NOT NULL DEFAULT 0,
    state      TEXT NOT NULL DEFAULT 'open',
    last_ts    REAL,
    next_ts    REAL
);
CREATE INDEX IF NOT EXISTS monkey_queue_open ON monkey_queue(state, priority DESC);
-- Measured operator yield.  `operator` is a seeded permute strategy name or a
-- monkey-local name; `scope` is the module or residual class it was measured
-- in.  `adopted` is the delayed reward from monkey_reconcile.
CREATE TABLE IF NOT EXISTS monkey_operator_effect (
    operator   TEXT NOT NULL,
    scope      TEXT NOT NULL DEFAULT '',
    tries      INTEGER NOT NULL DEFAULT 0,
    improved   INTEGER NOT NULL DEFAULT 0,
    exact      INTEGER NOT NULL DEFAULT 0,
    adopted    INTEGER NOT NULL DEFAULT 0,
    mean_delta REAL NOT NULL DEFAULT 0,
    total_delta REAL NOT NULL DEFAULT 0,
    last_ts    REAL,
    PRIMARY KEY (operator, scope)
);
CREATE TABLE IF NOT EXISTS monkey_heartbeat (
    ts      REAL NOT NULL,
    phase   TEXT NOT NULL,
    run_id  INTEGER,
    pid     INTEGER,
    note    TEXT
);
CREATE INDEX IF NOT EXISTS monkey_heartbeat_ts ON monkey_heartbeat(ts DESC);
-- DEFECT #1109: monkey_case used to live here and was never written or read in 35,275
-- monkey runs - per-case results go to monkey_result (unit + mutation_hash + parent/child
-- sha), which is what the analysis tools query. A dead table costs a write-lock no-op at
-- every schema init and advertises a case log that does not exist, so it is not recreated.
-- Live instrumentation for factory_watch: one upsert row per unit that a factory
-- worker is currently on.  READ-ONLY from the watcher; written at stage boundaries.
CREATE TABLE IF NOT EXISTS factory_activity (
    ts             REAL NOT NULL,
    pid            INTEGER,
    wave           TEXT NOT NULL DEFAULT '',
    module         TEXT NOT NULL DEFAULT '',
    unit           TEXT NOT NULL,
    stage          TEXT NOT NULL DEFAULT '',
    strategy       TEXT NOT NULL DEFAULT '',
    body_path      TEXT,
    body_sha       TEXT,
    size_equal     INTEGER NOT NULL DEFAULT 0,
    multiset_equal INTEGER NOT NULL DEFAULT 0,
    seq_exact      REAL,
    folded_exact   REAL,
    detail         TEXT,
    PRIMARY KEY (wave, unit)
);
CREATE INDEX IF NOT EXISTS factory_activity_ts ON factory_activity(ts DESC);
CREATE TABLE IF NOT EXISTS monkey_progress (
    ts        REAL NOT NULL,
    run_id    INTEGER,
    pid       INTEGER,
    unit      TEXT NOT NULL,
    stage     TEXT NOT NULL DEFAULT '',
    operator  TEXT NOT NULL DEFAULT '',
    parent_sha TEXT,
    child_sha TEXT,
    body_path TEXT,
    tuple     TEXT NOT NULL DEFAULT '[]',
    detail    TEXT,
    PRIMARY KEY (run_id, unit)
);
CREATE INDEX IF NOT EXISTS monkey_progress_ts ON monkey_progress(ts DESC);
CREATE INDEX IF NOT EXISTS candidate_ts ON candidate(ts DESC);
CREATE INDEX IF NOT EXISTS candidate_try_ts ON candidate_try(ts DESC);
-- The single definition of "best body per unit" shared by the monkey, reports
-- and reconcile.  It prefers a real body over an asm transcript, then the
-- project progress tuple, then the newest measurement.  It is a read-only view;
-- the candidate factory does not have to use it.
CREATE VIEW IF NOT EXISTS best_candidate AS
SELECT * FROM (
    SELECT c.*,
           ROW_NUMBER() OVER (
               PARTITION BY c.unit
               ORDER BY COALESCE(c.asm_block, 0) ASC,
                        c.size_equal DESC,
                        c.multiset_equal DESC,
                        COALESCE(c.seq_exact, -1) DESC,
                        COALESCE(c.folded_exact, -1) DESC,
                        c.ts DESC
           ) AS rn
    FROM candidate c
) WHERE rn = 1;
"""


def connect() -> sqlite3.Connection:
    DB_PATH.parent.mkdir(parents=True, exist_ok=True)
    conn = sqlite3.connect(DB_PATH, timeout=120)
    conn.row_factory = sqlite3.Row
    # busy_timeout first: `PRAGMA journal_mode=WAL` needs a lock to *switch* the journal, and
    # asking for it on every connection made each of them contend with the writers - the
    # preflight's four scoring threads reported "database is locked" while no other process
    # held a lock on the file, because the pragma itself was the lock request. Only ask when
    # the database is not already in WAL mode.
    conn.execute("PRAGMA busy_timeout=120000")
    # WAL + NORMAL is the standard durability choice: FULL fsyncs on every commit, and with a
    # factory pass (6 workers), five lanes and the MCP server all writing, those fsyncs are
    # what turns contention into multi-second stalls. NORMAL keeps the WAL consistent.
    try:
        conn.execute("PRAGMA synchronous=NORMAL")
    except sqlite3.Error:
        pass
    mode = conn.execute("PRAGMA journal_mode").fetchone()[0]
    if str(mode).lower() != "wal":
        conn.execute("PRAGMA journal_mode=WAL")
    # Cap the write-ahead log.  WAL never shrinks below its high-water mark on its own, so
    # after a VACUUM (which writes the whole database through the WAL) the -wal file sat at
    # 7.4 GB next to a 7.7 GB database.  journal_size_limit makes the first checkpoint past
    # this size truncate the file instead of reusing an ever-growing one.  The cap is per
    # connection and only matters for connections that checkpoint, but setting it everywhere
    # is cheap and means no future connection can leave the WAL unbounded.
    try:
        conn.execute("PRAGMA journal_size_limit=268435456")  # 256 MB
    except sqlite3.Error:
        pass
    # A connection must be USABLE. `init` only builds a fresh database, and only
    # `monkey_factory.connect`/`db.open` called it - so a handler that opened a brand-new file
    # through `db.connect()` (a swapped DB_PATH in a test, or a deleted temp file) got "no such
    # table: lane_claim" instead of a schema (the monkey battery failed four checks this way
    # while the factory was running). One set lookup on the hot path, and the schema is there.
    if str(DB_PATH) not in _SCHEMA_READY:
        init(conn)
        ensure_schema(conn)
    return conn


def wal_checkpoint(truncate: bool = True, timeout_ms: int = 2000) -> dict:
    """Best-effort WAL checkpoint. A TRUNCATE returns busy and changes nothing if a writer
    or reader is active, so this is safe to call against a live factory; it never blocks
    longer than `timeout_ms` and never corrupts anything. Run it when the database is idle
    to shrink the -wal file after it has grown (e.g. post-VACUUM)."""
    conn = sqlite3.connect(DB_PATH, timeout=max(0.1, timeout_ms / 1000))
    try:
        conn.execute(f"PRAGMA busy_timeout={int(timeout_ms)}")
        conn.execute("PRAGMA journal_size_limit=268435456")
        mode = "TRUNCATE" if truncate else "PASSIVE"
        busy, log, done = conn.execute(f"PRAGMA wal_checkpoint({mode})").fetchone()
        return {"mode": mode, "busy": busy, "wal_frames": log, "checkpointed": done,
                "truncated": bool(truncate and not busy)}
    finally:
        conn.close()


_SCHEMA_READY: set[str] = set()


def init(conn: sqlite3.Connection) -> None:
    """Create the schema once per process; `executescript` is a write transaction.

    Calling it on every connection made every measurement a writer, so four preflight threads
    and the waves queued behind each other for a schema that already existed.
    """
    key = str(DB_PATH)
    if key in _SCHEMA_READY:
        return
    have = conn.execute("SELECT count(*) FROM sqlite_master WHERE type='table'").fetchone()[0]
    if have == 0:
        conn.executescript(SCHEMA)
        conn.commit()
    _SCHEMA_READY.add(key)


# DEFECT #1130: ensure_schema ran `executescript(_EXTRA_SCHEMA)` + the ALTER/index loops on
# EVERY connection, i.e. a write transaction per connect, in every process (factory, lanes,
# MCP server). Under contention the script could also be observed half-applied and sqlite
# reported a syntax error for text that was fine. The schema is a fixed artefact: stamp the
# database with the generation that produced it and skip the whole block when it matches.
# The generation is DERIVED from the DDL (see _schema_generation below), not hand-written.


_SENTINEL_TABLES = ("candidate", "tool_defect", "lane_claim", "finding_unit",
                    "schema_meta")


def _schema_is_current(conn: sqlite3.Connection) -> bool:
    """The stamp matches AND the objects the stamp promises are still there.

    A stamp alone is not evidence: the monkey self-test (and any wave that copies the database
    and drops tables) keeps the stamp while removing tables it wants rebuilt, so trusting it
    alone answered "no such table: smart_loop_unit_state" to eleven checks. The sentinels are
    tables `_EXTRA_SCHEMA` creates; a missing one means the database was mutated and the DDL
    must run again.
    """
    try:
        row = conn.execute(
            "SELECT value FROM schema_meta WHERE key='generation'").fetchone()
    except sqlite3.OperationalError:
        return False
    if not row or str(row[0]) != _SCHEMA_GENERATION:
        return False
    try:
        have = {r[0] for r in conn.execute(
            "SELECT name FROM sqlite_master WHERE type='table'")}
    except sqlite3.OperationalError:
        return False
    return all(t in have for t in _SENTINEL_TABLES)


def _stamp_schema(conn: sqlite3.Connection) -> None:
    conn.execute("CREATE TABLE IF NOT EXISTS schema_meta ("
                 "key TEXT PRIMARY KEY, value TEXT NOT NULL)")
    conn.execute("INSERT OR REPLACE INTO schema_meta(key, value) VALUES('generation', ?)",
                 (_SCHEMA_GENERATION,))
    conn.commit()


def _ensure_companion_schemas(conn: sqlite3.Connection) -> None:
    """Create tables owned by a MODULE rather than by `_EXTRA_SCHEMA`.

    `loop_state.SCHEMA` owns smart_loop_unit_state/smart_loop_run and is applied by that module
    when the factory opens it - so a disposable database (the monkey self-test, a wave's copied
    DB, a fresh checkout that has never run the factory) has no such table and eleven checks die
    with "no such table: smart_loop_unit_state". One read on the hot path, a create only when
    the table is genuinely absent.
    """
    try:
        have = conn.execute("SELECT 1 FROM sqlite_master WHERE type='table' "
                            "AND name='smart_loop_unit_state'").fetchone()
        if have:
            return
        import loop_state  # noqa: PLC0415 - optional: a tree without the factory still opens
        loop_state.ensure(conn)
    except Exception:  # noqa: BLE001 - a missing companion module is not a reason to fail
        return


# Columns added after a table already exists.  `CREATE TABLE IF NOT EXISTS` never adds
# one, so they live here and are applied by ALTER; a wave recorded before the column
# existed would otherwise keep failing its insert.
#
# WHY THIS IS MODULE LEVEL AND THE GENERATION IS DERIVED: the generation used to be a
# hand-written constant with the comment "bump it whenever the `added` columns change".
# That contract was broken the first time it mattered - `chain_memo_hits` was added here
# and the database kept its old stamp, so ensure_schema returned early and the column was
# never created (every writer failed with "no such column" until the ALTER ran by hand).
# The stamp is now a hash of the DDL and this dict, so adding a column is the whole change.
_ADDED_COLUMNS = {
    "unit": {"text_addr": "INTEGER"},
    "candidate": {"tu_members": "INTEGER NOT NULL DEFAULT 0",
                  "tu_ready": "INTEGER NOT NULL DEFAULT 0",
                  "asm_block": "INTEGER NOT NULL DEFAULT 0",
                  "stale": "INTEGER NOT NULL DEFAULT 0",
                  "inputs_epoch": "REAL NOT NULL DEFAULT 0"},
    "candidate_frontier": {"tu_members": "INTEGER NOT NULL DEFAULT 0",
                           "tu_ready": "INTEGER NOT NULL DEFAULT 0",
                           "stale": "INTEGER NOT NULL DEFAULT 0"},
    "candidate_try": {"epoch": "TEXT NOT NULL DEFAULT ''"},
    "candidate_wave": {"new_installable": "INTEGER NOT NULL DEFAULT 0",
                       "memo_hits": "INTEGER NOT NULL DEFAULT 0",
                       "skipped_repeat": "INTEGER NOT NULL DEFAULT 0",
                       "chain_memo_hits": "INTEGER NOT NULL DEFAULT 0",
                       "cache_hits": "INTEGER NOT NULL DEFAULT 0"},
    # Which pool a tool runs on. Declared in the manifest, recorded here so the
    # inventory explains why a call queued (a db-lane tool must never wait on a
    # compile) instead of leaving it to be inferred from a side effect.
    "mcp_tool": {"lane": "TEXT"},
    "insn_corpus": {"name": "TEXT NOT NULL DEFAULT ''"},
    "insn_index_state": {"version": "TEXT NOT NULL DEFAULT ''"},
    "mcp_call": {"unit": "TEXT", "body_sha": "TEXT", "objective": "TEXT",
                 "verdict": "INTEGER"},
}


# DEFECT #1908: partial covering indexes that keep the factory's per-pass source
# reachability check index-only.  They must be part of the stamped generation: an
# ensure_schema() that early-returns on an old stamp would leave a live project.db
# without them and selection would keep fetching 449,201 src rows (140.607 s).
HOT_PARTIAL_INDEXES = (
    ("w_cand_src", "idx_src_unit_sha_nonempty",
     "CREATE INDEX IF NOT EXISTS idx_src_unit_sha_nonempty "
     "ON w_cand_src(unit, sha1) WHERE src IS NOT NULL AND src<>''"),
    ("candidate", "idx_cand_unit_sha_path",
     "CREATE INDEX IF NOT EXISTS idx_cand_unit_sha_path "
     "ON candidate(unit, sha1) WHERE built=1 AND asm_block=0 "
     "  AND path IS NOT NULL AND path<>''"),
    # DEFECT #1912: selection must not rank an unchained body whose corpus chain has
    # already been run.  candidate_try has 3.6M rows but only ~1k corpus-chain rows; the
    # partial index keeps the NOT EXISTS probe indexed instead of scanning the unit's
    # entire try history for every measured body.
    ("candidate_try", "idx_ct_post_corpus",
     "CREATE INDEX IF NOT EXISTS idx_ct_post_corpus "
     "ON candidate_try(unit, strategy) WHERE stage='post'"),
)

# DEFECT #2259: the `best_candidate` view's window ORDER BY had no index behind it, so
# SQLite paid `USE TEMP B-TREE FOR LAST 6 TERMS OF ORDER BY` on EVERY read - once per unit
# in a selection loop.  The index expressions are the view's ORDER BY expressions, in
# order, so the window can stream instead of sorting; the one-row lookup becomes an index
# search and the whole-view scans (reports, probes) stop sorting 2,243 partitions.
# MEASURED (auto249_161932): `_piece_corpus_seed_order` spent 20 of the pass's 22 selection
# minutes in that loop (py-spy: candidate_factory.py:2302 -> the view query).  On a 40x250
# synthetic replica the per-unit query went 4.0 ms -> 0.0 ms and the plan lost the temp
# b-tree.  It is in the stamped generation for the #1908 reason: an `ensure_schema()` that
# early-returns on an old stamp would leave the live DB sorting forever.
HOT_RANK_INDEXES = (
    ("candidate", "candidate_rank",
     ("unit", "asm_block", "size_equal", "multiset_equal", "seq_exact",
      "folded_exact", "ts"),
     "CREATE INDEX IF NOT EXISTS candidate_rank ON candidate("
     "unit, COALESCE(asm_block,0), size_equal DESC, multiset_equal DESC, "
     "COALESCE(seq_exact,-1) DESC, COALESCE(folded_exact,-1) DESC, ts DESC)"),
)


# DEFECT #2265 (auto250_191035): the five stagnation/repeat gates each read the LAST
# `streak` rows of EVERY unit with `FROM candidate WHERE ts IS NOT NULL ORDER BY unit,
# ts DESC`.  At 135,940 rows over a 20 GB table the planner picked `candidate_unit` and then
# fetched each row, so one selection read 21 GB from disk and a `--limit 50` pass spent
# 42 minutes in `stagnant_close_units` before touching a unit.  Those gates need only nine
# narrow columns; this covering index answers them in index order, so the scan never visits
# a row page and never sorts.  The wave/score fields after `ts` are payload, not order.
HOT_SCAN_INDEXES = (
    ("candidate", "candidate_streak_scan",
     ("unit", "ts", "wave", "seq_exact", "size_equal", "multiset_equal",
      "folded_exact", "sha1", "installable"),
     "CREATE INDEX IF NOT EXISTS candidate_streak_scan ON candidate("
     "unit, ts DESC, wave, seq_exact, size_equal, multiset_equal, folded_exact, "
     "sha1, installable)"),
)


def _schema_payload() -> str:
    """Everything whose change must force a re-stamp of an existing project.db."""
    return repr((_EXTRA_SCHEMA, _ADDED_COLUMNS, HOT_PARTIAL_INDEXES, HOT_RANK_INDEXES,
                 HOT_SCAN_INDEXES))


def _schema_generation() -> str:
    import hashlib  # noqa: PLC0415
    return hashlib.sha1(_schema_payload().encode()).hexdigest()[:16]


_SCHEMA_GENERATION = _schema_generation()


def _ensure_hot_partial_indexes(conn: sqlite3.Connection) -> None:
    """DEFECT #1908: make the factory's source-reachability EXISTS probes index-only.

    select_units() proves every ranked unchained body has source text via EXISTS on
    (unit, sha1).  Without these partial covering indexes SQLite fetched src and path for
    all 9,563 unchained bodies: 79.254 s on project.db under a live lane (140.607 s for a
    full w_cand_src scan).  The predicates are spelled exactly as candidate_factory.py
    uses them so SQLite can answer from the index alone.

    DEFECT #2259: the same stamped DDL carries `HOT_RANK_INDEXES` - the index behind the
    `best_candidate` window ORDER BY.  It is not partial, but it has the same contract:
    a live DB that keeps an old stamp would keep sorting every unit's candidate rows.
    Unlike a partial index it names columns a reduced test fixture may not declare, so it
    is built only when the table exposes all of them; `test_best_candidate_rank_index`
    builds the real `candidate` shape and proves the live schema gets the index.

    DEFECT #2265: `HOT_SCAN_INDEXES` is the same contract for the full-table streak scans
    (`stagnant_close_units` and the three gates beside it).  Without it a selection pays a
    row-page fetch for every candidate row and re-reads tens of GB per pass.
    """
    for table, name, ddl in HOT_PARTIAL_INDEXES:
        have = conn.execute("SELECT 1 FROM sqlite_master WHERE type='table' AND name=?",
                            (table,)).fetchone()
        if have:
            conn.execute(ddl)
    for table, name, columns, ddl in HOT_RANK_INDEXES + HOT_SCAN_INDEXES:
        have = conn.execute("SELECT 1 FROM sqlite_master WHERE type='table' AND name=?",
                            (table,)).fetchone()
        if not have:
            continue
        present = {r[1] for r in conn.execute(f"PRAGMA table_info({table})")}
        if set(columns) <= present:
            conn.execute(ddl)


def ensure_schema(conn: sqlite3.Connection) -> None:
    """Apply additions to an EXISTING database (the old init only builds a fresh one).

    `init` deliberately skips executescript when any table exists, so a schema
    added after the tree was built never reaches `scratch/data/project.db`.  The
    candidate factory's tables are the first to need this; the test is the one
    marker table, and the script is idempotent (`IF NOT EXISTS`).

    A database already stamped with `_SCHEMA_GENERATION` returns immediately: the DDL is a
    fixed artefact and re-applying it on every connect is a write lock the whole tree pays
    (defect #1130).
    """
    _ensure_companion_schemas(conn)
    if _schema_is_current(conn):
        return
    names = ("candidate", "candidate_try", "candidate_frontier", "candidate_wave")
    have = conn.execute(
        "SELECT COUNT(*) FROM sqlite_master WHERE type='table' AND name IN (?,?,?,?)",
        names).fetchone()[0]
    if have < len(names):
        # A partially applied earlier schema can leave the old index name behind;
        # SQLite shares the namespace between indexes and tables, so it has to go.
        conn.execute("DROP INDEX IF EXISTS candidate_wave")
        conn.executescript(SCHEMA)
        conn.commit()
    conn.executescript(_EXTRA_SCHEMA)
    conn.commit()
    # Columns added after a table already exists.  `CREATE TABLE IF NOT EXISTS`
    # never adds one, so a wave recorded before the column existed would keep
    # failing the insert.  ALTER is kept here, next to the schema it mirrors.
    added = _ADDED_COLUMNS
    for table, cols in added.items():
        present = {r[1] for r in conn.execute(f"PRAGMA table_info({table})")}
        for column, decl in cols.items():
            if column not in present:
                conn.execute(f"ALTER TABLE {table} ADD COLUMN {column} {decl}")
    conn.commit()
    # Hot-path indexes for the live dashboard and factory readers.  Some tables
    # (body_measure) are created lazily by their writer, so they must be guarded.
    for table, name, cols in (
            ("body_measure", "body_measure_ts", "ts"),
            ("body_measure", "body_measure_unit_ts", "unit, ts"),
            # DEFECT #1903: select_units ranks saturated units by the unchained measured
            # bodies they own.  That predicate starts on `post` and used to walk the whole
            # 41 GB body_measure table through body_measure_unit_ts (SIGKILL after 40 s under
            # a concurrent lane's I/O).  This covering index turns it into two indexed
            # searches on (post, size_cand) and leaves 300,606 rows to DISTINCT.
            ("body_measure", "idx_bm_post_size", "post, size_cand, size_retail, unit"),
            ("candidate", "candidate_unit_ts", "unit, ts"),
            ("candidate", "candidate_unit_sha", "unit, sha1"),
            ("candidate_try", "candidate_try_unit_ts", "unit, ts"),
            ("finding_unit", "finding_unit_ts", "ts"),
            ("finding_unit", "finding_unit_unit_ts", "module, unit, ts"),
            ("integration", "integration_ts", "ts"),
            ("progress", "progress_ts", "ts"),
            ("lane_claim", "lane_claim_expires", "expires_at")):
        have = conn.execute("SELECT 1 FROM sqlite_master WHERE type='table' AND name=?",
                            (table,)).fetchone()
        if have:
            conn.execute(f"CREATE INDEX IF NOT EXISTS {name} ON {table}({cols})")
    _ensure_hot_partial_indexes(conn)
    conn.commit()
    _stamp_schema(conn)



SYMBOL_RE = re.compile(
    r"^(?P<name>\S+)\s*=\s*(?:\.(?P<section>\w+))?:(?P<addr>0x[0-9A-Fa-f]+);"
    r"\s*//\s*(?P<attrs>.*)$"
)


def parse_symbols(module: str) -> dict[str, dict]:
    """name -> {addr, size, kind} from the module's symbols.txt."""
    path = ROOT / "config" / "GF7E01" / ("symbols.txt" if module == "main"
                                         else f"{module}/symbols.txt")
    out: dict[str, dict] = {}
    if not path.is_file():
        return out
    for line in path.read_text().splitlines():
        m = SYMBOL_RE.match(line.strip())
        if not m:
            continue
        attrs = m.group("attrs")
        kind = "Function" if "type:function" in attrs else "Object"
        sm = re.search(r"size:0x([0-9A-Fa-f]+)", attrs)
        out[m.group("name")] = {
            "module": module,
            "address": int(m.group("addr"), 16),
            "size": int(sm.group(1), 16) if sm else 0,
            "kind": kind,
        }
    return out


def parse_asm_units() -> dict[tuple[str, str], tuple[str, list[str]]]:
    """(module, asm stem) -> (module, [function names]) using the .fn directives."""
    out: dict[tuple[str, str], tuple[str, list[str]]] = {}
    base = ROOT / "build" / "GF7E01"
    for path in sorted(base.glob("asm/*.s")) + sorted(base.glob("*/asm/*.s")):
        module = "main" if path.parent.parent.name == "GF7E01" else path.parent.parent.name
        funcs = []
        for line in path.read_text(errors="replace").splitlines():
            if line.startswith(".fn "):
                funcs.append(line[4:].split(",")[0].strip())
        out[(module, path.stem)] = (module, funcs)
    return out


def unit_key(module: str | None, name: str) -> str:
    """The canonical `module:name` key for a unit.

    `unit` is `(module, name)`; about sixty verdict tables store the string form and
    `reloclass`, `asm_triage` and `jt_class` mix `m0:fn_4_1FC0` and the bare `fn_14_33E4`
    in the same column. A bare stem is qualified with the row's own module (default main),
    never guessed from the name: two modules can share a stem.
    """
    module = module or "main"
    if ":" in name:
        m, _, n = name.rpartition(":")
        return f"{m or 'main'}:{n}"
    return f"{module}:{name}"


def split_unit_key(key: str) -> tuple[str, str]:
    """`module:name` -> (module, name); a bare stem is main's."""
    module, _, name = key.rpartition(":")
    if not name:
        return "main", key
    return module or "main", name


def normalise_unit_key(value: str, module: str | None = None) -> str:
    """One spelling for a key read from a column: prefixed stays, bare is qualified."""
    return unit_key(module, value)


# A view, not a rewrite: the tables are written by many tools and a destructive backfill
# would have to be repeated for every writer. `v_<table>.unit_key` is the joinable column.
UNIT_KEY_VIEWS = ("reloclass", "asm_triage", "jt_class")


def install_unit_key_views(conn: sqlite3.Connection) -> None:
    """Create the normalising views; idempotent and non-destructive."""
    for table in UNIT_KEY_VIEWS:
        exists = conn.execute("SELECT count(*) FROM sqlite_master WHERE type='table' AND name=?",
                              (table,)).fetchone()[0]
        if not exists:
            continue
        conn.execute(
            f'CREATE VIEW IF NOT EXISTS v_{table} AS SELECT *, '
            f"CASE WHEN instr(unit, ':') > 0 THEN unit "
            f"ELSE COALESCE(NULLIF(module, ''), 'main') || ':' || unit END AS unit_key "
            f"FROM {table}")
    conn.commit()


UNIT_UPSERT = (
    "INSERT INTO unit(name, module, kind, text_size, data_size, functions, "
    "status, match_pct, c_path) VALUES (?,?,?,?,?,?,?,?,?) "
    "ON CONFLICT(module, name) DO UPDATE SET "
    "kind=excluded.kind, text_size=excluded.text_size, "
    "data_size=excluded.data_size, functions=excluded.functions, "
    "status=CASE WHEN excluded.status='matched' THEN 'matched' "
    "WHEN unit.status='needs-tu' THEN 'needs-tu' ELSE 'asm' END, "
    "match_pct=CASE WHEN excluded.status='matched' THEN 100 "
    "WHEN unit.status='needs-tu' THEN unit.match_pct ELSE 0 END, "
    # A unit that loses its source must lose its path. `COALESCE(excluded.c_path,
    # unit.c_path)` kept the old one, and 155 rows with status != 'matched' pointed at
    # files that do not exist - a consumer could not trust the column at all.
    "c_path=excluded.c_path"
)


def sync(conn: sqlite3.Connection) -> None:
    if not BUILD_CONFIG.is_file():
        sys.exit(f"missing {BUILD_CONFIG}; run dtk dol split first")
    data = json.loads(BUILD_CONFIG.read_text())
    seen: set[tuple[str, str]] = set()
    # Every row is built in memory FIRST and the write is one short transaction at the end.
    # The old shape opened a write transaction with `DELETE FROM function` before the parse
    # loops, so this sync held the write lock for its whole duration (parsing, on 7,276 units
    # and 33k functions, is tens of seconds). With the factory, five lanes and the MCP server
    # writing the same database, that made every concurrent writer wait behind it - and the
    # drain's own sync then failed after 120 s with "database is locked" (measured: 18:09 on
    # factory_land_14, leaving the just-installed unit marked `asm` and its manifest pending,
    # so a successful install reported ok:false).
    fn_rows: list[tuple] = []
    unit_rows: list[tuple] = []

    symbols = {"main": parse_symbols("main")}
    modules = [("main", data)] + [(m["name"], m) for m in data["modules"]]
    for name, module in modules[1:]:
        symbols[name] = parse_symbols(name)

    # `unit.text_size` is the denominator of the one measure the project steers by, so it is
    # read from the retail split object - the exact bytes the build compares against - not
    # summed from symbol-table sizes. The symbol sum is kept only as a fallback for a unit
    # that has no object. Measured drift when it was the primary source: 152 units at
    # text_size 0 (including twelve just-installed ones) and 61 more off by up to 616 B,
    # which put the scoreboard 0.09 pts below the build for the identical unit set.
    import unit_size  # noqa: PLC0415 - keeps db.py's import surface stdlib-only at load

    obj_sizes = unit_size.sizes(
        conn, [(name, unit["name"]) for name, module in modules for unit in module["units"]])

    unit_funcs = parse_asm_units()
    for module_name, module in modules:
        for unit in module["units"]:
            funcs = unit_funcs.get((module_name, unit["name"]), (module_name, []))[1]
            text_size = data_size = 0
            for fname in funcs:
                info = symbols[module_name].get(fname)
                size = info["size"] if info else 0
                text_size += size
                fn_rows.append(
                    (module_name, unit["name"], fname,
                     info["address"] if info else 0, size,
                     info["kind"] if info else "Function"),
                )
            seen.add((module_name, unit["name"]))
            text_size = obj_sizes.get((module_name, unit["name"]), text_size)
            # A REL module keeps its sources in its own directory
            # (src/GF7E01/m4/fn_8_16C.c); the executable's live in src/GF7E01.
            src_dirs = [ROOT / "src" / "GF7E01"]
            if module_name != "main":
                src_dirs.insert(0, ROOT / "src" / "GF7E01" / module_name)
            src = None
            for d in src_dirs:
                for ext in (".c", ".cp", ".s"):
                    cand = d / (unit["name"] + ext)
                    if cand.is_file():
                        src = cand
                        break
                if src:
                    break
            # A `.s` source counts ONLY when provenance is proven: an asm body the original
            # developers did not write is not a match, however well it links. The test is the
            # evidence (assembled object, assembler-only relocation/instruction, vendor asm),
            # not the curated allow-list, which is a record and can be stale or wrong.
            if src is not None and src.suffix == ".s":
                try:
                    import asm_provenance as _AP  # noqa: PLC0415
                    if not _AP.provenance(f"{module_name}:{unit['name']}")["proven"]:
                        src = None
                except Exception:  # noqa: BLE001 - never mis-count on a check failure
                    src = None
            matched = 1 if src else 0
            unit_rows.append(
                (unit["name"], module_name, "code" if unit["code_size"] else "data",
                 text_size, unit["data_size"], len(funcs),
                 "matched" if matched else "asm", 100.0 if matched else 0.0,
                 str(src.relative_to(ROOT)) if matched else None),
            )
    # One short write transaction. BEGIN IMMEDIATE takes the write lock up front, so the wait
    # happens here (with the connection's 120 s busy timeout) instead of mid-way through a
    # half-written table, and a rollback leaves the previous sync intact rather than an empty
    # `function` table.
    if conn.in_transaction:
        conn.commit()
    conn.execute("BEGIN IMMEDIATE")
    try:
        conn.execute("DELETE FROM function")
        conn.executemany(
            "INSERT OR REPLACE INTO function(module, unit, name, address, size, kind) "
            "VALUES (?,?,?,?,?,?)", fn_rows)
        conn.executemany(UNIT_UPSERT, unit_rows)
        stale = [(r["module"], r["name"]) for r in conn.execute("SELECT module,name FROM unit")]
        for module, name in stale:
            if (module, name) not in seen:
                conn.execute("DELETE FROM unit WHERE module=? AND name=?", (module, name))
        install_unit_key_views(conn)
        conn.commit()
    except BaseException:
        conn.rollback()
        raise
    units = conn.execute("SELECT COUNT(*) FROM unit").fetchone()[0]
    funcs = conn.execute("SELECT COUNT(*) FROM function").fetchone()[0]
    print(f"synced {units} units, {funcs} functions")


def summary(conn: sqlite3.Connection) -> dict:
    """Split-wide counts as data; `status` is the printing wrapper around it."""
    rows = conn.execute(
        "SELECT module, COUNT(*) n, COALESCE(SUM(text_size),0) text_bytes, "
        "COALESCE(SUM(data_size),0) data_bytes, COALESCE(SUM(functions),0) funcs, "
        "COALESCE(SUM(CASE WHEN status='matched' THEN 1 ELSE 0 END),0) matched_units "
        "FROM unit GROUP BY module ORDER BY text_bytes DESC"
    ).fetchall()
    total_text = sum(r["text_bytes"] for r in rows)
    matched_text = conn.execute(
        "SELECT COALESCE(SUM(text_size),0) FROM unit WHERE status='matched'"
    ).fetchone()[0]
    return {
        "units": conn.execute("SELECT COUNT(*) FROM unit").fetchone()[0],
        "functions": sum(r["funcs"] for r in rows),
        "total_text": total_text,
        "matched_text": matched_text,
        "matched_pct": 100.0 * matched_text / total_text if total_text else 0.0,
        "total_data": sum(r["data_bytes"] for r in rows),
        "by_module": [
            {"module": r["module"], "units": r["n"], "functions": r["funcs"],
             "text_bytes": r["text_bytes"], "data_bytes": r["data_bytes"],
             "matched_units": r["matched_units"]}
            for r in rows
        ],
    }


def status(conn: sqlite3.Connection) -> None:
    s = summary(conn)
    print(f"modules: {len(s['by_module'])}  units: {s['units']}  "
          f"functions: {s['functions']}  text: {s['total_text']} bytes")
    print(f"matched text: {s['matched_text']} / {s['total_text']} ({s['matched_pct']:.2f}%)")
    print(f"{'module':8s} {'units':>6s} {'matched':>7s} {'funcs':>6s} {'text':>9s}")
    for r in s["by_module"]:
        print(f"{r['module']:8s} {r['units']:6d} {r['matched_units']:7d} "
              f"{r['functions']:6d} {r['text_bytes']:9d}")


def mcp_sync(conn: sqlite3.Connection) -> None:
    """Manifest -> database. The manifest is versioned; this table is the index."""
    # A column added to the manifest after the table was built (today: `lane`) must exist
    # before this function writes it, or the sync dies with "no such column" on the file
    # it is supposed to keep in step.
    ensure_schema(conn)
    if not MCP_MANIFEST.is_file():
        sys.exit(f"missing {MCP_MANIFEST}")
    data = json.loads(MCP_MANIFEST.read_text())
    now = time.time()
    # Idempotent sync: rewriting every row with a new timestamp made `mcp-sync` a write even
    # when nothing changed, so a read-only check could not be told apart from a change and two
    # callers raced the table for no reason. Compare first; only rewrite the rows that differ.
    # Compare the fields `mcp_check` actually validates, not a subset: the old four-column
    # comparison let a schema-only edit through as "unchanged", so `mcp-sync` reported success
    # while `selftest` failed with "database agrees with the manifest" - a false green in the
    # one command whose job is to make the two agree.
    same_tools = {(r[0], r[1], r[2], r[3], r[4], r[5], r[6]) for r in conn.execute(
        "SELECT name, impl, side_effect, job, schema, description, lane FROM mcp_tool")} == {
        (t["name"], t["impl"], t["side_effect"], 1 if t.get("job") else 0,
         json.dumps(t["inputSchema"], sort_keys=True), t["description"], t.get("lane"))
        for t in data.get("tools", [])}
    same_res = {(r[0], r[1], r[2]) for r in conn.execute(
        "SELECT uri, name, impl FROM mcp_resource")} == {
        (r["uri"], r["name"], r["impl"]) for r in data.get("resources", [])}
    if same_tools and same_res:
        print(f"mcp-sync: unchanged ({len(data.get('tools', []))} tools, "
              f"{len(data.get('resources', []))} resources)")
        return
    conn.execute("DELETE FROM mcp_tool")
    conn.execute("DELETE FROM mcp_resource")
    for tool in data.get("tools", []):
        conn.execute(
            "INSERT INTO mcp_tool(name,impl,side_effect,job,timeout_s,description,schema,lane,ts) "
            "VALUES(?,?,?,?,?,?,?,?,?)",
            (tool["name"], tool["impl"], tool["side_effect"],
             1 if tool.get("job") else 0, tool.get("timeout_s"),
             tool["description"], json.dumps(tool["inputSchema"], sort_keys=True),
             tool.get("lane"), now),
        )
    for res in data.get("resources", []):
        conn.execute(
            "INSERT INTO mcp_resource(uri,name,impl,mime_type,description,ts) "
            "VALUES(?,?,?,?,?,?)",
            (res["uri"], res["name"], res["impl"],
             res.get("mimeType", "text/plain"), res.get("description", ""), now),
        )
    conn.commit()
    print(f"synced {len(data.get('tools', []))} mcp tools, "
          f"{len(data.get('resources', []))} resources")


def mcp_check(conn: sqlite3.Connection) -> int:
    """Manifest, handlers and database must agree; report every drift, not the first."""
    problems: list[str] = []
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import registry  # noqa: PLC0415 - only this command needs the handler imports

    loaded = None
    try:
        loaded = registry.load()
    except registry.RegistryError as exc:
        problems.extend(p.strip() for p in str(exc).split(";") if p.strip())
    rows = {r["name"]: dict(r) for r in conn.execute("SELECT * FROM mcp_tool")}
    if loaded is not None:
        manifest = {t["name"]: t for t in loaded["tools"]}
        for name in sorted(set(manifest) - set(rows)):
            problems.append(f"{name}: in the manifest, not in the database (run mcp-sync)")
        for name in sorted(set(rows) - set(manifest)):
            problems.append(f"{name}: in the database, not in the manifest")
        for name in sorted(set(manifest) & set(rows)):
            if manifest[name]["impl"] != rows[name]["impl"]:
                problems.append(f"{name}: impl drift: db {rows[name]['impl']!r} "
                                f"manifest {manifest[name]['impl']!r}")
            if json.loads(rows[name]["schema"]) != manifest[name]["inputSchema"]:
                problems.append(f"{name}: schema drift")
            if (rows[name].get("lane") or None) != (manifest[name].get("lane") or None):
                problems.append(f"{name}: lane drift: db {rows[name].get('lane')!r} "
                                f"manifest {manifest[name].get('lane')!r}")
    resources = {r["uri"]: dict(r) for r in conn.execute("SELECT * FROM mcp_resource")}
    if loaded is not None:
        manifest_res = {r["uri"]: r for r in loaded["resources"]}
        for uri in sorted(set(manifest_res) - set(resources)):
            problems.append(f"{uri}: in the manifest, not in the database")
        for uri in sorted(set(resources) - set(manifest_res)):
            problems.append(f"{uri}: in the database, not in the manifest")
    for problem in problems:
        print(f"mcp-check: {problem}", file=sys.stderr)
    if not problems:
        print(f"mcp: {len(rows)} tools, {len(resources)} resources; "
              f"manifest, handlers and database agree")
    return 1 if problems else 0


def cmd_units(conn: sqlite3.Connection, args) -> None:
    q = "SELECT * FROM unit"
    params: list = []
    if args.module:
        q += " WHERE module=?"
        params.append(args.module)
    q += " ORDER BY text_size DESC" if args.order == "size" else " ORDER BY name"
    q += f" LIMIT {args.limit}"
    for r in conn.execute(q, params):
        print(f"{r['name']:32s} {r['module']:6s} {r['kind']:5s} "
              f"{r['text_size']:7d} {r['functions']:4d} {r['status']}")


def cmd_funcs(conn: sqlite3.Connection, args) -> None:
    for r in conn.execute(
        "SELECT name, address, size, status, match_pct FROM function WHERE unit=? "
        "ORDER BY address", (args.unit,)
    ):
        print(f"{r['address']:08X} {r['size']:5d} {r['match_pct']:6.2f} "
              f"{r['status']:8s} {r['name']}")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("command")
    ap.add_argument("arg", nargs="?")
    ap.add_argument("--module")
    ap.add_argument("--limit", type=int, default=50)
    ap.add_argument("--order", choices=["name", "size"], default="size")
    ap.add_argument("--kind")
    ap.add_argument("--path")
    ap.add_argument("--version")
    ap.add_argument("--purpose")
    ap.add_argument("--status")
    ap.add_argument("--notes")
    ap.add_argument("--approach")
    ap.add_argument("--tool")
    ap.add_argument("--pct", type=float, default=0.0)
    ap.add_argument("--ok", action="store_true")
    ap.add_argument("--topic")
    ap.add_argument("--claim")
    ap.add_argument("--evidence")
    ap.add_argument("--confidence", default="medium")
    ap.add_argument("--name")
    ap.add_argument("--value", type=float)
    ap.add_argument("--unit")
    args = ap.parse_args(argv)

    conn = connect()
    init(conn)

    if args.command == "init":
        print(f"{DB_PATH} ready")
    elif args.command == "sync":
        sync(conn)
        # A sync is the one moment the record is known fresh, and it runs after every drain.
        # Record a progress reading here or the `progress` table stays empty and the scoreboard
        # can only report "fewer than two progress samples in the window" - which is what
        # happened: 4,489 matched units with no measurable rate.
        try:
            import scoreboard as _SB  # noqa: PLC0415
            _SB.sample(conn, "db sync")
        except Exception as _exc:  # noqa: BLE001 - sync must not fail on a sample
            print(f"progress sample skipped: {_exc}")
        # The reuse index is derived from the same tables, and a drain changes statuses. A
        # stale index answers "installed" for a unit that is open (or the reverse), which is
        # worse than no index. Rebuild here, where the record is known fresh.
        try:
            import reuse as _RE  # noqa: PLC0415
            summary = _RE.build()
            print(f"reuse_index: {summary['units']} units, {summary['open']} open")
        except Exception as _exc:  # noqa: BLE001 - sync must not fail on an index
            print(f"reuse_index not rebuilt: {_exc}")
    elif args.command == "status":
        status(conn)
    elif args.command == "units":
        cmd_units(conn, args)
    elif args.command == "funcs":
        cmd_funcs(conn, args)
    elif args.command == "tool-add":
        if not (args.arg and args.kind and args.purpose):
            sys.exit("usage: tool-add NAME --kind K --purpose T [--path P]")
        conn.execute(
            "INSERT OR REPLACE INTO tool(name,kind,path,version,purpose,status,notes) "
            "VALUES (?,?,?,?,?,?,?)",
            (args.arg, args.kind, args.path, args.version, args.purpose,
             args.status or "ready", args.notes),
        )
        conn.commit()
        print(f"tool {args.arg}")
    elif args.command == "tools":
        for r in conn.execute("SELECT * FROM tool ORDER BY kind, name"):
            print(f"{r['name']:20s} {r['kind']:12s} {r['status']:8s} {r['purpose']}")
    elif args.command == "attempt":
        if not (args.arg and args.approach):
            sys.exit("usage: attempt UNIT --approach A")
        conn.execute(
            "INSERT INTO attempt(ts,unit,approach,tool,match_pct,bytes_equal,notes) "
            "VALUES (?,?,?,?,?,?,?)",
            (time.time(), args.arg, args.approach, args.tool, args.pct,
             1 if args.ok else 0, args.notes),
        )
        conn.commit()
        print("recorded")
    elif args.command == "finding":
        if not (args.topic and args.claim and args.evidence):
            sys.exit("usage: finding --topic T --claim C --evidence E")
        conn.execute(
            "INSERT INTO finding(ts,topic,claim,evidence,confidence) VALUES (?,?,?,?,?)",
            (time.time(), args.topic, args.claim, args.evidence, args.confidence),
        )
        conn.commit()
        print("recorded")
    elif args.command == "findings":
        for r in conn.execute("SELECT * FROM finding ORDER BY ts"):
            print(f"[{r['topic']}] {r['claim']}\n    evidence: {r['evidence']} "
                  f"({r['confidence']})")
    elif args.command == "metric":
        if not (args.name and args.value is not None):
            sys.exit("usage: metric --name N --value V [--unit U]")
        conn.execute("INSERT INTO metric(ts,name,value,unit) VALUES (?,?,?,?)",
                     (time.time(), args.name, args.value, args.unit))
        conn.commit()
        print("recorded")
    elif args.command == "metrics":
        for r in conn.execute("SELECT * FROM metric ORDER BY ts"):
            print(f"{time.strftime('%H:%M:%S', time.localtime(r['ts']))} "
                  f"{r['name']}={r['value']} {r['unit'] or ''}")
    elif args.command == "query":
        cur = conn.execute(args.arg)
        cols = [d[0] for d in cur.description]
        print(" | ".join(cols))
        for row in cur:
            print(" | ".join(str(v) for v in row))
    elif args.command == "mcp-sync":
        mcp_sync(conn)
    elif args.command == "mcp-tools":
        for r in conn.execute("SELECT * FROM mcp_tool ORDER BY name"):
            flag = "job" if r["job"] else "sync"
            print(f"{r['name']:20s} {r['side_effect']:8s} {flag:5s} {r['impl']}")
        for r in conn.execute("SELECT * FROM mcp_resource ORDER BY uri"):
            print(f"{r['uri']:20s} {'resource':8s}       {r['impl']}")
    elif args.command == "mcp-check":
        return mcp_check(conn)
    else:
        sys.exit(f"unknown command {args.command}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
