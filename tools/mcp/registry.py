#!/usr/bin/env python3
"""The registry: tools.json is the declaration, this module is the loader.

A tool exists because it has a row in tools.json, not because a decorator ran.
Loading is strict and reports every problem at once, so the server either starts
with a complete, coherent tool list or refuses to start with a reason per
broken entry. `python3 tools/db.py mcp-sync` copies the manifest into the
`mcp_tool` table; `mcp-check` reports drift between the two.
"""
from __future__ import annotations

import importlib
import json
import sys
import threading
import time
from contextlib import contextmanager
from pathlib import Path

HERE = Path(__file__).resolve().parent
MANIFEST = HERE / "tools.json"
SIDE_EFFECTS = ("read", "compute", "mutate")

# Handlers import the project's tools by bare module name (db, match, knowledge),
# exactly as the CLIs do, so the tools directory has to be importable wherever
# the registry is loaded from.
if str(HERE.parent) not in sys.path:
    sys.path.insert(0, str(HERE.parent))


class RegistryError(Exception):
    pass


_LOADED: dict | None = None
_STAMP: tuple | None = None
_FILE_MTIMES: dict[str, int] = {}
_LOAD_LOCK = threading.Lock()


class _CallGuard:
    """Reader/writer gate between handler calls and a hot reload.

    A reload re-executes a module body, so it must not overlap a call that is using
    that module. Calls take the read side; the reload takes the write side.

    The asymmetry is deliberate: a CALLER NEVER WAITS FOR A RELOAD. The old gate gave
    the writer priority, so one call that decided to reload blocked every other call
    until the writer was satisfied - and if the thread that wanted to reload was itself
    holding the read side (a handler looking a tool up while it ran), nobody was left to
    release it and the whole server wedged until a restart. Reloading is background work:
    only the reloader thread waits here, and it gives up and retries on its next tick.
    """

    def __init__(self) -> None:
        self._cond = threading.Condition()
        self._readers = 0
        self._writer = False

    @contextmanager
    def reading(self):
        with self._cond:
            while self._writer:
                self._cond.wait()
            self._readers += 1
        try:
            yield
        finally:
            with self._cond:
                self._readers -= 1
                if not self._readers:
                    self._cond.notify_all()

    @contextmanager
    def writing(self, timeout: float | None = None):
        """Exclusive side. `timeout` bounds the drain wait so a busy server can defer it.

        Raises TimeoutError rather than blocking forever: the caller is a background
        reloader with another tick coming, not a request that must be answered.
        """
        deadline = None if timeout is None else time.monotonic() + timeout
        with self._cond:
            while self._readers:
                if deadline is None:
                    self._cond.wait()
                else:
                    left = deadline - time.monotonic()
                    if left <= 0:
                        raise TimeoutError("reload deferred: calls still in flight")
                    self._cond.wait(left)
            self._writer = True
        try:
            yield
        finally:
            with self._cond:
                self._writer = False
                self._cond.notify_all()


DEFER = _CallGuard()


def in_call():
    """Hold the read side for the duration of a handler call."""
    return DEFER.reading()


# The server's own modules define the running process: reloading `registry` would
# re-execute this file and hand the server a second gate and an empty snapshot while
# calls hold the first one. They are excluded from watching, so an edit to them needs a
# restart the same way server.py always did; handler and tool modules reload in place.
_SELF_MODULES = {"__init__", "call", "capture", "jobmain", "jobs", "metrics", "paths",
                 "protocol", "registry", "server"}


def _watched_files() -> list[Path]:
    """Every source file whose edit must take effect without restarting the server.

    The handler modules alone were watched, so an edit to a TOP-LEVEL tool (tools/reuse.py,
    tools/insn_diff.py, ...) did not apply: the handler reload re-imports a cached module.
    The old workaround re-exec'd the whole server, which killed the in-flight request and
    looked like a crash to the client. Reload the changed modules in place instead.
    """
    out = [p for p in HERE.glob("*.py") if p.is_file() and p.stem not in _SELF_MODULES]
    out += [p for p in (HERE / "handlers").glob("*.py") if p.is_file()]
    tools_dir = HERE.parent
    out += [p for p in tools_dir.glob("*.py") if p.is_file()]
    return out


def _reload_changed_files(files: list[Path]) -> None:
    """importlib.reload each watched module whose file is newer than the last load."""
    global _FILE_MTIMES
    now = {}
    changed: list[str] = []
    for path in files:
        try:
            mtime = path.stat().st_mtime_ns
        except OSError:
            continue
        now[str(path)] = mtime
        if _FILE_MTIMES.get(str(path)) not in (None, mtime):
            changed.append(path.stem)
    _FILE_MTIMES = now
    if not changed:
        return
    names = set(changed)
    for name, module in list(sys.modules.items()):
        if module is None:
            continue
        mod_file = getattr(module, "__file__", "") or ""
        if Path(mod_file).stem in names and Path(mod_file).parent in (HERE, HERE / "handlers",
                                                                     HERE.parent):
            try:
                importlib.reload(module)
            except Exception:  # noqa: BLE001 - a broken edit must not kill the server
                continue


def manifest() -> dict:
    if not MANIFEST.is_file():
        raise RegistryError(f"missing manifest {MANIFEST}")
    try:
        data = json.loads(MANIFEST.read_text())
    except json.JSONDecodeError as exc:
        raise RegistryError(f"{MANIFEST.name}: invalid JSON: {exc}") from exc
    if not isinstance(data, dict):
        raise RegistryError(f"{MANIFEST.name}: top level must be an object")
    return data


def _impl(spec: str):
    if ":" not in spec:
        raise RegistryError(f"impl {spec!r} is not module:function")
    module_name, func_name = spec.split(":", 1)
    path = HERE / (module_name.replace(".", "/") + ".py")
    if not path.is_file():
        raise RegistryError(f"impl module {module_name!r} has no file {path.name}")
    try:
        module = importlib.import_module(module_name)
    except Exception as exc:  # noqa: BLE001 - report the import failure verbatim
        raise RegistryError(f"impl {spec!r} failed to import: {exc}") from exc
    fn = getattr(module, func_name, None)
    if not callable(fn):
        raise RegistryError(f"impl {spec!r} has no callable {func_name!r}")
    return fn


def _check_tool(tool: dict, seen: set[str], problems: list[str]) -> None:
    name = tool.get("name")
    if not isinstance(name, str) or not name:
        problems.append(f"tool without a name: {tool!r}")
        return
    if name in seen:
        problems.append(f"{name}: duplicate tool name")
    seen.add(name)
    for key in ("impl", "description", "inputSchema", "side_effect"):
        if key not in tool:
            problems.append(f"{name}: missing {key}")
    schema = tool.get("inputSchema") or {}
    if schema.get("type") != "object":
        problems.append(f"{name}: inputSchema.type must be object")
    props = schema.get("properties", {})
    missing = [k for k in schema.get("required", []) if k not in props]
    if missing:
        problems.append(f"{name}: required keys absent from properties: {', '.join(missing)}")
    if tool.get("side_effect") not in SIDE_EFFECTS:
        problems.append(f"{name}: side_effect must be one of {', '.join(SIDE_EFFECTS)}")
    if tool.get("lane") not in (None, "db"):
        problems.append(f"{name}: lane must be 'db' (database-only work) or absent")
    if tool.get("job") and "wait" not in props:
        problems.append(f"{name}: job tools must declare a 'wait' boolean argument")
    # Every job tool gets a per-call wait bound. It used to be the manifest's fixed
    # `timeout_s`, so a lane could not shorten a 725 s unit_sections wait and had to rely on
    # the harness timeout (lane120 #292). Injected here, not in one handler's signature.
    if tool.get("job"):
        props.setdefault("timeout_s", {
            "type": "number",
            "description": "seconds to wait for the job before cancelling it (default: the "
                           "tool's own budget)"})
    if not tool.get("job") and tool.get("timeout_s") is None:
        problems.append(f"{name}: synchronous tools need a timeout_s")


def load() -> dict:
    """Return the tool snapshot, building it on first use.

    This is the startup entry point and it no longer watches anything: a request must
    never stat 956 files, take a lock, or wait for a reload. Staleness is the reloader
    thread's job (`refresh`), which rebuilds off the dispatch path and publishes the new
    snapshot atomically. `load()` after startup is a plain read of `_LOADED`.
    """
    global _LOADED
    if _LOADED is not None:
        return _LOADED
    with _LOAD_LOCK:
        if _LOADED is None:
            with DEFER.writing():
                _rebuild()
        return _LOADED


def snapshot() -> dict:
    """The published tool list. Pure read: no filesystem, no lock, no gate."""
    loaded = _LOADED
    if loaded is None:
        return load()
    return loaded


def refresh(timeout: float | None = None) -> bool:
    """Rebuild if a watched file changed. Called by the reloader thread, never by a call.

    Returns True when a rebuild happened, False when nothing changed or the rebuild was
    deferred because calls were still in flight. A broken edit keeps the previous tool
    list and reports itself once; it never takes the server down or blocks a caller.
    """
    global _LOADED
    if _LOADED is None:
        load()
        return True
    if _stamp_now() == _STAMP:
        return False
    if not _LOAD_LOCK.acquire(blocking=False):
        return False
    try:
        if _stamp_now() == _STAMP:
            return False
        with DEFER.writing(timeout=timeout):
            _rebuild()
        return True
    except TimeoutError:
        # Calls were still in flight. Deferring is the correct answer: a caller never
        # waits for a reload, and the next tick will see the same changed files.
        return False
    except RegistryError as exc:
        print(f"sfa: reload refused, keeping the previous tool list: {exc}", file=sys.stderr)
        return False
    finally:
        _LOAD_LOCK.release()


_STOP = threading.Event()


def start_reloader(interval: float = 2.0, gate_timeout: float = 5.0) -> threading.Thread:
    """Watch the tool sources from a background thread.

    Edits still take effect without restarting the server (the reason the old code
    watched on the request path), but no call ever waits for the check.
    """
    def loop() -> None:
        while not _STOP.wait(interval):
            try:
                refresh(timeout=gate_timeout)
            except TimeoutError:
                continue  # calls still in flight; try again next tick
            except Exception as exc:  # noqa: BLE001 - the reloader must never die
                print(f"sfa: reload failed: {type(exc).__name__}: {exc}", file=sys.stderr)

    thread = threading.Thread(target=loop, name="mcp-reloader", daemon=True)
    thread.start()
    return thread


def _stamp_now() -> tuple | None:
    try:
        st = MANIFEST.stat()
        # Include the handler modules: editing a handler must take effect with the tool entry
        # that points at it, without restarting the server.
        watched = _watched_files()
        stamps = tuple(sorted((p.name, p.stat().st_mtime_ns) for p in watched))
        return (st.st_mtime_ns, st.st_size, stamps)
    except OSError:
        return None


def _rebuild() -> dict:
    global _LOADED, _STAMP
    _STAMP = _stamp_now()
    data = manifest()
    problems: list[str] = []
    server = data.get("server") or {}
    if not server.get("name"):
        problems.append("server.name is required")
    tools = data.get("tools") or []
    resources = data.get("resources") or []
    if not isinstance(tools, list) or not tools:
        problems.append("at least one tool is required")
    seen: set[str] = set()
    for tool in tools:
        _check_tool(tool, seen, problems)
    seen_uri: set[str] = set()
    for res in resources:
        uri = res.get("uri")
        if not uri:
            problems.append(f"resource without a uri: {res!r}")
            continue
        if uri in seen_uri:
            problems.append(f"{uri}: duplicate resource uri")
        seen_uri.add(uri)
        for key in ("name", "impl"):
            if key not in res:
                problems.append(f"{uri}: missing {key}")
    if problems:
        raise RegistryError("; ".join(problems))
    # Reload changed top-level tools first, then handlers, BEFORE resolving callables: a
    # module edited since the last load still has the old attributes, and resolving first
    # raises a RegistryError that takes every tool down rather than just the edited one.
    try:
        _reload_changed_files(_watched_files())
    except Exception:  # noqa: BLE001 - reloading is best effort
        pass
    for tool in tools:
        mod_name = tool["impl"].split(":")[0]
        if mod_name in sys.modules:
            importlib.reload(sys.modules[mod_name])
    for tool in tools:
        tool["fn"] = _impl(tool["impl"])
    for res in resources:
        res["fn"] = _impl(res["impl"])
    _LOADED = {"server": server, "tools": tools, "resources": resources}
    return _LOADED


def tools() -> list[dict]:
    return snapshot()["tools"]


def tool(name: str) -> dict:
    for entry in snapshot()["tools"]:
        if entry["name"] == name:
            return entry
    known = ", ".join(t["name"] for t in snapshot()["tools"])
    raise KeyError(f"unknown tool {name!r}; available: {known}")


def resource(uri: str) -> dict:
    for entry in snapshot()["resources"]:
        if entry["uri"] == uri:
            return entry
    known = ", ".join(r["uri"] for r in snapshot()["resources"]) or "(none)"
    raise KeyError(f"unknown resource {uri!r}; available: {known}")


def main() -> int:
    if str(HERE) not in sys.path:
        sys.path.insert(0, str(HERE))
    try:
        data = load()
    except RegistryError as exc:
        print(f"registry: FAIL {exc}", file=sys.stderr)
        return 1
    for tool in data["tools"]:
        flag = "job" if tool.get("job") else "sync"
        print(f"{tool['name']:20s} {tool['side_effect']:8s} {flag:5s} {tool['impl']}")
    for res in data["resources"]:
        print(f"{res['uri']:20s} {'resource':8s}       {res['impl']}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
