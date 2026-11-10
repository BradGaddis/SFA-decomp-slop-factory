#!/usr/bin/env python3
"""MCP surface for the factory's own operations: heartbeat, audit, invalidation, installs.

The implementation lives in `tools/factory_ops.py`; these wrappers exist so an agent
never has to know the module path, the SQL, or which table holds the watermark.  Each
returns a decision plus the next call to make.
"""
from __future__ import annotations

import factory_ops as OPS


def factory_heartbeat() -> dict:
    """Is the candidate-factory loop alive, how far through the code is it, and what has
    it found that still needs an install. Start here after any lane returns."""
    return OPS.heartbeat_status()


def factory_audit(verify_installable: int = 0) -> dict:
    """Audit the running factory: heartbeat, lock, unfinished passes, config drift,
    frontier rows for matched units, uncosted stages, paths outside scratch, installable
    rows the gate would now refuse. Every finding carries the call that fixes it."""
    return OPS.audit(verify_installable=int(verify_installable))


def factory_invalidate(unit: list[str] | None = None, blocker: str | None = None,
                       class_: str | None = None, wave: str | None = None,
                       topic: str | None = None, reason: str = "",
                       dry_run: bool = True) -> dict:
    """Mark candidate rows stale so the next pass re-searches them FIRST (still in
    ascending size order). topic='matched' prunes frontier rows for units already
    matched.

    `dry_run` defaults to True, and that is the point: the docstring always said "dry-run
    first when the selection is broad", but an unfiltered call invalidated all 15,876 rows
    and only said so afterwards. Count first, then re-run with dry_run=false.
    """
    out = OPS.invalidate(unit=unit, blocker=blocker, class_=class_, wave=wave,
                         topic=topic, reason=reason, dry_run=True)
    n = int(out.get("would_invalidate") or 0)
    if dry_run:
        out["dry_run"] = True
        out["next"] = (f"{n} row(s) would be marked stale; call again with dry_run=false "
                       f"to invalidate")
        return out
    if n > 500 and not (unit or blocker or class_ or wave or topic) and not reason.strip():
        out["dry_run"] = True
        out["refused"] = (f"{n} rows selected with no filter and no reason: give a unit, "
                          f"blocker, class, wave or topic, or pass reason to state why the "
                          f"whole frontier is stale")
        return out
    return OPS.invalidate(unit=unit, blocker=blocker, class_=class_, wave=wave,
                          topic=topic, reason=reason, dry_run=False)


def factory_restart(prefix: str = "auto", workers: int = 6, budget_seconds: float = 20.0,
                    interval: float = 60.0, land: bool = False, force: bool = False) -> dict:
    """Restart the supervisor with the CURRENT tools and prove it came back.

    Use after any change to a fixer or to factory code: the running pass measured with the
    old code, and `factory_audit` reports that as stale. This replaces the kill/relaunch
    dance that has twice left an invisible process holding the loop lock.
    """
    return OPS.restart(prefix=prefix, workers=int(workers),
                       budget_seconds=float(budget_seconds), interval=float(interval),
                       land=bool(land), force=bool(force))


def factory_resume(wave: str, limit: int = 0, workers: int = 0, rounds: int = 2,
                   budget_seconds: float = 300.0, order: str = "size-asc") -> dict:
    """Continue an unfinished wave: only the units it has NOT written are selected, so a
    pass killed at unit 900 of 1000 resumes instead of restarting under a new name."""
    import handlers.candidate as C  # noqa: PLC0415
    return C.factory_run(wave, limit=int(limit), workers=int(workers),
                         rounds=int(rounds), budget_seconds=float(budget_seconds),
                         order=order, resume=True)


def installable_ready(wave: str | None = None, limit: int = 50) -> dict:
    """Installable rows that are not yet matched, newest first, as a land_manifest
    manifest. Verify before landing."""
    return OPS.installable_ready(wave=wave, limit=int(limit))


def installable_verify(wave: str | None = None, limit: int = 20) -> dict:
    """Re-run the install predicate on rows the factory called installable. A refusal
    means the row is stale, not that the body was wrong."""
    return OPS.installable_verify(wave=wave, limit=int(limit))


def factory_calibration(sample: int = 6, budgets: list[float] | None = None,
                        class_: str | None = "ordinary-c", order: str = "sample",
                        workers: int = 4) -> dict:
    """Measure what a per-unit budget BUYS on one fixed sample: size-equal units, mean
    sequence, CPU cost and marginal gain per budget. Use it to choose the loop's budget
    instead of defaulting to the cheapest one."""
    return OPS.calibration(sample=int(sample), budgets=list(budgets or []) or None,
                           class_=class_, order=order, workers=int(workers))


def body_twin(wave: str | None = None, limit: int = 30, min_units: int = 2) -> dict:
    """Open units whose freshest candidate body is the same body modulo the unit's own
    symbol, register temporaries and constants. Finish one, finish all."""
    return OPS.body_twin(wave=wave, limit=int(limit), min_units=int(min_units))


def rule_revalidate(apply: bool = False, min_tries: int = 10, ratio: float = 2.0,
                    limit: int = 20) -> dict:
    """Retire registered rules whose recorded evidence is net negative (broke >= ratio
    times fixed). Retirement is reversible: the scope becomes __retired__, which the
    library reader already skips."""
    return OPS.rule_revalidate(apply=bool(apply), min_tries=int(min_tries),
                               ratio=float(ratio), limit=int(limit))


def defect_add(tool: str, detail: str, severity: str = "warn", unit: str | None = None,
               wave: str | None = None, repro: str | None = None) -> dict:
    """Record a broken tool, separately from matching knowledge, so the orchestrator can
    fix defects in a batch."""
    return OPS.defect_add(tool=tool, detail=detail, severity=severity, unit=unit,
                          wave=wave, repro=repro)


def defect_list(open_only: bool = True, limit: int = 50) -> dict:
    """The tool-defect ledger, newest first, grouped by tool."""
    return OPS.defect_list(open_only=bool(open_only), limit=int(limit))


def defect_fix(id: int, note: str = "") -> dict:
    """Close one defect after the tool is fixed."""
    return OPS.defect_fix(id=int(id), note=note)
