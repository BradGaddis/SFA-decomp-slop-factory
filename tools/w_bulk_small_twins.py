#!/usr/bin/env python3
"""w_bulk_small_twins: find open units whose retail .text is byte-identical to an installed one.

The clone tables group by a *normalised instruction stream* and are keyed per module family;
they cannot answer the plain question "is this exact machine code already installed somewhere
in the image". This does, across every module: hash `.text` with the words that carry a
relocation zeroed (so a twin that names a different global still pairs), then pair each open
unit with every installed unit in its hash bucket.

A pair is only a lead, not a result: the template's source names its own symbols, so the body
must be renamed per target. The value is that it tells the lane *which* bodies to author once
and install N times.

    python3 tools/w_bulk_small_twins.py --max-bytes 256
"""
from __future__ import annotations

import argparse
import hashlib
import json
import sqlite3
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

DB = ROOT / "scratch" / "data" / "project.db"
SCHEMA = """
create table if not exists w_bulk_small_twin (
  open_unit text not null, template text not null, bytes int, n_twins int,
  src text, compiler text, flags text, ts real,
  primary key (open_unit, template));
"""


def text_words_and_relocs(obj: Path):
    import match as M
    data = M.section_bytes(obj).get(".text", b"")
    words = list(struct.unpack(f">{len(data) // 4}I", data[: len(data) - len(data) % 4]))
    rel = M.relocations(obj).get(".text", [])
    offs = set()
    for r in rel:
        o = r[0] if isinstance(r, (tuple, list)) else r
        offs.add(int(o) // 4 if int(o) % 4 == 0 and int(o) < len(data) * 4 else int(o))
    for i in offs:
        if 0 <= i < len(words):
            words[i] = 0
    return words, len(data)


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--max-bytes", type=int, default=256)
    a = ap.parse_args()
    import match as M
    c = sqlite3.connect(DB, timeout=120)
    c.executescript(SCHEMA)
    open_units = [f"{m}:{u}" for m, u in c.execute(
        "select module, unit from queue where bytes<=? order by bytes", (a.max_bytes,))]
    c.close()
    # installed set = every source file under src/GF7E01
    installed = []
    for p in (ROOT / "src" / "GF7E01").rglob("*"):
        if p.suffix.lower() not in (".c", ".cp", ".cpp", ".cc"):
            continue
        mod = p.parent.name if p.parent.name != "GF7E01" else "main"
        installed.append(f"{mod}:{p.stem}")
    installed_set = set(installed)
    opens = [u for u in open_units if u not in installed_set]
    print(f"{len(opens)} open, {len(installed_set)} installed", flush=True)
    buckets: dict[str, list[str]] = {}
    for u in installed:
        mod, _, stem = u.rpartition(":")
        p = M.unit_paths(mod, stem)["retail"]
        if not p.is_file():
            continue
        try:
            words, n = text_words_and_relocs(p)
        except Exception:  # noqa: BLE001
            continue
        if not words:
            continue
        h = hashlib.sha1(struct.pack(f">{len(words)}I", *words)).hexdigest()
        buckets.setdefault(h, []).append(u)
    rows = []
    for u in opens:
        mod, _, stem = u.rpartition(":")
        p = M.unit_paths(mod, stem)["retail"]
        if not p.is_file():
            continue
        try:
            words, n = text_words_and_relocs(p)
        except Exception:  # noqa: BLE001
            continue
        if not words:
            continue
        h = hashlib.sha1(struct.pack(f">{len(words)}I", *words)).hexdigest()
        twins = [t for t in buckets.get(h, []) if t != u]
        for t in twins:
            rows.append((u, t, n, len(twins)))
    rows.sort(key=lambda r: (-r[3], r[0]))
    c = sqlite3.connect(DB, timeout=120)
    c.executemany("insert or replace into w_bulk_small_twin "
                  "(open_unit,template,bytes,n_twins,src,compiler,flags,ts) "
                  "values (?,?,?,?,?,?,?,strftime('%s','now'))",
                  [(r[0], r[1], r[2], r[3], "", "", "") for r in rows])
    c.commit()
    seen = {}
    for r in rows:
        seen.setdefault(r[0], []).append(r[1])
    print(f"{len(seen)} open unit(s) with an installed byte-identical twin")
    for u, ts in sorted(seen.items(), key=lambda kv: -len(kv[1]))[:40]:
        print(f"  {u:<34} {len(ts)} twin(s): {', '.join(ts[:4])}")
    c.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
