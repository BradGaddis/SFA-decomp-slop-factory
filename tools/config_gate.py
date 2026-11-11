#!/usr/bin/env python3
"""Fail early when a STAGED unit has no build configuration.

Why this exists
---------------
A verified body can pass every object-level check and still be impossible to
install. `configure.py` resolves each unit against the object list generated
from the splits; when the lookup misses it prints

    Missing configuration for fn_801A48D4

and *silently skips* the object. The install then fails much later as

    skipped main:fn_801A48D4: breaks the build

which reads like a bad body and costs a full rebuild to discover.

The line is NOT by itself a defect. `discover_main_units()` keys every object
from the sources present in `src/<ver>/`, so configure prints it for every
unit that has no source checked out - the whole unmatched queue (966 of 1646
open units on 2026-11-11, which is the queue, not a broken split class).
Reporting those told the next lane that a unit could never install when in
fact nothing had been staged yet (lane260 #793).

The real breaker is narrower: a unit whose source EXISTS and still does not
resolve. That is almost always a source staged where the build does not read
it - `src/<ver>/main/<stem>.c` for a MAIN unit. `discover_main_units()` globs
top-level `src/<ver>/*.c` plus subdirectories that own a
`config/<ver>/<sub>/splits.txt`; there is no `main` splits directory, so that
path is never globbed and the unit can never install.

So the verdict is: skip set ∩ staged sources. A unit with no source is left
alone, a correctly staged unit is checked, and a mis-staged one is named with
the directory the build actually reads.

Usage:
    python3 tools/config_gate.py --units main:fn_801A48D4 mbg0:fn_19_1088
    python3 tools/config_gate.py --manifest path/to/manifest.json
    python3 tools/config_gate.py --queue
    python3 tools/config_gate.py --refresh     # ignore the cache
Exit 1 with the offending units listed when any lacks configuration.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
VERSION = "GF7E01"
CACHE = ROOT / "scratch" / "data" / "config_gate.json"
SPLITS = [ROOT / "config" / "GF7E01" / "splits.txt"]
SPLITS += sorted((ROOT / "config" / "GF7E01").glob("*/splits.txt"))
MISSING_RE = re.compile(r"^Missing configuration for (.+?)\s*$", re.MULTILINE)


def _stamp() -> float:
    """Newest mtime among the split files, configure.py and the whole source tree.

    The source tree matters as much as the splits: configure's skip set is exactly "units with
    no source under src/<ver>", so staging or unstaging a body must invalidate the cache. A
    stamp over the splits alone served a stale verdict for a mis-staged unit and reported the
    tree as clean (lane264).
    """
    paths = SPLITS + [ROOT / "configure.py", ROOT / "tools" / "project.py",
                      ROOT / "tools" / "config_gate.py"]
    newest = max((p.stat().st_mtime for p in paths if p.is_file()), default=0.0)
    src = ROOT / "src" / VERSION
    if src.is_dir():
        for dirpath, dirnames, filenames in os.walk(src):
            for name in dirnames + filenames:
                try:
                    newest = max(newest, os.stat(os.path.join(dirpath, name)).st_mtime)
                except OSError:
                    continue
    return newest


def parse_skips(out: str) -> set[str]:
    """Unit names in a configure transcript.

    Kept separate from the subprocess call so a regression check can prove the parse without
    paying for a configure run - the regex was missing re.MULTILINE for months and matched
    NOTHING, so the gate certified every tree as clean (lane264).
    """
    return {m.group(1) for m in MISSING_RE.finditer(out) if m.group(1)}


def unconfigured(refresh: bool = False) -> set[str] | None:
    """Bare unit names configure skips, or None when configure cannot run."""
    stamp = _stamp()
    if not refresh and CACHE.is_file():
        try:
            data = json.loads(CACHE.read_text())
            if abs(float(data.get("stamp", -1)) - stamp) < 1e-6:
                return set(data.get("units", []))
        except (OSError, ValueError):
            pass

    try:
        proc = subprocess.run(
            [sys.executable, "configure.py"], cwd=ROOT,
            capture_output=True, text=True, timeout=900)
    except (OSError, subprocess.SubprocessError) as exc:  # noqa: BLE001
        print(f"config gate: configure did not run: {exc}", file=sys.stderr)
        return None
    # configure exits non-zero for other reasons too; the parse is what matters.
    out = (proc.stdout or "") + "\n" + (proc.stderr or "")
    names = sorted(parse_skips(out))
    if not names and proc.returncode != 0:
        print("config gate: configure failed without a Missing-configuration "
              "line; refusing to certify the tree", file=sys.stderr)
        return None
    try:
        CACHE.parent.mkdir(parents=True, exist_ok=True)
        CACHE.write_text(json.dumps({"stamp": stamp, "units": names}) + "\n")
    except OSError:
        pass
    return set(names)


def split_unit(spec: str) -> tuple[str, str]:
    module, sep, name = spec.rpartition(":")
    return (module or "main", name)


SRC_ROOT = ROOT / "src" / VERSION
SOURCE_SUFFIXES = (".c", ".cp", ".cpp", ".cc", ".cxx", ".c++")


def expected_dir(module: str) -> Path:
    """The ONE directory `discover_main_units()` reads this module's sources from."""
    root = Path(SRC_ROOT)
    if module in ("", "main"):
        return root
    return root / module


_SOURCES: dict[str, list[Path]] | None = None


def staged_sources(refresh: bool = False) -> dict[str, list[Path]]:
    """Every source under src/<ver>, keyed by stem. Cached; cheap after the first call."""
    global _SOURCES
    if _SOURCES is not None and not refresh:
        return _SOURCES
    out: dict[str, list[Path]] = {}
    root = Path(SRC_ROOT)
    if root.is_dir():
        for p in root.rglob("*"):
            if p.is_file() and p.suffix.lower() in SOURCE_SUFFIXES:
                out.setdefault(p.stem, []).append(p)
    _SOURCES = out
    return out


def staged_stems() -> set[str]:
    """Stems that have a source somewhere under src/<version>/."""
    return set(staged_sources())


def _rel(p: Path) -> str:
    """Path relative to the repo when it is inside it (a probe dir is not)."""
    try:
        return str(p.relative_to(ROOT))
    except ValueError:
        return str(p)


def reason(module: str, stem: str, paths: list[Path] | None = None,
           skipped: set[str] | None = None) -> str | None:
    """Why a unit cannot install, or None when it is not a configuration problem.

    Three states are distinct and only the last two are defects:
      * no source under src/<ver>      -> the unmatched queue; configure's Missing line is normal
      * skipped is given and excludes it -> configure resolved it; not a problem at all
      * source exists but configure still skips it -> a genuine breaker, and the reason names
        whether the source sits where the build reads it or in a directory it never globs.
    """
    if skipped is not None and stem not in skipped:
        return None
    paths = staged_sources().get(stem, []) if paths is None else paths
    if not paths:
        return None
    want = expected_dir(module)
    here = sorted(p for p in paths if p.parent.resolve() == want.resolve())
    rel = ", ".join(_rel(p) for p in sorted(paths))
    if here:
        return (f"source is staged where the build reads it ({rel}) but the unit still has "
                f"no object: build/{VERSION}/config.json has no unit named {stem} for "
                f"module '{module}' (stale unit row or split drift)")
    if module in ("", "main"):
        return (f"source staged at {rel} - a MAIN unit must be at src/{VERSION}/{stem}.c; "
                f"there is no config/{VERSION}/main/splits.txt, so discover_main_units() "
                f"never globs src/{VERSION}/main/ and this unit can never install")
    return (f"source staged at {rel} but {module} units are read from "
            f"{_rel(want)}/; move it there or the unit can never install")


def missing(units, refresh: bool = False) -> list[dict] | None:
    """Units whose STAGED source configure still skips. None when the check could not run.

    A unit with no source is not reported: nothing can be built yet and that is the queue, not a
    configuration defect.
    """
    bad = unconfigured(refresh=refresh)
    if bad is None:
        return None
    srcs = staged_sources(refresh=refresh)
    out: list[dict] = []
    for spec in units:
        pair = spec if isinstance(spec, tuple) else split_unit(spec)
        module, name = pair
        if name not in bad:
            continue
        why = reason(module, name, srcs.get(name), skipped=bad)
        if why is None:
            continue
        out.append({"unit": f"{module}:{name}", "module": module,
                    "name": name, "reason": why,
                    "staged": [_rel(p) for p in srcs.get(name, [])],
                    "expected": _rel(expected_dir(module))})
    return out


def _queue_units() -> list[str]:
    import sqlite3

    conn = sqlite3.connect(f"file:{ROOT / 'scratch/data/project.db'}?mode=ro",
                           uri=True)
    try:
        return [f"{m}:{n}" for m, n in
                conn.execute("SELECT module, unit FROM queue")]
    finally:
        conn.close()


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", nargs="+", default=[])
    ap.add_argument("--manifest", type=Path)
    ap.add_argument("--queue", action="store_true")
    ap.add_argument("--refresh", action="store_true")
    args = ap.parse_args(argv)

    specs = list(args.units)
    if args.manifest:
        for e in json.loads(args.manifest.read_text()):
            unit = e.get("unit") or ""
            specs.append(unit if ":" in unit else
                         f"{e.get('module', 'main')}:{unit}")
    if args.queue:
        specs.extend(_queue_units())
    if not specs:
        ap.error("nothing to check: pass --units, --manifest or --queue")

    bad = missing(specs, refresh=args.refresh)
    if bad is None:
        print("config gate: configure unavailable; units unverified",
              file=sys.stderr)
        return 2
    if bad:
        print(f"config gate: {len(bad)} of {len(set(specs))} unit(s) have a staged source "
              f"that configure still skips:", file=sys.stderr)
        for row in bad[:40]:
            print(f"  {row['unit']}: {row['reason']}", file=sys.stderr)
        if len(bad) > 40:
            print(f"  (+{len(bad) - 40} more)", file=sys.stderr)
        print("  these objects are skipped by configure.py, so a body for them cannot "
              "install and the drain would report 'breaks the build'.", file=sys.stderr)
        return 1
    print(f"config gate: {len(set(specs))} unit(s) checked; every staged source resolves "
          f"(unstaged units are the queue, not a defect)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
