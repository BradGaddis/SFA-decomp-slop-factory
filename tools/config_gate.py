#!/usr/bin/env python3
"""Fail early when a unit has no build configuration.

Why this exists
---------------
A verified body can pass every object-level check and still be impossible to
install. `configure.py` resolves each unit against the object list generated
from the splits; when the lookup misses it prints

    Missing configuration for fn_801A48D4

and *silently skips* the object. The install then fails much later as

    skipped main:fn_801A48D4: breaks the build

which reads like a bad body and costs a full rebuild to discover. One drain
log carried 172 such units; a full configure run on this tree reports 1,786 -
63% of the open queue.

Nothing on disk can be trusted to predict the lookup: the split contains the
unit (`config/GF7E01/splits.txt:24:auto_fn_800110F0_text:`) and
`build/GF7E01/config.json` contains it too, yet `config.objects()` does not
key it. The only authority is configure itself, so this gate runs it and
parses its output, caching the verdict against the mtime of every split file
so the check is cheap after the first call.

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
CACHE = ROOT / "scratch" / "data" / "config_gate.json"
SPLITS = [ROOT / "config" / "GF7E01" / "splits.txt"]
SPLITS += sorted((ROOT / "config" / "GF7E01").glob("*/splits.txt"))
MISSING_RE = re.compile(r"^Missing configuration for (.+?)\s*$")


def _stamp() -> float:
    """Newest mtime among the split files and configure.py itself."""
    paths = SPLITS + [ROOT / "configure.py", ROOT / "tools" / "project.py"]
    return max((p.stat().st_mtime for p in paths if p.is_file()), default=0.0)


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
    names = sorted({m.group(1) for m in MISSING_RE.finditer(out) if m.group(1)})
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


def missing(units, refresh: bool = False) -> list[tuple[str, str]] | None:
    """Units configure will skip. None when the check could not run."""
    bad = unconfigured(refresh=refresh)
    if bad is None:
        return None
    out: list[tuple[str, str]] = []
    for spec in units:
        pair = spec if isinstance(spec, tuple) else split_unit(spec)
        if pair[1] in bad:
            out.append(pair)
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
        print(f"config gate: {len(bad)} of {len(set(specs))} unit(s) have no "
              f"build configuration:", file=sys.stderr)
        for module, name in bad[:40]:
            print(f"  {module}:{name}", file=sys.stderr)
        if len(bad) > 40:
            print(f"  (+{len(bad) - 40} more)", file=sys.stderr)
        print("  configure.py skips these objects; a body for them cannot "
              "install and the drain would report 'breaks the build'.",
              file=sys.stderr)
        return 1
    print(f"config gate: all {len(set(specs))} unit(s) configured")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
