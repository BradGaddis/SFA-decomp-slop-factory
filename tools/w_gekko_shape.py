#!/usr/bin/env python3
"""Find open units whose whole body has an unambiguous C spelling.

The bottleneck on a 2026-era matching decompilation is not reading the code, it
is agreeing with the compiler on the *shape* of the source: which of two
equivalent statements the optimiser turns into which instruction order.  A body
of two to six instructions usually has exactly one shape, so those units close
on the first attempt; a body with a materialised interior base can absorb an
unbounded amount of guessing.  This tool sorts the queue along that axis.

Recognised shapes (whole unit, nothing else in the listing):

    getter     lwz r3, N(r3); blr                    return obj->field;
    setter     stw r4, N(r3); blr                    obj->field = v;
    tailcall   ...; b target                         return target(args);
    voidret    blr                                   {}
    constant   li r3, N; blr                         return N;

    python3 tools/w_gekko_shape.py --shape getter
    python3 tools/w_gekko_shape.py --json
"""
from __future__ import annotations

import argparse
import importlib.util
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"

_spec = importlib.util.spec_from_file_location(
    "w_gekko_evidence", ROOT / "tools" / "w_gekko_evidence.py")
_ev = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(_ev)
_slice = _ev._slice

LINE_RE = re.compile(r"^\s*/\*\s*[0-9A-Fa-f]{8}\s+[0-9A-Fa-f]{8}\s+"
                     r"[0-9A-Fa-f]{2}(?:\s[0-9A-Fa-f]{2}){3}\s*\*/\s*(\S+)\s*(.*)$")
COND = re.compile(r"^b(c|l)?[a-z]+\b")


def insns(path: Path) -> list[tuple[str, str]]:
    out = []
    for line in path.read_text(errors="replace").splitlines():
        m = LINE_RE.match(line)
        if m:
            out.append((m.group(1), m.group(2).strip()))
    return out


def shape(body: list[tuple[str, str]]) -> str | None:
    mn = [b[0] for b in body]
    if mn == ["blr"]:
        return "voidret"
    if len(mn) == 2 and mn[0] == "lwz" and mn[1] == "blr" \
            and re.match(r"^r3, [0-9a-fx]+\(r3\)$", body[0][1]):
        return "getter"
    if len(mn) == 2 and mn[0] in ("stw", "stb", "sth") and mn[1] == "blr" \
            and re.match(r"^r[45], [0-9a-fx]+\(r3\)$", body[0][1]):
        return "setter"
    if len(mn) == 2 and mn[0].startswith("li") and mn[1] == "blr":
        return "constant"
    if mn and mn[0] in ("li", "lfs") and len(mn) == 2 and mn[1] == "blr":
        return "constant"
    if len(mn) <= 4 and mn and mn[-1].startswith("b") \
            and not mn[-1].startswith("blr") \
            and mn[-1] not in ("bctrl", "bctr"):
        return "tailcall"
    # A leaf that only writes constants into one object: every instruction is a
    # load-immediate, an address build, or a store, and no branch except the
    # final blr.  The statement order is the listing order, so the shape is not
    # ambiguous.
    if 3 <= len(mn) <= 40 and mn[-1] == "blr" \
            and not any(COND.match(m) or m in ("bctr", "bctrl", "bl", "blrl")
                        for m in mn[:-1]) \
            and not any(m.startswith("bl") and m != "blr" for m in mn[:-1]):
        allowed = {"li", "lis", "addi", "stw", "stb", "sth", "lwz", "lbz",
                   "lhz", "slwi", "srwi", "rlwinm", "rlwimi", "or", "mr",
                   "ori", "oris", "andi.", "and", "stfs", "lfs", "nop",
                   "extsb", "extsh", "clrlwi"}
        if all(m in allowed for m in mn[:-1]):
            return "init-store"
    return None


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--shape", default="")
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    states = {(m, n): (s, t) for m, n, s, t in conn.execute(
        "SELECT module, name, status, text_size FROM unit")}
    conn.close()
    queued = _slice.queue_state()
    rows = []
    for mod in _slice.modules():
        for unit, path in _slice.units_in_asm(mod).items():
            key = (mod, unit)
            if key not in states or states[key][0] == "matched":
                continue
            if f"{mod}:{unit}" in queued:
                continue
            body = insns(path)
            s = shape(body)
            if s is None:
                continue
            if a.shape and s != a.shape:
                continue
            rows.append({"unit": f"{mod}:{unit}", "module": mod, "name": unit,
                         "status": states[key][0], "size": states[key][1],
                         "shape": s, "n": len(body),
                         "body": [[m, o] for m, o in body]})
    rows.sort(key=lambda r: (r["n"], r["unit"]))
    if a.json:
        print(json.dumps(rows, indent=1))
        return 0
    from collections import Counter
    print(f"{len(rows)} open units with an unambiguous shape"
          f"  bytes={sum(r['size'] for r in rows)}")
    print("  " + " ".join(f"{k}={v}" for k, v in
                          Counter(r["shape"] for r in rows).most_common()))
    for r in rows:
        print(f"  {r['unit']:<28} {r['status']:<9} {r['size']:>5}b {r['shape']:<9}"
              + " | ".join(f"{m} {o}" for m, o in r["body"]))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
