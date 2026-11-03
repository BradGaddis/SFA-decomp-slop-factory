#!/usr/bin/env python3
"""Mark near-object rows that are copies of a split object, then list real candidates.

Every wave copied retail objects around (carve probes, rebuild audits, asm emitters),
and a copy of a *sibling* unit's retail object looks like a one-word near miss. Those
are not candidates: no source in the tree produced them. A row is a retail copy
exactly when the object file is byte-identical to one of the split objects, which is
decidable by hashing the split objects once.

    python3 tools/w_main10_nearfilter.py --db /var/tmp/w_main10/near6.db
    python3 tools/w_main10_nearfilter.py --db ... --report
"""
from __future__ import annotations

import argparse
import hashlib
import os
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def sha(path: str) -> str | None:
    h = hashlib.sha256()
    try:
        with open(path, "rb") as f:
            for b in iter(lambda: f.read(1 << 16), b""):
                h.update(b)
    except OSError:
        return None
    return h.hexdigest()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--db", default="/var/tmp/w_main10/near6.db")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--min-bytes", type=int, default=0)
    a = ap.parse_args(argv)
    objdir = ROOT / "build" / "GF7E01" / "obj"
    retail: dict[str, set[str]] = {}
    for p in objdir.glob("*.o"):
        h = sha(str(p))
        if h:
            retail.setdefault(h, set()).add(p.stem)
    print(f"{len(retail)} distinct retail object contents")
    conn = sqlite3.connect(a.db)
    cols = {r[1] for r in conn.execute("pragma table_info(near10)")}
    if "retail" not in cols:
        conn.execute("alter table near10 add column retail int not null default -1")
        conn.commit()
    rows = conn.execute("select rowid, path from near10 where retail=-1").fetchall()
    upd = []
    for rid, p in rows:
        h = sha(p)
        upd.append((1 if h and h in retail else 0, rid))
    conn.executemany("update near10 set retail=? where rowid=?", upd)
    conn.commit()
    n = conn.execute("select count(*) from near10 where retail=1").fetchone()[0]
    print(f"{n}/{len(rows)} rows are retail copies")
    if a.report:
        q = """
        select unit, max(text_size) sz, min(dist) d, count(*) n, min(path) p
        from near10 where retail=0 and text_size>=?
        group by unit order by sz desc, d asc"""
        for unit, sz, d, n, p in conn.execute(q, (a.min_bytes,)):
            print(f"{sz:7d} d={d} n={n:3d} {unit:40s} {p}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
