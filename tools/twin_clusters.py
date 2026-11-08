#!/usr/bin/env python3
"""Find open units whose retail `.text` is byte-identical, and record the clusters.

WHY THIS EXISTS
---------------
Three REL overlays (`mbg0`, `mbg1`, `mbg2` - and `m10`/`mb10a` elsewhere) ship the same
function at different addresses. 33 clusters covering 88 open units and 72,596 bytes of text
exist in this tree: reconstruct ONE and the same C body installs for every member. That is
the largest multiplier left, and dispatch only ever looked at units one at a time.

The hash is over the retail `.text` payload only - a whole-object hash never matches because
the symbol names and relocations differ per module, which is why an earlier whole-object
pass reported zero clusters.

    python3 tools/twin_clusters.py              # write the table, print the top clusters
    python3 tools/twin_clusters.py --open       # only clusters with an unmatched member
    python3 tools/twin_clusters.py --json
"""
from __future__ import annotations

import argparse
import hashlib
import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
SCHEMA = ("CREATE TABLE IF NOT EXISTS twin_cluster ("
          "cluster TEXT, unit TEXT, module TEXT, name TEXT, text_size INTEGER, "
          "status TEXT, retail_sha1 TEXT, ts REAL, "
          "PRIMARY KEY (cluster, unit))")


def clusters(only_open: bool = True) -> list[dict]:
    con = sqlite3.connect(DB, timeout=60)
    try:
        rows = con.execute("SELECT module, name, status FROM unit").fetchall()
    finally:
        con.close()
    groups: dict[str, list[dict]] = {}
    for module, name, status in rows:
        if only_open and status == "matched":
            continue
        path = (ROOT / "build" / "GF7E01" / "obj" / f"{name}.o" if module == "main"
                else ROOT / "build" / "GF7E01" / module / "obj" / f"{name}.o")
        try:
            text = (M.section_bytes(path) or {}).get(".text") or b""
        except Exception:  # noqa: BLE001 - a missing object is just not a cluster member
            continue
        if len(text) < 8:
            continue
        h = hashlib.sha1(text).hexdigest()
        groups.setdefault(h, []).append({"unit": f"{module}:{name}", "module": module,
                                         "name": name, "text_size": len(text),
                                         "status": status, "retail_sha1": h})
    return [g for g in groups.values() if len(g) > 1]


def record(only_open: bool = True) -> list[dict]:
    con = sqlite3.connect(DB, timeout=60)
    try:
        con.execute(SCHEMA)
        found = clusters(only_open)
        now = time.time()
        con.execute("DELETE FROM twin_cluster")
        for g in found:
            for m in g:
                con.execute(
                    "INSERT OR REPLACE INTO twin_cluster(cluster, unit, module, name, "
                    "text_size, status, retail_sha1, ts) VALUES (?,?,?,?,?,?,?,?)",
                    (m["retail_sha1"], m["unit"], m["module"], m["name"],
                     m["text_size"], m["status"], m["retail_sha1"], now))
        con.commit()
        shaped = []
        for members in found:
            shaped.append({"bytes": sum(m["text_size"] for m in members),
                           "members": [m["unit"] for m in members],
                           "text_size": members[0]["text_size"],
                           "cluster": members[0]["retail_sha1"]})
        return sorted(shaped, key=lambda c: -c["bytes"])
    finally:
        con.close()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--all", action="store_true", help="include already-matched members")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--limit", type=int, default=12)
    a = ap.parse_args(argv)
    found = record(only_open=not a.all)
    total_units = sum(len(g) for g in found)
    payload = {"clusters": len(found), "units": total_units,
               "bytes": sum(g["bytes"] for g in found),
               "top": [{"members": g["members"], "bytes": g["bytes"],
                        "text_size": g["text_size"]} for g in found[:a.limit]]}
    if a.json:
        print(json.dumps(payload, indent=1))
    else:
        for g in found[:a.limit]:
            print(f"{g['bytes']:7d} B  x{len(g['members'])}  {g['text_size']:5d} B each  "
                  + ", ".join(g["members"]))
        print(f"clusters={payload['clusters']} units={payload['units']} "
              f"bytes={payload['bytes']}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
