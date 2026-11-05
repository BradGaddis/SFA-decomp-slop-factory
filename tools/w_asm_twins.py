#!/usr/bin/env python3
"""Find retail twins of a transcribed unit: another unit whose instruction stream
is the same once register numbers are erased.

A transcribed block is often not unique code. If the same body already exists in
the tree as a matched C unit, the reconstruction is a rename, not a rewrite, and
`w_asm_twins` says which one. The shape key keeps mnemonics, branch-relative
structure and memory displacements (so a different offset is a different body)
and erases only the register file assignment.

    python3 tools/w_asm_twins.py --queue
    python3 tools/w_asm_twins.py --unit mb10a:fn_18_3C94
"""
from __future__ import annotations

import argparse
import hashlib
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
BUILD = ROOT / "build" / "GF7E01"
REG = re.compile(r"\b(?:r|f|cr|vs)\d+\b")
INS = re.compile(r"^\s*(?:/\*[^*]*\*/\s*)?([a-z][a-z0-9._]*)\s*(.*)$")


def shape_key(asm_text: str) -> str:
    toks = []
    for ln in asm_text.splitlines():
        s = ln.strip()
        s = re.sub(r"^/\*.*?\*/\s*", "", s)
        if not s or s.startswith((".", "#")) or s.endswith(":") or s.startswith("//"):
            continue
        if s.startswith((".fn", ".endfn", ".text", ".balign", ".include", ".file")):
            continue
        m = INS.match(s)
        if not m:
            continue
        op, rest = m.group(1), m.group(2)
        if op in (".fn", ".endfn"):
            continue
        rest = re.sub(r"\b\.L_[0-9A-Fa-f]+\b", "L", rest)
        toks.append(f"{op} {rest}".strip())
    return hashlib.sha1("\n".join(toks).encode()).hexdigest(), len(toks)


def arm_files() -> dict[tuple[str, str], Path]:
    out = {}
    for p in BUILD.glob("*/asm/*.s"):
        out[(p.parent.parent.name, p.stem)] = p
    for p in BUILD.glob("asm/*.s"):
        out[("main", p.stem)] = p
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", nargs="*")
    ap.add_argument("--queue", action="store_true")
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    status = {(m, n): s for m, n, s in conn.execute(
        "select module, name, status from unit")}
    src_of = {(m, n): c for m, n, c in conn.execute(
        "select module, name, c_path from unit")}
    files = arm_files()
    keys = {}
    for key, p in files.items():
        try:
            keys.setdefault(shape_key(p.read_text(errors="replace")), []).append(key)
        except OSError:
            continue
    if a.queue:
        rows = list(conn.execute(
            "select unit from asm_triage where verdict != 'legitimate'"))
        targets = [tuple(r[0].split(":", 1)) for r in rows]
    else:
        targets = [tuple(u.split(":", 1)) for u in a.unit]
    for tgt in targets:
        p = files.get(tgt)
        if p is None:
            print(f"{tgt}: no asm")
            continue
        k, n = shape_key(p.read_text(errors="replace"))
        twins = [t for t in keys.get((k, n), []) if t != tgt]
        tag = ", ".join(f"{m}:{t}({status.get((m, t), '?')})" for m, t in twins)
        print(f"{tgt[0]}:{tgt[1]:<14} insn={n:<4} twins: {tag or '-'}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
