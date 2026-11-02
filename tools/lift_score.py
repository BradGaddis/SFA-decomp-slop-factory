#!/usr/bin/env python3
"""Score repaired lifts: compile like the build, run the post chain, record the best.

`lift_scaffold.py` turns a body that does not compile into one that does. That is
only half a measurement: a body is worth something when it has been compiled the
way an install would compile it, put through the same post chain (link_alias,
reloc_offset_alias, autopost), and compared byte for byte with the retail object.

This tool is that half, at corpus scale:

    stage 1  compile + post + score each repaired source, keep the best per unit
    stage 2  for bodies that compile at the retail size, sweep six flag recipes
    stage 3  write the manifest of units that are 100 % text + equal relocations
             + no extra sections -- the bar `install_units` installs at

    python3 tools/lift_score.py --dir /var/tmp/w_scaffold/fixed --jobs 8
    python3 tools/lift_score.py --sweep --jobs 8 --manifest /var/tmp/w_scaffold/m.json

Only units the database still calls unmatched are measured (`--all` overrides),
because a matched unit does not need a lift.
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import subprocess
import sys
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
CONF = ROOT / "config" / "GF7E01"
POST_CHAIN = ("link_alias.py", "reloc_offset_alias.py", "autopost.py")

# Six recipes, not 180: the instruction-scheduling levers the residual analysis
# already narrowed the wall down to.
RECIPES = [
    ["-O4,p"],
    ["-O3,p"],
    ["-O4,p", "-opt", "nostrength"],
    ["-O4,p", "-opt", "nocse"],
    ["-O4,s", "-use_lmw_stmw", "off"],
    ["-O4,p", "-fp_contract", "off"],
]

SCHEMA = """
create table if not exists lift_score (
  unit text, module text, variant text, src text, compiler text, flags text,
  pct real, ok int, size_match int, reloc_equal int, extra text,
  first_diff int, retail_word text, cand_word text, text_size int, ts real,
  primary key (module, unit, variant)
);
create table if not exists lift_score_best (
  unit text, module text, best_pct real, best_ok int, best_recipe text,
  best_src text, text_size int, tried int, ts real,
  primary key (module, unit)
);
"""


def _json(p: Path) -> dict:
    try:
        return json.loads(p.read_text())
    except (OSError, json.JSONDecodeError):
        return {}


def parse_name(path: Path) -> tuple[str, str, str] | None:
    """`m4__fn_8_183C0.c` -> (m4, fn_8_183C0, '')  (`main__x.no-ifs.c` -> variant 'no-ifs')."""
    stem = path.stem
    if "__" not in stem:
        return None
    module, _, rest = stem.partition("__")
    unit, _, variant = rest.partition(".")
    if not unit:
        return None
    return module, unit, variant


def apply_post(obj: Path, retail: Path, name: str) -> list[str]:
    ran = []
    for tool in POST_CHAIN:
        script = ROOT / "tools" / tool
        if not script.is_file():
            continue
        proc = subprocess.run([sys.executable, str(script), str(obj), str(retail)],
                              capture_output=True, cwd=ROOT)
        if proc.returncode == 0:
            ran.append(tool)
    return ran


def text_words(obj: Path) -> bytes:
    return M.section_bytes(obj).get(".text", b"")


def score_one(job: dict) -> dict:
    module, unit, variant = job["module"], job["unit"], job["variant"]
    src = Path(job["src"])
    paths = M.unit_paths(module, unit)
    retail = paths["retail"]
    out = dict(job, pct=0.0, ok=False, size_match=False, reloc_equal=False,
               extra="", first_diff=-1, retail_word="", cand_word="",
               text_size=0, built=False, err="")
    if not retail.is_file():
        out["err"] = "no retail object"
        return out
    obj = Path(tempfile.mkdtemp(prefix="liftscore-")) / f"{unit}.o"
    ok, log, used = M.build_like_install(src, obj, job["compiler"], job["flags"], retail)
    if not ok:
        out["err"] = "does not compile"
        return out
    out["built"] = True
    out["flags_used"] = used
    apply_post(obj, retail, unit)
    sc = M.score(module, unit, obj, retail)
    tb = text_words(retail)
    cb = text_words(obj)
    out.update(pct=sc["pct"], ok=bool(sc["ok"]), reloc_equal=bool(sc.get("reloc_equal")),
               extra=",".join(sc.get("extra_sections") or []),
               size_match=len(tb) == len(cb), text_size=len(tb))
    if not sc["ok"] and tb and cb:
        d = sc.get("first_diff", 0) or 0
        out["first_diff"] = d
        out["retail_word"] = tb[d:d + 4].hex()
        out["cand_word"] = cb[d:d + 4].hex()
    return out


def record(rows: list[dict], db: str) -> None:
    con = sqlite3.connect(db)
    con.executescript(SCHEMA)
    con.executemany(
        "insert or replace into lift_score values (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
        [(r["unit"], r["module"], r["variant"], r["src"], r["compiler"],
          json.dumps(r["flags"]), r["pct"], int(r["ok"]), int(r["size_match"]),
          int(r["reloc_equal"]), r["extra"], r["first_diff"], r["retail_word"],
          r["cand_word"], r["text_size"], time.time()) for r in rows])
    # keep the best per unit, and count how many recipes it took
    for r in rows:
        cur = con.execute("select best_pct, tried from lift_score_best where module=? and unit=?",
                          (r["module"], r["unit"])).fetchone()
        tried = (cur[1] if cur else 0) + 1
        best = (cur[0] if cur else -1.0)
        if r["pct"] > best or (cur is None):
            con.execute("insert or replace into lift_score_best values (?,?,?,?,?,?,?,?,?)",
                        (r["unit"], r["module"], r["pct"], int(r["ok"]),
                         json.dumps(r["flags"]), r["src"], r["text_size"], tried, time.time()))
        else:
            con.execute("update lift_score_best set tried=? where module=? and unit=?",
                        (tried, r["module"], r["unit"]))
    con.commit()
    con.close()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--dir", default="/var/tmp/w_scaffold/fixed")
    ap.add_argument("--only", default="", help="comma list of unit names")
    ap.add_argument("--sweep", action="store_true")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--manifest", default="")
    ap.add_argument("--db", default=str(DB))
    args = ap.parse_args(argv)

    mw = _json(CONF / "unit_mw.json")
    fl = _json(CONF / "unit_flags.json")
    con = sqlite3.connect(args.db)
    con.executescript(SCHEMA)
    status = {(m, u): s for m, u, s in
              con.execute("select module, name, status from unit")}
    done = {(m, u): (p, o) for m, u, p, o in
            con.execute("select module, unit, best_pct, best_ok from lift_score_best")}
    con.close()

    only = set(x for x in args.only.split(",") if x)
    jobs = []
    for p in sorted(Path(args.dir).iterdir()):
        if p.suffix not in (".c", ".cp", ".cpp"):
            continue
        parsed = parse_name(p)
        if not parsed:
            continue
        module, unit, variant = parsed
        if only and unit not in only:
            continue
        if (module, unit) not in status:
            continue
        if not args.all and status[(module, unit)] == "matched":
            continue
        if not args.all and (module, unit) in done and done[(module, unit)][1]:
            continue
        jobs.append({"module": module, "unit": unit, "variant": variant,
                     "src": str(p),
                     "compiler": mw.get(unit) or "GC/1.3",
                     "flags": list(fl.get(unit) or ["-O4,p"])})
    jobs.sort(key=lambda j: (j["module"], j["unit"]))
    # one body per unit per pass: the variant with the shortest name (the plain lift)
    seen: dict[tuple[str, str], dict] = {}
    for j in jobs:
        k = (j["module"], j["unit"])
        if k not in seen or len(j["variant"]) < len(seen[k]["variant"]):
            seen[k] = j
    jobs = list(seen.values())
    if args.limit:
        jobs = jobs[:args.limit]
    print(f"{len(jobs)} candidate bodies", flush=True)

    t0 = time.time()
    rows: list[dict] = []
    with ThreadPoolExecutor(args.jobs) as ex:
        for r in ex.map(score_one, jobs):
            rows.append(r)
            if len(rows) % 250 == 0:
                record(rows, args.db)
                print(f"  {len(rows)}/{len(jobs)} {time.time()-t0:.0f}s "
                      f"built={sum(1 for x in rows if x['built'])} "
                      f"ok={sum(1 for x in rows if x['ok'])}", flush=True)
                rows = []
    if rows:
        record(rows, args.db)

    con = sqlite3.connect(args.db)
    tot = con.execute("select count(*), sum(best_ok) from lift_score_best").fetchone()
    print(f"scored {tot[0]} units, {tot[1]} at 100% "
          f"({time.time()-t0:.0f}s)")
    if args.sweep:
        con.close()
        sweep(args)
    else:
        con.close()
    if args.manifest:
        write_manifest(args.db, args.manifest)
    return 0


def sweep(args) -> int:
    """Six recipes for every body that compiles at the retail size but is not exact."""
    mw = _json(CONF / "unit_mw.json")
    con = sqlite3.connect(args.db)
    # a row with text_size set compiled (a failure records text_size 0)
    rows = con.execute(
        "select unit, module, variant, src, compiler, pct from lift_score "
        "where size_match=1 and ok=0 and text_size>0").fetchall()
    con.close()
    jobs = []
    for unit, module, variant, src, compiler, pct in rows:
        for i, recipe in enumerate(RECIPES):
            jobs.append({"module": module, "unit": unit, "variant": variant,
                         "src": src, "compiler": compiler, "flags": recipe})
    print(f"sweeping {len(rows)} bodies x {len(RECIPES)} recipes", flush=True)
    t0 = time.time()
    out = []
    with ThreadPoolExecutor(args.jobs) as ex:
        for r in ex.map(score_one, jobs):
            out.append(r)
            if len(out) % 500 == 0:
                record(out, args.db)
                print(f"  {len(out)}/{len(jobs)} {time.time()-t0:.0f}s", flush=True)
    if out:
        record(out, args.db)
    con = sqlite3.connect(args.db)
    n = con.execute("select count(*), sum(best_ok) from lift_score_best").fetchone()
    print(f"after sweep: {n[0]} units scored, {n[1]} at 100%")
    con.close()
    return 0


def write_manifest(db: str, path: str) -> int:
    """The units that clear the install bar, in the form integrate.py expects."""
    con = sqlite3.connect(db)
    rows = con.execute(
        "select b.module, b.unit, b.best_src, s.compiler, s.flags from lift_score_best b "
        "join lift_score s on s.module=b.module and s.unit=b.unit and s.src=b.best_src "
        "where b.best_ok=1 and s.ok=1").fetchall()
    con.close()
    entries = [{"unit": f"{m}:{u}" if m != "main" else u, "src": src,
                "compiler": comp, "flags": json.loads(flags)}
               for m, u, src, comp, flags in rows]
    Path(path).parent.mkdir(parents=True, exist_ok=True)
    Path(path).write_text(json.dumps(entries, indent=1) + "\n")
    print(f"manifest: {len(entries)} units -> {path}")
    return len(entries)


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
