#!/usr/bin/env python3
"""Shape-family census over unmatched units: how many bytes one authored body buys.

A skeleton keeps opcodes but masks every immediate, branch target, symbol and
register number. Two units in one group therefore have the identical *statement
shape*; the source that produces one usually produces the other once the
constants and field offsets are retargeted. The clone indexes in this project
keep registers in the key on purpose (they are hunting exact twins), which hides
these looser families.

Reported per group: members, matched members, open members, bytes an authored
template would cover, and the member list. Rows go to sqlite.

    python3 tools/w_main10_families.py --module main --db /var/tmp/w_main10/fam.db
    python3 tools/w_main10_families.py --report --db /var/tmp/w_main10/fam.db --min-bytes 200
"""
from __future__ import annotations

import argparse
import hashlib
import re
import sqlite3
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
INSN = re.compile(r"^/\* [0-9A-Fa-f]{8} [0-9A-Fa-f]{8}\s+([0-9A-Fa-f ]+?)\s*\*/\t(.*)$")
OFF = re.compile(r"-?(?:0x[0-9A-Fa-f]+|\d+)\(")
REG = re.compile(r"\br(\d+)\b")
FREG = re.compile(r"\bf(\d+)\b")
CR = re.compile(r"\bcr(\d)\b")

SCHEMA = """
create table if not exists fam10(
  skel text primary key, instrs int, n_members int, n_matched int, n_open int,
  bytes_open int, members text, open_list text);
"""


def mask(ins: str) -> str:
    op = ins.split(" ", 1)[0]
    rest = ins[len(op):]
    rest = OFF.sub("(", rest)                  # keep the (rN) split below
    rest = re.sub(r"(?<![\w])-?(?:0x[0-9A-Fa-f]+|\d+)(?![\w])", "#", rest)
    rest = REG.sub("r#", rest)
    rest = FREG.sub("f#", rest)
    rest = CR.sub("cr#", rest)
    rest = re.sub(r"\.L_[0-9A-Fa-f]+", "L", rest)
    rest = re.sub(r"(lbl|fn|@|_)[A-Za-z0-9_@]*", "S", rest)
    return op + rest


def skeleton(path: Path) -> tuple[str, int] | None:
    try:
        lines = path.read_text(errors="replace").splitlines()
    except OSError:
        return None
    out = []
    for line in lines:
        m = INSN.match(line)
        if m:
            out.append(mask(m.group(2).strip()))
    if not out:
        return None
    h = hashlib.sha1("\n".join(out).encode()).hexdigest()
    return h, len(out)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="main")
    ap.add_argument("--db", default="/var/tmp/w_main10/fam.db")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--min-bytes", type=int, default=0)
    a = ap.parse_args(argv)
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    units = conn.execute("select name, text_size, status from unit where module=?",
                         (a.module,)).fetchall()
    conn.close()
    groups: dict[str, list] = defaultdict(list)
    n = 0
    for name, size, status in units:
        s = skeleton(ROOT / "build" / "GF7E01" / "asm" / f"{name}.s")
        if not s:
            continue
        n += 1
        groups[s[0]].append((name, size, status, s[1]))
    out = sqlite3.connect(a.db)
    out.executescript(SCHEMA)
    rows = []
    for skel, mem in groups.items():
        if len(mem) < 2:
            continue
        op = [m for m in mem if m[2] != "matched"]
        ma = [m for m in mem if m[2] == "matched"]
        rows.append((skel, mem[0][3], len(mem), len(ma), len(op),
                     sum(m[1] for m in op),
                     ",".join(m[0] for m in mem),
                     ",".join(f"{m[0]}:{m[1]}" for m in op)))
    out.executemany("insert or replace into fam10 values (?,?,?,?,?,?,?,?)", rows)
    out.commit()
    print(f"{n} units, {len(rows)} families with >=2 members")
    if a.report:
        for r in sorted(rows, key=lambda x: -x[5])[:40]:
            print(f"  instrs={r[1]:5d} members={r[2]:3d} matched={r[3]:3d} "
                  f"open={r[4]:3d} bytes_open={r[5]:7d} {r[7][:150]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
