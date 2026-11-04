#!/usr/bin/env python3
"""Rank open units by how cheap their body should be to reconstruct exactly.

A unit is cheap when it is small, has no control flow, no calls and no
special-register or paired-single arithmetic: its body is a straight-line
sequence whose register assignment the optimiser derives from the expression
tree.  A unit is expensive when it branches (the block order and the
compare shapes must be guessed) or calls (the argument home order must be
guessed).

    python3 tools/w_gekko_work.py --max 200
    python3 tools/w_gekko_work.py --module m8 --max 128 --json
"""
from __future__ import annotations

import argparse
import importlib.util
import json
import re
import sqlite3
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"

_spec = importlib.util.spec_from_file_location(
    "w_gekko_evidence", ROOT / "tools" / "w_gekko_evidence.py")
_ev = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(_ev)
_slice = _ev._slice

MNEM_RE = re.compile(r"^\s*/\*\s*[0-9A-Fa-f]{8}\s+[0-9A-Fa-f]{8}\s+"
                     r"[0-9A-Fa-f]{2}(?:\s[0-9A-Fa-f]{2}){3}\s*\*/\s*(\S+)(.*)$")
BRANCH = re.compile(r"^(b|bl|bc|bcl|bdnz|bdz|beq|bne|blt|bge|bgt|ble|bso|bns|"
                    r"blr|bctr|blrl|bctrl)$")
COND = re.compile(r"^b(c|l)?[a-z]+\b")


def profile(path: Path) -> dict:
    n = 0
    branches = calls = floats = special = 0
    mem = 0
    mnems: Counter = Counter()
    for line in path.read_text(errors="replace").splitlines():
        m = MNEM_RE.match(line)
        if not m:
            continue
        mnem = m.group(1)
        mnems[mnem] += 1
        n += 1
        if mnem.startswith("bl") and mnem not in ("blr", "blrl"):
            calls += 1
        elif mnem in ("bctr", "blrl", "bctrl"):
            calls += 1
        elif BRANCH.match(mnem) or COND.match(mnem):
            if mnem not in ("blr",):
                branches += 1
        if re.match(r"^[a-z]+f", mnem) or mnem in ("lfs", "lfd", "stfs", "stfd",
                                                   "fmr", "fcmpo", "fcmpu"):
            floats += 1
        if _ev.classify(mnem) or mnem.startswith("psq_"):
            special += 1
        if mnem.startswith(("lwz", "stw", "lbz", "stb", "lhz", "sth", "addi",
                            "lha", "stmw", "lmw", "lis")):
            mem += 1
    return {"insns": n, "branches": branches, "calls": calls,
            "floats": floats, "special": special, "mem": mem,
            "distinct": len(mnems)}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--max", type=int, default=256)
    ap.add_argument("--module", default="")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--top", type=int, default=60)
    a = ap.parse_args(argv)
    states = {}
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    for mod, name, status, size in conn.execute(
            "SELECT module, name, status, text_size FROM unit"):
        states[(mod, name)] = (status, size)
    conn.close()
    queued = _slice.queue_state()
    rows = []
    for mod in _slice.modules():
        if a.module and mod != a.module:
            continue
        for unit, path in _slice.units_in_asm(mod).items():
            key = (mod, unit)
            if key not in states:
                continue
            status, size = states[key]
            if status == "matched":
                continue
            if f"{mod}:{unit}" in queued:
                continue
            if size > a.max:
                continue
            p = profile(path)
            rows.append({"unit": f"{mod}:{unit}", "module": mod, "name": unit,
                         "status": status, "size": size, "asm": str(path),
                         **p})
    rows.sort(key=lambda r: (r["branches"] + r["calls"], r["size"]))
    if a.json:
        print(json.dumps(rows, indent=1))
        return 0
    print(f"{len(rows)} open units <= {a.max} bytes")
    print(f"  no branch, no call: {sum(1 for r in rows if not r['branches'] and not r['calls'])}")
    for r in rows[:a.top]:
        print(f"  {r['unit']:<30} {r['status']:<9} {r['size']:>5}b"
              f" br={r['branches']:<3} call={r['calls']:<3} flt={r['floats']:<3}"
              f" sp={r['special']:<3} i={r['insns']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
