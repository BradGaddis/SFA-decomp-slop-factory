#!/usr/bin/env python3
"""The MCP server. One process, stdio transport, registered in opencode.json.

    /usr/bin/python3 /path/to/tools/mcp/server.py        # what OpenCode runs

Invariants a maintainer has to keep:

  1. fd 1 is redirected to stderr at boot and the real stdout is kept in WIRE.
     Every tool in this project prints; one stray print on the wire corrupts the
     JSON-RPC stream and presents as a client hang. Never write to fd 1.
  2. A tool exists because it has a row in tools.json. A row without a handler,
     or a handler without a row, stops the server at boot with a one-line
     reason - not on some later wave's first call.
  3. A handler returns a dict; it never prints. Its stdout is captured and
     returned as a second content block, so the information is not lost.
  4. Long work is a job (tools.json "job": true). The call returns a job id
     immediately; job_status/job_log/job_cancel address it afterwards.
"""
from __future__ import annotations

import json
import os
import sys
import traceback
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import paths  # noqa: E402

sys.path.insert(0, str(paths.TOOLS))

WIRE = os.fdopen(os.dup(1), "w", encoding="utf-8", buffering=1)
os.dup2(2, 1)
sys.stdout = sys.stderr

import capture  # noqa: E402
import jobs  # noqa: E402
import protocol  # noqa: E402
import registry  # noqa: E402


def send(message: dict) -> None:
    WIRE.write(json.dumps(message, ensure_ascii=False, separators=(",", ":")) + "\n")
    WIRE.flush()


def _tool_descriptor(tool: dict) -> dict:
    return {
        "name": tool["name"],
        "description": tool["description"],
        "inputSchema": tool["inputSchema"],
        "outputSchema": {"type": "object"},
        "annotations": {
            "readOnlyHint": tool["side_effect"] == "read",
            "destructiveHint": tool["side_effect"] == "mutate",
        },
    }


def _content(data: object, captured: str) -> dict:
    blocks = [{"type": "text", "text": json.dumps(data, indent=1, ensure_ascii=False,
                                                  default=str)}]
    if captured and captured.strip():
        blocks.append({"type": "text", "text": f"[stdout]\n{captured[-8000:]}"})
    structured = data if isinstance(data, dict) else {"value": data}
    return {"content": blocks, "structuredContent": structured, "isError": False}


def _error(name: str, exc: BaseException, detail: str | None = None) -> dict:
    text = f"{name}: {type(exc).__name__}: {exc}"
    if detail:
        text += f"\n{detail[-4000:]}"
    return {"content": [{"type": "text", "text": text}], "isError": True}


_CODE_STAMP: float | None = None


def _code_stamp() -> float:
    """Newest mtime of the server's own code (mcp/ and tools/)."""
    newest = 0.0
    try:
        for path in list(HERE.rglob("*.py")) + list(Path(paths.TOOLS).glob("*.py")):
            try:
                newest = max(newest, path.stat().st_mtime)
            except OSError:
                continue
    except Exception:  # noqa: BLE001 - never let the watcher break a call
        return newest
    return newest


def reload_if_changed() -> None:
    """Re-exec when the code on disk is newer than this process.

    The server is long-lived (measured: 7 hours across a working session) while the handlers
    and fixers change under it. Every stale-shape report from a lane came from this: a tool
    returned the OLD module's result because the process still held the old import. The fds
    are inherited across exec, so the client's pipe stays valid; this is a restart in place,
    not a disconnect.
    """
    global _CODE_STAMP
    stamp = _code_stamp()
    if _CODE_STAMP is None:
        _CODE_STAMP = stamp
        return
    if stamp > _CODE_STAMP:
        print(f"sfa: tools/mcp or tools changed on disk; re-exec to load it", file=sys.stderr)
        sys.stderr.flush()
        os.execv(sys.executable, [sys.executable, *sys.argv])


def call_tool(name: str, args: dict) -> dict:
    reload_if_changed()
    tool = registry.tool(name)
    args = dict(args or {})
    wait = bool(args.pop("wait", False))
    # Validate before spawning: a job would otherwise start a process to discover a
    # typo in an argument name or an unknown lane, and the caller would have to poll
    # for the answer it already had. The failure belongs at the call, not in a log.
    validated = capture.validate_args(args, tool["inputSchema"])
    if tool.get("job") and not wait:
        meta = jobs.start(name, validated)
        return _content(
            {"job": meta.get("id"), "state": meta.get("state"), "tool": name,
             "note": "poll with job_status, read with job_log, stop with job_cancel"},
            "",
        )
    try:
        data, captured = capture.call(tool["fn"], validated, tool.get("timeout_s") or 3600)
    except SystemExit as exc:
        # A CLI-shaped tool that reports a bad argument with `raise SystemExit("...")` used to
        # take the WHOLE server down: SystemExit is a BaseException, so handle()'s
        # `except Exception` never saw it and the process exited with code 1. Measured twice
        # on 2026-11-08 (`body_sweep` with only --flags, then with no --src/--dir): the
        # transport dropped and every lane lost its tools until a manual restart.
        raise ValueError(f"handler aborted: {exc}") from None
    if data is None:
        # A handler that returns None used to serialise as an empty {} on the wire, which
        # reads as "no result" rather than "the tool failed" (small3 saw a bare {} once).
        raise ValueError(f"{name}: handler returned no result (None)")
    return _content(data, captured)


def handle(msg: dict) -> dict | None:
    method = msg.get("method")
    request_id = msg.get("id")
    is_notification = "id" not in msg
    params = msg.get("params") or {}
    try:
        if method == "initialize":
            asked = params.get("protocolVersion")
            version = asked if asked in protocol.SUPPORTED_VERSIONS else protocol.PROTOCOL_VERSION
            server = registry.load()["server"]
            result = {
                "protocolVersion": version,
                "capabilities": {
                    "tools": {"listChanged": False},
                    "resources": {"subscribe": False, "listChanged": False},
                },
                "serverInfo": {"name": server.get("name", "sfa"),
                               "version": server.get("version", "0.0.0")},
            }
            if server.get("description"):
                result["instructions"] = server["description"]
            return None if is_notification else protocol.ok(request_id, result)
        if method in ("notifications/initialized", "notifications/cancelled"):
            return None
        if method == "ping":
            return None if is_notification else protocol.ok(request_id, {})
        if method == "tools/list":
            return protocol.ok(request_id, {"tools": [_tool_descriptor(t)
                                                      for t in registry.tools()]})
        if method == "tools/call":
            name = params.get("name")
            if not name:
                raise protocol.RpcError(protocol.INVALID_PARAMS, "tools/call needs a name")
            if name not in {t["name"] for t in registry.tools()}:
                raise protocol.RpcError(
                    protocol.INVALID_PARAMS, f"unknown tool {name!r}",
                    {"available": [t["name"] for t in registry.tools()]})
            try:
                return protocol.ok(request_id, call_tool(name, params.get("arguments") or {}))
            except ValueError as exc:
                return protocol.ok(request_id, _error(name, exc))
            except KeyError as exc:
                return protocol.ok(request_id, _error(name, exc))
            except Exception as exc:  # noqa: BLE001 - report, never die mid-session
                return protocol.ok(request_id, _error(name, exc, traceback.format_exc()))
        if method == "resources/list":
            return protocol.ok(request_id, {"resources": [
                {"uri": r["uri"], "name": r["name"],
                 "description": r.get("description", ""),
                 "mimeType": r.get("mimeType", "text/plain")}
                for r in registry.load()["resources"]
            ]})
        if method == "resources/templates/list":
            return protocol.ok(request_id, {"resourceTemplates": []})
        if method == "resources/read":
            uri = params.get("uri")
            if not uri:
                raise protocol.RpcError(protocol.INVALID_PARAMS, "resources/read needs a uri")
            entry = registry.resource(uri)
            data, captured = capture.call(entry["fn"], {}, entry.get("timeout_s") or 30)
            text = data if isinstance(data, str) else json.dumps(data, indent=1, default=str)
            return protocol.ok(request_id, {"contents": [{
                "uri": uri,
                "mimeType": entry.get("mimeType", "text/plain"),
                "text": text + (f"\n{captured}" if captured.strip() else ""),
            }]})
        raise protocol.RpcError(protocol.METHOD_NOT_FOUND, f"unknown method {method!r}")
    except protocol.RpcError as exc:
        return None if is_notification else exc.as_dict(request_id)
    except KeyError as exc:
        return None if is_notification else protocol.RpcError(
            protocol.INVALID_PARAMS, str(exc)).as_dict(request_id)
    except Exception as exc:  # noqa: BLE001
        return None if is_notification else protocol.RpcError(
            protocol.INTERNAL_ERROR, f"{type(exc).__name__}: {exc}").as_dict(request_id)


def main() -> int:
    try:
        loaded = registry.load()
    except registry.RegistryError as exc:
        print(f"starfox decomp: refusing to start: {exc}", file=sys.stderr)
        return 2
    for job_id in jobs.reap():
        print(f"sfa: job {job_id} was interrupted; marked lost", file=sys.stderr)
    print(f"sfa: {len(loaded['tools'])} tools, {len(loaded['resources'])} resources, "
          f"root {paths.ROOT}", file=sys.stderr)
    while True:
        line = sys.stdin.buffer.readline()
        if not line:
            return 0
        if not line.strip():
            continue
        try:
            message = protocol.decode(line)
        except protocol.RpcError as exc:
            send(exc.as_dict(None))
            continue
        reply = handle(message)
        if reply is not None:
            send(reply)


if __name__ == "__main__":
    sys.exit(main())
