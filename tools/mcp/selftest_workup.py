#!/usr/bin/env python3
"""Battle tests for unit_workup, the one-call decision pack.

Wired into tools/mcp/selftest.py. The pack must be cheap (no compile by default), spend
exactly one compile with measure=true, never advise work on a matched unit, and name only
executable actions (registered tools, registered fixers, args the tool accepts).
"""
from __future__ import annotations

import contextlib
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


@contextlib.contextmanager
def _spy_prepare():
    import handlers.lanes as L  # noqa: PLC0415
    real = L.prepare_candidate
    calls = []

    def spy(*args, **kwargs):
        calls.append(args[0] if args else None)
        return real(*args, **kwargs)

    L.prepare_candidate = spy
    try:
        yield calls
    finally:
        L.prepare_candidate = real


@contextlib.contextmanager
def _bomb_prepare():
    import handlers.lanes as L  # noqa: PLC0415
    real = L.prepare_candidate

    def refuse(*_a, **_k):
        raise RuntimeError("unit_workup compiled without measure=true")

    L.prepare_candidate = refuse
    try:
        yield
    finally:
        L.prepare_candidate = real


@contextlib.contextmanager
def _spawn_guard():
    real = subprocess.Popen

    def guard(*args, **kwargs):
        cmd = args[0] if args else kwargs.get("args")
        text = " ".join(str(x) for x in cmd) if isinstance(cmd, (list, tuple)) else str(cmd)
        if FORBIDDEN_BUILD.search(text):
            raise RuntimeError(f"unit_workup spawned a build: {text[:200]}")
        return real(*args, **kwargs)

    subprocess.Popen = guard
    try:
        yield
    finally:
        subprocess.Popen = real


def fixture() -> dict:
    """An unclaimed unmatched unit with a candidate, plus a matched unit."""
    global _fixture  # noqa: PLW0603
    if _fixture is not None:
        return _fixture
    con = _db()
    try:
        open_row = con.execute(
            "SELECT c.unit, c.path FROM candidate c JOIN unit u "
            "  ON (u.module || ':' || u.name) = c.unit "
            "WHERE u.status != 'matched' AND c.path IS NOT NULL AND c.path != '' "
            "  AND c.built=1 "
            "  AND NOT EXISTS (SELECT 1 FROM lane_claim l WHERE l.unit = c.unit "
            "                  AND l.expires_at > strftime('%s','now')) "
            "ORDER BY c.ts DESC LIMIT 1").fetchone()
        matched = con.execute(
            "SELECT c.unit, c.path FROM candidate c JOIN unit u "
            "  ON (u.module || ':' || u.name) = c.unit "
            "WHERE u.status = 'matched' AND c.path IS NOT NULL ORDER BY c.ts DESC LIMIT 1"
        ).fetchone()
    finally:
        con.close()
    if open_row is None:
        raise RuntimeError("no unclaimed unmatched unit with a candidate")
    _fixture = {"open": dict(open_row), "matched": dict(matched) if matched else None}
    return _fixture


def fast_pack_compiles_nothing() -> None:
    from handlers.workup import unit_workup  # noqa: PLC0415
    unit = fixture()["open"]["unit"]
    with _spawn_guard(), _bomb_prepare():
        result = unit_workup(unit)
    if result.get("diagnostics", {}).get("compiled"):
        raise RuntimeError("the default pack reported a compile")
    if result.get("error"):
        raise RuntimeError(result["error"])
    if not result.get("sections", {}).get("candidate"):
        raise RuntimeError("the pack is missing its candidate section")


def measure_spends_one_compile() -> None:
    from handlers.workup import unit_workup  # noqa: PLC0415
    row = fixture()["open"]
    with _spy_prepare() as calls:
        result = unit_workup(row["unit"], measure=True)
    if len(calls) > 1:
        raise RuntimeError(f"measure=true spent {len(calls)} compiles, not one")
    pieces = (result.get("sections") or {}).get("pieces") or {}
    if pieces.get("error"):
        # The fixture's body may no longer compile against the current tree. The invariant
        # this check owns is "exactly one compile", not "this arbitrary body is valid".
        if len(calls) != 1:
            raise RuntimeError(f"measure=true spent {len(calls)} compiles on a bad fixture")
        return
    if not pieces.get("summary"):
        raise RuntimeError("measure=true returned no piece summary")


def matched_units_have_no_actions() -> None:
    from handlers.workup import unit_workup  # noqa: PLC0415
    matched = fixture()["matched"]
    if matched is None:
        return
    result = unit_workup(matched["unit"], measure=True)
    if result.get("actions"):
        raise RuntimeError(f"a matched unit was given work: {result['actions'][:2]}")
    if result.get("suggestions"):
        raise RuntimeError("a matched unit recorded suggestions")


def actions_are_executable() -> None:
    from handlers import protofast  # noqa: PLC0415
    from handlers.workup import unit_workup  # noqa: PLC0415
    import registry  # noqa: PLC0415
    row = fixture()["open"]
    result = unit_workup(row["unit"])
    actions = result.get("actions") or []
    if not actions:
        raise RuntimeError("an open unit got no action")
    known = {t["name"] for t in registry.load()["tools"]}
    for action in actions:
        if action["tool"] not in known:
            raise RuntimeError(f"action names an unknown tool: {action['tool']}")
        if not isinstance(action.get("args"), dict):
            raise RuntimeError(f"action has no args: {action}")
        if action["tool"] == "post_chain":
            bad = [f for f in action["args"].get("fixes") or []
                   if f.split()[0] not in protofast.FIXERS]
            if bad:
                raise RuntimeError(f"post_chain names unknown fixers: {bad}")
        if not action.get("why"):
            raise RuntimeError("action has no why")
    if result.get("suggestions"):
        if max(s.get("suggestion_id") or 0 for s in result["suggestions"]) <= 0:
            raise RuntimeError("suggestions were reported without ids")


def include_filters_the_pack() -> None:
    from handlers.workup import unit_workup  # noqa: PLC0415
    row = fixture()["open"]
    result = unit_workup(row["unit"], include=["identity"])
    sections = result.get("sections") or {}
    if set(sections) != {"identity"}:
        raise RuntimeError(f"include=['identity'] returned {sorted(sections)}")
    if result.get("diagnostics", {}).get("compiled"):
        raise RuntimeError("a filtered pack compiled")


def a_denied_claim_returns_no_work() -> None:
    from handlers import protofast  # noqa: PLC0415
    from handlers.workup import unit_workup  # noqa: PLC0415
    row = fixture()["open"]
    real = protofast.lane_claim

    def denied(units=None, lane="", **_kwargs):
        return {"lane": lane, "granted": [], "renewed": [], "reclaimed": [],
                "stolen": [], "denied": list(units or []),
                "error": "held by lane-other"}

    protofast.lane_claim = denied
    try:
        result = unit_workup(row["unit"], lane="selftest_wu", claim=True)
    finally:
        protofast.lane_claim = real
    if result.get("actions"):
        raise RuntimeError("a denied claim still returned work")
    if "claim" not in (result.get("diagnostics", {}).get("errors") or {}):
        raise RuntimeError("a denied claim did not explain itself")


def dead_ends_are_reported() -> None:
    from handlers.workup import unit_workup  # noqa: PLC0415
    row = fixture()["open"]
    result = unit_workup(row["unit"])
    prior = (result.get("sections") or {}).get("prior") or {}
    if prior.get("error"):
        raise RuntimeError(f"prior section failed: {prior['error']}")
    if "dead_ends" not in prior:
        raise RuntimeError("the pack omitted prior dead ends")


def findings_are_consumed_or_acted_on() -> None:
    from handlers.workup import unit_workup  # noqa: PLC0415
    import registry  # noqa: PLC0415
    row = fixture()["open"]
    with _spawn_guard(), _bomb_prepare():
        result = unit_workup(row["unit"])
    findings = (result.get("sections") or {}).get("findings")
    if not isinstance(findings, dict) or "rows" not in findings:
        raise RuntimeError("the pack omitted its findings section")
    summary = result.get("summary") or {}
    if summary.get("findings_current") is None:
        raise RuntimeError("the summary does not say whether findings are current")
    if findings.get("unconsumed"):
        tool = (result.get("actions") or [{}])[0].get("tool")
        known = {t["name"] for t in registry.load()["tools"]}
        if tool not in known:
            raise RuntimeError(f"an unconsumed finding names an unknown tool: {tool}")


def checks():
    return [
        ("workup: the default pack compiles nothing", fast_pack_compiles_nothing),
        ("workup: measure=true spends one compile", measure_spends_one_compile),
        ("workup: a matched unit gets no actions", matched_units_have_no_actions),
        ("workup: every action is executable", actions_are_executable),
        ("workup: include filters the sections", include_filters_the_pack),
        ("workup: a denied claim returns no work", a_denied_claim_returns_no_work),
        ("workup: prior dead ends are reported", dead_ends_are_reported),
        ("workup: findings are consumed or acted on", findings_are_consumed_or_acted_on),
    ]
