#!/usr/bin/env python3
"""w_blobB_db.py - the w_blobB wave's record: per-unit status in SQLite, not a ledger.

The lane's only durable record is this database plus git commits.  `set` records a
measurement; `list` prints the wave's state grouped by cluster; `manifest` writes a
queue manifest for every unit that measures 100 % with sections and relocations equal.

    python3 tools/w_blobB_db.py init
    python3 tools/w_blobB_db.py set fn_8_319CC --pct 100 --reloc 1 --src .../fn_8_319CC.cp
    python3 tools/w_blobB_db.py list
    python3 tools/w_blobB_db.py manifest /var/tmp/w_blobB/manifest.json
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch/data/w_blobB.db"
CAND = Path("/var/tmp/w_blobB/cand")

SCHEMA = """
CREATE TABLE IF NOT EXISTS unit (
  name TEXT PRIMARY KEY,
  cluster TEXT,
  bytes INTEGER,
  host_words INTEGER,
  pct REAL,
  reloc INTEGER,
  exact INTEGER DEFAULT 0,
  src TEXT,
  diff_word TEXT,
  diff_class TEXT,
  note TEXT,
  ts TEXT DEFAULT CURRENT_TIMESTAMP
);
CREATE TABLE IF NOT EXISTS finding (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  tag TEXT, body TEXT,
  ts TEXT DEFAULT CURRENT_TIMESTAMP
);
"""


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB)
    c.executescript(SCHEMA)
    return c


def cmd_init(_a) -> int:
    c = conn()
    units = json.loads(Path("/tmp/opencode/m4_half_b.json").read_text())
    cl = json.loads(Path("/var/tmp/w_blob/clusters.json").read_text())["clusters"]
    by = {u: c2 for c2 in cl for u in c2["units"]}
    for u in units:
        c.execute("INSERT OR IGNORE INTO unit(name, cluster, bytes) VALUES (?,?,?)",
                  (u, by[u]["hash"], by[u]["bytes"]))
    c.commit()
    n = c.execute("SELECT count(*) FROM unit").fetchone()[0]
    print(f"{n} units in {DB}")
    return 0


def cmd_set(a) -> int:
    c = conn()
    sets, vals = [], []
    for k in ("pct", "reloc", "exact", "src", "diff_word", "diff_class", "note",
              "host_words"):
        v = getattr(a, k, None)
        if v is not None:
            sets.append(f"{k}=?")
            vals.append(v)
    c.execute(f"UPDATE unit SET {', '.join(sets)}, ts=CURRENT_TIMESTAMP "
              f"WHERE name=?", (*vals, a.unit))
    c.commit()
    return 0


def cmd_note(a) -> int:
    c = conn()
    c.execute("INSERT INTO finding(tag, body) VALUES (?,?)", (a.tag, a.body))
    c.commit()
    return 0


def cmd_list(a) -> int:
    c = conn()
    rows = c.execute("SELECT name, bytes, pct, reloc, exact, cluster, note "
                     "FROM unit ORDER BY bytes").fetchall()
    exact = sum(1 for r in rows if r[4])
    for n, b, p, r, e, cl, note in rows:
        if a.exact and not e:
            continue
        print(f"{n:14s} {b:5d}B {p if p is not None else 0:6.2f}% "
              f"reloc={r or 0} {'EXACT' if e else '     '} {cl[:8]} {note or ''}")
    print(f"-- {len(rows)} units, {exact} exact")
    return 0


def cmd_manifest(a) -> int:
    c = conn()
    entries = []
    flags = ["-O4,p", "-sdata", "0", "-sdata2", "0", "-Cpp_exceptions", "off"]
    for name, src in c.execute("SELECT name, src FROM unit WHERE exact=1 AND src IS NOT NULL"):
        entries.append({"unit": f"m4:{name}", "src": src,
                        "compiler": "GC/1.3", "flags": flags})
    Path(a.path).write_text(json.dumps(entries, indent=1) + "\n")
    print(f"{len(entries)} units -> {a.path}")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("init").set_defaults(fn=cmd_init)
    p = sub.add_parser("set")
    p.add_argument("unit")
    for k in ("pct", "reloc", "exact", "src", "diff_word", "diff_class", "note",
              "host_words"):
        p.add_argument(f"--{k.replace('_', '-')}", dest=k, default=None,
                       type=float if k == "pct" else (int if k in ("reloc", "exact", "host_words") else str))
    p.set_defaults(fn=cmd_set)
    p = sub.add_parser("note")
    p.add_argument("tag")
    p.add_argument("body")
    p.set_defaults(fn=cmd_note)
    p = sub.add_parser("list")
    p.add_argument("--exact", action="store_true")
    p.set_defaults(fn=cmd_list)
    p = sub.add_parser("manifest")
    p.add_argument("path")
    p.set_defaults(fn=cmd_manifest)
    a = ap.parse_args(argv)
    return a.fn(a)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
