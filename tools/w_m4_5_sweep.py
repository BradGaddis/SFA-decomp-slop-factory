#!/usr/bin/env python3
"""w_m4_5: lift every unmatched unit of a module and score it across a recipe matrix.

This is the wave's survey instrument, not a decompiler. It answers, per unit, "is there
any compiler/flag recipe at which a mechanical lift is already byte-exact, and if not,
how close is the best one and where does it first diverge". Everything is recorded in a
sqlite file under the wave directory so the repair pass reads measurements instead of
recompiling them.

    python3 tools/w_m4_5_sweep.py --module m4 --jobs 8
    python3 tools/w_m4_5_sweep.py --module m4 --units m4:fn_8_42A3C --jobs 1

Exit status is always 0: the sweep's product is a table, not a pass/fail.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

WORK = Path("/var/tmp/w_m4_5")

COMPILERS = ["GC/1.3", "GC/1.2.5n", "GC/2.6", "GC/3.0a3"]

FLAGSETS = [
    ["-O4,p", "-Cpp_exceptions", "off", "-sdata", "0", "-sdata2", "0"],
    ["-O4,p", "-sdata", "0", "-sdata2", "0"],
    ["-O4,p", "-Cpp_exceptions", "off", "-sdata", "0", "-sdata2", "0",
     "-opt", "noloop"],
    ["-O4,p", "-Cpp_exceptions", "off", "-sdata", "0", "-sdata2", "0",
     "-opt", "nocommonsubs"],
]


def _db(path: Path) -> sqlite3.Connection:
    con = sqlite3.connect(path)
    con.execute("""CREATE TABLE IF NOT EXISTS sweep(
        unit TEXT, src TEXT, compiler TEXT, flags TEXT, built INT, pct REAL,
        ok INT, reloc INT, extra TEXT, cand_bytes INT, retail_bytes INT,
        first_diff INT, adj_ok INT, PRIMARY KEY(unit, compiler, flags))""")
    return con


def one(job: tuple) -> dict:
    import match as M  # noqa: PLC0415
    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    module, unit, src = job
    full = f"{module}:{unit}"
    best = None
    for comp in COMPILERS:
        for flags in FLAGSETS:
            try:
                out = prepare_candidate(full, src, comp, flags)
            except Exception as exc:  # noqa: BLE001
                best = best or {"unit": full, "src": src, "built": 0,
                                "compiler": comp, "flags": " ".join(flags),
                                "error": str(exc)[:200]}
                continue
            if not out.get("built"):
                best = best or {"unit": full, "src": src, "built": 0,
                                "compiler": comp, "flags": " ".join(flags),
                                "error": (out.get("error") or "")[-300:]}
                continue
            sc = out["score"]
            row = {"unit": full, "src": src, "built": 1,
                   "compiler": comp, "flags": " ".join(flags),
                   "pct": sc.get("pct") or 0.0, "ok": int(bool(sc.get("ok"))),
                   "reloc": int(bool(sc.get("reloc_equal"))),
                   "extra": json.dumps(sc.get("extra_sections") or []),
                   "first_diff": sc.get("first_diff"),
                   "cand_bytes": sc.get("candidate_bytes"),
                   "retail_bytes": sc.get("retail_bytes"),
                   "adj_ok": 0}
            if best is None or not best.get("built") or row["pct"] > best["pct"]:
                best = row
            if row["ok"]:
                return row
    return best


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="m4")
    ap.add_argument("--units", default="", help="comma list of module:unit")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--db", default=str(WORK / "w.db"))
    ap.add_argument("--src-dir", default=str(WORK / "lift"))
    ap.add_argument("--relift", action="store_true")
    a = ap.parse_args(argv)

    import match as M  # noqa: PLC0415

    if a.units:
        units = [u.split(":", 1)[1] for u in a.units.split(",")]
    else:
        con = sqlite3.connect(f"file:{ROOT}/scratch/data/project.db?mode=ro", uri=True)
        units = [r[0] for r in con.execute(
            "select name from unit where module=? and status!='matched'",
            (a.module,))]

    srcdir = Path(a.src_dir)
    srcdir.mkdir(parents=True, exist_ok=True)
    jobs = []
    for u in units:
        src = srcdir / f"{a.module}__{u}.c"
        if a.relift or not src.is_file():
            try:
                M.lift(a.module, u, src)
            except Exception:  # noqa: BLE001
                pass
        if src.is_file():
            jobs.append((a.module, u, str(src)))
        else:
            print(f"no-lift {a.module}:{u}")

    print(f"{len(jobs)} units to score")
    rows = []
    with ProcessPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for i, row in enumerate(pool.map(one, jobs, chunksize=1), 1):
            if row:
                rows.append(row)
            if i % 20 == 0:
                print(f"  {i}/{len(jobs)}", flush=True)

    db = _db(Path(a.db))
    for r in rows:
        if not r.get("built"):
            db.execute("insert or replace into sweep(unit,src,compiler,flags,built,pct,ok,reloc,extra)"
                       " values(?,?,?,?,0,0,0,0,'')",
                       (r["unit"], r["src"], r.get("compiler") or "",
                        r.get("flags") or ""))
            continue
        db.execute("insert or replace into sweep(unit,src,compiler,flags,built,pct,ok,reloc,"
                   "extra,cand_bytes,retail_bytes,first_diff) values(?,?,?,?,?,?,?,?,?,?,?,?)",
                   (r["unit"], r["src"], r["compiler"], r["flags"], 1, r["pct"],
                    r["ok"], r["reloc"], r["extra"], r["cand_bytes"],
                    r["retail_bytes"], r["first_diff"]))
    db.commit()
    exact = [r for r in rows if r.get("built") and r.get("ok")]
    built = [r for r in rows if r.get("built")]
    print(f"built {len(built)}/{len(rows)}  exact {len(exact)}")
    for r in exact[:40]:
        print(f"  EXACT {r['unit']} [{r['compiler']} {r['flags']}]")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
