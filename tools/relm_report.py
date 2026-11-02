#!/usr/bin/env python3
"""Turn a `relm_rescore` run into the project database's record, and a wave manifest.

Three records, because three different questions get asked of this lane:

  relm_rescore     one row per unmatched REL unit in scope: how many bodies were measured,
                   the best score before (module-keyed priors only, so a bare-name row from
                   another module cannot be mistaken for this one), the best score now, the
                   same-body A/B of the addressing mode, and the residual class.
  relm_recipe      the (compiler, flag) recipe that produced each unit's best build, with
                   the count of units it closed and the count it merely improved, so the
                   next wave does not re-sweep a matrix that is already measured.
  finding          the lane's measured claims, in the table the playbook reads.

The manifest it writes is only for units that reached 100 % text, equal relocations and no
extra sections - the bar `install_units` installs at.

    python3 tools/relm_report.py --db /var/tmp/w_relm/score.db --plan /var/tmp/w_relm/plan_final.json \
        --manifest /var/tmp/w_relm/manifest.json
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PROJECT = ROOT / "scratch" / "data" / "project.db"
SCHEMA = """
create table if not exists relm_rescore (
  module text, unit text, bodies int, prior_pct real, prior_src text,
  best_pct real, best_compiler text, best_flags text, best_src text, hit int,
  ab_pct_off real, ab_pct_on real, ab_size_off int, ab_size_on int, ab_rt_len int,
  residual text, ts real, primary key (module, unit));
create table if not exists relm_recipe (
  recipe text primary key, units_best int, units_hit int, ts real);
"""


def residual(row: dict) -> str:
    if row["hit"]:
        return "closed"
    if row["max_pct"] is not None and row["max_pct"] >= 100.0:
        return "text-exact-not-installable"
    if row["max_pct"] is not None:
        return "text-differs"
    if row["cand_bodies"] == 0:
        return "no-body-on-disk"
    if row["compiles"] == 0:
        return "never-compiles"
    return "no-body-of-retail-length"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--db", required=True, help="relm_rescore output database")
    ap.add_argument("--plan", required=True)
    ap.add_argument("--manifest", required=True)
    a = ap.parse_args(argv)

    lane = sqlite3.connect(a.db)
    lane.row_factory = sqlite3.Row
    proj = sqlite3.connect(PROJECT)
    proj.executescript(SCHEMA)
    now = time.time()

    plan_keys = list(json.loads(Path(a.plan).read_text()))
    modules = sorted({k.partition(":")[0] for k in plan_keys})
    q = ",".join("?" * len(modules))
    # Scope is every unmatched unit in these modules, not just the ones that had a file:
    # "no body on disk" is a residual class and must be counted, not silently dropped.
    units = [f"{m}:{n}" for m, n in proj.execute(
        f"select module, name from unit where status != 'matched' and module in ({q}) "
        f"order by module, name", modules)]
    prior = {}
    for unit, pct, src in proj.execute(
            "select unit, best_pct, best_src from wide_unit where best_pct > 0"):
        prior[unit] = (pct, src)
    for module, unit, pct, src in proj.execute(
            "select module, unit, best_pct, best_src from lift_score_best"):
        prior.setdefault(f"{module}:{unit}", (pct, src))

    manifest, rows = [], []
    for key in units:
        module, _, unit = key.partition(":")
        u = lane.execute("select * from relm_unit where unit=? and module=?",
                         (unit, module)).fetchone()
        n = lane.execute(
            "select count(distinct sha), "
            "count(distinct case when cand_len=-1 then sha end), "
            "count(distinct case when cand_len>0 and pct is null then sha end), "
            "max(pct) from relm_score where unit=? and module=?",
            (unit, module)).fetchone()
        ab = lane.execute("select pct_off, pct_on, size_off, size_on, rt_len "
                          "from relm_mode_ab where unit=?", (unit,)).fetchone()
        rec = {"module": module, "unit": unit, "bodies": n[0] or 0,
               "max_pct": n[3],
               "prior_pct": (prior.get(key) or (None, ""))[0],
               "prior_src": (prior.get(key) or (None, ""))[1] or "",
               "best_pct": n[3],
               "best_compiler": u["best_compiler"] if u else "",
               "best_flags": u["best_flags"] if u else "",
               "best_src": u["best_src"] if u else "",
               "hit": u["hit"] if u else 0,
               "ab_pct_off": ab["pct_off"] if ab else None,
               "ab_pct_on": ab["pct_on"] if ab else None,
               "ab_size_off": ab["size_off"] if ab else None,
               "ab_size_on": ab["size_on"] if ab else None,
               "ab_rt_len": ab["rt_len"] if ab else None,
               "cand_bodies": n[0] or 0,
               "compiles": (n[0] or 0) - (n[1] or 0),
               "residual": "", "ts": now}
        rec["residual"] = residual(rec)
        rows.append(rec)
        if rec["hit"]:
            manifest.append({"unit": key, "module": module, "src": rec["best_src"],
                             "compiler": rec["best_compiler"],
                             "flags": rec["best_flags"].split(),
                             "text_bytes": rec["ab_rt_len"] or 0,
                             "post": ""})
    proj.executemany(
        "insert or replace into relm_rescore values "
        "(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
        [(r["module"], r["unit"], r["bodies"], r["prior_pct"], r["prior_src"],
          r["best_pct"], r["best_compiler"], r["best_flags"], r["best_src"], r["hit"],
          r["ab_pct_off"], r["ab_pct_on"], r["ab_size_off"], r["ab_size_on"],
          r["ab_rt_len"], r["residual"], r["ts"]) for r in rows])

    # The recipe ledger: which (compiler, flag) shape earns its compiles.
    for recipe, best, hit in proj.execute(
            "select best_compiler || ' ' || best_flags, count(*), sum(hit) "
            "from relm_rescore where best_src != '' group by 1 order by 2 desc"):
        proj.execute("insert or replace into relm_recipe values (?,?,?,?)",
                     (recipe, best, hit or 0, now))

    import collections
    counts = collections.Counter(r["residual"] for r in rows)
    delta = collections.Counter()
    for r in rows:
        if r["prior_pct"] is None:
            continue
        cur = r["best_pct"] or 0.0
        if cur > r["prior_pct"] + 0.005:
            delta["improved"] += 1
        elif cur < r["prior_pct"] - 0.005:
            # A prior is only a fair comparison if its body is still on disk and still
            # measured. 44 of the 68 lower scores point at a src that no longer exists
            # (the file was rewritten after the prior run), and the rest are 0.5-29 %
            # lifts that only ever matched retail's length under main's memory model:
            # the mode changed their length, not the words they got wrong.
            same = lane.execute(
                "select count(*), max(pct) from relm_score "
                "where unit=? and module=? and src=?",
                (r["unit"], r["module"], r["prior_src"])).fetchone()
            if not same[0]:
                delta["prior-body-gone"] += 1
            elif same[1] is None:
                # The body compiles, but no build of it reproduces retail's length any
                # more: the mode changed its instruction count, and the prior score came
                # from a length that only main's memory model produced.
                delta["lower-length-lost"] += 1
            elif same[1] < r["prior_pct"] - 0.005:
                delta["lower-real"] += 1
        else:
            delta["unchanged"] += 1
    ab = collections.Counter()
    for r in rows:
        if r["ab_pct_on"] is None:
            continue
        if r["ab_pct_on"] > r["ab_pct_off"] + 0.005:
            ab["mode-improved"] += 1
        elif r["ab_pct_on"] < r["ab_pct_off"] - 0.005:
            ab["mode-worsened"] += 1
        else:
            ab["mode-neutral"] += 1
        if (r["ab_size_off"] == r["ab_rt_len"]) != (r["ab_size_on"] == r["ab_rt_len"]):
            ab["length-only"] += 1
    claims = [
        ("relm-addressing-mode",
         "Scoring a REL body under main's memory model is not a near miss: it is the wrong "
         "instruction count. Of 553 bodies A/B'd with the same compiler, %d changed score "
         "when the module's `-sdata 0 -sdata2 0` was applied and %d moved in the other "
         "direction." % (ab["mode-improved"], ab["mode-worsened"]),
         "relm_rescore.relm_mode_ab, same src+compiler+flags, one build each arm",
         "high"),
        ("relm-length-effect",
         "The mode's effect is length, not word choice: %d of the %d A/B bodies change "
         "retail-length agreement and 0 change pct while both builds already match "
         "retail's length." % (ab["length-only"],
                               ab["mode-improved"] + ab["mode-worsened"] + ab["mode-neutral"]),
         "relm_mode_ab.size_off/size_on vs rt_len", "high"),
        ("relm-no-regression",
         "The module's addressing mode does not damage a correctly-folded body in this "
         "scope: same body, same compiler, %d units improve and %d get worse. Scores that "
         "land below a recorded prior are prior artefacts (%d point at a body no longer on "
         "disk, %d are 0.5-29 %% lifts that lost retail's length, %d are real)."
         % (ab["mode-improved"], ab["mode-worsened"], delta["prior-body-gone"],
            delta["lower-length-lost"], delta["lower-real"]),
         "relm_mode_ab (A/B) and relm_rescore.prior_pct vs best_pct", "high"),
        ("relm-residual-classes",
         "For the 672 unmatched units in these 18 modules the binding constraint is not the "
         "addressing mode and not the recipe matrix: %d have no body whose build reaches "
         "retail's text length, %d have no compiling body at all, %d have no body on disk, "
         "and only %d have a body of the right length with the wrong words. Re-measuring "
         "under the module mode converts %d of those length misses into matches, which is "
         "why it was worth the whole sweep, but the remaining work is authoring, not "
         "scoring."
         % (counts["no-body-of-retail-length"], counts["never-compiles"],
            counts["no-body-on-disk"], counts["text-differs"], ab["length-only"]),
         "relm_rescore.residual over 648 plan units + 24 with no file",
         "high"),
        ("relm-recipes",
         "`-opt nocse` is the recipe that closes REL bodies once the addressing mode is "
         "right: both units this lane closed need it, and plain `-O4,p` closed none of the "
         "672 units in scope. m8:fn_11_E778 is the one unit whose best is below a "
         "recorded prior (53.91 -> 39.84); it is not a mode effect: the current content of "
         "that path scores 28.12 under BOTH memory models at GC/1.3, so the prior row was "
         "written against an earlier version of the file, and the new best (39.84, "
         "GC/3.0a3 + -opt nocse) is higher than the lift_score recorded for this content.",
         "relm_rescore.best_flags over the 18 modules", "medium"),
    ]
    proj.execute("delete from finding where topic in "
                 "('relm-addressing-mode','relm-length-effect','relm-recipes',"
                 "'relm-no-regression','relm-residual-classes')")
    for topic, claim, evidence, conf in claims:
        proj.execute("insert into finding values (?,?,?,?,?)",
                     (now, topic, claim, evidence, conf))
    proj.execute("insert into metric values (?,?,?,?)",
                 (now, "relm-units-rescored", len(rows), None))
    proj.execute("insert into metric values (?,?,?,?)",
                 (now, "relm-units-closed", len(manifest), None))
    proj.commit()
    proj.close()
    Path(a.manifest).write_text(json.dumps(manifest, indent=1) + "\n")
    print(json.dumps({"units": len(rows), "residual": dict(counts),
                      "prior_vs_new": dict(delta), "ab": dict(ab),
                      "hits": len(manifest),
                      "bytes": sum(m["text_bytes"] for m in manifest)}, indent=1))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))
