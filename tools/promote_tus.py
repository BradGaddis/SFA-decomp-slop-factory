#!/usr/bin/env python3
"""Promote text-exact units to C/C++ sources, keeping only those that link.

A unit can be byte-exact in `.text` and still fail the per-unit scorer because
its compiler-generated literal pool uses local symbol names (`@9`) where the
retail split object uses addresses. In the real link those resolve to the same
bytes, so the authoritative test is the shipped hash.

The tool promotes candidates one at a time and keeps a unit only if all 23
hashes still verify afterwards. A rejected unit is removed immediately, so the
tree is always in a linkable state.

    python3 tools/promote_tus.py --module main --limit 200
    python3 tools/promote_tus.py --module main --min-pct 100 --dry-run
"""
from __future__ import annotations

import argparse
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import sweep_par as S  # noqa: E402
from db import connect, init  # noqa: E402

DTK = ROOT / "build" / "tools" / "bin" / "dtk"
SRCROOT = ROOT / "src" / "GF7E01"


def run(cmd: list[str]) -> subprocess.CompletedProcess:
    return subprocess.run(cmd, cwd=str(ROOT), capture_output=True, text=True)


_DEF_CACHE: dict[str, set[str]] = {}
_REF_CACHE: dict[str, set[str]] = {}


def _readelf(args: list[str], obj: Path) -> str:
    return subprocess.run([str(ROOT / "build" / "tools" / "binutils" /
                               "powerpc-eabi-readelf"), *args, str(obj)],
                          capture_output=True, text=True).stdout


def defined_symbols(obj: Path) -> set[str]:
    key = str(obj)
    if key in _DEF_CACHE:
        return _DEF_CACHE[key]
    out = set()
    for line in _readelf(["-sW"], obj).splitlines():
        parts = line.split()
        if len(parts) < 8 or not parts[0].endswith(":"):
            continue
        name, ndx = parts[7], parts[6]
        if ndx == "UND" or name.startswith("@"):
            continue
        if parts[3] in ("FUNC", "OBJECT"):
            out.add(name)
    _DEF_CACHE[key] = out
    return out


def referenced_symbols(obj: Path) -> set[str]:
    key = str(obj)
    if key in _REF_CACHE:
        return _REF_CACHE[key]
    out = set()
    for line in _readelf(["-rW"], obj).splitlines():
        parts = line.split()
        if len(parts) >= 5 and parts[0].startswith("0"):
            out.add(parts[4])
    _REF_CACHE[key] = out
    return out


def is_closed(module: str, unit: str) -> bool:
    """True when no other retail object references a symbol this unit defines."""
    import match as M
    paths = M.unit_paths(module, unit)
    retail = paths["retail"]
    if not retail.is_file():
        return False
    mine = defined_symbols(retail)
    if not mine:
        return True
    base = retail.parent
    for other in base.glob("*.o"):
        if other == retail:
            continue
        if mine & referenced_symbols(other):
            return False
    return True


def link_ok() -> bool:
    for cmd in ([sys.executable, "configure.py"], ["ninja"]):
        if run(cmd).returncode != 0:
            return False
    return run([str(DTK), "shasum", "-q", "-c", "config/GF7E01/build.sha1"]).returncode == 0


def install(module: str, unit: str, cpath: Path) -> Path:
    dest = SRCROOT if module == "main" else SRCROOT / module
    dest.mkdir(parents=True, exist_ok=True)
    suffix = ".cp" if cpath.suffix.lower() in (".cp", ".cpp") else ".c"
    target = dest / f"{unit}{suffix}"
    shutil.copyfile(cpath, target)
    return target


def uninstall(module: str, unit: str) -> None:
    for suffix in (".c", ".cp"):
        p = (SRCROOT if module == "main" else SRCROOT / module) / f"{unit}{suffix}"
        if p.is_file():
            p.unlink()


def promote_batch(module: str, units: list[str]) -> list[str]:
    """Install a batch, then bisect only if the link fails.

    Link checks dominate the cost of promotion. A batch whose objects are all
    section-exact almost always links, so one check covers the whole batch and
    the recursive split only runs when something is actually wrong.
    """
    cache: dict[str, Path] = {}
    for unit in units:
        r = S.work((module, unit, "GC/2.6"))
        if r.get("stage") or r.get("pct") != 100.0:
            continue
        if r["sections"].get(".text") != "ok" or not r.get("promotable", False):
            continue
        cache[unit] = Path(r["cpath"])
        install(module, unit, cache[unit])

    def solve(subset: list[str]) -> list[str]:
        if not subset:
            return []
        if link_ok():
            return subset
        if len(subset) == 1:
            uninstall(module, subset[0])
            return []
        mid = len(subset) // 2
        first, second = subset[:mid], subset[mid:]
        for unit in second:
            uninstall(module, unit)
        keep = solve(first)
        for unit in second:
            if unit in cache:
                install(module, unit, cache[unit])
            else:
                uninstall(module, unit)
        second = [u for u in second if u in cache]
        return keep + solve(second)

    return solve(list(cache))


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="main")
    ap.add_argument("--limit", type=int, default=200)
    ap.add_argument("--min-pct", type=float, default=100.0)
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--batch", action="store_true",
                    help="install candidates together and bisect on failure")
    ap.add_argument("--ignore-closed", action="store_true",
                    help="skip the closedness pre-filter; the link test is authoritative")
    args = ap.parse_args(argv)

    conn = connect()
    init(conn)
    rows = conn.execute(
        "SELECT name FROM unit WHERE module=? AND status!='matched' "
        "AND match_pct>=? ORDER BY text_size ASC LIMIT ?",
        (args.module, args.min_pct, args.limit),
    ).fetchall()
    print(f"{len(rows)} text-exact candidates", flush=True)
    if args.dry_run:
        return 0

    if args.batch:
        units = [r["name"] for r in rows]
        kept_units = promote_batch(args.module, units)
        for unit in kept_units:
            conn.execute(
                "UPDATE unit SET status='matched', match_pct=100, c_path=? "
                "WHERE module=? AND name=?",
                (None, args.module, unit))
        conn.commit()
        run([sys.executable, "configure.py"])
        run(["ninja"])
        print(f"kept {len(kept_units)} of {len(units)} candidates")
        return 0

    kept = 0
    tried = 0
    for row in rows:
        unit = row["name"]
        tried += 1
        if not args.ignore_closed and not is_closed(args.module, unit):
            continue
        r = S.work((args.module, unit, "GC/2.6"))
        if r.get("stage") or r.get("pct") != 100.0:
            continue
        if r["sections"].get(".text") != "ok" or not r.get("promotable", False):
            continue
        target = install(args.module, unit, Path(r["cpath"]))
        if link_ok():
            kept += 1
            conn.execute(
                "UPDATE unit SET status='matched', match_pct=100, c_path=? "
                "WHERE module=? AND name=?",
                (str(target.relative_to(ROOT)), args.module, unit))
            conn.commit()
        else:
            uninstall(args.module, unit)
        if tried % 20 == 0:
            print(f"[{tried}/{len(rows)}] kept={kept}", flush=True)
    run([sys.executable, "configure.py"])
    run(["ninja"])
    print(f"kept {kept} of {tried} tried")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
