#!/usr/bin/env python3
"""Sweep the mechanical lever families over the whole near-miss pool.

For every pooled unit with a body: take the best measured (src, compiler) from `probe`,
generate the variants of each lever family, score them all in parallel, and record every
candidate in `probe`. The output is a ranked list of *improvements* - a variant that beats
the unit's previous best, or reaches 100 %.

The point is that the wave never again hand-writes a declaration-order permutation: the
families are enumerated once and only the interesting results are looked at.

    MWCC_TMP=/var/tmp/w_near90/tmp python3 tools/w_near90_sweep.py --min-pct 90 --jobs 3
    python3 tools/w_near90_sweep.py --report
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
DB = Path("/var/tmp/w_near90/work/w_near90.db")


def variants_for(src: str, unit: str, families: str, limit: int) -> list[dict]:
    import w_near90_vary as V
    base = Path(src).read_text()
    module, _, name = unit.partition(":")
    if not name:
        module, name = "main", unit
    outdir = Path("/var/tmp/w_near90/work/v") / f"{module}__{name}"
    outdir.mkdir(parents=True, exist_ok=True)
    lines = base.splitlines(keepends=True)
    out = []
    seen = {base}
    for fam in families.split(","):
        fn = V.FAMILIES.get(fam)
        if fn is None:
            continue
        n = 0
        for variant in fn(lines):
            text = "".join(variant)
            if text in seen:
                continue
            seen.add(text)
            path = outdir / f"sweep-{fam}-{n}.c"
            path.write_text(text)
            out.append({"unit": unit, "src": str(path), "family": fam})
            n += 1
            if n >= limit:
                break
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--min-pct", type=float, default=90.0)
    ap.add_argument("--max-pct", type=float, default=100.0)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--limit", type=int, default=24, help="variants per family")
    ap.add_argument("--families", default="declorder,init,assignorder,ternary,ifelse")
    ap.add_argument("--unit", default="")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--dry", action="store_true")
    a = ap.parse_args(argv)
    c = sqlite3.connect(DB, timeout=120)
    c.execute("pragma journal_mode=wal")
    c.execute("pragma busy_timeout=120000")
    if a.report:
        q = """select p.module, p.unit, round(p.pct,2), p.src, p.flags
               from probe p join (
                 select module, unit, max(pct) mx from probe group by module, unit) b
                 on b.module=p.module and b.unit=p.unit and b.mx=p.pct
               join pool o on o.module=p.module and o.unit=p.unit
               where o.band='a' and p.pct>=100 and p.section_diff=''"""
        for r in c.execute(q):
            print(r)
        return 0
    q = """select p.module, p.unit, p.src, p.compiler, p.pct from probe p
           where p.pct=(select max(q.pct) from probe q where q.module=p.module and q.unit=p.unit)
             and p.pct>=? and p.pct<? and p.built=1"""
    args: list = [a.min_pct, a.max_pct]
    if a.unit:
        q += " and p.unit=?"
        args.append(a.unit)
    q += " group by p.module, p.unit"
    rows = list(c.execute(q, args))
    print(f"{len(rows)} units", flush=True)
    import w_near90_bench as B
    total = 0
    for module, unit, src, comp, pct in rows:
        unitname = f"{module}:{unit}"
        vs = variants_for(src, unitname, a.families, a.limit)
        if not vs:
            continue
        entries = [{"unit": unitname, "src": v["src"], "compiler": comp,
                    "flags": ["-O4,p"]} for v in vs]
        total += len(entries)
        if a.dry:
            print(f"{unitname}: {len(entries)} variants ({pct:.2f})")
            continue
        best = pct
        with ProcessPoolExecutor(max_workers=a.jobs) as ex:
            for rec in ex.map(B.one, entries, chunksize=1):
                c.execute("insert or replace into probe values (?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                          (rec["module"], rec["unit"], rec["src"], rec["compiler"],
                           rec["flags"], rec["built"], rec["pct"], rec["reloc_equal"],
                           rec["extra_sections"], rec["section_diff"], rec["text_len"],
                           rec["retail_len"], rec["err"], rec["ts"]))
                if rec["pct"] is not None and rec["pct"] > best:
                    best = rec["pct"]
        c.commit()
        star = " ***" if best > pct else ""
        print(f"{unitname:34s} {pct:6.2f} -> {best:6.2f}{star}", flush=True)
    print(f"{total} variants built")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
