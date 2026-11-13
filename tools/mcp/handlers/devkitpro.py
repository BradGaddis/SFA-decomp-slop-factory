#!/usr/bin/env python3
"""MCP surface for devkitPro/buildscripts: report, plan, build, verify, clean.

The vendored scripts build devkitARM/devkitPPC/devkitA64 toolchains from source and
install them under /opt/devkitpro.  That is a host-level, hours-long operation, so it is
not something a lane or a factory may trigger implicitly:

  * status/targets/versions/plan/progress/doctor/env/logs/verify are read-only and cheap;
  * configure writes only the scripts' own config.sh, and refuses to replace an
    operator's differing config.sh unless overwrite_config is set (a backup is kept);
  * fetch downloads the target's source archives into a source directory and is a job;
  * build starts one explicit background job under a lock, with a log, a pid file and an
    exit-code file, and refuses to start when the host cannot finish it;
  * cancel stops that job's process group after confirming the pid is ours;
  * clean removes only the scripts' build/source directories and needs a confirm token.

Two invariants are load-bearing:

  1. The version table is DERIVED from the vendored select_toolchain.sh and
     build-devkit.sh on every rebuild, not maintained by hand. A hardcoded table
     silently diverges from the scripts and then a build downloads a tarball that the
     scripts never extract. `versions()` reports the drift explicitly.
  2. Every long operation fails before it starts, not hours in: missing patch/make/tar,
     an unwritable /opt/devkitpro, a missing source dir, or an interactive build
     (automated=False) that would block forever on a detached stdin.

The factories never import this module.
"""
from __future__ import annotations

import json
import os
import re
import shlex
import shutil
import signal
import subprocess
import time
from pathlib import Path

import paths

REPO = paths.ROOT / "build" / "tools" / "devkitpro-buildscripts"
LOG_DIR = paths.ROOT / "scratch" / "tmp"
STATE_DIR = paths.ROOT / "build" / "scratch" / "devkitpro"
LOCK = paths.ROOT / "build" / "scratch" / "queue" / "devkitpro.lock"
LAST = STATE_DIR / "last.json"
FETCH_LOCK = STATE_DIR / "fetch.json"
LAUNCHER = STATE_DIR / "launch-build.sh"
INSTALL_ROOT = Path("/opt/devkitpro")
DOWNLOAD_ROOT = "https://downloads.devkitpro.org"

# Commands the scripts choose at runtime, in the scripts' own preference order.
COMMANDS = {
    "patch": ("gpatch", "patch"),
    "make": ("gnumake", "gmake", "make"),
    "tar": ("tar",),
    "fetch": ("wget", "curl"),
    "strip": ("strip",),
}

# Headers README.TXT says the build needs.  A command check is not enough: the scripts
# link gmp/mpfr/mpc statically and the tools need freeimage/zlib/expat/libusb/lz4, so a
# missing -dev package fails an hour into the gcc build.
HEADERS = (
    ("gmp", ("gmp.h",), True),
    ("mpfr", ("mpfr.h",), True),
    ("mpc", ("mpc.h",), True),
    ("ncurses", ("ncurses.h", "ncurses/ncurses.h"), True),
    ("readline", ("readline/readline.h",), True),
    ("zlib", ("zlib.h",), False),
    ("expat", ("expat.h",), False),
    ("libusb", ("libusb-1.0/libusb.h", "libusb.h"), False),
    ("lz4", ("lz4.h",), False),
    ("freeimage", ("FreeImage.h",), False),
    ("opengl", ("GL/gl.h",), False),
)

# The table tools.yaml historically carried.  It is no longer the source of truth: it is
# kept so `versions()` can report drift when the vendored scripts move on.
FALLBACK_TARGETS = {
    "devkitARM": {
        "package": 1, "target": "arm-none-eabi", "dir": "dkarm-eabi",
        "toolchain": "DEVKITARM", "gcc": "16.1.0", "binutils": "2.46.0",
        "newlib": "4.6.0.20260123", "rules": "1.6.1", "crtls": "1.2.7",
        "covers": "gba gp32 ds 3ds",
    },
    "devkitPPC": {
        "package": 2, "target": "powerpc-eabi", "dir": "dkppc",
        "toolchain": "DEVKITPPC", "gcc": "16.2.0", "binutils": "2.47",
        "mn_binutils": "2.24", "newlib": "4.6.0.20260123", "rules": "1.2.1",
        "crtls": "1.0.0", "covers": "gamecube wii wii-u",
        "configure": '--with-cpu=750 --disable-multilib --with-pkgversion="devkitPPC"',
    },
    "devkitA64": {
        "package": 3, "target": "aarch64-none-elf", "dir": "dka64",
        "toolchain": "DEVKITA64", "gcc": "16.1.0", "binutils": "2.46.0",
        "newlib": "4.6.0.20260123", "rules": "1.1.1",
        "covers": "switch",
    },
}
TARGETS = FALLBACK_TARGETS  # compatibility alias for older callers

DRIFT_FIELDS = ("target", "dir", "toolchain", "gcc", "binutils", "mn_binutils",
                "newlib", "rules", "crtls")

_BLOCK_RE = re.compile(r'^\s*"(\d+)"\s*\)\s*$', re.M)
_ASSIGN_RE = re.compile(r"^\s*([A-Za-z_][A-Za-z0-9_]*)=(.*)$", re.M)
_VAR_RE = re.compile(r"\$\{([A-Za-z_][A-Za-z0-9_]*)\}")
_RELEASE_RE = re.compile(r"^\s*#\s*(devkit(?:ARM|PPC|A64))\s+release\s+(\S+)", re.M)
_COVERS_RE = re.compile(r'echo\s+"(\d+):\s*(\w+)\s*\(([^)]*)\)"')

_CACHE: dict = {"key": None, "targets": None, "meta": None}


# ------------------------------------------------------------------ small helpers
def _rev() -> str | None:
    try:
        return subprocess.run(["git", "-C", str(REPO), "rev-parse", "--short", "HEAD"],
                              capture_output=True, text=True, timeout=10).stdout.strip() or None
    except Exception:  # noqa: BLE001
        return None


def _read_json(path: Path) -> dict | None:
    try:
        data = json.loads(path.read_text())
    except (OSError, ValueError):
        return None
    return data if isinstance(data, dict) else None


def _write_json(path: Path, data: dict) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_suffix(path.suffix + ".tmp")
    tmp.write_text(json.dumps(data, indent=1, sort_keys=True) + "\n")
    os.replace(tmp, path)


def _log_tail(log: Path, lines: int = 30) -> list[str]:
    try:
        return log.read_text(errors="replace").splitlines()[-max(1, int(lines)):]
    except OSError:
        return []


def _cpu_count() -> int:
    return len(os.sched_getaffinity(0)) if hasattr(os, "sched_getaffinity") else (
        os.cpu_count() or 1)


def _which_first(*names: str) -> str | None:
    for name in names:
        found = shutil.which(name)
        if found:
            return found
    return None


def _sh_quote(value: str) -> str:
    return shlex.quote(str(value))


def _pid_alive(pid: int) -> bool:
    if not pid:
        return False
    try:
        os.kill(pid, 0)
    except ProcessLookupError:
        return False
    except PermissionError:
        return True
    return Path(f"/proc/{pid}").exists()


# ------------------------------------------------------------------ scripts -> table
def _unquote(value: str) -> str:
    value = value.strip()
    if len(value) >= 2 and value[0] == value[-1] and value[0] in "\"'":
        return value[1:-1]
    return value


def _scripts_key() -> tuple | None:
    try:
        return tuple((REPO / name).stat().st_mtime_ns
                     for name in ("select_toolchain.sh", "build-devkit.sh"))
    except OSError:
        return None


def _scripts_targets() -> tuple[dict, dict]:
    """Parse the vendored scripts into the same shape the table used to hold.

    Returns ({target: facts}, meta).  `meta["parse_error"]` is set rather than raising:
    status must still answer when the checkout is broken, but no caller may then claim
    the table came from the scripts.
    """
    try:
        select = (REPO / "select_toolchain.sh").read_text(errors="replace")
        devkit = (REPO / "build-devkit.sh").read_text(errors="replace")
    except OSError as exc:
        return {}, {"source": "missing", "parse_error": f"{type(exc).__name__}: {exc}"}

    env = {k: _unquote(v) for k, v in _ASSIGN_RE.findall(devkit)}
    covers = {name: " ".join(group.split())
              for _num, name, group in _COVERS_RE.findall(select)}
    targets: dict = {}
    problems: list[str] = []
    starts = [(m.start(), m.group(1)) for m in _BLOCK_RE.finditer(select)]
    for index, (start, number) in enumerate(starts):
        end = select.find(";;", start)
        body = select[start:end if end >= 0 else len(select)]
        values: dict = {}
        for key, raw in _ASSIGN_RE.findall(body):
            value = _unquote(raw)

            def resolve(match: re.Match, values=values, env=env) -> str:
                return values.get(match.group(1)) or env.get(match.group(1)) or match.group(0)

            resolved = _VAR_RE.sub(resolve, value)
            # An undefined expansion is the scripts saying "this target has none"
            # (devkitA64 has no DKA64_CRTLS_VER). It is not a stale value.
            values[key] = None if _VAR_RE.search(resolved) else resolved
        name = values.get("package")
        target = values.get("target")
        if not name or not target:
            problems.append(f"block {number!r} has no package/target (next start "
                            f"{starts[index + 1][0] if index + 1 < len(starts) else 'EOF'})")
            continue
        unresolved = sorted(k for k, v in values.items() if v is None)
        targets[name] = {
            "package": int(number),
            "target": target,
            "dir": values.get("basedir"),
            "toolchain": values.get("toolchain"),
            "gcc": values.get("GCC_VER"),
            "binutils": values.get("BINUTILS_VER"),
            "mn_binutils": values.get("MN_BINUTILS_VER"),
            "newlib": values.get("NEWLIB_VER"),
            "binutils_pkgrel": values.get("BINUTILS_PKGREL"),
            "gcc_pkgrel": values.get("GCC_PKGREL"),
            "newlib_pkgrel": values.get("NEWLIB_PKGREL"),
            "rules": values.get("_rules_ver"),
            "crtls": values.get("_crtls_ver"),
            "prefix": values.get("_prefix"),
            "toolchain_options": values.get("_toolchain_options"),
            "covers": covers.get(name),
            "unresolved": unresolved,
        }
    meta = {"source": "scripts", "parse_error": None,
            "problems": problems, "release": dict(_RELEASE_RE.findall(devkit))}
    if len(targets) < 3:
        meta = {"source": "fallback",
                "parse_error": f"parsed {len(targets)} target(s); need at least 3: "
                               + "; ".join(problems or ["no version blocks found"]),
                "problems": problems, "release": dict(_RELEASE_RE.findall(devkit))}
        return {}, meta
    return targets, meta


def _targets() -> tuple[dict, dict]:
    key = _scripts_key()
    if _CACHE["key"] == key and _CACHE["targets"] is not None:
        return _CACHE["targets"], _CACHE["meta"]
    parsed, meta = _scripts_targets()
    if not parsed:
        parsed = {name: dict(facts) for name, facts in FALLBACK_TARGETS.items()}
    _CACHE.update({"key": key, "targets": parsed, "meta": meta})
    return parsed, meta


def _target(name: str) -> dict:
    targets, meta = _targets()
    if name not in targets:
        raise ValueError(f"unknown target {name!r}; choose {', '.join(sorted(targets))}"
                         + (f" (target table source: {meta['parse_error']})"
                            if meta.get("parse_error") else ""))
    return targets[name]


def _archive_list(facts: dict, skip_crtls: bool = False) -> list[dict]:
    """The archives build-devkit.sh downloads, in the order it downloads them."""
    entries: list[dict] = []
    if not skip_crtls:
        if facts["package"] == 1:
            entries.append({"name": f"devkitarm-rules-{facts['rules']}.tar.gz",
                            "kind": "rules"})
            entries.append({"name": f"devkitarm-crtls-{facts['crtls']}.tar.gz",
                            "kind": "crtls"})
        elif facts["package"] == 2:
            entries.append({"name": f"devkitppc-crtls-{facts['crtls']}.tar.gz",
                            "kind": "crtls"})
            entries.append({"name": f"devkitppc-rules-{facts['rules']}.tar.gz",
                            "kind": "rules"})
        elif facts["package"] == 3:
            entries.append({"name": f"devkita64-rules-{facts['rules']}.tar.gz",
                            "kind": "rules"})
    if facts.get("mn_binutils"):
        entries.append({"name": f"binutils-{facts['mn_binutils']}.tar.bz2",
                        "kind": "binutils-mn10200"})
    entries.append({"name": f"binutils-{facts['binutils']}.tar.xz", "kind": "binutils"})
    entries.append({"name": f"gcc-{facts['gcc']}.tar.xz", "kind": "gcc"})
    entries.append({"name": f"newlib-{facts['newlib']}.tar.gz", "kind": "newlib"})
    for entry in entries:
        entry["url"] = f"{DOWNLOAD_ROOT}/{entry['name']}"
    return entries


def _patches(facts: dict) -> list[dict]:
    """extract_and_patch looks for <pkg>-<version>-<pkgrel>.patch; list which exist."""
    wanted = [
        ("binutils", facts["binutils"], facts.get("binutils_pkgrel")),
        ("gcc", facts["gcc"], facts.get("gcc_pkgrel")),
        ("newlib", facts["newlib"], facts.get("newlib_pkgrel")),
    ]
    patchdir = REPO / "patches"
    out = []
    for package, version, pkgrel in wanted:
        name = f"{package}-{version}-{pkgrel}.patch" if pkgrel else None
        path = patchdir / name if name else None
        out.append({"package": package, "version": version, "pkgrel": pkgrel,
                    "patch": name, "present": bool(path and path.is_file()),
                    "bytes": path.stat().st_size if path and path.is_file() else None})
    return out


def facts_target_name(facts: dict) -> str:
    return {1: "devkitARM", 2: "devkitPPC", 3: "devkitA64"}.get(
        facts.get("package"), "devkitPPC")


def _workdir(facts: dict, crossbuild: str | None = None) -> Path:
    """build-devkit.sh: BUILDDIR=$(pwd)/.$package, plus CROSSBUILD when set."""
    base = f".{facts_target_name(facts)}"
    return REPO / (f"{base}-{crossbuild}" if crossbuild else base)


def _stages(facts: dict, skip_crtls: bool = False, prereqs: bool = False,
            crossbuild: str | None = None) -> list[dict]:
    """The build order of build-devkit.sh, with the stamp that proves each step."""
    target = facts["target"]
    prefix = facts.get("prefix")
    rules = facts.get("rules")
    crtls = facts.get("crtls")
    stages: list[dict] = []

    def add(name: str, stamp: str | None, note: str | None = None) -> None:
        stages.append({"stage": name, "stamp": stamp, "note": note})

    add("extract binutils", f"extracted-binutils-{facts['binutils']}")
    add("patch binutils", f"patched-binutils-{facts['binutils']}")
    if facts.get("mn_binutils"):
        add("extract mn10200 binutils", f"extracted-binutils-{facts['mn_binutils']}")
    add("extract gcc", f"extracted-gcc-{facts['gcc']}")
    add("patch gcc", f"patched-gcc-{facts['gcc']}")
    if prereqs:
        add("gcc prerequisites", f"gcc-{facts['gcc']}/downloaded_prereqs",
            "only with GCC_DOWNLOAD_PREREQS=1")
    add("extract newlib", f"extracted-newlib-{facts['newlib']}")
    add("patch newlib", f"patched-newlib-{facts['newlib']}")
    add("configure binutils", f"{target}/binutils/configured-binutils")
    add("build binutils", f"{target}/binutils/built-binutils")
    add("install binutils", f"{target}/binutils/installed-binutils")
    if facts.get("mn_binutils"):
        add("configure mn10200 binutils", "mn10200/binutils/configured-binutils")
        add("build mn10200 binutils", "mn10200/binutils/built-binutils")
        add("install mn10200 binutils", "mn10200/binutils/installed-binutils")
    add("configure gcc", f"{target}/gcc/configured-gcc")
    add("build gcc stage1", f"{target}/gcc/built-gcc")
    add("install gcc stage1", f"{target}/gcc/installed-gcc")
    add("configure newlib", f"{target}/newlib/configured-newlib")
    add("build newlib", f"{target}/newlib/built-newlib")
    add("install newlib", f"{target}/newlib/installed-newlib")
    add("build gcc stage2", f"{target}/gcc/built-gcc-stage2")
    add("install gcc stage2", f"{target}/gcc/installed-gcc-stage2")
    if not skip_crtls and prefix and rules:
        add("extract rules", f"extracted-{prefix}-rules")
        add("install rules", f"{prefix}-rules-{rules}/installed-{prefix}-rules")
        if crtls:
            add("extract crtls", f"extracted-{prefix}-crtls")
            add("install crtls", f"{prefix}-crtls-{crtls}/installed-{prefix}-crtls")
    add("strip binaries", None, "strip_bins.sh keeps no stamp; a failure leaves the log")
    add("installed compiler", str(INSTALL_ROOT / facts_target_name(facts)
                                  / "bin" / f"{target}-gcc"),
        "verified path, not a build stamp")
    return stages


# ------------------------------------------------------------------ build state
def _lock_read() -> dict | None:
    return _read_json(LOCK)


def _terminal(state: dict) -> dict:
    record = dict(state)
    exitfile = state.get("exitfile")
    code = None
    if exitfile:
        try:
            code = int(Path(exitfile).read_text().strip())
        except (OSError, ValueError):
            code = None
    record.update({"exit": code, "ended": time.time(),
                   "ok": None if code is None else code == 0})
    if code is None:
        record["verdict"] = "killed or timed out before the exit code was written"
    else:
        record["verdict"] = "ok" if code == 0 else f"failed (exit {code})"
    _write_json(LAST, record)
    return record


def _lock_alive() -> dict | None:
    """The running build, or None after recording why a dead one stopped."""
    state = _lock_read()
    if not state:
        return None
    if _pid_alive(int(state.get("pid") or 0)):
        return state
    try:
        LOCK.unlink(missing_ok=True)
    except OSError:
        pass
    _terminal(state)
    return None


def _fetch_state_alive() -> dict | None:
    state = _read_json(FETCH_LOCK)
    if not state:
        return None
    if _pid_alive(int(state.get("pid") or 0)):
        return state
    try:
        FETCH_LOCK.unlink(missing_ok=True)
    except OSError:
        pass
    return None


# ------------------------------------------------------------------ read tools
def status() -> dict:
    """Repo, config, prerequisites, installed toolchains, running build, last outcome."""
    targets, meta = _targets()
    installed = {}
    for name, facts in targets.items():
        d = INSTALL_ROOT / name
        entry = {"dir": str(d), "present": d.is_dir()}
        for exe in (f"{facts['target']}-gcc", f"{facts['target']}-ld"):
            p = d / "bin" / exe
            entry[exe] = str(p) if p.is_file() else None
        installed[name] = entry
    deps = {label: _which_first(*names) for label, names in COMMANDS.items()}
    running = _lock_alive()
    logs = sorted(LOG_DIR.glob("devkitpro_*.log"), key=lambda p: p.stat().st_mtime,
                  reverse=True) if LOG_DIR.is_dir() else []
    return {
        "repo": str(REPO.relative_to(paths.ROOT)),
        "repo_present": (REPO / "build-devkit.sh").is_file(),
        "revision": _rev(),
        "config": (REPO / "config.sh").is_file(),
        "targets": sorted(targets),
        "target_table": meta.get("source"),
        "parse_error": meta.get("parse_error"),
        "deps": deps,
        "deps_missing": sorted(k for k, v in deps.items() if not v),
        "install_root": str(INSTALL_ROOT),
        "install_root_present": INSTALL_ROOT.is_dir(),
        "installed": installed,
        "running": {k: running.get(k) for k in ("pid", "target", "log", "started")}
        if running else None,
        "last": _read_json(LAST),
        "logs": len(logs),
        "latest_log": logs[0].name if logs else None,
    }


def versions() -> dict:
    """Version facts parsed from the vendored scripts, plus drift against the old table."""
    targets, meta = _targets()
    drift: list[str] = []
    if meta.get("source") == "scripts":
        for name, table in FALLBACK_TARGETS.items():
            facts = targets.get(name)
            if not facts:
                drift.append(f"{name}: present in the table, absent from the scripts")
                continue
            for field in DRIFT_FIELDS:
                if table.get(field) != facts.get(field):
                    drift.append(f"{name}.{field}: table={table.get(field)!r} "
                                 f"scripts={facts.get(field)!r}")
    return {
        "repo": str(REPO.relative_to(paths.ROOT)),
        "revision": _rev(),
        "source": meta.get("source"),
        "parse_error": meta.get("parse_error"),
        "warnings": meta.get("warnings") or [],
        "release": meta.get("release") or {},
        "targets": targets,
        "drift": drift,
        "note": ("the scripts are the source of truth; drift means the handler table "
                 "is stale, not that the scripts are wrong"),
    }


def targets() -> dict:
    """What each vendored script family builds, without running anything."""
    table, meta = _targets()
    return {"repo": str(REPO.relative_to(paths.ROOT)), "revision": _rev(),
            "source": meta.get("source"), "parse_error": meta.get("parse_error"),
            "targets": table,
            "scripts": sorted(p.name for p in REPO.glob("*.sh")),
            "note": "Build installs to /opt/devkitpro; only an explicit "
                    "devkitpro_build call starts it."}


def env() -> dict:
    """Installed compiler/binutils versions, if the toolchains exist."""
    table, _meta = _targets()
    out = {"install_root": str(INSTALL_ROOT), "toolchains": {}}
    for name, facts in table.items():
        d = INSTALL_ROOT / name / "bin"
        entry = {"bin": str(d)}
        for exe in (f"{facts['target']}-gcc", f"{facts['target']}-ld"):
            p = d / exe
            entry[exe] = None
            if p.is_file():
                try:
                    entry[exe] = subprocess.run(
                        [str(p), "--version"], capture_output=True, text=True,
                        timeout=10).stdout.splitlines()[0]
                except Exception:  # noqa: BLE001
                    entry[exe] = "present (version read failed)"
            if p.is_file():
                try:
                    entry[f"{exe}:machine"] = subprocess.run(
                        [str(p), "-dumpmachine"], capture_output=True, text=True,
                        timeout=10).stdout.strip() or None
                except Exception:  # noqa: BLE001
                    entry[f"{exe}:machine"] = None
        out["toolchains"][name] = entry
    return out


def plan(target: str, srcdir: str | None = None, skip_crtls: bool = False) -> dict:
    """Everything a build of `target` will fetch, patch and run, before it starts."""
    facts = _target(target)
    source = _source_dir(srcdir)
    archives = _archive_list(facts, skip_crtls)
    for entry in archives:
        local = source / entry["name"]
        entry["present"] = local.is_file()
        entry["bytes"] = local.stat().st_size if local.is_file() else None
    patches = _patches(facts)
    return {
        "target": target,
        "package": facts["package"],
        "prefix": str(INSTALL_ROOT / target),
        "source_dir": str(source),
        "fetch_command": _which_first(*COMMANDS["fetch"]),
        "archives": archives,
        "missing_archives": [e["name"] for e in archives if not e["present"]],
        "patches": patches,
        "missing_patches": [p["patch"] for p in patches
                            if p["patch"] and not p["present"]],
        "stages": [s["stage"] for s in _stages(facts, skip_crtls)],
        "workdir": str(_workdir(facts)),
        "env": {"DEVKITPRO": str(INSTALL_ROOT),
                facts["toolchain"]: str(INSTALL_ROOT / target)},
        "note": ("missing patches are not fatal: extract_and_patch only patches when "
                 "the patch file exists"),
    }


def progress(target: str, skip_crtls: bool = False, crossbuild: str | None = None) -> dict:
    """Which stage a build reached, from the stamps the scripts leave behind."""
    facts = _target(target)
    workdir = _workdir(facts, crossbuild)
    stages = _stages(facts, skip_crtls, prereqs=(workdir / f"gcc-{facts['gcc']}"
                                                 / "downloaded_prereqs").is_file(),
                     crossbuild=crossbuild)
    rows = []
    for entry in stages:
        stamp = entry.get("stamp")
        exists = None
        if stamp:
            p = Path(stamp)
            p = p if p.is_absolute() else workdir / p
            exists = p.exists()
        rows.append({**entry, "done": exists, "present": exists})
    done = [r for r in rows if r["done"]]
    todo = [r for r in rows if r["done"] is not True]
    running = _lock_alive()
    return {
        "target": target,
        "workdir": str(workdir),
        "workdir_present": workdir.is_dir(),
        "stages": rows,
        "done": len(done),
        "total": len(rows),
        "stopped_at": done[-1]["stage"] if done else None,
        "next": todo[0]["stage"] if todo else None,
        "running": bool(running and running.get("target") == target),
        "last": _read_json(LAST),
        "note": ("'done' is a stamp written after success; a stage that failed is the "
                 "one after 'stopped_at'. run devkitpro_logs for the reason."),
    }


def logs(lines: int = 20, name: str | None = None) -> dict:
    """Build logs under scratch/tmp, newest first, with an optional tail of one."""
    if name:
        if (not name.startswith("devkitpro_") or not name.endswith(".log")
                or "/" in name or "\\" in name or name != Path(name).name):
            raise ValueError(f"not a devkitpro build log: {name!r}")
        path = LOG_DIR / name
        if not path.is_file():
            raise ValueError(f"unknown log {name!r} in {LOG_DIR.relative_to(paths.ROOT)}")
        return {"name": name, "path": str(path.relative_to(paths.ROOT)),
                "bytes": path.stat().st_size,
                "mtime": path.stat().st_mtime,
                "tail": _log_tail(path, lines)}
    files = sorted(LOG_DIR.glob("devkitpro_*.log"),
                   key=lambda p: p.stat().st_mtime, reverse=True) if LOG_DIR.is_dir() else []
    rows = []
    for p in files:
        match = re.match(r"devkitpro_([A-Za-z0-9]+)_", p.name)
        rows.append({"name": p.name, "bytes": p.stat().st_size,
                     "mtime": p.stat().st_mtime,
                     "target": match.group(1) if match else None})
    return {"dir": str(LOG_DIR.relative_to(paths.ROOT)), "logs": rows,
            "latest": ({"name": files[0].name, "tail": _log_tail(files[0], lines)}
                       if files else None)}


def doctor() -> dict:
    """Host readiness: commands, headers, disk, /opt/devkitpro, pacman overlap."""
    table, meta = _targets()
    checks: list[dict] = []

    def add(name: str, ok: bool, detail=None, required: bool = True) -> None:
        checks.append({"check": name, "ok": bool(ok), "required": required,
                       "detail": detail})

    commands = {}
    for label, names in COMMANDS.items():
        found = _which_first(*names)
        commands[label] = found
        add(f"command:{label}", bool(found), found or f"none of {', '.join(names)}")
    add("repo:build-devkit.sh", (REPO / "build-devkit.sh").is_file(),
        str((REPO / "build-devkit.sh").relative_to(paths.ROOT)))
    add("repo:parsed version table", meta.get("source") == "scripts",
        meta.get("parse_error") or meta.get("source"), required=False)
    add("repo:running build", not _lock_alive(), "a build is already running",
        required=False)

    cc = _which_first("gcc", "cc")
    add("command:cc", bool(cc), cc or "no host C compiler for the header probes")
    if cc:
        for label, candidates, required in HEADERS:
            ok, used = _probe_header(cc, candidates)
            add(f"header:{label}", ok, used or f"none of {', '.join(candidates)}",
                required=required)
    pkgconfig = _which_first("pkg-config")
    add("command:pkg-config", bool(pkgconfig), pkgconfig or "pkg-config missing",
        required=False)

    # The space that matters is the filesystem INSTALL_ROOT will land on, so measure the
    # nearest existing ancestor. `/` is not that filesystem on an ostree/composefs host
    # (it reported 44 MB) and would refuse every build for the wrong reason.
    ancestor = INSTALL_ROOT
    while not ancestor.exists() and ancestor != ancestor.parent:
        ancestor = ancestor.parent
    usage = shutil.disk_usage(ancestor)
    free_gib = usage.free / (1024 ** 3)
    add("disk:free>=20GiB", free_gib >= 20, f"{free_gib:.1f} GiB free on {ancestor}",
        required=True)

    writable = os.access(ancestor, os.W_OK)
    add("install:root writable", writable,
        f"{INSTALL_ROOT} writable" if writable else
        f"{ancestor} is not writable; a source build installs into {INSTALL_ROOT}")

    pacman_dir = INSTALL_ROOT / "pacman"
    add("install:pacman overlap", not pacman_dir.exists(),
        "no /opt/devkitpro/pacman database; nothing to overwrite" if not pacman_dir.exists()
        else "/opt/devkitpro was installed by pacman: a source build overwrites it",
        required=False)

    missing = [c["check"] for c in checks if c["required"] and not c["ok"]]
    return {
        "ok": not missing,
        "missing": missing,
        "checks": checks,
        "commands": commands,
        "install_root": str(INSTALL_ROOT),
        "targets": sorted(table),
        "note": ("required checks are the ones a build cannot survive; advisory ones "
                 "(pacman overlap, parse warnings) are reported but do not block"),
    }


def verify(target: str) -> dict:
    """Acceptance for an installed toolchain: tool presence, versions, libs, a compile."""
    facts = _target(target)
    prefix = INSTALL_ROOT / target
    bindir = prefix / "bin"
    triple = facts["target"]
    checks: list[dict] = []

    def add(name: str, ok: bool, detail=None, required: bool = True) -> None:
        checks.append({"check": name, "ok": bool(ok), "required": required,
                       "detail": detail})

    tools = ("gcc", "g++", "ld", "as", "ar", "nm", "objcopy", "ranlib", "strip")
    versions: dict = {}
    for tool in tools:
        path = bindir / f"{triple}-{tool}"
        add(f"tool:{tool}", path.is_file(), str(path))
        if path.is_file() and tool in ("gcc", "ld"):
            try:
                out = subprocess.run([str(path), "--version"], capture_output=True,
                                     text=True, timeout=15).stdout.splitlines()
                versions[tool] = out[0] if out else None
            except Exception as exc:  # noqa: BLE001
                versions[tool] = f"version read failed: {type(exc).__name__}"

    gcc = bindir / f"{triple}-gcc"
    if gcc.is_file():
        for flag, key in (("-dumpmachine", "machine"), ("-dumpfullversion", "version")):
            try:
                out = subprocess.run([str(gcc), flag], capture_output=True, text=True,
                                     timeout=15).stdout.strip()
            except Exception:  # noqa: BLE001
                out = ""
            if not out and key == "version":
                try:
                    out = subprocess.run([str(gcc), "-dumpversion"], capture_output=True,
                                         text=True, timeout=15).stdout.strip()
                except Exception:  # noqa: BLE001
                    out = ""
            versions[key] = out or None
        add("gcc:machine", versions.get("machine") == triple,
            f"{versions.get('machine')!r} (want {triple!r})")
        add("gcc:version", versions.get("version") == facts["gcc"],
            f"{versions.get('version')!r} (want {facts['gcc']!r})")
        try:
            multilib = subprocess.run([str(gcc), "-print-multi-lib"], capture_output=True,
                                      text=True, timeout=15).stdout.splitlines()
        except Exception:  # noqa: BLE001
            multilib = []
        versions["multilib"] = multilib

    add("lib:libgcc.a",
        (prefix / "lib" / "gcc" / triple / facts["gcc"] / "libgcc.a").is_file(),
        str(prefix / "lib" / "gcc" / triple / facts["gcc"] / "libgcc.a"))
    headers = (prefix / triple / "include" / "stdio.h")
    add("headers:newlib stdio.h", headers.is_file(), str(headers),
        required=facts["package"] != 1)
    if facts["package"] == 1:
        specs = sorted((prefix / "lib" / "gcc" / triple / facts["gcc"]).glob("*.specs"))
        add("rules:specs", bool(specs), ", ".join(p.name for p in specs) or "no *.specs")

    if gcc.is_file():
        probe = _compile_probe(gcc, triple)
        add("compile:trivial object", probe["ok"], probe["detail"])
    else:
        add("compile:trivial object", False, f"{gcc} is not installed")

    missing = [c["check"] for c in checks if c["required"] and not c["ok"]]
    return {"target": target, "prefix": str(prefix), "ok": not missing,
            "missing": missing, "checks": checks, "versions": versions,
            "note": ("a compile probe proves the driver, headers and linker scripts "
                     "agree; it does not prove the binaries match a released toolchain")}


def _compile_probe(gcc: Path, triple: str) -> dict:
    import tempfile

    try:
        LOG_DIR.mkdir(parents=True, exist_ok=True)
        with tempfile.TemporaryDirectory(dir=str(LOG_DIR)) as tmp:
            src = Path(tmp) / "probe.c"
            obj = Path(tmp) / "probe.o"
            src.write_text("int sfa_probe(int x) { return x + 1; }\n")
            proc = subprocess.run([str(gcc), "-O2", "-c", str(src), "-o", str(obj)],
                                  capture_output=True, text=True, timeout=120)
            ok = proc.returncode == 0 and obj.is_file() and obj.stat().st_size > 0
            detail = (f"bytes={obj.stat().st_size}" if ok else
                      (proc.stderr.strip().splitlines() or ["compile failed"])[-1])
            return {"ok": ok, "detail": detail}
    except Exception as exc:  # noqa: BLE001
        return {"ok": False, "detail": f"{type(exc).__name__}: {exc}"}


def _probe_header(cc: str, candidates: tuple[str, ...]) -> tuple[bool, str | None]:
    for header in candidates:
        try:
            proc = subprocess.run([cc, "-x", "c", "-fsyntax-only", "-"],
                                  input=f"#include <{header}>\n", text=True,
                                  capture_output=True, timeout=30)
        except Exception:  # noqa: BLE001
            continue
        if proc.returncode == 0:
            return True, header
    return False, None


# ------------------------------------------------------------------ configure
def _config_text(target: str | None, jobs: int, automated: bool, skip_crtls: bool,
                 srcdir: str | None, prereqs: bool, crossbuild: str | None = None,
                 no_strip: bool = False) -> str:
    table, _meta = _targets()
    package = table[target]["package"] if target else 0
    lines = ["#!/bin/sh",
             f"BUILD_DKPRO_PACKAGE={package}",
             f"BUILD_DKPRO_AUTOMATED={1 if automated else 0}",
             f"export MAKEFLAGS=\"${{MAKEFLAGS}} -j{max(1, int(jobs))}\""]
    if skip_crtls:
        lines.append("BUILD_DKPRO_SKIP_CRTLS=1")
    if srcdir:
        lines.append(f"BUILD_DKPRO_SRCDIR={_sh_quote(str(srcdir))}")
    if prereqs:
        lines.append("GCC_DOWNLOAD_PREREQS=1")
    if crossbuild:
        lines.append(f"CROSSBUILD={_sh_quote(crossbuild)}")
    if no_strip:
        lines.append("BUILD_DKPRO_NO_STRIP_BINARIES=1")
    return "\n".join(lines) + "\n"


def _jobs(jobs: int | None) -> tuple[int, int | None]:
    """(jobs, capped_to): the host CPU count by default, never more than 2x it."""
    cpu = _cpu_count()
    cap = max(1, cpu * 2)
    wanted = int(jobs or 0)
    if wanted <= 0:
        return cpu, None
    if wanted > cap:
        return cap, cap
    return wanted, None


def _source_dir(srcdir: str | None) -> Path:
    if not srcdir:
        return REPO
    path = paths.input_path(srcdir)
    if not path.is_dir():
        raise ValueError(f"source dir does not exist or is not a directory: {path}")
    return path


def _write_config(text: str, overwrite: bool) -> dict:
    path = REPO / "config.sh"
    existing = path.read_text() if path.is_file() else None
    if existing is not None and existing != text and not overwrite:
        raise ValueError(
            "config.sh exists with different content; pass overwrite_config=true to "
            "replace it (the current file is kept as config.sh.<stamp>.bak)")
    backup = None
    if existing is not None and existing != text:
        backup_path = REPO / f"config.sh.{time.strftime('%Y%m%d_%H%M%S')}.bak"
        backup_path.write_text(existing)
        backup = str(backup_path.relative_to(paths.ROOT))
    path.write_text(text)
    return {"path": str(path.relative_to(paths.ROOT)), "backup": backup}


def configure(target: str | None = None, jobs: int = 0, automated: bool = True,
              skip_crtls: bool = False, srcdir: str | None = None,
              prereqs: bool = False, crossbuild: str | None = None,
              no_strip: bool = False, overwrite_config: bool = False,
              dry_run: bool = False) -> dict:
    """Write the buildscripts' own config.sh, or return it without writing."""
    table, meta = _targets()
    if target and target not in table:
        raise ValueError(f"unknown target {target!r}; choose {', '.join(sorted(table))}"
                         + (f" ({meta.get('parse_error')})" if meta.get("parse_error")
                            else ""))
    if crossbuild and not re.fullmatch(r"[A-Za-z0-9._-]+", crossbuild):
        raise ValueError(f"crossbuild must be a plain tool prefix: {crossbuild!r}")
    if crossbuild and target != "devkitPPC":
        raise ValueError("CROSSBUILD is only meaningful for devkitPPC's mingw builds")
    source = _source_dir(srcdir) if srcdir else None
    resolved_jobs, capped = _jobs(jobs)
    text = _config_text(target, resolved_jobs, automated, skip_crtls,
                        str(source) if source else None, prereqs, crossbuild, no_strip)
    out = {"target": target, "config": text, "written": False,
           "jobs": resolved_jobs, "jobs_capped": capped,
           "path": str((REPO / "config.sh").relative_to(paths.ROOT))}
    if dry_run:
        return out
    out.update(_write_config(text, overwrite_config))
    out["written"] = True
    return out


# ------------------------------------------------------------------ mutable tools
def _preflight(include_install: bool) -> list[str]:
    """Reasons a build cannot finish, checked before anything is written or started."""
    problems = []
    if not (REPO / "build-devkit.sh").is_file():
        problems.append(f"vendored buildscripts missing at {REPO}")
    for label, names in COMMANDS.items():
        if not _which_first(*names):
            problems.append(f"{label}: none of {', '.join(names)} on PATH")
    if include_install:
        ancestor = INSTALL_ROOT
        while not ancestor.exists() and ancestor != ancestor.parent:
            ancestor = ancestor.parent
        if not os.access(ancestor, os.W_OK):
            problems.append(f"install root not writable: {ancestor} (need root or a "
                            f"writable /opt to create {INSTALL_ROOT})")
    return problems


def build(target: str, jobs: int | None = None, automated: bool = True,
          skip_crtls: bool = False, srcdir: str | None = None,
          prereqs: bool = False, crossbuild: str | None = None,
          no_strip: bool = False, timeout_s: float = 0.0,
          dry_run: bool = False) -> dict:
    """Start one devkitPro toolchain build job, or return the command with dry_run."""
    facts = _target(target)
    running = _lock_alive()
    if running:
        return {"error": "a devkitPro build is already running", "running": running}
    if not automated:
        raise ValueError(
            "automated=false would block a detached build on `read` for the install "
            "confirmation, forever; run it in a terminal instead (this tool only starts "
            "unattended builds)")
    source = _source_dir(srcdir) if srcdir else None
    problems = _preflight(include_install=not dry_run)
    if problems and not dry_run:
        raise ValueError("preflight failed: " + "; ".join(problems))
    resolved_jobs, capped = _jobs(jobs)
    cfg = configure(target=target, jobs=resolved_jobs, automated=automated,
                    skip_crtls=skip_crtls, srcdir=str(source) if source else None,
                    prereqs=prereqs, crossbuild=crossbuild, no_strip=no_strip,
                    overwrite_config=True, dry_run=dry_run)
    stamp = time.strftime("%Y%m%d_%H%M%S")
    log = LOG_DIR / f"devkitpro_{target}_{stamp}.log"
    log.parent.mkdir(parents=True, exist_ok=True)
    exitfile = STATE_DIR / f"exit_{target}_{stamp}.txt"
    cmd = ["bash", str(LAUNCHER), str(REPO), str(exitfile)]
    if timeout_s:
        if timeout_s < 60:
            raise ValueError("timeout_s must be at least 60 seconds (or 0 for no limit)")
        cmd = ["timeout", "-k", "60", str(int(timeout_s))] + cmd
    if dry_run:
        return {"dry_run": True, "ready": not problems, "problems": problems,
                "target": target, "cmd": cmd, "cwd": str(REPO),
                "jobs": resolved_jobs, "jobs_capped": capped,
                "config": cfg["config"], "log": str(log.relative_to(paths.ROOT)),
                "install_root": str(INSTALL_ROOT), "workdir": str(_workdir(facts))}
    _ensure_launcher()
    LOCK.parent.mkdir(parents=True, exist_ok=True)
    STATE_DIR.mkdir(parents=True, exist_ok=True)
    with open(log, "ab") as sink:
        sink.write((f"# devkitpro build {target} jobs={resolved_jobs} "
                    f"started={time.ctime()}\n").encode())
        proc = subprocess.Popen(cmd, cwd=str(REPO), stdout=sink,
                                stderr=subprocess.STDOUT, start_new_session=True)
    state = {"pid": proc.pid, "target": target, "log": str(log.relative_to(paths.ROOT)),
             "started": time.time(), "jobs": resolved_jobs, "cmd": cmd,
             "exitfile": str(exitfile), "timeout_s": timeout_s,
             "config": cfg["path"], "config_backup": cfg.get("backup")}
    _write_json(LOCK, state)
    return {"job": state, "pid": proc.pid, "log": state["log"],
            "note": "poll with devkitpro_build_status; installs to /opt/devkitpro"}


def _ensure_launcher() -> Path:
    """A tiny shell wrapper so a detached build writes its own exit code.

    Popen can only reap a child it still owns; this server may restart during a six-hour
    build, so the exit status has to live in a file next to the pid, not in memory.
    """
    STATE_DIR.mkdir(parents=True, exist_ok=True)
    text = (
        "#!/bin/bash\n"
        "# written by tools/mcp/handlers/devkitpro.py; do not edit\n"
        'cd "$1" || exit 1\n'
        "bash ./build-devkit.sh\n"
        "code=$?\n"
        'printf "%s\\n" "$code" > "$2"\n'
        'exit "$code"\n'
    )
    if not LAUNCHER.is_file() or LAUNCHER.read_text() != text:
        LAUNCHER.write_text(text)
        LAUNCHER.chmod(0o755)
    return LAUNCHER


def build_status(lines: int = 30) -> dict:
    """State of the current build job, or the last one's outcome, plus a log tail."""
    state = _lock_alive()
    if state:
        log = paths.ROOT / state.get("log", "")
        return {"running": True, **state, "log_tail": _log_tail(log, lines)}
    last = _read_json(LAST)
    if not last:
        return {"running": False}
    log = paths.ROOT / last.get("log", "")
    return {"running": False, "last": last, "log_tail": _log_tail(log, lines)}


def cancel(confirm: str = "", kill_after_s: float = 10.0) -> dict:
    """Stop the running build's whole process group after checking the pid is ours."""
    if confirm != "CANCEL_DEVKITPRO":
        raise ValueError("cancel needs confirm='CANCEL_DEVKITPRO'")
    state = _lock_alive()
    if not state:
        raise ValueError("no devkitpro build is running")
    pid = int(state.get("pid") or 0)
    if pid <= 1:
        raise ValueError(f"refusing to signal pid {pid}")
    cmdline = ""
    try:
        cmdline = Path(f"/proc/{pid}/cmdline").read_bytes().replace(b"\0", b" ").decode(
            errors="replace")
    except OSError:
        cmdline = ""
    if not re.search(r"devkitpro|build-devkit|launch-build", cmdline):
        raise ValueError(f"pid {pid} does not look like this build; not signalling it: "
                         f"{cmdline[:120]!r}")
    try:
        os.killpg(pid, signal.SIGTERM)
    except ProcessLookupError:
        pass
    deadline = time.monotonic() + max(1.0, min(float(kill_after_s), 60.0))
    while time.monotonic() < deadline and _pid_alive(pid):
        time.sleep(0.2)
    killed = False
    if _pid_alive(pid):
        try:
            os.killpg(pid, signal.SIGKILL)
            killed = True
        except ProcessLookupError:
            pass
    _lock_alive()  # record the terminal state while the log still exists
    last = _read_json(LAST) or state
    log = paths.ROOT / state.get("log", "")
    return {"cancelled": pid, "killed": killed,
            "target": state.get("target"), "log": state.get("log"),
            "verdict": last.get("verdict"),
            "log_tail": _log_tail(log, 20)}


def fetch(target: str, srcdir: str | None = None, skip_crtls: bool = False,
          confirm: str = "", dry_run: bool = False) -> dict:
    """Download the archives a build of `target` needs into its source dir."""
    facts = _target(target)
    source = _source_dir(srcdir)
    archives = _archive_list(facts, skip_crtls)
    missing = [e for e in archives if not (source / e["name"]).is_file()]
    if dry_run:
        return {"dry_run": True, "source_dir": str(source),
                "would_download": [e["name"] for e in missing],
                "present": [e["name"] for e in archives if e not in missing],
                "urls": [e["url"] for e in missing]}
    if confirm != "FETCH_DEVKITPRO":
        raise ValueError("fetch needs confirm='FETCH_DEVKITPRO' (or dry_run=true to "
                         "only list the downloads)")
    if not missing:
        return {"source_dir": str(source), "downloaded": [], "present":
                [e["name"] for e in archives], "note": "every archive is already there"}
    running = _fetch_state_alive()
    if running:
        raise ValueError(f"another fetch is running (pid {running.get('pid')}) into "
                         f"{running.get('source_dir')}")
    fetch_cmd = _which_first(*COMMANDS["fetch"])
    if not fetch_cmd:
        raise ValueError("no wget or curl on PATH")
    tool = Path(fetch_cmd).name
    _write_json(FETCH_LOCK, {"pid": os.getpid(), "source_dir": str(source),
                             "started": time.time(), "archives":
                             [e["name"] for e in missing]})
    downloaded, failed = [], []
    try:
        for entry in missing:
            path = source / entry["name"]
            if tool == "curl":
                cmd = [fetch_cmd, "-f", "-L", "-C", "-", "-o", str(path), entry["url"]]
            else:
                cmd = [fetch_cmd, "-c", "-U", "dkp-buildscript", "-O",
                       str(path), entry["url"]]
            proc = subprocess.run(cmd, cwd=str(source), capture_output=True, text=True)
            if proc.returncode == 0 and path.is_file() and path.stat().st_size > 0:
                downloaded.append({"name": entry["name"],
                                   "bytes": path.stat().st_size})
            else:
                failed.append({"name": entry["name"], "url": entry["url"],
                               "exit": proc.returncode,
                               "detail": (proc.stderr or proc.stdout).strip()[-400:]})
    finally:
        FETCH_LOCK.unlink(missing_ok=True)
    return {"source_dir": str(source), "downloaded": downloaded, "failed": failed,
            "ok": not failed,
            "note": ("re-run to resume incomplete downloads; wget/curl both continue "
                     "an existing file")}


def clean(confirm: str = "", dry_run: bool = False) -> dict:
    """Remove only the buildscripts' extracted/patched sources and build dirs."""
    if confirm != "CLEAN_DEVKITPRO":
        raise ValueError("clean needs confirm='CLEAN_DEVKITPRO'")
    if _lock_alive():
        raise ValueError("refusing to clean while a build is running")
    patterns = ["binutils-*", "gcc-*", "newlib-*", "mn10200",
                "dkarm-*", "dkppc-*", "dka64-*",
                "devkitarm-*", "devkitppc-*", "devkita64-*",
                "*.tar.*", "extracted-*", "patched-*",
                "configured-*", "built-*", "installed-*"]
    # build-devkit.sh keeps its work in `.devkitARM/.devkitPPC/.devkitA64` (plus a
    # CROSSBUILD suffix). The old glob list missed those, so `clean` reported success
    # while leaving every build tree and patch stamp in place.
    for package in ("devkitARM", "devkitPPC", "devkitA64"):
        patterns += [f".{package}", f".{package}-*"]
    victims: list[Path] = []
    for pattern in patterns:
        victims.extend(p for p in REPO.glob(pattern) if p.name != ".git")
    seen: set[Path] = set()
    unique = []
    for p in victims:
        if p not in seen:
            seen.add(p)
            unique.append(p)
    names = [str(p.relative_to(REPO)) for p in unique]
    if not dry_run:
        for p in unique:
            if p.is_dir() and not p.is_symlink():
                shutil.rmtree(p, ignore_errors=True)
            else:
                p.unlink(missing_ok=True)
    return {"removed": names if not dry_run else [], "would_remove": names,
            "dry_run": dry_run,
            "note": ("archives in a BUILD_DKPRO_SRCDIR outside the repo are not "
                     "touched; /opt/devkitpro is never touched")}
