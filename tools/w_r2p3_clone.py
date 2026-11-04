#!/usr/bin/env python3
"""Find unmatched units whose retail body is the same shape as an already matched unit.

The split asm exists for every unit, matched or not. Two units whose instruction sequences are
identical after masking symbol names are the same source with different names, so the matched
unit's source is a template: rename the symbols and the body lands. This is a stronger test than
a byte twin (it allows different relocation targets) and it costs one pass over the corpus.

    python3 tools/w_r2p3_clone.py --min-bytes 32
    python3 tools/w_r2p3_clone.py --show main:fn_801BBB6C
"""
from __future__ import annotations

import argparse
import collections
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def _bt(conn):
    """A shared project database has several writers; a busy writer must wait, not fail."""
    conn.execute("PRAGMA busy_timeout=600000")
    return conn
DB = ROOT / "scratch" / "data" / "project.db"
BASE = ROOT / "build" / "GF7E01"

LINE = re.compile(r"/\* [0-9A-F]{8} [0-9A-F]{8}\s+[0-9A-F ]{11} \*/\t(.*)")
SYM = re.compile(r"(lbl_|fn_|jobj_|data_|__|\$)[0-9A-Za-z_.$]*")


def asm_path(module: str, stem: str) -> Path:
    return (BASE / "asm" / f"{stem}.s") if module == "main" else (
        BASE / module / "asm" / f"{stem}.s")


def skeleton(module: str, stem: str) -> str:
    p = asm_path(module, stem)
    if not p.is_file():
        return ""
    out = []
    for line in p.read_text(errors="replace").splitlines():
        m = LINE.search(line)
        if not m:
            continue
        ins = m.group(1)
        ins = re.sub(r"\.L_[0-9A-F]+", "L", ins)
        ins = re.sub(r"(lbl_|fn_|jobj_|data_)[0-9A-Za-z_.]+", "S", ins)
        ins = re.sub(r"@(sda21|ha|l|h)", "@R", ins)
        ins = re.sub(r"0x[0-9A-F]+", "H", ins)
        out.append(ins)
    return "\n".join(out)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--min-bytes", type=int, default=16)
    ap.add_argument("--show", default="")
    ap.add_argument("--limit", type=int, default=40)
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB, timeout=600)
    _bt(conn)
    matched = collections.defaultdict(list)
    for module, name, size in conn.execute(
            "SELECT module, name, text_size FROM unit WHERE status='matched'"):
        if size and size >= a.min_bytes:
            matched[skeleton(module, name)].append((module, name, size))
    print(f"matched skeletons: {len(matched)} from "
          f"{sum(len(v) for v in matched.values())} units", flush=True)
    units = [r[0] for r in conn.execute("SELECT unit FROM w_r2p3_unit ORDER BY ord")]
    hits = []
    for unit in units:
        module, _, stem = unit.partition(":")
        if not stem:
            module, stem = "main", unit
        sk = skeleton(module, stem)
        if not sk:
            continue
        if sk in matched:
            donor = matched[sk][0]
            hits.append((unit, donor[0] + ":" + donor[1], donor[2]))
    print(f"clone hits in slice: {len(hits)}, "
          f"{sum(h[2] for h in hits)} B", flush=True)
    now = time.time()
    conn.execute("CREATE TABLE IF NOT EXISTS w_r2p3_clone "
                 "(unit TEXT PRIMARY KEY, donor TEXT, bytes INTEGER, ts REAL)")
    conn.executemany("INSERT OR REPLACE INTO w_r2p3_clone VALUES (?,?,?,?)",
                     [(u, d, b, now) for u, d, b in hits])
    conn.commit()
    for h in sorted(hits, key=lambda x: -x[2])[: a.limit]:
        print(h)
    if a.show:
        module, _, stem = a.show.partition(":")
        if not stem:
            module, stem = "main", a.show
        sk = skeleton(module, stem)
        print("skeleton:", sk.replace("\n", " | ")[:800])
        for d in matched.get(sk, [])[:5]:
            print("  donor", d)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
