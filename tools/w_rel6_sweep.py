#!/usr/bin/env python3
"""w_rel6: re-measure recorded REL candidates across every shipped compiler and a few flag sets.

Stored percentages were measured under one compiler and one recipe. A body that is one
register home away from exact can be exact under a different CodeWarrior build, and the
installer's own preflight (handlers.lanes.prepare_candidate, including the post chain) is
the only measurement that predicts an install, so this drives that path directly.

    python3 tools/w_rel6_sweep.py --units m4,m8,m9 --min-len-equal --jobs 4 \
        --out /var/tmp/w_rel6/sweep.json

Writes /var/tmp/w_rel6/sweep.db with one row per (unit, src, compiler, flagset) and a
hits table for pct==100 with equal relocations and matching sections.
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path("/var/home/brad/Projects/starfox-decomp-v5")
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
DB = ROOT / "scratch" / "data" / "project.db"
OUT = Path("/var/tmp/w_rel6")

FLAGSETS = [
    None,                                   # module recipe (-O4,p -sdata 0 -sdata2 0)
    ["-O4,p", "-opt", "noloop"],
    ["-O4,p", "-Cpp_exceptions", "off"],
    ["-O4,p", "-opt", "nocse"],
    ["-O3,p"],
    ["-O4,s"],
]


def candidates(modules: list[str], len_equal: bool) -> list[dict]:
    """One source per open unit: the recorded row with the best text percentage."""
    import match as M  # noqa: PLC0415

    conn = sqlite3.connect(DB)
    conn.row_factory = sqlite3.Row
    open_u = {(m, n): ts for n, m, ts in conn.execute(
        "select name,module,text_size from unit where status!='matched'")}
    best: dict[tuple, dict] = {}
    tables = [
        ("wide_score", "src", "pct", "rt_len", "cand_len"),
        ("lift_score", "src", "pct", None, None),
        ("relm_rescore", "best_src", "best_pct", None, None),
        ("w_pool_score", "src", "pct", None, None),
        ("w_m89_measure", "src", "pct", "retail_size", "cand_size"),
    ]
    for tab, scol, pcol, rlen, clen in tables:
        cols = {r[1] for r in conn.execute(f"pragma table_info({tab})")}
        if not {scol, pcol, "unit", "module"} <= cols:
            continue
        for r in conn.execute(f"select * from {tab} where module in ('m4','m8','m9')"):
            d = dict(r)
            key = (d["module"], d["unit"])
            if key[0] not in modules or key not in open_u:
                continue
            p = d.get(pcol)
            if p is None:
                continue
            if p <= 1.01:
                p *= 100.0
            src = d.get(scol)
            if not src or not Path(src).is_file():
                continue
            if len_equal and rlen and clen and d.get(rlen) != d.get(clen):
                continue
            prev = best.get(key)
            if prev is None or p > prev["pct"]:
                best[key] = {"module": key[0], "unit": key[1], "src": src,
                             "compiler": d.get("compiler"), "pct": p,
                             "flags": d.get("flags")}
    return list(best.values())


def one(job: dict) -> dict:
    import match as M  # noqa: PLC0415
    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    unit = f"{job['module']}:{job['unit']}"
    comp, flags = job["compiler"], job["flags"]
    if isinstance(flags, str):
        flags = flags.split()
    try:
        out = prepare_candidate(unit, job["src"], comp, flags)
    except Exception as exc:  # noqa: BLE001
        return {**job, "compiler": comp, "flagset": job.get("flagset"),
                "built": 0, "pct": 0.0, "err": str(exc)[:300]}
    if not out.get("built"):
        return {**job, "compiler": comp, "flagset": job.get("flagset"),
                "built": 0, "pct": 0.0, "err": (out.get("error") or "")[-300:]}
    sc = out["score"]
    obj = Path(out["obj"])
    mod, _, stem = unit.partition(":")
    diff = []
    if sc.get("pct") == 100.0:
        import unit_sections as US  # noqa: PLC0415
        retail = M.unit_paths(mod, stem)["retail"]
        diff = US.compare(mod, stem, obj, retail)
    return {**job, "compiler": out.get("compiler"), "flagset": job.get("flagset"),
            "built": 1, "pct": sc.get("pct") or 0.0,
            "reloc_equal": sc.get("reloc_equal"), "sections": diff,
            "extra": sc.get("extra_sections"), "err": ""}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="m4,m8,m9")
    ap.add_argument("--min-len-equal", action="store_true")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--out", default=str(OUT / "sweep.json"))
    a = ap.parse_args(argv)
    os.environ.setdefault("MWCC_TMP", str(OUT / "tmp"))
    (OUT / "tmp").mkdir(parents=True, exist_ok=True)
    mods = [m.strip() for m in a.units.split(",") if m.strip()]
    cands = candidates(mods, a.min_len_equal)
    if a.limit:
        cands = cands[: a.limit]
    print(f"{len(cands)} candidate sources", flush=True)
    jobs = []
    for c in cands:
        for fs in range(len(FLAGSETS)):
            jobs.append({**c, "flagset": fs, "flags": FLAGSETS[fs] if FLAGSETS[fs] else c.get("flags")})
    rows = []
    with ProcessPoolExecutor(max_workers=a.jobs) as ex:
        for i, r in enumerate(ex.map(one, jobs, chunksize=1)):
            rows.append(r)
            if r.get("built") and r["pct"] >= 99.999 and r.get("reloc_equal") and not r.get("sections"):
                print("HIT", r["module"], r["unit"], r["compiler"], r["flagset"],
                      r["src"], flush=True)
            if (i + 1) % 200 == 0:
                print(f"  {i + 1}/{len(jobs)}", flush=True)
    Path(a.out).write_text(json.dumps(rows, indent=0) + "\n")
    hits = [r for r in rows if r.get("built") and r["pct"] >= 99.999
            and r.get("reloc_equal") and not r.get("sections")]
    print(f"done: {len(hits)} exact")
    for r in hits:
        print(" ", r["module"], r["unit"], r["compiler"], r["src"])
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
