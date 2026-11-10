#!/usr/bin/env python3
"""Prior-work tools: what the project already learned, in one place and in time order.

The project accumulates bodies, measurements, findings, twin/shape clusters and per-word
trials across waves.  `reuse_unit` joins them for one unit; these tools add the dimensions
it lacks: chronology, the edit that closed a residual class, stranded bodies, on-disk
artifacts, peer recipes and wave-to-wave yield.

All tools are read-only SQL (except none compile): no build, no install, no supervisor.
"""
from __future__ import annotations

import difflib
import json
from pathlib import Path

import paths

ROOT = paths.ROOT


def _resolve(unit: str):
    from paths import resolve_unit  # noqa: PLC0415
    r = resolve_unit(unit)
    return r["module"], r["unit"], f"{r['module']}:{r['unit']}"


def _connect():
    import db  # noqa: PLC0415
    con = db.connect()
    con.row_factory = __import__("sqlite3").Row
    return con


def _band(n: int | None) -> str:
    n = n or 0
    for cap in (128, 256, 512, 1024, 2048):
        if n <= cap:
            return f"<={cap}"
    return ">2048"


def _band_range(band: str | None) -> tuple[int, int]:
    caps = {"<=128": (0, 128), "<=256": (129, 256), "<=512": (257, 512),
            "<=1024": (513, 1024), "<=2048": (1025, 2048), ">2048": (2049, 1 << 30)}
    return caps.get(band or "", (0, 1 << 30))


def _family(strategy: str | None) -> str:
    return (strategy or "").split(":")[0] or "(none)"


# --------------------------------------------------------------------------- timeline

def unit_timeline(unit: str, limit: int = 200) -> dict:
    """The unit's prior work in time order: stages, trials, words, measures and findings.

    `word_history` is per word and `trial_matrix` is an aggregate; this is the sequence an
    agent needs to see whether a wave made progress or just shuffled the same residual.
    """
    module, name, full = _resolve(unit)
    limit = max(1, min(int(limit), 1000))
    con = _connect()
    try:
        stages = [dict(r) for r in con.execute(
            "SELECT ts, wave, stage, strategy, built, improved, installable, objective, "
            "       verdict FROM candidate_try WHERE unit=? ORDER BY ts DESC LIMIT ?",
            (full, limit))]
        trials = [dict(r) for r in con.execute(
            "SELECT ts, strategy, compiler, flags, pct, seq_exact, folded_exact, ok, verdict "
            "FROM permute_try WHERE unit=? ORDER BY ts DESC LIMIT ?", (full, limit))]
        words = [dict(r) for r in con.execute(
            "SELECT ts, off, retail, cand, klass, state, strategy FROM permute_word "
            "WHERE unit=? ORDER BY ts DESC LIMIT ?", (full, limit))]
        measures = [dict(r) for r in con.execute(
            "SELECT ts, sha1, compiler, flags, post, size_equal, seq_exact, folded_exact, "
            "       multiset_equal, classes FROM body_measure WHERE unit=? "
            "ORDER BY ts DESC LIMIT ?", (full, limit))]
        findings = [dict(r) for r in con.execute(
            "SELECT ts, klass, off, topic, claim, evidence, confidence, wave FROM finding_unit "
            "WHERE (module=? AND unit=?) OR unit=? ORDER BY ts DESC LIMIT ?",
            (module, name, full, limit))]
        # Best tuple per wave from the candidate ledger, so the timeline has a trend line.
        waves = [dict(r) for r in con.execute(
            "SELECT wave, MAX(ts) ts, MAX(size_equal) size_equal, MAX(seq_exact) seq_exact, "
            "       MAX(folded_exact) folded_exact, COUNT(*) trials "
            "FROM candidate WHERE unit=? GROUP BY wave ORDER BY ts DESC LIMIT ?",
            (full, limit))]
    finally:
        con.close()
    events = []
    for r in stages:
        events.append({"ts": r.get("ts"), "kind": "stage", **r})
    for r in trials:
        events.append({"ts": r.get("ts"), "kind": "trial", **r})
    for r in words:
        events.append({"ts": r.get("ts"), "kind": "word", **r})
    for r in measures:
        events.append({"ts": r.get("ts"), "kind": "measure", **r})
    for r in findings:
        events.append({"ts": r.get("ts"), "kind": "finding", **r})
    events = [e for e in events if e.get("ts")]
    events.sort(key=lambda e: e["ts"], reverse=True)
    return {"unit": full, "module": module, "name": name,
            "events": events[:limit],
            "stages": stages, "trials": trials, "words": words,
            "measures": measures, "findings": findings, "waves": waves,
            "next": ("stages that never improved the tuple are dead levers for this unit; a "
                     "word fixed in trials but not in the candidate means the edit was lost"
                     if events else "no prior work recorded for this unit")}


# --------------------------------------------------------------------------- class edits

def fix_index(klass: str, module: str | None = None, band: str | None = None,
              limit: int = 20) -> dict:
    """Matched units closed with this residual class, their sources, and the levers behind them.

    This is the edit-transfer view: `residual_twin` returns units/sources, `shape_match`
    transforms by shape; this joins the class to the fixers/walls that actually closed it.
    """
    import re as _re  # noqa: PLC0415
    limit = max(1, min(int(limit), 200))
    lo, hi = _band_range(band)
    where = ["u.status='matched'", "f.klass LIKE ?"]
    args: list = [f"%{klass}%"]
    if module:
        where.append("f.module=?")
        args.append(module)
    where.append("u.text_size BETWEEN ? AND ?")
    args += [lo, hi]
    con = _connect()
    try:
        units = [dict(r) for r in con.execute(
            "SELECT f.module||':'||f.unit AS unit, f.klass, f.off, f.claim, f.evidence, "
            "       f.confidence, f.wave, f.source, u.c_path AS source_path, u.text_size, "
            "       ri.wall, ri.best_pct, ri.seq_exact "
            "FROM finding_unit f JOIN unit u ON u.module=f.module AND u.name=f.unit "
            "LEFT JOIN reuse_index ri ON ri.unit=f.module||':'||f.unit "
            "WHERE " + " AND ".join(where) +
            " ORDER BY f.ts DESC LIMIT ?", (*args, limit))]
        # Walls of the closed units, then the fixers that address those walls.  The old
        # version called reuse.fixer_yield(), which scans the whole body_measure ledger per
        # class and measured 101 s; the wall map plus the permute_effect aggregate is O(1).
        walls: dict[str, int] = {}
        for u in units:
            if u.get("wall"):
                walls[u["wall"]] = walls.get(u["wall"], 0) + 1
        fixers: list[dict] = []
        try:
            import reuse as _reuse  # noqa: PLC0415
            wall_map = _reuse.WALL_FIXERS
            eff = {r["strategy"]: dict(r) for r in con.execute(
                "SELECT strategy, SUM(fixed) fixed, SUM(broke) broke, SUM(tries) tries "
                "FROM permute_effect GROUP BY strategy")}
            for wall, n in sorted(walls.items(), key=lambda kv: -kv[1]):
                for fx in (wall_map.get(wall) or []):
                    row = eff.get(fx) or {}
                    fixers.append({"fixer": fx, "wall": wall, "closed_units": n,
                                   "fixed": row.get("fixed") or 0,
                                   "broke": row.get("broke") or 0})
        except Exception:  # noqa: BLE001 - the index is advisory
            pass
        fixers.sort(key=lambda f: (-(f["closed_units"] or 0), -(f["fixed"] or 0)))
        # Strategies whose evidence names one of these units (a concrete edit).
        names = [u["unit"].split(":", 1)[1] for u in units[:20]]
        strategies = []
        if names:
            try:
                conds = ["evidence LIKE ?"] + ["evidence LIKE ?"] * len(names)
                args_s = [f"%{klass}%"] + [f"%{n}%" for n in names]
                strategies = [dict(r) for r in con.execute(
                    "SELECT name, kind, params, notes, scope, evidence FROM permute_strategy "
                    "WHERE " + " OR ".join(conds) + " ORDER BY name LIMIT ?",
                    (*args_s, limit))]
            except Exception:  # noqa: BLE001
                strategies = []
        rules = []
        try:
            rules = [dict(r) for r in con.execute(
                "SELECT rule, n_units, total_gain, registered, units FROM rule_mine "
                "ORDER BY n_units DESC, total_gain DESC LIMIT ?", (limit,))]
        except Exception:  # noqa: BLE001
            rules = []
    finally:
        con.close()
    return {"klass": klass, "module": module, "band": band,
            "units": units, "count": len(units),
            "walls": [{"wall": w, "closed_units": n} for w, n in
                      sorted(walls.items(), key=lambda kv: -kv[1])],
            "fixers": fixers[:limit], "strategies": strategies[:limit],
            "rules": rules[:limit],
            "next": ("read the closed unit's source_path and transfer its edit; the fixers are "
                     "the ones measured on this wall" if units else
                     "no matched unit recorded with that residual class")}


# --------------------------------------------------------------------------- stored bodies

def stored_body_neighbors(unit: str, min_ratio: float = 0.7, limit: int = 10) -> dict:
    """The unit's stored bodies nearest the best one, by source diff, with their tuples.

    The factory keeps one winner per wave; the rest sit in w_cand_src.  This surfaces the
    runners-up (a body that fixed size but not seq, etc.) so an edit can be recombined.
    """
    module, name, full = _resolve(unit)
    limit = max(1, min(int(limit), 100))
    con = _connect()
    try:
        row = con.execute("SELECT path FROM candidate WHERE unit=? AND path IS NOT NULL "
                          "ORDER BY ts DESC LIMIT 1", (full,)).fetchone()
        base = ""
        base_sha = ""
        if row and row[0]:
            try:
                base = (ROOT / row[0]).read_text(errors="replace")
                import hashlib as _h  # noqa: PLC0415
                base_sha = _h.sha1(base.encode()).hexdigest()
            except OSError:
                base = ""
        rows = [dict(r) for r in con.execute(
            "SELECT src, sha1, compiler, flags, pct, ts FROM w_cand_src "
            "WHERE unit=? ORDER BY ts DESC LIMIT 400", (full,))]
        by_sha = {r[0]: dict(r) for r in con.execute(
            "SELECT sha1, size_equal, seq_exact, folded_exact, multiset_equal, compiler, flags "
            "FROM body_measure WHERE unit=? ORDER BY ts DESC", (full,))}
    finally:
        con.close()
    if not base:
        return {"unit": full, "error": "no base body: no candidate path on disk"}
    out = []
    seen = {base_sha}
    for r in rows:
        txt = r.get("src") or ""
        if not txt or r.get("sha1") in seen:
            continue
        seen.add(r.get("sha1"))
        ratio = difflib.SequenceMatcher(None, base, txt, autojunk=False).ratio()
        if ratio < max(0.1, min(float(min_ratio), 1.0)):
            continue
        m = by_sha.get(r.get("sha1")) or {}
        out.append({"sha1": r.get("sha1"), "ratio": round(ratio, 4),
                    "compiler": r.get("compiler"), "flags": r.get("flags"),
                    "ts": r.get("ts"),
                    **{k: m.get(k) for k in ("size_equal", "seq_exact", "folded_exact",
                                             "multiset_equal")}})
    out.sort(key=lambda r: -r["ratio"])
    return {"unit": full, "base_sha1": base_sha, "count": len(out),
            "neighbors": out[:limit],
            "next": ("a neighbor at a different tuple is a recombination candidate; pass its "
                     "sha1 to candidate_body to materialise the text" if out else
                     "no stored body close enough; use near_body for matched retail twins")}


# --------------------------------------------------------------------------- on-disk work

def scratch_search(unit: str | None = None, wave: str | None = None,
                   kind: str | None = None, min_score: float | None = None,
                   limit: int = 50) -> dict:
    """Prior bodies stranded on disk: query the scratch_artifact index by unit/wave/kind/score."""
    where, args = [], []
    if unit:
        where.append("(unit=? OR unit LIKE ?)")
        args += [unit, f"%{unit}%"]
    if wave:
        where.append("wave=?")
        args.append(wave)
    if kind:
        where.append("kind=?")
        args.append(kind)
    if min_score is not None:
        where.append("score>=?")
        args.append(float(min_score))
    con = _connect()
    try:
        rows = [dict(r) for r in con.execute(
            "SELECT id, path, wave, kind, unit, module, bytes, sha, recipe, score, ts, note "
            "FROM scratch_artifact" + (" WHERE " + " AND ".join(where) if where else "") +
            " ORDER BY COALESCE(score,0) DESC, ts DESC LIMIT ?",
            (*args, max(1, min(int(limit), 500))))]
    finally:
        con.close()
    return {"unit": unit, "wave": wave, "kind": kind, "count": len(rows), "rows": rows,
            "next": ("read a row's path; `body_measure`/`candidate_body` only see the database "
                     "store, so stranded wave bodies appear here" if rows else
                     "nothing indexed for that filter")}


# --------------------------------------------------------------------------- recipes

def _conf(name: str) -> dict:
    try:
        return json.loads((ROOT / "config" / "GF7E01" / name).read_text())
    except Exception:  # noqa: BLE001
        return {}


def _conf_key(d: dict, module: str, name: str):
    return (d.get(name) or d.get(f"{module}:{name}") or d.get(f"{module}/{name}"))


def recipe_prior(unit: str, band: str | None = None, limit: int = 10) -> dict:
    """The compiler/flags/post that closed peers in the same module and size band."""
    module, name, full = _resolve(unit)
    lo, hi = _band_range(band)
    con = _connect()
    try:
        me = con.execute("SELECT text_size FROM unit WHERE module=? AND name=?",
                         (module, name)).fetchone()
        if band is None and me:
            lo, hi = _band_range(_band(me[0]))
        peers = [dict(r) for r in con.execute(
            "SELECT name, text_size FROM unit WHERE status='matched' AND module=? "
            "AND text_size BETWEEN ? AND ? ORDER BY text_size LIMIT 600", (module, lo, hi))]
    finally:
        con.close()
    mw, fl, po = _conf("unit_mw.json"), _conf("unit_flags.json"), _conf("unit_post.json")
    counts: dict[tuple, dict] = {}
    for p in peers:
        c = _conf_key(mw, module, p["name"]) or ""
        f = _conf_key(fl, module, p["name"]) or []
        post = _conf_key(po, module, p["name"]) or ""
        if isinstance(f, list):
            f = " ".join(str(x) for x in f)
        key = (str(c), str(f), str(post))
        cell = counts.setdefault(key, {"compiler": c, "flags": f, "post": post,
                                       "peers": 0, "examples": []})
        cell["peers"] += 1
        if len(cell["examples"]) < 4:
            cell["examples"].append(f"{module}:{p['name']}")
    out = sorted(counts.values(), key=lambda c: -c["peers"])[:max(1, min(int(limit), 50))]
    return {"unit": full, "module": module, "band": _band(me[0]) if me else band,
            "current": {"compiler": _conf_key(mw, module, name),
                        "flags": _conf_key(fl, module, name),
                        "post": _conf_key(po, module, name)},
            "peer_recipes": out,
            "next": ("start the recipe ladder with the top peer compiler; it is the one the "
                     "installed bodies around this unit actually use" if out else
                     "no matched peers in that band")}


# --------------------------------------------------------------------------- waves

def _wave_cells(con, wave: str) -> dict:
    rows = [dict(r) for r in con.execute(
        "SELECT stage, strategy, built, improved, installable, objective, cost_s "
        "FROM candidate_try WHERE wave=?", (wave,))]
    cells: dict[tuple, dict] = {}
    for r in rows:
        key = (r.get("stage") or "", _family(r.get("strategy")))
        c = cells.setdefault(key, {"stage": key[0], "family": key[1], "trials": 0,
                                   "improved": 0, "built": 0, "installable": 0,
                                   "cost_s": 0.0, "best": None})
        c["trials"] += 1
        c["improved"] += 1 if r.get("improved") else 0
        c["built"] += 1 if r.get("built") else 0
        c["installable"] += 1 if r.get("installable") else 0
        c["cost_s"] += float(r.get("cost_s") or 0)
        try:
            obj = json.loads(r.get("objective") or "[]")
        except (TypeError, ValueError):
            obj = []
        if len(obj) == 4:
            key_obj = tuple(-1 if v is None else v for v in obj)
            if c["best"] is None or key_obj > tuple(-1 if v is None else v
                                                    for v in c["best"]):
                c["best"] = obj
    for c in cells.values():
        c["improve_rate"] = round(100.0 * c["improved"] / c["trials"], 2) if c["trials"] else 0.0
    return cells


def wave_compare(wave_a: str, wave_b: str) -> dict:
    """Stage/strategy yield delta between two waves: what improved, what died."""
    con = _connect()
    try:
        a = _wave_cells(con, wave_a)
        b = _wave_cells(con, wave_b)
        units_a = {r[0]: dict(r) for r in con.execute(
            "SELECT unit, MAX(size_equal) size_equal, MAX(seq_exact) seq, "
            "       MAX(folded_exact) folded FROM candidate WHERE wave=? GROUP BY unit",
            (wave_a,))}
        units_b = {r[0]: dict(r) for r in con.execute(
            "SELECT unit, MAX(size_equal) size_equal, MAX(seq_exact) seq, "
            "       MAX(folded_exact) folded FROM candidate WHERE wave=? GROUP BY unit",
            (wave_b,))}
    finally:
        con.close()
    def key(r):
        return (0 if r.get("size_equal") else 1, -(r.get("seq") or -1),
                -(r.get("folded") or -1))
    moved = [u for u in units_b if u in units_a and key(units_b[u]) < key(units_a[u])]
    cells = []
    for k in sorted(set(a) | set(b)):
        ca, cb = a.get(k), b.get(k)
        cells.append({"stage": k[0], "family": k[1],
                      "a_trials": (ca or {}).get("trials", 0),
                      "b_trials": (cb or {}).get("trials", 0),
                      "a_improved": (ca or {}).get("improved", 0),
                      "b_improved": (cb or {}).get("improved", 0),
                      "a_rate": (ca or {}).get("improve_rate", 0.0),
                      "b_rate": (cb or {}).get("improve_rate", 0.0),
                      "rate_delta": round((cb or {}).get("improve_rate", 0.0)
                                          - (ca or {}).get("improve_rate", 0.0), 2),
                      "status": ("new" if not ca else "gone" if not cb else
                                 "better" if (cb or {}).get("improve_rate", 0) >
                                 (ca or {}).get("improve_rate", 0) else "worse")})
    cells.sort(key=lambda c: -c["rate_delta"])
    return {"wave_a": wave_a, "wave_b": wave_b,
            "cells": cells[:60], "units_better_in_b": moved[:20],
            "units_moved": len(moved),
            "next": ("keep the families with a positive rate_delta; a family gone in b is not "
                     "a loss if it never improved in a" if cells else "no trial rows")}


# --------------------------------------------------------------------------- digest

def prior_work_digest(module: str | None = None, band: str | None = None,
                      limit: int = 12) -> dict:
    """What has worked in this module/band: stage and strategy families by improve rate."""
    lo, hi = _band_range(band)
    con = _connect()
    try:
        # Resolve the unit set first: joining candidate_try to unit on
        # `module||':'||name` re-evaluated the expression per row and measured 52 s.
        uwhere, uargs = ["text_size BETWEEN ? AND ?"], [lo, hi]
        if module:
            uwhere.append("module=?")
            uargs.append(module)
        wanted = {r[0] for r in con.execute(
            "SELECT module||':'||name FROM unit WHERE " + " AND ".join(uwhere), uargs)}
        rows = [dict(r) for r in con.execute(
            "SELECT unit, stage, strategy, improved, installable, objective FROM candidate_try"
            + (" WHERE unit LIKE ?" if module else ""),
            ((f"{module}:%",) if module else ()))]
        rows = [r for r in rows if r["unit"] in wanted]
        strategies = [dict(r) for r in con.execute(
            "SELECT s.name, s.kind, s.scope, COALESCE(SUM(e.fixed),0) fixed, "
            "       COALESCE(SUM(e.broke),0) broke, COALESCE(SUM(e.tries),0) tries "
            "FROM permute_strategy s LEFT JOIN permute_effect e ON e.strategy=s.name "
            "WHERE s.scope IN ('', ?) GROUP BY s.name, s.kind, s.scope "
            "ORDER BY (fixed-broke) DESC LIMIT ?", (module or "", max(1, min(int(limit), 50))))]
    finally:
        con.close()
    cells: dict[tuple, dict] = {}
    for r in rows:
        key = (r.get("stage") or "", _family(r.get("strategy")))
        c = cells.setdefault(key, {"stage": key[0], "family": key[1], "trials": 0,
                                   "improved": 0, "installable": 0, "best": None})
        c["trials"] += 1
        c["improved"] += 1 if r.get("improved") else 0
        c["installable"] += 1 if r.get("installable") else 0
        try:
            obj = json.loads(r.get("objective") or "[]")
        except (TypeError, ValueError):
            obj = []
        if len(obj) == 4:
            key_obj = tuple(-1 if v is None else v for v in obj)
            if c["best"] is None or key_obj > tuple(-1 if v is None else v
                                                    for v in c["best"]):
                c["best"] = obj
    out = []
    for c in cells.values():
        c["improve_rate"] = round(100.0 * c["improved"] / c["trials"], 2) if c["trials"] else 0.0
        out.append(c)
    out.sort(key=lambda c: (-c["improve_rate"], -c["improved"], -c["trials"]))
    return {"module": module, "band": band, "rows": len(rows),
            "cells": out[:max(1, min(int(limit), 60))],
            "strategies": strategies,
            "next": "start with the top family whose improve_rate is positive"}


# --------------------------------------------------------------------------- planning

def variant_value(klass: str | None = None, module: str | None = None,
                  band: str | None = None, limit: int = 20) -> dict:
    """Expected gain per stage/strategy family, from the trial ledger.

    `improve_rate` is the share of trials in that family that improved the tuple; `value` is
    that rate divided by the measured cost, so a budget can be allocated by expected gain
    instead of a constant split.
    """
    lo, hi = _band_range(band)
    con = _connect()
    try:
        uwhere, uargs = ["text_size BETWEEN ? AND ?"], [lo, hi]
        if module:
            uwhere.append("module=?")
            uargs.append(module)
        units = {r[0] for r in con.execute(
            "SELECT module||':'||name FROM unit WHERE " + " AND ".join(uwhere), uargs)}
        if klass:
            units &= {r[0] for r in con.execute(
                "SELECT unit FROM candidate WHERE residual_class LIKE ?", (f"%{klass}%",))}
        rows = [dict(r) for r in con.execute(
            "SELECT unit, stage, strategy, improved, installable, cost_s, objective "
            "FROM candidate_try" + (" WHERE unit LIKE ?" if module else ""),
            ((f"{module}:%",) if module else ()))]
        rows = [r for r in rows if r["unit"] in units]
    finally:
        con.close()
    cells: dict[tuple, dict] = {}
    for r in rows:
        key = (r.get("stage") or "", _family(r.get("strategy")))
        c = cells.setdefault(key, {"stage": key[0], "family": key[1], "trials": 0,
                                   "improved": 0, "installable": 0, "cost_s": 0.0,
                                   "best": None})
        c["trials"] += 1
        c["improved"] += 1 if r.get("improved") else 0
        c["installable"] += 1 if r.get("installable") else 0
        c["cost_s"] += float(r.get("cost_s") or 0)
        try:
            obj = json.loads(r.get("objective") or "[]")
        except (TypeError, ValueError):
            obj = []
        if len(obj) == 4:
            k = tuple(-1 if v is None else v for v in obj)
            if c["best"] is None or k > tuple(-1 if v is None else v
                                              for v in c["best"]):
                c["best"] = obj
    out = []
    for c in cells.values():
        rate = 100.0 * c["improved"] / c["trials"] if c["trials"] else 0.0
        cost = c["cost_s"] / c["trials"] if c["trials"] else 0.0
        c["improve_rate"] = round(rate, 2)
        c["avg_cost_s"] = round(cost, 3)
        c["value"] = round(rate / max(cost, 0.1), 2)
        out.append(c)
    out.sort(key=lambda c: (-c["value"], -c["improved"], -c["trials"]))
    return {"klass": klass, "module": module, "band": band, "rows": len(rows),
            "levers": out[:max(1, min(int(limit), 60))],
            "next": ("fund the top `value` families first; a family with trials and zero "
                     "improved is dead weight" if out else "no trials for that filter")}


def search_plan(unit: str, limit: int = 12, record: bool = False) -> dict:
    """The ranked next actions for one unit, built from every prior-work view.

    Pure SQL (it calls the other prior tools, which are SQL): no compile, no build.  Each
    action names its kind (fixer / strategy / recipe / recombine / transfer), the evidence,
    an expected gain and a rough compile cost, sorted by gain per compile.
    """
    module, name, full = _resolve(unit)
    con = _connect()
    try:
        row = con.execute(
            "SELECT wave, residual_class, size_equal, seq_exact, folded_exact, path, "
            "       next_lever, blocker FROM candidate WHERE unit=? ORDER BY ts DESC LIMIT 1",
            (full,)).fetchone()
        tried = {r[0] for r in con.execute(
            "SELECT DISTINCT strategy FROM candidate_try WHERE unit=? AND strategy<>''",
            (full,))}
    finally:
        con.close()
    cand = dict(row) if row else {}
    klass = ((cand.get("residual_class") or "").split(",")[0].strip())
    actions: list[dict] = []
    # 1. Fixers that closed this residual class.
    if klass:
        try:
            fi = fix_index(klass, module=module, limit=10)
            for f in fi.get("fixers") or []:
                actions.append({"kind": "fixer", "name": f["fixer"],
                                "why": f"closed {f.get('closed_units')} units of '{klass}'",
                                "expected_gain": f.get("closed_units") or 1, "cost": 1})
        except Exception:  # noqa: BLE001
            pass
    # 2. Untried measured strategy families.
    try:
        vv = variant_value(klass=klass or None, module=module, limit=20)
        for c in vv.get("levers") or []:
            fam = c["family"]
            if fam in tried or fam == "(none)":
                continue
            actions.append({"kind": "strategy", "name": fam,
                            "why": f"{c.get('improve_rate')}% of {c.get('trials')} trials improved",
                            "expected_gain": c.get("improve_rate") or 0,
                            "cost": 1})
    except Exception:  # noqa: BLE001
        pass
    # 3. Recombine stored runners-up.
    try:
        nb = stored_body_neighbors(full, limit=10)
        if len(nb.get("neighbors") or []) >= 2:
            actions.append({"kind": "recombine", "name": "stored bodies",
                            "why": f"{len(nb['neighbors'])} stored bodies within reach",
                            "expected_gain": 5, "cost": 2})
    except Exception:  # noqa: BLE001
        pass
    # 4. Peer recipe.
    try:
        rp = recipe_prior(full, limit=5)
        top = (rp.get("peer_recipes") or [{}])[0]
        if top.get("compiler"):
            actions.append({"kind": "recipe",
                            "name": f"{top['compiler']} {top.get('flags') or ''}".strip(),
                            "why": f"{top.get('peers')} installed peers use it",
                            "expected_gain": top.get("peers") or 1, "cost": 1})
    except Exception:  # noqa: BLE001
        pass
    # 5. Same-class transfer.
    if klass:
        try:
            fi = fix_index(klass, module=module, limit=5)
            for u in (fi.get("units") or [])[:2]:
                actions.append({"kind": "transfer", "name": u["unit"],
                                "why": f"closed with '{klass}'; source {u.get('source_path')}",
                                "expected_gain": 8, "cost": 1})
        except Exception:  # noqa: BLE001
            pass
    # Efficacy feedback: scale each action by the realized UCB of the tool that would run it.
    # Before any outcomes exist the factor is 1, so the plan is unchanged; as tools record
    # suggestions/outcomes, the ones that actually work rise.
    try:
        from handlers.efficacy import tool_effect  # noqa: PLC0415
        ucb_by_tool = {}
        ucb_by_action = {}
        for c in (tool_effect(limit=200).get("cells") or []):
            if not c.get("followed"):
                continue
            ucb_by_tool[c["tool"]] = max(ucb_by_tool.get(c["tool"], 0), c.get("ucb") or 0)
            ucb_by_action[(c["tool"], c["action"])] = c.get("ucb") or 0
    except Exception:  # noqa: BLE001 - efficacy is advisory
        ucb_by_tool, ucb_by_action = {}, {}
    tool_of = {"strategy": "permute_run", "fixer": "post_chain", "recombine": "edit_beam",
               "transfer": "transfer_edit", "recipe": "match_sweep"}
    for a in actions:
        base = float(a.get("expected_gain") or 0) / max(float(a.get("cost") or 1), 1)
        label = f"{a.get('kind')}:{a.get('name')}"
        # The recommendation's own track record first (search_plan, same action), then the
        # executing tool's realized UCB.  Before any outcomes both are 0 and value is base.
        ucb = ucb_by_action.get(("search_plan", label), 0.0) or \
            ucb_by_tool.get(tool_of.get(a.get("kind"), ""), 0.0)
        a["tool"] = tool_of.get(a.get("kind"), "")
        a["action_label"] = label
        a["efficacy_ucb"] = round(ucb, 2)
        a["value"] = round(base * (1.0 + ucb / 100.0), 2)
    actions.sort(key=lambda a: -a["value"])
    if record:
        try:
            from handlers.efficacy import suggestion_add  # noqa: PLC0415
            for a in actions[:max(1, min(int(limit), 40))]:
                s = suggestion_add("search_plan", full, f"{a['kind']}:{a['name']}", a,
                                   a.get("expected_gain") or 0, a.get("cost") or 1)
                a["suggestion_id"] = s["suggestion_id"]
        except Exception:  # noqa: BLE001 - provenance is advisory
            pass
    return {"unit": full, "module": module, "name": name,
            "candidate": {k: cand.get(k) for k in
                          ("wave", "residual_class", "size_equal", "seq_exact",
                           "folded_exact", "blocker", "next_lever")},
            "actions": actions[:max(1, min(int(limit), 40))],
            "next": ("start with the top action; transfer/recombine cost the most compiles"
                     if actions else "no prior evidence for this unit")}
