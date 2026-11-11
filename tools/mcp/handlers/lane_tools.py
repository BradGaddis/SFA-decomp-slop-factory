"""MCP surface for the lane-efficiency tools.

Each implementation lives in `tools/` so a lane can run it from the shell; this module only
re-exports it under the `handlers.*` name the registry resolves.
"""
from __future__ import annotations

import sys
from pathlib import Path

_T = Path(__file__).resolve().parents[3] / "tools"
if str(_T) not in sys.path:
    sys.path.insert(0, str(_T))

from tu_plan import (  # noqa: E402,F401
    cluster as _tu_cluster,
    join as tu_join,
    plan as tu_plan,
    score as tu_score,
    verify as tu_verify,
)


def tu_cluster(cluster: str) -> dict:
    """The advertised name for tu_plan.cluster."""
    return _tu_cluster(cluster)
from lift_context import callers as lift_callers, context as lift_context  # noqa: E402,F401
from lane_advise import (  # noqa: E402,F401
    savereg as savereg_advise,
    variants as variant_rank,
    wall as wall_advisor,
)
from object_cache import purge as object_cache_purge, stats as object_cache_stats  # noqa: E402,F401
from measure_batch import measure as measure_batch  # noqa: E402,F401
from lane_brief import brief as _brief_one  # noqa: E402
from lane_brief import brief_many as _brief_many  # noqa: E402


def lane_brief(unit: str | None = None, units: list[str] | None = None,
               out_dir: str | None = None, bodies: int = 2, lane: str | None = None,
               since_ts: float | None = None, budget_s: float = 90.0) -> dict:
    """One unit, or a whole wave in one call.

    Ten parallel single-unit calls each take ~20 s and the server timed eight of them out
    (lane179 #540, lane180 #544), so a lane that asked for its wave got nothing. `units` runs
    them in one process against the on-disk brief cache and returns `pending` for whatever the
    budget did not reach, instead of failing the call.
    """
    if units:
        # The server kills a handler at its `timeout_s` (900 s) and a batch of 15 cold briefs
        # takes ~20 s each, so clamp the budget below the ceiling instead of letting a too-large
        # `budget_s` outlive the transport: a 15-unit batch at budget_s=280 died at the 300 s
        # capture limit and returned NOTHING instead of degrading to `pending` (lane195 #595).
        # A 15-unit wave takes ~130 s per unit (each cold brief re-measures the body it hands
        # over), so 840 s covered about six units and a wave needed three sequential calls
        # (lane247 #741). The ceiling follows the tool's own timeout now.
        # Keep a wave inside a few minutes: 90 s of work now buys ~30 units (the archive walk
        # is an index, not a per-unit scan), and a caller that asks for more than this should
        # get `pending` and call again rather than hold a read worker for half an hour.
        budget_s = max(30.0, min(float(budget_s or 90.0), 300.0))
        # A call also has a TRANSPORT cost, not only a budget: a 15-unit batch closed the MCP
        # connection twice before answering (lane252/254/255 #765) while the CLI twin finished
        # in seconds. Bound the batch and hand the rest back as `pending`/`continue_with`.
        _MAX_UNITS = 8
        if len(units) > _MAX_UNITS:
            _rest = list(units[_MAX_UNITS:])
            out = _brief_many(list(units[:_MAX_UNITS]), out_dir, bodies, lane, budget_s)
            out["pending"] = list(out.get("pending") or []) + _rest
            out["pending_reason"] = (
                f"{len(_rest)} unit(s) not briefed: one MCP call briefs at most "
                f"{_MAX_UNITS} (a larger batch closed the transport before answering); ask "
                f"for exactly these next")
            out["continue_with"] = out["pending"]
            return out
        return _brief_many(list(units), out_dir, bodies, lane, budget_s)
    if not unit:
        raise ValueError("lane_brief: pass unit, or units=[...] for a wave")
    return _brief_one(unit, out_dir, bodies, lane, since_ts)
from near_twin import families as near_twin  # noqa: E402,F401
from land_manifest import land as _land  # noqa: E402


def land_manifest(manifest: str, wave: str | None = None, chunk: int = 10,
                  confirm: bool = False, limit: int | None = None,
                  lane: str = "orchestrator", owner: str | None = None) -> dict:
    """Install a verified manifest. ORCHESTRATOR ONLY - it rebuilds the shared tree.

    The gate is here rather than only in prose: installing is the one operation that must not
    be run by an agent whose job is to produce a body.
    """
    from handlers import buildgate as _BG  # noqa: PLC0415
    _BG.refuse("land_manifest", owner, lane)
    return _land(manifest=manifest, wave=wave, chunk=chunk, confirm=confirm,
                 limit=limit, lane=lane)

__all__ = ["tu_plan", "tu_cluster", "tu_verify", "tu_join", "tu_score",
           "lift_context", "lift_callers", "savereg_advise", "variant_rank",
           "wall_advisor", "object_cache_stats", "object_cache_purge", "measure_batch",
           "lane_brief", "near_twin", "land_manifest"]
