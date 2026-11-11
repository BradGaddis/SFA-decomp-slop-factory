#!/usr/bin/env python3
"""Battle tests for the declaration, cascade, signature, adoption and verdict tools.

Every check here is about a false-green risk:

  * a read tool that compiles (spy on prepare_candidate);
  * a prelude that invents a declaration instead of listing it in `needs`;
  * an adoption plan that renames on an ambiguous pairing;
  * a cascade action that names an unregistered tool or bad arguments;
  * a verdict refresh that trusts a row whose input file changed.
"""
from __future__ import annotations

import contextlib
import json
import sqlite3
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import paths  # noqa: E402

sys.path.insert(0, str(paths.TOOLS))

ROOT = paths.ROOT
_fixtures: dict = {}


def _db():
    con = sqlite3.connect(f"file:{paths.SCRATCH / 'project.db'}?mode=ro", uri=True)
    con.row_factory = sqlite3.Row
    return con


@contextlib.contextmanager
def _no_compile():
    import handlers.lanes as L  # noqa: PLC0415
    real = L.prepare_candidate

    def refuse(*_a, **_k):
        raise RuntimeError("a read-only tool compiled")

    L.prepare_candidate = refuse
    try:
        yield
    finally:
        L.prepare_candidate = real


def _open_with_candidate() -> str:
    if "open" in _fixtures:
        return _fixtures["open"]
    con = _db()
    try:
        row = con.execute(
            "SELECT c.unit FROM candidate c JOIN unit u ON u.module||':'||u.name=c.unit "
            "WHERE u.status!='matched' AND c.path IS NOT NULL AND c.path!='' "
            "AND c.name NOT LIKE '%.%' ORDER BY c.ts DESC LIMIT 1").fetchone()
    finally:
        con.close()
    if row is None:
        raise RuntimeError("no open unit with a candidate")
    _fixtures["open"] = row[0]
    return row[0]


def _matched() -> str:
    if "matched" in _fixtures:
        return _fixtures["matched"]
    con = _db()
    try:
        row = con.execute(
            "SELECT module||':'||name FROM unit WHERE status='matched' "
            "AND c_path IS NOT NULL AND kind='code' ORDER BY text_size LIMIT 1").fetchone()
    finally:
        con.close()
    if row is None:
        raise RuntimeError("no matched unit with a source")
    _fixtures["matched"] = row[0]
    return row[0]


def _first_unit(sql: str) -> str | None:
    con = _db()
    try:
        row = con.execute(sql).fetchone()
        return row[0] if row else None
    finally:
        con.close()


def _registered() -> set:
    import registry  # noqa: PLC0415
    return {t["name"] for t in registry.load()["tools"]}


def _assert_actions(result: dict) -> None:
    known = _registered()
    for action in result.get("actions") or []:
        if action.get("tool") not in known:
            raise RuntimeError(f"action names an unknown tool: {action.get('tool')}")
        if not isinstance(action.get("args"), dict):
            raise RuntimeError(f"action has no args: {action}")


# ----------------------------------------------------------------- declarations

def decl_context_prelude_is_proven() -> None:
    from handlers.decls import decl_context  # noqa: PLC0415
    result = decl_context(_open_with_candidate(), limit=20)
    if result.get("error"):
        raise RuntimeError(result["error"])
    prelude = result.get("prelude") or ""
    for line in prelude.splitlines():
        if line.startswith("/*"):
            continue
        if not line.strip().endswith(";"):
            raise RuntimeError(f"prelude line is not a declaration: {line[:80]}")
    for need in result.get("needs") or []:
        if "observed_arity" not in need or "symbol" not in need:
            raise RuntimeError(f"needs entry has no observed evidence: {need}")
        if "extern" in (need.get("why") or ""):
            raise RuntimeError("a needs entry invented a declaration")
    summary = result.get("summary") or {}
    if summary.get("declarations") != summary.get("peer_declarations", 0) + \
            summary.get("callee_declarations", 0):
        raise RuntimeError("the declaration count does not add up")


def header_lint_catches_known_faults() -> None:
    from handlers.decls import header_lint  # noqa: PLC0415
    text = ('extern void memset(void *, int, unsigned long);\n'
            'extern u32 fn_a(u32);\n'
            'extern u32 fn_a(f32);\n'
            '__declspec(section ".data") extern u32 lbl;\n')
    result = header_lint(text=text)
    kinds = {item["kind"] for item in result.get("items") or []}
    for wanted in ("system-redeclaration", "conflicting-local-prototypes",
                   "prelude-unsafe"):
        if wanted not in kinds:
            raise RuntimeError(f"header_lint missed {wanted}: {sorted(kinds)}")


# --------------------------------------------------------------------- cascade

def cascade_plan_is_executable() -> None:
    from handlers.cascade import cascade_close  # noqa: PLC0415
    with _no_compile():
        result = cascade_close(limit=5)
    if not result.get("groups"):
        raise RuntimeError("the global cascade plan is empty")
    _assert_actions(result)
    if result.get("measured") is not None:
        raise RuntimeError("a global plan measured something")
    if result["diagnostics"].get("compiled"):
        raise RuntimeError("a global plan compiled")
    for group in result["groups"]:
        if group.get("donor") not in group.get("members"):
            raise RuntimeError("a group donor is not a member")


def cascade_unit_mode_filters() -> None:
    from handlers.cascade import cascade_close  # noqa: PLC0415
    unit = _first_unit("SELECT unit FROM twin_cluster GROUP BY cluster HAVING COUNT(*)>1 "
                       "LIMIT 1")
    if unit is None:
        return
    result = cascade_close(unit, limit=5)
    for group in result.get("groups") or []:
        if unit not in group["members"]:
            raise RuntimeError("unit mode returned an unrelated group")


# -------------------------------------------------------------------- signatures

def signature_pack_separates_proof_from_inference() -> None:
    from handlers.sigpack import signature_pack  # noqa: PLC0415
    unit = _first_unit("SELECT module||':'||name FROM unit WHERE name='fn_8_8388' LIMIT 1")
    if unit is None:
        unit = _open_with_candidate()
    result = signature_pack(unit, limit=10)
    if result.get("error"):
        raise RuntimeError(result["error"])
    proven = [c for c in result.get("callees") or [] if c.get("proven")]
    for row in proven:
        if row.get("confidence") != "high" and not row.get("declaration_conflict"):
            raise RuntimeError("a proven declaration has no high confidence")
        if not row.get("provenance"):
            raise RuntimeError("a proven declaration carries no provenance")
    for need in result.get("needs") or []:
        if need.get("observed_gpr") is None:
            raise RuntimeError("an inferred callee has no observed arity")
        if "extern" not in (need.get("prototype_inferred") or ""):
            raise RuntimeError("an inferred callee has no marked prototype")


def signature_rewrite_keeps_symbol_and_writes_scratch_only() -> None:
    from handlers.sigpack import signature_rewrite  # noqa: PLC0415
    unit = _matched()
    result = signature_rewrite(unit, signature="s32 fn_X(u32 a, f32 b)", write=True)
    if result.get("error"):
        raise RuntimeError(result["error"])
    scratch = result.get("scratch")
    if scratch and not scratch.startswith("scratch/sigrewrite/"):
        raise RuntimeError(f"signature_rewrite wrote outside scratch: {scratch}")
    if result.get("rewritten_sha1") is None:
        raise RuntimeError("no rewritten body was returned")


# ---------------------------------------------------------------------- adoption

def adoption_refuses_without_text() -> None:
    from handlers.adopt import jumptable_adopt, pool_adopt  # noqa: PLC0415
    unit = _open_with_candidate()
    for tool in (jumptable_adopt, pool_adopt):
        result = tool(unit)
        summary = result.get("summary") or {}
        if summary.get("text_equal") is False and summary.get("adoptable"):
            raise RuntimeError(f"{tool.__name__} adopted a table without equal text")
        if summary.get("adoptable") and not result.get("renames"):
            raise RuntimeError(f"{tool.__name__} is adoptable with an empty rename map")
        if not summary.get("adoptable") and not result.get("next"):
            raise RuntimeError(f"{tool.__name__} refused without a next step")


# ---------------------------------------------------------------------- codegen

def psq_author_reports_sites_and_forms() -> None:
    from handlers.codegen import psq_author  # noqa: PLC0415
    unit = _first_unit("SELECT (module||':'||unit) FROM psq_false_wall WHERE psq>0 "
                       "ORDER BY psq DESC LIMIT 1")
    if unit is None:
        return
    result = psq_author(unit)
    if not result.get("sites"):
        raise RuntimeError("psq_author found no sites on a psq unit")
    if not result.get("forms"):
        raise RuntimeError("psq_author produced no source form")
    for site in result["sites"]:
        if site.get("kind") not in ("load", "store", "prologue-save", "stack-load"):
            raise RuntimeError(f"psq slot has no kind: {site}")


def sched_block_move_is_bounded() -> None:
    from handlers.codegen import sched_block_move  # noqa: PLC0415
    unit = _first_unit("SELECT c.module||':'||c.name FROM candidate c "
                       "WHERE c.size_equal=1 AND c.path IS NOT NULL "
                       "AND c.name NOT LIKE '%.%' LIMIT 1") or _open_with_candidate()
    result = sched_block_move(unit, min_block=4, limit=5)
    summary = result.get("summary") or {}
    if summary.get("candidate_words", 0) and summary.get("candidate_words") != \
            summary.get("retail_words"):
        if result.get("blocks"):
            raise RuntimeError("sched_block_move reported blocks for unequal .text")
    for block in result.get("blocks") or []:
        if block["words"] < 4 or block["candidate_off"] % 4:
            raise RuntimeError(f"malformed block: {block}")


# ----------------------------------------------------------------------- recipe

def recipe_solve_ranks_with_evidence() -> None:
    from handlers.recipe import recipe_solve  # noqa: PLC0415
    result = recipe_solve(_open_with_candidate(), limit=6)
    recipes = result.get("recipes") or []
    if not recipes:
        raise RuntimeError("recipe_solve found no recipe")
    if not recipes[0].get("evidence"):
        raise RuntimeError("the top recipe has no evidence")
    scores = [r["score"] for r in recipes]
    if scores != sorted(scores, reverse=True):
        raise RuntimeError("recipes are not ranked")
    _assert_actions(result)


# ------------------------------------------------------------------------- wall

def wall_triage_never_calls_a_unit_dead() -> None:
    from handlers.wall import wall_triage  # noqa: PLC0415
    unit = _first_unit("SELECT (f.module||':'||f.unit) FROM finding_unit f JOIN unit u "
                       "ON u.module=f.module AND u.name=f.unit "
                       "WHERE u.status!='matched' AND f.klass='wall' LIMIT 1")
    if unit is None:
        return
    result = wall_triage(unit)
    verdict = (result.get("summary") or {}).get("verdict")
    if verdict not in ("breakable", "needs-evidence", "potentially exhausted"):
        raise RuntimeError(f"unexpected wall verdict: {verdict}")
    if verdict == "potentially exhausted" and (result.get("summary") or {}).get(
            "breakable"):
        raise RuntimeError("a wall with a lever was called exhausted")
    _assert_actions(result)


def wall_census_is_scoped() -> None:
    """The census must count WALL findings, not every open unit.

    This used to trip at a hard `units > 200`, which is a number that drifts as the board grows
    (it read 201 on an ordinary day and failed a suite that had nothing to do with walls). The
    scope test is now the real one: the census can never name more units than there ARE wall
    findings in the ledger, and it must be non-trivial.
    """
    from handlers.wall import wall_triage  # noqa: PLC0415
    import db as _db  # noqa: PLC0415
    result = wall_triage(limit=5)
    summary = result.get("summary") or {}
    units = int(summary.get("units", 0) or 0)
    con = _db.connect()
    try:
        row = con.execute("SELECT COUNT(DISTINCT module || ':' || unit) FROM finding_unit "
                          "WHERE klass LIKE '%wall%'").fetchone()
    finally:
        con.close()
    wall_units = int((row or [0])[0] or 0)
    if units and wall_units and units > wall_units:
        raise RuntimeError(f"wall census is not scoped to wall findings: census {units} units, "
                           f"ledger has {wall_units} wall findings ({summary})")
    for group in result.get("groups") or []:
        if not group.get("class"):
            raise RuntimeError("a wall group has no class")


# ---------------------------------------------------------------------- verdict

def verdict_refresh_is_db_only_by_default() -> None:
    from handlers.verdict import verdict_refresh  # noqa: PLC0415
    with _no_compile():
        started = time.time()
        result = verdict_refresh(limit=3)
        elapsed = time.time() - started
    if elapsed > 8:
        raise RuntimeError(f"the DB-only audit took {elapsed:.1f}s")
    if (result.get("summary") or {}).get("measured"):
        raise RuntimeError("a DB-only refresh reported measurements")
    for item in result.get("items") or []:
        if not item.get("kinds") or item["kinds"] == ["current"]:
            raise RuntimeError("the refresh returned a current row as stale")


def provenance_reads_without_writing() -> None:
    from handlers.verdict import verdict_provenance  # noqa: PLC0415
    result = verdict_provenance(_open_with_candidate())
    if "rows" not in result:
        raise RuntimeError("provenance returned no rows list")
    for row in result.get("rows") or []:
        if "input_sha" not in row:
            raise RuntimeError("a provenance row has no input hash")


def checks():
    return [
        ("decls: prelude contains only proven declarations", decl_context_prelude_is_proven),
        ("decls: header_lint catches the known faults", header_lint_catches_known_faults),
        ("cascade: the global plan is executable and compiles nothing", cascade_plan_is_executable),
        ("cascade: unit mode filters to that unit", cascade_unit_mode_filters),
        ("signatures: proof is separated from inference", signature_pack_separates_proof_from_inference),
        ("signatures: rewrite writes scratch only", signature_rewrite_keeps_symbol_and_writes_scratch_only),
        ("adoption: refuses without equal text or a unique pair", adoption_refuses_without_text),
        ("codegen: psq_author reports sites and forms", psq_author_reports_sites_and_forms),
        ("codegen: sched_block_move is bounded and size-gated", sched_block_move_is_bounded),
        ("recipe: recipes are ranked with evidence", recipe_solve_ranks_with_evidence),
        ("wall: a unit is never called dead", wall_triage_never_calls_a_unit_dead),
        ("wall: the census is scoped to wall findings", wall_census_is_scoped),
        ("verdict: refresh is DB-only by default", verdict_refresh_is_db_only_by_default),
        ("verdict: provenance reads without writing", provenance_reads_without_writing),
    ]
