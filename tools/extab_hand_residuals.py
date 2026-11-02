#!/usr/bin/env python3
"""Classify what the best draft of each unit still gets wrong, from the instruction streams.

A percentage is not actionable across a thousand units: 46% caused by a shifted register
home and 46% caused by a missing call are different problems with different owners. This
compares the retail and candidate instruction streams as multisets and as ordered sequences
and puts each unit in one bucket:

  reg-home      same mnemonics in the same order, only register numbers differ
  sched         same mnemonics, different order (an insert/delete of an equivalent insn)
  structure     the mnemonic multiset itself differs (a body the draft got wrong)
  const-pool    same instructions, an sda21/pool reference instead of a lis/addi pair
  size          candidate and retail .text differ in length

Writes one row per unit into `extab_hand_residual` and prints the distribution.

    python3 tools/extab_hand_residuals.py --best /var/tmp/w_extab5/all/best.json
"""
from __future__ import annotations

import argparse
import collections
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as D  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
EXC = ["-Cpp_exceptions", "on"]

SCHEMA = """
create table if not exists extab_hand_residual (
  ts real, unit text, pct real, compiler text, flags text,
  bucket text, n_retail int, n_cand int, note text)
"""

REG = re.compile(r"\b(r\d+|f\d+)\b")


def norm(ins: str) -> str:
    return REG.sub("R", ins)


def classify(unit: str, module: str, src: Path, comp: str, flags: list[str]) -> dict:
    obj = ROOT / "build" / "scratch" / "extab_hand_try" / f"resid_{unit}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log = M.build(src, obj, comp, flags)
    if not ok:
        return {"bucket": "no-compile", "note": (log or "").strip().splitlines()[-1:][0][:160]
                if log else ""}
    paths = M.unit_paths(module, unit)
    r = D.instructions(paths["retail"])
    c = D.instructions(obj)
    if len(r) != len(c):
        return {"bucket": "size", "n_retail": len(r), "n_cand": len(c),
                "note": "instruction count differs"}
    if [norm(x) for x in r] == [norm(x) for x in c]:
        return {"bucket": "reg-home", "n_retail": len(r), "n_cand": len(c),
                "note": "same instructions and order; register numbers differ"}
    mr = collections.Counter(norm(x).split()[0] for x in r)
    mc = collections.Counter(norm(x).split()[0] for x in c)
    if mr == mc:
        return {"bucket": "sched", "n_retail": len(r), "n_cand": len(c),
                "note": "same mnemonic multiset; order differs"}
    diff = {k: (mr[k], mc[k]) for k in set(mr) | set(mc) if mr[k] != mc[k]}
    return {"bucket": "structure", "n_retail": len(r), "n_cand": len(c),
            "note": json.dumps(dict(sorted(diff.items(),
                                           key=lambda kv: -abs(kv[1][0] - kv[1][1]))[:5]))}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--best", default=str(ROOT / "build/scratch/extab_hand_draft/best.json"))
    a = ap.parse_args(argv)
    rows = json.loads(Path(a.best).read_text())
    conn = sqlite3.connect(DB, timeout=60)
    conn.execute(SCHEMA)
    out = []
    for r in rows:
        src = r.get("src")
        if not r.get("compiler") or not src:
            out.append((r["unit"], "no-compile", 0.0, "", "", "no candidate compiled"))
            continue
        res = classify(r["unit"], r.get("module", "main"), Path(src), r["compiler"],
                       list(r["flags"]))
        out.append((r["unit"], res["bucket"], r.get("pct") or 0.0, r["compiler"],
                    " ".join(r["flags"]), res.get("note", "")))
    conn.executemany(
        "insert into extab_hand_residual values (strftime('%s','now'),?,?,?,?,?,?,?,?)",
        [(u, p, c, f, b, 0, 0, n) for u, b, p, c, f, n in out])
    conn.commit()
    hist = collections.Counter(b for _u, b, *_ in out)
    print(json.dumps({"units": len(out), "buckets": hist.most_common(),
                      "examples": [o for o in out if o[1] == "structure"][:5]}, indent=1))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
