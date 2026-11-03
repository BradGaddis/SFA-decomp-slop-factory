#!/usr/bin/env python3
"""Score every candidate variant of one unit and print the ranking.

A body is usually a choice between a few source shapes (base-pointer vs direct
member, struct vs byte offset, declaration order).  This runs them in parallel and
records each result, so the wave's time goes to the variants that are close.

    python3 tools/w_relsmall_5_v.py mbg0:fn_19_7E60 /var/tmp/w_relsmall_5/v/*.c
"""
from __future__ import annotations

import argparse
import glob
import json
import sqlite3
import sys
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
WAVE = Path("/var/tmp/w_relsmall_5")


def one(job: dict) -> dict:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    try:
        out = prepare_candidate(job["unit"], job["src"], job.get("compiler"),
                                job.get("flags"), job.get("post", ""))
    except Exception as e:  # noqa: BLE001
        return {"src": job["src"], "built": False, "err": str(e)[-300:]}
    if not out.get("built"):
        return {"src": job["src"], "built": False,
                "err": (out.get("error") or "")[-400:]}
    s = out["score"]
    return {"src": job["src"], "built": True, "pct": s.get("pct"), "ok": s.get("ok"),
            "reloc": s.get("reloc_equal"), "extra": s.get("extra_sections"),
            "first": s.get("first_diff"), "compiler": out["compiler"],
            "flags": " ".join(out["flags"])}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("srcs", nargs="+")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default=None)
    ap.add_argument("--post", default="")
    ap.add_argument("--jobs", type=int, default=4)
    a = ap.parse_args(argv)
    srcs = []
    for s in a.srcs:
        srcs.extend(sorted(glob.glob(s)))
    jobs = [{"unit": a.unit, "src": s, "compiler": a.compiler,
             "flags": a.flags.split() if a.flags else None, "post": a.post} for s in srcs]
    with ProcessPoolExecutor(max_workers=a.jobs) as ex:
        res = list(ex.map(one, jobs))
    c = sqlite3.connect(WAVE / "wave.db")
    c.execute("""create table if not exists try(
        module text, unit text, variant text, pct real, built int, err text, ts real)""")
    module, _, unit = a.unit.partition(":")
    for r in res:
        c.execute("insert into try values(?,?,?,?,?,?,?)",
                  (module, unit, Path(r["src"]).name, r.get("pct") or 0.0,
                   1 if r.get("built") else 0, r.get("err", ""), time.time()))
    c.commit()
    res.sort(key=lambda r: -(r.get("pct") or 0.0))
    for r in res:
        tag = (f'pct={r["pct"]:.2f} first={r["first"]} reloc={r["reloc"]} '
               f'extra={r["extra"]} {r["compiler"]} {r["flags"]}') if r.get("built") \
            else f'BUILD-FAIL {r.get("err","")[-160:]}'
        print(f'{Path(r["src"]).name:28s} {tag}')
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
