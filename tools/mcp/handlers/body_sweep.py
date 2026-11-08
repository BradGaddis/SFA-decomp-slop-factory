"""MCP surface for `tools/body_sweep.py`.

The implementation stays next to the other command-line tools so a lane can run it without
the server; this module only re-exports it under the `handlers.*` name the registry resolves.
"""
from __future__ import annotations

import sys
from pathlib import Path

_T = Path(__file__).resolve().parents[3] / "tools"
if str(_T) not in sys.path:
    sys.path.insert(0, str(_T))

from body_sweep import sweep  # noqa: E402,F401

__all__ = ["sweep"]
