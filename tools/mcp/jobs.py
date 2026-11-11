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
# Popen objects for children we do not wait on. A job outlives the call that started it,
# so nothing calls waitpid: without this the finished child stays a zombie under the
# server until the NEXT subprocess is created. Reaping here keeps `ps` honest.
_CHILDREN: list = []


def _reap_children() -> None:
    alive = []
    for proc in _CHILDREN:
        if proc.poll() is None:
            alive.append(proc)
    _CHILDREN[:] = alive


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
    if tool in ("match_sweep", "body_sweep"):
        # Two sweeps of the same unit write the same body_measure rows from different
        # processes; per-unit exclusion keeps the last writer honest.
        unit = str(args.get("unit", "")).replace(":", "_").replace("/", "_")
        return f"sweep__{unit}"
    if tool == "verify":
        return "build"
    if tool == "unit_sections" and args.get("image"):
        # The image proof STAGES the candidate into src/ and rebuilds the linked image -
        # the same shared tree the drain builds. The single compute worker used to
        # serialise this; a job needs to say so, or two lanes can stage at once.
        return "build"
    if tool == "post_chain":
        # With verify_image it rebuilds the linked image, so it takes the global build lock.
        # Otherwise it works on ITS OWN staged copy and only writes body_measure rows, so it must
        # not queue behind a body_sweep of the same unit - the factory sweeps these units all
        # day and a lane's post_chain waited behind it (defect #235). Two post_chains of the same
        # unit still serialise on a separate key.
        if args.get("verify_image"):
            return "build"
        unit = str(args.get("unit", "")).replace(":", "_").replace("/", "_")
        return f"post__{unit}"
    return None


def acquire_lock(key: str | None, wait_s: float | None = None) -> None:
    """Take the tool lock, WAITING for a live holder instead of failing at once.

    `unit_sections image=true` reuses the job lock key "build" because it stages a candidate
    into src/ and rebuilds the linked image. With LOCK_NB a lane whose screen landed while
    another screen (or a drain) held the lock got `ValueError ... build is already running
    (pid N)` and had NO way to get a verdict on a busy tree: lane105 retried six times over
    ~40 minutes against six different holders. Waiting is what the lane did by hand; do it
    here, bounded, and still name the holder if the wait expires.
    """
    if not key:
        return
    import time as _time  # noqa: PLC0415
    budget = float(wait_s if wait_s is not None else os.environ.get("SFA_LOCK_WAIT_S", 1800))
    LOCKS.mkdir(parents=True, exist_ok=True)
    path = LOCKS / f"{key}.lock"
    handle = open(path, "a+", encoding="utf-8")  # noqa: SIM115 - held for process lifetime
    deadline = _time.time() + budget
    announced = False
    while True:
        try:
            fcntl.flock(handle, fcntl.LOCK_EX | fcntl.LOCK_NB)
            break
        except BlockingIOError:
            handle.seek(0)
            holder = handle.read().strip() or "unknown"
            if _time.time() >= deadline:
                handle.close()
                raise RuntimeError(
                    f"{key} is still held by pid {holder} after waiting {int(budget)}s; "
                    f"retry later or cancel that job (SFA_LOCK_WAIT_S raises the wait)"
                ) from None
            if not announced:
                print(f"waiting for the {key} lock (pid {holder})", file=sys.stderr, flush=True)
                announced = True
            _time.sleep(3.0)
    handle.seek(0)
    handle.truncate()
    handle.write(str(os.getpid()))
    handle.flush()
    _HELD.append(handle)


def start(tool: str, args: dict, note: str = "") -> dict:
    """Spawn one handler in its own process group and return its job record."""
    _reap_children()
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
    _CHILDREN.append(proc)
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


def _child_pids(pid: int) -> list[int]:
    """Direct children of a live pid, from /proc (no subprocess, no pgrep).

    Every thread is consulted, not just the main one: a child is a child of the THREAD
    that forked it, and `body_sweep`'s ProcessPoolExecutor is created from a worker
    thread, so `/proc/<pid>/task/<pid>/children` showed nothing while six compilers ran.
    """
    base = Path(f"/proc/{pid}/task")
    found: list[int] = []
    try:
        tids = [p.name for p in base.iterdir() if p.name.isdigit()]
    except OSError:
        return []
    for tid in tids:
        try:
            text = (base / tid / "children").read_text()
        except OSError:
            continue
        found.extend(int(x) for x in text.split() if x.isdigit())
    return sorted(set(found))


def _cmd_of(pid: int) -> str:
    try:
        raw = Path(f"/proc/{pid}/cmdline").read_bytes()
    except OSError:
        return ""
    return " ".join(p for p in raw.decode("utf-8", "replace").split("\0") if p)[:200]


def _age_s(pid: int) -> float | None:
    try:
        text = Path(f"/proc/{pid}/stat").read_text()
        fields = text[text.rfind(")") + 2:].split()   # field 3 is state
        start = int(fields[19])                        # field 22 is starttime
        hz = os.sysconf("SC_CLK_TCK")
        uptime = float(Path("/proc/uptime").read_text().split()[0])
        return max(0.0, uptime - start / hz)
    except (OSError, ValueError, IndexError):
        return None


def _waiting_on(pid: int | None) -> list[dict]:
    """What a running job is currently blocked in: the step, and how long it has run.

    A job that sits at `running` for fifteen minutes is indistinguishable from a hang
    until you can see that it is inside `ninja -j3 build/GF7E01/main.dol` (an image
    proof) rather than inside a post step that will never return.
    """
    if not pid:
        return []
    out = []
    for child in _child_pids(pid)[:6]:
        out.append({"pid": child, "cmd": _cmd_of(child),
                    "for_s": round(_age_s(child) or 0.0, 1)})
    return out


def status(job_id: str, log_tail: int = 0) -> dict:
    directory = _dir(job_id)
    _reap_children()
    meta = _read(directory / "meta.json")
    result = _result(directory)
    state = meta.get("state", "unknown")
    if state in ("starting", "running") and result is not None:
        state = "done" if result.get("ok") else "failed"
    elif state in ("starting", "running") and not _alive(meta.get("pid")):
        state = "lost"
    meta["state"] = state
    meta["result"] = _summary(result)
    if state == "running":
        waiting = _waiting_on(meta.get("pid"))
        if waiting:
            meta["waiting_on"] = waiting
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


TERMINAL = ("done", "failed", "cancelled", "lost")


def wait(job_id: str, timeout_s: float | None = None, poll: float = 0.2
         ) -> tuple[object, str]:
    """Block until a job reaches a terminal state; return (handler result, stdout).

    This is what a job tool's `wait: true` means: the caller gets the handler's answer,
    but the work still happens in its own process group. That matters here - a Python
    thread cannot be killed, so an in-process wait could only be abandoned at its
    deadline, which is how six forked compiler workers were once left behind. A wait on
    a job can be killed: at the deadline the whole group is stopped and the call says so.
    """
    deadline = None if timeout_s is None else time.monotonic() + timeout_s
    while True:
        state = status(job_id).get("state")
        if state == "done":
            result = _result(_dir(job_id)) or {}
            if not result.get("ok"):
                raise RuntimeError(f"{job_id}: recorded done without an ok result")
            return result.get("result"), (result.get("stdout") or "")
        if state == "failed":
            result = _result(_dir(job_id)) or {}
            error = result.get("error") or "failed without a recorded error"
            detail = result.get("traceback") or ""
            raise RuntimeError(f"{job_id} failed: {error}" + (f"\n{detail}" if detail else ""))
        if state in ("cancelled", "lost"):
            raise RuntimeError(f"{job_id} was {state} before it produced a result")
        if state not in ("starting", "running"):
            raise RuntimeError(f"{job_id} is in an unreadable state: {state!r}")
        if deadline is not None and time.monotonic() >= deadline:
            cancel(job_id)
            raise RuntimeError(
                f"{job_id} exceeded its {timeout_s:.0f}s wait and was killed; raise "
                "timeout_s, or start it without wait and poll job_status")
        time.sleep(poll)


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
        # A killed child is a zombie until something wait()s for it, and os.kill(pid, 0)
        # succeeds on a zombie - so poll the Popen we started, not just the pid.
        _reap_children()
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


def _compact_result(result) -> dict:
    """A one-line shape of a job's answer, for LISTING jobs.

    `job_status` deliberately returns the handler's whole answer (a whitelist once hid a lane's
    entire output), but a default limit of 5 LIST calls then returned ~5000 lines because every
    row inlined a body_sweep/unit_sections payload (defect #674). The list keeps each scalar and
    replaces a container with its size; `job_status(job=...)` still gives the full answer.
    """
    if not isinstance(result, dict):
        return {"value": result} if result is not None else {}
    out: dict = {}
    for k, v in result.items():
        if isinstance(v, (list, tuple)):
            out[k] = f"[{len(v)} item(s)]"
        elif isinstance(v, dict):
            out[k] = f"{{{len(v)} key(s)}}"
        elif isinstance(v, str) and len(v) > 200:
            out[k] = v[:200] + " ..."
        else:
            out[k] = v
    out["full_result"] = "job_status(job=<id>) returns the complete answer"
    return out


def list_jobs(limit: int = 20) -> dict:
    JOBS.mkdir(parents=True, exist_ok=True)
    rows = []
    for directory in JOBS.iterdir():
        if not directory.is_dir():
            continue
        meta = _read(directory / "meta.json")
        if not meta:
            continue
        row = status(directory.name)
        if isinstance(row.get("result"), dict):
            row["result"] = _compact_result(row["result"])
        rows.append(row)
    rows.sort(key=lambda r: r.get("started") or 0, reverse=True)
    return {"count": len(rows), "jobs": rows[:limit], "truncated": len(rows) > limit,
            "result_means": ("each `result` here is COMPACT (scalars kept, containers sized); "
                             "call job_status(job=<id>) for the full answer")}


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
