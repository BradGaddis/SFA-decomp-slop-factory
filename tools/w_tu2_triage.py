#!/usr/bin/env python3
"""Rank the clusters by how far their open members are from the bytes retail has.

`w_tu2_auto` answers "does the whole TU match"; a wave needs the cheaper question
"which cluster is closest to matching", because the cost of closing one is set by
the number of differing *instructions* in its open members, not by its size. This
builds every cluster's TU from its members' installed sources plus m2c lifts, finds
the compiler/flag arm that minimises the distance, and records the count in
`w_tu2_triage` so the queue is ordered by cost instead of by size.

    python3 tools/w_tu2_triage.py --limit 40 --jobs 3
    python3 tools/w_tu2_triage.py --list 30
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402
import w_tu2_auto as A  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
CREATE TABLE IF NOT EXISTS w_tu2_triage (
  cluster TEXT PRIMARY KEY, module TEXT NOT NULL, open_units TEXT NOT NULL,
  open_bytes INTEGER NOT NULL, members INTEGER NOT NULL,
  exact INTEGER NOT NULL, words INTEGER NOT NULL, size_delta INTEGER NOT NULL,
  best_pct REAL NOT NULL, compiler TEXT, flags TEXT, note TEXT, ts REAL);
"""

ARMS = [("GC/2.6", ["-O4,p"]), ("GC/2.6", ["-O4,p", "-Cpp_exceptions", "on"]),
        ("GC/1.3", ["-O4,p"]), ("GC/1.3", ["-O4,p", "-Cpp_exceptions", "on"]),
        ("GC/2.6", ["-O3,p"]), ("GC/2.6", ["-O2,p"]),
        ("GC/1.2.5n", ["-O4,p"]), ("GC/1.0", ["-O4,p"])]


def measure(cluster: str) -> dict:
    info = A.build_cluster(cluster)
    module, units = info["module"], info["units"]
    res = {"cluster": cluster, "module": module, "units": units,
           "open": info["open"], "src": info["src"], "members": len(units)}
    if info["missing"]:
        res.update({"state": "no-lift", "note": "missing " + ",".join(info["missing"][:2])})
        return res
    stems = [u.rpartition(":")[2] for u in units]
    texts = [M.section_bytes(M.unit_paths(module, s)["retail"]).get(".text", b"")
             for s in stems]
    open_stems = {u.rpartition(":")[2] for u in info["open"]}
    best = None
    for i, (comp, fl) in enumerate(ARMS):
        c2 = M.with_module_flags(module, fl)
        obj = info["src"].with_suffix(f".tri{i}.o")
        ok, log = M.build(info["src"], obj, comp, c2)
        if not ok:
            continue
        got = M.section_bytes(obj).get(".text", b"")
        off = 0
        words = 0
        exact = 0
        for stem, t in zip(stems, texts):
            mine = got[off:off + len(t)]
            off += len(t)
            if mine == t:
                exact += 1
                continue
            if stem in open_stems:
                words += sum(1 for a, b in zip(mine, t) if a != b) // 4
        cand = (exact, -words, comp, " ".join(c2))
        if best is None or cand[:2] > best[:2]:
            best = cand
    if best is None:
        res.update({"state": "nocompile", "note": "no arm compiled"})
        return res
    res.update({"exact": best[0], "words": -best[1], "compiler": best[2],
                "flags": best[3], "state": "ok"})
    return res


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--slice", default="/tmp/opencode/tu_small.json")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--list", type=int, default=0)
    a = ap.parse_args(argv)
    if a.list:
        c = sqlite3.connect(DB)
        c.executescript(SCHEMA)
        for r in c.execute("select cluster,members,words,exact,open_bytes,best_pct,"
                           "compiler,flags,open_units from w_tu2_triage "
                           "where words>=0 order by words, open_bytes limit ?", (a.list,)):
            print(f"{r[2]:5d}w {r[3]}/{r[1]}ex {r[4]:5d}B {r[6]:10s} {r[7]:22s} {r[0]}")
        return 0
    entries = [e for e in json.loads(Path(a.slice).read_text()) if e["bytes"] > 0]
    entries.sort(key=lambda e: e["bytes"])
    clusters = [e["cluster"] for e in entries]
    if a.limit:
        clusters = clusters[:a.limit]
    c = sqlite3.connect(DB)
    c.executescript(SCHEMA)
    done = 0
    for cl in clusters:
        r = measure(cl)
        c.execute("INSERT OR REPLACE INTO w_tu2_triage VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)",
                  (r["cluster"], r["module"], json.dumps(r.get("open", [])), 0,
                   r.get("members", 0), r.get("exact", 0), r.get("words", -1), 0,
                   0.0, r.get("compiler", ""), r.get("flags", ""),
                   r.get("note", ""), 0.0))
        c.commit()
        done += 1
        print(f"{r.get('words', -1):5d}w {r.get('exact',0)}ex  {cl}  {r.get('note','')}",
              flush=True)
    print(f"triaged {done}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
