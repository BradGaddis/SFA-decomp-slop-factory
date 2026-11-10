#!/usr/bin/env python3
"""Battle tests for the instruction glob and its learning loop.

Wired into tools/mcp/selftest.py.  Oracles are independent: the compiled object's own
instruction list (`insn_diff.instructions`), the database, and the efficacy ledger.

Budget: indexing two or three small retail units (no compiles), a handful of queries.
The candidate-scope index is covered by one unit, which compiles exactly one body.
"""
from __future__ import annotations

import contextlib
import json
import re
import sqlite3
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import paths  # noqa: E402

sys.path.insert(0, str(paths.TOOLS))

ROOT = paths.ROOT
FORBIDDEN_BUILD = re.compile(r"build_tree|configure\.py|install_units|integrate\.py|"
                             r"image_proof|(?:^|[/\\\s])ninja(?:$|[/\\\s])")
_fixture: dict | None = None


def _db():
    con = sqlite3.connect(f"file:{paths.SCRATCH / 'project.db'}?mode=ro", uri=True)
    con.row_factory = sqlite3.Row
    return con


def _glob():
    import handlers.glob as G  # noqa: PLC0415
    return G


def _match():
    import match as M  # noqa: PLC0415
    return M


def _split(unit: str) -> tuple[str, str]:
    module, _, name = unit.rpartition(":")
    return (module or "main"), name


@contextlib.contextmanager
def _spawn_guard():
    real = subprocess.Popen

    def guard(*args, **kwargs):
        cmd = args[0] if args else kwargs.get("args")
        text = " ".join(str(x) for x in cmd) if isinstance(cmd, (list, tuple)) else str(cmd)
        if FORBIDDEN_BUILD.search(text):
            raise RuntimeError(f"glob tool spawned a build: {text[:200]}")
        return real(*args, **kwargs)

    subprocess.Popen = guard
    try:
        yield
    finally:
        subprocess.Popen = real


def fixture() -> dict:
    """Three small retail units, indexed once, with their instruction oracles."""
    global _fixture  # noqa: PLW0603
    if _fixture is not None:
        return _fixture
    G, M = _glob(), _match()
    con = _db()
    try:
        rows = con.execute(
            "SELECT module, name, text_size FROM unit WHERE kind='code' "
            "AND text_size BETWEEN 40 AND 220 ORDER BY text_size ASC, name LIMIT 24"
        ).fetchall()
    finally:
        con.close()
    picked = []
    for row in rows:
        obj = M.retail_obj(row["name"], row["module"])
        if not obj.is_file():
            continue
        unit = f"{row['module']}:{row['name']}"
        insns = G._instructions(obj)
        if len(insns) < 6:
            continue
        picked.append({"unit": unit, "module": row["module"], "name": row["name"],
                       "obj": obj, "insns": insns})
        if len(picked) >= 3:
            break
    if not picked:
        raise RuntimeError("no small indexed decodable retail unit")
    with _spawn_guard():
        result = G.insn_index(scope="retail", units=[p["unit"] for p in picked])
    if result.get("failed"):
        raise RuntimeError(f"index refused a fixture unit: {result['failed'][:1]}")
    _fixture = {"units": picked, "index": result}
    return _fixture


def index_matches_the_object() -> None:
    fx = fixture()
    con = _db()
    try:
        for entry in fx["units"]:
            row = con.execute(
                "SELECT instructions FROM insn_index_state WHERE scope='retail' AND unit=?",
                (entry["unit"],)).fetchone()
            if row is None:
                raise RuntimeError(f"{entry['unit']} was not indexed")
            if row[0] != len(entry["insns"]):
                raise RuntimeError(f"{entry['unit']}: index has {row[0]} instructions, "
                                   f"object has {len(entry['insns'])}")
    finally:
        con.close()


def index_is_idempotent() -> None:
    fx = fixture()
    again = _glob().insn_index(scope="retail", units=[p["unit"] for p in fx["units"]])
    if again["indexed"] != 0 or again["current"] != len(fx["units"]):
        raise RuntimeError(f"a second index pass was not a no-op: {again}")


def literal_instruction_found_at_offset() -> None:
    fx = fixture()
    G = _glob()
    for entry in fx["units"]:
        for k in (0, len(entry["insns"]) // 2, len(entry["insns"]) - 1):
            text = entry["insns"][k]
            if any(mark in text for mark in ("@", "0x0")):
                pass  # reloc text is still the object's text; it must match literally
            result = G.insn_glob(pattern=text, unit=entry["unit"], record=False)
            offs = [m["off"] for m in result["diff"]["matches"]]
            if k * 4 not in offs:
                raise RuntimeError(f"{entry['unit']}: literal {text!r} not found at "
                                   f"0x{k * 4:X} (got {offs[:6]})")


def block_matches_consecutive_offsets() -> None:
    fx = fixture()
    G = _glob()
    for entry in fx["units"]:
        k = 1
        seq = "; ".join(entry["insns"][k:k + 3])
        result = G.insn_glob(pattern=seq, unit=entry["unit"], mode="block", record=False)
        offs = [m["off"] for m in result["diff"]["matches"]]
        if k * 4 not in offs:
            raise RuntimeError(f"{entry['unit']}: block not found at 0x{k * 4:X} ({offs[:6]})")
        # A sequence that cannot exist: the same block with the order reversed.
        reversed_seq = "; ".join(reversed(entry["insns"][k:k + 3]))
        bad = G.insn_glob(pattern=reversed_seq, unit=entry["unit"], mode="block",
                          record=False)
        if entry["insns"][k] != entry["insns"][k + 2] and bad["summary"]["matches"]:
            raise RuntimeError("a reversed block matched; block mode is not ordered")


def number_class_is_a_literal() -> None:
    fx = fixture()
    G = _glob()
    entry = next(e for e in fx["units"]
                 if any(re.search(r"-?(0x[0-9A-Fa-f]+|\d+)", t) for t in e["insns"]))
    for text in entry["insns"]:
        number = re.search(r"-?(0x[0-9A-Fa-f]+|\d+)", text)
        if not number:
            continue
        pattern = text[:number.start()] + "#" + text[number.end():]
        hit = G.insn_glob(pattern=pattern, unit=entry["unit"], record=False)
        if not any(m["text"] == text for m in hit["diff"]["matches"]):
            raise RuntimeError(f"# did not match the literal in {text!r}: {pattern!r}")
        # `#` must not accept a register where a number sits.
        bad_pattern = text[:number.start()] + "r9" + text[number.end():]
        bad = G.insn_glob(pattern=bad_pattern, unit=entry["unit"], record=False)
        if any(m["text"] == text for m in bad["diff"]["matches"]):
            raise RuntimeError(f"# accepted a register in {bad_pattern!r}")
        return
    raise RuntimeError("no numeric literal in the fixture to substitute")


def exact_matches_only_the_whole_body() -> None:
    fx = fixture()
    G = _glob()
    for entry in fx["units"]:
        whole = "; ".join(entry["insns"])
        hit = G.insn_glob(pattern=whole, unit=entry["unit"], mode="exact", record=False)
        if hit["summary"]["matches"] < 1:
            raise RuntimeError(f"{entry['unit']}: exact body did not match itself")
        short = whole.rsplit(";", 1)[0]
        miss = G.insn_glob(pattern=short, unit=entry["unit"], mode="exact", record=False)
        if miss["summary"]["matches"]:
            raise RuntimeError(f"{entry['unit']}: a truncated body matched in exact mode")


def pagination_is_honest() -> None:
    fx = fixture()
    G = _glob()
    result = G.insn_glob(pattern="blr", scope="retail", limit=1, record=False)
    if result["summary"]["returned"] > 1:
        raise RuntimeError("limit=1 returned more than one match")
    if not result.get("error") and result["summary"]["matches"] > 1:
        if not result["diagnostics"]["truncated"]:
            raise RuntimeError("a full page did not report truncation")
        second = G.insn_glob(pattern="blr", scope="retail", limit=1, offset=1,
                             record=False)
        if second["diff"]["matches"] and result["diff"]["matches"] and \
                second["diff"]["matches"][0] == result["diff"]["matches"][0]:
            raise RuntimeError("offset=1 returned the same row as offset=0")


def from_unit_seeds_a_pattern() -> None:
    fx = fixture()
    G = _glob()
    entry = fx["units"][0]
    result = G.insn_glob(from_unit=entry["unit"], mode="block", record=False)
    if result.get("error"):
        raise RuntimeError(f"seeded query failed: {result['error']}")
    if not result["diagnostics"].get("seeded"):
        raise RuntimeError("from_unit did not report the pattern it seeded")
    if result["summary"]["matches"] < 1:
        raise RuntimeError("the seeded pattern matched nothing in its own unit")


def module_without_index_fails_fast() -> None:
    result = _glob().insn_glob(pattern="blr", module="no_such_module")
    if not result.get("error") or "insn_index" not in result["error"]:
        raise RuntimeError(f"an unindexed module did not name the job to run: {result}")


def pattern_is_recorded_and_scored() -> None:
    fx = fixture()
    G = _glob()
    entry = fx["units"][0]
    text = entry["insns"][0]
    result = G.insn_glob(pattern=text, unit=entry["unit"], record=True)
    norm = result["summary"]["pattern"]
    con = _db()
    try:
        row = con.execute("SELECT uses FROM insn_pattern WHERE pattern=?", (norm,)).fetchone()
        if row is None or row[0] < 1:
            raise RuntimeError("the query was not recorded as a pattern")
        hit = con.execute("SELECT matches FROM insn_pattern_hit WHERE pattern=? AND unit=?",
                          (norm, entry["unit"])).fetchone()
        if hit is None or hit[0] < 1:
            raise RuntimeError("the pattern hit was not recorded for the unit")
    finally:
        con.close()
    listing = G.insn_patterns(limit=50)
    if not any(p["pattern"] == norm for p in listing["patterns"]):
        raise RuntimeError("insn_patterns did not list the recorded pattern")
    _cleanup_patterns([norm])


def auto_outcome_closes_a_suggestion() -> None:
    import handlers.efficacy as E  # noqa: PLC0415
    unit = "selftest:glob_outcome"
    made = E.suggestion_add("insn_glob", unit, "glob:selftest", {"t": 1}, 1, 1)
    got = E.auto_outcome(unit, [1, 1, 90.0, 90.0], "insn_glob",
                         previous=[0, 0, 80.0, 80.0])
    if not got or not got["improved"]:
        raise RuntimeError(f"an improving measurement did not close the suggestion: {got}")
    again = E.auto_outcome(unit, [1, 1, 95.0, 95.0], "insn_glob",
                           previous=[0, 0, 80.0, 80.0])
    if again is not None:
        raise RuntimeError("a closed suggestion was closed twice")
    con = sqlite3.connect(str(paths.SCRATCH / "project.db"))
    try:
        con.execute("DELETE FROM tool_outcome WHERE suggestion_id=?", (made["suggestion_id"],))
        con.execute("DELETE FROM tool_suggestion WHERE id=?", (made["suggestion_id"],))
        con.commit()
    finally:
        con.close()


def candidate_scope_compiles_one_body() -> None:
    fx = fixture()
    G = _glob()
    entry = fx["units"][0]
    with _spawn_guard():
        built = G.insn_index(scope="candidate", units=[entry["unit"]], candidate_limit=1)
    if built.get("failed"):
        raise RuntimeError(f"candidate index failed: {built['failed'][:1]}")
    result = G.insn_glob(pattern=entry["insns"][0], scope="both",
                         unit=entry["unit"], record=False)
    scopes = {m["scope"] for m in result["diff"]["matches"]}
    if "retail" not in scopes:
        raise RuntimeError("a both-scope query lost the retail match")
    if built["indexed"] and "candidate" not in scopes:
        raise RuntimeError("the candidate body was indexed but no candidate match returned")


def handlers_name_no_build_entry_point() -> None:
    import factory_ops as O  # noqa: PLC0415
    if "mcp/handlers/glob.py" not in O._FACTORY_MODULES:
        raise RuntimeError("the no-build audit does not scan handlers/glob.py")
    offenders = O.factory_build_offenders()
    if offenders:
        raise RuntimeError(f"build offenders in factory modules: {offenders}")


def glob_suggestion_closes_end_to_end() -> None:
    """The loop the tools exist for: a shape query surfaces an open unit, and a later
    improving measurement closes that suggestion through the oracle."""
    import handlers.efficacy as E  # noqa: PLC0415
    G = _glob()
    con = _db()
    try:
        row = con.execute(
            "SELECT c.unit FROM candidate c JOIN unit u "
            "  ON (u.module || ':' || u.name) = c.unit "
            "WHERE u.status != 'matched' AND c.residual_class IS NOT NULL "
            "  AND c.residual_class != '' AND c.path IS NOT NULL "
            "  AND u.text_size BETWEEN 40 AND 300 ORDER BY c.ts DESC LIMIT 1").fetchone()
    finally:
        con.close()
    if row is None:
        return  # no open residual unit right now; the synthetic check already covers it
    unit = row["unit"]
    module, name = _split(unit)
    obj = _match().retail_obj(name, module)
    insns = G._instructions(obj)
    if not insns:
        return
    G.insn_index(scope="retail", units=[unit])
    pattern = insns[0]
    result = G.insn_glob(pattern=pattern, unit=unit, scope="retail", record=True)
    norm = result["summary"]["pattern"]
    try:
        ids = [s["suggestion_id"] for s in result["diff"]["suggestions"]]
        if not ids:
            raise RuntimeError(f"the glob created no suggestion for an open unit: {unit}")
        got = E.auto_outcome(unit, [1, 1, 100.0, 100.0], "body_sweep",
                             previous=[0, 0, 0.0, 0.0])
        if not got or not got["improved"]:
            raise RuntimeError("the oracle did not close the glob's suggestion")
    finally:
        _cleanup_patterns([norm])


def _cleanup_patterns(patterns: list[str]) -> None:
    if not patterns:
        return
    try:
        con = sqlite3.connect(str(paths.SCRATCH / "project.db"))
        for pattern in patterns:
            action = f"glob:{pattern}"
            rows = [r[0] for r in con.execute(
                "SELECT id FROM tool_suggestion WHERE tool='insn_glob' AND action=?",
                (action,))]
            for sid in rows:
                con.execute("DELETE FROM tool_outcome WHERE suggestion_id=?", (sid,))
                con.execute("DELETE FROM tool_suggestion WHERE id=?", (sid,))
            con.execute("DELETE FROM insn_pattern_hit WHERE pattern=?", (pattern,))
            con.execute("DELETE FROM insn_pattern WHERE pattern=?", (pattern,))
        con.commit()
        con.close()
    except sqlite3.Error:
        pass


def checks():
    return [
        ("glob: the index matches the object's own instructions",
         index_matches_the_object),
        ("glob: a second index pass is a no-op", index_is_idempotent),
        ("glob: a literal instruction is found at its offset",
         literal_instruction_found_at_offset),
        ("glob: a block matches only at consecutive offsets", block_matches_consecutive_offsets),
        ("glob: # is a numeric literal and not a register", number_class_is_a_literal),
        ("glob: exact mode needs the whole body", exact_matches_only_the_whole_body),
        ("glob: pagination is honest", pagination_is_honest),
        ("glob: from_unit seeds a pattern", from_unit_seeds_a_pattern),
        ("glob: an unindexed module names the job to run",
         module_without_index_fails_fast),
        ("glob: a query is recorded as a pattern", pattern_is_recorded_and_scored),
        ("glob: the oracle closes an improving suggestion", auto_outcome_closes_a_suggestion),
        ("glob: a query surfaces an open unit and its outcome closes",
         glob_suggestion_closes_end_to_end),
        ("glob: candidate scope compiles one body", candidate_scope_compiles_one_body),
        ("glob: handlers name no build entry point", handlers_name_no_build_entry_point),
    ]
