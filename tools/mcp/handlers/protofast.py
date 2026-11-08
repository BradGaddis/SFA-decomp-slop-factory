#!/usr/bin/env python3
"""Prototype-fast MCP tools: one-call body probe, canonical post chain, image proof.

These exist because the lanes' loop was: candidate_body -> unit_sections -> region_diff ->
hand-write a post string -> shell -> re-score. Every hand-written post string was an
opportunity for the ordering and retail-argument bugs we then spent hours diagnosing
(`w_reg_split_alias` requires an identical instruction multiset; `autopost` needs the retail
object when the candidate lives outside the build tree).

One call each:
  * probe_body   - compile a body (text or file) with a recipe, score it, classify the
                   residual, compare symbol tables, and cache the result by content hash.
  * post_chain   - apply named fixers in the canonical order, refusing unsafe orderings,
                   and report before/after with the symbol-table diff.
  * image_proof  - run the drain's own link_screen over a unit or manifest (SAFE/LINK-BAD).
"""
from __future__ import annotations

import hashlib
import json
import os
import re
import shutil
import sqlite3
import tempfile
import time
from pathlib import Path

import match as M
import paths
import handlers.lanes as L


# ---------------------------------------------------------------- residual classification

_BRANCH = re.compile(r"^(b|bl|bc|bcl|beq|bne|blt|bgt|ble|bge|bdnz|bdz|bctrl|blr)")


def _classify_pair(cand: str, retail: str) -> str:
    c = (cand or "").split()
    r = (retail or "").split()
    if not c or not r:
        return "missing"
    if c[0] == r[0]:
        cc = re.sub(r"\br\d+\b|\bf\d+\b", "R", " ".join(c[1:]))
        rc = re.sub(r"\br\d+\b|\bf\d+\b", "R", " ".join(r[1:]))
        if cc == rc:
            return "register"
        return "operand"
    pair = {c[0], r[0]}
    if pair & {"mr", "addi"}:
        return "encoding"
    if pair <= {"li", "lis", "mr", "addi", "ori", "add", "lwz", "lfs"}:
        return "fold"
    if _BRANCH.match(c[0]) and _BRANCH.match(r[0]):
        return "branch"
    return "body"


def _residual(obj: Path, retail: Path) -> dict:
    import insn_diff as ID  # noqa: PLC0415
    d = ID.diff(Path(obj), Path(retail), limit=100000)
    classes: dict[str, int] = {}
    samples = []
    for row in (d.get("first_differences") or [])[:60]:
        cls = _classify_pair(row.get("candidate", ""), row.get("retail", ""))
        classes[cls] = classes.get(cls, 0) + 1
        if len(samples) < 6:
            samples.append({"retail": (row.get("retail") or "").strip(),
                            "candidate": (row.get("candidate") or "").strip(),
                            "class": cls})
    return {"pct": d.get("text_pct"), "diff_count": d.get("difference_count"),
            "classes": classes, "samples": samples}


_LEVER_BY_CLASS = {
    "register": ["decl_order", "transform:restrict_alias", "transform:const_param"],
    "encoding": ["w_mr_addi_fix", "w_cmp_zero_fix", "w_branch_canon"],
    "fold": ["-opt nopropagation", "u16 local for clrlwi/cmplwi", "index globals"],
    "operand": ["spellings", "transform:branch_polarity"],
    "branch": ["transform:branch_polarity", "w_branch_canon"],
    "schedule": ["reorder statements", "-O2,p vs -O4,p", "w_sched_equiv_fix"],
    "body": ["body_skeleton", "callee_signature", "candidate_body"],
}


def _suggest(classes: dict[str, int]) -> list[str]:
    out = []
    for cls, _n in sorted(classes.items(), key=lambda kv: -kv[1]):
        for lever in _LEVER_BY_CLASS.get(cls, []):
            if lever not in out:
                out.append(lever)
    return out[:6]


# ---------------------------------------------------------------- cache

_CACHE_SQL = ("CREATE TABLE IF NOT EXISTS probe_cache ("
              "unit TEXT, key TEXT, payload TEXT, ts REAL, PRIMARY KEY (unit, key))")


def _cache_get(unit: str, key: str) -> dict | None:
    try:
        con = sqlite3.connect(paths.ROOT / "scratch" / "data" / "project.db", timeout=30)
        con.execute(_CACHE_SQL)
        row = con.execute("SELECT payload FROM probe_cache WHERE unit=? AND key=?",
                          (unit, key)).fetchone()
        con.close()
        return json.loads(row[0]) if row else None
    except Exception:  # noqa: BLE001
        return None


def _cache_put(unit: str, key: str, payload: dict) -> None:
    try:
        con = sqlite3.connect(paths.ROOT / "scratch" / "data" / "project.db", timeout=30)
        con.execute(_CACHE_SQL)
        con.execute("INSERT OR REPLACE INTO probe_cache VALUES (?,?,?,?)",
                    (unit, key, json.dumps(payload, default=str), time.time()))
        con.commit()
        con.close()
    except Exception:  # noqa: BLE001
        pass


# ---------------------------------------------------------------- probe_body

def _materialise_text(unit: str, text: str) -> Path:
    safe = unit.replace(":", "_")
    d = Path(tempfile.mkdtemp(prefix=f"probe-{safe}-",
                              dir=paths.ROOT / "build" / "scratch"))
    suffix = ".cp" if L._looks_cpp(text) else ".c"
    p = d / f"{safe.split('_')[-1]}{suffix}"
    p.write_text(text)
    return p


def probe_body(unit: str, src: str | None = None, text: str | None = None,
               compiler: str | None = None, flags: list[str] | None = None,
               post: str | None = None, variants: list[dict] | None = None,
               use_cache: bool = True) -> dict:
    """Compile a body, score it, classify the residual and compare symbol tables.

    `text` is prototyped without touching the tree; `src` measures a file. `variants` is a
    list of {label, src|text, compiler?, flags?, post?} measured in one call. Results are
    cached by sha1(text)+recipe, so re-probing the same body is instant.
    """
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    unit = f"{module}:{name}"
    entries = variants or [{"label": "base", "src": src, "text": text,
                            "compiler": compiler, "flags": flags, "post": post}]
    results = []
    for v in entries:
        label = v.get("label") or f"v{len(results)}"
        comp = v.get("compiler", compiler)
        fl = v.get("flags", flags)
        po = v.get("post", post)
        path = None
        body = v.get("text")
        if body is None:
            path = paths.input_path(v["src"]) if v.get("src") else None
            if path is None:
                results.append({"label": label, "built": False, "error": "need src or text"})
                continue
            try:
                body = path.read_text(errors="replace")
            except OSError as exc:
                results.append({"label": label, "built": False, "error": str(exc)})
                continue
        else:
            path = _materialise_text(unit, body)
        key = hashlib.sha1(
            f"{unit}|{body}|{comp}|{json.dumps(fl)}|{po}".encode()).hexdigest()
        cached = _cache_get(unit, key) if use_cache else None
        if cached is not None:
            results.append({**cached, "label": label, "cached": True})
            continue
        out = L.prepare_candidate(unit, str(path), comp, fl, po or "")
        if not out.get("built"):
            row = {"label": label, "built": False,
                   "error": (out.get("error") or "")[-600:]}
        else:
            obj, retail = Path(out["obj"]), Path(out["retail"])
            res = _residual(obj, retail)
            # Symbol-table equality is a CODE-unit check. A data unit's split object carries
            # dtk's synthesized gap_* labels for sub-ranges; a source cannot define them and
            # the REL link does not need them, so comparing would mark every data unit bad.
            is_code = bool((M.section_bytes(retail) or {}).get(".text"))
            sym = L.symtab_diff(obj, retail) if is_code else {"equal": None}
            cpp = out.get("cpp_mode") or {}
            score = out.get("score") or {}
            row = {
                "label": label, "built": True, "pct": score.get("pct"),
                "reloc_equal": score.get("reloc_equal"),
                "sections_match": all(v == "ok" for k, v in
                                      (score.get("sections") or {}).items()
                                      if k != "relocations"),
                "symtab_equal": sym["equal"] if is_code else None,
                "symtab_diff": ({k: sym[k] for k in ("extra", "missing", "changed")}
                                if is_code else None),
                "cpp_mode": {k: cpp.get(k) for k in
                             ("language", "converted", "missing_exports", "staged_ext")},
                "residual": res, "classes": res["classes"],
                "suggested_levers": _suggest(res["classes"]),
                "score_ok": bool(score.get("ok")) and bool(out.get("post_ok", True))
                            and not (cpp.get("missing_exports") or []),
                "post_ok": out.get("post_ok"),
            }
            _cache_put(unit, key, {k: row[k] for k in row if k != "label"})
        results.append(row)
    return {"unit": unit, "count": len(results), "results": results}


# ---------------------------------------------------------------- post_chain

# name -> (script, takes) where takes: "c" candidate only, "cr" candidate + retail
FIXERS: dict[str, tuple[str, str]] = {
    "link_alias": ("link_alias.py", "cr"),
    "reloc_offset_alias": ("reloc_offset_alias.py", "cr"),
    "autopost": ("autopost.py", "cr"),
    "mr_addi": ("w_mr_addi_fix.py", "cr"),
    "cmp_zero": ("w_cmp_zero_fix.py", "cr"),
    "branch_canon": ("w_branch_canon.py", "cr"),
    "stb_index": ("w_stb_index_fix.py", "cr"),
    "lwz_addr": ("w_lwz_addr_fix.py", "cr"),
    "del_word": ("w_del_word_fix.py", "cr"),
    "data_split": ("w_data_split.py", "cr"),
    "pool_sym": ("pool_sym.py", "cr"),
    "jumptable_sym": ("jumptable_sym.py", "cr"),
    "local_sym_alias": ("local_sym_alias.py", "cr"),
    "reg_split": ("w_reg_split_alias.py", "cr"),
}

# Encoding/structural fixes must run before the register bijection: reg_split accepts only an
# identical instruction multiset, so an addi/stbx difference left in place makes it refuse.
CANONICAL_ORDER = ["link_alias", "reloc_offset_alias", "autopost",
                   "mr_addi", "cmp_zero", "branch_canon", "stb_index", "lwz_addr",
                   "del_word", "data_split", "pool_sym", "jumptable_sym",
                   "local_sym_alias", "reg_split"]


def _post_command(module: str, name: str, fixes: list[str]) -> str:
    base = f"build/GF7E01/{module}/src" if module != "main" else "build/GF7E01/src"
    ret = f"build/GF7E01/{module}/obj" if module != "main" else "build/GF7E01/obj"
    obj = f"{base}/{name}.o"
    retail = f"{ret}/{name}.o"
    parts = []
    for fix in fixes:
        script, takes = FIXERS[fix]
        if not (paths.TOOLS / script).is_file():
            raise ValueError(f"fixer {fix} is missing {script}")
        cmd = f"$python tools/{script} {obj}" + (f" {retail}" if takes == "cr" else "")
        parts.append(cmd)
    return " && ".join(parts)


def post_chain(unit: str, src: str, fixes: list[str], compiler: str | None = None,
               flags: list[str] | None = None, verify_image: bool = False) -> dict:
    """Apply named fixers in the safe order and report before/after.

    Refuses unknown fixers. Reorders a `reg_split` that was requested too early (the order is
    the difference between 86% and 100% on the m4 posts). `verify_image` runs the drain's own
    link_screen on the result.
    """
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    unit = f"{module}:{name}"
    unknown = [f for f in fixes if f not in FIXERS]
    if unknown:
        raise ValueError(f"unknown fixer(s): {unknown}; known: {sorted(FIXERS)}")
    ordered = [f for f in CANONICAL_ORDER if f in fixes]
    moved = ordered != [f for f in fixes if f in CANONICAL_ORDER]
    command = _post_command(module, name, ordered)
    # True raw baseline: compile without any post. prepare_candidate("") would still apply the
    # unit's REGISTERED post chain, so an installed unit would look 100% before any fixer.
    comp, opts = L.resolve_recipe(module, name, compiler, flags)
    retail = M.unit_paths(module, name)["retail"]
    scratch = Path(tempfile.mkdtemp(prefix="postchain-", dir=paths.ROOT / "build" / "scratch"))
    raw_obj = scratch / f"{name}.o"
    raw_ok, raw_log, raw_flags = M.build_like_install(Path(paths.input_path(src)), raw_obj,
                                                      comp, opts, retail)
    before_pct = M.score(module, name, raw_obj, retail).get("pct") if raw_ok else None
    after = L.prepare_candidate(unit, src, compiler, flags, command)
    result: dict = {"unit": unit, "fixes": ordered, "reordered": moved,
                    "command": command,
                    "before_pct": before_pct,
                    "before_built": raw_ok,
                    "before_error": (raw_log[-300:] if not raw_ok else ""),
                    "after_pct": (after.get("score") or {}).get("pct"),
                    "before_ok": (before.get("score") or {}).get("ok"),
                    "after_ok": (after.get("score") or {}).get("ok"),
                    "post_ok": after.get("post_ok"),
                    "post_log": (after.get("post_log") or "")[-400:]}
    if after.get("built"):
        sym = L.symtab_diff(Path(after["obj"]), Path(after["retail"]))
        result["symtab_equal"] = sym["equal"]
        result["symtab_diff"] = {k: sym[k] for k in ("extra", "missing", "changed")}
    if verify_image and after.get("built"):
        import link_screen as LS  # noqa: PLC0415
        entry = {"unit": unit, "src": src, "compiler": compiler, "flags": flags or [],
                 "post": command}
        safe = LS.screen_entries([entry], take_lock=True)
        result["image_safe"] = bool(safe)
    return result


# ---------------------------------------------------------------- image_proof

def image_proof(manifest: str | None = None, units: list[dict] | None = None,
                apply_clean: bool = False) -> dict:
    """Screen a unit list or manifest with the drain's image-hash proof.

    SAFE means: with this unit present (all other candidates absent) the built DOL/REL still
    hashes to retail. Runs under the drain lock and restores staged state.
    """
    import link_screen as LS  # noqa: PLC0415
    if not units:
        if not manifest:
            raise ValueError("need manifest or units")
        p = Path(manifest)
        if not p.is_absolute():
            p = paths.ROOT / p
        units = json.loads(p.read_text())
    rows = [dict(u) for u in units]
    clean = None
    if apply_clean and manifest:
        p = Path(manifest)
        if not p.is_absolute():
            p = paths.ROOT / p
        clean = p.with_name(p.stem + ".clean.json")
    safe = LS.screen_entries(rows, clean, take_lock=True)

    def key(e: dict) -> str:
        u = e.get("unit") or ""
        return u if ":" in u else f"{e.get('module', 'main')}:{u}"

    safe_keys = {key(e) for e in safe}
    return {"total": len(rows), "safe": sorted(safe_keys),
            "bad": sorted({key(e) for e in rows} - safe_keys),
            "clean_manifest": str(clean) if clean else None}
