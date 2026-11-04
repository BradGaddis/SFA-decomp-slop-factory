#!/usr/bin/env python3
"""w_tri_harvest.py - score every prior candidate on disk against its retail unit.

    python3 tools/w_tri_harvest.py --units /tmp/opencode/mbg_groups.json \
        --roots /var/tmp --jobs 4 --db /var/tmp/w_tri/work.db

Finds `fn_19_XXXX.c`-style sources under the given roots, keys each by its
`fn_<mod>_<addr>` stem, dedupes by content, and scores it against every open
unit whose name matches (so an mbg0-authored body is measured on mbg0 only;
triplet derivation happens after a body is exact). Results land in the `cand`
table with an aligned word edit distance, which is the only ranking that stays
meaningful when a body is a word short.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import sqlite3
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import w_tri_score as W  # noqa: E402

RE = re.compile(r"^(fn_\d+_[0-9A-Fa-f]+)(?:_v\d+|_\w+)?\.c$")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", required=True)
    ap.add_argument("--roots", nargs="+", default=["/var/tmp"])
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--db", default="/var/tmp/w_tri/work.db")
    ap.add_argument("--flags", default="-O4,p,-sdata,0,-sdata2,0")
    a = ap.parse_args(argv)

    groups = json.loads(Path(a.units).read_text())
    open_units = [u for g in groups for u in g["open"]]
    want: dict[str, list[str]] = {}
    for u in open_units:
        mod, _, stem = u.partition(":")
        want.setdefault(stem.lower(), []).append(u)

    cands: dict[str, list[Path]] = {}
    for root in a.roots:
        for dirpath, dirnames, filenames in os.walk(root):
            # Skip build trees and scratch echo areas that only repeat a body.
            if "/obj/" in dirpath or "/tmp/tmp" in dirpath:
                continue
            for fn in filenames:
                m = RE.match(fn)
                if not m:
                    continue
                stem = m.group(1).lower()
                if stem not in want:
                    continue
                cands.setdefault(stem, []).append(Path(dirpath) / fn)

    seen: dict[str, str] = {}
    jobs = []
    for stem, paths in cands.items():
        for p in paths:
            try:
                data = p.read_bytes()
            except OSError:
                continue
            h = hashlib.sha1(data).hexdigest()[:16]
            if h in seen:
                continue
            seen[h] = str(p)
            for unit in want[stem]:
                jobs.append((unit, p, h))
    print(f"{len(jobs)} (unit, candidate) pairs from {len(seen)} distinct bodies, "
          f"{len(cands)} unit stems")

    flags = [f for f in re.split(r",(?=-)", a.flags) for f in f.split()]

    def one(job):
        unit, path, h = job
        try:
            text = path.read_text()
        except OSError as e:
            return None
        r = W.score(unit, text, flags, tag="_h")
        if "err" in r:
            return None
        return (unit, str(path), h, r["edits"], r["words"], r["rwords"], r["eq"],
                int(r["reloc"]))

    db = sqlite3.connect(a.db)
    db.execute("""CREATE TABLE IF NOT EXISTS cand(unit TEXT, path TEXT, hash TEXT,
                  edits INT, words INT, rwords INT, eq INT, reloc INT,
                  ts TEXT DEFAULT (datetime('now')), PRIMARY KEY(unit, hash))""")
    done = 0
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        for row in ex.map(one, jobs):
            done += 1
            if row:
                db.execute("INSERT OR REPLACE INTO cand VALUES(?,?,?,?,?,?,?,?,datetime('now'))",
                           row)
            if done % 50 == 0:
                db.commit()
                print(f"  {done}/{len(jobs)}", flush=True)
    db.commit()
    print("best per unit:")
    for unit, path, edits, words, rwords in db.execute(
            "SELECT unit, path, edits, words, rwords FROM cand c WHERE edits = "
            "(SELECT min(edits) FROM cand WHERE unit=c.unit) ORDER BY edits, unit"):
        print(f"  {unit:<22} edit={edits:<5} n={words}/{rwords}  {path}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
