#!/usr/bin/env python3
"""One call that replaces a lane's opening sequence.

A lane used to spend its first calls assembling state from `close_kit`, `candidate_body`,
`unit_triage`, `family_lookup` and the DB, and several lost iterations to a number measured
under a different recipe. This returns the whole starting position in one compact answer:
the registered recipe, the best stored body written to a path, its measured tuple WITH the
recipe that produced it, what has already been tried, the twins/transplant options, and
three concrete next actions.

    python3 tools/lane_brief.py m5:fn_9_28E0
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))


def _split(key: str) -> tuple[str, str]:
    module, _, name = key.partition(":")
    return (module, name) if name else ("main", module)


def brief(unit: str, out_dir: str | None = None, bodies: int = 2) -> dict:
    import reuse  # noqa: PLC0415

    module, name = _split(unit)
    full = f"{module}:{name}"
    info = reuse.unit(full)
    if info.get("known") is False:
        # The reuse index is a cache. Refusing a real unit because the cache is stale sent a
        # lane to close_kit (mid15); build it once and retry.
        try:
            reuse.build()
        except Exception:  # noqa: BLE001 - the retry below reports the original reason
            pass
        import time as _time  # noqa: PLC0415
        _time.sleep(0.5)
        info = reuse.unit(full)
        if info.get("known") is False:
            raise ValueError(info.get("error") or "unknown unit")
    dead = reuse.dead_end(full, limit=20)
    try:
        import handlers.lanes as L  # noqa: PLC0415
        comp, flags = L.resolve_recipe(module, name, None, None)
        _mw, _fl, posts = L._conf()
        post = posts.get(full) or posts.get(name) or ""
        recipe = {"compiler": comp, "flags": flags, "post": post}
    except Exception as exc:  # noqa: BLE001
        recipe = {"error": f"{type(exc).__name__}: {exc}"}
    materialised = []
    try:
        import cand_store  # noqa: PLC0415
        import match as M  # noqa: PLC0415
        own = reuse._func_names(M.unit_paths(module, name)["retail"])
        target = Path(out_dir) if out_dir else (ROOT / "scratch" / "work" / "w_brief" / name)
        if not target.is_absolute():
            target = ROOT / target
        target.mkdir(parents=True, exist_ok=True)
        rows = cand_store.get(full, min_pct=0.0)
        # `w_cand_src.pct` is POSITIONAL. A body at 64 % positional can be at 92 % folded,
        # and the brief then pointed a lane at the worse body (finish8). Order by the
        # sequence-aligned measure when body_measure has it for the same sha1.
        seq_by_sha = {}
        try:
            import sqlite3  # noqa: PLC0415

            from reuse import connect as _rc  # noqa: PLC0415
            con = _rc()
            try:
                for sha, sq in con.execute("SELECT sha1, MAX(seq_exact) FROM body_measure "
                                           "WHERE unit=? GROUP BY sha1", (full,)):
                    if sha and sq is not None:
                        seq_by_sha[sha] = sq
            finally:
                con.close()
        except Exception:  # noqa: BLE001
            seq_by_sha = {}
        for row in rows:
            row["seq_exact"] = seq_by_sha.get(row.get("sha1"))
        rows.sort(key=lambda r: ((r.get("seq_exact") if r.get("seq_exact") is not None
                                  else -1), r.get("pct") or -1), reverse=True)
        if not any(r.get("seq_exact") is not None for r in rows):
            bodies_note_rank = ("no stored body has an aligned measurement, so this list is "
                                "ranked by POSITIONAL pct (do not use it as a target)")
        else:
            bodies_note_rank = ("ranked by stored seq_exact where available, then positional "
                                "pct")
        for row in rows:
            if not reuse._defines_function(row.get("src") or "", own):
                continue
            suffix = row.get("suffix") or ".c"
            path = target / f"{row['sha1'][:10]}{suffix}"
            if not path.is_file() or path.read_text(errors="replace") != row["src"]:
                path.write_text(row["src"])
            materialised.append({"src": str(path.relative_to(ROOT)),
                                 "sha1": row["sha1"], "pct": row.get("pct"),
                                 "seq_exact": row.get("seq_exact"),
                                 "pct_kind": "positional (not seq_exact)",
                                 "pct_means": "stored positional score of THIS body, not a "
                                              "sequence-aligned measure",
                                 "compiler": row.get("compiler"), "flags": row.get("flags")})
            if len(materialised) >= bodies:
                break
    except Exception as exc:  # noqa: BLE001
        materialised.append({"error": f"{type(exc).__name__}: {exc}"})

    steps = []
    nxt = info.get("next") or ""
    if materialised and "src" in materialised[0]:
        _b0 = materialised[0]
        steps.append(f"measure {_b0['src']} with the registered recipe (body_sweep / "
                     f"measure_batch); it has the highest stored seq_exact among the stored "
                     f"bodies (seq {_b0.get('seq_exact')}, positional "
                     f"{_b0.get('pct')}) - check its size delta, and prefer a NEWER "
                     f"handoff under scratch/work/w_*/ if one exists (the index only holds "
                     f"bodies a previous call stored)")
    if info.get("transplant", {}).get("available"):
        steps.append("reuse_transplant: a matched unit has byte-identical .text")
    elif info.get("transplant", {}).get("open_twins"):
        steps.append("open twins share the .text: one reconstruction installs for all "
                     f"({', '.join(info['transplant']['open_twins'][:4])})")
    if nxt.startswith("diff_report") or nxt.startswith("fixer chain"):
        steps.append("diff_report diagnose:4 for the residual classes, then post_chain "
                     "(chains now skip a no-op fixer)")
    elif nxt.startswith("cold"):
        steps.append("cold lift: use lift_context for arities and unit_frame for the slots")
    if info.get("stale"):
        steps.insert(0, "the indexed best_measured is STALE: re-measure the body below under "
                        "the registered recipe before trusting the headline tuple")
    stored_post = ((info.get("best_measured_recipe") or {}).get("post") or "")
    if stored_post and stored_post != (recipe.get("post") or ""):
        steps.insert(0, "the unit has a STORED measurement chain (best_measured.post); "
                        "measure with it before re-deriving anything")
    try:
        import sqlite3 as _sq  # noqa: PLC0415
        from reuse import connect as _rc2  # noqa: PLC0415
        _con = _rc2()
        try:
            size = info.get("text_size") or 0
            rows = _con.execute(
                "SELECT name FROM unit WHERE module=? AND status='matched' AND "
                "ABS(text_size - ?) <= 32 AND name != ? ORDER BY ABS(text_size - ?) LIMIT 3",
                (module, size, name, size)).fetchall()
        finally:
            _con.close()
        if rows:
            peers = ", ".join(f"src/GF7E01/{'' if module == 'main' else module + '/'}{r[0]}.c"
                              for r in rows)
            steps.append(f"sibling sources of about this size are already matched: {peers} "
                         f"- check their struct/loop shapes before writing one from scratch")
    except Exception:  # noqa: BLE001
        pass
    if dead.get("compilers_untried"):
        steps.append("untried compilers: " + ", ".join(dead["compilers_untried"][:4]))
    if not steps:
        steps.append("read the findings below; the unit may be exhausted")
    best = info.get("best_measured_recipe") or {}
    if best and not info.get("stale"):
        # A body_measure row can carry empty compiler/flags while the body compiles at the
        # recipe in `recipe` below; leaving them empty read as "no recipe" for a unit with a
        # 3,086-word body at 84 seq (big6).
        best = dict(best)
        best.setdefault("compiler", recipe.get("compiler"))
        best.setdefault("flags", recipe.get("flags"))
        if not best.get("compiler"):
            best["compiler"] = recipe.get("compiler")
        if not best.get("flags"):
            best["flags"] = recipe.get("flags")
        if isinstance(best.get("flags"), str):
            # The stored recipe is one command-line string; every other field here is a list.
            import shlex as _shlex  # noqa: PLC0415
            best["flags"] = _shlex.split(best["flags"])
        best["compiler_source"] = "body_measure" if (info.get("best_measured_recipe") or {}).get(
            "compiler") else "registered recipe default"
    return {
        "unit": full,
        "status": info.get("status"),
        "wall_source": ("reuse_index (a recorded wall is a statement about an earlier "
                        "toolchain; a body that compiles now makes it stale)"),
        "text_size": info.get("text_size"),
        "text_size_unit": "bytes",
        "wall": info.get("wall"),
        "recipe": recipe,
        "stored_post": stored_post,
        "stored_post_means": ("the chain the best stored measurement used; differs from "
                              "recipe.post when the unit has no registered recipe"),
        "best_measured": (None if info.get("stale") else (best or None)),
        "stale_best_measured": (info.get("best_measured_recipe")
                                if info.get("stale") else None),
        "next_action": nxt,
        "next_steps": steps[:4],
        "bodies": materialised,
        "bodies_rank": bodies_note_rank,
        "bodies_note": ("each body's `pct` is its stored score under the recipe in that row; "
                        "`best_measured` is the best body_measure row and can be a different "
                        "recipe - measure the body you use with the registered recipe"),
        "best_measured_matches_body": bool(
            materialised and materialised[0].get("sha1")
            and (info.get("best_measured_recipe") or {}).get("sha1")
            == materialised[0]["sha1"]),
        "evidence": info.get("evidence"),
        "dead_end": {k: dead.get(k) for k in
                     ("measurements", "compilers_tried", "compilers_untried",
                      "flag_sets_tried", "post_chains_tried", "fixers_tried")},
        "findings": info.get("findings", [])[:3],
        "twins": info.get("twins", []),
        "transplant": info.get("transplant"),
        "stale": info.get("stale"),
        "best_measured_stale": bool(info.get("stale")),
        "stale_reason": info.get("stale_reason"),
    }


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("--out-dir")
    ap.add_argument("--bodies", type=int, default=2)
    a = ap.parse_args(argv)
    print(json.dumps(brief(a.unit, a.out_dir, a.bodies), indent=1, default=str))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
