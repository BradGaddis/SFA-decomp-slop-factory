#!/usr/bin/env python3
"""Call one MCP tool from a shell, through the same registry the server uses.

The server is the interface; this is the fallback for a process that cannot hold an MCP
connection (a build script, a cron job, or an agent whose session started before the server was
reloaded). It goes through tools/mcp/registry.py, so a tool's schema is validated and its handler
is the same function the server would call — no second implementation to drift.

    python3 tools/mcp/call.py project_status
    python3 tools/mcp/call.py unit_info '{"unit": "main:fn_8015B408"}'
    python3 tools/mcp/call.py --list
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent))

import registry  # noqa: E402


def _validate(schema: dict, args: dict) -> None:
    """Enforce the declared inputSchema, so a shell call cannot be looser than an MCP call."""
    props = schema.get("properties") or {}
    for key in args:
        if key not in props:
            raise SystemExit(f"unknown argument {key!r}; expects {sorted(props)}")
    for key in schema.get("required") or []:
        if key not in args:
            raise SystemExit(f"missing required argument {key!r}")
    for key, value in args.items():
        kind = props[key].get("type")
        want = {"string": str, "boolean": bool, "integer": int, "number": (int, float),
                "array": list, "object": dict}.get(kind)
        if want and not isinstance(value, want):
            raise SystemExit(f"argument {key!r} must be {kind}, got {type(value).__name__}")


def main(argv: list[str]) -> int:
    if not argv or argv[0] in ("-l", "--list", "list"):
        for tool in registry.tools():
            print(f"{tool['name']:22s} {tool.get('side_effect','read'):8s} {tool['description'][:90]}")
        return 0
    name = argv[0]
    tool = next((t for t in registry.tools() if t["name"] == name), None)
    if tool is None:
        raise SystemExit(f"unknown tool {name!r}")
    args = json.loads(argv[1]) if len(argv) > 1 else {}
    _validate(tool.get("inputSchema") or {}, args)
    result = tool["fn"](**args)
    print(json.dumps(result, indent=1, default=str))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
