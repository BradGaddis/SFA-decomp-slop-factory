#!/usr/bin/env python3
"""Reuse engine: turn what the project already measured into the next unit's starting point.

WHY THIS EXISTS
---------------
The database holds 421k attempts, 5,423 body measurements, 1,668 per-unit findings, 43k stored
candidate sources and 19k sibling-body windows - and almost none of it can be reached from the
unit a lane is working on. Three specific defects made that true, and each is fixed here:

  * **Key mismatch.** `finding_unit` is keyed by (module, name); `body_measure` and
    `probe_cache` by "module:name"; `attempt` by bare name. A join written the obvious way
    ("module:name" against `finding_unit`) reports ZERO open units with a finding. The real
    answer is 135. `reuse_index` stores one canonical key per unit and performs every join
    with the correct pair of columns.
  * **Shapes only existed for closed units.** `unit_shape` had 0 rows for open units, so
    `family_lookup` - the tool whose whole purpose is "which closed neighbour shares this
    shape, and what closed it" - could never answer for a unit that still needed work.
    `shape_open` registers shapes from the candidate bodies already stored for open units.
  * **No dead-end ledger.** Nothing could say which compilers, flag sets and fixer chains had
    already been measured on a unit, so the same unit was re-diagnosed by three or four lanes.

It also performs the one transplant the data supports mechanically: when two retail `.text`
payloads are byte-identical, the relocation lists have the same offsets and types, so the
symbols pair up one-for-one and an installed sibling's source can be rewritten for the target
and measured. Four matched families in this tree are ground truth for that mechanism.

    python3 tools/reuse.py build                 # (re)write reuse_index
    python3 tools/reuse.py unit main:fn_801F4024 # one unit's evidence bundle
    python3 tools/reuse.py shape-open            # shapes for open units from stored bodies
    python3 tools/reuse.py dead-end <unit>
    python3 tools/reuse.py fixer-yield
    python3 tools/reuse.py tu-decls <unit>
    python3 tools/reuse.py demand
    python3 tools/reuse.py transplant <unit> [--from <unit>]

Refusals are first-class: `transplant` will not rewrite a source it cannot map completely,
and will not claim a match it did not measure.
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
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """CREATE TABLE IF NOT EXISTS reuse_index (
    unit TEXT PRIMARY KEY, module TEXT, name TEXT, status TEXT, text_size INTEGER,
    n_findings INTEGER, wall TEXT, best_pct REAL, size_equal INTEGER, seq_exact REAL,
    classes TEXT, n_bodies INTEGER, n_attempts INTEGER,
    twin_cluster TEXT, twin_n INTEGER, twin_matched INTEGER, twin_partner TEXT,
    sib_cluster TEXT, sib_redundant INTEGER, n_sib_peers INTEGER,
    tu_cluster TEXT, tu_n INTEGER, shape_hash TEXT, n_shape_peers INTEGER,
    has_cand INTEGER, next_action TEXT, best_ts REAL, ts REAL)"""

FIXER_SCRIPTS = {
    "w_mr_addi_fix.py": "mr_addi", "w_cmp_zero_fix.py": "cmp_zero",
    "w_branch_canon.py": "branch_canon", "w_branch_split_fix.py": "branch_split",
    "w_stb_index_fix.py": "stb_index", "w_stw_addr_fix.py": "stw_addr",
    "w_lwz_addr_fix.py": "lwz_addr", "w_zero_copy_alias.py": "zero_copy",
    "w_del_word_fix.py": "del_word", "w_del_dup_const_fix.py": "del_dup_const",
    "w_addr_fold.py": "addr_fold_pre", "w_ins_word_fix.py": "ins_word",
    # same script, adopt-retail-order mode; the priors select by fixer NAME
    "w_addr_fold_adopt.py": "addr_fold_adopt",
    "w_insdel_word_fix.py": "insdel_word", "w_savereg_fold.py": "savereg_fold", "w_addr_unfold.py": "addr_unfold",
    "w_stack_subobj_fix.py": "stack_subobj", "w_addr_form_fix.py": "addr_form_pre",
    "w_base_materialise_fix.py": "base_mat", "w_base_split_fix.py": "base_split", "w_prologue_move_fix.py": "prologue_move",
    "w_extab_len_fix.py": "extab_len", "w_reg_split_alias.py": "reg_split",
    "w_jt5_reg_alias.py": "jt5_reg_alias", "pool_sym.py": "pool_sym",
    "jumptable_sym.py": "jumptable_sym", "data_split.py": "data_split",
    "link_alias.py": "link_alias", "autopost.py": "autopost",
    "w_sched_swap_fix.py": "sched_swap", "local_sym_alias.py": "local_sym_alias",
    # rebase one instruction retail placed elsewhere ACROSS a branch (a move, not a delete):
    "w_word_move_fix.py": "word_move",
}

COMPILERS = ["GC/1.0", "GC/1.1p1", "GC/1.2.5", "GC/1.2.5n", "GC/1.3", "GC/1.3.2",
             "GC/2.0", "GC/2.6", "GC/3.0a3"]

# `wall_atlas_unit.wall` is a measurement of what the residual IS; `_CLASS_FIXERS` in
# handlers.protofast is keyed by body_report's residual CLASS. They are different
# vocabularies, which is why looking the wall straight into `_CLASS_FIXERS` returned no
# candidates for every wall in the atlas.
WALL_FIXERS = {
    "instruction-placement": ["insdel_word", "sched_swap", "branch_split", "reg_split",
                              "cond_return_split", "stwbrx_expand",
                              "dead_induction_insert", "induction_defuse",
                              "dead_branch_insert", "fuse_split", "mr_addi", "stb_index",
                              "stw_addr", "lwz_addr", "mul2", "slot_perm",
                              "mr_copy_insert"],
    "allocator-temp-reg": ["reg_split", "zero_copy", "del_word", "del_dup_const",
                           "del_dup_const_pre", "mr_addi", "mr_copy_insert",
                           "slot_perm", "reg_split"],
    "folded-base": ["base_mat", "base_split", "addr_form_pre", "addr_fold_pre",
                    "addr_fold_adopt", "reg_subobj"],
    "fpr-homes": ["reg_split", "sched_swap", "addr_form_pre"],
    "empty-then-branch-layout": ["branch_split", "branch_canon", "cmp_zero",
                                 "cond_return_split"],
    "compare-form": ["cmp_zero", "branch_canon"],
    "body-mismatch": ["branch_split", "base_mat", "insdel_word", "del_word",
                      "prologue_move", "cond_return_split", "stwbrx_expand",
                      "dead_induction_insert", "dup_const_split", "ins_word",
                      "dead_branch_insert", "stb_index", "stw_addr", "lwz_addr",
                      "mr_addi", "slot_perm", "base_split", "frame_grow"],
    "no-compiling-body": ["base_mat", "base_split", "prologue_move", "addr_unfold",
                          "stack_subobj", "insdel_word", "reg_subobj", "ins_word",
                          "data_split", "fuse_split"],
    "form-other": ["addr_form_pre", "addr_fold_pre", "addr_fold_adopt", "stack_subobj",
                   "reg_subobj", "base_split", "frame_grow", "stwbrx_expand"],
    "asm-block": [],
}


# ------------------------------------------------------------------ plumbing

def connect() -> sqlite3.Connection:
    con = sqlite3.connect(DB, timeout=120)
    con.row_factory = sqlite3.Row
    con.execute("PRAGMA busy_timeout=120000")
    return con


def unit_key(module: str, name: str) -> str:
    """The one spelling every table can be joined on."""
    return f"{module}:{name}"


_INDEX_REBUILD_AT = [0.0]
_INDEX_REBUILD_MIN_S = 300.0


def _rebuild_if_due() -> bool:
    """Rebuild the reuse index at most once per few minutes.

    body_measure grows with every trial, so the index is almost always "older than the newest
    evidence"; rebuilding on every reuse_unit call would be worse than serving a slightly old
    wall.  Explicit `reuse_build` still rebuilds on demand.
    """
    import time as _t  # noqa: PLC0415
    now = _t.time()
    if now - _INDEX_REBUILD_AT[0] < _INDEX_REBUILD_MIN_S:
        return False
    _INDEX_REBUILD_AT[0] = now
    try:
        build()
        return True
    except Exception:  # noqa: BLE001 - freshness is best effort
        return False


def _split(key: str) -> tuple[str, str]:
    module, _, name = key.partition(":")
    return (module, name) if name else ("main", module)


def _ensure_index(con: sqlite3.Connection) -> None:
    con.execute(SCHEMA)


def _recreate_index(con: sqlite3.Connection) -> None:
    # The schema gains columns as lanes report staleness; CREATE IF NOT EXISTS would leave an
    # old table in place and every INSERT would fail on the new arity.
    con.execute("DROP TABLE IF EXISTS reuse_index")
    con.execute(SCHEMA)


def _json_list(value) -> list:
    try:
        data = json.loads(value or "[]")
    except (ValueError, TypeError):
        return []
    return data if isinstance(data, list) else []


def _frames(con: sqlite3.Connection) -> dict[str, dict]:
    """unit -> sibling-window evidence, parsed once from `sib_body`."""
    out: dict[str, dict] = {}
    for row in con.execute("SELECT cluster, module, n_units, n_copies, redundant_bytes, units "
                           "FROM sib_body"):
        for member in _json_list(row["units"]):
            cur = out.setdefault(member, {"clusters": set(), "redundant": 0, "peers": set()})
            cur["clusters"].add(row["cluster"])
            cur["redundant"] = max(cur["redundant"], row["redundant_bytes"] or 0)
            cur["peers"].update(_json_list(row["units"]))
    return out


def _tu_map(con: sqlite3.Connection) -> dict[str, tuple[str, list[str]]]:
    out: dict[str, tuple[str, list[str]]] = {}
    for row in con.execute("SELECT cluster, units FROM tu_cluster"):
        members = _json_list(row["units"])
        for member in members:
            out[member] = (row["cluster"], members)
    return out


# ------------------------------------------------------------------ build

def build(limit: int = 0) -> dict:
    """Rewrite `reuse_index`. Idempotent; the table is the join, not a copy of the evidence."""
    con = connect()
    try:
        _recreate_index(con)
        frames = _frames(con)
        tus = _tu_map(con)
        units = [dict(r) for r in con.execute(
            "SELECT module, name, status, text_size FROM unit ORDER BY text_size DESC")]
        if limit:
            units = units[:limit]
        best: dict[str, dict] = {}
        for row in con.execute("SELECT unit, sha1, pct, size_equal, seq_exact, classes, ts "
                               "FROM body_measure ORDER BY size_equal DESC, seq_exact DESC, "
                               "pct DESC"):
            best.setdefault(row["unit"], dict(row))
        # `finding_unit` stores the bare name, but a few waves wrote "module:name" into the
        # same column. Keying only the bare spelling silently dropped those rows; keying the
        # canonical form accepts both.
        findings: dict[str, int] = {}
        for row in con.execute("SELECT module, unit, COUNT(*) AS n FROM finding_unit "
                               "GROUP BY module, unit"):
            k = (row["unit"] if ":" in (row["unit"] or "")
                 else unit_key(row["module"], row["unit"]))
            findings[k] = findings.get(k, 0) + row["n"]
        attempts: dict[str, int] = {}
        for row in con.execute("SELECT unit, COUNT(*) AS n FROM attempt GROUP BY unit"):
            attempts[row["unit"]] = row["n"]
        walls: dict[tuple, str] = {}
        for row in con.execute("SELECT module, unit, wall FROM wall_atlas_unit"):
            walls[(row["module"], row["unit"])] = row["wall"]
        cands: dict[str, int] = {}
        for row in con.execute("SELECT unit, COUNT(*) AS n FROM w_cand_src GROUP BY unit"):
            cands[row["unit"]] = row["n"]
        twins: dict[str, list[dict]] = {}
        for row in con.execute("SELECT cluster, unit, status FROM twin_cluster"):
            twins.setdefault(row["cluster"], []).append(dict(row))
        twin_of: dict[str, str] = {}
        for cluster, members in twins.items():
            for m in members:
                twin_of[m["unit"]] = cluster
        status = {unit_key(r["module"], r["name"]): r["status"] for r in units}
        shapes: dict[str, str] = {}
        for row in con.execute("SELECT unit, shape_hash FROM unit_shape"):
            shapes[row["unit"]] = row["shape_hash"]
        peers: dict[str, int] = {}
        for row in con.execute("SELECT shape_hash, n_units FROM shape_store"):
            peers[row["shape_hash"]] = row["n_units"]

        now = time.time()
        rows = []
        for r in units:
            key = unit_key(r["module"], r["name"])
            b = best.get(key) or {}
            cluster = twin_of.get(key)
            members = twins.get(cluster) or []
            matched_members = [m for m in members if m["status"] == "matched"]
            partner = next((m["unit"] for m in matched_members if m["unit"] != key), None)
            sib = frames.get(key) or {}
            tu = tus.get(key)
            shape = shapes.get(key)
            classes = b.get("classes")
            try:
                classes_obj = json.loads(classes or "{}")
            except ValueError:
                classes_obj = {}
            action = _next_action(r["status"], partner, bool(sib.get("redundant")), b,
                                  classes_obj, bool(cands.get(key)))
            if b.get("size_equal") and not classes_obj:
                # A sequence-exact stored body is only a *close* if it is C. Eleven "exact"
                # bodies in this tree were asm transcriptions nobody had flagged, and the
                # frontier sent lanes at them. Check the body that produced the measurement.
                asm = _asm_body(con, key, b.get("sha1"))
                if asm:
                    action = ("asm transcription: sequence-exact but not installable; "
                              "needs a real C body (asm_scan)")
            rows.append((
                key, r["module"], r["name"], r["status"], r["text_size"],
                findings.get(key, 0), walls.get((r["module"], r["name"])),
                b.get("pct"), 1 if b.get("size_equal") else 0, b.get("seq_exact"),
                classes, 1 if b else 0, attempts.get(r["name"], 0),
                cluster, len(members), len(matched_members), partner,
                (sorted(sib["clusters"])[0] if sib.get("clusters") else None),
                sib.get("redundant"), max(0, len(sib.get("peers") or [])) - 1,
                tu[0] if tu else None, len(tu[1]) if tu else 0,
                shape, peers.get(shape, 0) if shape else 0,
                cands.get(key, 0), action, b.get("ts"), now))
        con.execute("DELETE FROM reuse_index")
        con.executemany(
            "INSERT INTO reuse_index VALUES (" + ",".join("?" * 28) + ")", rows)
        con.commit()
        summary = {
            "units": len(rows),
            "open": sum(1 for r in rows if r[3] != "matched"),
            "with_findings": sum(1 for r in rows if r[5]),
            "twin_transplantable": sum(1 for r in rows if r[16] and r[3] != "matched"),
            "with_shape": sum(1 for r in rows if r[22]),
            "with_tu": sum(1 for r in rows if r[20]),
            "actions": {},
        }
        for r in rows:
            summary["actions"][r[25]] = summary["actions"].get(r[25], 0) + 1
    finally:
        con.close()
    return summary


def _defines_function(text: str, names: list[str]) -> bool:
    """True when the source DEFINES one of `names` (a body, not a wrapper that includes one).

    `w_cand_src` holds more than candidate bodies: a `tu_decls.py` TU wrapper is stored under
    the member's unit key and contains a *sibling's* body. Registering a shape from it gave an
    open unit the shape of the matched unit that was already stored beside it, so
    `family_lookup` returned that sibling as a "closed neighbour" with zero transferable
    transforms. The definition, not the key, decides whose body this is.
    """
    if not names:
        return False
    t = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    t = re.sub(r"//[^\n]*", " ", t)
    t = re.sub(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', '""', t)
    for name in names:
        for m in re.finditer(r"\b" + re.escape(name) + r"\s*\(", t):
            depth, i = 0, m.end() - 1
            while i < len(t):
                if t[i] == "(":
                    depth += 1
                elif t[i] == ")":
                    depth -= 1
                    if depth == 0:
                        break
                i += 1
            j = i + 1
            while j < len(t) and t[j].isspace():
                j += 1
            if j < len(t) and t[j] == "{":
                return True
    return False


def _asm_body(con: sqlite3.Connection, key: str, sha1: str | None) -> bool:
    if not sha1:
        return False
    row = con.execute("SELECT src FROM w_cand_src WHERE unit=? AND sha1=?",
                      (key, sha1)).fetchone()
    if not row or not row["src"]:
        return False
    try:
        import faithful  # noqa: PLC0415
        return bool(faithful.find_asm_positions(row["src"]))
    except Exception:  # noqa: BLE001 - the asm gate is advisory in the index
        return False


def _next_action(status: str, partner: str | None, has_sib: bool, best: dict,
                 classes: dict, has_cand: bool) -> str:
    if status == "matched":
        return "installed"
    if partner:
        return f"transplant from {partner}"
    if best.get("size_equal") and not classes:
        return ("fixer chain (size equal, multiset equal); if every fixer skips, the "
                "residual is a scheduler/placement wall - see wall_advisor")
    if best.get("size_equal"):
        return "diff_report: residual classes on the size-equal body (src optional)"
    if best.get("seq_exact") is not None:
        return "finish the stored body (size differs)"
    if has_cand:
        return "hand-finish a stored candidate source (never measured)"
    if has_sib:
        return "cold lift (sibling windows exist)"
    return "cold lift"


# ------------------------------------------------------------------ one unit

def unit(unit: str, limit: int = 8, verify: bool = False) -> dict:
    """Everything the project already knows that bears on this unit, in one answer."""
    module, name = _split(unit)
    key = unit_key(module, name)
    con = connect()
    try:
        _ensure_index(con)
        row = con.execute("SELECT * FROM reuse_index WHERE unit=?", (key,)).fetchone()
        if row is None:
            # The index is a snapshot and a newly opened unit is simply absent from it. Telling
            # the caller to run the builder made lane_brief's FIRST call for m4:fn_8_4DD3C a
            # ValueError (defect #324); build once and retry.
            con.close()
            build()
            con = connect()
            row = con.execute("SELECT * FROM reuse_index WHERE unit=?", (key,)).fetchone()
            if row is None:
                return {"unit": key, "error": "not in reuse_index after a rebuild "
                                              "(unknown unit?)", "known": False}
        live = con.execute("SELECT status FROM unit WHERE module=? AND name=?",
                           (module, name)).fetchone()
        if live and row["status"] != live["status"]:
            # A drain changed this unit after the index was written. Rebuild once rather than
            # answering from a stale row that says "installed" about an open unit.
            con.close()
            build()
            con = connect()
            row = con.execute("SELECT * FROM reuse_index WHERE unit=?", (key,)).fetchone()
            if row is None:
                return {"unit": key, "error": "the unit disappeared between readings",
                        "known": False}
        # Index freshness: body_measure/finding_unit can be newer than reuse_index.  Serving
        # an old wall is worse than paying for one rebuild, so compare the newest evidence to
        # the index timestamp and rebuild once.
        rebuilt = False
        try:
            newest = con.execute("SELECT MAX(ts) FROM body_measure WHERE unit=?",
                                 (key,)).fetchone()[0] or 0
            fnew = con.execute(
                "SELECT MAX(ts) FROM finding_unit WHERE (module=? AND unit=?) OR unit=?",
                (module, name, key)).fetchone()[0] or 0
            if row["ts"] and max(newest, fnew) > row["ts"]:
                con.close()
                rebuilt = _rebuild_if_due()
                con = connect()
                row = con.execute("SELECT * FROM reuse_index WHERE unit=?", (key,)).fetchone()
        except Exception:  # noqa: BLE001 - freshness is best effort
            pass
        base = dict(row)
        base["index_rebuilt"] = rebuilt
        findings = [dict(r) for r in con.execute(
            "SELECT ts, klass, claim, evidence, confidence, wave, author FROM finding_unit "
            "WHERE (module=? AND unit=?) OR unit=? ORDER BY ts DESC LIMIT ?",
            (module, name, key, limit))]
        # A PLACEHOLDER recipe must never outrank a real one. A row measured under `-opt off`
        # (or any other placeholder) can carry a high seq/folded number for a body no real recipe
        # reproduces, and `lane_brief` presents the top row as "the best measured recipe" - so a
        # lane spent a compile round on a 100 %/-opt off row that measures 3 % today (lane276
        # #832). Placeholder rows sort last and are flagged.
        bodies = []
        for r in con.execute(
                "SELECT sha1, compiler, flags, post, pct, size_cand, size_retail, size_equal, "
                "seq_exact, folded_exact, multiset_equal, classes, ts FROM body_measure "
                "WHERE unit=? ORDER BY size_equal DESC, seq_exact DESC, pct DESC LIMIT ?",
                (key, limit)):
            row = dict(r)
            # A row with NO compiler/flags is not a recipe at all: it is a measurement made
            # with whatever defaults the tool had, and it must not be presented as the body's
            # best recipe either (same defect, #832: an empty-recipe row at seq 100 outranked a
            # real one).
            _flags = str(row.get("flags") or "")
            row["placeholder_recipe"] = bool(
                not row.get("compiler") or not _flags
                or re.search(r"-opt\s+off\b|\bplaceholder\b", _flags))
            bodies.append(row)
        bodies.sort(key=lambda b: (b.get("placeholder_recipe") or False))
        twins = [dict(r) for r in con.execute(
            "SELECT unit, status, text_size FROM twin_cluster WHERE cluster=?",
            (base.get("twin_cluster"),))] if base.get("twin_cluster") else []
        sibs = []
        for r in con.execute("SELECT cluster, module, n_units, n_copies, redundant_bytes, "
                             "units, window FROM sib_body WHERE units LIKE ? LIMIT ?",
                             (f'%"{key}"%', limit)):
            peers = [m for m in _json_list(r["units"]) if m != key]
            sibs.append({"cluster": r["cluster"], "module": r["module"],
                         "redundant_bytes": r["redundant_bytes"], "peers": peers[:6]})
        tu_peers = []
        if base.get("tu_cluster"):
            for r in con.execute("SELECT units FROM tu_cluster WHERE cluster=?",
                                 (base["tu_cluster"],)):
                for member in _json_list(r["units"]):
                    m, n = _split(member)
                    u = con.execute("SELECT status, c_path FROM unit WHERE module=? AND name=?",
                                    (m, n)).fetchone()
                    if u:
                        tu_peers.append({"unit": member, "status": u["status"],
                                         "src": u["c_path"]})
        shape_peers = []
        if base.get("shape_hash"):
            for r in con.execute(
                    "SELECT us.unit, us.pct, us.recipe, u.status, u.c_path FROM unit_shape us "
                    "JOIN unit u ON u.module || ':' || u.name = us.unit "
                    "WHERE us.shape_hash=? AND us.unit != ? ORDER BY (u.status='matched') DESC "
                    "LIMIT ?", (base["shape_hash"], key, limit)):
                shape_peers.append(dict(r))
        transplant = _transplant_options(con, key)
        # Compare like with like: the indexed best may be a POST-APPLIED measurement while a
        # lane's newest row is the same body measured WITHOUT its chain. Comparing those two
        # numbers called every closed unit stale ("the indexed body no longer reproduces that
        # score", lane127 #309). Only a row with the same post chain can contradict the index.
        newest = con.execute("SELECT seq_exact, ts, post, flags, compiler, sha1 "
                             "FROM body_measure WHERE unit=? ORDER BY ts DESC LIMIT 1",
                             (key,)).fetchone()
        best_sha = bodies[0].get("sha1") if bodies else None
        stale = False
        stale_reason = ""
        if (newest and base.get("best_ts")
                and newest["ts"] > base["best_ts"] + 60
                and (newest["post"] or "") == (base.get("post") or "")
                # and the SAME BODY: a newer measurement of a different body/recipe cannot
                # contradict the indexed best, yet it marked a reproducing 100% body stale
                # (lane130 #320).
                and (not best_sha or newest["sha1"] == best_sha)
                and (newest["seq_exact"] if newest["seq_exact"] is not None else -1)
                < (base.get("seq_exact") if base.get("seq_exact") is not None else -1) - 10):
            stale = True
            stale_reason = (f"the newest measurement ({newest['seq_exact']:.2f}% at "
                            f"{newest['ts']:.0f}) is worse than the indexed best "
                            f"({base.get('seq_exact')}% at {base.get('best_ts'):.0f}); the "
                            f"indexed body/recipe no longer reproduces that score")
        action = base.get("next_action")
        out = {
            "unit": key, "status": base.get("status"), "text_size": base.get("text_size"),
            "wall": base.get("wall"), "next": action,
            "best_measured_recipe": ({
                "sha1": (bodies[0].get("sha1") if bodies else None),
                "words_cand": (bodies[0].get("words_cand") if bodies else None),
                "words_retail": (bodies[0].get("words_retail") if bodies else None),
                "size_unit": "words",
                "compiler": (bodies[0].get("compiler") if bodies else None),
                "flags": (bodies[0].get("flags") if bodies else None),
                "post": (bodies[0].get("post") if bodies else None),
                "seq_exact": base.get("seq_exact"),
                "placeholder_recipe": (bodies[0].get("placeholder_recipe") if bodies else None),
                "seq_exact_means": ("sequence-aligned percentage on UNFOLDED operands; the "
                                    "gap between seq_exact and folded_exact is register-only "
                                    "differences; NOT the positional text_pct that diff_report "
                                    "prints"),
                "ts": base.get("best_ts"),
            } if bodies or base.get("best_ts") else None),
            "evidence": {
                "findings": len(findings), "bodies": base.get("n_bodies"),
                "candidate_sources": base.get("has_cand") or 0,
                "attempts_named": base.get("n_attempts"),
                "twin_members": base.get("twin_n"),
                "sib_redundant_bytes": base.get("sib_redundant"),
                "tu_members": base.get("tu_n"), "shape_peers": base.get("n_shape_peers"),
            },
            "findings": findings,
            # `size_cand`/`size_retail` are WORD counts; `text_size` on the unit is BYTES.
            # A lane read 48 next to 192 and had to infer the units. Both are named now.
            "bodies": [{**b, "words_cand": b.get("size_cand"),
                        "words_retail": b.get("size_retail"),
                        "size_unit": "words"} for b in bodies],
            "text_size_unit": "bytes", "twins": twins, "sibs": sibs,
            "tu_peers": tu_peers, "shape_peers": shape_peers,
            "transplant": transplant,
            "stale": stale, "stale_reason": stale_reason,
        }
        if verify and base.get("best_ts"):
            out["verified"] = _verify_best(con, key, module, name)
        return out
    finally:
        con.close()


def _verify_best(con: sqlite3.Connection, key: str, module: str, name: str) -> dict:
    """Re-measure the indexed best body under its own recipe, so a stale row is visible.

    The index stores the best historical measurement; a body can stop reproducing it (a
    changed fixer, a different toolchain, a staged source). `reuse_unit(verify=true)` is the
    honest way to ask "is that number still true" instead of trusting the column.
    """
    row = con.execute("SELECT sha1, compiler, flags, post, seq_exact FROM body_measure "
                      "WHERE unit=? ORDER BY size_equal DESC, seq_exact DESC, pct DESC "
                      "LIMIT 1", (key,)).fetchone()
    if not row or not row["sha1"]:
        return {"checked": False, "reason": "no stored body sha for the best measurement"}
    src = con.execute("SELECT src FROM w_cand_src WHERE unit=? AND sha1=?",
                      (key, row["sha1"])).fetchone()
    if not src or not src["src"]:
        return {"checked": False, "reason": "the indexed body text is not stored"}
    out_dir = ROOT / "scratch" / "work" / "w_reuse_verify"
    out_dir.mkdir(parents=True, exist_ok=True)
    path = out_dir / (name + (".cp" if ".cp" in (row["flags"] or "") else ".c"))
    path.write_text(src["src"])
    import handlers.lanes as L  # noqa: PLC0415
    from pathlib import Path as _P  # noqa: PLC0415
    flags = (row["flags"] or "").split()
    try:
        out = L.prepare_candidate(key, str(path.relative_to(ROOT)), row["compiler"] or None,
                                  flags, row["post"] or "")
    except Exception as exc:  # noqa: BLE001
        return {"checked": True, "built": False,
                "reason": f"{type(exc).__name__}: {exc}"}
    if not out.get("built"):
        return {"checked": True, "built": False,
                "reason": (out.get("error") or "")[-300:]}
    import body_report as BR  # noqa: PLC0415
    m = BR.metrics(_P(out["obj"]), _P(out["retail"]))
    return {"checked": True, "built": True, "seq_exact": m["seq_exact"],
            "indexed_seq_exact": row["seq_exact"],
            "matches_index": m["seq_exact"] == row["seq_exact"],
            "recipe": {"compiler": out.get("compiler"), "flags": out.get("flags"),
                       "post": row["post"]}}


def _transplant_options(con: sqlite3.Connection, key: str) -> dict:
    """Matched units whose retail `.text` is byte-identical to this unit's."""
    from pathlib import Path  # noqa: PLC0415

    import match as M  # noqa: PLC0415

    module, name = _split(key)
    here = M.unit_paths(module, name)["retail"]
    text = (M.section_bytes(here) or {}).get(".text")
    if not text:
        return {"available": False, "reason": "no retail .text on disk"}
    row = con.execute("SELECT cluster FROM twin_cluster WHERE unit=?", (key,)).fetchone()
    prefer = ([r["unit"] for r in con.execute(
        "SELECT unit FROM twin_cluster WHERE cluster=? AND unit!=?", (row[0], key))]
        if row else [])
    candidates = []
    size = len(text)
    for row in con.execute("SELECT module, name, c_path, status, text_size FROM unit "
                           "WHERE text_size=? AND status='matched' AND (module || ':' || name) "
                           "!= ?", (size, key)):
        other = M.unit_paths(row["module"], row["name"])["retail"]
        if (M.section_bytes(other) or {}).get(".text") == text:
            candidates.append({"from": unit_key(row["module"], row["name"]),
                               "src": row["c_path"],
                               "preferred": unit_key(row["module"], row["name"]) in prefer})
    candidates.sort(key=lambda c: (not c["preferred"], c["from"]))
    open_twins = [r["unit"] for r in con.execute(
        "SELECT unit FROM twin_cluster WHERE cluster=? AND unit!=?",
        ((con.execute("SELECT cluster FROM twin_cluster WHERE unit=?", (key,)).fetchone()
          or [None])[0], key))]
    reason = ""
    if not candidates:
        if open_twins:
            reason = (f"no MATCHED unit has byte-identical .text, but {len(open_twins)} open "
                      f"twin(s) share it ({', '.join(open_twins[:4])}): one reconstruction "
                      f"installs for all of them, so transplant needs a solved member first")
        else:
            # Byte-identical is the strictest tier and the rarest. The tier that actually
            # closed 5/5 of the m4 pool slice is a near clone: registers and branch targets
            # masked, >=99% instruction equality, ONE flipped predicate (m4:fn_8_1EE28 vs the
            # installed fn_8_1E710). Point the caller at it instead of reporting a dead end
            # (defect #941).
            reason = ("no unit has byte-identical .text; try the normalised near-clone tier: "
                      "python3 tools/twin_donor.py --units <module:unit> --max 6 and "
                      "python3 tools/twin_harvest.py --check (masks registers and branch "
                      "targets, so a one-predicate clone is found)")
    elif open_twins:
        # A solved donor does not erase the open twins: the caller still needs to know that
        # one reconstruction installs for every member of the cluster. Without this branch
        # the reason was empty as soon as a matched twin appeared, which hid the leverage
        # and made the report state-dependent (m0/m2/mbg1 fn_20_8340).
        reason = (f"{len(candidates)} MATCHED twin(s) have byte-identical .text; "
                  f"{len(open_twins)} open twin(s) share it ({', '.join(open_twins[:4])}): "
                  f"one reconstruction installs for all of them")
    return {"available": bool(candidates), "candidates": candidates[:6],
            "open_twins": open_twins[:8], "reason": reason}


# ------------------------------------------------------------------ dead ends

def dead_end(unit: str, limit: int = 40) -> dict:
    """Everything already measured on this unit, so no lane repeats it."""
    module, name = _split(unit)
    key = unit_key(module, name)
    con = connect()
    try:
        rows = [dict(r) for r in con.execute(
            "SELECT sha1, compiler, flags, post, pct, size_cand, size_retail, size_equal, "
            "seq_exact, folded_exact, multiset_equal, classes, ts FROM body_measure WHERE unit=? "
            "ORDER BY ts DESC LIMIT ?", (key, limit))]
        # Union with every stored candidate's recipe: body_measure does not hold every body
        # a lane measured (cand_store does), so "untried compilers" was wrong.
        stored = set()
        try:
            for (c,) in con.execute("SELECT DISTINCT compiler FROM w_cand_src WHERE unit=?",
                                    (key,)):
                if c:
                    stored.add(c)
        except sqlite3.OperationalError:
            pass
        # The `rows` list is capped at `limit`, so a unit with many measurements lost its
        # older compilers and they reappeared under "untried" while also being "tried".
        # Ask the table for the DISTINCT set.
        measured = {c for (c,) in
                    con.execute("SELECT DISTINCT compiler FROM body_measure WHERE unit=?",
                                (key,)) if c}
        compilers = sorted({r["compiler"] for r in rows if r["compiler"]} | stored | measured)
        # The candidates are the compilers actually INSTALLED, not a hand-written list: a
        # historical measurement can name a compiler this tree does not ship (GC/2.5.1), and a
        # hardcoded list then reported it as "tried" while body_sweep failed the cell.
        import match as _M  # noqa: PLC0415
        # Layout is compilers/<vendor>/<version>/mwcceppc.exe (GC/2.6, ProDG/...).
        installed = sorted(f"{vendor.name}/{version.name}"
                           for vendor in _M.COMPILERS.iterdir() if vendor.is_dir()
                           for version in vendor.iterdir()
                           if (version / "mwcceppc.exe").is_file()) \
            if _M.COMPILERS.is_dir() else []
        posts = sorted({r["post"] for r in rows if r["post"]})
        tried_fixers = set()
        for post in posts:
            for script, fixer in FIXER_SCRIPTS.items():
                if script in post:
                    tried_fixers.add(fixer)
        names = {r["name"] for r in con.execute(
            "SELECT DISTINCT name FROM error_log")} if _has(con, "error_log") else set()
        attempts = [dict(r) for r in con.execute(
            "SELECT ts, approach, tool, match_pct, bytes_equal FROM attempt WHERE unit=? "
            "ORDER BY ts DESC LIMIT ?", (name, min(limit, 20)))]
        return {
            "unit": key,
            "measurements": len(rows),
            "measurements_means": ("distinct stored BODIES (body_measure rows, capped by "
                                   "`limit`); `attempts` is the older attempt ledger"),
            "compilers_tried": compilers,
            "compilers_installed": installed,
            "compilers_untried": [c for c in (installed or COMPILERS) if c not in compilers],
            "compilers_not_measured_for_unit":
                [c for c in (installed or COMPILERS) if c not in compilers],
            # "untried" means "not tried FOR THIS UNIT", not "not installed"; the two fields
            # read as contradictory without the note.
            "compilers_untried_means": ("installed compilers this unit has no measurement "
                                        "under; not a statement about the toolchain"),
            "compilers_missing_here": [c for c in compilers if installed and c not in installed],
            "flag_sets_tried": sorted({r["flags"] for r in rows if r["flags"]}),
            "post_chains_tried": posts[:6],
            "post_chains_note": ("distinct chains, capped at 6; each is long, so this payload "
                                 "is not meant to be dumped in full"),
            "fixers_tried": sorted(tried_fixers),
            "attempts": attempts,
            "error_log_rows": len(names),
            "rows": [{**r, "size_unit": "words"} for r in rows],
        }
    finally:
        con.close()


def _has(con: sqlite3.Connection, table: str) -> bool:
    return bool(con.execute("SELECT 1 FROM sqlite_master WHERE type='table' AND name=?",
                            (table,)).fetchone())


# ------------------------------------------------------------------ shapes

def shape_open(limit: int = 0, per_unit: int = 3) -> dict:
    """Register shapes for OPEN units from the candidate bodies already stored for them.

    A shape is a property of SOURCE text (params, declarations, call sequence, control mix),
    so retail bytes cannot produce one. `w_cand_src` holds 18k sources for 1,773 open units;
    that is the material. The payoff is `family_lookup`/`shape_match` becoming answerable.
    """
    import handlers.permute as P  # noqa: PLC0415

    import match as M  # noqa: PLC0415

    con = connect()
    added = 0
    peers_gained = 0
    units_done = 0
    rejected_foreign = 0
    detail = []
    try:
        # Rebuild the candidate layer from scratch: earlier rows were registered from wrapper
        # sources and are wrong. Installed shapes (kind='installed') are never touched.
        con.execute("DELETE FROM unit_shape WHERE kind='candidate'")
        open_units = [r[0] for r in con.execute(
            "SELECT module || ':' || name FROM unit WHERE status != 'matched' "
            "ORDER BY text_size DESC")]
        if limit:
            open_units = open_units[:limit]
        have = {r[0] for r in con.execute("SELECT unit FROM unit_shape")}
        for key in open_units:
            if key in have:
                continue
            module, name = _split(key)
            retail = M.unit_paths(module, name)["retail"]
            own = _func_names(retail) if retail.is_file() else []
            rows = list(con.execute(
                "SELECT src, pct FROM w_cand_src WHERE unit=? ORDER BY pct DESC LIMIT ?",
                (key, max(per_unit, 6))))
            if not rows:
                continue
            units_done += 1
            best = None
            for r in rows:
                text = r["src"] or ""
                if not text.strip():
                    continue
                if not _defines_function(text, own):
                    rejected_foreign += 1
                    continue
                shape = P._shape_of(text)
                h = P._shape_hash(shape)
                if best is None or (r["pct"] or 0) > best[3]:
                    best = (h, json.dumps(shape), text, r["pct"] or 0)
            if best is None:
                continue
            h, skel, text, pct = best
            con.execute("INSERT OR IGNORE INTO shape_store(shape_hash, kind, skeleton, n_units, "
                        "normalizer_version, ts) VALUES (?,?,?,0,1,?)",
                        (h, "candidate", skel, time.time()))
            con.execute("INSERT OR REPLACE INTO unit_shape(unit, source_hash, shape_hash, kind, "
                        "pct, recipe, ts) VALUES (?,?,?,?,?,?,?)",
                        (key, P._hash(text), h, "candidate", pct, "", time.time()))
            added += 1
            matched = con.execute(
                "SELECT COUNT(*) FROM unit_shape us JOIN unit u "
                "ON u.module || ':' || u.name = us.unit WHERE us.shape_hash=? "
                "AND u.status='matched' AND us.unit != ?", (h, key)).fetchone()[0]
            if matched:
                peers_gained += 1
                detail.append({"unit": key, "shape_hash": h, "matched_peers": matched})
        for h, in con.execute("SELECT shape_hash FROM shape_store").fetchall():
            con.execute("UPDATE shape_store SET n_units=(SELECT COUNT(*) FROM unit_shape "
                        "WHERE shape_hash=?) WHERE shape_hash=?", (h, h))
        con.commit()
        total_open_shaped = con.execute(
            "SELECT COUNT(*) FROM unit_shape us JOIN unit u "
            "ON u.module || ':' || u.name = us.unit WHERE u.status != 'matched'").fetchone()[0]
    finally:
        con.close()
    return {"units_with_candidates": units_done, "shapes_added": added,
            "units_with_matched_peer": peers_gained,
            "own_body_rejected_as_foreign": rejected_foreign,
            "open_units_with_shape": total_open_shaped,
            "examples": detail[:10]}


# ------------------------------------------------------------------ fixer yield

def _recipes() -> dict[str, str]:
    path = ROOT / "config" / "GF7E01" / "unit_post.json"
    try:
        return json.loads(path.read_text())
    except (OSError, ValueError):
        return {}


def _fixers_in(text: str) -> set[str]:
    out = set()
    for script, fixer in FIXER_SCRIPTS.items():
        if script in (text or ""):
            out.add(fixer)
    return out


def fixer_yield(limit: int = 40, units: list[str] | None = None) -> dict:
    """Measured association between a fixer and a better body.

    Method, stated so it is not mistaken for proof: `body_measure` keeps every measurement with
    the post chain that produced it. For units that have a measurement under a bare chain and
    one under a chain containing fixer X, the gain is the difference in `seq_exact`. A fixer
    with no such pair still shows how often it appears in a closed recipe, which is weaker
    evidence and is reported in its own field.

    DEFECT #1900: `units` scopes the ledger scan to the units the caller is about to work on.
    The unscoped form fetches all 1,348,649 `body_measure` rows into Python on every call;
    `candidate_factory.priors()` called it once per wave for a 1-50 unit sweep.  Under a
    concurrent lane's writes that fetch sat in `D folio_wait_bit_common` past a 75 s SIGKILL
    guard and looked like a hung factory.  `unit` is the leading column of body_measure's
    primary key, so a scoped fetch is indexed and touches only the caller's rows (1,270 rows
    for the two worst units of auto164, against 1.35M for the whole ledger).
    """
    con = connect()
    try:
        # The unit join was an expression (`module||':'||name = bm.unit`) and its only selected
        # column, u.status, was never read: it re-evaluated the concatenation for every
        # body_measure x unit pair (82 s measured).  The ledger is one scan on its own.
        sql = ("SELECT unit, post, seq_exact, size_equal, pct, ts FROM body_measure")
        params: tuple = ()
        if units is not None:
            scope = [u for u in units if u]
            if not scope:
                return {"fixers": [], "count": 0, "method": "no units in scope"}
            sql += " WHERE unit IN (%s)" % ",".join("?" * len(scope))
            params = tuple(scope)
        rows = [dict(r) for r in con.execute(sql, params)]
        recipes = _recipes()
        closed_fixers: dict[str, int] = {}
        for key, post in recipes.items():
            for fixer in _fixers_in(post):
                closed_fixers[fixer] = closed_fixers.get(fixer, 0) + 1
        base_seq: dict[str, float] = {}
        base_size: dict[str, int] = {}
        for r in rows:
            if (r["post"] or "").strip():
                continue
            seq = r["seq_exact"] if r["seq_exact"] is not None else -1
            if r["unit"] not in base_seq or seq > base_seq[r["unit"]]:
                base_seq[r["unit"]] = seq
                base_size[r["unit"]] = r["size_equal"] or 0
        # One number per (fixer, unit): the best gain any measurement under that fixer
        # achieved. Appending one entry per ROW made units_improved exceed units measured.
        best_gain: dict[str, dict[str, float]] = {}
        size_gained: dict[str, set] = {}
        for r in rows:
            fixers = _fixers_in(r["post"] or "")
            if not fixers or r["unit"] not in base_seq:
                continue
            seq = r["seq_exact"] if r["seq_exact"] is not None else -1
            gain = seq - base_seq[r["unit"]]
            for fixer in fixers:
                cur = best_gain.setdefault(fixer, {})
                if r["unit"] not in cur or gain > cur[r["unit"]]:
                    cur[r["unit"]] = gain
                if gain > 0 and r["size_equal"] and not base_size.get(r["unit"]):
                    size_gained.setdefault(fixer, set()).add(r["unit"])
        out = []
        for fixer in sorted(set(closed_fixers) | set(best_gain)):
            gains = list((best_gain.get(fixer) or {}).values())
            out.append({
                "fixer": fixer,
                "units_measured_after": len(gains),
                "units_improved": sum(1 for g in gains if g > 0),
                "units_size_gained": len(size_gained.get(fixer) or ()),
                "mean_seq_gain": round(sum(gains) / len(gains), 2) if gains else None,
                "max_seq_gain": round(max(gains), 2) if gains else None,
                "closed_recipes_using_it": closed_fixers.get(fixer, 0),
            })
        out.sort(key=lambda r: (-r["units_improved"],
                                -(r["mean_seq_gain"] or 0),
                                -r["closed_recipes_using_it"]))
        return {"fixers": out[:limit], "count": len(out),
                "method": "seq_exact delta of the same unit with vs without the fixer in its "
                          "post chain; closed_recipes_using_it is correlation, not proof"}
    finally:
        con.close()


# ------------------------------------------------------------------ TU declarations

_DECL_START = re.compile(r"^(typedef\b|struct\b|union\b|enum\b|extern\b)")
_IDENT = re.compile(r"^[A-Za-z_]\w*")


def _declarations(text: str, limit: int = 40) -> list[str]:
    """Top-level declaration blocks, brace-counted, before the first function definition."""
    out: list[str] = []
    lines = text.splitlines()
    i = 0
    depth = 0
    block: list[str] = []
    while i < len(lines) and len(out) < limit:
        line = lines[i]
        stripped = line.strip()
        if not block and not _DECL_START.match(stripped):
            if stripped.endswith("(") or re.match(r"^[A-Za-z_].*\)\s*\{$", stripped):
                break  # first function body: declarations are over
            i += 1
            continue
        if not block:
            block = [line]
            depth = line.count("{") - line.count("}")
            if depth <= 0 and (stripped.endswith(";") or stripped.endswith("}")):
                out.append("\n".join(block).strip())
                block = []
                i += 1
                continue
        else:
            block.append(line)
            depth += line.count("{") - line.count("}")
            if depth <= 0:
                out.append("\n".join(block).strip())
                block = []
        i += 1
    return out


def tu_decls(unit: str, limit: int = 60) -> dict:
    """Declaration context already proven by matched members of this unit's TU cluster."""
    module, name = _split(unit)
    key = unit_key(module, name)
    con = connect()
    try:
        clusters = [r[0] for r in con.execute(
            "SELECT DISTINCT cluster FROM tu_cluster WHERE units LIKE ?", (f'%"{key}"%',))]
        if not clusters:
            return {"unit": key, "cluster": None, "declarations": [],
                    "reason": "this unit is not in a tu_cluster row"}
        members: list[str] = []
        for cluster in clusters:
            for r in con.execute("SELECT units FROM tu_cluster WHERE cluster=?", (cluster,)):
                members.extend(_json_list(r["units"]))
        peers = []
        for member in members:
            m, n = _split(member)
            row = con.execute("SELECT status, c_path FROM unit WHERE module=? AND name=?",
                              (m, n)).fetchone()
            if not row:
                continue
            peers.append({"unit": member, "status": row["status"], "src": row["c_path"],
                          "self": member == key})
        seen: dict[str, dict] = {}
        for peer in peers:
            if not peer["src"]:
                continue
            path = ROOT / peer["src"]
            if not path.is_file():
                continue
            try:
                text = path.read_text(errors="replace")
            except OSError:
                continue
            for decl in _declarations(text):
                norm = re.sub(r"\s+", " ", decl)
                if norm not in seen:
                    seen[norm] = {"text": decl, "from": peer["unit"], "src": peer["src"],
                                  "status": peer["status"]}
        decls = list(seen.values())
        return {"unit": key, "cluster": clusters[0], "member_count": len(members),
                "peers": peers, "declarations": decls[:limit], "count": len(decls)}
    finally:
        con.close()


# ------------------------------------------------------------------ demand

def demand(limit: int = 30) -> dict:
    """Where the open bytes are, which fixer would move them, and whether that fixer works."""
    con = connect()
    try:
        _ensure_index(con)
        walls = [dict(r) for r in con.execute(
            "SELECT wall, COUNT(*) AS units, SUM(text_size) AS bytes FROM reuse_index "
            "WHERE status != 'matched' AND wall IS NOT NULL GROUP BY wall "
            "ORDER BY bytes DESC LIMIT ?", (limit,))]
        yield_rows = {r["fixer"]: r for r in fixer_yield()["fixers"]}
        try:
            import handlers.protofast as PF  # noqa: PLC0415
            class_fixers = {k: list(v) for k, v in PF._CLASS_FIXERS.items()}
        except Exception:  # noqa: BLE001
            class_fixers = {}
        for row in walls:
            fixes = WALL_FIXERS.get(row["wall"]) or class_fixers.get(row["wall"], [])
            row["candidate_fixers"] = [
                {"fixer": f,
                 "units_improved": (yield_rows.get(f) or {}).get("units_improved"),
                 "closed_recipes": (yield_rows.get(f) or {}).get("closed_recipes_using_it")}
                for f in fixes]
        # `tool_audit.norm_sha256` is per path, so grouping it never finds a duplicate.
        # `tool_func_dup` is the table that already recorded the shared-function groups.
        dup = []
        try:
            for r in con.execute("SELECT func_name, n_files, files FROM tool_func_dup "
                                 "ORDER BY n_files DESC LIMIT 10"):
                dup.append({"function": r["func_name"], "copies": r["n_files"],
                            "files": (r["files"] or "")[:200]})
        except sqlite3.OperationalError:
            dup = []
        # The replacement queue for the standing dispatch policy: one call answers "what
        # should the next lane take", excluding units another lane already holds.
        held = {r[0] for r in con.execute("SELECT unit FROM lane_claim")}
        try:
            import unit_sections as _US  # noqa: PLC0415
            held |= set(_US.KNOWN_BUILD_BREAKING)      # cannot install whatever the body says
        except Exception:  # noqa: BLE001
            pass
        # A "potentially exhausted" finding means a lane already hit the wall without a new
        # lever; the standing policy forbids re-dispatching it blind. Record WHY each unit is
        # withheld so a vanished row is explainable instead of an unstable queue.
        withheld: dict[str, str] = {}
        # A lane RELEASES its claims at lane_finish, before its manifest is installed. In that
        # window the unit looks free and a replacement lane was dispatched onto it (lane43's
        # bonus twin fn_80181748 was also given to lane45; lane43's submit was then refused
        # because lane45 held a live lease). Treat an ok=true row in any lane manifest that
        # the census does not yet call matched as held.
        matched_units = {f"{r[0]}:{r[1]}" for r in con.execute(
            "SELECT module, name FROM unit WHERE status='matched'")}
        for path in sorted((ROOT / "scratch" / "work").glob("w_*/manifest*.json")):
            if ".land" in path.name or ".close" in path.name:
                continue
            try:
                rows = json.loads(path.read_text())
            except (OSError, ValueError):
                continue
            if not isinstance(rows, list):
                continue
            for row in rows:
                if not isinstance(row, dict) or not row.get("ok"):
                    continue
                unit = row.get("unit") or ""
                if not unit:
                    continue
                if ":" not in unit:
                    unit = f"{row.get('module') or 'main'}:{unit}"
                if unit in matched_units:
                    continue          # already installed; the census is the source of truth
                if unit not in held:
                    held.add(unit)
                    withheld.setdefault(unit, f"closed by a lane manifest ({path.parent.name})")
        for (u,) in con.execute("SELECT unit FROM lane_claim"):
            withheld[u] = "claimed by a live lane"
        for (u,) in con.execute("SELECT DISTINCT module || ':' || unit FROM finding_unit "
                                "WHERE claim LIKE '%otentially exhausted%'"):
            withheld.setdefault(u, "a finding marks it potentially exhausted")
        held |= set(withheld)
        rank = {
            "fixer chain (size equal, multiset equal)": 0,
            "diff_report: residual classes on the size-equal body": 1,
            "finish the stored body (size differs)": 3,
            "hand-finish a stored candidate source (never measured)": 4,
            "cold lift (sibling windows exist)": 5,
            "cold lift": 6,
        }
        next_units = []
        for row in con.execute(
                "SELECT r.unit, r.module, COALESCE(u.status, r.status) AS status, "
                "r.text_size, r.seq_exact, r.size_equal, r.next_action, r.twin_partner, "
                "r.sib_redundant FROM reuse_index r "
                "JOIN unit u ON (u.module || ':' || u.name) = r.unit "
                "WHERE u.status != 'matched' AND r.text_size > 0 "
                "ORDER BY r.text_size DESC"):
            if row["unit"] in held:
                continue
            action = row["next_action"] or ""
            if action.startswith("asm transcription"):
                bucket = 7
            elif row["twin_partner"]:
                bucket = 2
            else:
                bucket = rank.get(action, 6)
            if row["status"] == "needs-tu":
                bucket += 10     # reconstructable, but cannot install until the TU is joined
            next_units.append({"unit": row["unit"], "bucket": bucket,
                               "text_size": row["text_size"],
                               "seq_exact": row["seq_exact"],
                               "action": action, "twin_partner": row["twin_partner"]})
        next_units.sort(key=lambda r: (r["bucket"], -(r["seq_exact"] or -1),
                                       -r["text_size"]))
        # A lane told to take "the two largest free" had to hand-join lane_claims and eyeball
        # sizes. Answer it directly.
        for r in next_units:
            r["free"] = True
        largest_free = sorted(
            (r for r in next_units
             if not (r.get("action") or "").startswith("asm transcription")),
            key=lambda r: -r["text_size"])[:15]
        # Dispatch policy: smallest first. A small unit closes faster and the unit count is
        # what the board counts, so the standing queue order is ascending size, with
        # near-misses (>= 85 seq) ahead of equally sized cold lifts.
        smallest_free = sorted(
            (r for r in next_units
             if not (r.get("action") or "").startswith("asm transcription")
             and (r.get("text_size") or 0) > 0),
            key=lambda r: (r["text_size"], -(r["seq_exact"] or -1)))[:20]
        # Throughput view: the smallest open units whose stored body is already close. A lane
        # closing four 200 B units moves the unit count faster than one 12 KB unit at 60 %, and
        # these are the ones most likely to close.
        near_miss = sorted((r for r in next_units
                            if (r["seq_exact"] or 0) >= 85 and r["text_size"] <= 512),
                           key=lambda r: (r["text_size"], -(r["seq_exact"] or 0)))[:15]
        total_tools = con.execute("SELECT COUNT(*) FROM tool").fetchone()[0]
        files = len(list((ROOT / "tools").glob("*.py")))
        return {"walls": walls, "duplicate_tool_groups": dup,
                "duplicate_group_count": len(dup), "next_units": next_units[:30],
                "largest_free": largest_free,
                "smallest_free": smallest_free,
                "smallest_free_means": ("open units ascending by size (near-misses first within "
                                        "a size); this is the standing dispatch order"),
                "withheld": [{"unit": k, "why": v} for k, v in sorted(withheld.items())][:40],
                "largest_free_means": ("the same queue sorted by size, largest first, with "
                                       "units a lane holds already excluded"),
                "near_miss": near_miss,
                "near_miss_means": ("open units <= 512 B whose stored body is already >= 85 "
                                    "seq_exact, smallest first: the cheapest closes"),
                "tool_rows": total_tools, "tool_files": files}
    finally:
        con.close()


# ------------------------------------------------------------------ transplant

def _text_relocs(obj: Path) -> list[str]:
    import match as M  # noqa: PLC0415
    rel = M.relocations(obj)
    # `relocations()` keys by the section name after `.rela`: "text" for an object whose
    # section is `.text`, but dtk's split objects name the section `.text` and some helpers
    # keep the dot. Ask for both.
    return list(rel.get("text") or rel.get(".text") or [])


def _text_bytes(obj: Path) -> bytes:
    import match as M  # noqa: PLC0415
    return (M.section_bytes(obj) or {}).get(".text") or b""


def _func_names(obj: Path) -> list[str]:
    """Global FUNC symbols defined in `.text`, in address order."""
    import match as M  # noqa: PLC0415
    text = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-sW", str(obj)]).stdout
    out = []
    for line in text.splitlines():
        parts = line.split()
        if len(parts) < 8 or not parts[0].endswith(":"):
            continue
        if parts[3] != "FUNC" or parts[4] != "GLOBAL":
            continue
        name = parts[7]
        if not name or name == "UND":
            continue
        try:
            value = int(parts[1], 16)
        except ValueError:
            value = 0
        out.append((value, name))
    return [name for _value, name in sorted(out)]


def _all_symbol_names(obj: Path) -> set[str]:
    """Every name in the object's symbol table, defined or referenced."""
    import match as M  # noqa: PLC0415
    text = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-sW", str(obj)]).stdout
    out = set()
    for line in text.splitlines():
        parts = line.split()
        if len(parts) < 8 or not parts[0].endswith(":"):
            continue
        name = parts[7]
        if name and name != "UND":
            out.add(name)
    return out


def _symbol_pairs(rela: list[str], relb: list[str]) -> tuple[dict[str, str], list[str]]:
    """Map A's relocation symbols onto B's at the same offset and type.

    The `.text` bytes are identical, so a relocation at offset O with type T in A corresponds
    to the relocation at offset O with type T in B. If the sequences disagree the pair is not a
    transplant, and this returns the reason instead of a partial map.
    """
    def parse(line: str):
        parts = line.split()
        if len(parts) < 3:
            return None
        off, typ, sym = parts[0], parts[1], parts[2]
        name, _, addend = sym.partition("+")
        return off, typ, name, addend

    a = [parse(x) for x in rela]
    b = [parse(x) for x in relb]
    if len(a) != len(b):
        return {}, [f"relocation count differs: {len(a)} vs {len(b)}"]
    out: dict[str, str] = {}
    bad: list[str] = []
    for pa, pb in zip(a, b):
        if pa is None or pb is None:
            continue
        if pa[0] != pb[0] or pa[1] != pb[1]:
            bad.append(f"{pa[0]} {pa[1]} vs {pb[0]} {pb[1]}")
            continue
        if pa[2] == pb[2]:
            continue
        if pa[3] != pb[3]:
            bad.append(f"{pa[2]}+{pa[3]} vs {pb[2]}+{pb[3]} (addend differs)")
            continue
        prev = out.get(pa[2])
        if prev is not None and prev != pb[2]:
            bad.append(f"{pa[2]} maps to both {prev} and {pb[2]}")
            continue
        out[pa[2]] = pb[2]
    return out, bad[:10]


def _rewrite(text: str, mapping: dict[str, str]) -> tuple[str, list[str], list[str]]:
    """Replace identifiers by the mapping; report identifiers that look like this module."""
    used: list[str] = []
    # longest first so `lbl_19_bss_120` wins over a shorter prefix
    for old in sorted(mapping, key=len, reverse=True):
        new = mapping[old]
        pattern = re.compile(r"\b" + re.escape(old) + r"\b")
        n = len(pattern.findall(text))
        if n:
            text = pattern.sub(new, text)
            used.append(f"{old}->{new} x{n}")
    return text, used, []


def _carry_recipe(fm: str, fn: str, module: str, name: str) -> dict:
    """The donor's compiler, flags and the post chain that actually closed it.

    A transplant is a claim about the SOURCE, but the source only scores when it is built the
    way the donor was: the twin's registered recipe is usually absent (nothing was ever
    installed) and the donor's chain is the half of the record that made its body exact.
    Without this, a byte-identical twin measured 71.93 % while the donor it was copied from
    measured 100 % under GC/1.3.2 plus a 32 kB fixer chain.

    The chain's object paths name the DONOR unit, and `_retarget_post` only rewrites paths that
    match the target's own spelling - so they are rewritten here, donor spelling to target
    spelling, in both the src and obj form (REL and main layouts).
    """
    conf = ROOT / "config" / "GF7E01"

    def _load(fn_: str) -> dict:
        try:
            return json.loads((conf / fn_).read_text())
        except (OSError, ValueError):
            return {}

    mw, flags_map = _load("unit_mw.json"), _load("unit_flags.json")
    compiler = mw.get(f"{fm}:{fn}") or mw.get(fn)
    flags = flags_map.get(f"{fm}:{fn}") or flags_map.get(fn)
    post = _load("unit_post.json").get(f"{fm}:{fn}") or _load("unit_post.json").get(fn) or ""
    if not post:
        # The registered chain is the build's; the chain that MEASURED the donor's best body
        # is often longer (a lane's repair pass). Prefer the registered one, else the shortest
        # stored chain among the donor's best-scoring rows - shortest because it is the
        # cheapest chain that still reached the same score.
        try:
            con = connect()
            try:
                row = con.execute(
                    "SELECT post FROM body_measure WHERE unit=? AND coalesce(post,'')!='' "
                    "  AND seq_exact=(SELECT max(seq_exact) FROM body_measure WHERE unit=?) "
                    "ORDER BY length(post) ASC LIMIT 1", (f"{fm}:{fn}", f"{fm}:{fn}")).fetchone()
            finally:
                con.close()
            post = (row["post"] if row else "") or ""
        except Exception:  # noqa: BLE001 - a missing chain is not a reason to refuse
            post = ""
    if post:
        for old, new in (
            (f"build/GF7E01/{fm}/src/{fn}.o", f"build/GF7E01/{module}/src/{name}.o"),
            (f"build/GF7E01/{fm}/obj/{fn}.o", f"build/GF7E01/{module}/obj/{name}.o"),
            (f"build/GF7E01/src/{fn}.o", f"build/GF7E01/src/{name}.o"),
            (f"build/GF7E01/obj/{fn}.o", f"build/GF7E01/obj/{name}.o"),
        ):
            post = post.replace(old, new)
    return {"compiler": compiler, "flags": flags, "post": post,
            "from": f"{fm}:{fn}", "carried_post_bytes": len(post)}


def transplant(unit: str, from_unit: str | None = None, out_dir: str | None = None,
               measure: bool = True, write: bool = True) -> dict:
    """Rewrite an installed sibling's source for `unit` and measure it.

    Refusals are the point: identical `.text` and an exact relocation pairing are required
    before a single token is substituted, and the result is reported with its measured tuple
    whether or not it installs.
    """
    import match as M  # noqa: PLC0415
    import paths as P  # noqa: PLC0415

    module, name = _split(unit)
    key = unit_key(module, name)
    con = connect()
    try:
        if not from_unit:
            options = _transplant_options(con, key)
            if not options.get("available"):
                return {"unit": key, "ok": False, "reason": options.get("reason"),
                        "candidates": []}
            from_unit = options["candidates"][0]["from"]
        src_row = None
        fm, fn = _split(from_unit)
        if from_unit == key:
            return {"unit": key, "ok": False, "reason": "from_unit equals unit"}
        row = con.execute("SELECT status, c_path FROM unit WHERE module=? AND name=?",
                          (fm, fn)).fetchone()
        if row:
            src_row = {"status": row["status"], "src": row["c_path"]}
    finally:
        con.close()
    if not src_row or not src_row["src"]:
        return {"unit": key, "ok": False, "from": from_unit,
                "reason": "the source unit has no installed source (c_path)"}
    src_path = ROOT / src_row["src"]
    if not src_path.is_file():
        return {"unit": key, "ok": False, "from": from_unit,
                "reason": f"source file missing: {src_row['src']}"}
    from_obj = M.unit_paths(fm, fn)["retail"]
    to_obj = M.unit_paths(module, name)["retail"]
    ta, tb = _text_bytes(from_obj), _text_bytes(to_obj)
    if not ta or not tb:
        return {"unit": key, "ok": False, "from": from_unit,
                "reason": "a retail .text section is missing"}
    if ta != tb:
        return {"unit": key, "ok": False, "from": from_unit,
                "reason": f"retail .text differs ({len(ta)} vs {len(tb)} B); not a twin"}
    mapping, bad = _symbol_pairs(_text_relocs(from_obj), _text_relocs(to_obj))
    # A defined function is never referenced by a relocation in its own object, so the export
    # name has to be paired separately or the rewritten source still defines the sibling's name.
    funcs_a, funcs_b = _func_names(from_obj), _func_names(to_obj)
    if len(funcs_a) == len(funcs_b):
        for a, b in zip(funcs_a, funcs_b):
            if a != b:
                mapping[a] = b
    elif funcs_a or funcs_b:
        bad.append(f"defined function count differs: {funcs_a} vs {funcs_b}")
    if bad:
        return {"unit": key, "ok": False, "from": from_unit,
                "reason": "relocation pairs do not line up", "conflicts": bad}
    text = src_path.read_text(errors="replace")
    rewritten, used, _unmapped = _rewrite(text, mapping)
    # A module-qualified identifier of the source module left in the text is a mapping hole -
    # unless the target object genuinely carries that name too (twins in the same module
    # share helpers). Check the target's own symbol table rather than trusting the prefix.
    prefix = re.escape(fm)
    leftovers = sorted(set(re.findall(
        rf"\b(?:fn|lbl|jumptable)_{prefix}_[A-Za-z0-9_]+\b", rewritten)))
    if leftovers:
        known = set(mapping.keys()) | set(mapping.values()) | _all_symbol_names(to_obj)
        unknown = [name for name in leftovers if name not in known]
        if unknown:
            return {"unit": key, "ok": False, "from": from_unit,
                    "reason": "unmapped identifiers of the source module remain",
                    "unmapped": unknown[:10]}
    dest_dir = (ROOT / (out_dir or f"scratch/work/w_transplant/{name}"))
    # Keep the extension the target unit needs (extab => .cp); a hardcoded .c compiled a
    # C++ twin in C and could miss the exception tables.
    try:
        import match as _M  # noqa: PLC0415
        _sfx = _M.stage_suffix(module, name, rewritten)
    except Exception:  # noqa: BLE001
        _sfx = ".c"
    dest = dest_dir / f"from_{fn}{_sfx}"
    if write:
        dest_dir.mkdir(parents=True, exist_ok=True)
        dest.write_text(rewritten)
    result = {"unit": key, "from": from_unit, "ok": False, "candidate": str(dest.relative_to(ROOT)),
              "text_equal": True, "symbols_mapped": len(mapping), "rewrites": used[:12],
              "source": src_row["src"]}
    if not measure:
        result["ok"] = True
        result["measured"] = None
        return result
    import handlers.lanes as L  # noqa: PLC0415
    from pathlib import Path as _P  # noqa: PLC0415

    recipe = _carry_recipe(fm, fn, module, name)
    result["recipe"] = {"compiler": recipe["compiler"], "flags": recipe["flags"],
                        "post_bytes": recipe["carried_post_bytes"], "from": recipe["from"]}
    try:
        out = L.prepare_candidate(key, str(dest.relative_to(ROOT)), recipe["compiler"],
                                  recipe["flags"], recipe["post"])
    except Exception as exc:  # noqa: BLE001
        result["reason"] = f"compile failed: {type(exc).__name__}: {exc}"
        return result
    result["built"] = bool(out.get("built"))
    if not out.get("built"):
        result["reason"] = "candidate does not compile"
        result["log"] = (out.get("error") or "")[-600:]
        return result
    import body_report as BR  # noqa: PLC0415
    import unit_sections as US  # noqa: PLC0415

    m = BR.metrics(_P(out["obj"]), _P(out["retail"]))
    ok, reasons = US.verdict(key, str(dest.relative_to(ROOT)), out, "")
    result["measured"] = {"size": m["size"], "seq_exact": m["seq_exact"],
                          "folded_exact": m["folded_exact"],
                          "multiset_equal": m["multiset_equal"],
                          "reloc_equal": (out.get("score") or {}).get("reloc_equal")}
    result["installable"] = bool(ok)
    result["not_installable"] = reasons[:4]
    result["ok"] = bool(ok)
    return result


# ------------------------------------------------------------------ CLI

def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    b = sub.add_parser("build")
    b.add_argument("--limit", type=int, default=0)
    u = sub.add_parser("unit")
    u.add_argument("unit")
    s = sub.add_parser("shape-open")
    s.add_argument("--limit", type=int, default=0)
    d = sub.add_parser("dead-end")
    d.add_argument("unit")
    sub.add_parser("fixer-yield")
    t = sub.add_parser("tu-decls")
    t.add_argument("unit")
    sub.add_parser("demand")
    x = sub.add_parser("transplant")
    x.add_argument("unit")
    x.add_argument("--from", dest="from_unit")
    x.add_argument("--no-measure", action="store_true")
    a = ap.parse_args(argv)
    if a.cmd == "build":
        out = build(a.limit)
        if out.get("units"):
            print(json.dumps(out, indent=1))
    elif a.cmd == "unit":
        out = unit(a.unit)
    elif a.cmd == "shape-open":
        out = shape_open(a.limit)
    elif a.cmd == "dead-end":
        out = dead_end(a.unit)
    elif a.cmd == "fixer-yield":
        out = fixer_yield()
    elif a.cmd == "tu-decls":
        out = tu_decls(a.unit)
    elif a.cmd == "demand":
        out = demand()
    else:
        out = transplant(a.unit, a.from_unit, measure=not a.no_measure)
    print(json.dumps(out, indent=1, default=str))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
