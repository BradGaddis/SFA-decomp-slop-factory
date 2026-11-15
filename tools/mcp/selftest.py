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

import inspect
import json
import re
import signal
import sqlite3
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
import selftest_fixers  # noqa: E402
import selftest_glob  # noqa: E402
import selftest_granular  # noqa: E402
import selftest_monkey  # noqa: E402
import selftest_piece  # noqa: E402
import selftest_tools  # noqa: E402
import selftest_watch  # noqa: E402
import selftest_workup  # noqa: E402
import selftest_devkitpro  # noqa: E402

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

    def pipeline(self, calls: list[tuple[str, dict]]) -> dict[int, dict]:
        """Send every call before reading any reply, then match replies by id.

        The point is that they overlap: a serialised server still answers all of them,
        just later, so the caller measures the wall clock.
        """
        expected: set[int] = set()
        for name, arguments in calls:
            self.next_id += 1
            expected.add(self.next_id)
            self.send({"jsonrpc": "2.0", "id": self.next_id, "method": "tools/call",
                       "params": {"name": name, "arguments": arguments}})
        replies: dict[int, dict] = {}
        while len(replies) < len(expected):
            reply = self.read()
            request_id = reply.get("id")
            if request_id not in expected:
                raise RuntimeError(f"reply for unknown request id {request_id!r}")
            replies[request_id] = reply
        return replies



def fixture_matched() -> dict | None:
    """A small matched unit with a source and the object build.ninja produced.

    The compile-backed checks need all three or they measure a path, not a behaviour.
    """
    conn = db.connect()
    db.init(conn)
    rows = conn.execute(
        "SELECT module, name, text_size, c_path FROM unit "
        "WHERE status='matched' AND kind='code' AND c_path IS NOT NULL AND text_size > 0 "
        "ORDER BY text_size ASC"
    ).fetchall()
    for row in rows:
        module, name = row[0], row[1]
        sub = Path("build/GF7E01") / ("src" if module == "main" else f"{module}/src")
        obj = paths.ROOT / sub / f"{name}.o"
        src = paths.ROOT / row[3]
        if obj.is_file() and src.is_file():
            unit = name if module == "main" else f"{module}:{name}"
            return {"unit": unit, "module": module, "name": name,
                    "source": row[3], "text_size": row[2], "object": obj}
    return None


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


def fixture_tu_unit() -> str:
    """A unit in a multi-member cluster with an open member, so tu_members has work to do.

    The cluster table lives in project.db (tools/tu_join.py --rebuild). Return the first
    member label as tu_cluster stores it ('module:name', including main).
    """
    path = paths.SCRATCH / "project.db"
    if not path.is_file():
        raise RuntimeError("scratch/data/project.db is missing; run tools/db.py sync")
    conn = sqlite3.connect(f"file:{path}?mode=ro", uri=True)
    try:
        rows = conn.execute("SELECT cluster, units FROM tu_cluster WHERE unmatched>0").fetchall()
    finally:
        conn.close()
    for _cluster, units_json in rows:
        members = json.loads(units_json or "[]")
        if len(members) > 1:
            return members[0]
    raise RuntimeError("no multi-member cluster with an open member in tu_cluster; "
                       "run tools/tu_join.py --index --rebuild")


def fixture_census_unit() -> str:
    """A unit the unit_class census classified, so the check proves a row, not a path."""
    path = paths.SCRATCH / "unit_class.db"
    if not path.is_file():
        raise RuntimeError("scratch/data/unit_class.db is missing; "
                           "run tools/unit_classify.py")
    conn = sqlite3.connect(f"file:{path}?mode=ro", uri=True)
    try:
        row = conn.execute(
            "SELECT module, name FROM unit_class "
            "WHERE verdict IS NOT NULL AND verdict!='' AND text_size>0 "
            "ORDER BY text_size DESC LIMIT 1").fetchone()
    finally:
        conn.close()
    if row is None:
        raise RuntimeError("the unit_class census has no classified rows")
    return row[1] if row[0] == "main" else f"{row[0]}:{row[1]}"


def _alarm(_signum, _frame):
    raise TimeoutError("selftest exceeded its wall-clock budget")


def _fixer_flags_are_lists() -> None:
    """A fixer's default flags must be ONE list, not loose strings.

    _post_command does `script, takes, *extra = spec` then expands `extra[0]` as a sequence.
    Registering `("w_drop_extab.py", "obj", "extab", "extabindex")` therefore emitted
    `w_repair2_drop_sections.py <obj> e x t a b` (one character per flag) and the build broke
    on the next ninja - diagnosed only from a lane's refused manifest.
    """
    from handlers import protofast as PF  # noqa: PLC0415

    bad = []
    for name, spec in PF.FIXERS.items():
        extra = list(spec[2:])
        if len(extra) > 1 or (extra and isinstance(extra[0], str)):
            bad.append(f"{name}: {extra!r}")
    if bad:
        raise ValueError("fixer defaults must be one list: " + "; ".join(bad))


def main() -> int:
    signal.signal(signal.SIGALRM, _alarm)
    signal.alarm(600)

    loaded = check("registry loads and every handler imports", registry.load)
    check("database agrees with the manifest", lambda: _db_agrees())
    check("fixer registry default flags are lists", _fixer_flags_are_lists)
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
    check("schema and handler signature agree",
          lambda: _signatures_agree(loaded["tools"]))
    check("argument validation checks array items", _array_items_validated)
    check("a module cached before a helper existed still works", _module_flag_shim)
    check("lane list matches the schema", lambda: _lane_enum(loaded["tools"]))
    check("lane table has no duplicate keys", _lane_table_has_no_duplicates)
    check("lane whitelist covers the wave vocabulary",
          lambda: _lane_coverage(loaded["tools"]))
    check("job tools declare wait",
          lambda: _jobs_declare_wait(listed["tools"]))
    check("long compiles are jobs", _long_compiles_are_jobs)
    check("jobs lock the tree they write", _job_locks_cover_shared_tree)
    check("a bounded post step is killed at its deadline", _bounded_step_dies)
    check("a running job reports what it waits on", _waiting_on_is_reported)
    check("the wave index serves briefs", _wave_index_serves_briefs)
    check("registered flags reach the factory ladder",
          _registered_flags_reach_the_ladder)
    check("wall fixers are registered", _wall_fixers_are_registered)
    check("publication refuses asm blocks", _publish_refuses_asm)
    check("captured stdout is per thread", _capture_is_thread_scoped)
    check("the latency ledger records calls", lambda: _latency_ledger(client))
    check("concurrent reads overlap", lambda: _concurrent_reads_overlap(client))
    check("a tool lookup never waits for a reload", _reload_never_blocks_a_call)
    check("database-only mutations have their own lane", _db_lane_declared)
    check("a compute overrun keeps its lane until it ends", _compute_overrun_keeps_lane)

    unit = fixture_unit()
    print(f"     fixture unit: {unit}")
    census_unit = check("census fixture is a classified unit", fixture_census_unit)
    tu_unit = check("TU fixture is in a multi-member cluster", fixture_tu_unit)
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
        # The candidate-factory read tools answer from the database; a wave may not
        # exist yet, and each still returns a structured body rather than an error.
        ("untried", {"unit": unit, "limit": 5}),
        ("spend", {"limit": 3}),
        # Factory operations: every one must answer without a wave existing yet.
        ("factory_heartbeat", {}),
        ("factory_audit", {}),
        ("factory_invalidate", {"dry_run": True, "blocker": "text"}),
        ("installable_ready", {"limit": 2}),
        ("body_twin", {"limit": 2}),
        ("rule_revalidate", {}),
        ("defect_list", {"limit": 2}),
        ("cpp_profile", {"unit": unit}),
        ("unit_names", {"unit": unit}),
        ("name_report", {}),
        ("symbol_search", {"query": "Arwing", "limit": 3}),
    ]
    if census_unit:
        calls.append(("unit_class_row", {"unit": census_unit}))
        calls.append(("unit_class_summary", {}))
    if tu_unit:
        calls.append(("tu_census", {}))
        calls.append(("tu_members", {"unit": tu_unit}))
    for name, arguments in calls:
        check(f"call {name}", lambda n=name, a=arguments: _expect_result(client, n, a))

    if census_unit:
        check("unit_class_row reports the census verdict",
              lambda: _unit_class_census(client, census_unit))
        check("unit_class_row answers an unknown unit as not classified",
              lambda: _unit_class_unknown(client))
        check("unit_class_summary reports positive bytes",
              lambda: _unit_class_summary_bytes(client))
    if tu_unit:
        check("tu_members returns a multi-member cluster",
              lambda: _tu_members_multi(client, tu_unit))

    check("untried excludes a lever the unit already tried",
          lambda: _untried_disjoint(client, unit))
    check("spend ranks a plan without running it",
          lambda: _spend_plan(client))
    check("factory heartbeat answers a verdict and a coverage percent",
          lambda: _heartbeat_verdict(client))
    check("factory audit returns fixable checks",
          lambda: _audit_shape(client))
    check("factory invalidate dry run writes nothing",
          lambda: _invalidate_is_read(client))
    check("defect ledger round-trips",
          lambda: _defect_roundtrip(client))
    check("cpp_profile separates vtable dispatch from a function-pointer member",
          lambda: _cpp_profile_contract(client, unit))

    check("artifact sections", lambda: _artifact_or_missing(client, unit))

    matched = fixture_matched()
    if matched is None:
        print("     (no matched unit with a source and a built object; "
              "skipping the measurement checks)")
    else:
        print(f"     measurement fixture: {matched['unit']} "
              f"({matched['text_size']} bytes)")
        check("match_score without a source scores the built object",
              lambda: _match_score_built(client, matched))
        check("unit_functions reports the unit's measured status",
              lambda: _unit_functions_status(client, matched))
        check("unit_info reports the split's text size",
              lambda: _unit_info_size(client, unit))
        check("artifact symbols are scoped to the unit",
              lambda: _artifact_symbols_scoped(client, unit))
        check("unit_class hint flags is a list",
              lambda: _unit_class_hint(client, matched))
        check("unit_build_flags reports the registered recipe",
              lambda: _unit_build_flags(client, matched))
        check("scoring tools agree on one recipe",
              lambda: _recipe_agrees(client, matched))
        check("unit_score applies a manifest post",
              lambda: _manifest_post(client, matched))
        check("a failed manifest post cannot pass acceptance",
              lambda: _post_failure_blocks(client, matched))
        check("the scoring recipe is the build's recipe",
              lambda: _recipe_is_build_recipe())
        check("lane_census scopes every block to the modules asked for",
              lambda: _lane_census_scoped(client, matched["module"]))

    # The granular diff tools make claims (zero compiles on the object path, honest
    # truncation, lexicographic deltas, .cp staging) that an agent will act on; prove them
    # every run instead of once by hand.
    battery = check("granular battle battery loads", selftest_granular.checks)
    for name, fn in battery or []:
        check(name, fn)
    battery = check("piece battle battery loads", selftest_piece.checks)
    for name, fn in battery or []:
        check(name, fn)
    battery = check("glob battle battery loads", selftest_glob.checks)
    for name, fn in battery or []:
        check(name, fn)
    battery = check("fixer battle battery loads", selftest_fixers.checks)
    for name, fn in battery or []:
        check(name, fn)
    battery = check("workup battle battery loads", selftest_workup.checks)
    for name, fn in battery or []:
        check(name, fn)
    battery = check("declaration/adoption battle battery loads", selftest_tools.checks)
    for name, fn in battery or []:
        check(name, fn)
    battery = check("monkey battle battery loads", selftest_monkey.checks)
    for name, fn in battery or []:
        check(name, fn)
    battery = check("factory watch battle battery loads", selftest_watch.checks)
    for name, fn in battery or []:
        check(name, fn)
    battery = check("devkitPro buildscripts battle battery loads",
                    selftest_devkitpro.checks)
    for name, fn in battery or []:
        check(name, fn)
    check("a call ledger row carries the unit the call touched",
          lambda: _mcp_call_effect(client, unit))
    if matched:
        check("a measurement through the server carries the tool",
              lambda: _mcp_measure_attributed(client, matched))

    check("db_query reads a keyword inside a literal",
          lambda: _db_query_literal(client))
    check("db_query allows the replace() scalar function",
          lambda: _db_query_replace(client))
    check("db_query reports a bad column as a clean error",
          lambda: _db_query_clean_error(client))
    check("workqueue_pull refuses a negative limit",
          lambda: _pull_refuses_negative(client))
    check("joined_score ok means the run matches",
          lambda: _joined_score_ok(client, tu_unit))
    if tu_unit:
        check("tu_members agrees with its own member list",
              lambda: _tu_members_agree(client, tu_unit))

    started = check("job start returns a handle", lambda: _start_failing_job(client))
    if started:
        job_id = started["job"]
        check("job reaches a terminal state", lambda: _await_job(client, job_id))
        check("job result names the failure", lambda: _job_failure(client, job_id))
        check("job log is readable", lambda: _job_log(client, job_id))
        check("a finished job leaves no zombie", lambda: _job_leaves_no_zombie(client))
        # The fixture job is evidence for this run, not for the next one: 20 selftest runs
        # had left 20 records in front of every real job a wave asked job_list for.
        check("job fixture is cleaned up", lambda: _cleanup_job(job_id))

    check("a finished job reports the handler's answer",
          lambda: _job_result_payload(client))
    check("a waited job returns the failure", lambda: _waited_job_fails(client))
    check("install_manifest reports a pre-flight refusal",
          lambda: _install_refusal(client))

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


def _mcp_measure_attributed(client: Client, matched: dict) -> None:
    """A compile made THROUGH the server must land in body_measure under the tool's name.

    Calling the handler in-process proves nothing here: capture.call runs the handler on
    another thread, so this is the only check that sees the real dispatcher path.
    """
    reply = client.call("unit_score", {"unit": matched["unit"],
                                       "source": matched["source"]})
    if reply.get("isError"):
        raise RuntimeError(_text(reply)[:300])
    # body_measure keys on the QUALIFIED name even for main; the bare name is a lookup
    # convenience elsewhere, and using it here made a working attribution look broken.
    full = f"{matched['module']}:{matched['name']}"
    deadline = time.time() + 20.0
    while time.time() < deadline:
        conn = db.connect()
        try:
            row = conn.execute(
                "SELECT tool FROM body_measure WHERE unit=? AND tool='unit_score' "
                "ORDER BY ts DESC LIMIT 1", (full,)).fetchone()
        finally:
            conn.close()
        if row:
            return
        time.sleep(0.25)
    raise RuntimeError("a measurement through the server was not attributed to unit_score")


def _mcp_call_effect(client: Client, unit: str) -> None:
    """The call ledger must record WHAT a call produced, not only that it ran.

    metrics.record happens after the reply is sent, so poll briefly rather than racing it.
    """
    reply = client.call("unit_info", {"unit": unit})
    if reply.get("isError"):
        raise RuntimeError(_text(reply)[:300])
    deadline = time.time() + 5.0
    row = None
    while time.time() < deadline:
        conn = db.connect()
        try:
            row = conn.execute(
                "SELECT unit FROM mcp_call WHERE tool='unit_info' ORDER BY id DESC LIMIT 1"
            ).fetchone()
        finally:
            conn.close()
        if row and row[0]:
            break
        time.sleep(0.1)
    if not row:
        raise RuntimeError("unit_info wrote no mcp_call row")
    if not row[0]:
        raise RuntimeError("mcp_call.unit is null after a call that returned a unit")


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


def _signatures_agree(tools: list) -> None:
    """Every advertised argument must be accepted, and every accepted one advertised.

    `registry.load()` only checks that the keys exist, so a schema that promises `limit` to
    a handler without it (or hides one the handler takes) stays green until a wave calls it.
    A job tool's `wait` is consumed by the server and is the one allowed exception.
    """
    for tool in tools:
        params = inspect.signature(tool["fn"]).parameters
        if any(p.kind is p.VAR_KEYWORD for p in params.values()):
            continue
        props = set(tool["inputSchema"].get("properties", {}))
        # `wait` and the per-call `timeout_s` are consumed by the server for a job tool.
        accepted = set(params) | ({"wait", "timeout_s"} if tool.get("job") else set())
        extra = props - accepted
        hidden = set(params) - props
        if extra:
            raise RuntimeError(f"{tool['name']}: schema promises {sorted(extra)}, "
                               f"handler does not accept them")
        if hidden:
            raise RuntimeError(f"{tool['name']}: handler accepts {sorted(hidden)}, "
                               f"schema does not advertise them")
        required = set(tool["inputSchema"].get("required", []))
        if required - set(params):
            raise RuntimeError(f"{tool['name']}: required {sorted(required - set(params))} "
                               f"are not handler parameters")


def _array_items_validated() -> None:
    import capture  # noqa: PLC0415

    schema = {"type": "object", "properties": {"units": {"type": "array",
                                                         "items": {"type": "string"}}}}
    capture.validate_args({"units": ["m8:fn_11_2C22C"]}, schema)
    try:
        capture.validate_args({"units": [7]}, schema)
    except ValueError as exc:
        if "units[0]" not in str(exc):
            raise RuntimeError(f"unhelpful item error: {exc}") from None
        return
    raise RuntimeError("an array of integers passed a schema of strings")


def _capture_is_thread_scoped() -> None:
    """Each concurrent call must get its own captured stdout, not its neighbour's.

    `contextlib.redirect_stdout` swaps the process-global sys.stdout, so two handlers
    sharing it would interleave into one StringIO. This is the check that keeps the
    thread-aware router honest.
    """
    import capture  # noqa: PLC0415
    import threading  # noqa: PLC0415

    def body(token: int):
        def fn() -> int:
            print(f"MARK{token}A")
            time.sleep(0.05)
            print(f"MARK{token}B")
            return token
        return fn

    errors: list[str] = []
    lock = threading.Lock()

    def run(token: int) -> None:
        try:
            data, captured = capture.call(body(token), {}, 30)
            if data != token:
                raise RuntimeError(f"handler returned {data}, expected {token}")
            if f"MARK{token}A" not in captured or f"MARK{token}B" not in captured:
                raise RuntimeError(f"thread {token} lost its own output: {captured!r}")
            stolen = [t for t in range(6)
                      if t != token and (f"MARK{t}A" in captured or f"MARK{t}B" in captured)]
            if stolen:
                raise RuntimeError(f"thread {token} captured thread {stolen} output: "
                                   f"{captured!r}")
        except Exception as exc:  # noqa: BLE001 - collected, not raised in a thread
            with lock:
                errors.append(f"{type(exc).__name__}: {exc}")

    threads = [threading.Thread(target=run, args=(token,), daemon=True) for token in range(6)]
    for thread in threads:
        thread.start()
    for thread in threads:
        thread.join(30)
    if errors:
        raise RuntimeError("; ".join(errors))


def _latency_ledger(client: Client) -> None:
    """Every call must leave a row, and the ledger must be readable as a tool."""
    # 60 minutes, not 10: the suite can spend more than ten minutes in long checks, and a
    # server restart mid-run then leaves the short window empty even though the ledger is
    # healthy.  The question is "does every call leave a row", not "was one recent".
    reply = client.call("mcp_latency", {"minutes": 60})
    if reply.get("isError"):
        raise RuntimeError(_text(reply)[:300])
    data = reply["structuredContent"]
    if not data.get("calls"):
        # One fresh call and one retry, in case the ledger row lands after the summary.
        for _ in range(2):
            client.call("db_query", {"sql": "SELECT 1 AS n"})
            time.sleep(0.3)
            data = client.call("mcp_latency", {"minutes": 60})["structuredContent"]
            if data.get("calls"):
                break
    if not data.get("calls"):
        raise RuntimeError("the latency ledger recorded no calls")
    for key in ("queue_p50_ms", "queue_p95_ms", "workers", "verdict"):
        if key not in data:
            raise RuntimeError(f"mcp_latency did not report {key}: {sorted(data)}")
    if data.get("verdict") not in ("healthy", "throttled"):
        raise RuntimeError(f"unexpected verdict {data.get('verdict')!r}")


def _concurrent_reads_overlap(client: Client) -> None:
    """Six pipelined reads must finish in well under the time six serialised reads take."""
    config = client.call("mcp_latency", {"minutes": 5})["structuredContent"]
    workers = config.get("workers") or 1
    if workers < 2:
        print("     (single-worker server; concurrency check skipped)")
        return
    sql = ("WITH RECURSIVE c(x) AS (SELECT 1 UNION ALL SELECT x+1 FROM c WHERE x<4000000) "
           "SELECT COUNT(*) AS n FROM c")
    count = min(6, workers)
    started = time.time()
    replies = client.pipeline([("db_query", {"sql": sql})] * count)
    wall = time.time() - started
    if len(replies) != count:
        raise RuntimeError(f"{count} pipelined calls returned {len(replies)} replies")
    for request_id, reply in replies.items():
        if (reply.get("result") or {}).get("isError"):
            raise RuntimeError(f"call {request_id} failed: {_text(reply)[:200]}")
    # One query measures ~0.45 s here; serialised they cannot beat count * 0.45.
    budget = max(1.2, 0.45 * count * 0.55)
    if wall > budget:
        raise RuntimeError(f"{count} concurrent reads took {wall:.2f}s "
                           f"(budget {budget:.2f}s); the reader loop is still serialising")


def _reload_never_blocks_a_call() -> None:
    """Looking a tool up must never wait for a hot reload.

    The server looked the tool up on the dispatch path while already holding the read
    side of the reload gate, then asked to reload, which waits for the read side to
    drain - including its own. That self-deadlock froze every call until a restart;
    the ledger recorded reads waiting 421s to do 0.1s of work. No file is touched here:
    the staleness the reloader would see is simulated in memory.
    """
    import threading  # noqa: PLC0415

    import registry  # noqa: PLC0415

    registry.load()
    saved = registry._STAMP
    registry._STAMP = ("forced-stale",)
    finished: list[str] = []

    def call_shape() -> None:
        with registry.in_call():      # what Dispatcher._run holds
            registry.tool("db_query")  # what handle() does inside it
        finished.append("done")

    thread = threading.Thread(target=call_shape, daemon=True)
    thread.start()
    thread.join(10)
    if not finished:
        raise RuntimeError("a tool lookup deadlocked behind the reload gate")
    if registry.DEFER._readers or registry.DEFER._writer:
        raise RuntimeError(
            f"the reload gate was left dirty: readers={registry.DEFER._readers} "
            f"writer={registry.DEFER._writer}")
    # A reload that cannot drain must defer, never raise or block the caller.
    registry._STAMP = ("forced-stale-2",)
    if registry.refresh(timeout=0.0) not in (True, False):
        raise RuntimeError("refresh did not answer")
    registry._STAMP = saved


def _db_lane_declared() -> None:
    """Database-only mutations must not share the one compile worker.

    `lane_claim` waited 884s for 0.0s of work while a 900s sweep held the compute
    worker. These tools answer in tens of milliseconds and only touch SQLite, so they
    are declared onto their own lane rather than inferred from their side effect.
    """
    import registry  # noqa: PLC0415

    registry.load()
    must = ("lane_claim", "lane_finish", "lane_release", "lane_notify", "defect_add",
            "defect_fix", "finding_add", "wave_findings", "scoreboard",
            "factory_invalidate", "rule_revalidate", "permute_add_strategy")
    missing = [name for name in must if registry.tool(name).get("lane") != "db"]
    if missing:
        raise RuntimeError(f"these tools would queue behind a compile: {', '.join(missing)}")
    wrong = [t["name"] for t in registry.tools()
             if t.get("lane") == "db" and t["side_effect"] != "mutate"]
    if wrong:
        raise RuntimeError(f"only mutations belong on the db lane: {', '.join(wrong)}")


def _compute_overrun_keeps_lane() -> None:
    """A compute handler that overruns its ceiling must not be abandoned.

    `shutdown(wait=False)` used to free the single compute worker while the handler
    kept running, so the next call started a second compile over the same tree. With
    abandonment off the call waits the overrun out and says so; the read lane keeps
    the old behaviour because abandoning a read leaves nothing half-written.
    """
    import capture  # noqa: PLC0415

    def slow():
        time.sleep(0.4)
        return "finished"

    started = time.time()
    data, captured = capture.call(slow, {}, 0.1, abandon=False)
    waited = time.time() - started
    if data != "finished":
        raise RuntimeError(f"the overrun lost its result: {data!r}")
    if waited < 0.35:
        raise RuntimeError(f"returned after {waited:.2f}s; the handler was still running")
    if "ceiling" not in captured:
        raise RuntimeError(f"the overrun was not reported: {captured!r}")
    try:
        capture.call(slow, {}, 0.1)
    except capture.CaptureTimeout:
        return
    raise RuntimeError("the abandoning path stopped enforcing its ceiling")


def _bounded_step_dies() -> None:
    """A post step must not outlive its deadline, and neither may its children.

    The fixer chain is dozens of shell/python steps with no ceiling of their own. One
    wedged step held a post_chain call open indefinitely (and on the compute lane the
    MCP ceiling no longer fires), so the deadline has to kill the whole group.
    """
    import subprocess  # noqa: PLC0415

    from handlers import lanes  # noqa: PLC0415

    started = time.time()
    proc = lanes.run_bounded("sleep 30; echo never", 0.3, shell=True)
    took = time.time() - started
    if proc.returncode != 124:
        raise RuntimeError(f"a wedged step returned {proc.returncode}, expected 124")
    if took > 8:
        raise RuntimeError(f"the deadline took {took:.1f}s to fire")
    time.sleep(0.2)
    left = subprocess.run(["pgrep", "-f", "sleep 30; echo never"],
                          capture_output=True, text=True).stdout.split()
    if left:
        raise RuntimeError(f"the step's children survived the kill: {left}")


def _waiting_on_is_reported() -> None:
    """A running job must say WHICH step it is blocked in, not just 'running'."""
    import os  # noqa: PLC0415
    import subprocess  # noqa: PLC0415
    import threading  # noqa: PLC0415

    import jobs  # noqa: PLC0415

    # Fork from a WORKER thread, the way ProcessPoolExecutor and every subprocess call
    # inside a handler does: a child belongs to the thread that forked it, so reading
    # only the main thread's /proc children reported nothing while six compilers ran.
    child: list[subprocess.Popen] = []

    def spawn() -> None:
        child.append(subprocess.Popen(["sleep", "5"], start_new_session=True))

    thread = threading.Thread(target=spawn)
    thread.start()
    thread.join(10)
    if not child:
        raise RuntimeError("the probe thread did not start a child")
    proc = child[0]
    try:
        rows = jobs._waiting_on(os.getpid())
        mine = [r for r in rows if r["pid"] == proc.pid]
        if not mine:
            raise RuntimeError(f"the running child {proc.pid} is not reported: {rows}")
        if "sleep" not in mine[0]["cmd"]:
            raise RuntimeError(f"the waiting step is unnamed: {mine[0]}")
        if mine[0]["for_s"] < 0:
            raise RuntimeError(f"negative elapsed time: {mine[0]}")
    finally:
        proc.kill()
        proc.wait(timeout=5)


def _wave_index_serves_briefs() -> None:
    """A brief must not re-walk the wave archive: 469k files, 7.7 GB, 13s per call idle.

    The walk is the same for every unit, so it lives in scratch/data/wave_index.db and a
    query costs milliseconds. This check fails if a brief falls back to the recursive glob.
    """
    import lane_brief as LB  # noqa: PLC0415

    con = LB._wave_conn()
    try:
        rows = con.execute("SELECT COUNT(*) FROM body").fetchone()[0]
        if rows == 0:
            if not LB.refresh_wave_index(con, force=True):
                raise RuntimeError("the wave index could not be built")
        # Refresh OUTSIDE the measured window.  `_unindexed_bodies` refreshes when the index
        # is due, and under a live factory the due refresh can take 20 s; that is index
        # maintenance, not the query this check is about.  Settling it first makes the check
        # deterministic instead of load-dependent.
        LB.refresh_wave_index(con)
        started = time.time()
        got = LB._unindexed_bodies("fn_801D66D8", wave=con)
        took = time.time() - started
        if took > 2.0:
            raise RuntimeError(f"a wave-body query took {took:.1f}s: the index is not being used")
        if not isinstance(got, list):
            raise RuntimeError(f"the index returned {type(got).__name__}, expected a list")
    finally:
        con.close()


def _registered_flags_reach_the_ladder() -> None:
    """An agent-contributed flags row must be a real factory search dimension."""
    import cand_search as CS  # noqa: PLC0415
    con = sqlite3.connect(":memory:")
    con.row_factory = sqlite3.Row
    try:
        con.execute("CREATE TABLE permute_strategy ("
                    "name TEXT PRIMARY KEY, kind TEXT, params TEXT, notes TEXT, "
                    "author TEXT, ts REAL, scope TEXT DEFAULT '', evidence TEXT DEFAULT '')")
        con.execute("CREATE TABLE body_measure ("
                    "flags TEXT, size_equal INTEGER, seq_exact REAL, folded_exact REAL)")
        con.execute("INSERT INTO permute_strategy(name,kind,params,ts) VALUES "
                    "('selftest_flags','flags','{\"flags\":\"-opt selftest_return\"}',1)")
        con.commit()
        ladder = CS.flag_ladder("-O4,p", limit=5, con=con)
    finally:
        con.close()
    want = "-O4,p -opt selftest_return"
    if want not in ladder:
        raise RuntimeError(f"a registered flag did not reach the ladder: {ladder}")
    if want not in ladder[:2]:
        raise RuntimeError(f"an unmeasured registered flag was not explored: {ladder}")
    merged = CS._flag_lines_from_params({"flag": "-opt selftest_return"}, "-O4,p")
    if merged != [want]:
        raise RuntimeError(f"the fragment merge changed: {merged}")


def _wall_fixers_are_registered() -> None:
    """Every fixer the wall map recommends must exist in the post chain.

    `reuse.WALL_FIXERS` named `prologue_move` for no-compiling-body and body-mismatch, but
    the fixer was never added to `protofast.FIXERS`; post_plan and the priors filter silently
    dropped it, so the factory never tried it.  This guard makes that class of omission fail
    the suite instead of hiding in the wall advice.
    """
    import reuse  # noqa: PLC0415
    from handlers.protofast import FIXERS  # noqa: PLC0415

    missing = {wall: [f for f in fixers if f not in FIXERS]
               for wall, fixers in reuse.WALL_FIXERS.items()}
    missing = {wall: fs for wall, fs in missing.items() if fs}
    if missing:
        raise RuntimeError(f"wall fixers missing from FIXERS: {missing}")


def _publish_refuses_asm() -> None:
    """No factory publication path may store a transcribed asm block as a body."""
    from handlers.publish import publish_measured_body  # noqa: PLC0415

    # The unit only has to EXIST for the refusal path to be reached; the hardcoded
    # main:fn_80180D0C stopped resolving when that unit was folded into a TU, and the check
    # then failed with "unknown unit" instead of testing publication.
    out = publish_measured_body(
        fixture_unit(), "asm void fn(void) { nop }\n",
        row={}, compiler="GC/2.6", flags=[], wave="selftest_asm",
        label="asm", author="selftest")
    if out.get("published"):
        raise RuntimeError("an asm body was published as a candidate")
    if not out.get("asm_block"):
        raise RuntimeError("the asm body was not identified")


def _module_flag_shim() -> None:
    """The server holds imported modules for its lifetime.

    A helper added to tools/match.py after boot is invisible to the handle the handlers use,
    which surfaced as AttributeError: with_module_flags and a wave reporting two tools
    "broken". Delete the attribute here and prove the shim still applies the rule.
    """
    import match as M  # noqa: PLC0415

    from handlers import lanes  # noqa: PLC0415

    had = getattr(M, "with_module_flags", None)
    try:
        if had is not None:
            delattr(M, "with_module_flags")
        flags = lanes._module_flags("m8", ["-O4,p"])
    finally:
        if had is not None and not hasattr(M, "with_module_flags"):
            setattr(M, "with_module_flags", had)
    if "-sdata" not in flags:
        raise RuntimeError(f"a REL unit scored without small-data flags: {flags}")


def _lane_table_has_no_duplicates() -> None:
    """A duplicate dict key collapses silently, hiding a lane from the enum."""
    from handlers import lanes  # noqa: PLC0415

    source = (HERE / "handlers" / "lanes.py").read_text()
    block = source.split("LANES = {", 1)[1].split("\n}", 1)[0]
    keys = re.findall(r'^\s+"([a-z0-9_]+)":', block, re.MULTILINE)
    duplicates = sorted({key for key in keys if keys.count(key) > 1})
    if duplicates:
        raise RuntimeError(f"duplicate LANES keys collapse: {duplicates}")
    if len(keys) != len(lanes.LANES):
        raise RuntimeError(f"{len(keys)} declarations but {len(lanes.LANES)} lanes")


def _lane_coverage(tools: list) -> None:
    """Lanes the waves already run from a shell, checked by the selftest so a later edit
    cannot silently drop one and send an agent back to re-deriving flags by hand."""
    from handlers import lanes  # noqa: PLC0415

    required = {"sdk_match", "score_unit", "jt_lane", "poolfam_wave", "w_ataddr",
                "gh2_sweep", "gh2_remedy", "gh2_atlas", "gh2_bagsim", "interp_wall"}
    enum = {t["name"]: t for t in tools}["lane_run"]["inputSchema"]["properties"]["lane"].get(
        "enum") or []
    missing = sorted(required - set(enum))
    if missing:
        raise RuntimeError(f"lane_run cannot reach {missing}")
    for name, script in lanes.LANES.items():
        text = (paths.TOOLS / script).read_text(errors="replace")
        # A lane that does not read argv would ignore `args` and report a green run that
        # did something else entirely.
        if "argparse" not in text and "sys.argv" not in text:
            raise RuntimeError(f"lane {name}: {script} reads no arguments, so args are "
                               f"silently ignored")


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


def _long_compiles_are_jobs() -> None:
    """The two tools that hold the compute lane for minutes must be jobs.

    unit_sections averages 61 s and has taken 725 s; body_sweep hit its 900 s capture
    ceiling twice. As calls they block every other compile for that long; as jobs they
    cost one spawn and can be stopped.
    """
    import registry  # noqa: PLC0415

    registry.load()
    for name in ("unit_sections", "body_sweep", "post_chain"):
        tool = registry.tool(name)
        if not tool.get("job"):
            raise RuntimeError(f"{name} still runs inline on the compute lane")
        if "wait" not in tool["inputSchema"].get("properties", {}):
            raise RuntimeError(f"{name}: job tool without a wait argument")
        if not (tool.get("timeout_s") or 0) >= 120:
            # A job's timeout_s is its DEADLINE now (jobmain kills the process group).
            # A missing or tiny value silently kills real work, so state it here.
            raise RuntimeError(f"{name}: job has no usable deadline "
                               f"({tool.get('timeout_s')!r})")


def _job_locks_cover_shared_tree() -> None:
    """A job runs in its own process group, so exclusion has to be declared.

    The single compute worker used to serialise these; a job does not. An image proof
    stages into src/ and rebuilds the linked image, and two sweeps of one unit write the
    same body_measure rows.
    """
    import jobs  # noqa: PLC0415

    cases = [
        ("unit_sections", {"unit": "main:x", "image": True}, "build"),
        ("unit_sections", {"unit": "main:x"}, None),
        ("body_sweep", {"unit": "main:fn_1"}, "sweep__main_fn_1"),
        ("match_sweep", {"unit": "main:fn_1", "source": "x"}, "sweep__main_fn_1"),
        # post_chain works on its own staged copy, so it uses `post__` and does not queue
        # behind a sweep of the same unit (defect #235).
        ("post_chain", {"unit": "main:fn_1", "src": "x"}, "post__main_fn_1"),
        ("post_chain", {"unit": "main:fn_1", "src": "x", "verify_image": True}, "build"),
        ("body_report", {"unit": "main:fn_1"}, None),
    ]
    for tool, args, want in cases:
        got = jobs.lock_key(tool, args)
        if got != want:
            raise RuntimeError(f"{tool}{tuple(args)}: lock {got!r}, expected {want!r}")


JOB_ID_RE = re.compile(r"\d{8}-\d{6}-\d+-[0-9a-f]{4,}")


def _waited_job_fails(client: Client) -> None:
    """`wait: true` must return the failure, not a handle, and still leave a record.

    The point of waiting on a job rather than in a thread is that the work stays
    killable: the same failure has to arrive as an error, and the job id it names must
    address a real record (this cleans it up so selftest leaves no fixtures behind).
    """
    reply = client.call("match_sweep", {"unit": "selftest_missing_unit",
                                        "source": "README", "wait": True})
    if not reply.get("isError"):
        raise RuntimeError("a job that failed while waited returned "
                           f"{reply.get('structuredContent')!r}")
    text = _text(reply)
    if "failed" not in text.lower():
        raise RuntimeError(f"the waited job error does not name the failure: {text[:300]}")
    match = JOB_ID_RE.search(text)
    if not match:
        raise RuntimeError(f"the waited job error names no job id: {text[:300]}")
    state = client.call("job_status", {"id": match.group(0)})["structuredContent"]["state"]
    if state != "failed":
        raise RuntimeError(f"waited job {match.group(0)} is {state!r}, expected failed")
    _cleanup_job(match.group(0))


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


def _cleanup_job(job_id: str) -> None:
    if not re.fullmatch(r"[A-Za-z0-9._-]+", job_id or ""):
        raise RuntimeError(f"refusing to remove a job id that is not an id: {job_id!r}")
    directory = paths.STATE / "jobs" / job_id
    if directory.is_dir():
        import shutil  # noqa: PLC0415

        shutil.rmtree(directory)
    if directory.exists():
        raise RuntimeError(f"job fixture {job_id} still on disk")


def _job_leaves_no_zombie(client: Client) -> None:
    """A job outlives its call, so nothing waits for it: the server has to reap it.

    Un-reaped, every finished job stays a zombie under the server (measured: one
    <defunct> python3 after a cancelled sweep). Zombies hide real process leaks and make
    `ps` count a job twice.
    """
    ppid = client.proc.pid
    try:
        kids = Path(f"/proc/{ppid}/task/{ppid}/children").read_text().split()
    except OSError:
        return  # not Linux; nothing to assert
    zombies = []
    for pid in kids:
        try:
            state = Path(f"/proc/{pid}/stat").read_text().split()[2]
        except OSError:
            continue
        if state == "Z":
            zombies.append(pid)
    if zombies:
        raise RuntimeError(f"the server is holding zombie children: {zombies}")


def _data(client: Client, name: str, arguments: dict) -> dict:
    reply = client.call(name, arguments)
    if reply.get("isError"):
        raise RuntimeError(f"{name}: {_text(reply)[:400]}")
    return reply["structuredContent"]


def _unit_class_census(client: Client, unit: str) -> None:
    """The census row must carry a verdict, and a stale snapshot must say so."""
    data = _data(client, "unit_class_row", {"unit": unit})
    if not data.get("classified"):
        raise RuntimeError(f"{unit}: not classified ({data.get('reason')})")
    row = data.get("row") or {}
    if not row.get("verdict"):
        raise RuntimeError(f"{unit}: the census row has an empty verdict")
    if data.get("stale") and "older than project.db" not in (data.get("reason") or ""):
        raise RuntimeError(f"{unit}: stale census answered without a reason")


def _unit_class_unknown(client: Client) -> None:
    """An unknown unit is an answer ('not classified'), not a tool error."""
    data = _data(client, "unit_class_row", {"unit": "selftest_missing_unit"})
    if data.get("classified") is not False or data.get("row") is not None:
        raise RuntimeError(f"an unknown unit was answered as classified: {data}")
    if "not classified" not in (data.get("reason") or ""):
        raise RuntimeError(f"unhelpful unknown-unit answer: {data}")


def _tu_members_multi(client: Client, unit: str) -> None:
    data = _data(client, "tu_members", {"unit": unit})
    members = data.get("members") or []
    if len(members) <= 1:
        raise RuntimeError(f"{unit}: {len(members)} member(s), "
                           f"expected a multi-member cluster")
    if data.get("member_count") != len(members):
        raise RuntimeError(f"member_count {data.get('member_count')} != {len(members)} rows")
    for member in members:
        if not member.get("unit") or "status" not in member or "text_size" not in member:
            raise RuntimeError(f"member row lacks unit/status/text_size: {member}")


def _unit_class_summary_bytes(client: Client) -> None:
    data = _data(client, "unit_class_summary", {})
    total = data.get("bytes") or 0
    if total <= 0:
        raise RuntimeError(f"summary reports {total} bytes for the unmatched units")
    by_verdict = data.get("by_verdict") or []
    if by_verdict and sum(r.get("bytes", 0) for r in by_verdict) != total:
        raise RuntimeError("verdict bytes do not sum to the reported total")
    filtered = _data(client, "unit_class_summary", {"module": "main"})
    if (filtered.get("bytes") or 0) > total:
        raise RuntimeError("a module filter reports more bytes than the whole split")


def _match_score_built(client: Client, matched: dict) -> None:
    """A gate-accepted unit must not measure 0.0% because the tool looked in scratch."""
    data = _data(client, "match_score", {"unit": matched["unit"]})
    candidate = data.get("candidate") or ""
    if not candidate.endswith(f"src/{matched['name']}.o"):
        raise RuntimeError(f"scored {candidate!r}, not the object build.ninja produced")
    score = data.get("score") or {}
    if score.get("pct") is None or score.get("pct") <= 0:
        raise RuntimeError(f"built object measured {score.get('pct')!r} "
                           f"({score.get('why')!r})")


def _unit_functions_status(client: Client, matched: dict) -> None:
    conn = db.connect()
    db.init(conn)
    row = conn.execute("SELECT status, match_pct FROM unit WHERE module=? AND name=?",
                       (matched["module"], matched["name"])).fetchone()
    data = _data(client, "unit_functions", {"unit": matched["unit"]})
    if data.get("status") != row["status"]:
        raise RuntimeError(f"status {data.get('status')!r} != unit row {row['status']!r}")
    for fn in data.get("functions", []):
        if fn.get("status") != row["status"] or fn.get("match_pct") != row["match_pct"]:
            raise RuntimeError(f"function {fn.get('name')} reports "
                               f"{fn.get('status')}/{fn.get('match_pct')}, unit row says "
                               f"{row['status']}/{row['match_pct']}")
        if "address_hex" not in fn:
            raise RuntimeError(f"function {fn.get('name')} has no address_hex")


def _untried_disjoint(client: Client, unit: str) -> None:
    """A lever reported as untried must not have a permute_try row for this unit."""
    data = _data(client, "untried", {"unit": unit, "limit": 20})
    for category in ("strategies", "recipes", "lift_modes", "fixers"):
        if not isinstance(data.get("untried", {}).get(category), list):
            raise RuntimeError(f"untried.{category} is not a list")
    tried = _data(client, "db_query", {
        "sql": f"SELECT DISTINCT strategy FROM permute_try WHERE unit='{unit}' "
               f"AND strategy<>'' LIMIT 40"})
    names = {r["strategy"] for r in tried.get("rows") or []}
    listed = {s["name"] for s in data["untried"]["strategies"] if isinstance(s, dict)}
    overlap = names & listed
    if overlap:
        raise RuntimeError(f"untried lists already-tried levers: {sorted(overlap)[:3]}")


def _spend_plan(client: Client) -> None:
    """spend must answer with a plan (possibly empty) and never write a wave."""
    data = _data(client, "spend", {"limit": 3})
    if "plan" not in data or not isinstance(data["plan"], list):
        raise RuntimeError("spend returned no plan list")
    if len(data["plan"]) > 3:
        raise RuntimeError("spend ignored its limit")
    for row in data["plan"]:
        if not isinstance(row.get("ev"), (int, float)):
            raise RuntimeError(f"spend row has no numeric ev: {row}")
        if "run" in row:
            raise RuntimeError("read-only spend returned a run")


def _cpp_profile_contract(client: Client, unit: str) -> None:
    """A two-load dispatch must carry slots; a unit without one must not claim C++."""
    data = _data(client, "cpp_profile", {"unit": unit})
    if data.get("two_load") and not data.get("vtable_calls"):
        raise RuntimeError("two_load is true but no vtable slot was recorded")
    for slot in data.get("vtable_calls") or []:
        if not isinstance(slot, int) or slot < 0:
            raise RuntimeError(f"bad vtable slot: {slot!r}")
    if "needs_cpp" not in data:
        raise RuntimeError("cpp_profile has no needs_cpp verdict")


def _heartbeat_verdict(client: Client) -> None:
    data = _data(client, "factory_heartbeat", {})
    if data.get("verdict") not in ("healthy", "stalled", "dead", "no-heartbeat"):
        raise RuntimeError(f"unknown heartbeat verdict {data.get('verdict')!r}")
    cov = data.get("coverage") or {}
    if cov and not (0 <= float(cov.get("code_pct", 0)) <= 100):
        raise RuntimeError(f"coverage out of range: {cov!r}")


def _audit_shape(client: Client) -> None:
    data = _data(client, "factory_audit", {})
    checks = data.get("checks")
    if not isinstance(checks, list) or not checks:
        raise RuntimeError("audit returned no checks")
    for check in checks:
        if not check.get("id") or check.get("status") not in ("ok", "info", "warn", "error"):
            raise RuntimeError(f"malformed audit check: {check!r}")
    if data.get("ok") and any(c["status"] == "error" for c in checks):
        raise RuntimeError("audit says ok while reporting an error")


def _invalidate_is_read(client: Client) -> None:
    one = _data(client, "factory_invalidate", {"dry_run": True, "blocker": "text"})
    two = _data(client, "factory_invalidate", {"dry_run": True, "blocker": "text"})
    # A dry run must never invalidate anything - that is the invariant, and it holds whether
    # or not the factory is running.
    if one.get("invalidated") or two.get("invalidated"):
        raise RuntimeError("dry_run reported invalidated rows")
    # The COUNT is only stable when nobody is writing. With the factory loop running, its
    # candidate rows land between the two calls, so equal counts is not an invariant of a
    # dry run and asserting it made the suite fail against a healthy tree.
    if one.get("would_invalidate") != two.get("would_invalidate"):
        hb = _data(client, "factory_heartbeat", {})
        phase = str((hb.get("heartbeat") or hb).get("phase") or "")
        if phase != "running":
            raise RuntimeError("a dry run changed the number of rows it would invalidate "
                               f"({one.get('would_invalidate')} -> "
                               f"{two.get('would_invalidate')}) with no factory pass running")


def _defect_roundtrip(client: Client) -> None:
    added = _data(client, "defect_add", {"tool": "__selftest__", "severity": "info",
                                         "detail": "selftest round-trip"})
    if not added.get("id"):
        raise RuntimeError(f"defect_add returned no id: {added!r}")
    listed = _data(client, "defect_list", {"limit": 50})
    if not any(d.get("id") == added["id"] for d in listed.get("defects") or []):
        raise RuntimeError("an open defect is missing from defect_list")
    fixed = _data(client, "defect_fix", {"id": added["id"], "note": "selftest"})
    if fixed.get("fixed") != added["id"]:
        raise RuntimeError(f"defect_fix did not close the row: {fixed!r}")
    after = _data(client, "defect_list", {"limit": 100})
    if any(d.get("id") == added["id"] for d in after.get("defects") or []):
        raise RuntimeError("a fixed defect is still listed as open")


def _unit_info_size(client: Client, unit: str) -> None:
    """The reported size has to be the split's, not the ELF container's file size."""
    info = _data(client, "unit_info", {"unit": unit})
    symbols = _data(client, "artifact", {"unit": unit, "kind": "symbols", "limit": 1})
    ranges = [r for r in symbols.get("ranges") or [] if r["section"] in ("text", "init")]
    if not ranges:
        raise RuntimeError(f"{unit}: no text range in the split config")
    total = sum(int(r["end"], 16) - int(r["start"], 16) for r in ranges)
    if info.get("text_bytes") != total:
        raise RuntimeError(f"text_bytes {info.get('text_bytes')!r} != {total} "
                           f"(the split's text range)")


def _artifact_symbols_scoped(client: Client, unit: str) -> None:
    data = _data(client, "artifact", {"unit": unit, "kind": "symbols", "limit": 50})
    if data.get("count") != min(data.get("total", 0), 50):
        raise RuntimeError(f"count {data.get('count')} does not respect limit 50 "
                           f"(total {data.get('total')})")
    if not data.get("ranges"):
        raise RuntimeError("no split ranges reported")
    for sym, entry in (data.get("symbols") or {}).items():
        if entry.get("defined_in_unit"):
            inside = any(
                entry["section"] == r["section"]
                and int(r["start"], 16) <= int(entry["address"], 16) < int(r["end"], 16)
                for r in data["ranges"])
            if not inside:
                raise RuntimeError(f"{sym} reported in-unit outside the split ranges")


def _unit_class_hint(client: Client, matched: dict) -> None:
    data = _data(client, "unit_class", {"unit": matched["unit"]})
    hint = data.get("hint")
    if hint and not isinstance(hint.get("flags"), list):
        raise RuntimeError(f"hint flags is {type(hint.get('flags')).__name__}, not a list")


def _unit_build_flags(client: Client, matched: dict) -> None:
    data = _data(client, "unit_build_flags", {"unit": matched["unit"]})
    conf = paths.ROOT / "config" / "GF7E01" / "unit_flags.json"
    registered = json.loads(conf.read_text()).get(matched["name"])
    if registered is not None and data.get("extra_flags_from_config") != list(registered):
        raise RuntimeError(f"extra_flags_from_config {data.get('extra_flags_from_config')} "
                           f"!= registered {registered}")
    if "-inline" in (data.get("extra_flags_from_config") or []):
        raise RuntimeError("a bare -inline is not a usable flag (its value is required)")


def _recipe_agrees(client: Client, matched: dict) -> None:
    """match_score and unit_score must resolve the same compiler and flags for one source."""
    arguments = {"unit": matched["unit"], "source": matched["source"]}
    one = _data(client, "match_score", arguments)
    two = _data(client, "unit_score", arguments)
    if one.get("compiler") != two.get("compiler"):
        raise RuntimeError(f"compiler {one.get('compiler')} vs {two.get('compiler')}")
    if one.get("flags") != two.get("flags"):
        raise RuntimeError(f"flags {one.get('flags')} vs {two.get('flags')}")


def _manifest_post(client: Client, matched: dict) -> None:
    data = _data(client, "unit_score", {"unit": matched["unit"],
                                        "source": matched["source"], "post": "true"})
    # The build's own chain runs after a manifest post by design: a unit that fixes a
    # runtime-helper name still needs the rename and the structural retargets, and
    # scoring without them rejected units the image accepts. So the contract is that
    # the manifest post ran *first*, not that it ran alone.
    ran = data.get("post") or []
    # The manifest post now records the STEP and whether it changed the object
    # ("manifest_post:<fixer>[:no-change]"), which is the same detail post_chain reports.
    # The contract this check defends is "the manifest post ran FIRST".
    if not ran or not str(ran[0]).startswith("manifest_post"):
        raise RuntimeError(f"manifest post not applied first: {ran!r}")
    if any(not str(step).startswith(("manifest_post", "after:")) for step in ran):
        raise RuntimeError(f"unexpected post step: {ran!r}")
    if data.get("post_ok") is not True:
        raise RuntimeError(f"manifest post reported {data.get('post_ok')!r}")


def _db_query_literal(client: Client) -> None:
    data = _data(client, "db_query", {"sql": "SELECT 'delete' AS word, 'update' AS w2"})
    if data.get("rows") != [{"word": "delete", "w2": "update"}]:
        raise RuntimeError(f"literal SELECT returned {data.get('rows')!r}")


def _post_failure_blocks(client: Client, matched: dict) -> None:
    """A post that fails cannot leave the acceptance fields green.

    unit_sections/unit_diff scored the un-post-processed object and ignored post_ok, so a
    unit whose exactness lived in its post step reported `ok`/`installable` true anyway.
    """
    arguments = {"unit": matched["unit"], "source": matched["source"], "post": "false"}
    # unit_sections is a job tool now: wait=True keeps the synchronous answer this check
    # reads, while the work still runs in its own process group.
    sections = _data(client, "unit_sections", dict(arguments, wait=True))
    if sections.get("post_ok") is not False:
        raise RuntimeError(f"unit_sections post_ok {sections.get('post_ok')!r}")
    if sections.get("ok") or sections.get("verdict") == "sections match":
        raise RuntimeError(f"unit_sections still green: ok={sections.get('ok')!r} "
                           f"verdict={sections.get('verdict')!r}")
    diff = _data(client, "unit_diff", dict(arguments, limit=1))
    if diff.get("post_ok") is not False or diff.get("installable"):
        raise RuntimeError(f"unit_diff installable={diff.get('installable')!r} "
                           f"post_ok={diff.get('post_ok')!r}")
    score = _data(client, "unit_score", arguments)
    if score.get("ok"):
        raise RuntimeError("unit_score ok on a failed post")


def _recipe_is_build_recipe() -> None:
    """Every installed unit must resolve to a compiler it is actually built/registered with.

    This is the check that would have caught the GC/1.3 default: 1,740 installed units had
    no unit_mw.json entry, so the MCP scored them at GC/1.3 while the link used GC/2.6. A
    unit that carries a registration is allowed to resolve to that registration (it is what
    install_units verifies), but a unit with none must resolve to its build.ninja entry.
    """
    from handlers import lanes  # noqa: PLC0415

    conn = db.connect()
    db.init(conn)
    rows = list(conn.execute(
        "SELECT module, name FROM unit WHERE status='matched' AND kind='code'"))
    mw, _flags, _post = lanes._conf()
    checked = broken = 0
    examples = []
    for module, name in rows:
        built = lanes._ninja_mw(module, name)
        if not built:
            continue
        registered = mw.get(f"{module}:{name}") or mw.get(name)
        expected = registered or built
        comp, _opts = lanes.resolve_recipe(module, name)
        checked += 1
        if comp != expected:
            broken += 1
            if len(examples) < 5:
                examples.append(f"{module}:{name} scores at {comp}, "
                                f"expected {expected} ({'registered' if registered else 'build'})")
    if checked == 0:
        raise RuntimeError("no installed unit resolved; build.ninja parse found nothing")
    if broken:
        raise RuntimeError(f"{broken}/{checked} units score at the wrong compiler: "
                           + "; ".join(examples))


def _lane_census_scoped(client: Client, module: str) -> None:
    """Every block in a scoped census must be scoped, not just the magic-double one."""
    data = _data(client, "lane_census", {"modules": [module]})
    if data.get("scope") != f"modules: {module}":
        raise RuntimeError(f"scope is {data.get('scope')!r} for modules=[{module!r}]")
    conn = db.connect()
    db.init(conn)
    want = conn.execute("SELECT COUNT(*) FROM unit WHERE module=?", (module,)).fetchone()[0]
    got = sum((data.get("status") or {}).values())
    if got != want:
        raise RuntimeError(f"status totals {got} units, module {module} has {want}")
    tu = (data.get("tu_clusters") or {}).get("total")
    if tu is not None:
        want_tu = conn.execute("SELECT COUNT(*) FROM tu_cluster WHERE module=?",
                               (module,)).fetchone()[0]
        if tu != want_tu:
            raise RuntimeError(f"tu_clusters total {tu}, module {module} has {want_tu}")


def _db_query_replace(client: Client) -> None:
    data = _data(client, "db_query",
                 {"sql": "SELECT replace('fn_8000DE20', 'fn_', 'x') AS n"})
    if (data.get("rows") or [{}])[0].get("n") != "x8000DE20":
        raise RuntimeError(f"replace() returned {data.get('rows')!r}")


def _db_query_clean_error(client: Client) -> None:
    reply = client.call("db_query", {"sql": "SELECT name FROM queue"})
    text = _text(reply)
    if "Traceback" in text:
        raise RuntimeError("a bad column returns a Python traceback, not a tool error")
    if "no such column" not in text:
        raise RuntimeError(f"unexpected error text: {text[:200]}")


def _pull_refuses_negative(client: Client) -> None:
    reply = client.call("workqueue_pull", {"limit": -5})
    if not reply.get("isError"):
        raise RuntimeError("a negative limit returned the whole queue "
                           f"({len(reply.get('structuredContent', {}).get('items') or [])} items)")


def _joined_score_ok(client: Client, tu_unit: str | None) -> None:
    """`ok` must mean the joined run matches, not that the source compiled."""
    if not tu_unit:
        return
    import tempfile  # noqa: PLC0415

    data = _data(client, "tu_members", {"unit": tu_unit})
    members = [m["unit"] for m in data.get("members") or [] if m.get("known")]
    if len(members) < 2:
        return
    with tempfile.TemporaryDirectory(prefix="selftest-", dir="/tmp/opencode") as tmp:
        src = Path(tmp) / "stub.c"
        src.write_text("int selftest_stub(int a) { return a * 7 + 13; }\n")
        result = _data(client, "joined_score", {"units": members[:2], "source": str(src)})
    if result.get("ok") and not (result.get("size_match")
                                 and result.get("words_equal") == result.get("words")
                                 and result.get("relocations_equal")):
        raise RuntimeError(f"ok={result.get('ok')!r} beside size_match={result.get('size_match')!r} "
                           f"text_pct={result.get('text_pct')!r}")


def _tu_members_agree(client: Client, tu_unit: str) -> None:
    data = _data(client, "tu_members", {"unit": tu_unit})
    members = data.get("members") or []
    live = sum(1 for m in members if m.get("open"))
    if data.get("open_members") != live:
        raise RuntimeError(f"open_members {data.get('open_members')!r} != {live} open member rows")
    for member in members:
        if "known" not in member:
            raise RuntimeError(f"member has no `known` flag: {member}")
        if member.get("open") and member.get("status") == "matched":
            raise RuntimeError(f"{member.get('unit')} is matched and open at once")


def _await_done(client: Client, job_id: str) -> dict:
    terminal = ("done", "failed", "cancelled", "lost")
    for _ in range(200):
        data = client.call("job_status", {"id": job_id})["structuredContent"]
        if data.get("state") in terminal:
            return data
        time.sleep(0.1)
    raise RuntimeError("job did not reach a terminal state within 20s")


def _job_result_payload(client: Client) -> None:
    """A job's `result` must be the handler's answer, not a fixed field list."""
    reply = client.call("lane_run", {"lane": "magic_double", "args": ["--help"]})
    if reply.get("isError"):
        raise RuntimeError(_text(reply)[:300])
    job_id = reply["structuredContent"].get("job")
    if not job_id:
        raise RuntimeError("lane_run returned no job id")
    try:
        data = _await_done(client, job_id)
        result = data.get("result") or {}
        if data.get("state") != "done":
            raise RuntimeError(f"lane_run job state {data.get('state')!r}")
        if result.get("lane") != "magic_double" or "tail" not in result:
            raise RuntimeError(f"job result dropped the lane's answer: {result}")
        if not str(result.get("tail") or "").strip():
            raise RuntimeError("job result has an empty tail")
    finally:
        _cleanup_job(job_id)


def _install_refusal(client: Client) -> None:
    """A pre-flight refusal must land in `rejected`, not only in log_tail."""
    import tempfile  # noqa: PLC0415

    # The manifest must live inside the project: `install_manifest` resolves it through
    # `paths.input_path`, which refuses anything outside the tree, so a `/tmp` manifest made
    # the job fail with an empty result and this check then reported "refusal not in
    # rejected: []" - a test artefact, not a tool defect (called directly, the tool returns
    # the refusal correctly).
    scratch = paths.ROOT / "scratch" / "tmp" / "selftest"
    scratch.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="selftest-", dir=str(scratch)) as tmp:
        manifest = Path(tmp) / "refuse.json"
        manifest.write_text(json.dumps([{
            "unit": "main:selftest_missing_unit",
            "src": str(Path(tmp) / "missing.c"),
            "compiler": "GC/1.3",
            "flags": ["-O4,p"],
        }]))
        reply = client.call("install_manifest", {"manifest": str(manifest), "apply": False})
        if reply.get("isError"):
            raise RuntimeError(_text(reply)[:300])
        job_id = reply["structuredContent"].get("job")
        if not job_id:
            raise RuntimeError("install_manifest returned no job id")
        try:
            data = _await_done(client, job_id)
            result = data.get("result") or {}
            # The drain runs continuously and install_manifest refuses to run beside it
            # (`busy: true`), which is not a parsing result. Give the lock a moment, then
            # skip rather than turn a green tree into a red selftest.
            deadline = time.time() + 30
            while result.get("busy") and time.time() < deadline:
                time.sleep(1.0)
                reply = client.call("install_manifest",
                                    {"manifest": str(manifest), "apply": False})
                job_id = reply["structuredContent"].get("job")
                result = (_await_done(client, job_id).get("result") or {}) if job_id else {}
            if result.get("busy"):
                print("     (install lock held by the drain; refusal check skipped)")
                return
            if result.get("returncode") == 0:
                raise RuntimeError(f"a missing source returned 0: {result}")
            if not any("selftest_missing_unit" in r for r in result.get("rejected") or []):
                raise RuntimeError(f"refusal not in rejected: {result.get('rejected')!r}")
        finally:
            _cleanup_job(job_id)



if __name__ == "__main__":
    sys.exit(main())