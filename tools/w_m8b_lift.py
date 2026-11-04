#!/usr/bin/env python3
"""Stage 1 of wave w_m8b: lift every unit in the slice with m2c, compile it under the
module recipe, and record the score plus the word-level diff position.

Writing every attempt to a local sqlite (w_m8b.db) makes the next pass cost one query
instead of one rebuild: the near misses are ranked by how few words differ, and the
first-difference offset tells the finishing pass where to look.

    python3 tools/w_m8b_lift.py --list /tmp/opencode/m8_b.json --jobs 3
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import subprocess
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

OUT = Path("/var/tmp/w_m8b/b")
DB = Path("/var/tmp/w_m8b/w_m8b.db")
MOD = "m8"
RECIPE = [("GC/1.3", ["-O4,p", "-sdata", "0", "-sdata2", "0"])]


def init() -> None:
    con = sqlite3.connect(DB)
    con.execute("""create table if not exists att(
        unit text, stage text, src text, compiler text, flags text,
        built int, pct real, ok int, reloc int, extra text, first_diff int,
        nwords int, ndiff int, size_c int, size_r int, primary key(unit,stage,compiler,flags))""")
    con.commit()
    con.close()


def ins(row: tuple) -> None:
    con = sqlite3.connect(DB, timeout=60)
    con.execute("insert or replace into att values(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)", row)
    con.commit()
    con.close()


def one(job: tuple[str, str, str]) -> dict:
    unit, stage, src = job
    res = {"unit": unit, "stage": stage, "src": src}
    for comp, flags in RECIPE:
        obj = OUT / "obj" / f"{unit}.o"
        obj.parent.mkdir(parents=True, exist_ok=True)
        ok, log = M.build(Path(src), obj, comp, flags)
        if not ok:
            ins((unit, stage, src, comp, " ".join(flags), 0, 0.0, 0, 0, "",
                 -1, 0, 0, 0, 0))
            res["built"] = False
            res["err"] = (log or "").strip().splitlines()[-1][:200] if log.strip() else "?"
            return res
        retail = M.unit_paths(MOD, unit)["retail"]
        for tool in ("jumptable_sym.py", "pool_sym.py"):
            p = ROOT / "tools" / tool
            if p.is_file():
                subprocess.run([sys.executable, str(p), str(obj), str(retail)],
                               capture_output=True, check=False)
        r = M.score(MOD, unit, obj)
        tbytes = M.section_bytes(retail).get(".text", b"")
        cbytes = M.section_bytes(obj).get(".text", b"")
        nwords = max(len(tbytes), len(cbytes)) // 4
        ndiff = sum(1 for i in range(nwords)
                    if tbytes[i * 4:i * 4 + 4] != cbytes[i * 4:i * 4 + 4])
        ins((unit, stage, src, comp, " ".join(flags), 1, r["pct"], int(bool(r["ok"])),
             int(bool(r.get("reloc_equal"))), json.dumps(r.get("extra_sections") or []),
             r.get("first_diff", -1), nwords, ndiff, len(cbytes), len(tbytes)))
        res.update(built=True, pct=r["pct"], ok=r["ok"],
                   reloc=bool(r.get("reloc_equal")),
                   extra=r.get("extra_sections") or [],
                   first_diff=r.get("first_diff"), ndiff=ndiff, nwords=nwords)
        return res
    return res


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--list", default="/tmp/opencode/m8_b.json")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--units", nargs="*", help="restrict to these stems")
    ap.add_argument("--lift-only", action="store_true")
    args = ap.parse_args(argv)
    os.environ.setdefault("SFA_NO_RECORD", "1")
    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_m8b/tmp")
    units = json.load(open(args.list)) if Path(args.list).is_file() else []
    if args.units:
        units = [u for u in units if u in set(args.units)]
    init()
    (OUT / "src").mkdir(parents=True, exist_ok=True)
    jobs = []
    for u in units:
        src = OUT / "src" / f"{u}.c"
        if not src.is_file():
            try:
                M.lift(MOD, u, src)
            except SystemExit:
                continue
        if src.is_file():
            jobs.append((u, "lift", str(src)))
    print(f"{len(jobs)} lifted of {len(units)}")
    if args.lift_only:
        return 0
    hits, near = [], []
    with ProcessPoolExecutor(max_workers=args.jobs) as pool:
        for r in pool.map(one, jobs, chunksize=1):
            if r.get("ok"):
                hits.append(r)
                print(f"  HIT {r['unit']} {r['pct']:.2f} {r['compiler'] if 'compiler' in r else ''}")
            elif r.get("built"):
                near.append(r)
                print(f"  ... {r['unit']} {r['pct']:6.2f} ndiff={r['ndiff']}/{r['nwords']}"
                      f" fd={r['first_diff']} reloc={r['reloc']} extra={r['extra']}")
            else:
                near.append(r)
                print(f"  XXX {r['unit']} {r.get('err')}")
    near.sort(key=lambda r: (r.get("ndiff") or 10**9))
    (OUT / "stage1.json").write_text(json.dumps({"hits": hits, "near": near[:400]}, indent=1))
    print(f"{len(hits)} exact of {len(jobs)}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
