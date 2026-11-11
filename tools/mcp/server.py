#!/usr/bin/env python3
"""The MCP server. One process, stdio transport, registered in opencode.json.

    /usr/bin/python3 /path/to/tools/mcp/server.py        # what OpenCode runs

Invariants a maintainer has to keep:

  1. fd 1 is redirected to stderr at boot and the real stdout is kept in WIRE.
     Every tool in this project prints; one stray print on the wire corrupts the
     JSON-RPC stream and presents as a client hang. Never write to fd 1.
     WIRE is also the only stream several threads share, so `send` holds a lock.
  2. A tool exists because it has a row in tools.json. A row without a handler,
     or a handler without a row, stops the server at boot with a one-line
     reason - not on some later wave's first call.
  3. A handler returns a dict; it never prints. Its stdout is captured and
     returned as a second content block, so the information is not lost.
  4. Long work is a job (tools.json "job": true). The call returns a job id
     immediately; job_status/job_log/job_cancel address it afterwards. `wait: true`
     blocks for the same answer but still runs the work in its own process group,
     so the deadline is a killpg rather than an abandoned thread.
  5. Reads run concurrently (SFA_MCP_WORKERS, default 8); database-only mutations have
     their own pool (SFA_MCP_DB_WORKERS, default 4); a waiting job gets
     SFA_MCP_WAIT_WORKERS (default 4); compute/mutate handlers run one at a time.
     One agent's slow call must not queue every other agent's call behind it. Every
     call is timed into the `mcp_call` ledger so the queue is a number (see
     tools/mcp/metrics.py).
"""
from __future__ import annotations

import json
import os
import sys
import threading
import time
import traceback
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import paths  # noqa: E402

sys.path.insert(0, str(paths.TOOLS))

WIRE = os.fdopen(os.dup(1), "w", encoding="utf-8", buffering=1)
os.dup2(2, 1)
sys.stdout = sys.stderr

import attrib  # noqa: E402
import capture  # noqa: E402
import jobs  # noqa: E402
import metrics  # noqa: E402
import protocol  # noqa: E402
import registry  # noqa: E402

WORKERS = max(1, int(os.environ.get("SFA_MCP_WORKERS") or 8))
# Handlers that only touch the database. They cost tens of milliseconds, so they must not
# queue behind a compile: measured on the ledger, `lane_claim` waited 884s for 0.0s of work
# because it shared the one compute worker with a 900s sweep.
DB_WORKERS = max(1, int(os.environ.get("SFA_MCP_DB_WORKERS") or 4))
# A job call that asks to wait is only polling a child process, but it holds its worker
# for the whole sweep. On the read lane that would consume the capacity other calls need
# for the few milliseconds they actually take, so waits get their own small pool.
WAIT_WORKERS = max(1, int(os.environ.get("SFA_MCP_WAIT_WORKERS") or 4))

_WIRE_LOCK = threading.Lock()


def send(message: dict) -> None:
    line = json.dumps(message, ensure_ascii=False, separators=(",", ":")) + "\n"
    with _WIRE_LOCK:
        WIRE.write(line)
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


def _lane(tool: dict) -> str:
    """Which lane a tool runs on: the read pool, the database pool, or the build worker.

    Declared, not inferred from timing: `lane: "db"` in the manifest marks work that
    only touches SQLite. Everything else that writes runs on the one compute worker.
    """
    if tool.get("job") or tool.get("side_effect") == "read":
        return "read"
    if tool.get("lane") == "db":
        return "db"
    return "compute"


def _waiting(tool: dict, msg: dict) -> bool:
    """A job tool called with `wait` has already spawned its child; it is only polling."""
    if not tool.get("job"):
        return False
    args = (msg.get("params") or {}).get("arguments") or {}
    return bool(args.get("wait"))


def call_tool(name: str, args: dict, tool: dict | None = None) -> dict:
    tool = tool or registry.tool(name)
    args = dict(args or {})
    wait = bool(args.pop("wait", False))
    # A per-call wait bound. `tool["timeout_s"]` is the job's own budget; the caller may
    # ask for a shorter answer (lane120 #292). Popped before validation because it is not a
    # handler argument - the wait happens here.
    per_call_wait = args.pop("timeout_s", None) if tool.get("job") else None
    # Validate before spawning: a job would otherwise start a process to discover a
    # typo in an argument name or an unknown lane, and the caller would have to poll
    # for the answer it already had. The failure belongs at the call, not in a log.
    validated = capture.validate_args(args, tool["inputSchema"])
    if tool.get("job"):
        meta = jobs.start(name, validated)
        if not wait:
            # The stub used to carry NO `ok`/`built`/`pct` field, so a caller that did not
            # pass wait=true read `r.ok === undefined` - which looks like success to a truthiness
            # test and like a failed build to a `!== true` test (lane209 #632). Say plainly that
            # nothing has been answered yet.
            return _content(
                {"job": meta.get("id"), "state": meta.get("state"), "tool": name,
                 "deferred": True, "ok": None, "verdict": "deferred",
                 "note": ("this is a JOB HANDLE, not a result: nothing has been measured yet. "
                          "Poll with job_status(job=<id>, wait=true), or call this tool again "
                          "with wait=true to block for the answer")},
                "",
            )
        # `wait: true` means "give me the answer", not "run it in this thread": the work
        # still happens in its own process group, so the deadline is a real killpg and no
        # worker is abandoned mid-compile. A job that overran its answer used to be a
        # 900 s call that could not be stopped.
        try:
            bound = per_call_wait if per_call_wait is not None else (tool.get("timeout_s") or 3600)
            try:
                bound = float(bound)
            except (TypeError, ValueError):
                raise ValueError("timeout_s must be a number of seconds") from None
            if bound <= 0:
                raise ValueError("timeout_s must be positive")
            data, captured = jobs.wait(meta.get("id"), bound)
        except RuntimeError as exc:
            # The job record already holds the traceback; the call only needs the reason.
            raise ValueError(str(exc)) from None
        if data is None:
            raise ValueError(f"{name}: job returned no result (None)")
        return _content(data, captured)
    try:
        # Everything this handler measures is attributed to THIS tool, so the efficacy
        # ledger can join a body to the tool that produced it.
        with attrib.tool(name):
            data, captured = capture.call(
                tool["fn"], validated, tool.get("timeout_s") or 3600,
                # The compute lane is single-writer over build/: an abandoned thread is a
                # second compiler on the same tree, so it waits its overrun out there.
                abandon=_lane(tool) != "compute",
            )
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
            try:
                tool = registry.tool(name)
            except KeyError as exc:
                raise protocol.RpcError(protocol.INVALID_PARAMS, str(exc)) from None
            try:
                return protocol.ok(request_id,
                                   call_tool(name, params.get("arguments") or {}, tool))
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


def _failed(reply: dict | None) -> bool:
    if reply is None:
        return True
    if "error" in reply:
        return True
    return bool((reply.get("result") or {}).get("isError"))


def _cancelled_reply(request_id: object) -> dict:
    return protocol.ok(request_id, {
        "content": [{"type": "text",
                     "text": "cancelled before a worker started it; nothing ran"}],
        "isError": True,
    })


class Dispatcher:
    """Route requests to worker threads: reads in parallel, writes one at a time.

    Two pools rather than one pool plus a lock: a mutating call waiting for the global
    write lock inside a shared pool would hold a worker slot while it waits, and enough
    of them would starve the reads it is not even competing with.
    """

    def __init__(self, workers: int, db_workers: int = DB_WORKERS,
                 wait_workers: int = WAIT_WORKERS) -> None:
        self.workers = workers
        self.reads = ThreadPoolExecutor(max_workers=workers, thread_name_prefix="mcp-read")
        self.db = ThreadPoolExecutor(max_workers=db_workers, thread_name_prefix="mcp-db")
        self.waits = ThreadPoolExecutor(max_workers=wait_workers,
                                        thread_name_prefix="mcp-wait")
        self.writes = ThreadPoolExecutor(max_workers=1, thread_name_prefix="mcp-write")
        self.stopping = threading.Event()
        self._cancel_lock = threading.Lock()
        self._cancelled: set[object] = set()

    # --- cancellation -------------------------------------------------------
    def cancel(self, request_id: object) -> None:
        """A queued call will not start. A running one cannot be interrupted in-process."""
        with self._cancel_lock:
            self._cancelled.add(request_id)

    def _take_cancelled(self, request_id: object) -> bool:
        with self._cancel_lock:
            if request_id in self._cancelled:
                self._cancelled.discard(request_id)
                return True
        return False

    # --- dispatch -----------------------------------------------------------
    def pool_for(self, tool: dict, msg: dict):
        # A job call only spawns a process and returns its id, so it costs a read slot
        # even when the job itself will mutate: the work happens in its own session.
        if _waiting(tool, msg):
            return self.waits
        lane = _lane(tool)
        if lane == "read":
            return self.reads
        # A database-only mutation is microseconds of SQLite under WAL; it has nothing to
        # do with the build tree and must not wait behind a compile.
        if lane == "db":
            return self.db
        return self.writes

    def _width(self, tool: dict, msg: dict) -> int:
        """The lane's width, recorded with every call so the ledger explains a wait."""
        if _waiting(tool, msg):
            return WAIT_WORKERS
        lane = _lane(tool)
        if lane == "read":
            return self.workers
        if lane == "db":
            return DB_WORKERS
        return 1

    def submit(self, msg: dict, tool: dict | None, received: float) -> None:
        pool = self.reads if tool is None else self.pool_for(tool, msg)
        pool.submit(self._run, msg, tool, received)

    def _run(self, msg: dict, tool: dict | None, received: float) -> None:
        request_id = msg.get("id")
        name = (tool or {}).get("name") or (msg.get("params") or {}).get("name") or "?"
        if self._take_cancelled(request_id):
            if request_id is not None:
                send(_cancelled_reply(request_id))
            return
        queued_ms = (time.time() - received) * 1000.0
        started = time.time()
        try:
            # A hot reload re-executes a module body; it must not do that under a call.
            with registry.in_call():
                reply = handle(msg)
        except BaseException as exc:  # noqa: BLE001 - a worker must never die silently
            reply = protocol.RpcError(
                protocol.INTERNAL_ERROR,
                f"{type(exc).__name__}: {exc}").as_dict(request_id)
        ran_ms = (time.time() - started) * 1000.0
        if reply is not None:
            send(reply)
        if tool is not None:
            metrics.record(name, tool.get("side_effect") or "", self._width(tool, msg),
                           queued_ms, ran_ms, not _failed(reply),
                           None if not _failed(reply) else _first_line(reply),
                           metrics.effect(reply))

    def close(self) -> None:
        self.stopping.set()
        self.reads.shutdown(wait=False, cancel_futures=True)
        self.db.shutdown(wait=False, cancel_futures=True)
        self.waits.shutdown(wait=False, cancel_futures=True)
        self.writes.shutdown(wait=False, cancel_futures=True)


def _first_line(reply: dict | None) -> str | None:
    if not reply:
        return None
    if "error" in reply:
        return str(reply["error"].get("message"))[:300]
    for block in (reply.get("result") or {}).get("content") or []:
        if block.get("type") == "text":
            return str(block.get("text", "")).splitlines()[0][:300]
    return None


def _reader(dispatcher: Dispatcher) -> int:
    while True:
        line = sys.stdin.buffer.readline()
        if not line:
            return 0
        if not line.strip():
            continue
        received = time.time()
        try:
            message = protocol.decode(line)
        except protocol.RpcError as exc:
            send(exc.as_dict(None))
            continue
        if message.get("method") == "notifications/cancelled":
            request_id = (message.get("params") or {}).get("requestId")
            if request_id is not None:
                dispatcher.cancel(request_id)
            continue
        tool = None
        if message.get("method") == "tools/call" and "id" in message:
            name = (message.get("params") or {}).get("name")
            if name:
                try:
                    tool = registry.tool(name)
                except KeyError:
                    tool = None  # handle() answers with the "unknown tool" error
        dispatcher.submit(message, tool, received)


def main() -> int:
    try:
        loaded = registry.load()
    except registry.RegistryError as exc:
        print(f"starfox decomp: refusing to start: {exc}", file=sys.stderr)
        return 2
    capture.install_stdout_router()
    for job_id in jobs.reap():
        print(f"sfa: job {job_id} was interrupted; marked lost", file=sys.stderr)
    # Edits to a tool take effect without a restart, but the check runs here, off the
    # dispatch path: a request must never wait for a reload (it used to wedge the server).
    registry.start_reloader()
    print(f"sfa: {len(loaded['tools'])} tools, {len(loaded['resources'])} resources, "
          f"{WORKERS} read + {DB_WORKERS} db + {WAIT_WORKERS} waiting job worker(s), "
          f"1 compute, root {paths.ROOT}", file=sys.stderr)
    if WORKERS <= 1:
        # SFA_MCP_WORKERS=1 reproduces the original strictly serial server exactly; it is
        # the rollback and the control for any measurement.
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
    dispatcher = Dispatcher(WORKERS)
    try:
        return _reader(dispatcher)
    finally:
        dispatcher.close()
        # ThreadPoolExecutor joins its workers at interpreter exit, which would hold the
        # process open for the length of a running compile after the client is gone.
        # Exit now; a job's own process group is separate and is unaffected.
        WIRE.flush()
        os._exit(0)


if __name__ == "__main__":
    sys.exit(main())
