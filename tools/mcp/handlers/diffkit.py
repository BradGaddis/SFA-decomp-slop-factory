#!/usr/bin/env python3
"""Diffing tools for blind search: credit, merge, near-seed, reloc/data diff, census.

All of these are SINGLE-UNIT operations.  They compile at most one translation unit with
mwcc/wibo (the same path `prepare_candidate` uses) and never run the project build, link,
`ninja`, or any tree-wide target - a subagent calling them cannot trigger a full rebuild.
The query tools (`word_history`, `trial_matrix`, `residual_census`) do not compile at all.

  * word_history     every recorded trial that touched one word (or the whole unit), with
                     fixed/broke state, strategy and the trial's tuple.
  * trial_matrix     pivot candidate_try: which stage/strategy family moved which dimension.
  * reloc_diff       per-relocation retail-vs-candidate table for one compiled body.
  * near_body        matched units whose retail .text is within N masked words of this unit.
  * body_recombine   merge disjoint line edits from two bodies and measure the result.
  * data_diff        byte/reloc diff for the data sections of one compiled body.
  * residual_census  open units by measured residual class x module x size band.
"""
from __future__ import annotations

import hashlib
import json
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import body_sweep as BS
import cand_search as CS
import match as M
import paths

ROOT = paths.ROOT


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


def _write(text: str, module: str, name: str, tag: str, suffix: str | None = None) -> Path:
    d = ROOT / "scratch" / "cand" / "diffkit" / module
    d.mkdir(parents=True, exist_ok=True)
    ext = M.stage_suffix(module, name, text, suffix)
    h = hashlib.sha1(text.encode()).hexdigest()[:10]
    p = d / f"{name}.{tag}.{h}{ext}"
    if not p.is_file() or p.read_text(errors="replace") != text:
        p.write_text(text)
    return p


def _base_text(src: str | None, text: str | None, full: str) -> str | None:
    if text:
        return text
    if src:
        try:
            return paths.input_path(src).read_text(errors="replace")
        except OSError:
            return None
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


def _candidate_text(full: str) -> str | None:
    """Newest stored candidate body for a unit (the `src=None, text=None` case).

    shape_fanout/ablate/transfer_edit call this when the caller passed a path that does not
    decode, so the fallback must be the same DB read `_base_text` already performs.
    """
    return _base_text(None, None, full)


def _measure(full: str, path: Path, compiler, flags, post: str) -> dict:
    try:
        row = BS.one((full, str(path), compiler, list(flags or []), post or "", False))
    except Exception as exc:  # noqa: BLE001 - one bad body is data
        return {"unit": full, "src": str(path), "built": False,
                "error": f"{type(exc).__name__}: {exc}"[:400]}
    row["path"] = str(path.relative_to(ROOT))
    return row


def _objective(row: dict):
    return CS.objective(row) if row.get("built") else (-1, -1, -1, -1)


def _sub(a, b) -> tuple:
    """Per-dimension delta between two objective tuples.

    The fanout/ablation handlers report how a variant moved each objective dimension;
    `_objective` can carry `None` for the post-stage multiset, so keep the arithmetic
    total and let the caller render it as a list (defect #1754).
    """
    if not isinstance(a, (list, tuple)) or not isinstance(b, (list, tuple)):
        return (-1, -1, -1, -1)
    n = max(len(a), len(b))
    out = []
    for i in range(n):
        av = a[i] if i < len(a) else -1
        bv = b[i] if i < len(b) else -1
        if av is None or bv is None:
            out.append(-1)
        else:
            try:
                out.append(av - bv)
            except TypeError:
                out.append(-1)
    return tuple(out)


def _best_built(results: list[dict]) -> list[dict]:
    built = [r for r in results if r.get("built")]
    built.sort(key=lambda r: _objective(r), reverse=True)
    return built


def _okey(obj) -> tuple:
    """A tuple comparison key that tolerates the post-stage's None dimensions.

    A post row's objective is [after_size_equal, None, after_seq_exact, after_folded_exact]
    (the multiset dimension is not measured by the chain).  Comparing that with an int tuple
    raised TypeError in trial_matrix when two rows shared a cell.
    """
    if not isinstance(obj, (list, tuple)) or len(obj) != 4:
        return (-1, -1, -1, -1)
    return tuple(-1 if v is None else v for v in obj)


# --------------------------------------------------------------------------- credit

def word_history(unit: str, offset: int | str | None = None, limit: int = 50,
                 window_hours: float = 12.0) -> dict:
    """Every recorded trial that touched one word, plus the unit's stage history.

    `permute_word` is the per-word ledger and `permute_try` the trial (compiler, flags,
    tuple).  This is the credit-assignment view: which edits fixed or broke this word, and
    which strategy produced them.  No compile.
    """
    module, name, full = _resolve(unit)
    off = None
    if offset is not None:
        try:
            off = int(offset, 0) if isinstance(offset, str) else int(offset)
        except (TypeError, ValueError):
            return {"unit": full, "error": f"offset {offset!r} is not an integer"}
    cut = time.time() - max(0.1, float(window_hours)) * 3600
    import db  # noqa: PLC0415
    con = db.connect()
    try:
        where = "w.unit=? AND w.ts>?"
        args = [full, cut]
        if off is not None:
            where += " AND w.off=?"
            args.append(off)
        rows = [dict(r) for r in con.execute(
            "SELECT w.ts, w.off, w.retail, w.cand, w.klass, w.state, w.axes, w.strategy, "
            "       t.pct, t.seq_exact, t.folded_exact, t.ok, t.compiler, t.flags "
            "FROM permute_word w LEFT JOIN permute_try t ON t.try_hash=w.try_hash "
            f"WHERE {where} ORDER BY w.ts DESC LIMIT ?",
            (*args, max(1, min(int(limit), 500))))]
        stages = [dict(r) for r in con.execute(
            "SELECT ts, stage, strategy, built, improved, installable, objective, verdict "
            "FROM candidate_try WHERE unit=? ORDER BY ts DESC LIMIT ?",
            (full, max(1, min(int(limit), 500))))]
    finally:
        con.close()
    for r in stages:
        try:
            r["objective"] = json.loads(r.get("objective") or "[]")
        except (TypeError, ValueError):
            pass
    # Summary per word offset: fixed/broke counts, so the answer is readable at a glance.
    summary: dict[int, dict] = {}
    for r in rows:
        s = summary.setdefault(int(r["off"]), {"off": r["off"], "fixed": 0, "broke": 0,
                                                "retail": r["retail"], "cand": r["cand"],
                                                "strategies": []})
        if r.get("state") == "fixed":
            s["fixed"] += 1
        elif r.get("state") == "broke":
            s["broke"] += 1
        if r.get("strategy") and len(s["strategies"]) < 5:
            s["strategies"].append(r["strategy"])
    return {"unit": full, "window_hours": window_hours,
            "words_touched": len(rows), "offset": off,
            "by_offset": sorted(summary.values(), key=lambda s: -(s["fixed"] - s["broke"]))[:40],
            "history": rows, "stages": stages,
            "next": ("a word with fixed>0 is reachable by a lever; a word with 0 fixed across "
                     "many trials is a new class" if rows else
                     "no recorded word trials in the window; run a fanout or spell search")}


def trial_matrix(wave: str | None = None, unit: str | None = None,
                 module: str | None = None, limit: int = 5000) -> dict:
    """Pivot candidate_try: which stage/strategy family moved which tuple dimension.

    Rows are (stage, strategy family); columns are trials, improved, built, installable and
    the best/ mean sequence and folded values.  No compile.
    """
    import db  # noqa: PLC0415
    con = db.connect()
    try:
        where, args = [], []
        if wave:
            where.append("wave=?")
            args.append(wave)
        if unit:
            where.append("unit=?")
            args.append(unit)
        if module:
            where.append("unit LIKE ?")
            args.append(f"{module}:%")
        clause = (" WHERE " + " AND ".join(where)) if where else ""
        rows = [dict(r) for r in con.execute(
            "SELECT unit, stage, strategy, built, improved, installable, objective, "
            "       cost_s, verdict "
            f"FROM candidate_try{clause} ORDER BY ts DESC LIMIT ?",
            (*args, max(1, min(int(limit), 20000))))]
    finally:
        con.close()
    cells: dict[tuple, dict] = {}
    for r in rows:
        family = (r.get("strategy") or "").split(":")[0] or "(none)"
        key = (r.get("stage") or "", family)
        c = cells.setdefault(key, {"stage": key[0], "family": key[1], "trials": 0,
                                   "improved": 0, "built": 0, "installable": 0,
                                   "best": None, "sum_seq": 0.0, "n_seq": 0,
                                   "sum_folded": 0.0, "n_folded": 0, "cost_s": 0.0})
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
            if c["best"] is None or _okey(obj) > _okey(c["best"]):
                c["best"] = obj
            if obj[2] is not None:
                c["sum_seq"] += float(obj[2]); c["n_seq"] += 1
            if obj[3] is not None:
                c["sum_folded"] += float(obj[3]); c["n_folded"] += 1
    out = []
    for c in cells.values():
        out.append({"stage": c["stage"], "family": c["family"], "trials": c["trials"],
                    "improved": c["improved"], "built": c["built"],
                    "installable": c["installable"],
                    "improve_rate": round(100.0 * c["improved"] / c["trials"], 2)
                    if c["trials"] else 0.0,
                    "mean_seq": round(c["sum_seq"] / c["n_seq"], 2) if c["n_seq"] else None,
                    "mean_folded": round(c["sum_folded"] / c["n_folded"], 2)
                    if c["n_folded"] else None,
                    "best": c["best"], "cost_s": round(c["cost_s"], 2)})
    out.sort(key=lambda r: (-r["improved"], -r["trials"]))
    return {"wave": wave, "unit": unit, "module": module, "rows": len(rows),
            "cells": out[:60],
            "next": ("push the family with the highest improve_rate for the dimension that is "
                     "short; a family with zero improved over many trials is dead weight"
                     if out else "no candidate_try rows for that filter")}


# --------------------------------------------------------------------------- last mile

def _parse_reloc(line: str) -> tuple[str, str, str]:
    parts = line.split()
    off = parts[0] if parts else ""
    typ = parts[1] if len(parts) > 1 else ""
    sym = parts[2] if len(parts) > 2 else ""
    return off, typ, sym


def reloc_diff(unit: str, source: str | None = None, text: str | None = None,
               compiler: str | None = None, flags: list[str] | None = None,
               post: str = "", suffix: str | None = None, limit: int = 40) -> dict:
    """Per-relocation retail-vs-candidate table for one compiled body.

    A single compile of ONE unit (never the project build).  Each slot is classified as
    same, symbol-rename, addend, type change, or missing/extra, so an agent can try one
    relocation lever and see which entry flips.
    """
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    module, name, full = _resolve(unit)
    comp, fl = _recipe(module, name, compiler, flags if flags is not None else None)
    base = _base_text(source, text, full)
    if base is None:
        return {"unit": full, "error": "no body: pass source= or text="}
    p = _write(base, module, name, "reloc", suffix)
    out = prepare_candidate(full, str(p), comp, fl, post or "")
    if not out.get("built"):
        return {"unit": full, "built": False, "error": (out.get("error") or "")[:600]}
    rc = M.relocations(Path(out["obj"]))
    rr = M.relocations(Path(out["retail"]))
    sections = []
    for sec in sorted(set(rc) | set(rr)):
        a = {_parse_reloc(x)[0]: x for x in rc.get(sec, [])}
        b = {_parse_reloc(x)[0]: x for x in rr.get(sec, [])}
        rows = []
        for off in sorted(set(a) | set(b)):
            ca, rb = a.get(off), b.get(off)
            if ca == rb:
                continue
            ao, at, asy = _parse_reloc(ca) if ca else ("", "", "")
            bo, bt, bsy = _parse_reloc(rb) if rb else ("", "", "")
            if ca and rb and at == bt and asy != bsy:
                kind = "addend" if asy.split("+")[0] == bsy.split("+")[0] else "symbol"
            elif ca and rb and at != bt:
                kind = "type"
            elif ca and not rb:
                kind = "extra"
            else:
                kind = "missing"
            rows.append({"off": off, "kind": kind,
                         "retail": rb or "", "candidate": ca or ""})
        if rows:
            sections.append({"section": sec, "diffs": rows[:max(1, min(int(limit), 200))],
                             "count": len(rows)})
    return {"unit": full, "compiler": comp, "flags": fl, "built": True,
            "relocations_equal": rc == rr, "sections": sections,
            "diff_count": sum(s["count"] for s in sections),
            "next": ("map each `symbol` row to the source expression that names it; `addend` "
                     "rows are offset arithmetic; `type` rows are addressing-mode changes"
                     if sections else "relocations match retail")}


def data_diff(unit: str, source: str | None = None, text: str | None = None,
              compiler: str | None = None, flags: list[str] | None = None,
              post: str = "", suffix: str | None = None, limit: int = 40) -> dict:
    """Byte/relocation diff for the data sections of one compiled body.

    `.text` differs are covered by insn_diff/region_diff; this is `.data`/`.rodata`/`.sdata`
    /`.sdata2`/NOBITS.  One compile of ONE unit; no project build.
    """
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    module, name, full = _resolve(unit)
    comp, fl = _recipe(module, name, compiler, flags if flags is not None else None)
    base = _base_text(source, text, full)
    if base is None:
        return {"unit": full, "error": "no body: pass source= or text="}
    p = _write(base, module, name, "data", suffix)
    out = prepare_candidate(full, str(p), comp, fl, post or "")
    if not out.get("built"):
        return {"unit": full, "built": False, "error": (out.get("error") or "")[:600]}
    obj, retail = Path(out["obj"]), Path(out["retail"])
    cm = M.section_map(obj)
    rm = M.section_map(retail)
    data_prefix = (".data", ".rodata", ".sdata", ".sdata2", ".bss", ".sbss", ".scommon")
    sections = []
    for sec in sorted(set(cm) | set(rm)):
        if not any(sec == d or sec.startswith(d) for d in data_prefix):
            continue
        ct, cs, cb = cm.get(sec, ("", 0, b""))
        rt, rs, rb = rm.get(sec, ("", 0, b""))
        if ct == rt and cs == rs and cb == rb:
            continue
        diffs = []
        if cs != rs:
            diffs.append({"kind": "size", "candidate": cs, "retail": rs})
        n = min(len(cb), len(rb)) // 4
        for i in range(n):
            if cb[i * 4:i * 4 + 4] != rb[i * 4:i * 4 + 4]:
                diffs.append({"off": f"0x{i * 4:X}",
                              "candidate": cb[i * 4:i * 4 + 4].hex(),
                              "retail": rb[i * 4:i * 4 + 4].hex()})
                if len(diffs) >= max(1, min(int(limit), 200)):
                    break
        sections.append({"section": sec, "type": rt or ct, "size": {"cand": cs, "retail": rs},
                         "diffs": diffs[:max(1, min(int(limit), 200))],
                         "count": max(1, len(diffs))})
    # Data relocations matter too: a byte-identical table pointing at the wrong symbol links
    # differently.
    rc = M.relocations(obj)
    rr = M.relocations(retail)
    rel = [{"section": s, "candidate": rc.get(s, []), "retail": rr.get(s, [])}
           for s in sorted(set(rc) | set(rr))
           if rc.get(s) != rr.get(s) and s not in (".text",)]
    return {"unit": full, "compiler": comp, "flags": fl, "built": True,
            "sections": sections, "reloc_sections": rel[:20],
            "next": ("a size delta means a different table/array length; a word delta is a "
                     "constant or pointer; reloc_sections name wrong-symbol pointers"
                     if sections or rel else "data sections match retail")}


# --------------------------------------------------------------------------- seeds/merge

def _word_distance(a: bytes, b: bytes) -> int | None:
    if len(a) != len(b):
        return None
    return sum(1 for i in range(0, len(a), 4) if a[i:i + 4] != b[i:i + 4])


def near_body(unit: str, max_words: int = 4, scan: int = 1500,
              limit: int = 10) -> dict:
    """Matched units whose retail .text is within N masked words of this unit.

    `near_object` finds byte-identical bodies; this finds the near-misses - a function
    someone already wrote that differs by a handful of instructions once relocations are
    masked.  Reads objects only; no compile, no build.
    """
    import twin_harvest as TH  # noqa: PLC0415
    module, name, full = _resolve(unit)
    try:
        target = M.retail_obj(name, module)
        tm = TH.mask_text(target)
    except Exception as exc:  # noqa: BLE001
        return {"unit": full, "error": f"{type(exc).__name__}: {exc}"}
    if not tm:
        return {"unit": full, "error": "retail object has no .text"}
    tmask = tm[0]
    import db  # noqa: PLC0415
    con = db.connect()
    try:
        # A word-substitution distance needs equal length, so filter by .text size first;
        # an arbitrary LIMIT over all matched units missed the exact twin (mbg1:fn_20_7900's
        # twin is mbg0:fn_19_7900).  Twin-cluster members are added explicitly.
        # `tmask` is a list of WORDS and `unit.text_size` is in BYTES: comparing them returned
        # zero candidates for every unit, including the byte-identical twin this tool exists to
        # find (m4:fn_8_8388 vs fn_8_41A4, 624 B; defect #902).
        rows = [dict(r) for r in con.execute(
            "SELECT module, name, c_path FROM unit WHERE status='matched' "
            "AND c_path IS NOT NULL AND text_size=? AND module||':'||name<>? LIMIT ?",
            (len(tmask), full, max(1, min(int(scan), 8000))))]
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
    seen_units = set()
    uniq = []
    for r in rows:
        key = f"{r['module']}:{r['name']}"
        if key in seen_units:
            continue
        seen_units.add(key)
        uniq.append(r)
    rows = uniq
    hits = []
    for r in rows:
        try:
            m = TH.mask_text(M.retail_obj(r["name"], r["module"]))
        except Exception:  # noqa: BLE001
            continue
        if not m:
            continue
        d = _word_distance(tmask, m[0])
        if d is not None and d <= max(1, int(max_words)):
            hits.append({"unit": f"{r['module']}:{r['name']}", "source": r["c_path"],
                         "diff_words": d})
    hits.sort(key=lambda h: h["diff_words"])
    return {"unit": full, "text_bytes": len(tmask), "scanned": len(rows),
            "hits": hits[:max(1, min(int(limit), 50))], "count": len(hits),
            "next": ("copy the nearest twin's body and adapt the differing words; the edit "
                     "between them is the lesson" if hits else
                     "no near twin among matched units; raise max_words or scan")}


def body_recombine(unit: str, base: str | None = None, bodies: list[str] | None = None,
                   text: str | None = None, compiler: str | None = None,
                   flags: list[str] | None = None, post: str = "",
                   top: int = 10, suffix: str | None = None) -> dict:
    """Merge disjoint line edits from two bodies and measure the result.

    The greedy factory keeps one winner; if A fixed seq and B fixed size, A+B is a new body
    no single generator emits.  Hunks are the line diff against the base; a merge is only
    attempted when every hunk still occurs exactly once (non-overlapping).  Each merged
    body is ONE compile; no project build.
    """
    import handlers.permute as P  # noqa: PLC0415
    module, name, full = _resolve(unit)
    comp, fl = _recipe(module, name, compiler, flags if flags is not None else None)
    base_text = _base_text(base, text, full)
    if base_text is None:
        return {"unit": full, "error": "no base body: pass base= or text="}
    body_paths: list[Path] = []
    for b in (bodies or []):
        try:
            body_paths.append(paths.input_path(b))
        except Exception:  # noqa: BLE001
            continue
    if not body_paths:
        # default: the unit's stored bodies, best-first
        try:
            import cand_store  # noqa: PLC0415
            for r in cand_store.get(full, min_pct=0)[:6]:
                txt = r.get("src") or ""
                if txt:
                    body_paths.append(_write(txt, module, name,
                                             f"seed{len(body_paths)}", suffix))
        except Exception:  # noqa: BLE001
            pass
    if len(body_paths) < 2:
        return {"unit": full, "error": "need at least two bodies (bodies=[...] or stored)",
                "bodies": len(body_paths)}

    base_path = _write(base_text, module, name, "base", suffix)
    base_row = _measure(full, base_path, comp, fl, post)
    base_obj = _objective(base_row)

    def merge(i: int, j: int):
        out = ROOT / "scratch" / "cand" / "diffkit" / module / f"{name}.merge{i}_{j}.x"
        edits = []
        for p in (body_paths[i], body_paths[j]):
            try:
                txt = p.read_text(errors="replace")
            except OSError:
                return None, None
            edits.append([h for h in P._line_hunks(base_text, txt) if h.get("find")])
        if not all(edits):
            return None, None
        merged = base_text
        for group in edits:
            for h in group:
                if merged.count(h["find"]) != 1:
                    return None, None
                merged = merged.replace(h["find"], h["replace"], 1)
        if merged == base_text:
            return None, None
        mp = _write(merged, module, name, f"merge{i}_{j}", suffix)
        return mp, [body_paths[i].name, body_paths[j].name]

    pairs = [(i, j) for i in range(len(body_paths)) for j in range(i + 1, len(body_paths))]
    pairs = pairs[:max(1, min(len(pairs), 12))]
    tasks = []
    with ThreadPoolExecutor(max_workers=4) as pool:
        for i, j in pairs:
            mp, who = merge(i, j)
            if mp:
                tasks.append((who, pool.submit(_measure, full, mp, comp, fl, post)))
        merged_rows = []
        for who, fut in tasks:
            row = fut.result()
            row["contributors"] = who
            row["objective"] = list(_objective(row))
            merged_rows.append(row)
    merged_rows.sort(key=lambda r: _objective(r), reverse=True)
    return {"unit": full, "compiler": comp, "flags": fl,
            "base": {"path": str(base_path.relative_to(ROOT)), "objective": list(base_obj)},
            "bodies": [str(p.relative_to(ROOT)) for p in body_paths],
            "pairs_tried": len(pairs), "merged": merged_rows[:max(1, min(int(top), 40))],
            "best": merged_rows[0] if merged_rows else None,
            "next": ("a merged body beat the base: keep it and fanout from it" if
                     merged_rows and _objective(merged_rows[0]) > base_obj else
                     "no disjoint pair improved; the edits overlap or target the same line")}


# --------------------------------------------------------------------------- census

def residual_census(wave: str | None = None, module: str | None = None,
                    scan: int = 4000, limit: int = 30) -> dict:
    """Open units by measured residual class x module x size band, with representatives.

    Uses the candidate rows (the measured class) and unit.text_size; no compile.  Tells an
    agent which wall is worth throwing at before spending a single compile.
    """
    import db  # noqa: PLC0415
    con = db.connect()
    try:
        where = ["u.status<>'matched'", "c.residual_class IS NOT NULL",
                 "c.residual_class<>''"]
        args = []
        if wave:
            where.append("c.wave=?")
            args.append(wave)
        if module:
            where.append("c.unit LIKE ?")
            args.append(f"{module}:%")
        rows = [dict(r) for r in con.execute(
            "SELECT c.unit, c.wave, c.residual_class AS klass, c.blocker, c.next_lever, "
            "       c.size_equal, c.seq_exact, u.text_size "
            "FROM candidate c JOIN unit u ON u.module||':'||u.name=c.unit "
            "WHERE " + " AND ".join(where) +
            " ORDER BY c.ts DESC LIMIT ?", (*args, max(1, min(int(scan), 40000))))]
    finally:
        con.close()
    def band(n):
        n = n or 0
        for cap in (128, 256, 512, 1024, 2048):
            if n <= cap:
                return f"<={cap}"
        return ">2048"
    cells: dict[tuple, dict] = {}
    for r in rows:
        key = (r["klass"], (r["unit"].split(":", 1)[0]), band(r["text_size"]))
        c = cells.setdefault(key, {"class": key[0], "module": key[1], "band": key[2],
                                   "count": 0, "examples": [], "levers": {}})
        c["count"] += 1
        if len(c["examples"]) < 3:
            c["examples"].append(r["unit"])
        if r.get("next_lever"):
            c["levers"][r["next_lever"]] = c["levers"].get(r["next_lever"], 0) + 1
    out = []
    for c in cells.values():
        c["levers"] = sorted(c["levers"].items(), key=lambda kv: -kv[1])[:3]
        out.append(c)
    out.sort(key=lambda c: -c["count"])
    return {"wave": wave, "module": module, "rows_scanned": len(rows),
            "units": len(rows), "cells": out[:max(1, min(int(limit), 100))],
            "next": ("throw the fanout at the largest cell whose lever is a source shape; a "
                     "cell whose lever is a fixer class wants fixer_fanout instead"
                     if out else "no measured residual classes for that filter")}


# --------------------------------------------------------------------------- transfer

def transfer_edit(from_unit: str, to_unit: str, src: str | None = None,
                  text: str | None = None, compiler: str | None = None,
                  flags: list[str] | None = None, post: str = "",
                  suffix: str | None = None, top: int = 5) -> dict:
    """Apply a registered edit that closed a same-class unit to this unit and measure it.

    `fix_index`/`residual_twin` name the closed unit; this is the step that actually copies
    its edit.  A spelling/edit strategy is applied only when its find text is unique in the
    target body, so an unrelated body is refused rather than guessed.  One compile per trial.
    """
    import handlers.permute as P  # noqa: PLC0415
    module, name, full = _resolve(to_unit)
    comp, fl = _recipe(module, name, compiler, flags if flags is not None else None)
    base = _base_text(src, text, full) or _candidate_text(full)
    if base is None:
        return {"unit": full, "error": "no target body: pass src= or text="}
    try:
        fmod, fname, ffull = _resolve(from_unit)
    except Exception as exc:  # noqa: BLE001
        return {"unit": full, "error": f"donor: {type(exc).__name__}: {exc}"}
    import db  # noqa: PLC0415
    con = db.connect()
    try:
        findings = [dict(r) for r in con.execute(
            "SELECT klass, off, claim, evidence, source, wave FROM finding_unit "
            "WHERE module=? AND unit=? ORDER BY ts DESC LIMIT 5", (fmod, fname))]
        rows = [dict(r) for r in con.execute(
            "SELECT name, kind, params, evidence FROM permute_strategy WHERE evidence LIKE ?",
            (f"%{ffull}%",))]
    finally:
        con.close()
    variants: list[tuple[str, str]] = []
    for r in rows:
        try:
            params = json.loads(r.get("params") or "{}")
        except (TypeError, ValueError):
            continue
        if r.get("kind") == "edit":
            find, rep = params.get("find"), params.get("replace")
            if find and rep is not None and base.count(find) == 1:
                variants.append((f"edit:{r['name']}", base.replace(find, rep, 1)))
        elif r.get("kind") == "spelling":
            try:
                for lab, t in P._gen_registered_spelling(base, params, 4):
                    variants.append((f"{r['name']}:{lab}", t))
            except Exception:  # noqa: BLE001
                continue
    seen = {hashlib.sha1(base.encode()).hexdigest()}
    uniq = []
    for lab, t in variants:
        h = hashlib.sha1(t.encode()).hexdigest()
        if h in seen:
            continue
        seen.add(h)
        uniq.append((lab, t))
        if len(uniq) >= max(1, min(int(top) * 3, 30)):
            break
    base_path = _write(base, module, name, "transfer_base", suffix)
    base_row = _measure(full, base_path, comp, fl, post)
    base_obj = _objective(base_row)
    results = []
    with ThreadPoolExecutor(max_workers=2) as pool:
        futures = []
        for i, (lab, t) in enumerate(uniq, start=1):
            p = _write(t, module, name, f"transfer{i}", suffix)
            futures.append((lab, pool.submit(_measure, full, p, comp, fl, post)))
        for lab, fut in futures:
            row = fut.result()
            row["label"] = lab
            row["objective"] = list(_objective(row))
            row["delta"] = list(_sub(row["objective"], base_obj)) if row.get("built") else None
            results.append(row)
    built = _best_built(results)
    return {"from": ffull, "to": full, "findings": findings,
            "strategies_named": [r["name"] for r in rows],
            "base": {"path": str(base_path.relative_to(ROOT)), "objective": list(base_obj)},
            "trials": len(results), "failed": len(results) - len(built),
            "results": built[:max(1, min(int(top), 20))],
            "best": built[0] if built else None,
            "next": ("a transferred edit improved the target: keep the body and re-fanout"
                     if built and _objective(built[0]) > base_obj else
                     "no registered edit for the donor applies uniquely to this body; "
                     "read the donor source and adapt it")}


# --------------------------------------------------------------------------- beam/ablate/shape

def edit_beam(unit: str, base: str | None = None, bodies: list[str] | None = None,
              text: str | None = None, depth: int = 2, budget: int = 12,
              compiler: str | None = None, flags: list[str] | None = None,
              post: str = "", suffix: str | None = None, top: int = 10,
              suggestion_id: int | None = None) -> dict:
    """N-way recombination: apply hunks from 2..depth winners with conflict detection.

    `body_recombine` is pairwise; this composes more winners when their line hunks remain
    unique.  One compile per merge; no build.
    """
    import itertools  # noqa: PLC0415
    import handlers.permute as P  # noqa: PLC0415
    module, name, full = _resolve(unit)
    comp, fl = _recipe(module, name, compiler, flags if flags is not None else None)
    base_text = _base_text(base, text, full)
    if base_text is None:
        return {"unit": full, "error": "no base body: pass base= or text="}
    paths_in: list[Path] = []
    for b in (bodies or []):
        try:
            paths_in.append(paths.input_path(b))
        except Exception:  # noqa: BLE001
            continue
    if not paths_in:
        try:
            import cand_store  # noqa: PLC0415
            for r in cand_store.get(full, min_pct=0)[:8]:
                t = r.get("src") or ""
                if t:
                    paths_in.append(_write(t, module, name, f"beam{len(paths_in)}", suffix))
        except Exception:  # noqa: BLE001
            pass
    if len(paths_in) < 2:
        return {"unit": full, "error": "need at least two bodies", "bodies": len(paths_in)}
    hunks = []
    for p in paths_in:
        try:
            t = p.read_text(errors="replace")
        except OSError:
            hunks.append([])
            continue
        hunks.append([h for h in P._line_hunks(base_text, t) if h.get("find")])
    base_path = _write(base_text, module, name, "beam_base", suffix)
    base_row = _measure(full, base_path, comp, fl, post)
    base_obj = _objective(base_row)
    combos = []
    max_depth = max(2, min(int(depth), len(paths_in)))
    for k in range(2, max_depth + 1):
        combos.extend(itertools.combinations(range(len(paths_in)), k))
    budget = max(1, min(int(budget), 60))
    combos = combos[:budget]
    work = []
    seen = {hashlib.sha1(base_text.encode()).hexdigest()}
    for combo in combos:
        merged = base_text
        ok = True
        for idx in combo:
            for h in hunks[idx]:
                if merged.count(h["find"]) != 1:
                    ok = False
                    break
                merged = merged.replace(h["find"], h["replace"], 1)
            if not ok:
                break
        if not ok or merged == base_text:
            continue
        h = hashlib.sha1(merged.encode()).hexdigest()
        if h in seen:
            continue
        seen.add(h)
        work.append((combo, _write(merged, module, name, f"beam{len(work)}", suffix)))
    results = []
    with ThreadPoolExecutor(max_workers=2) as pool:
        futures = [(c, pool.submit(_measure, full, p, comp, fl, post)) for c, p in work]
        for c, fut in futures:
            row = fut.result()
            row["contributors"] = [paths_in[i].name for i in c]
            row["objective"] = list(_objective(row))
            results.append(row)
    built = _best_built(results)
    if suggestion_id:
        try:
            from handlers.efficacy import outcome_record  # noqa: PLC0415
            best = built[0] if built else None
            outcome_record(int(suggestion_id), unit=full, measured_by="edit_beam",
                           objective=(best or {}).get("objective"),
                           delta=(_sub(best["objective"], base_obj) if best else None),
                           closed=bool((best or {}).get("installable")),
                           path=(best or {}).get("path"))
        except Exception:  # noqa: BLE001 - efficacy is advisory
            pass
    return {"unit": full, "base": {"path": str(base_path.relative_to(ROOT)),
                                   "objective": list(base_obj)},
            "bodies": [p.name for p in paths_in], "combos": len(combos),
            "tried": len(results), "failed": len(results) - len(built),
            "results": built[:max(1, min(int(top), 40))],
            "best": built[0] if built else None,
            "next": ("a multi-body merge beat the base: keep it and fanout from it"
                     if built and _objective(built[0]) > base_obj else
                     "no non-overlapping combination improved; the edits conflict")}


def source_ablate(unit: str, source: str | None = None, text: str | None = None,
                  compiler: str | None = None, flags: list[str] | None = None,
                  post: str = "", suffix: str | None = None, limit: int = 12) -> dict:
    """Comment out each source statement and report which tuple/word moved.

    This is causal blame: a line whose removal changes the residual influences that word.
    One compile per line; a line that breaks the compile is reported as such.
    """
    module, name, full = _resolve(unit)
    comp, fl = _recipe(module, name, compiler, flags if flags is not None else None)
    base = _base_text(source, text, full) or _candidate_text(full)
    if base is None:
        return {"unit": full, "error": "no body: pass source= or text="}
    base_path = _write(base, module, name, "ablate_base", suffix)
    base_row = _measure(full, base_path, comp, fl, post)
    base_obj = _objective(base_row)
    lines = base.splitlines(keepends=True)
    picks = [(i, l) for i, l in enumerate(lines)
             if l.strip() and l.strip() not in ("{", "}", "};", "};")][:max(1, min(int(limit), 40))]
    rows = []
    for i, line in picks:
        new_lines = list(lines)
        new_lines[i] = "/* ablated */\n"
        new = "".join(new_lines)
        p = _write(new, module, name, f"ablate{i}", suffix)
        row = _measure(full, p, comp, fl, post)
        obj = _objective(row)
        rows.append({"line": i + 1, "text": line.strip()[:90],
                     "built": bool(row.get("built")),
                     "error": (row.get("error") or "")[:120],
                     "objective": list(obj) if row.get("built") else None,
                     "delta": list(_sub(obj, base_obj)) if row.get("built") else None,
                     "changed": (obj != base_obj) if row.get("built") else None})
    rows.sort(key=lambda r: -abs(sum(r["delta"] or [0, 0, 0, 0])))
    return {"unit": full, "base": {"path": str(base_path.relative_to(ROOT)),
                                   "objective": list(base_obj)},
            "lines_tried": len(rows), "lines": rows,
            "next": "lines with a non-zero delta are the ones the residual depends on; a "
                    "line whose removal breaks the compile is the frame/declaration"}


def shape_fanout(unit: str, src: str | None = None, text: str | None = None,
                 budget: int = 24, compilers: list[str] | None = None,
                 flags_sets: list[list[str]] | None = None, post: str = "",
                 suffix: str | None = None, top: int = 10,
                 transforms: list[str] | None = None, rounds: int = 1) -> dict:
    """Generate source-shape variants (shape_mutate's transforms) and measure them.

    The CLI `shape_mutate` is one tool with its own loop; this exposes the transform lattice
    as a bounded fanout: operand/arg order, statement swap, declaration order/init, block
    scope, cast/index shape, chained assignment, unroll, width, volatile.  One compile per
    variant; no build.

    DEFECT #1828: each variant used to apply ONE transform, so a body whose closing edit
    composed three (init placement + index offset + table+4 pointer) read as "not a source
    shape". `rounds=2` now applies transforms again to the best single-round variants - a
    bounded beam, the same insight shape_mutate's beam search uses. Default 1 preserves the
    old single-round cost and result.
    """
    import shape_mutate as SM  # noqa: PLC0415
    module, name, full = _resolve(unit)
    comp, fl = _recipe(module, name, (compilers or [None])[0],
                       (flags_sets or [None])[0])
    base = _base_text(src, text, full) or _candidate_text(full)
    if base is None:
        return {"unit": full, "error": "no body: pass src= or text="}
    order = SM.rank(SM.TRANSFORMS, {})
    variants: list[tuple[str, str]] = []
    for tname, fn, _feat in order:
        if transforms and tname not in transforms:
            continue
        try:
            made = fn(base, {})
        except Exception:  # noqa: BLE001 - a transform that cannot parse this body is data
            continue
        for lab, body in made:
            variants.append((f"{tname}:{lab}", body))
        if len(variants) >= max(1, min(int(budget), 120)):
            break
    seen = {hashlib.sha1(base.encode()).hexdigest()}
    uniq = []
    for lab, t in variants:
        h = hashlib.sha1(t.encode()).hexdigest()
        if h in seen:
            continue
        seen.add(h)
        uniq.append((lab, t))
        if len(uniq) >= max(1, min(int(budget), 120)):
            break
    base_path = _write(base, module, name, "shape_base", suffix)
    base_row = _measure(full, base_path, comp, fl, post)
    base_obj = _objective(base_row)
    results = []
    with ThreadPoolExecutor(max_workers=2) as pool:
        futures = []
        for i, (lab, t) in enumerate(uniq, start=1):
            p = _write(t, module, name, f"shape{i}", suffix)
            futures.append((lab, pool.submit(_measure, full, p, comp, fl, post)))
        for lab, fut in futures:
            row = fut.result()
            row["label"] = lab
            row["objective"] = list(_objective(row))
            results.append(row)
    built = _best_built(results)
    # DEFECT #1828: a composed edit (init placement + index offset + pointer adjust) was
    # invisible to a one-transform fanout. With rounds>=2 feed the strongest single-round
    # bodies back through the transform lattice, capped so cost stays bounded. Default 1
    # preserves the old single-round cost and result.
    composed: list[dict] = []
    try:
        rounds = max(1, min(int(rounds), 3))
        if rounds > 1 and built:
            import re as _re  # noqa: PLC0415
            seen2 = {hashlib.sha1(t.encode()).hexdigest() for _l, t in uniq}
            seen2.add(hashlib.sha1(base.encode()).hexdigest())
            beam = sorted(built, key=lambda r: _okey(_objective(r)), reverse=True)[:3]
            round2: list[tuple[str, str]] = []
            for parent in beam:
                ptext = ""
                try:
                    pp = Path(parent.get("path") or "")
                    if not pp.is_absolute():
                        pp = ROOT / pp
                    if pp.is_file():
                        ptext = pp.read_text(errors="replace")
                except Exception:  # noqa: BLE001
                    ptext = ""
                if not ptext:
                    continue
                for tname, fn, _feat in order:
                    if transforms and tname not in transforms:
                        continue
                    try:
                        made = fn(ptext, {})
                    except Exception:  # noqa: BLE001 - transform cannot parse this body
                        continue
                    for lab, body in made:
                        h = hashlib.sha1(body.encode()).hexdigest()
                        if h not in seen2:
                            seen2.add(h)
                            round2.append((f"{tname}:{lab}", body))
                    if len(round2) >= max(1, min(int(budget), 120)):
                        break
                if len(round2) >= max(1, min(int(budget), 120)):
                    break
            if round2:
                with ThreadPoolExecutor(max_workers=2) as pool2:
                    futures2 = []
                    for i, (lab, t) in enumerate(round2, start=1):
                        p = _write(t, module, name, f"compose{i}", suffix)
                        futures2.append((lab, pool2.submit(_measure, full, p, comp, fl, post)))
                    for lab, fut in futures2:
                        row = fut.result()
                        row["label"] = f"compose:{lab}"
                        row["objective"] = list(_objective(row))
                        composed.append(row)
    except Exception:  # noqa: BLE001 - composition is an additive lever, never fatal
        composed = []
    all_built = _best_built([*results, *composed])
    better = bool(all_built) and _okey(_objective(all_built[0])) > _okey(base_obj)
    return {"unit": full, "base": {"path": str(base_path.relative_to(ROOT)),
                                    "objective": list(base_obj)},
            "variants": len(uniq), "tried": len(results),
            "failed": len(results) - len(built),
            "composed_tried": len(composed), "rounds": rounds,
            "results": all_built[:max(1, min(int(top), 40))],
            "best": all_built[0] if all_built else None,
            "next": ("a shape transform beat the base: keep it and recombine/fanout"
                     if better else
                     "no single transform improved; pass rounds=2 to compose transforms "
                     "(placement + index + pointer edits often only pay off together), or "
                     "use shape_mutate's beam search - the residual MAY still be source shape")}
