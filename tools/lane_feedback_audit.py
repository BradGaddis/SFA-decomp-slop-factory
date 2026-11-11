#!/usr/bin/env python3
"""After a lane ends: can the factory loops actually USE what the lane found?

WHY THIS EXISTS
---------------
A lane's evidence only improves the next automatic pass if it lands in the tables the loops
read. Three ways it silently does not:
  * the lane wrote `tools/w_something.py` but never registered it, so `post_chain`, the
    factory's packaging stage and the wall priors cannot name it;
  * it is registered but absent from `reuse.WALL_FIXERS`, so the priors never recommend it;
  * the lane's body/recipe lives in `scratch/work/w_<lane>/` only, which `cand_search.acquire`
    does not read (it seeds from `candidate`, `wall_atlas_unit`, `lift_score_best`, the tree).

This audit checks each of those against the live database and the live registry, and exits
non-zero when a lane's finding cannot reach the loops. Run it at the end of every lane, after
its manifest is landed.

USAGE
    python3 tools/lane_feedback_audit.py --lane lane23
    python3 tools/lane_feedback_audit.py --all-lanes        # every lane with findings
    python3 tools/lane_feedback_audit.py --fixer-scripts    # registry-only audit
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))


def con() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=120)
    c.row_factory = sqlite3.Row
    c.execute("PRAGMA busy_timeout=120000")
    return c


def registry():
    from handlers import protofast as PF  # noqa: PLC0415
    import reuse  # noqa: PLC0415
    return PF.FIXERS, PF.CANONICAL_ORDER, reuse.WALL_FIXERS


def referenced_scripts() -> dict[str, set[str]]:
    """Every .py a post chain names: the registered recipes and the lane manifests.

    A "fixer" the audit cares about is one the project already RUNS as a post step. Scanning
    every w_*.py would flag the analysis tools (probes, reports, corpus builders) that are not
    fixers at all, which is noise rather than a gap.
    """
    refs: dict[str, set[str]] = {}
    files = [ROOT / "config" / "GF7E01" / "unit_post.json",
             ROOT / "config" / "GF7E01" / "unit_post_after.json"]
    files += list((ROOT / "scratch" / "work").glob("w_*/manifest.json"))
    files += list((ROOT / "scratch" / "work").glob("w_*/manifest*.json"))
    for f in files:
        try:
            data = json.loads(f.read_text())
        except (OSError, ValueError):
            continue
        if isinstance(data, list):
            cmds = [str(r.get("post") or "") + " " + str(r.get("post_after") or "")
                    for r in data if isinstance(r, dict)]
        elif isinstance(data, dict):
            cmds = [str(v) for v in data.values() if isinstance(v, str)]
        else:
            cmds = []
        for text in cmds:
            for m in re.finditer(r"tools/(\w+\.py)", text):
                refs.setdefault(m.group(1), set()).add(str(f.relative_to(ROOT)))
    return refs


def audit_registry() -> dict:
    """Every post step the project runs must be a registered fixer the loops can name."""
    fixers, order, wall_map = registry()
    registered = {spec[0] for spec in fixers.values()}
    # helper modules imported by fixers, not fixers themselves
    helpers = {"w_jt5_reg_alias.py", "w_ins_word_fix.py", "w_branch_split_fix.py",
               "w_del_dup_const_fix.py", "w_jt5_reg_alias.py"}
    refs = referenced_scripts()
    unregistered = sorted(script for script in refs
                          if script not in registered and script not in helpers)
    # A script named only by config/unit_post.json is a per-unit packaging step (data_fix,
    # drop_blob, comment_fix...): it takes the unit's own arguments, so "register it as a
    # fixer" would be wrong. A script named by a LANE manifest is the lane's own chain and
    # must be nameable, or the next automatic pass cannot use it.
    lane_only = [sc for sc in unregistered
                 if all(r.startswith("scratch/work/") for r in refs[sc])]
    missing = sorted(name for name, spec in fixers.items()
                     if not (ROOT / "tools" / spec[0]).is_file())
    walled = {f for fixes in wall_map.values() for f in fixes}
    # These are packaging steps every unit runs (symbol renames, section drops, the build's own
    # chain): they are not a "wall" and the priors do not recommend them.
    packaging = {"link_alias", "reloc_offset_alias", "autopost", "data_extern", "drop_data",
                 "pool_sym", "jumptable_sym", "local_sym_alias", "extab_len",
                 "reloc_addend", "reloc_canon", "pool_rename", "sym_size_fix"}
    unreachable = sorted(name for name in fixers
                         if name not in walled and name not in packaging)
    return {"registered_fixers": len(fixers),
            "post_scripts_referenced": len(refs),
            "unregistered_lane_scripts": {
                s: sorted(refs[s])[:3] for s in lane_only},
            "config_only_scripts_not_fixers": sorted(sc for sc in unregistered
                                                     if sc not in lane_only)[:20],
            "registered_but_missing_script": missing,
            "registered_but_no_wall_mapping": unreachable}


def audit_lane(lane: str) -> dict:
    c = con()
    try:
        findings = [dict(r) for r in c.execute(
            "SELECT unit, module, klass, topic, recipe, source FROM finding_unit "
            "WHERE author=? OR wave=?", (lane, lane))]
        # A lane's own work dir: manifest rows with ok=true are its closed units.
        manifests = list((ROOT / "scratch" / "work").glob(f"w_{lane}*/manifest.json"))
        rows = []
        for m in manifests:
            try:
                data = json.loads(m.read_text())
            except ValueError:
                continue
            if isinstance(data, dict):
                data = data.get("units") or []
            rows.extend(r for r in data if isinstance(r, dict) and r.get("ok"))
        # 1. Are the closed units' bodies reachable by cand_search.acquire?
        bodies = []
        for r in rows:
            unit = r.get("unit") or ""
            if ":" not in unit:
                unit = f"{r.get('module') or 'main'}:{unit}"
            status = c.execute("SELECT status FROM unit WHERE module=? AND name=?",
                               tuple(unit.split(":", 1))).fetchone()
            matched = bool(status and status[0] == "matched")
            cand = c.execute("SELECT 1 FROM candidate WHERE unit=? AND path=?",
                             (unit, r.get("src") or "")).fetchone()
            atlas = c.execute("SELECT 1 FROM wall_atlas_unit WHERE module=? AND unit=? "
                              "AND best_src=?", (*unit.split(":", 1), r.get("src") or "")
                              ).fetchone()
            bodies.append({"unit": unit, "matched": matched,
                           "src": r.get("src"),
                           "reachable": bool(matched or cand or atlas),
                           "via": "tree" if matched else ("candidate" if cand else
                                                          ("atlas" if atlas else ""))})
        # 2. Do the findings name recipes the config can use for a matched unit?
        try:
            mw_map = json.loads((ROOT / "config" / "GF7E01" / "unit_mw.json").read_text())
        except (OSError, ValueError):
            mw_map = {}
        recipes = []
        for f in findings:
            rec = (f.get("recipe") or "").strip()
            if not re.search(r"(GC|Wii)/\d", rec):
                continue
            unit = f.get("unit") or ""
            if ":" not in unit:
                unit = f"{f.get('module') or 'main'}:{unit}"
            module, _, name = unit.partition(":")
            recipes.append({"unit": unit, "recipe": rec[:60],
                            "unit_has_registered_recipe": bool(mw_map.get(name)
                                                               or mw_map.get(unit))})
        # 3. Strategies the lane registered: are they measured (so the yield ordering sees them)?
        zero = []
        try:
            zero = [r[0] for r in c.execute(
                "SELECT s.name FROM permute_strategy s LEFT JOIN permute_effect e "
                "ON e.strategy=s.name WHERE e.strategy IS NULL LIMIT 20")]
        except sqlite3.Error:
            pass
        return {"lane": lane, "findings": len(findings), "closed_rows": len(rows),
                "bodies": bodies, "recipe_findings": recipes[:10],
                "unmeasured_strategies": zero,
                "gaps": ([b["unit"] for b in bodies if not b["reachable"]]
                         + ([] if findings or not rows else ["no finding rows for this lane"]))}
    finally:
        c.close()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--lane")
    ap.add_argument("--all-lanes", action="store_true")
    ap.add_argument("--fixer-scripts", action="store_true")
    a = ap.parse_args(argv)
    out: dict = {"registry": audit_registry()}
    gaps = []
    gaps += [f"lane post script not registered as a fixer: {s}"
             for s in out["registry"]["unregistered_lane_scripts"]]
    gaps += [f"registered fixer has no script: {s}"
             for s in out["registry"]["registered_but_missing_script"]]
    if a.lane:
        res = audit_lane(a.lane)
        out["lane"] = res
        gaps += [f"{res['lane']}: body unreachable by acquire: {u}" for u in res["gaps"]]
    elif a.all_lanes:
        c = con()
        try:
            lanes = sorted({r[0] for r in c.execute(
                "SELECT DISTINCT author FROM finding_unit WHERE author IS NOT NULL "
                "AND author NOT LIKE 'mcp:%'")})
        finally:
            c.close()
        out["lanes"] = []
        for lane in lanes:
            res = audit_lane(lane)
            out["lanes"].append({"lane": lane, "findings": res["findings"],
                                 "closed_rows": res["closed_rows"],
                                 "unreachable": [b["unit"] for b in res["bodies"]
                                                 if not b["reachable"]]})
            gaps += [f"{lane}: body unreachable by acquire: {u}"
                     for u in out["lanes"][-1]["unreachable"]]
    out["gaps"] = gaps
    print(json.dumps(out, indent=1))
    return 0 if not gaps else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
