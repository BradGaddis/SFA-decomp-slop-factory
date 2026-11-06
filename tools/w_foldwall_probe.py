#!/usr/bin/env python3
"""Compile a grid of (source, compiler, flagset) against one retail unit and rank the rows.

A blocker question ("which construct emits this dead block?", "which construct keeps the
copy instead of the literal?") is a search, not an argument. This runs the search in
parallel, compares `.text` word-for-word against the unit's retail split object, and puts
every row in a sqlite table so a later wave re-reads the measurement instead of re-running it.

    python3 tools/w_foldwall_probe.py --unit main:fn_801BBB6C \
        --sources 'scratch/work/w_foldwall/src/*.c' \
        --compilers 'GC/1.0 GC/1.1 GC/1.2.5n GC/1.3 GC/2.0 GC/2.6' \
        --flagsets '-O1,p;-O2,p;-O3,p;-O4,p'

Exit 0 when at least one row is byte-exact in .text (and prints it); 2 otherwise.
Rows are written to `--db` (default scratch/work/w_foldwall/probe.db).
"""
from __future__ import annotations

import argparse
import glob
import itertools
import os
import sqlite3
import subprocess
import sys
import tempfile
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

SCHEMA = """
create table if not exists probe (
  ts real, unit text, src text, compiler text, flags text,
  bytes int, retail_bytes int, pct real, exact int, text text, err text,
  primary key (unit, src, compiler, flags));
"""


def _src_text(path: str) -> str:
    return Path(path).read_text()


def _one(job: dict) -> dict:
    import match as M  # noqa: PLC0415

    src = Path(job["src"])
    retail = Path(job["retail"])
    d = Path(tempfile.mkdtemp(prefix="fwp-", dir=job["tmp"]))
    obj = d / "c.o"
    ok, log = M.build(src, obj, job["compiler"], job["flags"].split())
    if not ok:
        return {**job, "bytes": 0, "retail_bytes": 0, "pct": 0.0, "exact": 0,
                "text": "", "err": (log or "")[-300:]}
    a = M.section_bytes(obj).get(".text", b"")
    b = M.section_bytes(retail).get(".text", b"")
    words = max(len(a), len(b)) // 4
    same = sum(1 for i in range(min(len(a), len(b)) // 4)
               if a[i * 4:i * 4 + 4] == b[i * 4:i * 4 + 4])
    pct = round(100.0 * same / words, 2) if words else 0.0
    return {**job, "bytes": len(a), "retail_bytes": len(b), "pct": pct,
            "exact": int(a == b and len(a) > 0), "text": a.hex(), "err": ""}


def _disasm(hexstr: str) -> str:
    if not hexstr:
        return ""
    out = subprocess.run([str(ROOT / "build/tools/binutils/powerpc-eabi-objdump"),
                          "-D", "-b", "binary", "-m", "powerpc", "/dev/stdin"],
                         input="", capture_output=True, text=True)
    return out.stdout


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True, help="module:unit")
    ap.add_argument("--sources", action="append", required=True, help="glob(s) of .c/.cp")
    ap.add_argument("--compilers", default="GC/1.3")
    ap.add_argument("--flagsets", action="append", default=[],
                    help="semicolon-separated flagsets; default the unit recipe")
    ap.add_argument("--db", default=str(ROOT / "scratch/work/w_foldwall/probe.db"))
    ap.add_argument("--jobs", type=int, default=min(14, os.cpu_count() or 1))
    ap.add_argument("--top", type=int, default=12)
    a = ap.parse_args(argv)

    unit = a.unit
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
        unit = f"main:{stem}"
    import match as M  # noqa: PLC0415
    retail = M.unit_paths(module, stem)["retail"]
    if not retail.is_file():
        raise SystemExit(f"no retail object {retail}")

    srcs: list[str] = []
    for pat in a.sources:
        srcs += sorted(glob.glob(pat))
    if not srcs:
        raise SystemExit("no sources matched")
    compilers = a.compilers.split()
    flagsets = ([s.split() for s in ";".join(a.flagsets).split(";") if s.strip()]
                if a.flagsets else [[]])

    tmp = str(Path(tempfile.mkdtemp(prefix="fwp-root-")))
    os.environ["MWCC_TMP"] = tmp
    jobs = [{"unit": unit, "src": s, "compiler": c, "flags": " ".join(f),
             "retail": str(retail), "tmp": tmp}
            for s, c, f in itertools.product(srcs, compilers, flagsets)]
    rows = []
    with ProcessPoolExecutor(max_workers=a.jobs) as ex:
        for r in ex.map(_one, jobs):
            rows.append(r)

    db = Path(a.db)
    db.parent.mkdir(parents=True, exist_ok=True)
    conn = sqlite3.connect(db)
    conn.execute(SCHEMA)
    import time  # noqa: PLC0415
    ts = time.time()
    conn.executemany(
        "insert or replace into probe values (?,?,?,?,?,?,?,?,?,?,?)",
        [(ts, r["unit"], r["src"], r["compiler"], r["flags"], r["bytes"],
          r["retail_bytes"], r["pct"], r["exact"], r["text"], r["err"]) for r in rows])
    conn.commit()

    rows.sort(key=lambda r: (r["exact"], r["pct"]), reverse=True)
    exact = [r for r in rows if r["exact"]]
    for r in rows[:a.top]:
        print(f"{r['pct']:6.2f} {'EXACT' if r['exact'] else '     '} "
              f"{Path(r['src']).name:34s} {r['compiler']:10s} {r['flags']:34s} "
              f"{r['bytes']:4d}/{r['retail_bytes']:4d}"
              + (f"  ERR {r['err'].splitlines()[-1][:80]}" if r["err"] else ""))
    print(f"-- {len(rows)} rows, {len(exact)} byte-exact .text, retail {rows[0]['retail_bytes']} B")
    return 0 if exact else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
