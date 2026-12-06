#!/usr/bin/env python3
"""Blind-search surface: generate many bodies, cluster their residuals, try each fixer.

The existing batch tools each cover one family (`experiment` = hand-written trials,
`permute_run` = registered strategies, `spell_variants` = spellings, `match_sweep` =
compiler x flags).  This module supplies the loop around them:

  * `variant_fanout`  generate from EVERY registered lever at once, score through the
                      install path, rank by the progress tuple.  The "throw shit" call.
  * `residual_cluster` group a batch of bodies by the residual they hit, so 200 shots
                      read as "181 of these are one class, 14 are another".
  * `fixer_fanout`    run each proposed mechanical fixer alone and report its delta; the
                      all-or-nothing post chain hides which single edit helped.
  * `residual_twin`   a unit that was CLOSED with the same residual class, and the source
                      that closed it (a concrete edit to steal, not a fixer name).
  * `near_object`     matched units whose retail .text equals this unit's modulo relocs.
  * `insn_diff_tool` / `mnemonic_diff_tool`  the two CLI differs, exposed read-only.

Everything here writes only under `scratch/`, never installs, and never changes
`unit.status`.  `record=False` cells skip the measurement memo so a fanout does not
contend with the running factory for the write lock.
"""
from __future__ import annotations

import hashlib
import json
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import body_sweep as BS
import cand_search as CS
import match as M
import paths

ROOT = paths.ROOT


def suggest_fixers(name: str, catalogue, n: int = 3) -> list[str]:
    """Closest registered fixer names to a misspelled/inverted name (defect #1815).

    Kept standalone so the regression check can exercise it without a compile. The caller
    reports the names but never runs them on the lane's behalf: choosing a fixer is a
    decision, and a silent substitution would hide the original typo.
    """
    import difflib  # noqa: PLC0415
    return difflib.get_close_matches(name.split()[0], list(catalogue), n=n, cutoff=0.6)


# --------------------------------------------------------------------------- helpers

def _resolve(unit: str):
    from paths import resolve_unit  # noqa: PLC0415
    r = resolve_unit(unit)
    return r["module"], r["unit"], f"{r['module']}:{r['unit']}"


def _recipe(module: str, name: str, compiler: str | None, flags: list[str] | None):
    if compiler and flags:
        return compiler, list(flags)
    try:
        from handlers.lanes import resolve_recipe  # noqa: PLC0415
        c, f = resolve_recipe(module, name)
        return compiler or c, list(flags or f)
    except Exception:  # noqa: BLE001
        return compiler or "GC/2.6", list(flags or ["-O4,p"])


def _base_text(src: str | None, text: str | None) -> str | None:
    if text:
        return text
    if src:
        try:
            return paths.input_path(src).read_text(errors="replace")
        except OSError:
            return None
    return None


def _candidate_text(full: str) -> str | None:
    try:
        import db  # noqa: PLC0415
        con = db.connect()
        try:
            row = con.execute(
                "SELECT path FROM candidate WHERE unit=? AND path IS NOT NULL "
                "ORDER BY ts DESC LIMIT 1", (full,)).fetchone()
        finally:
            con.close()
    except Exception:  # noqa: BLE001
        return None
    if row and row[0]:
        try:
            return (ROOT / row[0]).read_text(errors="replace")
        except OSError:
            return None
    return None


def _write(wave: str | None, module: str, name: str, text: str, i: int,
           suffix: str | None = None) -> Path:
    d = ROOT / "scratch" / "cand" / (wave or "fanout") / module
    d.mkdir(parents=True, exist_ok=True)
    h = hashlib.sha1(text.encode()).hexdigest()[:10]
    # The extension selects -lang=c vs c++ AND is what makes -Cpp_exceptions inference
    # possible for an extab unit; never hardcode `.c` (see match.stage_suffix).
    ext = M.stage_suffix(module, name, text, suffix)
    p = d / f"{name}.{i}.{h}{ext}"
    if not p.is_file() or p.read_text(errors="replace") != text:
        p.write_text(text)
    return p


def _classify(row: dict) -> str:
    """A coarse residual class from the tuple, so a batch can be grouped cheaply."""
    if not row.get("built"):
        return "compile"
    if row.get("installable"):
        return "exact"
    if not row.get("size_equal"):
        delta = (row.get("size") or {}).get("delta")
        return f"size{delta:+d}" if isinstance(delta, int) else "size"
    if not row.get("multiset_equal"):
        return "opcode-multiset"
    if (row.get("folded_exact") or 0) < 99.995:
        return "operand/fold"
    return "sequence/schedule"


def _measure(full: str, path: Path, compiler, flags, post: str, record: bool = False):
    try:
        return BS.one((full, str(path), compiler, list(flags or []), post or "", record))
    except Exception as exc:  # noqa: BLE001 - one bad cell is data
        return {"unit": full, "src": str(path), "built": False,
                "error": f"{type(exc).__name__}: {exc}"[:400]}


def _strategy_names(con, module: str = "") -> list[str]:
    """Registered strategies ordered by CONTEXTUAL payoff: this module first, then global.

    The old order summed every scope, so a lever that only ever fixed small `main` units was
    tried first on an `m89` dispatcher.  permute_effect is keyed (strategy, scope); rank by
    (this module's net, then the all-scope net).
    """
    try:
        return [r[0] for r in con.execute(
            "SELECT s.name FROM permute_strategy s "
            "LEFT JOIN (SELECT strategy, "
            "                  SUM(CASE WHEN scope=? THEN fixed ELSE 0 END) AS mfx, "
            "                  SUM(CASE WHEN scope=? THEN broke ELSE 0 END) AS mbr, "
            "                  SUM(fixed) AS fx, SUM(broke) AS br "
            "           FROM permute_effect GROUP BY strategy) e ON e.strategy=s.name "
            "ORDER BY (COALESCE(e.mfx,0)-COALESCE(e.mbr,0)) DESC, "
            "         (COALESCE(e.fx,0)-COALESCE(e.br,0)) DESC, s.name",
            (module, module))]
    except Exception:  # noqa: BLE001
        return [r[0] for r in con.execute("SELECT name FROM permute_strategy ORDER BY name")]


# --------------------------------------------------------------------------- fanout

def _generate(con, base: str, fn_name, module: str, gens: list[str], budget: int):
    """Generate variants from the requested lever families for ONE body."""
    import handlers.permute as P  # noqa: PLC0415
    out: list[tuple[str, str]] = []
    if "strategies" in gens:
        names = _strategy_names(con, module)
        per = max(1, (budget // 2) // max(1, len(names)))
        for sname in names:
            try:
                out += [(f"{sname}:{lab}", t)
                        for lab, t in P._gen_strategy(con, base, sname, per, fn_name)]
            except Exception:  # noqa: BLE001 - one bad strategy must not lose the run
                continue
    if "spellings" in gens:
        try:
            out += [(lab, t) for lab, t in P._gen_spellings(
                base, max(4, budget // 4), con=con, module=module)]
        except Exception:  # noqa: BLE001
            pass
    if "decl_order" in gens:
        try:
            out += [(f"decl:{lab}", t) for lab, t in P._gen_decl_order(
                base, max(2, budget // 6), fn_name)]
        except Exception:  # noqa: BLE001
            pass
    return out


def _measure_batch(full: str, module: str, name: str, items: list[tuple[str, str]],
                   comp, flags, post: str, wave, record: bool, jobs: int,
                   start: int = 1, suffix: str | None = None) -> list[dict]:
    work = []
    for i, (lab, t) in enumerate(items, start=start):
        work.append((lab, _write(wave, module, name, t, i, suffix)))
    rows: list[dict] = []
    with ThreadPoolExecutor(max_workers=jobs) as pool:
        futures = [(lab, pool.submit(_measure, full, p, comp, flags, post, record))
                   for lab, p in work]
        for lab, fut in futures:
            row = fut.result()
            row["label"] = lab
            row["path"] = (str(Path(row.get("src") or "").relative_to(ROOT))
                           if row.get("src") else "")
            rows.append(row)
    return rows


def variant_fanout(unit: str, src: str | None = None, text: str | None = None,
                   budget: int = 48, compilers: list[str] | None = None,
                   flags_sets: list[list[str]] | None = None, post: str = "",
                   wave: str | None = None, generators: list[str] | None = None,
                   top: int = 15, jobs: int = 2, record: bool = False,
                   rounds: int = 2, beam: int = 3, recipe_top: int = 3,
                   suffix: str | None = None) -> dict:
    """BEAM search over every registered lever: generate, measure, keep the top-K, repeat.

    Round 1 generates from the base body; each later round generates from the current
    beam's bodies, so a body that moved one dimension can be improved on the next instead
    of every shot being independent.  Stops when the best tuple does not improve or the
    budget is spent.  A compiler/flag grid is applied ONLY to the top `recipe_top` bodies
    (a full cross-product for every variant is wasted on bodies that never contend).

    generators: subset of ["strategies", "spellings", "decl_order"] (default all three).
    Every submitted body is measured (a compile failure is a row, not a drop); ranking is
    by (size_equal, multiset_equal, seq_exact, folded_exact), never positional pct.
    """
    import handlers.permute as P  # noqa: PLC0415

    module, name, full = _resolve(unit)
    base = _base_text(src, text) or _candidate_text(full)
    if base is None:
        return {"unit": full, "error": "no base body: pass src=, text=, or a stored candidate",
                "built": False}
    gens = generators or ["strategies", "spellings", "decl_order"]
    budget = max(8, min(int(budget), 240))
    top = max(1, min(int(top), budget))
    jobs = max(1, min(int(jobs), 8))
    rounds = max(1, min(int(rounds), 5))
    beam = max(1, min(int(beam), 8))
    recipe_top = max(0, min(int(recipe_top), 8))

    primary_comp, primary_flags = _recipe(module, name, (compilers or [None])[0],
                                          (flags_sets or [None])[0])
    primary = (primary_comp, list(primary_flags))
    grid: list[tuple[str, list[str]]] = []
    for c in (compilers or [primary_comp]):
        for f in (flags_sets or [primary_flags]):
            cell = (c, list(f))
            if cell not in grid:
                grid.append(cell)
    if primary not in grid:
        grid.insert(0, primary)

    base_path = _write(wave, module, name, base, 0, suffix)
    base_row = _measure(full, base_path, primary[0], primary[1], post, record)
    base_row["path"] = str(base_path.relative_to(ROOT))
    base_row["label"] = "base"
    base_obj = CS.objective(base_row) if base_row.get("built") else None

    con = P._connect()
    try:
        P._seed(con)
        fn_name = P._source_fn_name(base, name)
        seen = {hashlib.sha1(base.encode()).hexdigest()}
        measured: list[dict] = [base_row] if base_row.get("built") else []
        beam_texts: list[tuple[str, str]] = [(base, "base")]
        history: list[dict] = []
        best_obj = base_obj
        for r in range(rounds):
            variants: list[tuple[str, str]] = []
            for bt, _bloc in beam_texts:
                variants += _generate(con, bt, fn_name, module, gens, budget)
            fresh: list[tuple[str, str]] = []
            for lab, t in variants:
                h = hashlib.sha1(t.encode()).hexdigest()
                if h in seen:
                    continue
                seen.add(h)
                fresh.append((lab, t))
                if len(fresh) >= budget:
                    break
            if not fresh:
                break
            rows = _measure_batch(full, module, name, fresh, primary[0], primary[1],
                                  post, wave, record, jobs, start=1 + r * budget,
                                  suffix=suffix)
            measured += rows
            ranked = sorted([x for x in measured if x.get("built")],
                            key=lambda x: CS.objective(x), reverse=True)
            new_beam = ranked[:beam]
            cur_best = CS.objective(new_beam[0]) if new_beam else None
            history.append({"round": r, "generated": len(fresh), "measured": len(rows),
                            "best": list(cur_best) if cur_best else None})
            beam_texts = []
            for x in new_beam:
                if not x.get("path"):
                    continue
                try:
                    beam_texts.append(((ROOT / x["path"]).read_text(errors="replace"),
                                       x.get("label") or "beam"))
                except OSError:
                    continue
            if not beam_texts:
                break
            if best_obj is not None and cur_best is not None and cur_best <= best_obj:
                break
            best_obj = cur_best
    finally:
        con.close()

    # Phase 2: the recipe lattice, but only on the bodies that contend.
    if len(grid) > 1 and recipe_top:
        contenders = sorted([x for x in measured if x.get("built")],
                            key=lambda x: CS.objective(x), reverse=True)[:recipe_top]
        for bi, x in enumerate(contenders):
            try:
                txt = (ROOT / x["path"]).read_text(errors="replace")
            except OSError:
                continue
            for ci, (c, f) in enumerate(grid):
                if (c, list(f)) == (primary[0], list(primary[1])):
                    continue
                p = _write(wave, module, name, txt, 10000 + bi * 100 + ci, suffix)
                row = _measure(full, p, c, f, post, record)
                row["label"] = f"{x.get('label')}@{c}|{' '.join(f)}"
                row["path"] = str(p.relative_to(ROOT))
                measured.append(row)

    for row in measured:
        obj = CS.objective(row) if row.get("built") else None
        row["objective"] = list(obj) if obj is not None else None
        row["delta"] = (list(_sub(obj, base_obj))
                        if (obj is not None and base_obj is not None) else None)
        row["residual_class"] = _classify(row)

    ranked_all = sorted([x for x in measured if x.get("built")],
                        key=lambda x: CS.objective(x), reverse=True)
    # Dedupe by OBJECT identity: two sources can emit the same object, and compiling or
    # ranking the same object twice is pure waste.
    deduped: list[dict] = []
    by_obj: dict[str, dict] = {}
    for x in ranked_all:
        sha = x.get("obj_sha") or ""
        if sha and sha in by_obj:
            continue
        if sha:
            by_obj[sha] = x
        deduped.append(x)
    failed = [x for x in measured if not x.get("built")]
    classes = {c: sum(1 for r in deduped if r["residual_class"] == c)
               for c in sorted({r["residual_class"] for r in deduped})}
    return {
        "unit": full, "compiler": primary[0], "flags": primary[1],
        "generators": gens,
        "rounds": history, "beam": beam,
        "variants_generated": len(seen) - 1,
        "cells_measured": len(measured) - (1 if base_row.get("built") else 0),
        "failed_cells": len(failed),
        "failures": [{"label": r.get("label"), "error": (r.get("error") or "")[:200]}
                     for r in failed[:5]],
        "duplicate_objects": len(ranked_all) - len(deduped),
        "base": {"path": str(base_path.relative_to(ROOT)),
                 "objective": list(base_obj) if base_obj else None},
        "ranked": deduped[:top], "ranked_total": len(deduped),
        "classes": classes,
        "best": deduped[0] if deduped else None,
        "grading": ("rank by (size_equal, multiset_equal, seq_exact, folded_exact), "
                    "deduped by object identity; never positional pct"),
        "next": ("cluster the rows with residual_cluster, or raise rounds/beam"
                 if not (deduped and deduped[0].get("installable")) else
                 "installable: submit through land_manifest"),
    }

# --------------------------------------------------------------------------- cluster

def residual_cluster(unit: str, sources: list[str] | None = None,
                     texts: list[dict] | None = None, compiler: str | None = None,
                     flags: list[str] | None = None, post: str = "",
                     limit: int = 200, top: int = 20, jobs: int = 4,
                     suffix: str | None = None) -> dict:
    """Group candidate bodies by the residual they hit, with a representative each.

    `sources` are body paths (e.g. variant_fanout row.path values); `texts` are
    [{"label","text"}].  Every body is measured and classified; identical residual
    signatures collapse into one cluster, so a batch reads as a few walls.
    """
    module, name, full = _resolve(unit)
    comp, fl = _recipe(module, name, compiler, flags if flags is not None else None)
    items: list[tuple[str, Path]] = []
    for i, s in enumerate(sources or []):
        try:
            items.append((Path(s).name, paths.input_path(s)))
        except Exception:  # noqa: BLE001
            continue
    for i, t in enumerate(texts or []):
        txt = t.get("text") or ""
        if txt:
            items.append((str(t.get("label") or f"text{i}"),
                          _write(None, module, name, txt, 9000 + i,
                                 t.get("suffix") or suffix)))
    if not items:
        # default: every stored body for this unit
        try:
            import cand_store  # noqa: PLC0415
            for r in cand_store.get(full, min_pct=0)[:limit]:
                txt = r.get("src") or ""
                if txt:
                    items.append((r.get("sha1") or "stored",
                                  _write(None, module, name, txt,
                                         10000 + len(items),
                                         r.get("suffix") or suffix)))
        except Exception:  # noqa: BLE001
            pass
    if not items:
        return {"unit": full, "error": "no bodies: pass sources= or texts=", "clusters": []}
    items = items[:max(1, min(int(limit), 500))]

    jobs = max(1, min(int(jobs), 8))
    measured = []
    with ThreadPoolExecutor(max_workers=jobs) as pool:
        futures = [(lab, pool.submit(_measure, full, p, comp, fl, post, False))
                   for lab, p in items]
        for lab, fut in futures:
            measured.append(dict(fut.result(), label=lab))
    clusters: dict[tuple, dict] = {}
    for row in measured:
        fs = row.get("first_structural") or {}
        key = (row.get("residual_class") or _classify(row), fs.get("off"))
        c = clusters.setdefault(key, {
            "class": key[0], "first_off": key[1], "count": 0, "examples": [],
            "best": None, "one_edit_away": False})
        c["count"] += 1
        if len(c["examples"]) < 3:
            c["examples"].append({"label": row.get("label"),
                                  "retail": fs.get("retail"), "cand": fs.get("cand")})
        if row.get("built") and (c["best"] is None
                                 or CS.objective(row) > CS.objective(c["best"])):
            c["best"] = row
        # "one edit away": same size or a single residual block, and high fold.
        if row.get("size_equal") and (row.get("folded_exact") or 0) >= 90:
            c["one_edit_away"] = True

    out = []
    for c in clusters.values():
        best = c["best"] or {}
        out.append({"class": c["class"], "first_off": c["first_off"],
                    "count": c["count"], "one_edit_away": c["one_edit_away"],
                    "best_label": best.get("label"),
                    "best_path": best.get("path"),
                    "best_objective": list(CS.objective(best)) if best.get("built") else None,
                    "examples": c["examples"]})
    out.sort(key=lambda r: (-r["count"], r["class"]))
    return {"unit": full, "measured": len(measured),
            "clusters": out[:max(1, min(int(top), 100))],
            "cluster_count": len(out),
            "next": ("push the largest cluster with fixer_fanout or variant_fanout on its "
                     "representative; a lone cluster is a new class"
                     if out else "nothing measured")}


# --------------------------------------------------------------------------- fixers

def fixer_fanout(unit: str, src: str | None = None, text: str | None = None,
                 fixers: list[str] | None = None, compiler: str | None = None,
                 flags: list[str] | None = None, post: str = "", top: int = 12,
                 suffix: str | None = None) -> dict:
    """Run each proposed mechanical fixer ALONE and report its delta.

    `post_chain` is gated and all-or-nothing: it refuses every step on a size delta and
    otherwise hides which single edit helped.  This tries one fixer per cell.
    """
    module, name, full = _resolve(unit)
    comp, fl = _recipe(module, name, compiler, flags if flags is not None else None)
    base = _base_text(src, text) or _candidate_text(full)
    if base is None:
        return {"unit": full, "error": "no base body: pass src= or text=", "trials": []}
    path = _write(None, module, name, base, 0, suffix)
    from handlers.protofast import FIXERS, post_chain, post_plan  # noqa: PLC0415
    try:
        plan = post_plan(full, src=str(path), compiler=comp, flags=fl)
        planned = [f for f in (plan.get("planned_fixers") or []) if f in FIXERS]
    except Exception:  # noqa: BLE001
        planned = []
    requested = [f for f in (fixers or planned)]
    # A name that is not a registered fixer was DROPPED without a row, so "asked for 10, got 4
    # trials" could not be told apart from "6 fixers refused" - and a fixer carrying a flag
    # (`savereg_fold --unfold`) was dropped too even though post_chain accepts it (lane185
    # #556). Match on the first token and report every miss.
    names = [f for f in requested if f.split()[0] in FIXERS]
    unknown = [f for f in requested if f.split()[0] not in FIXERS]
    if not names:
        names = planned or list(FIXERS)[:min(12, len(FIXERS))]
    # DEFECT #1815: an unknown name returned only "not a registered fixer", so a plausible
    # inversion like `shape_store_save` gave no route to the registered `store_save_shape`.
    # Name the closest catalogue entries in the same row the lane already reads; do not guess
    # by running them - the caller still chooses which fixer to try.
    rows = []
    for f in unknown:
        msg = "not a registered fixer: the name is not in the fixer catalogue, so it never ran"
        close = suggest_fixers(f, FIXERS)
        if close:
            msg += f"; closest registered name(s): {', '.join(close)}"
        rows.append({"fixer": f, "ok": False, "ran": False, "error": msg,
                     "suggestions": close})
    for f in names[:max(1, min(len(names), 40))]:
        try:
            chain = post_chain(full, str(path), fixes=[f], compiler=comp, flags=fl)
        except Exception as exc:  # noqa: BLE001
            rows.append({"fixer": f, "ok": False,
                         "error": f"{type(exc).__name__}: {exc}"[:200]})
            continue
        # A trial row with an empty reason told a lane nothing, and the summary then asserted
        # "no solo fixer moved it" although insdel_word had closed the unit (lane109 #248).
        # Fall back to the first non-ok step's own message, then the tail of the post log.
        reason = ((chain.get("first_blocking_reason") or {}).get("reason") or "")
        if not reason:
            for st in (chain.get("steps") or []):
                msg = (st.get("message") or st.get("log") or "").strip()
                if msg and st.get("status") not in ("ok", "skip"):
                    reason = msg.splitlines()[-1]
                    break
        if not reason:
            tail = (chain.get("post_log_tail") or chain.get("post_log") or "").strip()
            reason = tail.splitlines()[-1] if tail else ""
        rows.append({"fixer": f,
                     "ok": bool(chain.get("after_ok")),
                     "size_equal": chain.get("after_size_equal"),
                     "seq_exact": chain.get("after_seq_exact"),
                     "folded_exact": chain.get("after_folded_exact"),
                     "reason": reason[:300],
                     "command": chain.get("command") or chain.get("post_command") or ""})
    rows.sort(key=lambda r: (bool(r.get("ok")), bool(r.get("size_equal")),
                             r.get("seq_exact") or -1, r.get("folded_exact") or -1),
              reverse=True)
    _shown = rows[:max(1, min(int(top), 40))]
    return {"unit": full, "compiler": comp, "flags": fl, "base": str(path.relative_to(ROOT)),
            "requested": len(requested), "tried": len(rows),
            "returned": len(_shown), "unknown_fixers": unknown,
            **({"trials_truncated": True,
                "trials_note": (f"showing {len(_shown)} of {len(rows)} trials; raise `top`")}
               if len(_shown) < len(rows) else {}),
            "trials": _shown,
            "best": rows[0] if rows else None,
            "next": ("a solo fixer reached the install verdict; chain it and land"
                     if rows and rows[0].get("ok") else
                     "no solo fixer moved it: the residual is a source change (variant_fanout)")}


# --------------------------------------------------------------------------- twins

def residual_twin(unit: str, src: str | None = None, text: str | None = None,
                  limit: int = 10) -> dict:
    """Matched units that were closed with the same residual class, and the source that did it.

    Reads finding_unit's klass/off (the residual a lane recorded) and unit.c_path, so an
    agent can copy the concrete edit that closed the twin instead of guessing.
    """
    module, name, full = _resolve(unit)
    comp, fl = _recipe(module, name, None, None)
    base = _base_text(src, text) or _candidate_text(full)
    row = {}
    if base is not None:
        row = _measure(full, _write(None, module, name, base, 0), comp, fl, "", False)
    klass = _classify(row) if row else None
    fs = (row.get("first_structural") or {})
    try:
        import db  # noqa: PLC0415
        con = db.connect()
        try:
            rows = [dict(r) for r in con.execute(
                "SELECT f.module||':'||f.unit AS unit, f.klass, f.off, f.claim, "
                "       u.c_path AS source "
                "FROM finding_unit f JOIN unit u "
                "  ON u.module=f.module AND u.name=f.unit "
                "WHERE u.status='matched' AND u.module||':'||u.name<>? "
                "ORDER BY (f.klass=?) DESC, f.ts DESC LIMIT ?",
                (full, klass or "", max(1, min(int(limit), 50))))]
        finally:
            con.close()
    except Exception as exc:  # noqa: BLE001
        return {"unit": full, "error": f"{type(exc).__name__}: {exc}"}
    same = [r for r in rows if r.get("klass") == klass]
    near = [r for r in rows if r.get("klass") != klass]
    # When no same-class twin exists the rows are NEAR-class recall, not twins. Presenting them
    # under `twins` read as "these closed the same residual" (defect #237).
    return {"unit": full, "class": klass, "first_structural": fs or None,
            "twins": (same or [])[:max(1, min(int(limit), 50))],
            "near_class": near[:max(1, min(int(limit), 50))],
            "same_class": len(same),
            "next": ("read the twin's source and transfer that edit" if same
                     else "no same-class twin recorded; `near_class` holds other classes' "
                          "closures as recall only")}


def near_object(unit: str, scan: int = 1500, limit: int = 10) -> dict:
    """Matched units whose retail .text equals this unit's modulo relocations.

    A body someone already wrote that compiles to the same bytes is the cheapest close;
    this is the read-only version of twin_harvest's object join.
    """
    import match as M  # noqa: PLC0415
    import twin_harvest as TH  # noqa: PLC0415
    module, name, full = _resolve(unit)
    try:
        target = M.retail_obj(name, module)
        tm = TH.mask_text(target)
    except Exception as exc:  # noqa: BLE001
        return {"unit": full, "error": f"{type(exc).__name__}: {exc}"}
    if not tm:
        return {"unit": full, "error": "retail object has no .text"}
    tmask, _trel = tm
    try:
        import db  # noqa: PLC0415
        con = db.connect()
        try:
            # Only a unit whose .text SIZE matches can be byte-identical; an arbitrary
            # LIMIT over all matched units missed the exact twin (mbg1:fn_20_7900 has one
            # at mbg0:fn_19_7900).
            rows = [dict(r) for r in con.execute(
                "SELECT module, name, c_path FROM unit WHERE status='matched' "
                "AND c_path IS NOT NULL AND text_size=? AND module||':'||name<>? LIMIT ?",
                (len(tmask), full, max(1, min(int(scan), 6000))))]
            cluster = con.execute("SELECT cluster FROM twin_cluster WHERE unit=?",
                                  (full,)).fetchone()
            if cluster:
                rows += [dict(r) for r in con.execute(
                    "SELECT u.module, u.name, u.c_path FROM twin_cluster tc "
                    "JOIN unit u ON u.module||':'||u.name=tc.unit "
                    "WHERE tc.cluster=? AND u.status='matched' AND u.c_path IS NOT NULL "
                    "AND tc.unit<>?", (cluster[0], full))]
        finally:
            con.close()
    except Exception as exc:  # noqa: BLE001
        return {"unit": full, "error": f"{type(exc).__name__}: {exc}"}
    # The size-filtered set and the twin-cluster set overlap; one entry per unit.
    _seen = set()
    _uniq = []
    for r in rows:
        key = f"{r['module']}:{r['name']}"
        if key in _seen:
            continue
        _seen.add(key)
        _uniq.append(r)
    rows = _uniq
    hits = []
    for r in rows:
        try:
            obj = M.retail_obj(r["name"], r["module"])
            m = TH.mask_text(obj)
        except Exception:  # noqa: BLE001
            continue
        if m and m[0] == tmask:
            hits.append({"unit": f"{r['module']}:{r['name']}", "source": r["c_path"]})
            if len(hits) >= max(1, min(int(limit), 50)):
                break
    return {"unit": full, "text_bytes": len(tmask), "scanned": len(rows),
            "hits": hits, "count": len(hits),
            "next": ("copy the twin's body and rename its symbols (clone_convert)"
                     if hits else "no byte-identical retail body among matched units")}


# --------------------------------------------------------------------------- raw differs

def insn_diff_tool(unit: str, source: str | None = None, text: str | None = None,
                   compiler: str | None = None, flags: list[str] | None = None,
                   post: str = "", limit: int = 25, suffix: str | None = None,
                   src: str | None = None) -> dict:
    """Instruction-level word diff (capstone operands) of a body against retail."""
    import insn_diff  # noqa: PLC0415
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    module, name, full = _resolve(unit)
    comp, fl = _recipe(module, name, compiler, flags if flags is not None else None)
    # `src` was accepted by the schema's siblings and silently ignored here: a lane passed the
    # file it had just measured and got the STORED body's numbers instead (lane107 #242 - 243
    # words reported where probe_body measured 252 for the same file).
    source = source or src
    src = source
    if src is None:
        base = _base_text(None, text) or _candidate_text(full)
        if base is None:
            return {"unit": full, "error": "no body: pass source= or text="}
        src = str(_write(None, module, name, base, 0, suffix))
    out = prepare_candidate(full, src, comp, fl, post or "")
    if not out.get("built"):
        return {"unit": full, "built": False, "error": (out.get("error") or "")[:600]}
    d = insn_diff.diff(Path(out["obj"]), Path(out["retail"]),
                       limit=max(1, min(int(limit), 200)))
    d["unit"] = full
    return d


def mnemonic_diff_tool(unit: str, source: str | None = None, text: str | None = None,
                       compiler: str | None = None, flags: list[str] | None = None,
                       post: str = "", src: str | None = None,
                       suffix: str | None = None) -> dict:
    """Opcode-sequence diff (register choice ignored): what the body DOES differently."""
    import mnemonic_diff  # noqa: PLC0415
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    module, name, full = _resolve(unit)
    comp, fl = _recipe(module, name, compiler, flags if flags is not None else None)
    src = source or src
    if src is None:
        base = _base_text(None, text) or _candidate_text(full)
        if base is None:
            return {"unit": full, "error": "no body: pass source= or text="}
        src = str(_write(None, module, name, base, 0, suffix))
    out = prepare_candidate(full, src, comp, fl, post or "")
    if not out.get("built"):
        return {"unit": full, "built": False, "error": (out.get("error") or "")[:600]}
    cand = mnemonic_diff.mnemonics(Path(out["obj"]))
    retail = mnemonic_diff.mnemonics(Path(out["retail"]))
    first = None
    for i, (a, b) in enumerate(zip(cand, retail)):
        if a != b:
            first = {"index": i, "cand": a, "retail": b}
            break
    return {"unit": full, "size": {"cand": len(cand), "retail": len(retail),
                                   "delta": len(cand) - len(retail)},
            "identical": cand == retail, "first": first,
            "cand_only": sorted(set(cand) - set(retail)),
            "retail_only": sorted(set(retail) - set(cand))}


def _sub(a, b) -> tuple:
    return tuple((x or 0) - (y or 0) for x, y in zip(a, b))
