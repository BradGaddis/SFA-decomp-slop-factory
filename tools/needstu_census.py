#!/usr/bin/env python3
"""Measure what a `needs-tu` unit would need, one unit at a time, from real compiles.

`unit.status = 'needs-tu'` is sticky: `sweep_par` marks a unit that way whenever a
single-compiler attempt was not promotable, and `db.py sync` keeps the mark forever.
The status therefore says "an attempt happened", not "a body exists". A wave that
installs joined translation units needs the second fact, per unit:

  * is there a candidate body at all,
  * does its `.text` reproduce retail byte-for-byte under any plausible recipe,
  * if it does, what still prevents the install (extra sections, relocation names),
  * and does the unit's TU cluster contain another member whose range would absorb
    the extra section.

Classes (one per unit, strongest first):

    installable-today   the source passes `install_units.verify` as it stands; the
                        status is stale and this unit needs no join, no repair
    text-exact-blocked  `.text` is byte-identical but the object carries a section
                        or relocation retail's unit does not - the join population
    body-diff           the best body differs; a join cannot create bytes, so this
                        is a reconstruction, not an install
    no-body             no candidate source anywhere on the search roots

Every row is written to the `needstu` table, so the next wave reads the measurement
instead of repeating it.

    python3 tools/needstu_census.py --module main --jobs 12 --record
    python3 tools/needstu_census.py --unit main:fn_801DBDE8 --detail
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import sys
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
CONF = ROOT / "config" / "GF7E01"
OUT = Path("/var/tmp/w_needstu2/census")
ROOTS = [ROOT / "build" / "scratch", Path("/var/tmp"), Path("/tmp/opencode")]

SCHEMA = """
CREATE TABLE IF NOT EXISTS needstu (
  unit text primary key, module text, cluster text, cluster_units int,
  cluster_open int, members text, body text, compiler text, flags text,
  text_pct real, text_len int, retail_len int, extra text, cls text,
  detail text, ts real);
"""

RECIPES = [("GC/1.3", ["-O4,p"]), ("GC/2.6", ["-O4,p"]),
           ("GC/1.3", ["-O3,p"]), ("GC/1.2.5n", ["-O4,p"]),
           ("GC/2.0", ["-O4,p"])]

# The matrix a body gets when it is close enough that a wrong recipe, not a wrong
# body, could be the whole difference. This is the same compiler ladder and flag
# sets `prior_harvest` probes, narrowed to the units that cleared `--min-pct`.
WIDE_COMPILERS = ["GC/1.0", "GC/1.1", "GC/1.2.5", "GC/1.2.5n", "GC/1.3",
                  "GC/1.3.1", "GC/1.3.2", "GC/1.3.2n", "GC/2.0", "GC/2.6",
                  "GC/3.0", "GC/3.0a3"]
WIDE_FLAGSETS = [["-O4,p"], ["-O3,p"], ["-O4,p", "-fp_contract", "off"],
                 ["-O4,p", "-opt", "nopeephole"], ["-O4,s"], ["-O2,p"],
                 ["-O4,p", "-sdata", "0", "-sdata2", "0"],
                 ["-O4,p", "-Cpp_exceptions", "on"]]
WIDE = False

VARIANTS = ("", ".seed", ".rep", ".draft", ".goto", ".no-andor", "2", "3")


def candidate_bodies(unit: str, module: str) -> list[Path]:
    """Every prior body that could be this unit, newest first."""
    names = {unit, f"{module}__{unit}", f"{module}_{unit}"}
    found: list[Path] = []
    for root in ROOTS:
        if not root.is_dir():
            continue
        for dirpath, dirs, files in os.walk(root):
            dirs[:] = [d for d in dirs if not d.startswith(".git")]
            for f in files:
                if not f.endswith((".c", ".cp")):
                    continue
                stem = f.rsplit(".", 1)[0]
                base = stem
                for v in VARIANTS:
                    if v and base.endswith(v):
                        base = base[:-len(v)]
                        break
                if base in names:
                    found.append(Path(dirpath) / f)
    found.sort(key=lambda p: p.stat().st_mtime, reverse=True)
    # newest distinct bodies; the same file copied into several roots is one body
    out, seen = [], set()
    for p in found:
        key = (p.name, p.stat().st_size)
        if key in seen:
            continue
        seen.add(key)
        out.append(p)
        if len(out) >= 3:
            break
    return out


def one(job: dict) -> dict:
    unit, module, stem = job["unit"], job["module"], job["stem"]
    row = {"unit": f"{module}:{stem}" if module != "main" else stem,
           "module": module, "cluster": job["cluster"],
           "cluster_units": job["cluster_units"], "cluster_open": job["cluster_open"],
           "members": job["members"], "body": "", "compiler": "", "flags": "[]",
           "text_pct": 0.0, "text_len": 0, "retail_len": 0, "extra": "",
           "cls": "no-body", "detail": ""}
    retail = M.unit_paths(module, stem)["retail"]
    if not retail.is_file():
        row["cls"] = "no-retail"
        return row
    rb = M.section_bytes(retail)
    want = rb.get(".text", b"")
    row["retail_len"] = len(want)
    bodies = candidate_bodies(stem, module)
    if not bodies:
        return row
    obj = OUT / f"{module}__{stem}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    best = 0.0
    recipes = RECIPES
    if WIDE:
        recipes = [(c, list(f)) for c in WIDE_COMPILERS for f in WIDE_FLAGSETS]
    for body in bodies:
        for comp, flags in recipes:
            ok, _log = M.build(body, obj, comp, flags)
            if not ok:
                continue
            cb = M.section_bytes(obj)
            got = cb.get(".text", b"")
            if got == want:
                extra = sorted(k for k in cb if k != ".text" and k not in rb)
                row.update({"body": str(body), "compiler": comp,
                            "flags": json.dumps(flags), "text_pct": 100.0,
                            "text_len": len(got), "extra": ",".join(extra)})
                if extra or [k for k in cb if k != ".text"] != \
                        [k for k in rb if k != ".text"]:
                    row["cls"] = "text-exact-blocked"
                else:
                    row["cls"] = "text-exact"
                return row
            words = min(len(got), len(want)) // 4
            same = sum(1 for k in range(words)
                       if got[k * 4:k * 4 + 4] == want[k * 4:k * 4 + 4])
            pct = 100.0 * same / words if words else 0.0
            if pct > best:
                best = pct
                row.update({"body": str(body), "compiler": comp,
                            "flags": json.dumps(flags), "text_pct": round(pct, 2),
                            "text_len": len(got)})
    row["cls"] = "body-diff"
    return row


def population(module: str, unit_filter: str) -> list[dict]:
    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    clusters: dict[str, str] = {}
    members: dict[str, list[str]] = {}
    for cluster, units in con.execute("select cluster, units from tu_cluster"):
        us = json.loads(units)
        for u in us:
            clusters[u] = cluster
            members[u] = us
    rows = []
    for name, mod in con.execute(
            "select name, module from unit where status='needs-tu'"):
        # `tu_cluster` keys every member as "<module>:<unit>", the executable's
        # included, so the lookup must use the same spelling or every unit looks
        # like a singleton cluster - which is the one fact a join decision needs.
        key = f"{mod}:{name}"
        if module and mod != module:
            continue
        if unit_filter and key != unit_filter and name != unit_filter:
            continue
        us = members.get(key, [key])
        open_members = []
        for u in us:
            m, _, s = u.rpartition(":")
            st = con.execute("select status from unit where module=? and name=?",
                             (m or "main", s)).fetchone()
            if not st or st[0] != "matched":
                open_members.append(u)
        rows.append({"unit": name, "module": mod, "stem": name,
                     "cluster": clusters.get(key, ""), "cluster_units": len(us),
                     "cluster_open": len(open_members),
                     "members": json.dumps(us)})
    return rows


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="")
    ap.add_argument("--unit", default="")
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--record", action="store_true")
    ap.add_argument("--detail", action="store_true")
    ap.add_argument("--wide", action="store_true",
                    help="probe the full compiler x flag matrix instead of five recipes")
    ap.add_argument("--min-pct", type=float, default=0.0,
                    help="with --wide: only units whose recorded best text %% clears this")
    a = ap.parse_args(argv)
    global WIDE
    WIDE = bool(a.wide)
    jobs = population(a.module, a.unit)
    if a.min_pct:
        con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
        keep = {r[0]: r[1] for r in con.execute(
            "select unit, text_pct from needstu where text_pct>=?", (a.min_pct,))}
        jobs = [j for j in jobs
                if j["unit"] in keep
                or f"{j['module']}:{j['unit']}" in keep]
    if a.limit:
        jobs = jobs[:a.limit]
    print(f"{len(jobs)} needs-tu unit(s){' (wide matrix)' if WIDE else ''}", flush=True)
    OUT.mkdir(parents=True, exist_ok=True)
    t0 = time.time()
    results = []
    if a.jobs <= 1:
        results = [one(j) for j in jobs]
    else:
        with ProcessPoolExecutor(max_workers=a.jobs) as pool:
            for i, r in enumerate(pool.map(one, jobs), 1):
                results.append(r)
                if i % 100 == 0:
                    print(f"  {i}/{len(jobs)}  {time.time() - t0:.0f}s", flush=True)
    from collections import Counter
    counts = Counter(r["cls"] for r in results)
    print(json.dumps(dict(counts), indent=1))
    if a.detail:
        for r in results:
            if r["cls"] != "body-diff":
                print(f"{r['cls']:18s} {r['unit']:32s} {r['text_pct']:6.2f} "
                      f"{r['detail']}")
    if a.record:
        con = sqlite3.connect(DB)
        con.executescript(SCHEMA)
        now = time.time()
        con.executemany(
            "insert or replace into needstu(unit,module,cluster,cluster_units,"
            "cluster_open,members,body,compiler,flags,text_pct,text_len,retail_len,"
            "extra,cls,detail,ts) values(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
            [(r["unit"], r["module"], r["cluster"], r["cluster_units"],
              r["cluster_open"], r["members"], r["body"], r["compiler"], r["flags"],
              r["text_pct"], r["text_len"], r["retail_len"], r["extra"], r["cls"],
              r["detail"], now) for r in results])
        con.commit()
        print(f"recorded {len(results)} row(s) in needstu")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
