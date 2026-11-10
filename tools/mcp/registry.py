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

    `load()` re-executes a module body when a watched file changed. A thread that is
    inside a function from that module reads the module's globals as it goes, so the
    reload must not overlap it. Calls hold the read side (concurrent with each other);
    the reload holds the write side. A waiting writer blocks new readers so a reload
    cannot be starved by a busy server.
    """

    def __init__(self) -> None:
        self._cond = threading.Condition()
        self._readers = 0
        self._writer = False
        self._waiting = 0

    @contextmanager
    def reading(self):
        with self._cond:
            while self._writer or self._waiting:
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
    def writing(self):
        with self._cond:
            self._waiting += 1
            try:
                while self._writer or self._readers:
                    self._cond.wait()
            finally:
                self._waiting -= 1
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


def _watched_files() -> list[Path]:
    """Every source file whose edit must take effect without restarting the server.

    The handler modules alone were watched, so an edit to a TOP-LEVEL tool (tools/reuse.py,
    tools/insn_diff.py, ...) did not apply: the handler reload re-imports a cached module.
    The old workaround re-exec'd the whole server, which killed the in-flight request and
    looked like a crash to the client. Reload the changed modules in place instead.
    """
    out = [p for p in HERE.glob("*.py") if p.is_file()]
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
    if tool.get("job") and "wait" not in props:
        problems.append(f"{name}: job tools must declare a 'wait' boolean argument")
    if not tool.get("job") and tool.get("timeout_s") is None:
        problems.append(f"{name}: synchronous tools need a timeout_s")


def load() -> dict:
    """Parse, validate and import the manifest. Raises RegistryError with every issue.

    A long-lived server must not serve a stale tool list: a wave that adds a tool should be able
    to use it without restarting the process, and a tool that was removed must stop being
    callable. The manifest's mtime (plus its size) is the cheap check; handlers are re-imported
    only when it changes.

    Thread-safe: the unchanged fast path returns without a lock, and the rebuild holds the
    write side of DEFER so a module is never re-executed under a call that is using it.
    """
    global _LOADED
    if _LOADED is not None and _stamp_now() == _STAMP:
        return _LOADED
    with _LOAD_LOCK:
        if _LOADED is not None and _stamp_now() == _STAMP:
            return _LOADED
        with DEFER.writing():
            return _rebuild()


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
    return load()["tools"]


def tool(name: str) -> dict:
    for entry in tools():
        if entry["name"] == name:
            return entry
    known = ", ".join(t["name"] for t in tools())
    raise KeyError(f"unknown tool {name!r}; available: {known}")


def resource(uri: str) -> dict:
    for entry in load()["resources"]:
        if entry["uri"] == uri:
            return entry
    known = ", ".join(r["uri"] for r in load()["resources"]) or "(none)"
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
