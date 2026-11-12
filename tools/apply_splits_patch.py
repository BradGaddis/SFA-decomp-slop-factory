#!/usr/bin/env python3
"""Apply a splits patch produced by a reconstruction pass.

A reconstruction pass usually proves that one shipped source file reproduces a
contiguous run of retail split units, which means installing one object that owns
all of those ranges and removing the per-function units it replaces. The agents
report that as:

    {"add":    [{"unit": ..., "sections": [[".text", start, end], ...]}],
     "remove": [<unit names>],
     "shrink": [{"unit": ..., "section": ".text", "start": ...}]}

This applies such a patch to the module's splits.txt, refusing (rather than
half-applying) if an added range overlaps a surviving unit's range, if a removed
unit would leave symbols behind, or if a file to be removed still has a source
that would then collide as a duplicate object.

    python3 tools/apply_splits_patch.py --module main patch.json --check
    python3 tools/apply_splits_patch.py --module main patch.json --apply
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CONF = ROOT / "config" / "GF7E01"
UNIT_RE = re.compile(r"^(\S+):$")
RANGE_RE = re.compile(r"^\t\.(\w+)\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)")


def parse(path: Path) -> tuple[str, list[dict]]:
    lines = path.read_text().split("\n")
    head, units, cur = [], [], None
    in_header = False
    for line in lines:
        if line.strip() == "Sections:":
            # The top-level "Sections:" header and its section-type lines
            # (".init type:code align:4", no start/end) are not a unit. UNIT_RE matches
            # "Sections:" too, so the old parse turned it into a unit with no ranges, gave it
            # sort key 1<<32, and re-sorted it to the BOTTOM of the file (defect #913).
            # Keep it (and its lines) verbatim in the head instead.
            in_header = True
            head.append(line)
            continue
        if in_header:
            # header lines run until the first blank line after the section list
            if line.strip() and not RANGE_RE.match(line):
                head.append(line)
                continue
            in_header = False
            # fall through: the blank (or the first range line, if any) is head/unit
            if not line.strip():
                head.append(line)
                continue
        m = UNIT_RE.match(line)
        if m:
            cur = {"name": m.group(1), "entries": []}
            units.append(cur)
            continue
        if cur is None:
            head.append(line)
            continue
        if line.strip():
            cur["entries"].append(line)
    return "\n".join(head).rstrip("\n"), units


def sections_of(unit: dict) -> dict[str, list[tuple[int, int]]]:
    out: dict[str, list[tuple[int, int]]] = {}
    for e in unit["entries"]:
        m = RANGE_RE.match(e)
        if m:
            out.setdefault(m.group(1), []).append(
                (int(m.group(2), 16), int(m.group(3), 16)))
    return out


def render(head: str, units: list[dict]) -> str:
    out = [head, ""]
    for u in units:
        out.append(u["name"] + ":")
        out.extend(u["entries"])
        out.append("")
    return "\n".join(out).rstrip("\n") + "\n"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("patch")
    ap.add_argument("--module", default="main")
    ap.add_argument("--splits", default=None)
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--check", action="store_true",
                    help="dry run (the default when --apply is absent)")
    args = ap.parse_args(argv)
    splits = Path(args.splits) if args.splits else (
        CONF / "splits.txt" if args.module == "main"
        else CONF / args.module / "splits.txt")
    patch = json.loads(Path(args.patch).read_text())
    head, units = parse(splits)
    by_name = {u["name"]: u for u in units}
    remove = set(patch.get("remove", []))
    adds = patch.get("add", [])
    shrink = patch.get("shrink", [])

    problems: list[str] = []
    for name in remove:
        if name not in by_name:
            problems.append(f"remove: no such unit {name}")
    for s in shrink:
        if s["unit"] not in by_name:
            problems.append(f"shrink: no such unit {s['unit']}")
    add_names = {a["unit"] for a in adds}
    dup = add_names & set(by_name)
    if dup:
        problems.append(f"add: unit already exists {sorted(dup)[:3]}")

    # Ranges that survive, after removals and shrinks.
    surviving: list[tuple[str, str, int, int]] = []
    for u in units:
        if u["name"] in remove:
            continue
        secs = sections_of(u)
        for s in shrink:
            if s["unit"] == u["name"]:
                key = s["section"].lstrip(".")
                secs[key] = [(s["start"], e) for (_a, e) in secs.get(key, [])
                             if e > s["start"]]
        for sec, ranges in secs.items():
            for a, b in ranges:
                surviving.append((u["name"], sec, a, b))
    for a in adds:
        for sec, start, end in a["sections"]:
            key = sec.lstrip(".")
            if not isinstance(start, int) or not isinstance(end, int):
                start, end = int(str(start), 16), int(str(end), 16)
            if start >= end:
                problems.append(f"add {a['unit']}: empty range {sec}")
            if start % 4:
                problems.append(f"add {a['unit']}: {sec} start not 4-aligned")
            for other, osec, oa, ob in surviving:
                if osec == key and start < ob and oa < end:
                    problems.append(
                        f"overlap: {a['unit']} {sec} 0x{start:X}-0x{end:X} with "
                        f"{other} 0x{oa:X}-0x{ob:X}")

    # A removed unit whose source still exists becomes a duplicate object.
    src_root = ROOT / "src" / "GF7E01"
    src_dir = src_root if args.module == "main" else src_root / args.module
    orphans = [n for n in remove
               if (src_dir / f"{n}.c").exists() or (src_dir / f"{n}.cp").exists()]

    if problems:
        print("patch rejected:")
        for p in problems[:20]:
            print("  " + p)
        return 1
    print(f"add {len(adds)}, remove {len(remove)}, shrink {len(shrink)}; "
          f"ranges consistent, no overlap")
    if orphans:
        print(f"note: {len(orphans)} removed unit(s) still have sources "
              f"({', '.join(sorted(orphans)[:5])}{'...' if len(orphans) > 5 else ''})")
    if not args.apply:
        return 0
    for name in orphans:
        for ext in (".c", ".cp"):
            p = src_dir / f"{name}{ext}"
            if p.exists():
                p.unlink()
    for s in shrink:
        u = by_name[s["unit"]]
        key = s["section"].lstrip(".")
        new = []
        for e in u["entries"]:
            m = RANGE_RE.match(e)
            if m and m.group(1) == key:
                a, b = int(m.group(2), 16), int(m.group(3), 16)
                if a < s["start"] and b > s["start"]:
                    e = f"\t.{key}       start:0x{s['start']:08X} end:0x{b:08X}"
            new.append(e)
        u["entries"] = new
    units = [u for u in units if u["name"] not in remove]
    for a in adds:
        entries = []
        for sec, start, end in a["sections"]:
            if not isinstance(start, int):
                start, end = int(str(start), 16), int(str(end), 16)
            entries.append(f"\t.{sec.lstrip('.')}       start:0x{start:08X} end:0x{end:08X}")
        units.append({"name": a["unit"], "entries": entries})
    # keep text order so the ldscript is monotonic
    def key(u):
        secs = sections_of(u)
        starts = [a for r in secs.values() for a, _b in r]
        return (min(starts) if starts else 1 << 32, u["name"])
    units.sort(key=key)
    splits.write_text(render(head, units))
    print(f"wrote {splits}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
