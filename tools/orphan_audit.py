#!/usr/bin/env python3
"""Map stale split asm/obj pairs onto the units that own their address range today.

A `configure.py` run never deletes the split artefacts of units a later
`splits.txt` stopped defining, so `build/<ver>/asm` and `build/<ver>/obj` keep
asm/object pairs for names that no longer exist (`tu_dvd`, `auto_03_8012D438_text`,
`GXInit`, ...). Those leftovers are a trap in both directions:

* A candidate source written against the OLD unit name can never score, because
  `prior_harvest` keys bodies by the CURRENT unit name — the body is invisible
  even though its bytes are exactly the retail bytes of a live unit.
* A leftover object can be scored and "prove" a body is exact while it is not the
  image's bytes at all (an Oct-31 split of a different layout). Scoring it is
  meaningless.

This tool answers the only question that matters by ADDRESS, not by name: for
every orphan (asm + retail obj, stem absent from the current `config.json`), which
current unit(s) cover its section ranges, is the orphan object the same bytes as
that unit's retail object, and what is that unit's install status? `--alias`
turns the answer into a directory of `<current_unit>.c` copies, which
`prior_harvest --roots` can score as if the body had always been named correctly.

    python3 tools/orphan_audit.py --json /var/tmp/w/orphans.json
    python3 tools/orphan_audit.py --alias /var/tmp/w/alias --reach /var/tmp/w/reach.json
"""
from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

BUILD = ROOT / "build" / "GF7E01"
DB = ROOT / "scratch" / "data" / "project.db"
SCHEMA = """
create table if not exists orphan_split (
  module text, stem text, lo int, hi int, text_size int, obj text,
  mapped text, map_kind text, bytes_equal int, cur_status text, ts real,
  primary key (module, stem));
"""
TXT = re.compile(r"# (\.\w+):0x[0-9A-Fa-f]+ \| 0x([0-9A-Fa-f]+) \| size: 0x([0-9A-Fa-f]+)")
HEAD = re.compile(r"# 0x([0-9A-Fa-f]+)\.\.0x([0-9A-Fa-f]+) \| size: 0x([0-9A-Fa-f]+)")


def current_units() -> dict[str, set[str]]:
    cfg = json.loads((BUILD / "config.json").read_text())
    out = {"main": {u["name"] for u in cfg["units"]}}
    for m in cfg["modules"]:
        out[m["name"]] = {u["name"] for u in m["units"]}
    return out


def asm_dir(module: str) -> Path:
    return BUILD / "asm" if module == "main" else BUILD / module / "asm"


def obj_dir(module: str) -> Path:
    return BUILD / "obj" if module == "main" else BUILD / module / "obj"


def section_ranges(path: Path) -> dict[str, tuple[int, int]]:
    """Per-section [lo, hi) of one asm file, from dtk's own `.fn`/`.obj` headers.

    The file header (`.file` + `# 0x.. .. 0x..`) is not reliable for the leftovers:
    several stale files report an 8-byte global span over 400 bytes of `.text`, so
    every range is taken from the per-block comments the split itself emits.
    """
    out: dict[str, list[int]] = {}
    for sec, addr, size in TXT.findall(path.read_text(errors="replace")):
        a, s = int(addr, 16), int(size, 16)
        cur = out.setdefault(sec, [a, a + s])
        cur[0], cur[1] = min(cur[0], a), max(cur[1], a + s)
    return {k: (v[0], v[1]) for k, v in out.items()}


def index(units: dict[str, set[str]]) -> dict[str, dict[str, list[tuple[int, int, str]]]]:
    """(module, section) -> sorted [(lo, hi, unit)] over the CURRENT split only."""
    idx: dict[str, dict[str, list[tuple[int, int, str]]]] = {}
    for mod, names in units.items():
        d = asm_dir(mod)
        if not d.is_dir():
            continue
        per: dict[str, list[tuple[int, int, str]]] = {}
        for p in d.glob("*.s"):
            if p.stem not in names:
                continue
            for sec, (lo, hi) in section_ranges(p).items():
                per.setdefault(sec, []).append((lo, hi, p.stem))
        idx[mod] = {k: sorted(v) for k, v in per.items()}
    return idx


def cover(spans: list[tuple[int, int, str]], lo: int, hi: int) -> tuple[list[str], list[tuple[int, int]]]:
    """Units whose spans intersect [lo,hi), and the parts nobody covers."""
    names, gaps, cur = [], [], lo
    for l, h, n in spans:
        if h <= lo or l >= hi:
            continue
        if l > cur:
            gaps.append((cur, l))
        cur = max(cur, h)
        names.append(n)
    if cur < hi:
        gaps.append((cur, hi))
    return names, gaps


def find_orphans(units: dict[str, set[str]]) -> list[tuple[str, str, Path, Path]]:
    out = []
    for mod, names in units.items():
        d, o = asm_dir(mod), obj_dir(mod)
        if not d.is_dir():
            continue
        for p in sorted(d.glob("*.s")):
            if p.stem in names:
                continue
            retail = o / f"{p.stem}.o"
            if retail.is_file():
                out.append((mod, p.stem, p, retail))
    return out


def text_bytes(path: Path) -> bytes:
    try:
        return M.section_bytes(path).get(".text", b"")
    except Exception:  # noqa: BLE001 - an unreadable object is a finding, not a crash
        return b""


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--json", default="")
    ap.add_argument("--db", default=str(DB))
    ap.add_argument("--alias", default="", help="write <current_unit>.c copies here")
    ap.add_argument("--reach", default="", help="write a reach.json of the alias targets")
    ap.add_argument("--src", default="/var/tmp/w_visible/orphan_src.json",
                    help="JSON {old_stem: [candidate paths]} from prior_harvest.collect")
    a = ap.parse_args(argv)

    units = current_units()
    idx = index(units)
    con = sqlite3.connect(a.db)
    con.executescript(SCHEMA)
    status = {(m, n): s for m, n, s in
              con.execute("select module,name,status from unit")}
    srcs = json.loads(Path(a.src).read_text()) if a.src and Path(a.src).is_file() else {}

    rows, alias_targets = [], {}
    for mod, stem, asm, retail in find_orphans(units):
        rng = section_ranges(asm)
        lo, hi = rng.get(".text", (0, 0))
        names: list[str] = []
        gaps: list[tuple[int, int]] = []
        for sec, (l, h) in rng.items():
            n, g = cover(idx.get(mod, {}).get(sec, []), l, h)
            names += [x for x in n if x not in names]
            gaps += g
        if not rng:
            kind = "no-range"
        elif gaps:
            kind = "unclaimed"
        elif len(names) == 1 and rng.get(".text") == next(
                ((l, h) for l, h, n in idx.get(mod, {}).get(".text", []) if n == names[0]), None):
            kind = "same-range"
        else:
            kind = "split"
        # Is the leftover object even this image's bytes? Compare with the 1:1 owner.
        equal = None
        if kind == "same-range":
            other = text_bytes(retail)
            mine = text_bytes(obj_dir(mod) / f"{names[0]}.o")
            equal = int(other == mine and bool(mine))
        cur = [(m, n, status.get((m, n), "?")) for n in names for m in [mod]]
        rows.append({"module": mod, "stem": stem, "lo": lo, "hi": hi,
                     "text_size": len(text_bytes(retail)), "obj": str(retail),
                     "mapped": ",".join(names), "map_kind": kind,
                     "bytes_equal": equal,
                     "cur_status": ",".join(sorted({s for _, _, s in cur})),
                     "srcs": srcs.get(stem, [])})
        if kind == "same-range" and equal and srcs.get(stem):
            alias_targets.setdefault((mod, names[0]), []).extend(srcs[stem])

    now = __import__("time").time()
    con.executemany(
        "insert or replace into orphan_split values (?,?,?,?,?,?,?,?,?,?,?)",
        [(r["module"], r["stem"], r["lo"], r["hi"], r["text_size"], r["obj"], r["mapped"],
          r["map_kind"], r["bytes_equal"], r["cur_status"], now) for r in rows])
    con.commit()
    con.close()

    kinds: dict[str, int] = {}
    for r in rows:
        kinds[r["map_kind"]] = kinds.get(r["map_kind"], 0) + 1
    print(f"{len(rows)} orphan asm/obj pairs; {kinds}")
    live = [r for r in rows if r["map_kind"] == "same-range" and r["bytes_equal"]]
    print(f"  bytes-identical 1:1 renames: {len(live)} "
          f"(of which exact srcs known: {sum(1 for r in live if r['srcs'])})")
    for st in ("asm", "needs-tu", "matched", "?"):
        n = [r for r in live if r["cur_status"] == st]
        if n:
            print(f"  cur_status={st:9s} {len(n):4d}  "
                  f"{sorted({r['stem'] for r in n})[:4]}")

    if a.alias and alias_targets:
        out = Path(a.alias)
        out.mkdir(parents=True, exist_ok=True)
        reach = []
        for (mod, unit), bodies in sorted(alias_targets.items()):
            st = status.get((mod, unit), "?")
            if st == "matched":
                continue  # already has a source; the old-named copy adds nothing
            for i, b in enumerate(bodies):
                # One directory per body: prior_harvest keys a candidate by BASENAME,
                # so a second body only survives as `<unit>.c` in another directory.
                dst = out / f"b{i}" / f"{unit}.c"
                dst.parent.mkdir(parents=True, exist_ok=True)
                if not dst.exists():
                    shutil.copyfile(b, dst)
            reach.append({"unit": f"{mod}:{unit}", "module": mod, "name": unit,
                          "text_size": 0, "data_size": 0, "status": st})
        Path(a.reach).write_text(json.dumps({"reachable": reach, "blocked": [],
                                             "missing": []}, indent=1) + "\n")
        print(f"aliased {len(reach)} unmatched units from old-named bodies -> {out}")

    if a.json:
        Path(a.json).write_text(json.dumps(rows, indent=1) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
