#!/usr/bin/env python3
"""Call one MCP tool from a shell, through the same registry the server uses.

The server is the interface; this is the fallback for a process that cannot hold an MCP
connection (a build script, a cron job, or an agent whose session started before the server was
reloaded). It goes through tools/mcp/registry.py, so a tool's schema is validated and its handler
is the same function the server would call — no second implementation to drift.

    python3 tools/mcp/call.py project_status
    python3 tools/mcp/call.py unit_info '{"unit": "main:fn_8015B408"}'
    python3 tools/mcp/call.py --list

Job tools (unit_sections, body_sweep, ...) run inline here: a shell wants the answer, not
a handle to poll, and this process is not the server that has to stay responsive.
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent))

import capture  # noqa: E402
import registry  # noqa: E402


def main(argv: list[str]) -> int:
    if not argv:
        print("usage: python3 tools/mcp/call.py TOOL '{\"arg\": ...}'\n"
              "       python3 tools/mcp/call.py --list   (tool names)", file=sys.stderr)
        return 2
    if not argv or argv[0] in ("-l", "--list", "list"):
        for tool in registry.tools():
            kind = "job" if tool.get("job") else ""
            print(f"{tool['name']:22s} {tool.get('side_effect','read'):8s} {kind:4s} "
                  f"{tool['description'][:88]}")
        return 0
    name = argv[0]
    tool = next((t for t in registry.tools() if t["name"] == name), None)
    if tool is None:
        raise SystemExit(f"unknown tool {name!r}")
    args = json.loads(argv[1]) if len(argv) > 1 else {}
    # One validator for both entry points: a second, looser one in this file is how a
    # shell call ends up accepting an argument the server refuses (and vice versa).
    args.pop("wait", None)
    args.pop("timeout_s", None)
    try:
        args = capture.validate_args(args, tool.get("inputSchema") or {})
    except ValueError as exc:
        raise SystemExit(str(exc)) from None
    result = tool["fn"](**args)
    print(json.dumps(result, indent=1, default=str))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
