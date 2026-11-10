#!/usr/bin/env python3
"""Which MCP tool is running the current call.

The measurement chokepoint (`handlers.lanes.prepare_candidate`) and the body memo used to
record the literal `"mcp"`, so 447,970 attempt rows and 224,146 measurements could not be
attributed to the tool that produced them. That made "do the tools help?" unanswerable
without an intervention.

The dispatcher sets this contextvar around every handler call, and `jobmain` sets it from
the job's own tool name (a job runs in its own process, so it cannot inherit the parent's
context). Everything downstream reads `tool_name()` and the ledger gets a real answer.

No contextvar is set when a tool is called from a CLI or from the factory, so the default
stays "mcp" and the column never becomes NULL.
"""
from __future__ import annotations

from contextlib import contextmanager
from contextvars import ContextVar

_TOOL: ContextVar[str] = ContextVar("sfa_mcp_tool", default="")


def tool_name(default: str = "mcp") -> str:
    return _TOOL.get() or default


@contextmanager
def tool(name: str):
    """Tag everything measured inside the block with `name`."""
    token = _TOOL.set(str(name or ""))
    try:
        yield
    finally:
        _TOOL.reset(token)
