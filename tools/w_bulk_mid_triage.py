#!/usr/bin/env python3
"""Cluster the 257-512 B open slice by the *first* instruction-level divergence.

Prior waves authored one body at a time and averaged 3-15 units. The unit of work here is a
cluster: a set of units whose residual starts with the same (retail opcode, candidate opcode)
pair, so one source construct can be applied to all of them and re-measured together.

Reads scratch/work/w_bulk_mid/slice.db, writes table `cluster` with one row per unit and
`cluster_stat` with the aggregate. Cluster key is

    ins <ret_op> -> <cand_op>     first divergence is a 1:1 substitution
    ins <ret_op>                  candidate omits a retail instruction
    del <cand_op>                 candidate inserts an instruction retail does not have
    reg                           the whole stream is the retail stream with registers renamed
    other                         shaped diff that does not reduce to one instruction

    python3 tools/w_bulk_mid_triage.py            # rebuild tables + print the table
"""
from __future__ import annotations

import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "work" / "w_bulk_mid" / "slice.db"

SUB = re.compile(r"substitute 1->1 instruction\(s\) at retail\[\d+\]: `\s*(\S+)[^`]*` -> `\s*(\S+)")
INS_RET = re.compile(r"candidate omits 1 instruction\(s\) `\s*(\S+)")
INS_CAND = re.compile(r"candidate inserts 1 instruction\(s\) `\s*(\S+)")


def key(residual: str) -> tuple[str, str]:
    if not residual:
        return ("no-residual", "")
    if residual.startswith("register allocation only"):
        return ("reg", "")
    m = SUB.search(residual)
    if m:
        return (f"ins {m.group(1)}->{m.group(2)}", m.group(0))
    m = INS_RET.search(residual)
    if m:
        return (f"omit {m.group(1)}", m.group(0))
    m = INS_CAND.search(residual)
    if m:
        return (f"add {m.group(1)}", m.group(0))
    if residual.startswith("swap of"):
        return ("swap", residual[:60])
    return ("other", residual[:80])


def main() -> int:
    if not DB.is_file():
        print(f"missing {DB}", file=sys.stderr)
        return 2
    conn = sqlite3.connect(DB)
    conn.execute("drop table if exists cluster")
    conn.execute("""create table cluster(
        module text, unit text, bytes int, pct real, shape real, cls text,
        body_kind text, k text, sample text)""")
    conn.execute("drop table if exists cluster_stat")
    conn.execute("""create table cluster_stat(
        k text primary key, units int, bytes int, avg_pct real,
        modules text, sample text)""")
    rows = conn.execute(
        "select module,unit,bytes,pct_pos,shape,cls,body_kind,residual from slice").fetchall()
    for r in rows:
        k, sample = key(r[7] or "")
        conn.execute("insert into cluster values(?,?,?,?,?,?,?,?,?)",
                     (r[0], r[1], r[2], r[3] or 0, r[4] or 0, r[5], r[6], k, sample))
    conn.execute("""insert into cluster_stat
        select k, count(*), sum(bytes), round(avg(pct),1),
               group_concat(distinct module), min(sample)
        from cluster group by k""")
    conn.commit()
    print(f"{len(rows)} units, "
          f"{conn.execute('select count(*) from cluster_stat').fetchone()[0]} clusters")
    for k, n, b, p, mods, s in conn.execute(
            "select * from cluster_stat order by units desc, k limit 40"):
        print(f"{n:4d} {b:7d} {p:6.1f}  {k:34s} {mods[:28]:28s} | {s[:70]}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
