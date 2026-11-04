#!/usr/bin/env python3
"""Lift this slice fresh from the current split asm and score the lift.

Candidate sources under /var/tmp and /tmp/opencode are shared with every other agent and get
overwritten; a `best_src` recorded an hour ago can measure 5 % today. The asm under
`build/GF7E01/**/asm` is the tree's own artifact, so a lift from it is reproducible. This builds
`/var/tmp/w_part4/cands/<unit>.c` (or module__unit) and measures it, recording into
`w_part4_score` with note='lift'.

    python3 tools/w_part4_lift.py --limit 20 --jobs 3
    python3 tools/w_part4_lift.py main:fn_801B7980 --force
"""
from __future__ import annotations

import argparse
import concurrent.futures as cf
import json
import os
import sqlite3
import sys
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
os.environ.setdefault("SFA_NO_RECORD", "1")
os.environ.setdefault("MWCC_TMP", "/var/tmp/w_part4/tmp")

import match as M  # noqa: E402
from w_part4_sweep import ensure_schema, recipe  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
SLICE = Path("/tmp/opencode/part4.json")
CAND = Path("/var/tmp/w_part4/cands")


def cand_path(unit: str) -> Path:
    module, name = unit.split(":", 1)
    return CAND / (f"{name}.c" if module == "main" else f"{module}__{name}.c")


def lift_one(unit: str, force: bool) -> dict:
    module, name = unit.split(":", 1)
    out = cand_path(unit)
    if not out.is_file() or force:
        M.lift(module, name, out)
    if not out.is_file():
        return {"unit": unit, "lifted": False}
    comp, flags = recipe(module, name)
    retail = M.unit_paths(module, name)["retail"]
    obj = Path(tempfile.mkdtemp(prefix="p4f-", dir="/var/tmp/w_part4")) / f"{name}.o"
    ok, log, used = M.build_like_install(out, obj, comp, M.with_module_flags(module, flags),
                                         retail)
    if not ok:
        return {"unit": unit, "lifted": True, "built": False, "error": log[-300:],
                "compiler": comp, "flags": ",".join(flags), "src": str(out)}
    s = M.score(module, name, obj)
    return {"unit": unit, "lifted": True, "built": True, "pct": s["pct"], "ok": s["ok"],
            "reloc_ok": s.get("reloc_equal"), "compiler": comp,
            "flags": ",".join(used), "first_diff": s.get("first_diff"),
            "src": str(out)}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("units", nargs="*", default=[])
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--force", action="store_true")
    ap.add_argument("--jobs", type=int, default=3)
    a = ap.parse_args(argv)
    want = a.units or json.loads(SLICE.read_text())["units"]
    if a.limit:
        want = want[:a.limit]
    con = sqlite3.connect(DB, timeout=120)
    ensure_schema(con)
    rows = []
    with cf.ThreadPoolExecutor(max_workers=a.jobs) as ex:
        futs = {ex.submit(lift_one, u, a.force): u for u in want}
        for i, fut in enumerate(cf.as_completed(futs), 1):
            r = fut.result()
            rows.append(r)
            if i % 20 == 0:
                print(f"  [{i}/{len(want)}] best so far "
                      f"{max((x.get('pct') or 0) for x in rows):.2f}", flush=True)
    ts = int(time.time())
    for r in rows:
        module, name = r["unit"].split(":", 1)
        con.execute("insert or replace into w_part4_score values "
                    "(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                    (r["unit"], module, name, 0, r.get("src", ""), r.get("compiler", ""),
                     r.get("flags", ""), r.get("pct") or 0.0,
                     1 if r.get("ok") else 0, 1 if r.get("reloc_ok") else 0, "",
                     None, None, None, ts,
                     "lift" if r.get("built") else "lift-nobuild"))
    con.commit()
    rows.sort(key=lambda r: -(r.get("pct") or 0))
    for r in rows[:40]:
        print(f"{(r.get('pct') or 0):6.2f} {r['unit']:<44} {r.get('compiler','')} "
              f"{r.get('flags','')}")
    print(f"lifted exact: {sum(1 for r in rows if r.get('ok'))} of {len(rows)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
