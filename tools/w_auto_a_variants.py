#!/usr/bin/env python3
"""Harvest every body variant this project already wrote for w_auto_a's slice.

Eleven thousand candidate sources for these 108 units are sitting in /var/tmp from
earlier waves. Until an hour ago none of the *exact* ones could install, because the
registered recipe lacked `-Cpp_exceptions on` and the compile dropped retail's extab,
so a byte-exact body still failed the gate. Those bodies are the cheapest closes in the
slice: measure each under the registered recipe, keep the exact ones, and keep the best
word-match for the rest so the next attempt starts from the nearest body.

    python3 tools/w_auto_a_variants.py [--jobs 3] [--unit U ...]

Writes exact hits to /var/tmp/w_auto_a/exact/<unit>.<ext> and the ranking to
scratch/data/project.db:w_auto_a_variant.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import sqlite3
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
os.environ.setdefault("SFA_NO_RECORD", "1")

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
EXACT = Path("/var/tmp/w_auto_a/exact")
SCHEMA = """
create table if not exists w_auto_a_variant (
  unit text, src text, pct real, same int, words int, ts real);
"""


def text_of(obj: Path) -> bytes:
    try:
        return M.section_bytes(obj).get(".text", b"")
    except Exception:  # noqa: BLE001
        return b""


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--unit", nargs="*")
    ap.add_argument("--min-pct", type=float, default=0.0)
    a = ap.parse_args(argv)
    idx = json.load(open("/var/tmp/w_auto_a/variants.json"))
    units = a.unit or list(idx)
    EXACT.mkdir(parents=True, exist_ok=True)
    os.makedirs("/var/tmp/w_auto_a/tmp", exist_ok=True)
    conn = sqlite3.connect(DB)
    conn.execute(SCHEMA)

    def job(args: tuple[str, str, str]) -> tuple:
        unit, src, retail_hex = args
        retail = bytes.fromhex(retail_hex)
        suffix = Path(src).suffix.lower()
        comp = "GC/1.3"
        flags = ["-Cpp_exceptions", "on"]
        obj = Path("/var/tmp/w_auto_a/tmp") / f"{hashlib.sha1((src + unit).encode()).hexdigest()[:12]}.o"
        ok, _ = M.build(Path(src), obj, comp, flags)
        if not ok:
            return (unit, src, 0.0, 0, len(retail) // 4, time.time())
        cand = text_of(obj)
        tw = len(retail) // 4
        same = sum(1 for i in range(0, min(len(cand), len(retail)), 4)
                   if cand[i:i + 4] == retail[i:i + 4])
        pct = 100.0 * same / tw if tw else 0.0
        return (unit, src, pct, same, tw, time.time())

    best: dict[str, tuple] = {}
    exact: dict[str, str] = {}
    for unit in units:
        srcs = idx.get(unit, [])
        seen = set()
        work = []
        retail = M.section_bytes(M.unit_paths("main", unit)["retail"]).get(".text", b"")
        rh = retail.hex()
        for s in srcs:
            try:
                h = hashlib.sha1(Path(s).read_bytes()).hexdigest()
            except OSError:
                continue
            if h in seen:
                continue
            seen.add(h)
            work.append((unit, s, rh))
        rows = []
        with ThreadPoolExecutor(max_workers=a.jobs) as ex:
            for r in ex.map(job, work):
                rows.append(r)
        conn.executemany("insert into w_auto_a_variant values (?,?,?,?,?,?)", rows)
        conn.commit()
        for r in rows:
            if unit not in best or r[2] > best[unit][2]:
                best[unit] = r
            if r[2] >= 100.0:
                ext = Path(r[1]).suffix.lower()
                keep = EXACT / f"{unit}{ext}"
                if not keep.is_file():
                    keep.write_bytes(Path(r[1]).read_bytes())
                exact.setdefault(unit, str(keep))
        b = best[unit]
        print(f"{unit}: {len(rows)} unique variants, best {b[2]:.2f}% ({b[1]})", flush=True)
    print(f"\nEXACT: {len(exact)}")
    for u, p in sorted(exact.items()):
        print(f"  {u} -> {p}")
    json.dump(exact, open("/var/tmp/w_auto_a/exact.json", "w"), indent=1)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
