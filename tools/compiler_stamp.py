#!/usr/bin/env python3
"""Derive a unit's building compiler FAMILY from its retail object's `.comment` stamp.

Why: the factory's recipe came from a module DEFAULT (GC/2.6) and swept GC/2.6/2.7,
but the retail object records the compiler that actually built it. The stamp is a
per-compiler-family constant, so it settles the recipe question in one read instead
of 13 wasted compiles.

    python3 tools/compiler_stamp.py                 # census every unit, store the table
    python3 tools/compiler_stamp.py --units u1,u2    # just these
    python3 tools/compiler_stamp.py --compilers      # print the stamp->compiler table

Table: scratch/data/project.db  compiler_stamp(module, name, stamp, family, ts)
"""
from __future__ import annotations

import argparse
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
USER_DB = ROOT / "scratch" / "data" / "project.db"
COMPILERS = ROOT / "build" / "tools" / "compilers" / "GC"

#: stamp bytes (hex of the 5 bytes that follow "CodeWarrior") -> compiler family.
#: Built by compiling an empty TU with every compiler in build/tools/compilers/GC.
FAMILIES = {
    # 0802030001 is shared by the whole 1.x line AND by GC/1.3.2: the .init MSL boot objects
    # (memcpy/memset/__fill_mem/__start/fn_80003458/fn_80003488/...) carry it and were built
    # with GC/1.3.2 (defect #916). The family label stays "gc-1.x" so existing compiler_stamp
    # rows keep matching, but the candidate list must include 1.3.2 - otherwise a lane reads
    # "gc-1.x" as "NOT 1.3.2" and never tries the compiler that actually built the object.
    "0802030001": ("gc-1.x", ["GC/1.0", "GC/1.1", "GC/1.1p1", "GC/1.2.5", "GC/1.2.5n",
                              "GC/1.3.2", "GC/1.3.2r"]),
    "0a02040201": ("gc-1.3.x", ["GC/1.3", "GC/1.3.2", "GC/1.3.2r"]),
    "0a02040701": ("gc-2.x", ["GC/2.0", "GC/2.0p1", "GC/2.5", "GC/2.6"]),
    "0b02040701": ("gc-2.7", ["GC/2.7"]),
    "0e04000001": ("gc-3.0a3", ["GC/3.0a3", "GC/3.0a3.2", "GC/3.0a3.3", "GC/3.0a3.4", "GC/3.0a3p1"]),
    "0f04000001": ("gc-3.0a5", ["GC/3.0a5", "GC/3.0a5.2"]),
}


def stamp_of(obj: Path) -> str | None:
    out = subprocess.run(["readelf", "-x", ".comment", str(obj)],
                         capture_output=True, text=True).stdout
    for line in out.splitlines():
        if not line.startswith("  0x00000000"):
            continue
        hexs = "".join(line.split()[1:5])
        i = hexs.find("436f646557617272696f72")  # "CodeWarrior"
        if i < 0:
            return None
        return hexs[i + 22: i + 32]
    return None


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="")
    ap.add_argument("--compilers", action="store_true")
    ap.add_argument("--db", default=str(USER_DB))
    a = ap.parse_args()

    if a.compilers:
        for stamp, (fam, comps) in FAMILIES.items():
            print(f"{stamp}  {fam:10s} {', '.join(comps)}")
        return 0

    con = sqlite3.connect(a.db)
    con.execute("create table if not exists compiler_stamp(module text, name text, stamp text, "
                "family text, ts real, primary key(module,name))")
    if a.units:
        units = [u.split(":")[-1] for u in a.units.split(",") if u]
    else:
        units = [r[0] for r in con.execute("select name from unit where kind='code' order by name")]
    rows = []
    unknown = 0
    for name in units:
        obj = ROOT / "build" / "GF7E01" / "obj" / f"{name}.o"
        if not obj.exists():
            continue
        st = stamp_of(obj)
        fam = FAMILIES.get(st or "", ("unknown", []))[0]
        if fam == "unknown":
            unknown += 1
        rows.append(("main", name, st or "", fam, time.time()))
    con.executemany("insert or replace into compiler_stamp values(?,?,?,?,?)", rows)
    con.commit()
    counts: dict[str, int] = {}
    for r in rows:
        counts[r[3]] = counts.get(r[3], 0) + 1
    for fam, n in sorted(counts.items(), key=lambda kv: -kv[1]):
        comps = FAMILIES.get(next((s for s, (f, _) in FAMILIES.items() if f == fam), ""), ("", []))[1]
        print(f"{fam:10s} {n:5d}  ->  {', '.join(comps) or '?'}")
    if unknown:
        print(f"unknown stamps: {unknown} (see --compilers)")
    con.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
