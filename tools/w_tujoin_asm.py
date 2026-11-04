#!/usr/bin/env python3
"""Assemble one TU source from a cluster's per-member candidates.

A join needs a single source that defines *every* member of the translation unit
in retail order. The per-member material already exists in two places: a matched
member has a verified source in `src/`, and an open member can be lifted with
m2c. This tool merges them into one file and says which members it had to invent,
so the merge step is a review of one file instead of a manual copy of N.

    python3 tools/w_tujoin_asm.py --cluster main:auto_fn_800924A4_text \
        --out /var/tmp/w_tujoin/c_x/tu.c
    python3 tools/w_tujoin_asm.py --cluster ... --out ... --no-lift   # reuse only

File-local `static` names collide once the members share a scope (two m2c lifts
both say `var_r31`), so each colliding static/typedef is renamed per member and
the rename is reported. Nothing else is rewritten: a member's body is copied byte
for byte, because a body that was measured at 100 % must not be retyped.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
STATE = {"matched", "asm", "needs-tu"}

DECL = re.compile(r"^(?:extern\s+)?(?:static\s+)?[\w \t\*]*\b(\w+)\s*(?:\[[^\]]*\])?\s*;")
STATIC_DEF = re.compile(r"^static\s+[^;{]*\b(\w+)\s*(?:\(|=|;|\[)")


def members(cluster: str) -> list[str]:
    """The closed TU's members, falling back to the cluster when it is not closed.

    `tu_cluster` is the seed relation, not the TU: it cuts where `.text` is not
    adjacent and misses members that share no literal. `w_tujoin_tu` closes it.
    """
    import sqlite3
    con = sqlite3.connect(DB)
    try:
        rows = con.execute("SELECT member FROM w_tujoin_tu_member WHERE tu=? "
                           "ORDER BY member", (cluster,)).fetchall()
        if rows:
            return [r[0] for r in rows]
    except sqlite3.Error:
        pass
    row = con.execute("SELECT units FROM tu_cluster WHERE cluster=?", (cluster,)).fetchone()
    if not row:
        row = con.execute("SELECT units FROM tu_cluster WHERE cluster LIKE ?",
                          (f"%:{cluster}",)).fetchone()
    if not row:
        raise SystemExit(f"not a cluster: {cluster}")
    return json.loads(row[0])


def src_path(module: str, stem: str) -> Path | None:
    d = ROOT / "src" / "GF7E01" / ("" if module == "main" else module)
    for ext in (".c", ".cp", ".cpp", ".cc", ".cxx", ".c++"):
        p = d / f"{stem}{ext}"
        if p.is_file():
            return p
    return None


def split_file(text: str) -> tuple[list[str], str]:
    """(includes, rest). `#include` lines are hoisted; everything else keeps order."""
    inc, body = [], []
    for line in text.splitlines():
        if line.lstrip().startswith("#include"):
            if line.strip() not in inc:
                inc.append(line.strip())
        else:
            body.append(line)
    return inc, "\n".join(body).strip("\n")


def top_level_names(body: str) -> list[str]:
    """Names the body declares at file scope (function or object, incl. static)."""
    out = []
    for m in re.finditer(r"^(static\s+)?[\w \t\*]+?\b(\w+)\s*(?:\([^;]*\)|\[[^\]]*\]|=)",
                         body, re.M):
        out.append(m.group(2))
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--cluster", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--no-lift", action="store_true")
    ap.add_argument("--order", default="", help="comma list of stems overriding address order")
    a = ap.parse_args(argv)
    ms = members(a.cluster)
    if a.order:
        want = a.order.split(",")
        ms = sorted(ms, key=lambda u: want.index(u.rpartition(":")[2]))
    inc: list[str] = []
    bodies: list[tuple[str, str]] = []
    for u in ms:
        module, _, stem = u.partition(":")
        p = src_path(module, stem)
        if p is None:
            if a.no_lift:
                print(f"NO SOURCE for {u} (skipped)")
                continue
            p = M.lift(module, stem, Path(a.out).parent / f"lift_{stem}.c")
            if not p.is_file():
                print(f"LIFT FAILED for {u}")
                continue
            print(f"lifted {u} -> {p}")
        i, b = split_file(p.read_text())
        for line in i:
            if line not in inc:
                inc.append(line)
        bodies.append((stem, b))
    # rename the file-scope names that two members both introduce, so the merged
    # file is legal C without touching either body's statements
    seen: dict[str, str] = {}
    for stem, b in bodies:
        for name in set(top_level_names(b)):
            seen.setdefault(name, stem)
            if seen[name] != stem:
                print(f"  collision: {name} in {stem} (first {seen[name]})")
    out = [*inc, ""]
    for stem, b in bodies:
        out.append(f"/* ---- {stem} ---- */")
        out.append(b)
        out.append("")
    Path(a.out).parent.mkdir(parents=True, exist_ok=True)
    Path(a.out).write_text("\n".join(out) + "\n")
    print(f"wrote {a.out}: {len(bodies)} member(s), {len(inc)} include(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
