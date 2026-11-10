#!/usr/bin/env python3
"""Run exactly one registered handler as a job, and record what happened.

Started by jobs.start(); never by a human. Arguments are the same JSON the tool
schema describes, so a job can only do what an MCP tool call could do, minus the
request/response lifetime.
"""
from __future__ import annotations

import json
import os
import signal
import sys
import time
import traceback
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import paths  # noqa: E402

sys.path.insert(0, str(paths.TOOLS))


def _write(path: Path, data: dict) -> None:
    tmp = path.with_suffix(path.suffix + ".tmp")
    tmp.write_text(json.dumps(data, indent=1, sort_keys=True) + "\n")
    os.replace(tmp, path)


def _read(path: Path) -> dict:
    try:
        return json.loads(path.read_text())
    except (OSError, json.JSONDecodeError):
        return {}


def main(argv: list[str]) -> int:
    if len(argv) != 3:
        print("usage: jobmain.py TOOL ARGS_JSON JOB_DIR", file=sys.stderr)
        return 2
    tool_name, args_path, job_dir = argv
    directory = Path(job_dir)
    meta_path = directory / "meta.json"
    result_path = directory / "result.json"

    import attrib  # noqa: PLC0415
    import capture  # noqa: PLC0415
    import jobs  # noqa: PLC0415
    import registry  # noqa: PLC0415

    args = _read(Path(args_path))
    args.pop("wait", None)
    # Consumed by the SERVER, which spawned this job; a running server started before
    # per-call timeout_s existed still forwards it, and the handler would die with a
    # TypeError (lane125 #306).
    args.pop("timeout_s", None)
    started = time.time()
    print(f"[job] {tool_name} start {json.dumps(args, sort_keys=True)}", flush=True)

    def finish(state: str, exit_code: int) -> None:
        meta = _read(meta_path)
        meta.update({"state": state, "ended": time.time(), "exit": exit_code,
                     "pid": meta.get("pid") or os.getpid()})
        _write(meta_path, meta)

    try:
        tool = registry.tool(tool_name)
        validated = capture.validate_args(args, tool["inputSchema"])
        jobs.acquire_lock(jobs.lock_key(tool_name, validated))
        # The manifest's timeout_s is the job's DEADLINE, not a suggestion. A job runs in
        # its own session, so expiry is a killpg of this process's whole group: without it
        # a wedged compile/ninja stage outlived every record and looked like a hang.
        # SFA_JOB_TIMEOUT overrides it for one run (proving the deadline without waiting
        # for a 3600 s manifest value).
        budget = float(os.environ.get("SFA_JOB_TIMEOUT") or 0) or tool.get("timeout_s")
        with attrib.tool(tool_name):
            data, captured = capture.call(tool["fn"], validated, budget)
        _write(result_path, {"ok": True, "tool": tool_name, "result": data,
                             "stdout": captured[-20000:]})
        print(f"[job] done in {time.time() - started:.1f}s", flush=True)
        finish("done", 0)
        return 0
    except capture.CaptureTimeout as exc:
        # `capture.call` abandons the thread (it cannot be killed), so kill the group
        # ourselves before exiting: the abandoned compile must not outlive its job.
        print(f"[job] timed out: {exc}", flush=True)
        _write(result_path, {
            "ok": False,
            "tool": tool_name,
            "error": f"timed out after {budget:.0f}s: {exc}",
            "traceback": "",
        })
        finish("failed", 124)
        try:
            os.killpg(os.getpgid(0), signal.SIGKILL)
        except OSError:
            pass
        os._exit(124)
    except BaseException as exc:  # noqa: BLE001 - a job must record any failure
        print(f"[job] failed: {type(exc).__name__}: {exc}", flush=True)
        _write(result_path, {
            "ok": False,
            "tool": tool_name,
            "error": f"{type(exc).__name__}: {exc}",
            "traceback": traceback.format_exc()[-4000:],
        })
        finish("failed", 1)
        return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
