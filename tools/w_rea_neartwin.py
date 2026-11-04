#!/usr/bin/env python3
"""w_rea_neartwin: open units whose retail .text differs from another module's by <= N words.

The exact-twin pass (w_rea_xmod) proves one source installs unchanged.  This is the softer,
still-useful question the same authoring answers with a one-instruction edit: a body whose
relocation-masked .text is within four words of another module's is the same source compiled
into a second build, and its differences are visible in the diff.  Both classes turn one
authoring into several installs, which is the only multiplier left in this repository.

    python3 tools/w_rea_neartwin.py --build [--words 4]
    python3 tools/w_rea_neartwin.py --report
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PROJ = Path(os.environ.get("W_REA_DIR", "/var/tmp/w_rea"))
DB = PROJ / "w_rea.db"
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

from w_rea_xmod import text_and_relocs  # noqa: E402
import match as M  # noqa: E402

SCHEMA = """
CREATE TABLE IF NOT EXISTS neartwin (
    a TEXT, b TEXT, words INTEGER, diff_words INTEGER, masks INTEGER,
    bytes INTEGER, diff_offsets TEXT
);
"""


def masked_words(obj: Path) -> tuple[list[int], list[int], int]:
    text, rel = text_and_relocs(obj)
    b = bytearray(text)
    words = len(b) // 4
    masks = set()
    for off in rel:
        if off + 4 <= len(b):
            b[off:off + 4] = b"\0\0\0\0"
            masks.add(off // 4)
    vals = list(struct.unpack(f">{words}I", bytes(b[:words * 4])))
    return vals, sorted(masks), len(text)


def build(max_words: int) -> int:
    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)
    conn.execute("DELETE FROM neartwin")
    ro = sqlite3.connect(f"file:{ROOT / 'scratch'/'data'/'project.db'}?mode=ro", uri=True)
    queue = ro.execute("SELECT module, unit FROM queue").fetchall()
    ro.close()
    items = []
    for module, unit in queue:
        p = M.unit_paths(module, unit)["retail"]
        if not p.is_file():
            continue
        vals, masks, nbytes = masked_words(p)
        if not vals:
            continue
        items.append((f"{module}:{unit}", module, vals, set(masks), nbytes))
    buckets: dict[tuple[int, int], list] = {}
    for it in items:
        key = (len(it[2]), sum(it[2][:4]) & 0xFFFF)
        buckets.setdefault(key, []).append(it)
    out = []
    for group in buckets.values():
        for i in range(len(group)):
            for j in range(i + 1, len(group)):
                a, b = group[i], group[j]
                if a[1] == b[1]:
                    continue
                d = [k for k in range(len(a[2])) if a[2][k] != b[2][k] and k not in a[3] and k not in b[3]]
                if len(d) <= max_words:
                    out.append((a[0], b[0], len(d),
                                len(a[2]) - len(d), len(a[3]), a[4],
                                json.dumps([4 * k for k in d[:8]])))
    conn.executemany("INSERT INTO neartwin VALUES (?,?,?,?,?,?,?)", out)
    conn.commit()
    seen = {r[0] for r in out} | {r[1] for r in out}
    print(f"pairs: {len(out)}  units involved: {len(seen)}")
    return 0


def report() -> int:
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    for diff, n, tot in conn.execute(
            """SELECT diff_words, COUNT(*), SUM(bytes) FROM neartwin
               GROUP BY diff_words ORDER BY diff_words"""):
        print(f"diff<={diff}: {n} pairs, {tot} bytes")
    print("== best pairs")
    for r in conn.execute(
            """SELECT a, b, diff_words, bytes, diff_offsets FROM neartwin
               ORDER BY diff_words, bytes DESC LIMIT 25"""):
        print(r)
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--build", action="store_true")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--words", type=int, default=4)
    a = ap.parse_args(argv)
    return report() if a.report else build(a.words)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
