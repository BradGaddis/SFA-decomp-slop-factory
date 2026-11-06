#!/usr/bin/env python3
"""Families: groups of unmatched units that one piece of source closes together.

The cheapest unit to match is the one whose twin is already matched; the second cheapest is a
group of unmatched units that share a shape, because finding the one source spelling that the
compiler turns into that shape pays for every member. This reports those groups so a wave can
pick a family instead of a size band.

A family is (module, size, opcode sequence): the members have identical instruction skeletons at
identical length, so they differ only in immediates, symbol names and table contents.
"""
from __future__ import annotations

import re
import sqlite3
from collections import defaultdict

import db
import match as M
import paths


def _shape(obj) -> str:
    out = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text", str(obj)]).stdout
    ops = []
    for line in out.splitlines():
        if ":\t" not in line:
            continue
        m = re.match(r"(\S+)", line.split("\t", 1)[1].strip())
        if m:
            ops.append(m.group(1))
    return " ".join(ops)


def family_scan(module: str = "", min_size: int = 0, max_size: int = 1 << 20,
                min_members: int = 2, limit: int = 40) -> dict:
    """Unmatched units grouped by identical size and instruction skeleton.

    The key is (size, opcode sequence) WITHOUT the module: the same library body is often
    duplicated into every REL, and one source spelling closes those copies together. Each
    family carries its `modules` list so a caller can gate a cross-module family before
    trusting that one spelling reproduces all of it.
    """
    conn = db.connect()
    db.init(conn)
    rows = conn.execute(
        "SELECT module, unit, bytes, blocker FROM queue WHERE bytes >= ? AND bytes <= ?"
        + (" AND module = ?" if module else "") + " ORDER BY bytes ASC",
        (min_size, max_size, module) if module else (min_size, max_size)).fetchall()
    groups: dict[tuple[int, str], list[dict]] = defaultdict(list)
    for mod, unit, size, blocker in rows:
        retail = M.unit_paths(mod, unit)["retail"]
        if not retail.is_file():
            continue
        groups[(size, _shape(retail))].append(
            {"unit": unit, "module": mod, "bytes": size, "blocker": blocker})
    families = [{"members": v, "bytes": k[0], "size_each": k[0], "count": len(v),
                 "modules": sorted({m["module"] for m in v})}
                for k, v in groups.items() if len(v) >= min_members]
    families.sort(key=lambda f: (f["count"] * f["size_each"], f["count"]), reverse=True)
    for fam in families:
        fam["bytes_if_closed"] = fam["count"] * fam["size_each"]
    return {
        "unmatched_considered": len(rows),
        "families": families[:limit],
        "families_total": len(families),
        "units_in_families": sum(f["count"] for f in families),
        "bytes_in_families": sum(f["bytes_if_closed"] for f in families),
    }
