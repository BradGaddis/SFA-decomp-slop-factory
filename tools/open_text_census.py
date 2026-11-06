#!/usr/bin/env python3
"""Hash retail `.text` for every open unit, so all-open duplicate families become visible.

`clone_group` only records a family when at least one member is MATCHED, because the bytes a
template can buy are zero without a template.  That rule is right for "what can I copy today"
and wrong for "how much of the queue is a duplicate": a family whose members are all open
disappears from the census entirely, and the duplicate block was undercounted by exactly the
families that need one body written from scratch.

This tool measures the other question directly and needs no template: split every open unit's
retail object, hash `.text` byte for byte, and group.  Two units with identical `.text` are one
body - whatever their module, blocker or symbol names.

    python3 tools/open_text_census.py --scan
    python3 tools/open_text_census.py --report
    python3 tools/open_text_census.py --report --min-members 2

Writes `open_text_family` (one row per identical-text family) and appends each family to
`clone_group` at `level='open-text'` so the existing census stops hiding it.  `body_multiplier`
is members per distinct body: the number of units one reconstruction installs.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import sqlite3
import sys
import time
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"

DDL = """
CREATE TABLE IF NOT EXISTS open_text_family (
  sha1 TEXT PRIMARY KEY,
  text_bytes INTEGER NOT NULL,
  n_members INTEGER NOT NULL,
  n_modules INTEGER NOT NULL,
  modules TEXT NOT NULL,
  members TEXT NOT NULL,
  body_multiplier INTEGER NOT NULL,
  cover_bytes INTEGER NOT NULL,
  mbg INTEGER NOT NULL DEFAULT 0,
  ts REAL NOT NULL);
CREATE TABLE IF NOT EXISTS open_text_tool (
  ts REAL NOT NULL, tool TEXT NOT NULL, what TEXT NOT NULL, status TEXT NOT NULL,
  note TEXT NOT NULL DEFAULT '', cmd TEXT NOT NULL DEFAULT '');
"""


def db() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=120)
    return c


def scan() -> dict:
    c = db()
    c.executescript(DDL)
    open_units = list(c.execute("SELECT module, unit, bytes, blocker FROM queue"))
    by_text: dict[str, list[dict]] = defaultdict(list)
    missing = 0
    for module, unit, nbytes, blocker in open_units:
        retail = M.unit_paths(module, unit)["retail"]
        if not retail.is_file():
            missing += 1
            continue
        text = M.section_bytes(retail).get(".text", b"")
        key = hashlib.sha1(text).hexdigest()
        by_text[key].append({"module": module, "unit": unit, "bytes": nbytes,
                             "blocker": blocker, "text": len(text)})
    now = time.time()
    c.execute("DELETE FROM open_text_family")
    fams = []
    for key, members in by_text.items():
        if len(members) < 2:
            continue
        mods = sorted({m["module"] for m in members})
        text_bytes = members[0]["text"]
        # Cover is what the *queue* charges for these units, not the .text length: a unit's
        # bytes include the data the split gives it, and that is the budget a lane is judged
        # against.  Both numbers are kept so they cannot be confused.
        cover = sum(m["bytes"] for m in members)
        mbg = int(all(m["module"] in ("mbg0", "mbg1", "mbg2") for m in members))
        fams.append({
            "sha1": key, "text_bytes": text_bytes, "n_members": len(members),
            "n_modules": len(mods), "modules": ",".join(mods),
            "members": json.dumps([f"{m['module']}:{m['unit']}" for m in members]),
            "body_multiplier": len(members), "cover_bytes": cover, "mbg": mbg, "ts": now})
    fams.sort(key=lambda f: (-f["cover_bytes"], f["sha1"]))
    c.executemany(
        "INSERT INTO open_text_family (sha1,text_bytes,n_members,n_modules,modules,members,"
        "body_multiplier,cover_bytes,mbg,ts) VALUES "
        "(:sha1,:text_bytes,:n_members,:n_modules,:modules,:members,:body_multiplier,"
        ":cover_bytes,:mbg,:ts)", fams)
    # Feed the existing census.  `clone_group` is keyed by (level, skel); `open-text` never
    # collides with 'regs' or 'shape'.  A matched template is absent by construction, so the
    # verdict says how the row was found, not how far it was proven.
    c.execute("DELETE FROM clone_group WHERE level='open-text'")
    for f in fams:
        members = json.loads(f["members"])
        c.execute(
            "INSERT OR REPLACE INTO clone_group (level,skel,instrs,bytes,n_members,n_modules,"
            "n_matched,n_targets,modules,template,targets,bytes_cover,verdict) VALUES "
            "('open-text',?,?,?,?,?,0,?,?,?,'',?,'open-identical-text: no template needed')",
            (f["sha1"], f["text_bytes"] // 4, f["text_bytes"], f["n_members"],
             f["n_modules"], f["n_members"], f["modules"], json.dumps(members),
             f["cover_bytes"]))
    c.execute("INSERT INTO open_text_tool VALUES (?,?,?,?,?,?)",
              (now, "open_text_census", "scan", "ok",
               f"{len(fams)} families, {sum(f['n_members'] for f in fams)} units, "
               f"{missing} retail object(s) missing",
               "python3 tools/open_text_census.py --scan"))
    c.commit()

    n_units = sum(f["n_members"] for f in fams)
    n_bytes = sum(f["cover_bytes"] for f in fams)
    mbg_f = [f for f in fams if f["mbg"]]
    print(f"families {len(fams)}  units {n_units}  queue bytes {n_bytes}  "
          f"text bytes {sum(f['text_bytes'] for f in fams)}  missing objects {missing}")
    print(f"  mbg0/1/2 triplets: {len(mbg_f)} families, "
          f"{sum(f['n_members'] for f in mbg_f)} units, "
          f"{sum(f['cover_bytes'] for f in mbg_f)} bytes")
    print(f"  non-mbg: {len(fams) - len(mbg_f)} families, "
          f"{n_units - sum(f['n_members'] for f in mbg_f)} units, "
          f"{n_bytes - sum(f['cover_bytes'] for f in mbg_f)} bytes")
    c.close()
    return {"families": len(fams), "units": n_units, "bytes": n_bytes}


def report(min_members: int) -> int:
    c = db()
    rows = list(c.execute(
        "SELECT sha1,text_bytes,n_members,n_modules,modules,members,cover_bytes,mbg "
        "FROM open_text_family WHERE n_members >= ? ORDER BY cover_bytes DESC, sha1",
        (min_members,)))
    if not rows:
        print("no families - run --scan first")
        return 1
    print(f"{len(rows)} famil{'y' if len(rows) == 1 else 'ies'}  "
          f"{sum(r[2] for r in rows)} units  {sum(r[6] for r in rows)} queue bytes")
    for sha1, tb, n, nm, mods, members, cover, mbg in rows:
        print(f"{sha1[:12]}  text {tb:5d}  x{n:2d}  {mods:18s}  cover {cover:6d}  "
              f"{'mbg' if mbg else '   '}  {members}")
    c.close()
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--scan", action="store_true")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--min-members", type=int, default=2)
    a = ap.parse_args(argv)
    if a.scan:
        scan()
        return 0
    if a.report:
        return report(a.min_members)
    ap.print_help()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
