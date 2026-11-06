#!/usr/bin/env python3
"""Promotion and gate: the mutating end of the pipeline.

Everything else the server exposes is read-only or a compile; these three are the operations
that change the tree, and they are the ones a wave must not run for itself. Routing them through
the server means one process installs at a time, every result is recorded, and a wave that asks
for an install gets the gate's own verdict instead of guessing.
"""
from __future__ import annotations

import json
import re
import subprocess
import sys
from pathlib import Path

import paths

ROOT = Path(__file__).resolve().parents[3]


def _run(cmd: list[str], timeout: int = 3600) -> tuple[int, str]:
    proc = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, timeout=timeout)
    return proc.returncode, (proc.stdout + proc.stderr)


def install_manifest(manifest: str, apply: bool = True, limit: int = 0) -> dict:
    """Install a wave manifest through the single promotion gate.

    The manifest is a list of {unit, src, compiler, flags[, module][, post]}. Units are verified
    against their retail object, installed in bisecting batches, and every batch is confirmed by
    the 23-file hash gate. A rejected unit is reported with the reason rather than silently
    dropped, because the reason is the wave's next task.
    """
    path = paths.input_path(manifest)
    if not path.is_file():
        raise ValueError(f"manifest does not exist: {paths.relative(path)}")
    entries = json.loads(path.read_text())
    if not isinstance(entries, list):
        raise ValueError("manifest must be a JSON list")
    # A REL unit may be given as {"unit": "fn_19_9340", "module": "mbg0"}; install_units reads the
    # module out of the key, so normalise here rather than letting it claim the unit does not exist.
    for entry in entries:
        mod = entry.get("module")
        if mod and mod != "main" and ":" not in entry.get("unit", ""):
            entry["unit"] = f"{mod}:{entry['unit']}"
    # Two installs cannot run at once (they rewrite the generated config), and a blocking wait
    # here looks like a hung tool. Report the contention instead so the wave retries in a minute.
    import fcntl

    lock_path = ROOT / "build" / "scratch" / "install.lock"
    lock_path.parent.mkdir(parents=True, exist_ok=True)
    with open(lock_path, "a+") as lock:
        try:
            fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except OSError:
            return {"manifest": paths.relative(path), "entries": len(entries), "busy": True,
                    "summary": "another install holds the tree; retry when it finishes",
                    "rejected": [], "log_tail": []}
        fcntl.flock(lock, fcntl.LOCK_UN)
    cmd = [sys.executable, "tools/install_units.py", "--manifest", str(path)]
    if apply:
        cmd.append("--apply")
    if limit:
        cmd += ["--limit", str(limit)]
    rc, out = _run(cmd)
    lines = out.splitlines()
    installed = [line for line in lines if "installed" in line]
    # A refusal is either a per-unit `drop ...` line or one indented reason under the
    # pre-flight's `cannot install:` header. Matching only `drop ` reported `rejected: []`
    # beside `returncode: 1` and left the reason (a missing source, a symbol it does not
    # define) in log_tail, so a wave saw "nothing rejected" for a manifest nothing installed.
    rejected = [line.strip() for line in lines
                if line.strip().startswith(("drop ", "reject "))]
    in_preflight = False
    for line in lines:
        stripped = line.strip()
        if stripped == "cannot install:":
            in_preflight = True
            continue
        if in_preflight:
            if line.startswith(("  ", "\t")) and stripped:
                rejected.append(stripped)
            else:
                in_preflight = False
    summary = installed[-1].strip() if installed else ""
    if not summary:
        ready = [line for line in lines if "unit(s) ready" in line]
        summary = ready[-1].strip() if ready else ""
    return {
        "manifest": paths.relative(path),
        "entries": len(entries),
        "returncode": rc,
        "ok": rc == 0 and not rejected,
        "summary": summary,
        "rejected": rejected,
        "log_tail": out.splitlines()[-40:],
    }


def gate_check() -> dict:
    """Run the only truth this project has: the 23-file hash comparison.

    An install that is mid-flight (another wave's batch, or this one's own build) leaves the
    artifacts and the generated config out of step, and the gate then fails for every file. That
    is not a broken tree, and reporting it as 20 failures sends a wave chasing a phantom. The
    install lock tells the two apart.
    """
    import fcntl

    lock_path = ROOT / "build" / "scratch" / "install.lock"
    lock_path.parent.mkdir(parents=True, exist_ok=True)
    with open(lock_path, "a+") as lock:
        try:
            fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except OSError:
            return {"green": None, "busy": True, "failed": [], "passed": 0,
                    "log_tail": ["an install is in progress; the gate cannot judge the tree "
                                 "until it finishes. Retry, or use the wave's own install result."]}
        fcntl.flock(lock, fcntl.LOCK_UN)
    dtk = ROOT / "build" / "tools" / "bin" / "dtk"
    rc, out = _run([str(dtk), "shasum", "-c", "config/GF7E01/build.sha1"], timeout=600)
    # dtk colours its verdicts; strip the escapes or every line is unclassifiable.
    plain = re.sub(r"\x1b\[[0-9;]*m", "", out)
    bad = [line.strip() for line in plain.splitlines() if "FAILED" in line]
    ok = [line.strip() for line in plain.splitlines() if line.rstrip().endswith("OK")]
    return {"returncode": rc, "green": rc == 0 and not bad, "failed": bad,
            "passed": len(ok), "log_tail": out.splitlines()[-10:]}


def manifest_merge(manifests: list[str], out: str, skip_existing: bool = False) -> dict:
    """Merge wave manifests and resolve unit names against the current tree."""
    paths_in = [str(paths.input_path(m)) for m in manifests]
    out_path = paths.input_path(out)
    cmd = [sys.executable, "tools/manifest_resolve.py", "--out", str(out_path)]
    if skip_existing:
        cmd.append("--skip-existing")
    cmd += paths_in
    rc, log = _run(cmd)
    entries = json.loads(out_path.read_text()) if out_path.is_file() else []
    return {"returncode": rc, "out": paths.relative(out_path), "units": len(entries),
            "unit_names": [u["unit"] for u in entries], "log_tail": log.splitlines()[-10:]}


def twin_scan(limit: int = 40) -> dict:
    """Units that are byte- or name-twins of an already matched unit (free promotions)."""
    rc, out = _run([sys.executable, "tools/twin_harvest.py", "--check"], timeout=1800)
    rc2, out2 = _run([sys.executable, "tools/dup_harvest.py", "--check"], timeout=1800)
    return {
        "masked_reloc_twins": [l.strip() for l in out.splitlines() if l.strip().startswith("main:")
                               or l.strip().startswith("m")][:limit],
        "exact_text_twins": out2.strip().splitlines()[-1] if out2.strip() else "",
    }
