#!/usr/bin/env python3
"""Group the main <1 KB band by *masked* body: same source, different constants.

`clone_index` proves twin pairs against a matched donor; this asks the cheaper and more
useful question for an authoring wave - which *unmatched* band units are the same body as
each other. Two units whose instruction stream is identical once immediates, symbol names
and branch displacements are masked were produced by one piece of source with different
constants, so one reconstruction closes both (or all) of them.

    python3 tools/w_mainsmall_dups.py --min-members 2 --min-bytes 100
    python3 tools/w_mainsmall_dups.py --json /var/tmp/w_mainsmall/dups.json
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"


def masked(module: str, unit: str, exact: bool = False) -> tuple[str, int] | None:
    try:
        text = M.unit_paths(module, unit)["asm"].read_text(errors="replace")
    except OSError:
        return None
    ops = []
    for line in text.splitlines():
        if "*/" not in line:
            continue
        ins = line.split("*/", 1)[1].strip()
        if not ins:
            continue
        op, _, rest = ins.partition(" ")
        if exact:
            # branch targets are the only thing two identical bodies cannot share: they are
            # addresses. Keep every immediate and symbol name, so a group is one source.
            rest = re.sub(r"\.L_[0-9A-Fa-f]+", "L", rest)
            ops.append(op + " " + re.sub(r"\s+", "", rest))
            continue
        rest = re.sub(r"[-+]?0x[0-9A-Fa-f]+", "I", rest)
        rest = re.sub(r"[-+]?\d+", "I", rest)
        rest = re.sub(r"[A-Za-z_][\w@.]*", "S", rest)
        rest = re.sub(r"\s+", "", rest)
        ops.append(op + " " + rest)
    if not ops:
        return None
    return "|".join(ops), len(ops)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--min-members", type=int, default=2)
    ap.add_argument("--min-bytes", type=int, default=0)
    ap.add_argument("--max-bytes", type=int, default=1024)
    ap.add_argument("--json")
    ap.add_argument("--exact", action="store_true")
    a = ap.parse_args(argv)
    c = sqlite3.connect(DB)
    rows = c.execute(
        "select unit,bytes from queue where module='main' and bytes between ? and ? "
        "order by bytes desc", (a.min_bytes, a.max_bytes)).fetchall()
    groups: dict[str, list] = defaultdict(list)
    for unit, size in rows:
        m = masked("main", unit, a.exact)
        if m:
            groups[m[0]].append({"unit": unit, "bytes": size, "words": m[1]})
    out = [{"members": v, "bytes": sum(m["bytes"] for m in v)}
           for v in groups.values() if len(v) >= a.min_members]
    out.sort(key=lambda g: -g["bytes"])
    for g in out:
        print(f"{g['bytes']:>6}B {len(g['members'])}u  " +
              " ".join(f"{m['unit']}({m['bytes']})" for m in g["members"]))
    members = sum(len(g["members"]) for g in out)
    print(f"# {len(out)} group(s), {members} units, {sum(g['bytes'] for g in out)} B")
    if a.json:
        Path(a.json).write_text(json.dumps(out, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
