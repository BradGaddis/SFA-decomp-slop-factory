#!/usr/bin/env python3
"""List the TU-join clusters that can actually PASS the join acceptance test.

WHY THIS EXISTS
---------------
`tu_join.py --score` compares the candidate's raw `.text` to the concatenated
retail `.text` and nothing else. Two facts make a cluster unprovable there no
matter how right the open member is, and both cost lanes whole sessions:

  * `gaps != 0` - a unit that is not a member owns bytes inside the cluster's
    text range. The merged block swallows those bytes and dtk refuses the split
    ("Cyclic dependency encountered while resolving link order").
  * a MATCHED member that does not reproduce its own bytes when recompiled
    standalone. The drain installed that member with a post chain
    (reloc_offset_alias / autopost) that rewrites instruction bytes the raw
    compile does not produce - typically a register choice or a branch addend.
    A joined TU is proven by the raw compile, so every such member caps the
    cluster at `<n-1>/<n>` forever.

So before authoring anything, score every MATCHED member of every candidate
cluster on its own with its registered recipe. Clusters whose matched members
are all `1/1 members byte-exact` are the only ones worth an hour of hand work.

    python3 tools/tu_viable.py                    # whole project
    python3 tools/tu_viable.py --module m10       # one module
    python3 tools/tu_viable.py --max-matched 400  # the cheap-join slice
    python3 tools/tu_viable.py --cluster m10:fn_13_6A1C

Exit codes: 0 = at least one viable cluster, 1 = none.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
CONF = ROOT / "config" / "GF7E01"


def load(path: Path) -> dict:
    try:
        return json.loads(path.read_text())
    except Exception:  # noqa: BLE001
        return {}


def recipe(mw: dict, fl: dict, module: str, unit: str, name: str) -> tuple[str, list[str]]:
    compiler = mw.get(unit) or mw.get(name) or "GC/1.3"
    flags = list(fl.get(unit) or fl.get(name) or ["-O4,p"])
    if module != "main":
        # REL modules are compiled with -sdata 0 -sdata2 0 (match.default_flags).
        for f in ("-sdata", "0", "-sdata2", "0"):
            if f not in flags:
                flags.append(f)
    return compiler, flags


def score(mod: str, name: str, cpath: str, compiler: str, flags: list[str]) -> bool:
    cmd = [sys.executable, str(ROOT / "tools" / "tu_join.py"), "--score",
           "--units", f"{mod}:{name}", "--source", str(ROOT / cpath),
           "--compiler", compiler, f"--flags={' '.join(flags)}"]
    p = subprocess.run(cmd, cwd=str(ROOT), capture_output=True, text=True)
    return "1/1 members byte-exact" in (p.stdout or "")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module")
    ap.add_argument("--cluster")
    ap.add_argument("--max-matched", type=int, default=400,
                    help="only clusters whose matched bytes are <= this (join price)")
    ap.add_argument("--min-open", type=int, default=0)
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)

    con = sqlite3.connect(DB, timeout=120)
    sql = """select c.cluster, c.module, c.text_bytes, c.unmatched_bytes, c.units, c.gaps,
                    sum(case when u.status='matched' then u.text_size else 0 end) mb,
                    sum(case when u.status is null or u.status!='matched' then 1 else 0 end) nopen
             from tu_cluster c, json_each(c.units) j
             left join unit u on u.module=c.module and u.name=replace(j.value,c.module||':','')
             where c.unmatched_bytes>0"""
    params: list = []
    if args.module:
        sql += " and c.module=?"
        params.append(args.module)
    if args.cluster:
        sql += " and c.cluster=?"
        params.append(args.cluster)
    sql += " group by c.cluster having nopen>0 order by c.unmatched_bytes asc"
    rows = con.execute(sql, params).fetchall()
    mw, fl = load(CONF / "unit_mw.json"), load(CONF / "unit_flags.json")

    viable, blocked, gaps = [], [], []
    for cl, mod, tb, ub, units, ngaps, mb, nopen in rows:
        if args.max_matched and mb > args.max_matched:
            continue
        if ub < args.min_open:
            continue
        if ngaps:
            gaps.append((cl, ngaps, ub))
            continue
        bad = []
        for m in json.loads(units):
            mm, _, nm = m.rpartition(":")
            mm = mm or "main"
            r = con.execute("select status,c_path from unit where module=? and name=?",
                            (mm, nm)).fetchone()
            if not r or r[0] != "matched" or not r[1]:
                continue
            comp, flags = recipe(mw, fl, mm, m, nm)
            if not score(mm, nm, r[1], comp, flags):
                bad.append(nm)
        (viable if not bad else blocked).append(
            {"cluster": cl, "open_bytes": ub, "matched_bytes": mb,
             "members": nopen, "blocked_members": bad})

    if args.json:
        print(json.dumps({"viable": viable, "blocked": blocked, "gaps": gaps}, indent=1))
    else:
        print(f"VIABLE ({len(viable)}) - every matched member is 1/1 standalone; "
              f"only the open member needs authoring:")
        for v in sorted(viable, key=lambda v: v["open_bytes"]):
            print(f"  {v['cluster']:38s} open {v['open_bytes']:5d} B  "
                  f"matched {v['matched_bytes']:4d} B  members {v['members']}")
        if blocked:
            print(f"\nBLOCKED ({len(blocked)}) - a matched member does not reproduce "
                  f"its own bytes in a raw compile (post-chain dependency):")
            for b in sorted(blocked, key=lambda b: b["open_bytes"]):
                print(f"  {b['cluster']:38s} open {b['open_bytes']:5d} B  "
                      f"blocked: {', '.join(b['blocked_members'])}")
        if gaps:
            print(f"\nGAPS ({len(gaps)}) - another unit owns bytes inside the range; "
                  f"dtk will refuse the split:")
            for g in gaps:
                print(f"  {g[0]:38s} gaps {g[1]}  open {g[2]:5d} B")
    return 0 if viable else 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
