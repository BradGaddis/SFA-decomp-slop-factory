#!/usr/bin/env python3
"""Job supervisor for work that outlives a request.

A compiler x optimisation sweep takes minutes; an MCP call must not. A job is a
subprocess running exactly one registered handler with exactly the arguments the
caller passed, so there is no second command vocabulary and no shell. State
lives in scratch/data/mcp/jobs/<id>/meta.json so it survives a server restart,
and a job whose pid is gone without an exit code is reported `lost` rather than
`running` - a lie about state is worse than a missing job.
"""
from __future__ import annotations

import fcntl
import json
import os
import re
import signal
import subprocess
import sys
import time
from pathlib import Path

import paths

HERE = Path(__file__).resolve().parent
JOBS = paths.STATE / "jobs"
LOCKS = paths.STATE / "locks"
ID_RE = re.compile(r"^[A-Za-z0-9._-]+$")
_HELD: list = []


def _write(path: Path, data: dict) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_suffix(path.suffix + ".tmp")
    tmp.write_text(json.dumps(data, indent=1, sort_keys=True) + "\n")
    os.replace(tmp, path)


def _read(path: Path, default: dict | None = None) -> dict:
    try:
        return json.loads(path.read_text())
    except (OSError, json.JSONDecodeError):
        return default or {}


def _dir(job_id: str) -> Path:
    if not ID_RE.match(job_id or ""):
        raise ValueError(f"not a job id: {job_id!r}")
    path = JOBS / job_id
    if not path.is_dir():
        raise KeyError(f"unknown job {job_id!r}")
    return path


def _alive(pid: int | None) -> bool:
    if not pid:
        return False
    try:
        os.kill(pid, 0)
    except ProcessLookupError:
        return False
    except PermissionError:
        return True
    return True


def lock_key(tool: str, args: dict) -> str | None:
    """Which exclusive lock a tool needs: per unit for sweeps, global for builds."""
    if tool == "match_sweep":
        unit = str(args.get("unit", "")).replace(":", "_").replace("/", "_")
        return f"sweep__{unit}"
    if tool == "verify":
        return "build"
    return None


def acquire_lock(key: str | None) -> None:
    if not key:
        return
    LOCKS.mkdir(parents=True, exist_ok=True)
    path = LOCKS / f"{key}.lock"
    handle = open(path, "a+", encoding="utf-8")  # noqa: SIM115 - held for process lifetime
    try:
        fcntl.flock(handle, fcntl.LOCK_EX | fcntl.LOCK_NB)
    except BlockingIOError:
        handle.seek(0)
        holder = handle.read().strip() or "unknown"
        handle.close()
        raise RuntimeError(
            f"{key} is already running (pid {holder}); wait for it or cancel it"
        ) from None
    handle.seek(0)
    handle.truncate()
    handle.write(str(os.getpid()))
    handle.flush()
    _HELD.append(handle)


def start(tool: str, args: dict, note: str = "") -> dict:
    """Spawn one handler in its own process group and return its job record."""
    JOBS.mkdir(parents=True, exist_ok=True)
    now = time.time()
    job_id = f"{time.strftime('%Y%m%d-%H%M%S', time.localtime(now))}-{os.getpid()}-{os.urandom(2).hex()}"
    directory = JOBS / job_id
    directory.mkdir(parents=True)
    args_path = directory / "args.json"
    _write(args_path, args)
    meta = {
        "id": job_id,
        "tool": tool,
        "args": args,
        "note": note,
        "state": "starting",
        "pid": None,
        "started": now,
        "ended": None,
        "exit": None,
        "log": str(directory / "log"),
    }
    _write(directory / "meta.json", meta)
    log = open(directory / "log", "ab")
    try:
        proc = subprocess.Popen(
            [sys.executable, str(HERE / "jobmain.py"), tool, str(args_path), str(directory)],
            cwd=str(paths.ROOT),
            stdin=subprocess.DEVNULL,
            stdout=log,
            stderr=subprocess.STDOUT,
            start_new_session=True,
        )
    finally:
        log.close()
    current = _read(directory / "meta.json", meta)
    if current.get("state") == "starting":
        current.update({"pid": proc.pid, "state": "running"})
        _write(directory / "meta.json", current)
    return current


def _result(directory: Path) -> dict | None:
    path = directory / "result.json"
    if not path.is_file():
        return None
    return _read(path)


def _summary(result: dict | None) -> dict:
    """The handler's own answer, not a fixed field list.

    A whitelist of `best`/`ok`/`score.pct` is why a `lane_run` job reported `{}` while
    result.json held the lane's whole output, and an `install_manifest` job reported `{}`
    while result.json held its `rejected` list and return code. The caller could not learn
    the answer of the tool it started. Lists are bounded by the handler itself; the job
    record is the tool's answer and is returned as-is.
    """
    if not result:
        return {}
    if not result.get("ok"):
        return {"error": result.get("error", "failed")}
    data = result.get("result")
    out = dict(data) if isinstance(data, dict) else {"value": data}
    # The captured stdout is the only place a lane's progress lines and tables live: the
    # `log` file holds the supervisor's two lines, not the handler's output.
    captured = result.get("stdout") or ""
    if captured.strip():
        out.setdefault("stdout", captured[-8000:])
    return out


def status(job_id: str, log_tail: int = 0) -> dict:
    directory = _dir(job_id)
    meta = _read(directory / "meta.json")
    result = _result(directory)
    state = meta.get("state", "unknown")
    if state in ("starting", "running") and result is not None:
        state = "done" if result.get("ok") else "failed"
    elif state in ("starting", "running") and not _alive(meta.get("pid")):
        state = "lost"
    meta["state"] = state
    meta["result"] = _summary(result)
    if log_tail:
        meta["log_tail"] = _tail(directory / "log", log_tail)
    return meta


def _tail(path: Path, lines: int) -> str:
    try:
        text = path.read_text(errors="replace")
    except OSError:
        return ""
    return "\n".join(text.splitlines()[-lines:])


def log(job_id: str, tail: int = 40) -> dict:
    directory = _dir(job_id)
    if tail < 1 or tail > 4000:
        raise ValueError("tail must be between 1 and 4000")
    return {"id": job_id, "tail": tail, "text": _tail(directory / "log", tail)}


def cancel(job_id: str) -> dict:
    directory = _dir(job_id)
    meta = _read(directory / "meta.json")
    pid = meta.get("pid")
    if meta.get("state") not in ("starting", "running") or not _alive(pid):
        meta["state"] = status(job_id)["state"]
        return meta
    try:
        os.killpg(pid, signal.SIGTERM)
    except ProcessLookupError:
        pass
    for _ in range(30):
        if not _alive(pid):
            break
        time.sleep(0.1)
    if _alive(pid):
        try:
            os.killpg(pid, signal.SIGKILL)
        except ProcessLookupError:
            pass
    meta.update({"state": "cancelled", "ended": time.time(), "exit": -signal.SIGTERM})
    _write(directory / "meta.json", meta)
    return meta


def list_jobs(limit: int = 20) -> dict:
    JOBS.mkdir(parents=True, exist_ok=True)
    rows = []
    for directory in JOBS.iterdir():
        if not directory.is_dir():
            continue
        meta = _read(directory / "meta.json")
        if not meta:
            continue
        rows.append(status(directory.name))
    rows.sort(key=lambda r: r.get("started") or 0, reverse=True)
    return {"count": len(rows), "jobs": rows[:limit], "truncated": len(rows) > limit}


def reap() -> list[str]:
    """On boot, mark jobs whose process died without recording an exit as lost."""
    if not JOBS.is_dir():
        return []
    lost = []
    for directory in JOBS.iterdir():
        if not directory.is_dir():
            continue
        meta = _read(directory / "meta.json")
        if not meta or meta.get("state") not in ("starting", "running"):
            continue
        if _alive(meta.get("pid")):
            continue
        if _result(directory) is not None:
            continue
        meta.update({"state": "lost", "ended": time.time()})
        _write(directory / "meta.json", meta)
        lost.append(directory.name)
    return lost
