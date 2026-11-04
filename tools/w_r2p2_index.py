#!/usr/bin/env python3
"""w_r2p2_index: index every prior candidate source on disk for the r2 part2 slice.

The r2_part2 slice is 705 units. Many of them already have a body somewhere under
/var/tmp or /tmp/opencode from an earlier wave, spelled one of several ways
(`fn_801D11A8.c`, `main__fn_801D11A8.c`, `main_fn_801D11A8.c`, `...c.draft`).
Scoring those first is far cheaper than lifting from scratch, and it also tells us
which units already have a near-complete body worth one more edit.

Every path is recorded with its sha256 so a body seen twice is measured once.
`faithful.is_reconstruction` runs before a body is trusted: the scratch corpus
carries `asm void` transcriptions that reproduce retail exactly and are not C.

    python3 tools/w_r2p2_index.py                 # index, write w_r2p2_src
    python3 tools/w_r2p2_index.py --report        # coverage per unit
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
DB = ROOT / "scratch" / "data" / "project.db"
SLICE = Path("/tmp/opencode/r2_part2.json")
ROOTS = [Path("/var/tmp"), Path("/tmp/opencode")]

SCHEMA = """
CREATE TABLE IF NOT EXISTS w_r2p2_src (
  unit TEXT NOT NULL, path TEXT NOT NULL, sha TEXT NOT NULL,
  bytes INTEGER, mtime REAL, asm INTEGER DEFAULT 0,
  PRIMARY KEY (unit, path, sha));
CREATE INDEX IF NOT EXISTS w_r2p2_src_unit ON w_r2p2_src(unit);
CREATE TABLE IF NOT EXISTS w_r2p2_unit (
  unit TEXT PRIMARY KEY, module TEXT, stem TEXT, bytes INTEGER,
  status TEXT, compiler TEXT, flags TEXT, src TEXT, pct REAL, ts REAL);
"""


def slice_units() -> list[str]:
    return json.loads(SLICE.read_text())["units"]


def spawn_dirs(unit: str) -> list[str]:
    """Basename fragments a prior wave could have used for this unit."""
    module, _, stem = unit.rpartition(":")
    return [stem, f"{module}__{stem}", f"{module}_{stem}"]


def index(conn: sqlite3.Connection, units: list[str]) -> None:
    from faithful import ASM_BLOCK, ASM_DEF  # noqa: PLC0415
    want: dict[str, str] = {}
    for u in units:
        for frag in spawn_dirs(u):
            want[frag] = u
    seen: set[tuple[str, str]] = set()
    n = 0
    t0 = time.time()
    for root in ROOTS:
        for dirpath, dirnames, filenames in os.walk(root, topdown=True):
            dirnames[:] = [d for d in dirnames if d not in (".git", "node_modules")]
            for fn in filenames:
                if not fn.endswith((".c", ".cp", ".c.draft")):
                    continue
                base = fn
                for suf in (".c.draft", ".cp", ".c"):
                    if base.endswith(suf):
                        base = base[: -len(suf)]
                        break
                unit = want.get(base)
                if unit is None:
                    continue
                path = os.path.join(dirpath, fn)
                if (unit, path) in seen:
                    continue
                seen.add((unit, path))
                try:
                    raw = Path(path).read_bytes()
                except OSError:
                    continue
                sha = hashlib.sha256(raw).hexdigest()
                text = raw.decode("utf-8", "replace")
                asm = 1 if (ASM_DEF.search(text) or ASM_BLOCK.search(text)) else 0
                conn.execute(
                    "INSERT OR REPLACE INTO w_r2p2_src"
                    " (unit,path,sha,bytes,mtime,asm) VALUES (?,?,?,?,?,?)",
                    (unit, path, sha, len(raw), os.stat(path).st_mtime, asm))
                n += 1
                if n % 500 == 0:
                    conn.commit()
                    print(f"  {n} sources indexed ({time.time()-t0:.0f}s)", flush=True)
    conn.commit()
    print(f"{n} sources indexed in {time.time()-t0:.0f}s", flush=True)


def report(conn: sqlite3.Connection) -> None:
    rows = conn.execute(
        "SELECT COUNT(DISTINCT unit), COUNT(*) FROM w_r2p2_src WHERE asm=0").fetchone()
    print(f"units with a C candidate: {rows[0]}, candidate bodies: {rows[1]}")
    print(f"units with only asm transcriptions: "
          f"{conn.execute('SELECT COUNT(DISTINCT unit) FROM w_r2p2_src WHERE asm=1').fetchone()[0]}")
    top = conn.execute(
        "SELECT unit, COUNT(*) n FROM w_r2p2_src WHERE asm=0 GROUP BY unit"
        " ORDER BY n DESC LIMIT 10").fetchall()
    for u, n in top:
        print(f"  {u}: {n} bodies")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--report", action="store_true")
    args = ap.parse_args(argv)
    conn = sqlite3.connect(DB, timeout=120)
    conn.executescript(SCHEMA)
    conn.commit()
    if args.report:
        report(conn)
        return 0
    index(conn, slice_units())
    report(conn)
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
