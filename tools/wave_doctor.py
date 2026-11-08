#!/usr/bin/env python3
"""One preflight for the whole install pipeline.

WHY THIS EXISTS
---------------
Five separate defects each cost a full drain cycle this session, and every one of them was
found only after a lane had done real work:

  1. a MATCHED unit whose source no longer reproduced its object   (blocked every module)
  2. a missing retail obj/<unit>.o                                 (bodies could not install)
  3. a manifest whose flags were split from `-pragma "cats off"`   ("does not compile")
  4. a post chain that aborted, leaving retail's object to be relinked (false SAFE)
  5. staged config left dirty, which the drain then reverted       (recipe lost)

Each now has its own check. This runs all of them in ONE command, with a named finding per
failure, so a wave learns at the start whether the tree can accept work at all.

    python3 tools/wave_doctor.py             # report, exit 1 on any finding
    python3 tools/wave_doctor.py --fix       # also archive stale pending manifests
    python3 tools/wave_doctor.py --json
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
VERSION = "GF7E01"
QUEUE = ROOT / "build" / "scratch" / "queue"
CONF = ROOT / "config" / VERSION


def _run(cmd: list[str]) -> subprocess.CompletedProcess:
    return subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)


def check_build() -> list[dict]:
    out = []
    proc = _run([sys.executable, "tools/build_check.py", "--quiet"])
    if proc.returncode != 0:
        detail = _run([sys.executable, "tools/build_check.py"]).stdout.strip()
        out.append({"check": "build", "level": "fail",
                    "detail": detail or "a matched unit is dirty"})
    return out


def check_retail_objects() -> list[dict]:
    out = []
    proc = _run([sys.executable, "tools/gen_retail_obj.py", "--all-missing", "--check"])
    if proc.returncode != 0:
        out.append({"check": "retail-objects", "level": "fail",
                    "detail": (proc.stdout or proc.stderr).strip()[:800]})
    return out


def check_gate() -> list[dict]:
    out = []
    dtk = ROOT / "build" / "tools" / "bin" / "dtk"
    if not dtk.is_file():
        return [{"check": "gate", "level": "warn", "detail": "dtk not built"}]
    proc = _run([str(dtk), "shasum", "-q", "-c", f"config/{VERSION}/build.sha1"])
    if proc.returncode != 0:
        out.append({"check": "gate", "level": "fail",
                    "detail": (proc.stdout + proc.stderr).strip()[-800:]})
    return out


def check_config_drift() -> list[dict]:
    """Uncommitted recipe maps are reverted by the next drain, losing a registration."""
    files = ["config/GF7E01/unit_mw.json", "config/GF7E01/unit_flags.json",
             "config/GF7E01/unit_post.json", "config/GF7E01/extab_rename.json"]
    proc = _run(["git", "diff", "--name-only", "--", *files])
    dirty = [line for line in (proc.stdout or "").splitlines() if line.strip()]
    if dirty:
        # A lane's probe registration is expected to be uncommitted; the drain reverts it and
        # the install re-writes it from the manifest. Only a registration the manifest does
        # NOT carry is lost - so this is a warning with the keys, not a blocker.
        keys = []
        for f in dirty:
            try:
                import json as _json  # noqa: PLC0415
                now = _json.loads((ROOT / f).read_text())
                old = subprocess.run(["git", "show", f"HEAD:{f}"], cwd=ROOT,
                                     capture_output=True, text=True).stdout
                before = _json.loads(old) if old.strip() else {}
                keys += [k for k in now if now.get(k) != before.get(k)]
            except Exception:  # noqa: BLE001
                pass
        return [{"check": "config-drift", "level": "warn",
                 "detail": f"uncommitted recipe maps ({', '.join(dirty)}); the drain reverts "
                           f"them - entries: {', '.join(sorted(set(keys))[:8]) or 'unknown'}"}]
    return []


def _pending() -> list[Path]:
    return sorted(QUEUE.glob("pending/*.json")) if (QUEUE / "pending").is_dir() else []


def check_pending(fix: bool = False) -> list[dict]:
    out: list[dict] = []
    for path in _pending():
        try:
            rows = json.loads(path.read_text())
        except (OSError, ValueError) as exc:
            out.append({"check": "pending", "level": "fail",
                        "detail": f"{path.name}: unreadable ({exc})"})
            continue
        stale = [r for r in rows if not Path(r.get("src") or "").is_file()]
        if stale:
            out.append({"check": "pending", "level": "fail",
                        "detail": f"{path.name}: {len(stale)} entr(ies) with a missing "
                                  f"source: {', '.join(r.get('unit','?') for r in stale[:4])}"})
        # flags that will be split into a bare on/off token by install_units.normalize_flags
        for r in rows:
            flags = [str(f) for f in (r.get("flags") or [])]
            # A pragma value is ONE argument (`cats off`). A bare pragma NAME followed by
            # on/off is the split form: MWCC reads the `off` as an input file.
            split = any(a in ("cats", "warn_notinlined", "opt_lifetimes", "opt_propagation")
                        and b in ("on", "off")
                        for a, b in zip(flags, flags[1:]))
            if split:
                out.append({"check": "pending", "level": "fail",
                            "detail": f"{path.name}: {r.get('unit')} has a split -pragma "
                                      f"value; re-glue it to one argument ('cats off')"})
        age_h = (time.time() - path.stat().st_mtime) / 3600
        if age_h > 24:
            out.append({"check": "pending", "level": "warn",
                        "detail": f"{path.name}: {age_h:.0f}h old - probably stale"})
            if fix:
                dest = QUEUE / "hold" / "stale"
                dest.mkdir(parents=True, exist_ok=True)
                path.rename(dest / path.name)
                out[-1]["detail"] += " (archived)"
    return out


def check_claims(fix: bool = False) -> list[dict]:
    """Lease verdicts: expired leases are free, idle ones are about to be."""
    db = ROOT / "scratch" / "data" / "project.db"
    if not db.is_file():
        return []
    import sqlite3  # noqa: PLC0415
    con = sqlite3.connect(db, timeout=60)
    try:
        rows = con.execute(
            "SELECT unit, lane, expires_at, beat, fence FROM lane_claim").fetchall()
    finally:
        con.close()
    now = time.time()
    expired = [r for r in rows if now >= (r[2] or 0)]
    idle = [r for r in rows if now < (r[2] or 0) and now - (r[3] or 0) > 15 * 60]
    out = []
    if expired or idle:
        if fix and expired:
            sys.path.insert(0, str(ROOT / "tools" / "mcp"))
            import handlers.protofast as PF  # noqa: PLC0415
            reaped = PF.lane_reap()
            out.append({"check": "claims", "level": "warn",
                        "detail": f"reaped {reaped['count']} expired lease(s): "
                                  + ", ".join(reaped["released"][:5])})
        else:
            out.append({"check": "claims", "level": "warn",
                        "detail": f"{len(expired)} expired / {len(idle)} idle lease(s): "
                                  + ", ".join(f"{u} ({l})" for u, l, _e, _b, _f in
                                              (expired + idle)[:5])})
    return out


def _busy() -> bool:
    """A drain or a link in flight rewrites main.dol and the recipe maps while we look.

    Scan /proc rather than `pgrep -f`: pgrep matches the SHELL whose command line contains
    the pattern, so running the doctor from a shell that mentions "integrate.py --drain"
    reported a busy tree forever. Only a python process actually running it counts.
    """
    if (QUEUE / "drain.lock").is_file():
        return True
    for entry in Path("/proc").iterdir():
        if not entry.name.isdigit():
            continue
        try:
            argv = (entry / "cmdline").read_bytes().split(b"\0")
        except OSError:
            continue
        args = [a.decode(errors="replace") for a in argv if a]
        if not args:
            continue
        head = args[0].rsplit("/", 1)[-1]
        if not head.startswith("python"):
            continue
        if any("integrate.py" in a for a in args) and any("--drain" in a for a in args):
            return True
    return False


def run(fix: bool = False) -> dict:
    checks = []
    busy = _busy()
    if busy:
        checks.append({"check": "busy", "level": "warn",
                       "detail": "a drain is running: build/gate checks skipped (they read a "
                                 "tree that is mid-write and would report a false FAILED)"})
    chain = ([check_build, check_gate] if not busy
             else []) + [check_retail_objects, check_config_drift,
                         lambda: check_claims(fix), lambda: check_pending(fix)]
    for fn in chain:
        try:
            checks += fn()
        except Exception as exc:  # noqa: BLE001 - a broken check is a finding, not a crash
            checks.append({"check": fn.__name__, "level": "warn",
                           "detail": f"check failed: {exc}"})
    fails = [c for c in checks if c["level"] == "fail"]
    return {"ok": not fails, "findings": checks,
            "pending": [p.name for p in _pending()]}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--fix", action="store_true")
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)
    r = run(a.fix)
    if a.json:
        print(json.dumps(r, indent=1))
    else:
        print(f"wave_doctor: {'OK' if r['ok'] else 'BLOCKED'} "
              f"({len(r['findings'])} finding(s), {len(r['pending'])} pending)")
        for c in r["findings"]:
            print(f"  [{c['level']}] {c['check']}: {c['detail']}")
    return 0 if r["ok"] else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
