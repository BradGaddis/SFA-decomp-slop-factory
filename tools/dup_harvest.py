#!/usr/bin/env python3
"""Close unmatched units whose retail bytes already exist in the tree.

A decompilation accumulates exact duplicates: SDK routines copied into several RELs, one
library compiled three times (mbg0/mbg1/mbg2), and functions emitted twice inside the same
image. Whenever an unmatched unit's `.text` is byte-identical to a unit that already has a
source, that source closes it once the defined symbol (and any differing relocation target)
is renamed.

This finds those groups, generates the renamed sources, compiles and scores them, and writes
a manifest of the ones that are actually exact. It is cheap enough to run after every wave,
and its yield grows as the matched set grows.

    python3 tools/dup_harvest.py --check
    python3 tools/dup_harvest.py --write
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import sqlite3
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "build" / "scratch" / "dup"
NM = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"
COMPILERS = ["GC/1.0", "GC/1.1p1", "GC/1.2.5n", "GC/1.3", "GC/1.3.2", "GC/2.6", "GC/3.0a3"]


def defined_symbol(obj: Path) -> str:
    if not obj.is_file():
        return ""
    out = subprocess.run([str(NM), "--defined-only", str(obj)],
                         capture_output=True, text=True).stdout
    for line in out.splitlines():
        p = line.split()
        if len(p) >= 3 and p[1] in ("T", "W"):
            return p[2]
    return ""


def src_of(module: str, unit: str) -> Path | None:
    root = ROOT / "src" / "GF7E01"
    d = root if module == "main" else root / module
    for ext in (".c", ".cp"):
        p = d / f"{unit}{ext}"
        if p.is_file():
            return p
    return None


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--manifest", default=str(OUT / "manifest.json"))
    args = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    units = conn.execute("SELECT module, name FROM unit WHERE text_size > 0").fetchall()
    groups: dict[tuple[str, int], list[tuple[str, str]]] = defaultdict(list)
    for module, name in units:
        obj = M.unit_paths(module, name)["retail"]
        if not obj.is_file():
            continue
        data = M.section_bytes(obj).get(".text", b"")
        if data:
            groups[(hashlib.md5(data).hexdigest(), len(data))].append((module, name))
    candidates = 0
    wins: list[dict] = []
    OUT.mkdir(parents=True, exist_ok=True)
    for _key, members in groups.items():
        donors = [(m, u) for m, u in members if src_of(m, u)]
        targets = [(m, u) for m, u in members if not src_of(m, u)]
        if not donors or not targets:
            continue
        dm, du = donors[0]
        donor_src = src_of(dm, du)
        donor_sym = defined_symbol(M.unit_paths(dm, du)["retail"])
        if donor_src is None or not donor_sym:
            continue
        text = donor_src.read_text()
        for tm, tu in targets:
            candidates += 1
            if args.check:
                continue
            tgt_sym = defined_symbol(M.unit_paths(tm, tu)["retail"])
            if not tgt_sym:
                continue
            body = re.sub(r"\b%s\b" % re.escape(donor_sym), tgt_sym, text)
            src = OUT / f"{tm}__{tu}{donor_src.suffix}"
            src.write_text(body)
            obj = OUT / f"{tm}__{tu}.o"
            hit = None
            for comp in COMPILERS:
                for flags in (["-O4,p"], ["-O3,p"], ["-O4,p", "-sdata", "0"]):
                    if not M.build(src, obj, comp, flags)[0]:
                        continue
                    retail = M.unit_paths(tm, tu)["retail"]
                    for tool in ("jumptable_sym.py", "pool_sym.py"):
                        t = ROOT / "tools" / tool
                        if t.is_file():
                            subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                                           capture_output=True, check=False)
                    r = M.score(tm, tu, obj)
                    if (r.get("pct") == 100.0 and r.get("reloc_equal")
                            and not r.get("extra_sections")):
                        hit = {"unit": f"{tm}:{tu}" if tm != "main" else tu,
                               "src": str(src), "compiler": comp, "flags": flags}
                        break
                if hit:
                    break
            if hit:
                wins.append(hit)
                print(f"  hit {hit['unit']} from {dm}:{du}")
    # The mbg band: a group can have NO matched donor and still be the cheapest work on the
    # board - every member is open and their retail .text is BYTE-IDENTICAL, so one authored
    # body closes the whole group by symbol rename. dup_harvest could not see that case (it
    # requires a donor with a source), which is why 39 KB of mbg0/mbg1/mbg2 sat unattacked.
    open_groups: list[dict] = []
    for _key, members in groups.items():
        if len(members) < 2:
            continue
        if any(src_of(m, u) for m, u in members):
            continue
        open_groups.append({
            "units": [f"{m}:{u}" if m != "main" else u for m, u in members],
            "text_bytes": _key[1],
            "total_bytes": _key[1] * len(members),
            "why": ("no member has a source: author ONE body for the first unit, then rename "
                    "the defined symbol (and any module-prefixed references) for the rest"),
        })
    open_groups.sort(key=lambda g: -g["total_bytes"])
    if open_groups:
        print(f"{len(open_groups)} group(s) of OPEN units with byte-identical retail .text "
              f"({sum(g['total_bytes'] for g in open_groups)} bytes total) - one body each")
        for g in open_groups[:12]:
            print(f"  {g['total_bytes']:>7} B  {', '.join(g['units'])}")
    if args.check:
        print(f"{candidates} unmatched units sit in a group with a matched donor")
        return 0
    Path(args.manifest).parent.mkdir(parents=True, exist_ok=True)
    Path(args.manifest).write_text(json.dumps(wins, indent=1) + "\n")
    print(f"{len(wins)} exact of {candidates} candidates -> {args.manifest}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
