#!/usr/bin/env python3
"""Recipe inference from evidence instead of a matrix sweep.

The unit build flags tool answers "what would the tree use"; the sweep tables answer "what
has been tried". Neither answers the lane's real question: given this retail body, which
compiler/flags are *supported by evidence*, and which recorded recipes are contradicted?

`recipe_solve` ranks recipes by:
  * the unit's own measured candidates (tuple quality),
  * matched peers in the same module/TU (`recipe_prior`),
  * the unit's hint and best-lift rows,
  * retail features that constrain flags (extab, paired-single, jump tables, frame size).

It never compiles. The output names the recipe to measure first and the evidence behind it.
"""
from __future__ import annotations

import json
import time

import paths


def _resolve(unit: str):
    resolved = paths.resolve_unit(unit)
    return resolved["module"], resolved["unit"], f"{resolved['module']}:{resolved['unit']}"


def _flags(raw) -> list[str]:
    if raw is None:
        return []
    if isinstance(raw, list):
        return [str(x) for x in raw]
    text = str(raw).strip()
    if not text:
        return []
    try:
        value = json.loads(text)
        if isinstance(value, list):
            return [str(x) for x in value]
        if isinstance(value, str):
            text = value
    except (TypeError, ValueError):
        pass
    return text.split()


def _key(compiler, flags) -> str:
    return f"{compiler or '?'} {' '.join(_flags(flags))}".strip()


def _tuple(row: dict) -> list:
    return [int(row.get("size_equal") or 0), int(row.get("multiset_equal") or 0),
            float(row.get("seq_exact") or 0.0), float(row.get("folded_exact") or 0.0)]


def recipe_solve(unit: str, limit: int = 12) -> dict:
    """Rank the recipes evidence supports for this unit and name the one to measure first."""
    started = time.time()
    module, name, full = _resolve(unit)
    diag: dict = {"errors": {}, "tables": {}}
    found: dict[str, dict] = {}

    def add(compiler, flags, source: str, weight: float, quality: float = 0.0,
            evidence: str = "", tuple_value=None, post: str = "") -> None:
        if not compiler and not flags:
            return
        key = _key(compiler, flags)
        row = found.setdefault(key, {
            "compiler": compiler or "", "flags": _flags(flags),
            "support": 0.0, "sources": [], "evidence": [], "best_tuple": None,
            "quality": 0.0, "post": post,
        })
        row["support"] += float(weight)
        row["quality"] = max(row["quality"], float(quality or 0.0))
        if source not in row["sources"]:
            row["sources"].append(source)
        if evidence and evidence not in row["evidence"]:
            row["evidence"].append(evidence[:240])
        if tuple_value is not None:
            current = row["best_tuple"] or [0, 0, 0.0, 0.0]
            if (tuple_value[0], tuple_value[2], tuple_value[3]) > (
                    current[0], current[2], current[3]):
                row["best_tuple"] = tuple_value
        if post:
            row["post"] = post

    try:
        from handlers.units import unit_build_flags  # noqa: PLC0415
        build = unit_build_flags(full)
        obs = build.get("observed_recipe") or {}
        add(obs.get("compiler"), obs.get("flags"), "measured-best", 4.0,
            quality=obs.get("seq_exact") or 0.0,
            evidence=f"best measured candidate scores {obs.get('seq_exact')}% on this unit")
        add(build.get("compiler"), build.get("flags"), "tree-default", 1.0,
            evidence="what the build would use")
        diag["build"] = {"found": build.get("found"), "installed": build.get("installed"),
                         "recipe_disagreement": build.get("recipe_disagreement"),
                         "reason": build.get("reason")}
    except Exception as exc:  # noqa: BLE001
        diag["errors"]["unit_build_flags"] = f"{type(exc).__name__}: {exc}"[:240]

    try:
        from handlers.prior import recipe_prior  # noqa: PLC0415
        prior = recipe_prior(full, limit=12)
        for row in prior.get("peer_recipes") or []:
            add(row.get("compiler"), row.get("flags"), "module-peer",
                min(3.0, 0.4 + 0.05 * float(row.get("peers") or 0)),
                evidence=(f"{row.get('peers')} matched peer(s) in this band, e.g. "
                          f"{', '.join((row.get('examples') or [])[:3])}"))
        diag["tables"]["recipe_prior"] = len(prior.get("peer_recipes") or [])
    except Exception as exc:  # noqa: BLE001
        diag["errors"]["recipe_prior"] = f"{type(exc).__name__}: {exc}"[:240]

    try:
        import db  # noqa: PLC0415
        con = db.connect()
        try:
            for row in con.execute(
                    "SELECT compiler, flags, post, size_equal, multiset_equal, seq_exact, "
                    "folded_exact, ts FROM candidate WHERE unit=? ORDER BY ts DESC LIMIT 40",
                    (full,)):
                # Forty stored copies of one body are not forty times the evidence.
                add(row["compiler"], row["flags"], "candidate", 0.75,
                    quality=row["seq_exact"] or 0.0, post=row["post"] or "",
                    tuple_value=_tuple(dict(row)),
                    evidence=f"stored candidate measured {row['seq_exact']}% at {row['ts']}")
            for row in con.execute(
                    "SELECT compiler, flags, pct, source FROM hint WHERE unit=? "
                    "ORDER BY pct DESC LIMIT 8", (name,)):
                add(row["compiler"], row["flags"], "hint", 2.0,
                    quality=row["pct"] or 0.0,
                    evidence=f"hint table measured {row['pct']}% ({row['source']})")
            for row in con.execute(
                    "SELECT best_recipe, best_pct FROM lift_score_best WHERE unit=? LIMIT 1",
                    (full,)):
                recipe = row["best_recipe"] or ""
                compiler, _, flags = recipe.partition(" ")
                if compiler:
                    add(compiler, flags, "lift-best", 2.0, quality=row["best_pct"] or 0.0,
                        evidence=f"best lift score {row['best_pct']}%")
            for row in con.execute(
                    "SELECT compiler, flags, stated_pct FROM atlas_truth WHERE "
                    "(module||':'||unit)=? ORDER BY ts DESC LIMIT 3", (full,)):
                add(row["compiler"], row["flags"], "atlas", 1.0,
                    quality=row["stated_pct"] or 0.0,
                    evidence="atlas row (may be stale; verify before trusting)")
            for row in con.execute(
                    "SELECT compiler, flags, accepted, pct FROM w_r2p3_matrix WHERE unit=? "
                    "AND accepted=1 ORDER BY pct DESC LIMIT 5", (full,)):
                add(row["compiler"], row["flags"], "matrix-accepted", 2.5,
                    quality=row["pct"] or 0.0,
                    evidence="a matrix cell accepted this recipe")
        finally:
            con.close()
    except Exception as exc:  # noqa: BLE001
        diag["errors"]["candidate"] = f"{type(exc).__name__}: {exc}"[:240]

    # Retail features constrain, they do not choose. Record them as contradictions.
    features: dict = {}
    try:
        import db  # noqa: PLC0415
        con = db.connect()
        try:
            def one(sql, args):
                row = con.execute(sql, args).fetchone()
                return dict(row) if row else None
            features["extab"] = one(
                "SELECT extab, text_size FROM cpp_unit WHERE module=? AND unit=?",
                (module, name))
            features["psq"] = one(
                "SELECT psq, psq_save, ps_arith FROM psq_false_wall WHERE module=? AND unit=?",
                (module, name))
            features["jumptable"] = one(
                "SELECT klass, text_pct FROM jt_class WHERE (module||':'||unit)=? "
                "ORDER BY ts DESC LIMIT 1", (full,))
            features["frame"] = one(
                "SELECT frame, kind FROM w_m89b_shape WHERE (module||':'||unit)=? LIMIT 1",
                (full,))
        finally:
            con.close()
    except Exception as exc:  # noqa: BLE001
        diag["errors"]["features"] = f"{type(exc).__name__}: {exc}"[:240]

    recipes = []
    for row in found.values():
        row["confidence"] = ("high" if row["support"] >= 3 and row["quality"] >= 50
                             else "medium" if row["support"] >= 1 else "low")
        row["score"] = round(row["support"] * (1.0 + row["quality"] / 100.0), 3)
        flags = " ".join(row["flags"])
        issues = []
        extab = (features.get("extab") or {}).get("extab") or 0
        if extab and "Cpp_exceptions off" in flags:
            issues.append("retail owns extab but the recipe disables C++ exceptions")
        psq = (features.get("psq") or {}).get("ps_arith") or 0
        if psq and "fp_contract off" in flags:
            issues.append("retail uses paired-single arithmetic but fp_contract is off")
        if issues:
            row["contradictions"] = issues
            row["score"] *= 0.5
        recipes.append(row)
    recipes.sort(key=lambda r: (-r["score"], -r["quality"]))
    top = recipes[0] if recipes else None
    return {
        "tool": "recipe_solve", "unit": full,
        "summary": {"recipes": len(recipes),
                    "top": (f"{top['compiler']} {' '.join(top['flags'])}".strip()
                            if top else None),
                    "top_confidence": top.get("confidence") if top else None,
                    "expected_pct": top.get("quality") if top else None,
                    "features": features},
        "recipes": recipes[:max(1, min(int(limit), 40))],
        "actions": ([{"tool": "unit_score",
                      "args": {"unit": full, "source": None,
                               "compiler": top["compiler"], "flags": top["flags"]},
                      "why": ("measure the best-supported recipe against the current body "
                              "before trying another"),
                      "expected_gain": 2, "cost": 1}]
                    if top else []),
        "diagnostics": diag,
        "next": ("measure recipes[0] (cost 1 compile); if it does not beat the recorded "
                 "tuple, the wall is not the recipe" if top else
                 "no recipe evidence; collect a candidate or a hint first"),
    }
