"""MCP surface for `tools/reuse.py`.

The implementation stays next to the other command-line tools so a lane can run it without
the server; this module only re-exports it under the `handlers.*` name the registry resolves.
"""
from __future__ import annotations

import sys
from pathlib import Path

_T = Path(__file__).resolve().parents[3] / "tools"
if str(_T) not in sys.path:
    sys.path.insert(0, str(_T))

from reuse import (  # noqa: E402,F401
    build as reuse_build,
    dead_end as reuse_dead_end,
    demand as reuse_demand,
    fixer_yield as reuse_fixer_yield,
    shape_open as reuse_shape_open,
    transplant as reuse_transplant,
    tu_decls as reuse_tu_decls,
    unit as reuse_unit,
)

__all__ = ["reuse_build", "reuse_dead_end", "reuse_demand", "reuse_fixer_yield",
           "reuse_shape_open", "reuse_transplant", "reuse_tu_decls", "reuse_unit"]
