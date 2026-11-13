#!/usr/bin/env python3
"""Battle tests for the devkitPro buildscripts surface (no builds started).

Every check here is a claim the surface makes to a caller: the version table comes
from the vendored scripts, a plan names the real archives and patches, progress
localises a dead build without the log, configure cannot eat an operator's
config.sh, and a build refuses before it starts rather than hanging on stdin.
Nothing touches /opt/devkitpro, the network, or a real build tree.
"""
from __future__ import annotations

import contextlib
import json
import shutil
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent))

import paths  # noqa: E402

sys.path.insert(0, str(paths.TOOLS))

SCRATCH = paths.ROOT / "scratch" / "tmp"


def _handler():
    from handlers import devkitpro as D  # noqa: PLC0415

    return D


@contextlib.contextmanager
def _patched(D, **changes):
    """Patch handler globals and drop the parsed-target cache, then undo both."""
    saved = {name: getattr(D, name) for name in changes}
    saved_cache = dict(D._CACHE)
    for name, value in changes.items():
        setattr(D, name, value)
    D._CACHE.update({"key": None, "targets": None, "meta": None})
    try:
        yield
    finally:
        for name, value in saved.items():
            setattr(D, name, value)
        D._CACHE.clear()
        D._CACHE.update(saved_cache)


def _tmpdir(name: str) -> Path:
    SCRATCH.mkdir(parents=True, exist_ok=True)
    return Path(tempfile.mkdtemp(prefix=f"selftest-devkitpro-{name}-", dir=str(SCRATCH)))


def versions_match_scripts() -> None:
    D = _handler()
    got = D.versions()
    if not (D.REPO / "select_toolchain.sh").is_file():
        raise RuntimeError(f"vendored buildscripts missing: {got.get('repo')}")
    if got["source"] != "scripts":
        raise RuntimeError(f"version table is not parsed from the scripts: "
                           f"{got.get('parse_error')}")
    if got["drift"]:
        raise RuntimeError(f"the historical table drifted from the scripts: {got['drift']}")
    for name in ("devkitARM", "devkitPPC", "devkitA64"):
        facts = got["targets"].get(name) or {}
        for field in ("target", "gcc", "binutils", "newlib"):
            if not facts.get(field):
                raise RuntimeError(f"{name}: parsed {field} is empty: {facts}")
    if not got["targets"]["devkitPPC"].get("mn_binutils"):
        raise RuntimeError("devkitPPC lost its mn10200 binutils version")


def plan_names_archives_and_patches() -> None:
    D = _handler()
    ppc = D.plan("devkitPPC")
    names = [a["name"] for a in ppc["archives"]]
    mn = next((i for i, n in enumerate(names) if n.startswith("binutils-2.24")), None)
    main = next((i for i, n in enumerate(names) if n.startswith("binutils-2.47")), None)
    if mn is None or main is None or mn >= main:
        raise RuntimeError(f"mn10200 binutils is not planned before the main one: {names}")
    for prefix in ("binutils-", "gcc-", "newlib-"):
        if not any(n.startswith(prefix) for n in names):
            raise RuntimeError(f"plan omits {prefix}*: {names}")
    if not all(a["url"].startswith(D.DOWNLOAD_ROOT) for a in ppc["archives"]):
        raise RuntimeError("an archive has no devkitPro download URL")
    missing = [p["patch"] for p in ppc["patches"] if p["patch"] and not p["present"]]
    if missing:
        raise RuntimeError(f"the vendored patches are incomplete: {missing}")
    arm = D.plan("devkitARM")
    if not any("crtls" in a["name"] for a in arm["archives"]):
        raise RuntimeError("devkitARM plan omits its crtls tarball")
    bare = D.plan("devkitARM", skip_crtls=True)
    if any("crtls" in a["name"] or "rules" in a["name"] for a in bare["archives"]):
        raise RuntimeError(f"skip_crtls still plans rules/crtls: {bare['archives']}")
    if "extract binutils" not in bare["stages"]:
        raise RuntimeError(f"plan lost the build stage order: {bare['stages']}")


def progress_reads_stamps() -> None:
    D = _handler()
    live = D.progress("devkitPPC")
    if live["next"] != "extract binutils":
        raise RuntimeError(f"an unbuilt tree should start at extract binutils: {live['next']}")
    if live["total"] < 15:
        raise RuntimeError(f"stage list is too short to be the real build: {live['total']}")
    tmp = _tmpdir("progress")
    try:
        repo = tmp / "repo"
        (repo / ".devkitPPC").mkdir(parents=True)
        (repo / ".devkitPPC" / "extracted-binutils-2.47").write_text("")
        (repo / ".devkitPPC" / "patched-binutils-2.47").write_text("")
        with _patched(D, REPO=repo):
            got = D.progress("devkitPPC")
        if got["done"] != 2:
            raise RuntimeError(f"two stamps should be two stages: {got['done']} ({got['stages']})")
        if got["stopped_at"] != "patch binutils":
            raise RuntimeError(f"stopped_at is wrong: {got['stopped_at']}")
        if got["next"] != got["stages"][2]["stage"]:
            raise RuntimeError(f"next is not the stage after the stamps: {got['next']}")
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def doctor_is_structured() -> None:
    D = _handler()
    got = D.doctor()
    ids = [c["check"] for c in got["checks"]]
    for needed in ("command:make", "command:patch", "command:fetch",
                   "disk:free>=20GiB", "install:root writable"):
        if needed not in ids:
            raise RuntimeError(f"doctor omits {needed}: {ids}")
    if got["ok"] == bool(got["missing"]):
        raise RuntimeError(f"ok and missing disagree: ok={got['ok']} missing={got['missing']}")
    if D._which_first(*D.COMMANDS["patch"]) is None and "command:patch" not in got["missing"]:
        raise RuntimeError("patch is missing from PATH but doctor calls the host ready")


def logs_are_scoped() -> None:
    D = _handler()
    got = D.logs(lines=3)
    if "logs" not in got or not isinstance(got["logs"], list):
        raise RuntimeError(f"logs listing is malformed: {got}")
    for name in ("../project.db", "project.db", "devkitpro_x.txt", "devkitpro_/x.log"):
        try:
            D.logs(name=name)
        except ValueError:
            continue
        raise RuntimeError(f"logs accepted a non-log name: {name!r}")


def configure_refuses_to_clobber() -> None:
    D = _handler()
    tmp = _tmpdir("configure")
    try:
        fake = tmp / "repo"
        fake.mkdir()
        (fake / "build-devkit.sh").write_text("#!/bin/sh\n")
        (fake / "config.sh").write_text("OPERATOR_EDIT=1\n")
        with _patched(D, REPO=fake):
            try:
                D.configure(target="devkitPPC", jobs=2)
            except ValueError as exc:
                if "overwrite_config" not in str(exc):
                    raise RuntimeError(f"refusal does not name the override: {exc}") from None
            else:
                raise RuntimeError("configure replaced an operator config.sh silently")
            if (fake / "config.sh").read_text() != "OPERATOR_EDIT=1\n":
                raise RuntimeError("a refused configure still modified config.sh")
            out = D.configure(target="devkitPPC", jobs=2, overwrite_config=True)
            if not out["written"] or not out.get("backup"):
                raise RuntimeError(f"an authorised overwrite kept no backup: {out}")
            if "BUILD_DKPRO_PACKAGE=2" not in out["config"]:
                raise RuntimeError(f"wrong package in config: {out['config']}")
            if not (paths.ROOT / out["backup"]).is_file():
                raise RuntimeError(f"the backup path does not exist: {out['backup']}")
            spaced_dir = tmp / "a b"
            spaced_dir.mkdir()
            spaced = D.configure(target="devkitPPC", jobs=2, srcdir=str(spaced_dir),
                                 overwrite_config=True)
            line = [ln for ln in spaced["config"].splitlines()
                    if ln.startswith("BUILD_DKPRO_SRCDIR=")][0]
            if not (line.startswith("BUILD_DKPRO_SRCDIR='") and line.endswith("a b'")):
                raise RuntimeError(f"a source dir with a space is not quoted: {line}")
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def build_refuses_before_starting() -> None:
    D = _handler()
    tmp = _tmpdir("build")
    try:
        lock = tmp / "build.lock"
        with _patched(D, LOCK=lock):
            out = D.build("devkitPPC", dry_run=True)
            if not out.get("dry_run"):
                raise RuntimeError(f"build dry-run started something: {out}")
            if out.get("ready") == bool(out.get("problems")):
                raise RuntimeError(f"ready and problems disagree: {out}")
            if out["cmd"][0] != "bash":
                raise RuntimeError(f"unexpected build command: {out['cmd']}")
            if lock.exists():
                raise RuntimeError("build dry-run wrote the build lock")
            try:
                D.build("devkitPPC", automated=False)
            except ValueError as exc:
                if "automated=false" not in str(exc):
                    raise RuntimeError(f"refusal does not name the cause: {exc}") from None
            else:
                raise RuntimeError("an interactive build was started detached")
            try:
                D.build("no-such-target", dry_run=True)
            except ValueError:
                pass
            else:
                raise RuntimeError("an unknown target was accepted")
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def clean_removes_build_trees_only() -> None:
    D = _handler()
    tmp = _tmpdir("clean")
    try:
        fake = tmp / "repo"
        (fake / ".devkitPPC").mkdir(parents=True)
        (fake / ".devkitPPC" / "powerpc-eabi").mkdir()
        (fake / "extracted-binutils-2.47").write_text("")
        (fake / "keep.txt").write_text("keep\n")
        (fake / ".git").mkdir()
        (fake / ".git" / "config").write_text("[core]\n")
        lock = tmp / "build.lock"
        with _patched(D, REPO=fake, LOCK=lock):
            try:
                D.clean(confirm="")
            except ValueError:
                pass
            else:
                raise RuntimeError("clean ran without the confirm token")
            listed = D.clean(confirm="CLEAN_DEVKITPRO", dry_run=True)
            if not any(n.startswith(".devkitPPC") for n in listed["would_remove"]):
                raise RuntimeError(f"clean does not plan the .$package build tree: "
                                   f"{listed['would_remove']}")
            D.clean(confirm="CLEAN_DEVKITPRO")
        if (fake / ".devkitPPC").exists():
            raise RuntimeError("clean left the .devkitPPC build tree behind")
        if (fake / "extracted-binutils-2.47").exists():
            raise RuntimeError("clean left an extract stamp behind")
        if not (fake / "keep.txt").is_file() or not (fake / ".git" / "config").is_file():
            raise RuntimeError("clean removed something that is not a build artefact")
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def stale_lock_records_outcome() -> None:
    D = _handler()
    tmp = _tmpdir("lock")
    try:
        lock = tmp / "build.lock"
        last = tmp / "last.json"
        lock.write_text(json.dumps({"pid": 2147483646, "target": "devkitPPC",
                                    "log": "scratch/tmp/does-not-exist.log",
                                    "started": 1.0}))
        with _patched(D, LOCK=lock, LAST=last):
            if D._lock_alive() is not None:
                raise RuntimeError("a dead pid was reported as a running build")
            if lock.exists():
                raise RuntimeError("the stale lock was not reaped")
            record = json.loads(last.read_text())
        if record.get("target") != "devkitPPC" or not record.get("verdict"):
            raise RuntimeError(f"the stale build's outcome was not kept: {record}")
        if record.get("exit") is not None:
            raise RuntimeError(f"a build with no exit file claimed an exit code: {record}")
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def cancel_refuses_when_idle() -> None:
    D = _handler()
    tmp = _tmpdir("cancel")
    try:
        with _patched(D, LOCK=tmp / "build.lock"):
            try:
                D.cancel(confirm="CANCEL_DEVKITPRO")
            except ValueError as exc:
                if "no devkitpro build is running" not in str(exc):
                    raise RuntimeError(f"unexpected refusal: {exc}") from None
            else:
                raise RuntimeError("cancel claimed to cancel a build that is not running")
            try:
                D.cancel(confirm="")
            except ValueError:
                pass
            else:
                raise RuntimeError("cancel ran without its confirm token")
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def verify_names_missing_checks() -> None:
    D = _handler()
    got = D.verify("devkitPPC")
    if not isinstance(got["checks"], list) or not got["checks"]:
        raise RuntimeError(f"verify returned no checks: {got}")
    if got["ok"] == bool(got["missing"]):
        raise RuntimeError(f"ok and missing disagree: ok={got['ok']} missing={got['missing']}")
    ids = [c["check"] for c in got["checks"]]
    for needed in ("tool:gcc", "tool:ld", "lib:libgcc.a", "compile:trivial object"):
        if needed not in ids:
            raise RuntimeError(f"verify omits {needed}: {ids}")


def fetch_requires_confirmation() -> None:
    D = _handler()
    tmp = _tmpdir("fetch")
    try:
        srcdir = tmp / "src"
        srcdir.mkdir()
        with _patched(D, FETCH_LOCK=tmp / "fetch.lock"):
            try:
                D.fetch("devkitPPC", srcdir=str(srcdir))
            except ValueError as exc:
                if "FETCH_DEVKITPRO" not in str(exc):
                    raise RuntimeError(f"refusal does not name the token: {exc}") from None
            else:
                raise RuntimeError("fetch started without confirmation")
            plan = D.fetch("devkitPPC", srcdir=str(srcdir), dry_run=True)
            if not plan["would_download"] or not plan["urls"]:
                raise RuntimeError(f"fetch dry-run planned nothing: {plan}")
            for url in plan["urls"]:
                if not url.startswith(D.DOWNLOAD_ROOT):
                    raise RuntimeError(f"fetch planned a non-devkitPro URL: {url}")
            if (tmp / "fetch.lock").exists():
                raise RuntimeError("fetch dry-run wrote its lock")
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def rows_are_registered() -> None:
    import registry  # noqa: PLC0415

    registry.load()
    names = [t["name"] for t in registry.snapshot()["tools"]
             if t["name"].startswith("devkitpro_")]
    if len(names) < 15:
        raise RuntimeError(f"the devkitpro surface lost tools: {names}")
    for name in names:
        tool = registry.tool(name)
        module = tool["fn"].__module__
        if module != "handlers.devkitpro":
            raise RuntimeError(f"{name} is implemented by {module}, not this handler")


def checks():
    return [
        ("devkitpro: version table is parsed from the scripts", versions_match_scripts),
        ("devkitpro: plan names archives and patches", plan_names_archives_and_patches),
        ("devkitpro: progress localises a build from stamps", progress_reads_stamps),
        ("devkitpro: doctor reports host readiness", doctor_is_structured),
        ("devkitpro: logs are scoped to build logs", logs_are_scoped),
        ("devkitpro: configure refuses to clobber a config", configure_refuses_to_clobber),
        ("devkitpro: build refuses before starting", build_refuses_before_starting),
        ("devkitpro: clean removes build trees only", clean_removes_build_trees_only),
        ("devkitpro: a stale lock records its outcome", stale_lock_records_outcome),
        ("devkitpro: cancel refuses when idle", cancel_refuses_when_idle),
        ("devkitpro: verify names missing checks", verify_names_missing_checks),
        ("devkitpro: fetch requires confirmation", fetch_requires_confirmation),
        ("devkitpro: every row is registered here", rows_are_registered),
    ]
