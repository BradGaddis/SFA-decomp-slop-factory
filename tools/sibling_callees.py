#!/usr/bin/env python3
"""Find matched style anchors for the open units a lane holds, by callee/reloc signature.

Why: the winning move on a stuck unit is to copy the *idiom* of a matched function that
calls the same callees (lane313 closed m8:fn_11_3A150 by copying the inlined-sqrt idiom of
the matched main:fn_8002FADC and m8:fn_11_415E8).  near_body compares masked words; this
compares the relocation target SET, which survives a different schedule or register colour.

    python3 tools/sibling_callees.py --units m8:fn_11_3A150,m4:fn_8_50930
    python3 tools/sibling_callees.py --lane lane313 --min 0.45
"""
from __future__ import annotations

import argparse
import glob
import json
import re
import sqlite3
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch/data/project.db"


def reloc_set(obj: Path) -> set[str]:
    out = subprocess.run(["llvm-objdump", "-r", str(obj)],
                         capture_output=True, text=True).stdout
    names = set()
    for line in out.splitlines():
        m = re.search(r"R_PPC_\w+\s+(\S+)", line)
        if m:
            n = m.group(1).split("+")[0]
            if n.startswith(("fn_", "lbl_")):
                names.add(n)
    return names


def load() -> tuple[dict, dict]:
    con = sqlite3.connect(DB)
    status = {(m, n): s for m, n, s in
              con.execute("select module,name,status from unit")}
    con.close()
    sig = {}
    for p in glob.glob(str(ROOT / "build/GF7E01/*/obj/*.o")):
        parts = p.split("/")
        sig[(parts[-3], parts[-1][:-2])] = reloc_set(Path(p))
    return status, sig


def main(argv=None) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="")
    ap.add_argument("--lane", default="")
    ap.add_argument("--min", type=float, default=0.45)
    ap.add_argument("--top", type=int, default=3)
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)
    status, sig = load()
    units = [u for u in a.units.split(",") if u]
    if a.lane:
        con = sqlite3.connect(DB)
        for (u,) in con.execute("select unit from lane_claim where lane=?", (a.lane,)):
            units.append(u)
        con.close()
    rows = []
    for u in units:
        mod, _, name = u.partition(":")
        a_set = sig.get((mod, name), set())
        if not a_set:
            continue
        best = []
        for v, b in sig.items():
            if status.get(v) != "matched" or not b:
                continue
            best.append((len(a_set & b) / len(a_set | b), v))
        best.sort(reverse=True)
        best = [{"unit": f"{m}:{n}", "jaccard": round(j, 3)} for j, (m, n) in best[:a.top]
                if j >= a.min]
        rows.append({"unit": u, "callees": len(a_set), "anchors": best})
    if a.json:
        print(json.dumps(rows, indent=1))
    else:
        for r in rows:
            print(r["unit"], "->", ", ".join(f'{x["unit"]}({x["jaccard"]})'
                                             for x in r["anchors"]) or "-")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
