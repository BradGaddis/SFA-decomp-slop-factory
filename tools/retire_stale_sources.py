#!/usr/bin/env python3
"""Retire sources that no longer replace a unit in the current split.

`configure.py` builds one object per *split unit* (build/GF7E01/config.json, which dtk
regenerates from splits.txt). A source whose stem is not a unit is not compiled and is not
linked: the retail object for that address range is the dtk split assembly, which is exact
by construction. Such a source still makes the tree dishonest, because `tools/audit_tree.py`
scores it against a retail object that may be a leftover from an earlier split.

Two ways a source goes stale:

  * a unit was renamed to the symbol that starts it (`fn_8013ED84` -> `DVDCancelAsync`,
    `tools/sync_split_names.py`), and the renamed source was written separately;
  * a joined translation unit (`tu_vi`, `tu_exi`) was cut into per-function units, and the
    whole-TU source can no longer be compiled into any single unit.

Neither can be repaired by editing the source: the unit it would install into does not
exist. Retire the file and record a finding naming the unit that now covers its address
range, so the reconstruction is not forgotten.

    python3 tools/retire_stale_sources.py --dry-run
    python3 tools/retire_stale_sources.py --apply
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "src" / "GF7E01"
CONF = ROOT / "config" / "GF7E01"
DB = ROOT / "scratch" / "data" / "project.db"
ASM = ROOT / "build" / "GF7E01" / "asm"
NINJA = ROOT / "build.ninja"


def unit_names() -> tuple[set[str], dict[str, set[str]]]:
    cfg = json.loads((ROOT / "build" / "GF7E01" / "config.json").read_text())
    main = {u["name"] for u in cfg["units"]}
    mods = {m["name"]: {u["name"] for u in m["units"]} for m in cfg.get("modules", [])}
    return main, mods


def text_range(path: Path) -> tuple[int, int] | None:
    if not path.is_file():
        return None
    head = path.read_text(errors="replace")[:600]
    m = re.search(r"# 0x([0-9A-Fa-f]+)\.\.0x([0-9A-Fa-f]+)", head)
    return (int(m.group(1), 16), int(m.group(2), 16)) if m else None


def retire_named(keys: list[str], reason: str, apply: bool) -> int:
    """Retire specific units whose source cannot be made faithful to retail."""
    if not reason:
        sys.exit("retire_stale_sources: --units needs --reason")
    built = NINJA.read_text(errors="replace") if NINJA.is_file() else ""
    conn = sqlite3.connect(DB) if DB.is_file() else None
    for key in keys:
        mod, _, unit = key.strip().partition(":")
        if not unit:
            sys.exit(f"retire_stale_sources: {key}: expected module:unit")
        d = SRC if mod == "main" else SRC / mod
        cands = [p for p in (d / f"{unit}.c", d / f"{unit}.cp") if p.is_file()]
        if not cands:
            print(f"retire_stale_sources: {key}: no source")
            continue
        src = cands[0]
        rel = f"src/GF7E01/{src.name}" if mod == "main" else f"src/GF7E01/{mod}/{src.name}"
        if rel not in built:
            sys.exit(f"retire_stale_sources: {key}: not in build.ninja - re-run configure first")
        print(f"{'RETIRE' if apply else 'would retire'} {key} ({src.name})")
        if apply:
            src.unlink()
            if conn is not None:
                conn.execute(
                    "UPDATE unit SET status='asm', c_path=NULL, match_pct=0 "
                    "WHERE module=? AND name=?", (mod, unit))
                conn.execute(
                    "INSERT INTO finding(ts,topic,claim,evidence,confidence) VALUES (?,?,?,?,?)",
                    (time.time(), "source-retired",
                     f"{key}: the reconstruction was retired; the unit reverts to its dtk "
                     f"split object. Reason: {reason}",
                     f"src/GF7E01/{rel} deleted; dtk split object "
                     f"build/GF7E01/{'' if mod == 'main' else mod + '/'}obj/{unit}.o is exact "
                     f"by construction and is what the link already uses.",
                     "measured"))
    if conn is not None:
        conn.commit()
        conn.close()
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--units", default="",
                    help="comma-separated module:unit list to retire even though the unit "
                         "exists (the reconstruction cannot be made faithful)")
    ap.add_argument("--reason", default="")
    args = ap.parse_args(argv)
    if not (args.apply or args.dry_run):
        sys.exit("usage: retire_stale_sources.py --dry-run|--apply [--units m:u,...]")

    if args.units:
        return retire_named(args.units.split(","), args.reason, args.apply)

    main_units, mod_units = unit_names()

    def split_sources(files: list[Path]) -> tuple[list[Path], list[Path]]:
        """(one source per unit, stale .cp duplicates of a .c beside it)."""
        have = {f.stem for f in files if f.suffix == ".c"}
        keep = [f for f in files if f.suffix == ".c" or f.stem not in have]
        dups = [f for f in files if f.suffix == ".cp" and f.stem in have]
        return keep, dups

    stale: list[tuple[str, Path]] = []
    keep, dups = split_sources(sorted(SRC.glob("*.c")) + sorted(SRC.glob("*.cp")))
    stale += [("main", f) for f in dups]
    for f in keep:
        if f.stem not in main_units:
            stale.append(("main", f))
    for d in sorted(p for p in SRC.iterdir() if p.is_dir()):
        if d.name not in mod_units:
            continue
        keep, dups = split_sources(sorted(d.glob("*.c")) + sorted(d.glob("*.cp")))
        stale += [(d.name, f) for f in dups]
        for f in keep:
            if f.stem not in mod_units[d.name]:
                stale.append((d.name, f))
    if not stale:
        print("retire_stale_sources: no stale sources")
        return 0

    # Fail loudly if a source we are about to retire is actually part of the build graph.
    ninja = NINJA.read_text(errors="replace") if NINJA.is_file() else ""
    built = [(mod, f) for mod, f in stale
             if f"src/GF7E01/{f.name}" in ninja or
             (mod != "main" and f"src/GF7E01/{mod}/{f.name}" in ninja)]
    if built:
        for mod, f in built:
            print(f"retire_stale_sources: {mod}:{f.stem} is referenced by build.ninja - "
                  f"refusing to retire a built source")
        return 1

    # Name the unit that now covers each retired source's address range, for the finding.
    ranges: dict[tuple[int, int], str] = {}
    for asm in ASM.glob("*.s"):
        r = text_range(asm)
        if r:
            ranges.setdefault(r, asm.stem)

    conn = sqlite3.connect(DB) if DB.is_file() else None
    retired = 0
    for mod, f in stale:
        r = text_range(ASM / f"{f.stem}.s") if mod == "main" else None
        cover = ranges.get(r) if r else None
        where = (f"now covered by split unit {cover}" if cover
                 else "its address range is covered by the module's split units")
        print(f"{'RETIRE' if args.apply else 'would retire'} {mod}:{f.stem} ({where})")
        if args.apply:
            f.unlink()
        if conn is not None:
            # The unit table still claimed the retired source matched; the unit is now the
            # dtk split object again.
            conn.execute(
                "UPDATE unit SET status='asm', c_path=NULL, match_pct=0 "
                "WHERE module=? AND name=? AND c_path IS NOT NULL",
                (mod, f.stem))
            conn.execute(
                "INSERT INTO finding(ts,topic,claim,evidence,confidence) VALUES (?,?,?,?,?)",
                (time.time(), "stale-source-retired",
                 f"{mod}:{f.stem} was retired: the source replaced no unit in the current "
                 f"split, so it was never compiled or linked and the audit scored it against "
                 f"a leftover retail object.",
                 f"{where}; the dtk split object for that range is byte-exact by construction. "
                 f"To reinstall the reconstruction, re-add the unit to splits.txt under the "
                 f"source's stem and re-split, or split the source to the current unit names.",
                 "measured"),
            )
        retired += 1
    if conn is not None:
        conn.commit()
        conn.close()
    print(f"retire_stale_sources: {'retired' if args.apply else 'would retire'} {retired} "
          f"source(s); findings recorded" if args.apply
          else f"retire_stale_sources: {retired} stale source(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
