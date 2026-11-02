#!/usr/bin/env python3
"""Twin finder: group unmatched units whose retail bodies are the same instruction
sequence with only branch displacements, immediates and relocation targets differing.

    python3 tools/w_extmid_twins.py --blocker extab --min-bytes 400 --max-bytes 3000

Prints groups (size == instruction count, shared mnemonic stream) with the units in each,
so one authored body templates the rest. `--members <n>` prints the per-unit relocs and
immediate differences for one group so the template can be instantiated.
"""
from __future__ import annotations

import argparse
import hashlib
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DB = ROOT / "scratch" / "data" / "project.db"
ASM = ROOT / "build" / "GF7E01" / "asm"
LINE = re.compile(r"\*/\s+(\S+)\s*(.*?)\s*$")


def body(unit: str) -> list[tuple[str, str]]:
    p = ASM / f"{unit}.s"
    if not p.is_file():
        return []
    out = []
    inside = False
    for line in p.read_text(errors="replace").splitlines():
        if line.startswith(".fn "):
            inside = True
            continue
        if line.startswith(".endfn"):
            inside = False
            continue
        if not inside:
            continue
        m = LINE.search(line)
        if m:
            out.append((m.group(1), m.group(2)))
    return out


LOOSE = False


def sig(insns: list[tuple[str, str]]) -> str:
    # mnemonic + operand shape (registers kept, immediates/displacements blanked)
    parts = []
    for mn, ops in insns:
        if LOOSE:
            parts.append(mn)
            continue
        shape = re.sub(r"-?(0x)?[0-9A-Fa-f]+", "#", ops)
        parts.append(f"{mn} {shape}")
    return hashlib.sha1("\n".join(parts).encode()).hexdigest()[:16]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--blocker", default=None)
    ap.add_argument("--module", default=None)
    ap.add_argument("--min-bytes", type=int, default=0)
    ap.add_argument("--max-bytes", type=int, default=1 << 30)
    ap.add_argument("--min-size", type=int, default=2)
    ap.add_argument("--members", default=None)
    ap.add_argument("--loose", action="store_true",
                    help="group on the mnemonic stream only (registers ignored)")
    a = ap.parse_args(argv)
    global LOOSE
    LOOSE = a.loose
    conn = sqlite3.connect(DB)
    q = ("select u.module, u.name, u.text_size, a.blocker from unit u"
         " left join wall_atlas_unit a on a.module=u.module and a.unit=u.name"
         " where u.status!='matched' and u.text_size between ? and ?")
    params: list = [a.min_bytes, a.max_bytes]
    if a.blocker:
        q += " and a.blocker=?"
        params.append(a.blocker)
    if a.module:
        q += " and u.module=?"
        params.append(a.module)
    rows = conn.execute(q, params).fetchall()
    groups: dict[str, list] = {}
    for module, name, size, blocker in rows:
        ins = body(name)
        if not ins:
            continue
        groups.setdefault(sig(ins), []).append((module, name, size, blocker, len(ins)))
    multi = {k: v for k, v in groups.items() if len(v) >= a.min_size}
    order = sorted(multi.values(), key=lambda g: (-len(g), g[0][2]))
    print(f"units scanned={len(rows)} groups>= {a.min_size}: {len(multi)}"
          f" units in groups: {sum(len(g) for g in order)}")
    for g in order[:40]:
        print(f"--- {len(g)} units, {g[0][4]} insns, {g[0][2]}B  {g[0][0]}:{g[0][1]}"
              f" wall={g[0][3]}")
        for m, n, s, b, k in g:
            print(f"      {m}:{n} {s}B {b}")
    if a.members:
        target = [g for g in order if g[0][1] == a.members or
                  any(x[1] == a.members for x in g)]
        if not target:
            print(f"no group containing {a.members}")
            return 1
        for m, n, s, b, k in target[0]:
            print(f"== {m}:{n} {s}B")
            for mn, ops in body(n):
                print(f"   {mn} {ops}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
