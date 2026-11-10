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
from lane_brief import brief as lane_brief  # noqa: E402,F401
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
