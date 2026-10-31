#!/usr/bin/env python3
"""MCP server that exposes this project's tools to an agent over stdio.

Everything here is stdlib-only on purpose: the server is launched by OpenCode's
background service, not by a shell with a virtualenv, so it must not depend on
anything that has to be installed first.

    python3 tools/mcp/server.py          # the server (registered in opencode.json)
    python3 tools/mcp/selftest.py        # one command that proves it still works
    python3 tools/db.py mcp-sync         # manifest -> scratch/data/project.db

The manifest in tools.json is the registry: a tool exists if it has a row there,
and `server.py` refuses to start when a row has no handler or a handler has no
row. See tools/mcp/server.py's docstring for the invariants a maintainer has to
keep (expectations are recorded in the `finding` table, not in a document).
"""
