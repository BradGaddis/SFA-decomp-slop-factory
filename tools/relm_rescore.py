#!/usr/bin/env python3
"""Re-score every REL-module candidate body under the module's own addressing mode.

Measurement this lane exists for: `readelf -r` over every module's split objects shows
ZERO SDA21/EMB_SDA21 relocations in all 22 REL modules, and 2,395 of 5,155 objects in
`main`. So every module outside `main` was compiled with `-sdata 0 -sdata2 0`, while every
scoring path in this project defaulted to main's memory model. A REL body scored that way
cannot equal retail's relocation list however correct its text is.

This tool is the cascade, not a new scorer:

  stage 1  every distinct body on disk for every unmatched unit, per-unit compiler (cached
           hint, else the prologue idiom), one addressing-correct flag shape. A build whose
           `.text` length differs from retail's is recorded and not scored (byte equality
           implies equal length, so that prune is sound).
  stage 2  the six-recipe near-miss matrix (and a wider compiler set) for units whose best
           stage-1 score is >= --near.

Three defects it closes that a bare sweep keeps re-learning:

* `.cp` candidates for a unit whose retail object owns no `.extab` must be built with
  `-Cpp_exceptions off`; C++ defaults them on, which adds an `.extab` section and makes a
  text-exact body unpromotable.
* retail objects are snapshotted before the run, so a concurrent install re-splitting the
  tree cannot move the target mid-measurement.
* an install-shaped build (`build_like_install`) and the build's post chain, not a bare
  `match.build`: a text-exact body that only needs a retargeted pool symbol is a hit.

Every measurement is written to sqlite, never to a text ledger.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import shutil
import sqlite3
import sys
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import prior_harvest as PH  # noqa: E402

OUT = Path("/var/tmp/w_relm")
STAGE1_CC = ["GC/1.3"]
MODERN_EXTRA = ["GC/1.3.2", "GC/2.6", "GC/3.0a3"]
LEGACY_EXTRA = ["GC/1.2.5n", "GC/2.0"]
RECIPES = [
    ["-O4,p"],
    ["-O3,p"],
    ["-O4,p", "-opt", "nopeephole"],
    ["-O4,p", "-opt", "nocse"],
    ["-O4,s", "-use_lmw_stmw", "off"],
    ["-O4,p", "-fp_contract", "off"],
]
SCHEMA = """
create table if not exists relm_score (
  unit text, module text, src text, sha text, compiler text, flags text,
  pct real, rt_len int, cand_len int, reloc_equal int, extra text, stage int,
  ts real, primary key (unit, sha, compiler, flags));
create index if not exists relm_score_unit on relm_score(unit);
create table if not exists relm_hit (
  unit text primary key, module text, src text, sha text, compiler text, flags text,
  stage int, ts real, status text default 'new');
create table if not exists relm_unit (
  unit text primary key, module text, cands int, best_pct real, best_compiler text,
  best_flags text, best_src text, rt_len int, best_cand_len int, hit int, ts real);
create table if not exists relm_mode_ab (
  unit text primary key, module text, src text, compiler text,
  pct_off real, size_off int, pct_on real, size_on int, rt_len int,
  reloc_on int, ts real);
create table if not exists relm_prior (
  unit text primary key, module text, prior_pct real, prior_src text, prior_compiler text,
  prior_flags text, ts real);
"""


def conn_to(dbfile: Path) -> sqlite3.Connection:
    dbfile.parent.mkdir(parents=True, exist_ok=True)
    con = sqlite3.connect(dbfile, timeout=60)
    con.executescript(SCHEMA)
    return con


def text_len(obj: Path) -> int:
    return len(M.section_bytes(obj).get(".text", b""))


def sha_of(p: Path) -> str:
    return hashlib.sha256(p.read_bytes()).hexdigest()


def idiom(asm: Path) -> str:
    try:
        text = asm.read_text()
    except OSError:
        return "undated"
    modern = "psq_st" in text or "_savegpr_" in text
    legacy = "stmw" in text or "lmw " in text
    if modern and not legacy:
        return "modern"
    if legacy and not modern:
        return "legacy"
    return "undated"


# Compiler choice is per region, never per project, so it is taken from the module's own
# matched units in `config/GF7E01/unit_mw.json` rather than from one global default:
# m8 is GC/1.3 with a GC/1.0 tail, m9 is GC/1.3.2, mbg0/1/2 are GC/1.3 and GC/1.3.2, and
# part of mbg is GC/3.0. Never prune a compiler on percentage: a unit that needs a
# minority compiler scores 0 everywhere else.
MODULE_CC = {
    "m8": ["GC/1.3", "GC/1.0", "GC/3.0a3"],
    "m9": ["GC/1.3.2", "GC/1.3", "GC/2.6"],
    "m2": ["GC/1.3", "GC/1.3.2", "GC/2.6"],
    "m3": ["GC/1.3", "GC/1.3.2", "GC/2.6"],
    "m10": ["GC/1.3", "GC/2.6", "GC/1.3.2"],
    "m0": ["GC/1.3", "GC/2.6", "GC/1.0"],
    "m1": ["GC/1.3", "GC/2.6"],
    "m5": ["GC/1.3", "GC/2.6"],
    "m6": ["GC/1.3", "GC/2.6"],
    "m7": ["GC/1.3", "GC/2.6"],
    "mb05": ["GC/1.3", "GC/3.0a3", "GC/2.6"],
    "mb01a": ["GC/1.3", "GC/1.0"],
    "mb01b": ["GC/1.3", "GC/1.0"],
    "mb02": ["GC/1.3", "GC/2.6"],
    "mb10a": ["GC/1.3", "GC/2.6"],
    "mbg0": ["GC/1.3", "GC/1.3.2", "GC/2.6", "GC/3.0a3"],
    "mbg1": ["GC/1.3.2", "GC/1.3", "GC/2.6", "GC/3.0a3"],
    "mbg2": ["GC/1.3", "GC/1.3.2", "GC/2.6", "GC/3.0a3"],
}


def unit_compilers(module: str, unit: str, asm: Path, hint_cc: str | None) -> list[str]:
    kind = idiom(asm)
    base = list(MODULE_CC.get(module) or ["GC/1.3", "GC/2.6"])
    if kind == "legacy":
        # stmw/lmw dates the TU to 1.2.5n or earlier; the module hint is only a prior.
        return ["GC/1.2.5n", "GC/1.0"] + [c for c in base if c not in ("GC/1.0",)]
    if hint_cc:
        return [hint_cc] + [c for c in base if c != hint_cc]
    return base


def cand_ok(p: Path) -> bool:
    try:
        return not PH.ASM_DEF.search(p.read_text(errors="replace"))
    except OSError:
        return False


def dedupe(paths: list[Path]) -> list[Path]:
    out, seen = [], set()
    for p in paths:
        try:
            h = hashlib.sha256(p.read_bytes()).hexdigest()
        except OSError:
            continue
        if h in seen:
            continue
        seen.add(h)
        out.append(p)
    return out


def measure(args, module: str, unit: str, src: Path, orig: str, retail: Path, sha: str,
            rt_len: int, extab: bool, cc: str, fs: list[str], stage: int,
            objdir: Path, module_flags: bool = True) -> tuple[dict | None, tuple]:
    flags = M.with_module_flags(module, fs) if module_flags else list(fs)
    if src.suffix.lower() in (".cp", ".cpp", ".cc") and not extab:
        flags = flags + ["-Cpp_exceptions", "off"]
    f = list(flags) + (["-Cpp_exceptions", "on"] if extab else [])
    tag = hashlib.sha1(f"{cc}|{' '.join(f)}".encode()).hexdigest()[:8]
    obj = objdir / f"{module}__{unit}.{tag}.o"
    ok, _log, used = M.build_like_install(src, obj, cc, f, retail)
    if not ok:
        return None, (unit, module, orig, sha, cc, " ".join(f), None, rt_len, -1,
                      None, "", stage)
    n = text_len(obj)
    if n != rt_len:
        return None, (unit, module, orig, sha, cc, " ".join(f), None, rt_len, n,
                      None, "", stage)
    sc = M.score(module, unit, obj, retail)
    if sc["pct"] == 100.0:
        PH.post_chain(obj, retail)
        sc = M.score(module, unit, obj, retail)
    row = (unit, module, orig, sha, cc, " ".join(used), sc["pct"], rt_len, n,
           1 if sc.get("reloc_equal") else 0,
           " ".join(sc.get("extra_sections") or []), stage)
    return sc, row


def unit_job(args, job: dict) -> tuple[dict, list[tuple]]:
    module, unit = job["module"], job["unit"]
    retail = Path(job["retail"])
    rt_len = job["rt_len"]
    extab = job["extab"]
    rows: list[tuple] = []
    best = {"unit": unit, "module": module, "pct": 0.0, "hit": False,
            "cands": job["cands"], "rt_len": rt_len}
    objdir = Path(args.out) / "obj"
    for src in job["srcs"]:
        p = Path(src)
        staged = PH.stage_source(p)
        sha = sha_of(staged)
        for cc in job["compilers"]:
            for fs in job["flagsets"]:
                sc, row = measure(args, module, unit, staged, str(p), retail, sha, rt_len,
                                  extab, cc, fs, job["stage"], objdir)
                rows.append(row)
                if sc is None:
                    continue
                if sc["pct"] > best["pct"]:
                    best.update({"pct": sc["pct"], "src": str(p), "sha": sha,
                                 "compiler": cc, "flags": fs,
                                 "reloc_equal": sc.get("reloc_equal"),
                                 "extra": sc.get("extra_sections"),
                                 "cand_len": rt_len})
                if (sc["pct"] == 100.0 and sc.get("reloc_equal")
                        and not sc.get("extra_sections")):
                    best.update({"hit": True, "src": str(p), "sha": sha,
                                 "compiler": cc, "flags": fs,
                                 "reloc_equal": True, "extra": [],
                                 "cand_len": rt_len})
                    return best, rows
    return best, rows


def ab_unit(args, job: dict) -> tuple:
    """Same body, same compiler: old (main) memory model vs the module's own."""
    module, unit = job["module"], job["unit"]
    retail = Path(job["retail"])
    rt_len = job["rt_len"]
    src = Path(job["src"])
    staged = PH.stage_source(src)
    sha = sha_of(staged)
    objdir = Path(args.out) / "obj"
    rec = {"unit": unit, "module": module, "src": str(src), "sha": sha,
           "compiler": job["compiler"], "rt_len": rt_len,
           "pct_off": 0.0, "size_off": -1, "pct_on": 0.0, "size_on": -1,
           "reloc_on": 0}
    for on, key_pct, key_size in ((False, "pct_off", "size_off"),
                                  (True, "pct_on", "size_on")):
        fs = list(job["flags"])
        obj = objdir / f"ab_{module}__{unit}.{int(on)}.o"
        flags = M.with_module_flags(module, fs) if on else fs
        if src.suffix.lower() in (".cp", ".cpp", ".cc") and not job["extab"]:
            flags = flags + ["-Cpp_exceptions", "off"]
        f = flags + (["-Cpp_exceptions", "on"] if job["extab"] else [])
        ok, _log, used = M.build_like_install(staged, obj, job["compiler"], f, retail)
        if not ok:
            continue
        n = text_len(obj)
        rec[key_size] = n
        if n != rt_len:
            continue
        sc = M.score(module, unit, obj, retail)
        if sc["pct"] == 100.0:
            PH.post_chain(obj, retail)
            sc = M.score(module, unit, obj, retail)
        # A body whose .text is not perfect still has a pct worth recording; the
        # comparison is between two builds of the same bytes, so it is like-for-like.
        rec[key_pct] = sc["pct"]
        if on:
            rec["reloc_on"] = 1 if sc.get("reloc_equal") else 0
    return rec


def build_jobs(args, units: list[dict]) -> list[dict]:
    jobs = []
    for u in units:
        module, unit = u["module"], u["unit"]
        srcs = [Path(s) for s in u["srcs"] if cand_ok(Path(s))]
        srcs = dedupe(srcs)
        if not srcs:
            continue
        asm = M.unit_paths(module, unit)["asm"]
        comps = (args.compilers.split(",") if args.compilers
                 else unit_compilers(module, unit, asm, u.get("hint_cc")))
        allow = [c for c in args.allow_compilers.split(",") if c]
        if allow:
            comps = [c for c in comps if c in allow] or comps
        jobs.append({"module": module, "unit": unit, "srcs": srcs,
                     "retail": u["retail"], "rt_len": u["rt_len"], "extab": u["extab"],
                     "compilers": comps, "flagsets": args.flagsets_list,
                     "stage": args.stage, "cands": len(srcs)})
    return jobs


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--plan", required=True,
                    help="json {unit: [srcs]} keyed 'module:unit'")
    ap.add_argument("--stage", type=int, default=1)
    ap.add_argument("--near", type=float, default=70.0,
                    help="stage-2: best stage-1 pct at or above this")
    ap.add_argument("--out", default=str(OUT))
    ap.add_argument("--db", default=str(OUT / "score.db"))
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--compilers", default="")
    ap.add_argument("--allow-compilers", default="")
    ap.add_argument("--flagsets", default="",
                    help="comma-separated recipe indices from RECIPES, or 'all'")
    ap.add_argument("--limit", type=int, default=0)
    a = ap.parse_args(argv)

    os.environ.setdefault("MWCC_TMP", str(Path(a.out) / "tmp"))
    PH.WORK = Path(a.out) / "harvest"
    (PH.WORK / "src").mkdir(parents=True, exist_ok=True)
    (Path(a.out) / "obj").mkdir(parents=True, exist_ok=True)

    if a.flagsets:
        idx = range(len(RECIPES)) if a.flagsets == "all" else [
            int(x) for x in a.flagsets.split(",")]
        a.flagsets_list = [RECIPES[i] for i in idx]
    else:
        a.flagsets_list = RECIPES if a.stage == 2 else [RECIPES[0]]

    db = sqlite3.connect(ROOT / "scratch" / "data" / "project.db")
    db.row_factory = sqlite3.Row
    plan = json.loads(Path(a.plan).read_text())
    units = []
    for key, srcs in sorted(plan.items()):
        module, _, unit = key.partition(":")
        row = db.execute("SELECT status, text_size FROM unit WHERE module=? AND name=?",
                         (module, unit)).fetchone()
        if row is None or row["status"] == "matched":
            continue
        paths = M.unit_paths(module, unit)
        retail = Path(paths["retail"])
        if not retail.is_file():
            continue
        snap = Path(a.out) / "retail" / module / f"{unit}.o"
        if not snap.is_file():
            snap.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(retail, snap)
        hint = db.execute("SELECT compiler FROM hint WHERE unit=?", (unit,)).fetchone()
        units.append({"module": module, "unit": unit, "srcs": srcs,
                      "retail": str(snap), "rt_len": text_len(snap),
                      "extab": PH.has_extab(snap),
                      "hint_cc": hint["compiler"] if hint else None})
    db.close()

    if a.stage == 2:
        con = conn_to(Path(a.db))
        near = {r[0]: r[1] for r in con.execute(
            "SELECT unit, best_pct FROM relm_unit WHERE hit=0 AND (best_pct>=? OR unit IN "
            "(SELECT unit FROM relm_score WHERE pct IS NOT NULL))",
            (a.near,))}
        con.close()
        keep = []
        for u in units:
            if u["unit"] in near:
                u["stage"] = 2
                keep.append(u)
        units = keep
    if a.stage == 3:
        con = conn_to(Path(a.db))
        con.row_factory = sqlite3.Row
        best = {r["unit"]: r for r in con.execute(
            "SELECT unit, module, best_src, best_compiler, best_flags, hit FROM relm_unit "
            "WHERE best_src != ''")}

        # A unit whose every build missed retail's length still has a body worth an A/B:
        # the mode's effect on *length* is the measurement, and taking the closest build
        # keeps the comparison on real code instead of dropping 80% of the corpus.
        closest = {r["unit"]: r for r in con.execute(
            "SELECT s.unit, s.src, s.compiler, s.flags FROM relm_score s "
            "JOIN (SELECT unit, MIN(ABS(cand_len - rt_len)) d FROM relm_score "
            "      WHERE cand_len > 0 GROUP BY unit) b "
            "  ON b.unit = s.unit AND ABS(s.cand_len - s.rt_len) = b.d "
            "WHERE s.cand_len > 0 GROUP BY s.unit")}
        con.close()
        bykey = {u["unit"]: u for u in units}
        keep = []
        todo = dict(best)
        for unit, u0 in bykey.items():
            if unit not in todo and unit in closest:
                r = closest[unit]
                todo[unit] = {"unit": unit, "best_src": r["src"],
                              "best_compiler": r["compiler"], "best_flags": r["flags"]}
        for unit, r in todo.items():
            u = bykey.get(unit)
            if not u:
                continue
            u = {**u, "stage": 3, "src": r["best_src"],
                 "compiler": r["best_compiler"] or "GC/1.3",
                 "flags": (r["best_flags"] or "-O4,p").split()}
            keep.append(u)
        units = keep
        if a.limit:
            units = units[: a.limit]
        print(f"{len(units)} units to A/B", flush=True)
        con = conn_to(Path(a.db))
        t0 = time.time()
        with ThreadPoolExecutor(max_workers=max(1, a.jobs)) as ex:
            for rec in ex.map(lambda j: ab_unit(a, j), units):
                con.execute(
                    "insert or replace into relm_mode_ab values (?,?,?,?,?,?,?,?,?,?,?)",
                    (rec["unit"], rec["module"], rec["src"], rec["compiler"],
                     rec["pct_off"], rec["size_off"], rec["pct_on"], rec["size_on"],
                     rec["rt_len"], rec["reloc_on"], time.time()))
        con.commit()
        con.close()
        print(f"A/B done in {round(time.time() - t0, 1)}s")
        return 0
    if a.limit:
        units = units[: a.limit]
    jobs = build_jobs(a, units)
    print(f"{len(jobs)} units to score at stage {a.stage}", flush=True)

    t0 = time.time()
    done = 0
    hits: list[dict] = []
    scored: list[tuple] = []
    reports: list[dict] = []
    con = conn_to(Path(a.db))

    def flush() -> None:
        now = time.time()
        con.executemany(
            "insert or replace into relm_score values (?,?,?,?,?,?,?,?,?,?,?,?,?)",
            [tuple(r) + (now,) for r in scored])
        for r in reports:
            con.execute(
                "insert or replace into relm_unit values (?,?,?,?,?,?,?,?,?,?,?)",
                (r["unit"], r["module"], r.get("cands", 0), r["pct"],
                 r.get("compiler", ""), " ".join(r.get("flags", []) or []),
                 r.get("src", ""), r.get("rt_len", 0), r.get("cand_len", -1),
                 1 if r.get("hit") else 0, now))
        for h in hits:
            con.execute("insert or replace into relm_hit values (?,?,?,?,?,?,?,?,?)",
                        (h["unit"], h["module"], h["src"], h["sha"], h["compiler"],
                         " ".join(h["flags"]), h["stage"], now, "new"))
        con.commit()

    with ThreadPoolExecutor(max_workers=max(1, a.jobs)) as ex:
        for best, rows in ex.map(lambda j: unit_job(a, j), jobs):
            scored.extend(rows)
            reports.append(best)
            if best["hit"]:
                hits.append({"unit": best["unit"], "module": best["module"],
                             "src": best["src"], "sha": best["sha"],
                             "compiler": best["compiler"], "flags": best["flags"],
                             "stage": a.stage})
                print(f"  HIT {best['module']}:{best['unit']} {best['compiler']} "
                      f"{' '.join(best['flags'])}", flush=True)
            done += 1
            if done % 100 == 0:
                flush()
                scored.clear()
                reports.clear()
                print(f"  {done}/{len(jobs)} units, {len(hits)} hits, "
                      f"{round(time.time() - t0)}s", flush=True)
    flush()
    con.close()
    print(f"stage {a.stage}: {len(hits)} hits, {len(jobs)} units, "
          f"{round(time.time() - t0, 1)}s")
    return 0 if hits else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
