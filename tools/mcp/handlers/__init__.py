#!/usr/bin/env python3
"""Handlers behind the MCP tools.

Each handler is a plain function taking JSON-typed arguments and returning a
JSON-serializable dict. Nothing here prints: the CLI is the printing layer, this
is the data layer, and `capture.call` keeps any output that still escapes.
"""
