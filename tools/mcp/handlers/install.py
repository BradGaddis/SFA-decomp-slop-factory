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
    # `apply=false` is documented as "verify + gate only", but install_units' --check stops
    # before verify(): it printed "4 unit(s) ready" for a body 3 words short of retail. Run the
    # install predicate here and report per unit, so a dry run cannot green-light a near-miss.
    if not apply:
        import body_sweep as BS  # noqa: PLC0415
        verified, refused, rejected = [], [], []
        for e in entries:
            row = BS.one((e["unit"], e["src"], e.get("compiler"), e.get("flags"),
                          e.get("post") or ""))
            reasons = (row.get("not_installable") or [])[:3]
            if not row.get("installable") and not reasons:
                reasons = [row.get("error") or "not installable"]
            summary = {"unit": e["unit"], "ok": bool(row.get("installable")),
                       "size": row.get("size"), "seq_exact": row.get("seq_exact"),
                       "not_installable": reasons}
            if summary["ok"]:
                verified.append(summary)
            else:
                refused.append(summary)
                rejected.append(f"{e['unit']}: {reasons[0] if reasons else 'not installable'}")
        return {"manifest": paths.relative(path), "entries": len(entries), "apply": False,
                "verified": verified, "refused": refused, "rejected": rejected,
                "ok": bool(verified) and not refused,
                "returncode": 0 if not refused else 1,
                "summary": (f"{len(verified)} verified, {len(refused)} refused "
                            f"(dry run: nothing installed)")}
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


def gate_check(allow_stale: bool = False) -> dict:
    """Run the only truth this project has: the 23-file hash comparison.

    An install that is mid-flight (another wave's batch, or this one's own build) leaves the
    artifacts and the generated config out of step, and the gate then fails for every file. That
    is not a broken tree, and reporting it as 20 failures sends a wave chasing a phantom. The
    install lock tells the two apart.

    Two things it adds on top of the raw hash:
    * a drain or `link_screen` that holds the build lock makes the verdict `busy`, not red -
      the tree is being rewritten, and a red here would be a phantom.
    * `stale` - the hash can be green and still prove bytes no current build produced (the
      failure mode that let a bad unit commit). If any source/config input is newer than the
      oldest of the 23 outputs, the verdict is not green unless `allow_stale`.
    It deliberately does NOT run link_screen: that answers a different question (is this
    CANDIDATE link-safe), per unit and at build cost; use image_proof for it.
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
    # A drain or a link_screen mutates the tree under the hash; that is a busy verdict, not a
    # broken one. gate_check used to look only at install.lock.
    drain_lock = ROOT / "build" / "scratch" / "queue" / "drain.lock"
    busy_owner = None
    if drain_lock.is_file():
        try:
            owner = int(drain_lock.read_text().strip() or 0)
        except (OSError, ValueError):
            owner = 0
        if owner > 0 and Path(f"/proc/{owner}").exists():
            try:
                cmd = (Path(f"/proc/{owner}/cmdline").read_bytes()
                       .replace(b"\0", b" ").decode(errors="replace"))
            except OSError:
                cmd = ""
            busy_owner = {"pid": owner, "command": cmd.strip()[:160]}
    if busy_owner:
        return {"green": None, "busy": True, "busy_owner": busy_owner, "failed": [],
                "passed": 0,
                "log_tail": ["a drain or link_screen is running; the tree is being rewritten"]}

    dtk = ROOT / "build" / "tools" / "bin" / "dtk"
    rc, out = _run([str(dtk), "shasum", "-c", "config/GF7E01/build.sha1"], timeout=600)
    # dtk colours its verdicts; strip the escapes or every line is unclassifiable.
    plain = re.sub(r"\x1b\[[0-9;]*m", "", out)
    bad = [line.strip() for line in plain.splitlines() if "FAILED" in line]
    ok = [line.strip() for line in plain.splitlines() if line.rstrip().endswith("OK")]

    # Staleness: newest input vs oldest output. A green hash over stale outputs is the exact
    # phantom this project paid for when a bad unit committed.
    newest_input = 0.0
    for base in (ROOT / "src" / "GF7E01", ROOT / "config" / "GF7E01"):
        for p in base.rglob("*"):
            if p.is_file():
                try:
                    newest_input = max(newest_input, p.stat().st_mtime)
                except OSError:
                    pass
    outputs = [ROOT / "build" / "GF7E01" / "main.dol"] + sorted(
        (ROOT / "build" / "GF7E01").glob("*/[a-z0-9]*.rel"))
    oldest_output = min((p.stat().st_mtime for p in outputs if p.is_file()), default=0.0)
    stale = bool(newest_input and oldest_output and newest_input > oldest_output)
    green = rc == 0 and not bad and (not stale or allow_stale)
    result = {"returncode": rc, "green": green, "failed": bad, "passed": len(ok),
              "stale": stale,
              "stale_detail": ("a source/config is newer than the oldest built image; rebuild "
                               "before trusting this hash" if stale else ""),
              "log_tail": out.splitlines()[-10:]}
    return result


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
    """Units whose retail `.text` is byte-identical to another open unit (one body, N installs).

    `exact_text_twins` used to be the LAST LINE of another tool's stdout - a sentence, not a
    list - so a dispatcher could not act on it. The clusters are already in the database
    (`python3 tools/twin_clusters.py` writes `twin_cluster`), so read them back.
    """
    import sqlite3  # noqa: PLC0415
    con = sqlite3.connect(str(paths.ROOT / "scratch" / "data" / "project.db"), timeout=60)
    con.row_factory = sqlite3.Row
    try:
        rows = [dict(r) for r in con.execute(
            "SELECT tc.cluster, tc.unit, tc.module, tc.text_size, u.status "
            "FROM twin_cluster tc JOIN unit u ON u.module || ':' || u.name = tc.unit "
            "WHERE u.status != 'matched' ORDER BY tc.text_size DESC, tc.cluster")]
    finally:
        con.close()
    groups: dict[str, list] = {}
    for r in rows:
        groups.setdefault(r["cluster"], []).append(r)
    clusters = [{"cluster": k, "text_size": v[0]["text_size"],
                 "members": [x["unit"] for x in v],
                 "bytes": v[0]["text_size"] * len(v)}
                for k, v in groups.items() if len(v) > 1]
    clusters.sort(key=lambda c: -c["bytes"])
    return {"twins": clusters[:limit], "count": len(clusters),
            "bytes": sum(c["bytes"] for c in clusters),
            "note": "one reconstruction installs for every member; refresh with "
                    "`python3 tools/twin_clusters.py`"}
