#!/usr/bin/env python3
"""One command that proves the MCP server still works.

    python3 tools/mcp/selftest.py         # exit 0 = safe to use, 1 = broken

Checks, in the order that fails cheapest:
  1. the manifest parses, every handler imports, and the database agrees with it
  2. the server starts and completes the MCP handshake
  3. every read-only tool answers with the advertised arguments
  4. bad arguments, unknown tools and write SQL are refused as tool errors
  5. resources list and read
  6. nothing but JSON-RPC ever appears on stdout (a stray print would corrupt the
     stream; this catches it here instead of in a session)

Registered as a step of tools/verify.py, so the server cannot rot silently.
"""
from __future__ import annotations

import json
import signal
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import paths  # noqa: E402

sys.path.insert(0, str(paths.TOOLS))

import db  # noqa: E402
import protocol  # noqa: E402
import registry  # noqa: E402

FAILURES: list[str] = []
CHECKS = [0]


def check(name: str, fn) -> object:
    """Run one check; record a failure instead of aborting the suite."""
    CHECKS[0] += 1
    try:
        value = fn()
    except Exception as exc:  # noqa: BLE001 - a failed check is data
        FAILURES.append(f"{name}: {type(exc).__name__}: {exc}")
        print(f"FAIL {name}: {type(exc).__name__}: {exc}")
        return None
    print(f"ok   {name}")
    return value


class Client:
    def __init__(self, proc: subprocess.Popen) -> None:
        self.proc = proc
        self.next_id = 0

    def send(self, message: dict) -> None:
        self.proc.stdin.write((json.dumps(message) + "\n").encode())
        self.proc.stdin.flush()

    def read(self) -> dict:
        line = self.proc.stdout.readline()
        if not line:
            raise RuntimeError("server closed the stream")
        return protocol.decode(line)

    def request(self, method: str, params: dict | None = None) -> dict:
        self.next_id += 1
        self.send({"jsonrpc": "2.0", "id": self.next_id, "method": method,
                   "params": params or {}})
        reply = self.read()
        if reply.get("id") != self.next_id:
            raise RuntimeError(f"reply id {reply.get('id')} != {self.next_id}")
        if "error" in reply:
            raise RuntimeError(f"{method} -> {reply['error']}")
        return reply["result"]

    def notify(self, method: str) -> None:
        self.send({"jsonrpc": "2.0", "method": method})

    def call(self, name: str, arguments: dict | None = None) -> dict:
        return self.request("tools/call", {"name": name, "arguments": arguments or {}})


def fixture_unit() -> str:
    conn = db.connect()
    db.init(conn)
    rows = conn.execute(
        "SELECT module, name FROM unit WHERE kind='code' ORDER BY text_size DESC"
    ).fetchall()
    if not rows:
        raise RuntimeError("no units in the database; run tools/db.py sync")
    for row in rows:
        module, name = row[0], row[1]
        asm = (paths.ROOT / "build" / "GF7E01" / ("asm" if module == "main" else f"{module}/asm")
               / f"{name}.s")
        if asm.is_file():
            return name if module == "main" else f"{module}:{name}"
    return rows[0][1] if rows[0][0] == "main" else f"{rows[0][0]}:{rows[0][1]}"


def _alarm(_signum, _frame):
    raise TimeoutError("selftest exceeded its wall-clock budget")


def main() -> int:
    signal.signal(signal.SIGALRM, _alarm)
    signal.alarm(600)

    loaded = check("registry loads and every handler imports", registry.load)
    check("database agrees with the manifest", lambda: _db_agrees())
    if loaded is None:
        return 1

    paths.STATE.mkdir(parents=True, exist_ok=True)
    log_path = paths.STATE / "selftest-server.log"
    proc = subprocess.Popen(
        [sys.executable, str(HERE / "server.py")],
        cwd=str(paths.ROOT), stdin=subprocess.PIPE, stdout=subprocess.PIPE,
        stderr=open(log_path, "wb"), start_new_session=True,
    )
    client = Client(proc)
    try:
        _suite(client, loaded)
    finally:
        signal.alarm(0)
        try:
            proc.stdin.close()
        except OSError:
            pass
        proc.terminate()
        try:
            proc.wait(timeout=10)
        except subprocess.TimeoutExpired:
            proc.kill()
        if FAILURES:
            tail = log_path.read_text(errors="replace").splitlines()[-20:]
            print("\nserver stderr (tail):")
            for line in tail:
                print(f"  {line}")
    print(f"\n{CHECKS[0] - len(FAILURES)}/{CHECKS[0]} checks passed")
    if FAILURES:
        for failure in FAILURES:
            print(f"  FAILED {failure}")
        return 1
    print("MCP SELFTEST OK")
    return 0


def _suite(client: Client, loaded: dict) -> None:
    init = check("handshake", lambda: client.request("initialize", {
        "protocolVersion": protocol.PROTOCOL_VERSION,
        "capabilities": {}, "clientInfo": {"name": "selftest", "version": "1"},
    }))
    if init is None:
        return
    client.notify("notifications/initialized")
    check("ping", lambda: client.request("ping"))

    listed = check("tools/list", lambda: client.request("tools/list"))
    if listed is None:
        return
    names = [t["name"] for t in listed["tools"]]
    declared = [t["name"] for t in loaded["tools"]]
    check("tools/list matches the manifest", lambda: _same(names, declared))
    check("every tool advertises an object schema",
          lambda: _all_schemas(listed["tools"]))
    check("lane list matches the schema", lambda: _lane_enum(loaded["tools"]))
    check("job tools declare wait",
          lambda: _jobs_declare_wait(listed["tools"]))

    unit = fixture_unit()
    print(f"     fixture unit: {unit}")
    calls = [
        ("project_status", {}),
        ("scoreboard", {"minutes": 60}),
        ("knowledge_playbook", {"limit": 3}),
        ("workqueue_summary", {}),
        ("workqueue_pull", {"limit": 2}),
        ("db_query", {"sql": "SELECT COUNT(*) AS n FROM unit"}),
        ("unit_functions", {"unit": unit}),
        ("unit_brief", {"unit": unit}),
        ("unit_info", {"unit": unit}),
        ("knowledge_screen", {"unit": unit}),
        ("unit_class", {"unit": unit}),
        ("interp_table", {"limit": 1}),
        ("lane_census", {"modules": ["m7"]}),
        ("job_list", {"limit": 3}),
    ]
    for name, arguments in calls:
        check(f"call {name}", lambda n=name, a=arguments: _expect_result(client, n, a))

    check("artifact sections", lambda: _artifact_or_missing(client, unit))

    started = check("job start returns a handle", lambda: _start_failing_job(client))
    if started:
        job_id = started["job"]
        check("job reaches a terminal state", lambda: _await_job(client, job_id))
        check("job result names the failure", lambda: _job_failure(client, job_id))
        check("job log is readable", lambda: _job_log(client, job_id))

    refused = [
        ("unknown argument", lambda: client.call("project_status", {"bogus": 1})),
        ("write SQL", lambda: client.call("db_query", {"sql": "DELETE FROM unit"})),
        ("unknown job", lambda: client.call("job_status", {"id": "nope"})),
        ("unknown lane", lambda: client.call("lane_run", {"lane": "no_such_lane"})),
        ("source outside the project", lambda: client.call(
            "unit_score", {"unit": unit, "source": "/etc/passwd"})),
    ]
    for label, fn in refused:
        check(f"refuses {label}", lambda f=fn: _expect_error(f()))

    check("unknown tool is a JSON-RPC error",
          lambda: _expect_rpc_error(client, "tools/call",
                                    {"name": "no_such_tool", "arguments": {}}))

    resources = check("resources/list", lambda: client.request("resources/list"))
    if resources is not None:
        check("every declared resource is listed", lambda: _same(
            [r["uri"] for r in resources["resources"]],
            [r["uri"] for r in loaded["resources"]]))
        for entry in loaded["resources"]:
            check(f"read {entry['uri']}", lambda uri=entry["uri"]: _read_resource(client, uri))

    check("unknown method is a JSON-RPC error",
          lambda: _expect_rpc_error(client, "no/such/method"))


def _db_agrees() -> None:
    conn = db.connect()
    db.init(conn)
    code = db.mcp_check(conn)
    if code:
        raise RuntimeError("run python3 tools/db.py mcp-sync, then re-run selftest")


def _same(got: list, want: list) -> None:
    if sorted(got) != sorted(want):
        raise RuntimeError(f"got {sorted(got)}, expected {sorted(want)}")


def _all_schemas(tools: list) -> None:
    for tool in tools:
        if tool["inputSchema"].get("type") != "object":
            raise RuntimeError(f"{tool['name']}: inputSchema is not an object schema")


def _lane_enum(tools: list) -> None:
    """The lane whitelist lives in the handler; the schema publishes it.

    Drift here is a refusal at call time for a lane that exists, so the selftest
    compares the two instead of trusting whoever added the lane to remember.
    """
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    from handlers import lanes  # noqa: PLC0415

    loaded = {t["name"]: t for t in tools}
    enum = loaded["lane_run"]["inputSchema"]["properties"]["lane"].get("enum") or []
    if sorted(enum) != sorted(lanes.LANES):
        missing = sorted(set(lanes.LANES) - set(enum))
        extra = sorted(set(enum) - set(lanes.LANES))
        raise RuntimeError(f"lane enum drift: missing {missing}, stale {extra}")
    for name in enum:
        if not (paths.TOOLS / lanes.LANES[name]).is_file():
            raise RuntimeError(f"lane {name}: no script {lanes.LANES[name]}")


def _jobs_declare_wait(tools: list) -> None:
    loaded = {t["name"]: t for t in registry.tools()}
    for tool in tools:
        if loaded[tool["name"]].get("job"):
            if "wait" not in tool["inputSchema"].get("properties", {}):
                raise RuntimeError(f"{tool['name']}: job tool without a wait argument")


def _expect_result(client: Client, name: str, arguments: dict) -> None:
    reply = client.call(name, arguments)
    if reply.get("isError"):
        raise RuntimeError(_text(reply)[:400])
    if not isinstance(reply.get("structuredContent"), dict):
        raise RuntimeError("no structuredContent in the reply")


def _expect_error(reply: dict) -> None:
    if not reply.get("isError"):
        raise RuntimeError("call succeeded but should have been refused")


def _expect_rpc_error(client: Client, method: str, params: dict | None = None) -> None:
    client.next_id += 1
    client.send({"jsonrpc": "2.0", "id": client.next_id, "method": method,
                 "params": params or {}})
    reply = client.read()
    if "error" not in reply:
        raise RuntimeError("expected a JSON-RPC error, got a result")


def _text(reply: dict) -> str:
    return "\n".join(block.get("text", "") for block in reply.get("content", []))


def _read_resource(client: Client, uri: str) -> None:
    reply = client.request("resources/read", {"uri": uri})
    contents = reply.get("contents") or []
    if not contents or not contents[0].get("text"):
        raise RuntimeError(f"{uri}: empty contents")


def _artifact_or_missing(client: Client, unit: str) -> None:
    reply = client.call("artifact", {"unit": unit, "kind": "sections", "limit": 40})
    if reply.get("isError"):
        text = _text(reply)
        if "no retail object" in text:
            print("     (no retail object on disk; artifact refused as designed)")
            return
        raise RuntimeError(text[:400])


def _start_failing_job(client: Client) -> dict:
    """Exercise the whole job path cheaply: an unknown unit fails after spawn."""
    reply = client.call("match_sweep", {"unit": "selftest_missing_unit",
                                        "source": "README"})
    if reply.get("isError"):
        raise RuntimeError(_text(reply)[:300])
    data = reply["structuredContent"]
    if not data.get("job"):
        raise RuntimeError(f"job tool returned no job id: {data}")
    return data


def _await_job(client: Client, job_id: str) -> None:
    terminal = ("done", "failed", "cancelled", "lost")
    for _ in range(200):
        reply = client.call("job_status", {"id": job_id})
        if reply.get("isError"):
            raise RuntimeError(_text(reply)[:300])
        state = reply["structuredContent"].get("state")
        if state in terminal:
            if state != "failed":
                raise RuntimeError(f"expected the job to fail, got {state!r}")
            return
        time.sleep(0.1)
    raise RuntimeError("job did not reach a terminal state within 20s")


def _job_failure(client: Client, job_id: str) -> None:
    data = client.call("job_status", {"id": job_id})["structuredContent"]
    error = str((data.get("result") or {}).get("error", ""))
    if "unit" not in error.lower():
        raise RuntimeError(f"job result does not name the failure: {data.get('result')}")


def _job_log(client: Client, job_id: str) -> None:
    reply = client.call("job_log", {"id": job_id, "tail": 5})
    if reply.get("isError"):
        raise RuntimeError(_text(reply)[:300])


if __name__ == "__main__":
    sys.exit(main())