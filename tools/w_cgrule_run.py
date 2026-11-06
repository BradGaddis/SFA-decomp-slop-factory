#!/usr/bin/env python3
"""Sweep `w_cgrule` rule variants across the compiler/flag matrix, then install-check hits.

A re-spelled body only shows its value at the *right* cell: `mb10a:fn_18_36A0` is 92.77%
under the census recipe (GC/1.3 -O4,p) and 100% under GC/2.6 -O2,p.  Scoring one cell per
variant would therefore report the rule dead when it is alive.

For every census unit of a class this:
  1. generates the rule spellings (`w_cgrule_variants._variants`),
  2. compiles each variant over the recipe matrix and records the cell,
  3. runs `unit_sections.one` on every cell that is byte/reloc exact - the install bar,
  4. appends every installable variant to the wave manifest, so a hit is submitted, not
     parked until the end.

    python3 tools/w_cgrule_run.py --class hoist
    python3 tools/w_cgrule_run.py --class launder --unit m4:fn_8_2FB4
"""
from __future__ import annotations

import argparse
import concurrent.futures as cf
import json
import os
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import w_cgrule_variants as V  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work" / "w_cgrule"
CELLS = WORK / "cells"

DDL = """
CREATE TABLE IF NOT EXISTS w_cgrule_cell (
  ts REAL, unit TEXT, variant TEXT, compiler TEXT, flags TEXT, bytes INT, pct REAL,
  exact INT, reloc INT, rc INT, PRIMARY KEY(unit, variant, compiler, flags))
"""

COMPILERS = ["GC/1.3", "GC/1.3.2", "GC/2.6", "GC/1.2.5n"]
FLOATS = ["-O4,p", "-O3,p", "-O2,p", "-O4,s"]
STMW = ["", "-use_lmw_stmw off"]
DATA = ["-sdata 0 -sdata2 0"]

CLASSES = {
    "hoist": ("prologue_hoist", "both", "save_shape"),
    "launder": ("home_permutation",),
}


def _db():
    conn = sqlite3.connect(DB, timeout=60)
    conn.execute(DDL)
    return conn


def _insn_count(obj: Path) -> int:
    return len(M.section_bytes(obj).get(".text", b"")) // 4


def _cell(job):
    unit, variant, src, compiler, flags, module, stem, retail = job
    key = f"{abs(hash((variant, compiler, tuple(flags)))):08x}"
    odir = CELLS / f"{module}__{stem}" / key
    odir.mkdir(parents=True, exist_ok=True)
    obj = odir / f"{stem}.o"
    try:
        ok, log = M.build(Path(src), obj, compiler, flags)
    except Exception as exc:  # noqa: BLE001
        return dict(unit=unit, variant=variant, compiler=compiler, flags=" ".join(flags),
                    bytes=None, pct=0.0, exact=0, reloc=0, error=str(exc)[:80])
    if not ok:
        return dict(unit=unit, variant=variant, compiler=compiler, flags=" ".join(flags),
                    bytes=None, pct=0.0, exact=0, reloc=0, error="no-compile")
    ct = M.section_bytes(obj).get(".text", b"")
    rt = M.section_bytes(retail).get(".text", b"")
    words = max(len(rt) // 4, 1)
    same = sum(1 for i in range(0, min(len(ct), len(rt)), 4) if ct[i:i + 4] == rt[i:i + 4])
    try:
        reloc = int(M.reloc_types(obj) == M.reloc_types(retail))
    except Exception:  # noqa: BLE001
        reloc = 0
    return dict(unit=unit, variant=variant, compiler=compiler, flags=" ".join(flags),
                bytes=len(ct), pct=100.0 * same / words, exact=int(ct == rt),
                reloc=reloc, obj=str(obj), error=None)


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--class", dest="klass", required=True, choices=list(CLASSES))
    ap.add_argument("--unit", default=None)
    ap.add_argument("--jobs", type=int, default=10)
    a = ap.parse_args()

    conn = _db()
    q = ("select unit, src, compiler, flags, class from w_cgrule_scan")
    rows = [dict(unit=r[0], src=r[1], compiler=r[2], flags=r[3], klass=r[4])
            for r in conn.execute(q)]
    if a.unit:
        rows = [r for r in rows if r["unit"] == a.unit]
    else:
        rows = [r for r in rows if r["klass"] in CLASSES[a.klass]]
    if not rows:
        print(f"no {a.klass} units", file=sys.stderr)
        return 2

    os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
    (WORK / "tmp").mkdir(parents=True, exist_ok=True)

    jobs, manifest, seen_variant = [], [], {}
    for row in rows:
        src = Path(row["src"])
        if not src.is_absolute():
            src = ROOT / src
        if not src.is_file():
            continue
        text = src.read_text(errors="replace")
        variants = V._variants(text)
        prefix = "hoist" if a.klass == "hoist" else "launder"
        variants = {k: v for k, v in variants.items() if k.startswith(prefix)}
        if not variants:
            print(f"{row['unit']:24s} rule not applicable: no {prefix} variant generated "
                  f"(no pointer parameter load / no pointer parameter)")
            continue
        variants = {"base": text, **variants}
        module, _, stem = row["unit"].rpartition(":")
        module = module or "main"
        odir = V.SRC / f"{module}__{stem}"
        odir.mkdir(parents=True, exist_ok=True)
        comps = list(dict.fromkeys([row["compiler"]] + COMPILERS))
        for name, body in variants.items():
            path = odir / f"{name}.c"
            path.write_text(body)
            retail = M.unit_paths(module, stem)["retail"]
            for comp in comps:
                for fl in FLOATS:
                    for st in STMW:
                        flags = fl.split() + (st.split() if st else []) + DATA[0].split()
                        flags = M.with_module_flags(module, flags) \
                            if hasattr(M, "with_module_flags") else flags
                        jobs.append((row["unit"], name, str(path), comp, flags,
                                     module, stem, retail))

    print(f"{len(rows)} units, {len(jobs)} cells")
    results = []
    with cf.ThreadPoolExecutor(max_workers=a.jobs) as pool:
        for r in pool.map(_cell, jobs):
            results.append(r)
    ts = time.time()
    for r in results:
        conn.execute("insert or replace into w_cgrule_cell values (?,?,?,?,?,?,?,?,?,?)",
                     (ts, r["unit"], r["variant"], r["compiler"], r["flags"],
                      r.get("bytes"), r["pct"], r["exact"], r["reloc"], None))
    conn.commit()

    exact = [r for r in results if r["exact"] and r["reloc"]]
    print(f"{len(exact)} exact+reloc cells")
    for r in sorted(exact, key=lambda x: (x["unit"], x["variant"])):
        print(f"  EXACT {r['unit']:22s} {r['variant']:26s} {r['compiler']:10s} {r['flags']}")

    import unit_sections as U  # noqa: PLC0415
    for r in exact:
        if r["unit"] not in seen_variant:
            seen_variant[r["unit"]] = set()
        key = (r["variant"], r["compiler"], r["flags"])
        if key in seen_variant[r["unit"]]:
            continue
        seen_variant[r["unit"]].add(key)
        path = V.SRC / f"{r['unit'].rpartition(':')[0] or 'main'}__{r['unit'].rpartition(':')[2]}" \
            / f"{r['variant']}.c"
        built: list = []
        rc = U.one(r["unit"], str(path), r["compiler"], r["flags"].split(), "", built)
        conn.execute("update w_cgrule_cell set rc=? where unit=? and variant=? and "
                     "compiler=? and flags=?",
                     (rc, r["unit"], r["variant"], r["compiler"], r["flags"]))
        conn.commit()
        if rc == 0:
            manifest.append(dict(unit=r["unit"], src=str(path), compiler=r["compiler"],
                                 flags=r["flags"].split()))
            print(f"  INSTALLABLE {r['unit']} {r['variant']} {r['compiler']} {r['flags']}")
    conn.close()
    mpath = WORK / "manifest.json"
    old = json.loads(mpath.read_text()) if mpath.is_file() else []
    seen = {(e["unit"], e["src"]) for e in old}
    old += [e for e in manifest if (e["unit"], e["src"]) not in seen]
    mpath.write_text(json.dumps(old, indent=1))
    print(f"manifest: {mpath} ({len(manifest)} new installable, {len(old)} total)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
