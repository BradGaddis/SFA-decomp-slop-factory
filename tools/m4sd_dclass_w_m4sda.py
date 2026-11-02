#!/usr/bin/env python3
"""Classify the residual words of every near-miss m4 body: what KIND of difference is it?

A body that differs only in a 16-bit displacement is a struct-layout fix (measured:
fn_8_D20 was 86.2% with four words differing only in an offset, and closed at 100% after
moving one member). A body whose differing words differ only in the rD/rA fields is a
register-home residual, and a body whose words are the same instruction set in a
different order is a scheduler residual. Separating those three matters because only the
first is routinely closable by editing a type.

    python3 tools/m4sd_dclass_w_m4sda.py --min-pct 50 --jobs 8
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OUT = Path("/var/tmp/w_m4sda/obj/dclass")


def text(obj: Path) -> bytes:
    out = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(obj)]).stdout
    for line in out.splitlines():
        m = re.match(r"\s*\[\s*\d+\]\s+\.text\s+\S+\s+([0-9A-Fa-f]+)\s+([0-9A-Fa-f]+)\s+"
                     r"([0-9A-Fa-f]+)", line)
        if m:
            off, size = int(m.group(2), 16), int(m.group(3), 16)
            return obj.read_bytes()[off:off + size]
    return b""


def classify(r: bytes, c: bytes) -> str:
    """Name the residual: displacement | register | order | mixed | size."""
    if len(r) != len(c):
        return "size"
    rw = [r[i:i + 4] for i in range(0, len(r), 4)]
    cw = [c[i:i + 4] for i in range(0, len(c), 4)]
    diff = [(i, a, b) for i, (a, b) in enumerate(zip(rw, cw)) if a != b]
    if not diff:
        return "exact"
    if len(diff) == len(rw):
        return "mixed"
    kinds = set()
    for _i, a, b in diff:
        if a[:2] == b[:2] and a[2:] != b[2:]:
            kinds.add("displacement")     # same opcode, different 16-bit field
        elif a[2:] == b[2:] and a[:2] != b[:2]:
            kinds.add("register")         # same 16-bit field, different rD/rA/opcode bits
        else:
            kinds.add("other")
    if kinds == {"displacement"}:
        # an order-only residual keeps the same multiset of words
        return "displacement"
    if kinds == {"register"}:
        same = sorted(w.hex() for w in rw) == sorted(w.hex() for w in cw)
        return "order" if same else "register"
    if "other" in kinds and sorted(w.hex() for w in rw) == sorted(w.hex() for w in cw):
        return "order"
    return "mixed"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--min-pct", type=float, default=50.0)
    ap.add_argument("--db", default=str(DB))
    ap.add_argument("--jobs", type=int, default=8)
    a = ap.parse_args(argv)

    con = sqlite3.connect(a.db)
    con.executescript("""
    create table if not exists m4sd_residual (
      unit text primary key, pct real, diff_words int, words int, klass text,
      displacement int, register int, other int, ts real);""")
    rows = con.execute(
        "select unit,best_src,best_compiler,best_flags,def_best,sd0_best,diff_words from m4sd_unit "
        "where def_best >= ? or sd0_best >= ? order by max(def_best,sd0_best) desc", (a.min_pct, a.min_pct)).fetchall()
    print(f"{len(rows)} near-miss units at >= {a.min_pct}%")
    OUT.mkdir(parents=True, exist_ok=True)

    def one(row) -> tuple | None:
        unit, src, comp, flags, d_, s_, _dw = row
        pct = max([v for v in (d_, s_) if v is not None] or [0.0])
        if not src:
            return None
        rt = text(Path(f"build/GF7E01/m4/obj/{unit}.o"))
        obj = OUT / f"{unit}.o"
        ok, _ = M.build(Path(src), obj, comp or "GC/1.3", flags.split())
        if not ok:
            return (unit, pct, None, None, "no-build", 0, 0, 0, time.time())
        c = text(obj)
        k = classify(rt, c)
        rw = [rt[i:i + 4] for i in range(0, len(rt), 4)]
        cw = [c[i:i + 4] for i in range(0, len(c), 4)]
        n = sum(1 for x, y in zip(rw, cw) if x != y)
        d = sum(1 for x, y in zip(rw, cw)
                if x != y and x[:2] == y[:2] and x[2:] != y[2:])
        rg = sum(1 for x, y in zip(rw, cw)
                 if x != y and x[2:] == y[2:] and x[:2] != y[:2])
        return (unit, pct, len(rw), n, k, d, rg, n - d - rg, time.time())

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        res = [r for r in ex.map(one, rows) if r]
    con.executemany("insert or replace into m4sd_residual values (?,?,?,?,?,?,?,?,?)", res)
    con.commit()
    for r in sorted(res, key=lambda x: (x[4] or "", -(x[1] or 0))):
        print(f"  {r[0]:16s} {r[1]:6.2f}% diff {r[3]}/{r[2]}  {r[4]:12s} "
              f"disp={r[5]} reg={r[6]} other={r[7]}")
    print("classes:", json.dumps(
        {k: sum(1 for r in res if r[4] == k) for k in sorted({r[4] for r in res})}))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
