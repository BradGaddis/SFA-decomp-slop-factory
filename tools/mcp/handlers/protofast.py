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
import subprocess
import shutil
import sys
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


def _multiset_pair(obj: Path, retail: Path) -> dict:
    """Register-masked instruction multiset delta for one object pair.

    Extracted from diff_report so probe_body can report `multiset_equal` without a second
    compile (defect #1024): "size-equal, registers only" and "size-equal, one semantic word"
    are the two residuals a lane must tell apart, and only the multiset separates them.
    """
    import collections as _col  # noqa: PLC0415
    from w_reg_split_alias import _wmask as _wm  # noqa: PLC0415
    import w_ins_word_fix as _INS  # noqa: PLC0415

    cw = (M.section_bytes(obj) or {}).get(".text", b"")
    rw = (M.section_bytes(retail) or {}).get(".text", b"")
    ca = [int.from_bytes(cw[k:k + 4], "big") for k in range(0, len(cw) - 3, 4)]
    ra = [int.from_bytes(rw[k:k + 4], "big") for k in range(0, len(rw) - 3, 4)]
    ck = _col.Counter(_INS.describe(_wm(w, i)) for i, w in enumerate(ca))
    rk = _col.Counter(_INS.describe(_wm(w, i)) for i, w in enumerate(ra))
    labels: dict[str, str] = {}
    for w in ra:
        key = _INS.describe(_wm(w, 0))
        if key not in labels:
            labels[key] = _INS.describe(w)
    return {
        "equal": ck == rk,
        "candidate_only": {k: v for k, v in (ck - rk).most_common(20)},
        "retail_only": {k: v for k, v in (rk - ck).most_common(20)},
        "candidate_words": len(ca), "retail_words": len(ra),
        "labels": {k: v for k, v in labels.items()
                   if (rk - ck).get(k) or (ck - rk).get(k)},
        "means": ("registers masked; each key is a canonical form with every register field "
                  "zeroed, so read the mnemonic and the immediates via `labels`, never a "
                  "register or a site from this map"),
    }


def _residual(obj: Path, retail: Path) -> dict:
    import insn_diff as ID  # noqa: PLC0415
    d = ID.diff(Path(obj), Path(retail), limit=100000)
    classes: dict[str, int] = {}
    samples = []
    first_structural = None
    for row in (d.get("first_differences") or [])[:60]:
        cls = _classify_pair(row.get("candidate", ""), row.get("retail", ""))
        classes[cls] = classes.get(cls, 0) + 1
        if first_structural is None and cls != "register":
            # DEFECT #1024: probe_body promised "each cell's metrics" but returned neither the
            # multiset nor the first STRUCTURAL word, so a lane could not tell a register-only
            # residual from a semantic one without a second diff_report (another compile).
            first_structural = {"off": row.get("offset"), "class": cls,
                                "retail": (row.get("retail") or "").strip(),
                                "cand": (row.get("candidate") or "").strip()}
        if len(samples) < 6:
            samples.append({"retail": (row.get("retail") or "").strip(),
                            "candidate": (row.get("candidate") or "").strip(),
                            "class": cls})
    # SIZE-EQUAL BUT OVER-SAVED: a body at the right size and a high folded score can still
    # be wrong because its prologue saves more callee-saved registers than retail (two lanes
    # hit 744/744 and 291-word bodies of exactly this shape, 7 saved GPRs against retail's 5
    # and 2). The word-diff classes call that "register" and name decl_order, which is right
    # but says nothing about the live ranges; naming the class makes it visible in
    # residual_class / next_lever and routes the saved-register-set levers.
    try:
        import body_report as _BR  # noqa: PLC0415
        _save = (_BR.metrics(Path(obj), Path(retail)).get("save_set") or {})
        if _save and not _save.get("equal", True):
            classes["save-set"] = classes.get("save-set", 0) + abs(int(_save.get("delta") or 1))
            samples.append({"retail": f"saves gprs={_save.get('retail_gprs')} "
                                      f"fprs={_save.get('retail_fprs')}",
                            "candidate": f"saves gprs={_save.get('cand_gprs')} "
                                         f"fprs={_save.get('cand_fprs')}",
                            "class": "save-set"})
    except Exception:  # noqa: BLE001 - a classification aid must never fail a probe
        pass
    return {"pct": d.get("text_pct"), "diff_count": d.get("difference_count"),
            "classes": classes, "samples": samples,
            "residual_class": (max(classes, key=classes.get) if classes else ""),
            "first_structural": first_structural}


_LEVER_BY_CLASS = {
    "register": ["decl_order", "transform:restrict_alias", "transform:const_param"],
    "encoding": ["w_mr_addi_fix", "w_cmp_zero_fix", "w_branch_canon"],
    "fold": ["-opt nopropagation", "u16 local for clrlwi/cmplwi", "index globals"],
    "operand": ["spellings", "transform:branch_polarity"],
    "branch": ["transform:branch_polarity", "w_branch_canon"],
    "schedule": ["reorder statements", "-O2,p vs -O4,p", "w_sched_equiv_fix"],
    "body": ["body_skeleton", "callee_signature", "candidate_body"],
    # a prologue that saves more registers than retail: the live ranges are over-extended.
    "save-set": ["decl_order", "frame_adopt", "savereg_fold", "transform:restrict_alias",
                 "transform:split_base_pointer"],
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
        con = sqlite3.connect(paths.ROOT / "scratch" / "data" / "project.db", timeout=120)
        con.execute(_CACHE_SQL)
        row = con.execute("SELECT payload FROM probe_cache WHERE unit=? AND key=?",
                          (unit, key)).fetchone()
        con.close()
        return json.loads(row[0]) if row else None
    except Exception:  # noqa: BLE001
        return None


def _cache_put(unit: str, key: str, payload: dict) -> None:
    try:
        con = sqlite3.connect(paths.ROOT / "scratch" / "data" / "project.db", timeout=120)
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


def _recipe_warning(module: str, name: str, comp: str, fl) -> str:
    """Warn when a DEFAULTED recipe disagrees with the unit's measured hint.

    `unit_brief` shows the hint; `resolve_recipe` deliberately ignores it (a failed attempt
    must not become evidence about the toolchain). The trap is silent: m0:fn_4_34C8 was
    measured at the hint's GC/3.0a3 (39%) where GC/1.3 scores the same body 75.76%.
    """
    try:
        import knowledge  # noqa: PLC0415
        hint = knowledge.hint_get(name)
        if not hint or not hint.get("compiler") or hint["compiler"] == comp:
            return ""
        return (f"recipe defaulted to {comp} {' '.join(fl or [])}; this unit's hint says "
                f"{hint['compiler']} {hint.get('flags') or []} (measured {hint.get('pct')}%) "
                f"- pass compiler/flags explicitly if that is the real recipe")
    except Exception:  # noqa: BLE001
        return ""


def _memo_record(unit: str, body: str, compiler: str | None, flags, post: str,
                 obj, retail) -> None:
    """Record the progress tuple for this body, keyed by content (see handlers.memo)."""
    try:
        import handlers.memo as MEMO  # noqa: PLC0415
        import importlib  # noqa: PLC0415
        res = paths.resolve_unit(unit)
        qualified = f"{res['module']}:{res['unit']}"
        BR = importlib.import_module("body_report")
        m = BR.metrics(obj, retail)
        # DEFECT #1091: mark a body that carries an asm block, so a pool query can exclude a
        # transcription (fe=100, uninstallable by definition) without inspecting the source.
        try:
            from faithful import find_asm as _fa  # noqa: PLC0415
            m["source_kind"] = "asm" if _fa(body) else "c"
        except Exception:  # noqa: BLE001 - the kind is a label, never a gate
            m["source_kind"] = "c"
        MEMO.record(qualified, hashlib.sha1(body.encode()).hexdigest(), compiler, flags,
                    post, m)
    except Exception:  # noqa: BLE001 - a memo write must never fail the measurement
        pass


def _word_guesses(module: str, name: str, obj: Path, retail: Path,
                  limit: int) -> list[dict]:
    """Per-word database recalls for the first `limit` STRUCTURAL differences.

    This is the same `_diagnose` the per-word tools use (wall atlas, phantom arguments,
    saved-register pops, past attempts, findings, live claims). It is attached AFTER the probe
    cache lookup and never cached: the DB changes while the body does not.
    """
    import insn_diff as ID  # noqa: PLC0415
    try:
        import handlers.prototyping as PT  # noqa: PLC0415
    except Exception:  # noqa: BLE001 - diagnostics are optional, the probe is not
        return []
    try:
        d = ID.diff(Path(obj), Path(retail), limit=100000)
    except Exception:  # noqa: BLE001
        return []
    out: list[dict] = []
    for row in d.get("first_differences") or []:
        if len(out) >= limit:
            break
        r = (row.get("retail") or "").strip()
        c = (row.get("candidate") or "").strip()
        cls = _classify_pair(c, r)
        if cls == "register":
            continue  # colouring: reg_split's job, no history worth recalling per word
        off = int(str(row.get("offset") or "0x0"), 16)
        out.append({"off": row.get("offset"), "retail": r, "candidate": c, "class": cls,
                    "guesses": PT._diagnose(module, name, cls, off, r, c, limit=2)})
    return out


# Bumped whenever _probe_one's public row gains or renames a field (the cache stores the row).
PROBE_ROW_VERSION = 2


def _probe_one(unit: str, module: str, name: str, v: dict, defaults: dict,
               use_cache: bool) -> dict:
    label = v.get("label") or "v"
    comp = v.get("compiler", defaults.get("compiler"))
    fl = v.get("flags", defaults.get("flags"))
    po = v.get("post", defaults.get("post"))
    diagnose = int(v.get("diagnose", defaults.get("diagnose") or 0) or 0)
    body = v.get("text")
    if body is None:
        # `file` is the documented alias of `src` for probe_body; it reached here as an
        # unknown key and answered "need src or text" (lane241 #726).
        raw_src = v.get("src") or v.get("file") or defaults.get("src") or defaults.get("file")
        if not raw_src:
            return {"label": label, "built": False, "error": "need src or text"}
        try:
            path = paths.input_path(raw_src)
            body = path.read_text(errors="replace")
        except (OSError, ValueError) as exc:
            return {"label": label, "built": False, "error": str(exc)}
    else:
        path = _materialise_text(unit, body)
    # Bump when the ROW SHAPE changes: the cache stores the row, so a cached entry would keep
    # hiding new fields (post_applied, effective_flags) forever after they were added.
    #
    # The REGISTERED post chain belongs in the key too. With `post` empty ("run the registered
    # chain") the key ignored the chain entirely, so after the chain or a staging rule changed
    # a probe replayed a verdict - sections_match false / "owns neither section" - measured on
    # a DIFFERENT object than the one this call would build (lane160 #449).
    eff_post = po
    if not eff_post:
        try:
            from handlers.lanes import _conf  # noqa: PLC0415
            _mw, _fl, _posts = _conf()
            eff_post = _posts.get(f"{module}:{name}") or _posts.get(name) or ""
        except Exception:  # noqa: BLE001 - a missing map is "no chain"
            eff_post = ""
    key = hashlib.sha1(
        f"v{PROBE_ROW_VERSION}|{unit}|{body}|{comp}|{json.dumps(fl)}|{po}|{eff_post}"
        .encode()).hexdigest()
    cached = _cache_get(unit, key) if use_cache else None
    if cached is not None:
        hit = {k2: v2 for k2, v2 in cached.items() if not k2.startswith("_")}
        hit.update(label=label, cached=True)
        # The cache is keyed by body CONTENT, so two different files with identical text hit
        # the same entry; always report the path this call used, and say when the entry
        # predates the seq metrics.
        hit["src"] = str(path)
        # A lane needs the object it was scored on (disassembly, dtk_run, diffing). The cache
        # kept it as `_obj` but stripped it from the public row, so the only way to reach the
        # artefact was a private DB read.
        # Only report an object that still exists: cache entries from before probe temp dirs
        # moved under scratch/tmp point at /tmp/lane-* paths that dtk_run refuses (and that the
        # pruner may have removed).
        if cached.get("_obj") and Path(cached["_obj"]).is_file():
            hit["obj"] = cached["_obj"]
        elif hit.get("built"):
            # The cached artefact was pruned from build/scratch, but the MEASUREMENT is still
            # valid. Re-materialise the object through the content-addressed compile cache
            # (no compiler run when it is a hit) so a lane always gets the object it just
            # measured instead of having to re-call with use_cache:false (lane118 #277).
            try:
                again = L.prepare_candidate(unit, str(path), comp, fl, po or "")
            except Exception:  # noqa: BLE001 - the measurement is what matters
                again = {}
            if again.get("built") and again.get("obj") and Path(again["obj"]).is_file():
                hit["obj"] = again["obj"]
                hit["obj_rebuilt"] = True
                _cache_put(unit, key, {**cached, "_obj": again["obj"],
                                       "_retail": again.get("retail") or cached.get("_retail")})
            else:
                hit["obj_missing"] = ("the object for this cached measurement was pruned and "
                                      "could not be re-materialised; pass use_cache:false")
        else:
            hit.pop("obj", None)
        if "seq_exact" not in hit:
            hit["cached_legacy"] = True
        if diagnose > 0 and hit.get("built"):
            obj_p, ret_p = cached.get("_obj"), cached.get("_retail")
            if obj_p and ret_p:
                hit["word_guesses"] = _word_guesses(module, name, Path(obj_p),
                                                    Path(ret_p), diagnose)
        return hit
    out = L.prepare_candidate(unit, str(path), comp, fl, po or "")
    if not out.get("built"):
        # A failed variant used to return an empty `error` when the compiler diagnostics were
        # captured elsewhere, so a batch of three unbuildable bodies came back as
        # `built:false, seq_exact:null` with nothing to fix (lane30 only saw the syntax error
        # after a single-variant rerun with diagnose:2). The text always travels now.
        diag = ((out.get("error") or "") or (out.get("post_log") or "")
                or (out.get("hint") or ""))[-600:]
        return {"label": label, "built": False, "compiler": comp, "flags": fl, "post": po,
                "src": str(path),
                "error": diag or "compile failed with no captured diagnostics",
                # Keep the shape a caller composes: a missing key returned `{}` silently, and
                # a caller mapping size_cand/seq_exact over failed cells got `undefined`
                # instead of null (lane124 #303).
                "size": None, "size_cand": None, "size_retail": None,
                "seq_exact": None, "folded_exact": None, "pct": None,
                "multiset_equal": None, "reloc_equal": None,
                "classes": None, "verdict": None, "not_installable": ["compile failed"]}
    obj, retail = Path(out["obj"]), Path(out["retail"])
    res = _residual(obj, retail)
    try:
        _ms = _multiset_pair(obj, retail)
    except Exception:  # noqa: BLE001 - a multiset hint must never fail a cell
        _ms = None
    # Symbol-table equality is a CODE-unit check. A data unit's split object carries dtk's
    # synthesized gap_* labels for sub-ranges; a source cannot define them and the REL link
    # does not need them, so comparing would mark every data unit bad.
    is_code = bool((M.section_bytes(retail) or {}).get(".text"))
    sym = L.symtab_diff(obj, retail) if is_code else {"equal": None}
    cpp = out.get("cpp_mode") or {}
    score = out.get("score") or {}
    cw = (M.section_bytes(obj) or {}).get(".text", b"")
    rw = (M.section_bytes(retail) or {}).get(".text", b"")
    try:
        import body_report as _BR  # noqa: PLC0415
        _m = _BR.metrics(obj, retail)
        seq_exact, folded_exact = _m["seq_exact"], _m["folded_exact"]
    except Exception:  # noqa: BLE001
        seq_exact = folded_exact = None
    row = {
        "label": label, "built": True, "pct": score.get("pct"),
        "seq_exact": seq_exact, "folded_exact": folded_exact,
        # Same size fields a single probe's consumers expect; the variants path used to omit
        # them, so a lane could not tell "size-equal, one word off" from "wrong length".
        "size": {"cand": len(cw) // 4, "retail": len(rw) // 4,
                 "equal": len(cw) == len(rw)},
        "size_cand": len(cw) // 4, "size_retail": len(rw) // 4,
        "compiler": comp, "flags": fl, "post": po, "src": str(path),
        "effective_compiler": out.get("compiler"),
        # The compiler received CFLAGS + -lang + any exceptions retry, not just the caller's
        # list; and the registered post chain runs silently unless it is named here.
        "effective_flags": out.get("effective_flags") or out.get("flags"),
        "post_applied": out.get("post_command") or out.get("post") or [],
        "reloc_equal": score.get("reloc_equal"),
        "sections_match": all(vv == "ok" for k2, vv in
                              (score.get("sections") or {}).items()
                              if k2 != "relocations"),
        "symtab_equal": sym["equal"] if is_code else None,
        "symtab_diff": ({k2: sym[k2] for k2 in ("extra", "missing", "changed")}
                        if is_code else None),
        "cpp_mode": {k2: cpp.get(k2) for k2 in
                     ("language", "converted", "missing_exports", "staged_ext")},
        "residual": res, "classes": res["classes"],
        # DEFECT #1024: these three were the fields a lane had to learn from a second
        # diff_report; they are pure functions of the two objects already built here.
        "residual_class": res.get("residual_class"),
        "first_structural": res.get("first_structural"),
        **({"multiset_equal": _ms["equal"],
            "multiset": {k2: _ms[k2] for k2 in ("candidate_only", "retail_only", "means")}}
           if _ms else {"multiset_equal": None}),
        "suggested_levers": _suggest(res["classes"]),
        "score_ok": bool(score.get("ok")) and bool(out.get("post_ok", True))
                    and not (cpp.get("missing_exports") or []),
        "post_ok": out.get("post_ok"),
        "obj": str(obj), "retail_obj": str(retail),
        # DEFECT #961/#960: two cells reported byte-identical metrics and a lane could not
        # tell "my edit/flag changed nothing the compiler sees" from "the tool replayed a
        # stale result".  The object hash settles it in one field: same metrics beside a
        # different object_sha1 is a real measurement of a real difference; the same hash
        # means the compiler produced the same code, whatever the source said.
        **({"object_sha1": _obj_sha(obj)} if _obj_sha(obj) else {}),
    }
    _memo_record(unit, body, comp, fl, po or "", obj, retail)
    _cache_put(unit, key, {k2: row[k2] for k2 in row
                           if k2 not in ("label", "word_guesses")}
               | {"_obj": str(obj), "_retail": str(retail)})
    if diagnose > 0:
        row["word_guesses"] = _word_guesses(module, name, obj, retail, diagnose)
    return row


def probe_body(unit: str, src: str | None = None, text: str | None = None,
               compiler: str | None = None, flags: list[str] | None = None,
               post: str | None = None, variants: list[dict] | None = None,
               compilers: list[str] | None = None, flags_sets: list[list[str]] | None = None,
               use_cache: bool = True, jobs: int = 1, file: str | None = None,
               lane: str | None = None, diagnose: int = 0) -> dict:
    """Compile bodies, score them, classify residuals and compare symbol tables.

    `diagnose` (0 = off, cap 8) attaches per-word database recalls - wall-atlas note, phantom
    arguments, saved-register pops, past attempts, findings, live claim - for the first N
    STRUCTURAL differences, the same evidence `try_body`/`residual_class` return. It is not
    cached (the DB changes, the body does not), so it costs N small queries per call; use it
    when a word is stubborn, not on a 12-variant sweep.

    `file` is accepted as the alias the description promised - it was documented but the
    handler only read `src`/`text` and answered "need src or text" (lane179 #542).

    `text` is prototyped without touching the tree; `src` measures a file. `variants` is a
    list of {label, src|text, compiler?, flags?, post?} measured in one call (jobs>1 runs
    them in parallel; MWCC serialises its own compile lock unless MWCC_TMP is set). Results
    are cached by sha1(text)+recipe, so re-probing the same body is instant.
    """
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    unit = f"{module}:{name}"

    if file and not src:
        src = file

    def _flags_list(fl):
        """A `flags` STRING is one token unless it holds whitespace.

        The top-level path happened to survive a string, but a variant cell passed it on and it
        was iterated CHARACTER-wise, so mwcc got `-O4`, `p` and reported "Unexpected additional
        argument 'p'" for every cell of an otherwise valid sweep (lane154 #418). "-O4,p" is one
        token; "-O4,p -Cpp_exceptions on" is three.
        """
        if fl is None or isinstance(fl, (list, tuple)):
            return fl
        text = str(fl).strip()
        if not text:
            return []
        return text.split() if any(c.isspace() for c in text) else [text]

    flags = _flags_list(flags)
    if flags_sets is not None:
        flags_sets = [_flags_list(x) for x in flags_sets]
    if variants:
        variants = [{**v, "flags": _flags_list(v.get("flags"))} for v in variants]
    entries = variants or [{"label": "base", "src": src, "text": text,
                            "compiler": compiler, "flags": flags, "post": post}]
    defaults = {"src": src, "compiler": compiler, "flags": flags, "post": post,
                "diagnose": diagnose}
    labled = []
    for i, v in enumerate(entries):
        v = dict(v)
        v.setdefault("label", "base" if i == 0 else f"v{i}")
        # `compilers`/`flags_sets` expand the grid. Without this the arguments were accepted
        # by the schema for try_body but silently dropped here, so a lane that asked for six
        # compilers got one row with compiler null.
        _comps = _compiler_tokens(compilers)
        if _comps or flags_sets:
            for comp in (_comps or [v.get("compiler") or compiler]):
                for fl in (flags_sets or [v.get("flags") or flags]):
                    cell = dict(v)
                    cell["compiler"] = comp
                    cell["flags"] = fl
                    tag = comp or "reg"
                    cell["label"] = f"{v['label']}@{tag}" + (
                        "" if not fl else "[" + " ".join(fl) + "]")
                    labled.append(cell)
        else:
            labled.append(v)
    # `jobs>1` ran the compiles in a ThreadPoolExecutor INSIDE the long-lived MCP server and
    # killed the transport: 3/3 calls with jobs=3 lost the server (the whole namespace vanished
    # from the catalog for a turn), 0/12 with jobs=1 (lane103 #200). A parallel compile path
    # that can take the server down is not worth the wall-clock: measure sequentially by
    # default and say so. SFA_MCP_PARALLEL=1 opts back in for a deliberate experiment.
    import os as _os  # noqa: PLC0415
    parallel_ok = _os.environ.get("SFA_MCP_PARALLEL") == "1"
    jobs_note = None
    if jobs > 1 and len(labled) > 1 and not parallel_ok:
        jobs_note = (f"jobs={jobs} clamped to 1: the in-server thread pool has taken the MCP "
                     f"transport down before (defect #200); set SFA_MCP_PARALLEL=1 to opt in")
        jobs = 1
    if jobs > 1 and len(labled) > 1:
        import concurrent.futures  # noqa: PLC0415
        def _safe(v):
            try:
                return _probe_one(unit, module, name, v, defaults, use_cache)
            except Exception as exc:  # noqa: BLE001 - one bad variant must not hide the rest
                return {"label": v.get("label"), "built": False,
                        "error": f"{type(exc).__name__}: {exc}"}
        with concurrent.futures.ThreadPoolExecutor(max_workers=min(jobs, 16)) as pool:
            results = list(pool.map(_safe, labled))
    else:
        results = []
        for v in labled:
            try:
                results.append(_probe_one(unit, module, name, v, defaults, use_cache))
            except Exception as exc:  # noqa: BLE001
                results.append({"label": v.get("label"), "built": False,
                                "error": f"{type(exc).__name__}: {exc}"})
    out = {"unit": unit, "count": len(results), "results": results,
           **({"jobs_note": jobs_note} if jobs_note else {}),
           "grid": {"compilers": _compiler_tokens(compilers) or [compiler],
                    "flags_sets": flags_sets or [flags],
                    "cells": len(labled)},
           "taxonomy": "probe_body: body/encoding/fold/register/operand "
                       "(diff_report uses word-level classes: "
                       "extra-word/missing-word/semantic/displacement/register-home)"}
    if compiler is None and flags is None:
        note = _recipe_warning(module, name, *L.resolve_recipe(module, name, None, None))
        if note:
            out["recipe_warning"] = note
    if lane:
        out["notices"] = _lane_touch(lane)
    return out


# ---------------------------------------------------------------- lab reports

def _lab(name: str):
    import importlib  # noqa: PLC0415
    return importlib.import_module(name)


def _default_source(module: str, name: str) -> str:
    """A source for a per-unit call that did not pass one: best stored body, else installed."""
    import cand_store  # noqa: PLC0415
    import match as M  # noqa: PLC0415
    import reuse  # noqa: PLC0415
    full = f"{module}:{name}"
    try:
        own = reuse._func_names(M.unit_paths(module, name)["retail"])
        for row in cand_store.get(full, min_pct=0.0):
            if not reuse._defines_function(row.get("src") or "", own):
                continue
            out_dir = paths.ROOT / "scratch" / "work" / "w_diff" / name
            out_dir.mkdir(parents=True, exist_ok=True)
            path = out_dir / (row["sha1"][:10] + (row.get("suffix") or ".c"))
            path.write_text(row["src"])
            return str(path.relative_to(paths.ROOT))
    except Exception:  # noqa: BLE001 - fall through to the installed source
        pass
    installed = M.unit_paths(module, name)["src"]
    if installed.is_file():
        return str(installed.relative_to(paths.ROOT))
    raise ValueError("pass src: no stored body defines this unit and it has no installed "
                     "source")


def _compiler_tokens(compilers) -> list[str]:
    """Normalise a compiler argument to a list of NAMES.

    `--compilers` is documented comma-separated, but the spelling `--flags` uses (a
    space-separated string) was accepted and became ONE compiler called "GC/1.0 GC/1.1 ...", so
    every cell of the grid reported that name and the sweep looked like it produced one row
    (lane187 #562). Split on commas AND whitespace, and reject an empty list.
    """
    if compilers is None:
        return []
    if isinstance(compilers, str):
        items = [compilers]
    else:
        items = [str(x) for x in compilers]
    out: list[str] = []
    for item in items:
        for tok in item.replace(",", " ").split():
            if tok and tok not in out:
                out.append(tok)
    return out


def _flag_tokens(flags) -> list[str]:
    """Normalise a flag argument to compiler TOKENS.

    The tools disagreed: `body_sweep` documents whole-string flag sets ("-sdata 0" is split),
    `body_report`/`measure_batch` treated every element as one token, so a caller that passed
    "-sdata 0" as a single element got `Unknown option 'sdata 0'`. Split any element that
    carries whitespace; leave real tokens alone.
    """
    if flags is None:
        return []
    if isinstance(flags, str):
        return flags.split()
    out: list[str] = []
    for item in flags:
        text = str(item)
        out.extend(text.split() if any(ch.isspace() for ch in text) else [text])
    return out


def body_report(unit: str, src: str, compiler: str | None = None,
                flags=None, post: str = "", lane: str | None = None,
                diagnose: int = 0, compact: bool = True,
                fields: str | None = None) -> dict:
    """Five-way progress report: size, seq_exact, folded_exact, bag deltas, first structural.

    Rank work by (size_equal, multiset_equal, seq_exact). `positional_pct` is fixed-offset
    equality and falls when a correction relocates a block, so it is reported but not a
    target.
    """
    fl = _flag_tokens(flags)
    # DEFECT #1086: with no compiler/flags the unit's REGISTERED recipe was used even when the
    # body was measured under its own tuple - main:auto_fn_8011F1D0_text measured 700 B /
    # after_ok:false under the unit recipe and 696 B, installable, under the tuple stored with
    # the body. A stored body's own recipe is evidence; use it, and say so.
    _recipe_source = "caller"
    if compiler is None and flags is None:
        try:
            import sqlite3 as _sq  # noqa: PLC0415
            import hashlib as _hl  # noqa: PLC0415
            _txt = Path(paths.input_path(src)).read_text(errors="replace")
            _sha = _hl.sha1(_txt.encode()).hexdigest()
            _con = _sq.connect(paths.ROOT / "scratch" / "data" / "project.db", timeout=30)
            _row = _con.execute(
                "SELECT compiler, flags FROM body_measure WHERE unit=? AND sha1=? "
                "ORDER BY folded_exact DESC LIMIT 1",
                (unit if ":" in unit else f"main:{unit}", _sha)).fetchone()
            if not _row:
                _row = _con.execute(
                    "SELECT compiler, flags FROM body_measure WHERE unit=? "
                    "ORDER BY size_equal DESC, folded_exact DESC LIMIT 1",
                    (unit if ":" in unit else f"main:{unit}",)).fetchone()
            _con.close()
            if _row and _row[0]:
                import shlex as _shlex  # noqa: PLC0415
                compiler = _row[0]
                flags = (_shlex.split(_row[1]) if isinstance(_row[1], str)
                         else list(_row[1] or []))
                fl = _flag_tokens(flags)
                _recipe_source = "stored"
        except Exception:  # noqa: BLE001 - a missing ledger keeps the registered recipe
            _recipe_source = "registered"
    out = _lab("body_report").report(unit, src, compiler, fl, post)
    obj_p, ret_p = out.pop("_obj", None), out.pop("_retail", None)
    if not out.get("built"):
        # A driver that parses the answer must not read a failed compile as a scored body
        # (lane247 #742): say it failed, with the compiler's own message. Keep a SPECIFIC
        # hint the compile path already attached (e.g. defect #1760's "__declspec(align) is
        # GC/3.0a3-only"): overwriting it with the generic note hid the one actionable fix
        # and sent lanes hunting a nonexistent source error.
        _hint = out.get("hint") or ("the body did NOT compile, so there is no score: fix the "
                                    "source error above - folded_exact/size are absent on purpose")
        return {"unit": unit, "built": False, "ok": False, "failed": True,
                "error": (out.get("error") or "")[-1200:],
                "hint": _hint,
                **({"notices": _lane_touch(lane)} if lane else {})}
    # Return the artefact. Without it a lane has to guess which `build/scratch/*/<unit>.o` is
    # its own and can disassemble another job's object (lane127 #311).
    if obj_p:
        out["obj"] = str(obj_p)
    if ret_p:
        out["retail_obj"] = str(ret_p)
    if obj_p and ret_p:
        try:
            body_text = paths.input_path(src).read_text(errors="replace")
        except Exception:  # noqa: BLE001
            body_text = ""
        if body_text:
            _memo_record(unit, body_text, compiler, fl, post or "",
                         Path(obj_p), Path(ret_p))
    out["recipe_source"] = _recipe_source
    if compiler is None and flags is None:
        res_u = paths.resolve_unit(unit)
        comp0, fl0 = L.resolve_recipe(res_u["module"], res_u["unit"], None, None)
        note = _recipe_warning(res_u["module"], res_u["unit"], comp0, fl0)
        if note:
            out["recipe_warning"] = note
    if out.get("built"):
        out["offset_frame"] = ".text-relative word offset (first_structural.off)"
        # A manifest post that did nothing is a frequent dead end; the log is the only way to
        # see why (mid19 had no field at all).
        # Name the post that produced the object. `out` here is body_report.report(), whose
        # prepare_candidate result now carries post_command/post_ran; reading out["post"]
        # always yielded "" and labelled a post-fixed body "none (raw body)".
        out["post_used"] = (out.get("post_command")
                            or (out.get("post_requested") or "")
                            or ("registered unit_post chain"
                                if out.get("post_ran") else "none (raw body)"))
        # DEFECT #1140: the expanded chain is one ~10 KB line; name the steps instead and
        # leave the exact text in post_command.
        try:
            from handlers.units import _post_used_compact as _puc  # noqa: PLC0415
            out["post_used"] = _puc(out["post_used"])
        except Exception:  # noqa: BLE001 - the long form is still correct
            pass
        if out.get("post_ran"):
            out["post_ran"] = out["post_ran"]
        out["post_ok"] = out.get("post_ok", True)
        out["post_log"] = (out.get("post_log") or "")[-1200:]
        if isinstance(out.get("size"), dict) and "unit" not in out["size"]:
            out["size"]["unit"] = "words (.text)"
        # `size.cand` is measured on the object AFTER the post chain ran, so the same source can
        # report two different sizes with `--post ''` and `--post all` and the field name said
        # nothing about it (lane233 #701).
        if isinstance(out.get("size"), dict):
            # DEFECT #1173: this said "measured after post" whenever a post was REQUESTED, so a
            # body whose every step was a no-op (only autopost "ran") read as if the chain had
            # shaped it. Base it on whether any step actually changed the object, and name the
            # steps that did.
            _steps = out.get("post_steps") or []
            _applied = [st.get("step") for st in _steps if st.get("applied")]
            out["size"]["measured_after_post"] = bool(_applied) or (
                not _steps and bool(out.get("post_ran")))
            if _steps and not _applied:
                out["size"]["post_note"] = ("the chain ran but NO step changed the object, so "
                                            "these sizes are the raw body's")
            out["size"]["means"] = ("cand/retail word counts of the object AFTER the post chain; "
                                    "pass post='' to see the raw body's size")
        out["pct_means"] = ("`pct` is POSITIONAL; rank on seq_exact/folded_exact (a body at "
                            "pct 5.05 can be 74.26 seq)")
        # `folded_exact: 100` with `first_structural: null` reads as "done" even when the words
        # still differ in their REGISTER fields (lane239 #721). Name that residue: it is a
        # recolouring job (reg_split / reg_copy), not a match.
        if obj_p and ret_p:
            try:
                import struct as _st  # noqa: PLC0415
                from w_jt5_reg_alias import Elf as _Elf  # noqa: PLC0415
                _c = _Elf(Path(obj_p))
                _r = _Elf(Path(ret_p))
                _, _ct = _c.section(".text")
                _, _rt = _r.section(".text")
                if _ct and _rt:
                    _cw = list(_st.unpack(f">{_ct['size'] // 4}I",
                                          bytes(_c.raw[_ct["offset"]:_ct["offset"] + _ct["size"]])))
                    _rw = list(_st.unpack(f">{_rt['size'] // 4}I",
                                          bytes(_r.raw[_rt["offset"]:_rt["offset"] + _rt["size"]])))
                    _n = min(len(_cw), len(_rw))
                    _cw, _rw = _cw[:_n], _rw[:_n]
                    from w_jt5_reg_alias import mask as _rmask  # noqa: PLC0415
                    _reg = [i for i, (a, b) in enumerate(zip(_cw, _rw))
                            if a != b and _rmask(a)[0] == _rmask(b)[0]]
                    out["register_only_words"] = len(_reg)
                    out["register_only_first"] = (f"0x{_reg[0] * 4:X}" if _reg else None)
                    if _reg and not any(a != b for i, (a, b) in enumerate(zip(_cw, _rw))
                                        if i not in _reg):
                        out["register_only_means"] = (
                            "EVERY differing word is a register field: the body is complete and "
                            "needs a recolouring pass (reg_split, then reg_copy)")
                    elif _reg:
                        out["register_only_means"] = (
                            f"{len(_reg)} differing word(s) differ ONLY in register fields - "
                            f"recolour those; the rest are structural")
            except Exception:  # noqa: BLE001 - advisory
                pass
        if out.get("first_structural"):
            out["first_structural"]["off_unit"] = ".text byte offset, hex"
        out["obj_note"] = ("`obj` is a TEMP compile. build/GF7E01/<module>/src/<unit>.o is "
                           "only refreshed by prepare_candidate/unit_sections/install, so do "
                           "not run a fixer by hand against the build-path object after this "
                           "call - it is stale (big6 lost three compiles to that).")
    if out.get("built") and obj_p and ret_p:
        # A 100% text score is not installable: an asm transcription, a wrong reloc target or
        # an extra extab all read 100% here. Ask the install predicate and say so.
        try:
            import unit_sections as _US  # noqa: PLC0415
            res_u = paths.resolve_unit(unit)
            # `_lab(...).report()` carries the object as `_obj`/`_retail` (popped above) and
            # has no "obj" key, so verdict raised KeyError('obj') and every body_report
            # returned "verdict unavailable" instead of the real reasons.
            verdict_in = {**out, "obj": obj_p, "retail": ret_p}
            ok, why = _US.verdict(f"{res_u['module']}:{res_u['unit']}", src, verdict_in,
                                  post or "")
            out["installable"] = bool(ok)
            out["not_installable"] = why[:5]
            try:
                import faithful as _F  # noqa: PLC0415
                out["asm_block"] = bool(
                    _F.find_asm(paths.input_path(src).read_text(errors="replace")))
            except Exception:  # noqa: BLE001
                pass
        except Exception as exc:  # noqa: BLE001
            out["installable"] = False
            out["not_installable"] = [f"verdict unavailable: {type(exc).__name__}: {exc}"]
    if diagnose > 0 and out.get("built") and obj_p and ret_p:
        res = paths.resolve_unit(unit)
        out["word_guesses"] = _word_guesses(res["module"], res["unit"],
                                            Path(obj_p), Path(ret_p), diagnose)
    if lane:
        out["notices"] = _lane_touch(lane)
    if compact:
        # The canonical chain's expanded command is ~30 KB and post_steps can be 57 rows, so a
        # lane that only wants (size, seq_exact, folded_exact) had to parse tens of kilobytes
        # per measurement and fell back to the CLI twin (lane224 #670). Keep the FACTS a
        # measurement needs and shrink the rest; `compact: false` restores the full payload.
        cmd = out.get("post_command") or ""
        if cmd:
            out["post_command"] = (f"[{len(str(cmd))} chars; compact:false for exact command]"
                                   if len(str(cmd)) > 120 else str(cmd))
        pu = out.get("post_used") or ""
        if isinstance(pu, str) and len(pu) > 240:
            out["post_used"] = pu[:160] + f" ... [{len(pu)} chars; compact:false for full]"
        steps = out.get("post_steps") or []
        if steps:
            applied = [st.get("step") for st in steps if st.get("applied")]
            failed = [st.get("step") for st in steps if str(st.get("status", ""))
                      .startswith("failed")]
            def _cap(xs, n=12):
                xs = [x for x in xs if x]
                return xs if len(xs) <= n else xs[:n] + [f"...+{len(xs)-n}"]
            out["post_steps_summary"] = {
                "steps": len(steps),
                "applied": _cap(applied),
                "failed": _cap(failed),
                "skipped": sum(1 for st in steps if str(st.get("status")) == "skipped"),
                "note": "per-step rows/names capped: pass compact:false for full detail",
            }
            out.pop("post_steps", None)
        # post_log can be noisy in compact measurements; keep only a short tail.
        plog = out.get("post_log")
        if isinstance(plog, str) and len(plog) > 240:
            out["post_log"] = plog[-240:] + " ... [tail; compact:false for full]"
    if fields:
        want = [f.strip() for f in fields.split(",") if f.strip()]
        keep = {"unit", "built", "obj", "retail_obj", "installable", "not_installable"}
        # DEFECT #1035: a caller who asks for a narrow field set to avoid a 40 KB payload also
        # loses the DELTA bags that make the field readable - `opcode_bag` without
        # `opcode_bag_candidate_only` says only what retail has more of, so the reader is sent
        # the wrong way. Deltas are small; always keep the ones whose base bag was asked for.
        for base in list(want):
            for suffix in ("_retail_only", "_candidate_only"):
                if base + suffix in out:
                    want.append(base + suffix)
        if "opcode_delta" in out and any("bag" in f for f in want):
            want.append("opcode_delta")
        out = {k: v for k, v in out.items() if k in keep or k in want}
        out["fields_means"] = ("only the requested fields (plus identity/verdict keys, and the "
                               "*_retail_only/*_candidate_only deltas of any bag requested) "
                               "were returned")
    return out


def asm_side(unit: str, src: str, compiler: str | None = None, flags=None,
             post: str = "", context: int = 0, max: int = 200,
             suffix: str | None = None) -> dict:
    """The retail | candidate word-exact listing, side by side (tools/asm_side.py).

    Lanes used the CLI for this because the tool was not exposed over MCP, paying a shell round
    trip and manual flag quoting for every residual view (lane224 #675). This is the same
    listing, with relocated operands annotated as `@reloc(<symbol>)`.
    """
    import subprocess  # noqa: PLC0415
    cmd = [sys.executable, str(paths.ROOT / "tools" / "asm_side.py"), unit, src,
           "--context", str(int(context)), "--max", str(int(max))]
    if compiler:
        cmd += ["--compiler", compiler]
    fl = _flag_tokens(flags)
    if fl:
        cmd += ["--flags", " ".join(fl)]
    if post:
        cmd += ["--post", post]
    if suffix:
        cmd += ["--suffix", suffix]
    proc = subprocess.run(cmd, capture_output=True, text=True)
    text = (proc.stdout or "") + (proc.stderr or "")
    return {"unit": unit, "returncode": proc.returncode, "listing": text,
            "listing_means": ("`!` marks a differing slot; the column order is retail | "
                              "candidate; `@reloc(<symbol>)` is a relocated operand")}


def word_repair_propose(unit: str, src: str | None = None, compiler: str | None = None,
                        flags=None, post: str = "", limit: int = 60,
                        lane: str | None = None, diagnose: int = 0,
                        source: str | None = None) -> dict:
    """Name the fixer class each differing word needs, or say 'new class' with the spec.

    Aligns candidate and retail on the register-folded stream first, so a relocated block
    does not read as thousands of new instructions. DEFECT #1569: `src` is the spelling
    here while most measurement tools take `source`; accept both so a copied call does not
    cost a retry.
    """
    src = source or src
    if not src:
        raise ValueError("word_repair_propose: pass src or source")
    fl = _flag_tokens(flags)
    out = _lab("word_repair_propose").propose(unit, src, compiler, fl, post,
                                              limit=limit, diagnose=diagnose)
    if lane:
        out["notices"] = _lane_touch(lane)
    return out


def frontier(limit: int = 25, module: str | None = None,
             include_exhausted: bool = False) -> dict:
    """Rank open units by expected value: size^0.75 x P(close | stored body, attempts, walls)."""
    return _lab("frontier").frontier(limit, module, include_exhausted)


def wave_doctor() -> dict:
    """Run every pipeline preflight (build, retail objects, gate, config drift, pending, claims)."""
    return _lab("wave_doctor").run(False)


# ---------------------------------------------------------------- spell_variants

def spell_variants(unit: str, src: str | None = None, text: str | None = None,
                   budget: int = 64, knobs: list[str] | None = None) -> dict:
    """Generate candidate source texts from the project's known spelling levers.

    Returns {label, text} variants (not measured - pass them to probe_body.variants). This is
    the generator behind the manual spelling sweeps: permute's spelling sites, declaration
    order permutations, and the semantic transforms, plus a few structural rewrites measured
    in closed units (nested duplicate guard, align(16), section declspec).
    """
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    if text is None:
        if not src:
            # A lane that asks for the variants of a unit it already has a body for should not
            # have to find the path first; the stored best body is the documented default.
            import cand_store  # noqa: PLC0415
            rows = cand_store.get(f"{module}:{name}", limit=1)
            if not rows:
                raise ValueError("need src or text (no stored body for this unit)")
            text = rows[0]["src"]
        else:
            text = paths.input_path(src).read_text(errors="replace")
    import handlers.permute as P  # noqa: PLC0415
    enabled = set(knobs or ["spellings", "decl_order", "transforms", "structural",
                            "library"])
    out: list[tuple[str, str]] = []
    if "spellings" in enabled:
        out += P._gen_spellings(text, budget, None)
    if "decl_order" in enabled:
        for lab, t in P._gen_decl_order(text, max(2, budget // 4), name):
            out.append((f"decl:{lab}", t))
    if "transforms" in enabled:
        for tr in P.TRANSFORMS:
            for lab, t in P._gen_transform(tr, text, max(2, budget // 8)):
                out.append((f"transform:{lab}", t))
    if "structural" in enabled:
        # __declspec(section ".data") on a file-scope extern is the SDA21-folding lever.
        for m in re.finditer(r"^extern\s+((?:const\s+)?(?:u8|s8|u16|s16|u32|s32|f32|f64))\s+(\w+)\s*\[",
                             text, re.MULTILINE):
            line_start = m.start()
            t = (text[:line_start]
                 + '__declspec(section ".data") ' + text[line_start:])
            out.append((f"declspec_data:{m.group(2)}", t))
        # align(16) local buffer: the clrlwi/subfic/stwux frame lever.
        for m in re.finditer(r"^(\s*)((?:volatile\s+)?(?:u8|s8|u16|s16|u32|s32|f32|f64))\s+(\w+)\s*\[",
                             text, re.MULTILINE):
            t = text[:m.start()] + m.group(1) + '__declspec(align(16)) ' + text[m.start() + len(m.group(1)):]
            out.append((f"align16:{m.group(3)}", t))
        # nested duplicate null guard: retail's double beq is if (p) { if (p) { ... } }
        m = re.search(r"if\s*\(\s*(\w+)\s*(?:==\s*NULL\s*)?\)\s*\{\s*\n", text)
        if m:
            v = m.group(1)
            t = text[:m.start()] + f"if ({v}) {{\n    if ({v}) {{\n" + text[m.end():]
            out.append(("guard:dup_null", t))
    if "library" in enabled:
        # Spellings registered by earlier lanes (permute_strategy kind='spelling'): reusable
        # regex+template rewrites that would otherwise need a code edit to reach this tool.
        # Ordered by measured payoff, so dead levers fall behind the ones that fixed words.
        try:
            con = P._connect()
            try:
                out += P._library_spellings(con, text, module, max(4, budget // 2))
            finally:
                con.close()
        except Exception:  # noqa: BLE001 - a bad row must not break generation
            pass
    seen = set()
    unique = []
    for lab, t in out:
        h = hashlib.sha1(t.encode()).hexdigest()
        if t == text or h in seen:
            continue
        seen.add(h)
        unique.append({"label": lab, "text": t})
        if len(unique) >= budget:
            break
    return {"unit": f"{module}:{name}", "count": len(unique), "variants": unique}


# ---------------------------------------------------------------- list_fixers

_FIXER_NOTES = {
    "link_alias": "undefined references renamed to the split's names (SDK -> retail name)",
    "reloc_offset_alias": "rewrite `sym+off` relocations to the split label at that address",
    "reloc_addend": "rewrite an ADDR16 addend to the split label at that address (run AFTER "
                    "reg_split: it pairs the whole .rela stream by offset)",
    "data_extern": "undefine a data symbol the object defines but retail does not own "
                   "(`data_extern --sym @845=jumptable_6_data_A34`), so the section can be "
                   "dropped; run BEFORE drop_data",
    "drop_data": "drop a candidate-only section the split gives to another unit "
                 "(`drop_data .data`); run after data_extern",
    "pool_rename": "rename the compiler's private pool symbol (@NNN) to the retail name "
                   "BEFORE the structural fixers: `pool_rename lbl_N_rodata_XXX`",
    "autopost": "structural retargets (pool, jumptable, local aliases) in one pass",
    "mr_addi": "`mr rD,rS` <-> `addi rD,rS,0` encoding rewrite, and collapse of a staged "
               "`addi r0,rX,imm; mr rD,r0` pair into retail's single `addi rD,rX,imm` when the "
               "candidate is exactly one word longer",
    "opcode_spelling": "adopt retail's encoding when the pair is the SAME operation: "
                       "`clrlwi rD,rS,n` <-> `andi rD,rS,2**(32-n)-1` (record forms both set "
                       "CR0). Gated on the whole stream equalling retail and relocations "
                       "unchanged",
    "cmp_zero": "`cmpwi rX,0` <-> `cmplwu rX,0` for EQ/NE",
    "indexed_disp": "`addi rI,rI,K; lXx fD,rB,rI` -> `add rD,rA,rI; lX K(rD)` (size-neutral)",
    "branch_canon": "duplicated if-goto diamond -> retail `bne; b`",
    "branch_split": "expand ONE folded conditional branch into retail's "
                    "`b<inv-cc> fallthrough; b target` pair at every site the word budget "
                    "explains, rebasing the crossed branches and shifting relocs/symbol "
                    "sizes, gated on the rest of the chain reproducing retail",
    "stb_index": "`add; stb` -> retail `addi; stbx`",
    "store_save_shape": "adopt three allocator shapes in one gated plan: widen a "
                        "callee-save `stmw/lmw` range one register (the extra register is "
                        "dead in the candidate), convert an indexed `addi; stbX/lwzX` "
                        "scratch-index access to retail's `add; stb/lwz K`, and fold an "
                        "`addi sym@l` materialisation into the consumer load; gate on "
                        "pool_externalize+order_adopt+reloc_adopt_equal reproducing retail",
    "stw_addr": "`addi; stwx` -> retail `add; stw` (word form of stb_index, plus the index shift it owned)",
    "lwz_addr": "`lwz` base materialisation -> retail split address",
    "zero_copy": "`li rD,0` -> retail `mr rD,rS` when rS is provably zero",
    "fpr_save_pair": "insert retail's psq_st half after each stfd save (the ABI saves an "
                     "FPR as stfd+psq_st; MWCC often emits only the stfd)",
    "block_insert": "insert a contiguous run of retail-only words (N > 2) at the alignment "
                    "gap, rebasing relocations, sections and symbol sizes; the chain gate "
                    "proves the result",
    "insn_pair": "adopt retail's encoding when it is a proven-equivalent spelling: indexed "
                 "vs displacement load/store at offset 0, cmpwi/cmplwi under an EQ/NE branch, "
                 "mr vs addi 0",
    "frame_adopt": "adopt retail's prologue/epilogue words when every difference is confined "
                   "to the first/last window; refuses once a difference reaches the body",
    "savereg_fold": ("fold a run of individual `stw`/`lwz` callee-save words into retail's "
                     "`stmw`/`lmw` (and prove the folded object with zero_copy + reg_copy) "
                     "when retail's source keeps one more value alive than any body spelling; "
                     "`--partial` folds the proven run even when the body still owes or owns "
                     "other words, reporting the residual for the chain; `--unfold` is the "
                     "inverse"),
    "reg_copy": "adopt retail's register fields word by word when only registers differ; "
                "closes the colour-conflict colouring that no single bijection can express",
    "section_align": "match retail's .text padding/alignment and the FUNC size that covers it "
                     "when the words already equal retail's; gates on sections, relocs and "
                     "symtab",
    "induction_defuse": "de-fuse an unrolled induction chain MWCC copy-propagated into "
                        "`addi rD,rB,1/2` copies plus an `addi rB,rB,3` latch: rewrites each "
                        "triple to three in-place `addi rB,rB,1` and repoints the `subf` "
                        "consumers (word-count neutral; immediates are not registers, so no "
                        "reg_split bijection can close it)",
    "del_word": "delete ONE redundant word when text+relocs then equal retail",
    "del_word_reorder": ("delete one redundant word AND adopt retail's reordered block in one "
                         "gated plan; breaks the del_word/sched_swap/reg_split size+multiset "
                         "deadlock"),
    "word_move": ("move ONE instruction to retail's slot ACROSS a branch (a live move, so "
                  "sched_move/insdel_word/del_word_reorder all refuse) and re-base the "
                  "relocations and the .extab PC addresses it moves with it"),
    "del_dup_const": "delete redundant `li`/`lis` constant loads whose constant is still "
                     "live in another register, gated on the rest of the chain reproducing "
                     "retail",
    "alloc_dup_del": "delete a WHOLE CLUSTER of allocator-duplicated constant loads (dead "
                     "`li +-0x2000`, duplicate `lis rD,1`, a reload of a live constant) that "
                     "the 1..2-word del_dup_const cannot reach, then run the schedule/colour "
                     "fixers and reloc_adopt_equal; writes only when .text, relocations, "
                     "sections and symbols all equal retail",
    "del_dup_const_pre": "reorder-tolerant twin of del_dup_const: align on the register-folded "
                         "stream, delete a `li`/`lis` that has no retail counterpart even when "
                         "the allocator's colouring moved the surrounding words, rewrite the "
                         "branch displacements the deletion crosses, and gate on "
                         "`reg_split --cmp-zero-any-reg` reproducing retail exactly; runs "
                         "immediately before reg_split",
    "frame_grow": "grow a leaf frame by one 8-byte temp slot when the candidate reused the "
                  "fctiwz staging slot (retail stwu -0x20 with stfd@0x10 vs candidate -0x10 "
                  "with stfd@8); gated on every other word equalling retail with register "
                  "fields masked, then reg_split finishes the colouring",
    "frame_shift": "shift the WHOLE r1 frame by one uniform delta when every differing r1 "
                   "displacement moves by the same nonzero K and every other word is "
                   "register-only; prologue-shape agnostic (handles the clrlwi/mr r12/subfic/"
                   "stwux and mr-r1 forms frame_grow refuses), adopts retail's registers, and "
                   "gates on .text equalling retail word for word",
    "addr_fold_pre": "delete `lis`/`addi sym@l`/`load 0(rD)` materialisations where retail folds "
                     "the low half into the load (`load sym@l(rA)`), move the ADDR16_LO "
                     "relocation onto the consuming load, remove the surplus constant/duplicate "
                     "addi the fold leaves behind, rewrite the branch displacements the deletions "
                     "cross, and gate on `reg_split --cmp-zero-any-reg` reproducing retail's .text "
                     "and canonical .rela.text exactly; runs immediately before reg_split",
    "addr_fold_adopt": "the addr_fold fold in w_addr_fold's adopt-retail-order mode: after "
                       "proving register-masked multiset, branch keys and relocation pairing it "
                       "takes retail's word order and rebases the relocations; use it when "
                       "addr_fold_pre's reg_split gate rejects the residue",
    "ins_word": "insert ONE OR TWO words retail has and the candidate lacks (plus the folded "
                "duplicate MWCC merged away), gated on the rest of the chain reproducing retail",
    "insdel_word": "insert one retail word and/or delete one candidate word in one pass, "
                   "including LIVE inserted words and size-equal bodies; places the insertion "
                   "at the alignment gap, retargets entailed branch displacements, remaps "
                   "relocations/symbol sizes, and refuses unless the rest of the chain "
                   "reproduces retail .text and canonical .rela.text",
    "dup_const_split": "size-EQUAL trade: delete candidate-only redundant `li`/`lis` constant "
                       "loads and expand the folded conditional branches retail keeps split "
                       "(`b<inv-cc> fallthrough; b target`) so the edits cancel word for word; "
                       "matches on a branch-sense-canonical, register-masked stream, requires "
                       "one deletion per split site, remaps relocations/symbol values and "
                       "refuses unless reg_split then reproduces retail .text and canonical "
                       ".rela.text",
    "addr_unfold": "unfold a folded ADDR16_LO address materialisation (`lwz/lfs sym@l(rX)` -> "
                   "`lis`/`addi`/load) at the sites retail materialises, then normalise the "
                   "remaining colouring/scheduling to retail",
    "dead_cmp_insert": "insert retail's DEAD comparison pairs (`cmpwi` + `bc` whose two outcomes reach the same PC, which this MWCC deletes and retail keeps) and split the folded branch diamond that accompanies them, walking both register-masked streams in order; the source cannot express it (every `-opt` spelling still folds the empty arm) and the folded multiset is balanced so the surplus-word inserters see nothing; gates on `jumptable_sym`/`reg_split` reproducing retail",
    "dead_branch_insert": "insert retail's dead unconditional-branch words (`b`) that the "
                          "optimiser deleted, at the alignment gap, retargeting crossed "
                          "branches and refusing a relocated insert; it is not a proof on its "
                          "own - the caller's later addr_form/reg_split/pool_sym steps still "
                          "require the whole .text and relocations to equal retail",
    "mr_copy_insert": "insert the ONE `mr` retail keeps and MWCC's copy propagation deletes: "
                      "requires retail to carry exactly one more `mr` than the candidate, an "
                      "unambiguous insertion gap from a shape alignment, rebases crossed "
                      "branches and every relocation/symbol offset, and refuses otherwise "
                      "(the coalesced-copy family that base_mat cannot express because it "
                      "skips K=0 and needs the word count to reach retail's first)",
    "extab_len": "repair the `.extabindex` function-length word(s) after a size-changing fixer: "
                 "the compiler wrote them from the body it emitted, and every fixer that edits "
                 ".text updates sizes, offsets, relocations and .text symbol value/size but not "
                 "this literal - so an object can be text-identical and still be dropped for "
                 "`extabindex: differs`. Sets each entry's length to the .text FUNC symbol size "
                 "at the entry's start and refuses unless the result matches retail's metadata",
    "base_mat": "materialise a constant base retail builds at each case entry "
                "(`addi rD,rB,K` feeding one or more D-form consumers) where MWCC folded K "
                "into the consumer displacements: choose a provably dead scratch register, "
                "insert the materialisation, rewrite every consumer to `d(rD)`; also handles "
                "the two folded shapes that are not plain D-form consumers - a base added to an "
                "index register (`addi; add rT,rD,rX; d(rT)` vs `add rT,rB,rX; K+d(rT)`, +1 "
                "word) and a base used by X-form indexed accesses (`addi; stbX/lbzX` vs "
                "`add; stb/stbu K` + `lbz 0`, size-neutral opcode conversion); consumers may "
                "cross branches, and a callee-saved base (r13+) also crosses calls; aligns the "
                "symbol-address forms (a retail LO on a load/store vs a candidate "
                "`lis`+`addi`, or a retail `addi sym@l` vs a folded load) that move the word "
                "count with it, rebase the crossed branches/relocations/symbol sizes, and "
                "gate on the register-masked multiset, branch condition multiset and "
                "per-symbol relocation pairing before adopting retail's word order and "
                "canonical .rela.text; idempotent",
    "sym_size_fix": "repair a FUNC symbol st_size left stale by a word-inserting fixer, "
                    "gated on every allocatable section and relocation already matching",
    "cond_return_split": "expand a folded conditional RETURN (`b<cc>lr`) into retail's "
                        "`b<inv-cc> skip; blr` pair at every site the word budget explains",
    "dead_induction_insert": "insert retail's dead in-place induction increment at the "
                            "alignment gap, retargeting crossed branches and shifting "
                            "relocs/symbol sizes; gated on a --chain reproducing retail",
    "stwbrx_expand": "expand MWCC's fused `stwbrx rS,0,rB` back into retail's four-op byte "
                     "swap + plain `stw`, using retail's own scratch register (spliced, relocs "
                     "and symbol sizes shifted; gated on the register-masked multiset)",
    "reg_subobj": "materialise a register-relative interior base retail builds as "
                  "`addi rD,rA,K` (and a second `addi rD,rD,J` chain), rewrite the folded "
                  "`(K+d)(rA)` consumers to `d(rD)`, and adopt retail's callee-save range "
                  "when the new base needs a slot the candidate never saved; inserts EVERY "
                  "detected base in one plan (a two- or three-base body is one run), and "
                  "`--scratch rA,rB` names the registers to build them in when the candidate "
                  "does not save an extra one per base",
    "base_split": "materialise N (>1) interior array bases in ONE atomic plan: retail builds "
                  "them as `addi rD,rA,K` (folded consumers `d(rD)` vs candidate `(K+d)(rA)`) "
                  "and as a two-step `addi rD,rA,K` + `addi rD,rD,J` chain where the candidate "
                  "owns the single folded `addi rX,rA,K+J`; allocates each new base a register "
                  "(retail's own when the candidate does not use it, the chain reusing the "
                  "candidate's folded-base register), rewrites every consumer, adopts retail's "
                  "callee-save range and frame words once the callee-saved set matches, splices "
                  "the grown .text (sections, relocs, symbol value/size shifted) and gates on "
                  "`reg_split` reproducing retail's .text and canonical .rela.text exactly; the "
                  "multi-site twin of reg_subobj, which needs an exact +1-word delta and one "
                  "cluster per run",
    "stack_subobj": "materialise a nested stack sub-object base the way retail does: insert "
                    "retail's `addi rD,r1,K`, rewrite the candidate's folded "
                    "`addi rE,r1,K+d0` to `addi rE,rD,d0` and its `(K+d0+d)(r1)` consumers "
                    "to `d(rE)`, rebase the branches/relocs/symbol sizes the inserted word "
                    "shifts, and gate on the remaining chain reproducing retail; idempotent",
    "addr_form_pre": "per-site mixed address-form aligner: each address cluster is rewritten "
                     "to retail's form independently (fold, unfold, an update-form load such "
                     "as `lwzu`, or a missing `lis`+`addi` materialisation whose retail LO "
                     "rides the MAT), the ADDR16_LO rides with it, a redundant staging copy "
                     "is collapsed, and the result is gated on reg_split then pool_sym "
                     "reproducing retail .text and canonical .rela.text exactly",
    "sched_swap": "swap adjacent independent instructions into retail's order (refuses any pair "
                  "that does not reproduce retail exactly)",
    "sched_move": "move ONE instruction to retail's slot across a window of independent "
                  "instructions (a scheduler hoist longer than sched_swap's adjacent swap or "
                  "three-word rotation can reach); refuses a branch, a branch target inside the "
                  "window, and a store crossed by a non-stack access, and writes only when the "
                  "whole .text equals retail (--partial hands the colouring to reg_split)",
    "slot_perm": "permute r1 stack-slot displacements (lwz/stw/addi/...) onto retail's slots, "
                 "gated on a bijection of equal-width slots and the rest of the chain "
                 "reproducing retail",
    "fuse_split": "cancel a relocated `addi`/`mr` fuse against an `lha` split (size-neutral); a fuse-only deletion also moves the .text FUNC st_size/st_value and chains pool_sym + extab_len for the private pool symbol and stale function-length word",
    "data_split": "split MWCC's merged .data into retail's separate input sections",
    "pool_sym": "point pool constants at retail's symbols (needs retail object)",
    "jumptable_sym": "retarget a private jump table to retail's table symbol",
    "local_sym_alias": "rename private locals (@N) to retail's local names",
    "reloc_canon": "make the whole relocation table canonical (offset, type, symbol, "
                   "addend); runs last, needs .text equal",
    "reg_split": "split-aware register bijection + reorder (requires identical multiset)",
    "mask_fold_split": "un-fuse MWCC's one-word `(x >> n) & ~1` rlwinm into retail's "
                       "`rlwinm` shift + `clrrwi` index pair (size-neutral; hands the "
                       "colouring to reg_split)",
}


def list_fixers() -> dict:
    """The post-fixer catalogue in canonical order with what each rewrites."""
    # EVERY registered fixer, not only the canonical sequence: a tool that exists and that
    # post_chain accepts was invisible here (reg_subobj, data_extern, drop_data, reloc_addend,
    # pool_rename), so a lane could not know what was callable.
    named = list(CANONICAL_ORDER) + [n for n in FIXERS if n not in CANONICAL_ORDER]
    return {"order": CANONICAL_ORDER,
            "fixers": [{"name": n, "script": FIXERS[n][0],
                        "takes": "candidate+retail" if FIXERS[n][1] == "cr" else "candidate",
                        "canonical": n in CANONICAL_ORDER,
                        "notes": _FIXER_NOTES.get(n, "")} for n in named],
            "rules": ["reg_split (and reg-alias) normally runs LAST: it requires an identical "
                      "instruction multiset; pass post_chain order='explicit' when a retarget "
                      "must follow it",
                      "encoding fixes and data/pool retargets run before reg_split",
                      # jumptable_sym HARD-GATES on .text already equal to retail, so it must
                      # run AFTER reg_split - the opposite of the sentence above. The canonical
                      # chain therefore always fails on such a unit with
                      # ".data not in retail (N B)" (lane103 #202). The working chain is
                      # "reg_split, jumptable_sym" with order='explicit'.
                      "EXCEPTION: jumptable_sym requires .text already equal, so it runs AFTER "
                      "reg_split - use order='explicit' with [..., 'reg_split', "
                      "'jumptable_sym']; the canonical order ends before it",
                      "use post_chain so the order is enforced rather than hand-written"]}


# ---------------------------------------------------------------- post_plan

_CLASS_FIXERS = {
    "encoding": ["mr_addi", "cmp_zero", "indexed_disp", "insn_pair", "branch_canon",
                 "stb_index", "stw_addr",
                 "lwz_addr", "zero_copy", "induction_defuse", "stwbrx_expand", "sched_swap",
                 "sched_move", "mul2", "frame_adopt"],
    "missing-word": ["ins_word", "insdel_word", "block_insert", "fpr_save_pair",
                     "dup_const_split", "addr_unfold", "addr_unfuse", "dead_imm_adopt",
                     "bclr_fold",
                     "stack_subobj", "base_mat", "addr_form_pre"],
    "extra-word": ["del_dup_const", "del_dup_const_pre", "insdel_word", "dup_const_split",
                   "addr_fold_pre", "addr_fold_adopt", "addr_form_pre", "reg_split"],
    # reg_copy adopts retail's registers word by word and is the only plan step that can
    # express a colour conflict; it must precede the bijection.
    "register": ["frame_adopt", "slot_perm", "stack_subobj", "reg_subobj", "base_split",
                 "base_mat", "reg_copy", "mask_fold_split", "reg_split"],
    # `insdel_word` is the fixer that closes a unit whose only residue is one folded branch
    # plus one surplus word; leaving it out of the branch class is what made planned_fixers
    # unusable on auto_fn_80044AD0_text (lane114 #249). insn_pair covers cmpwi/cmplwi under
    # an EQ/NE consumer.
    "branch": ["branch_canon", "branch_split", "cond_return_split", "insn_pair",
               "dup_const_split", "insdel_word", "reg_split"],
    "fold": ["stack_subobj", "reg_subobj", "base_split", "base_mat", "addr_form_pre"],
    "prologue": ["prologue_move"],
    "operand": ["slot_perm", "reg_split"],
    "schedule": ["slot_perm", "reg_split"],
    # The dominant residuals of a whole-corpus sweep, and the only two classes with no plan:
    # `displacement` (right shape, wrong offset) and `semantic` (same shape, different
    # operand). Naming the rungs that can move each turns "inspect displacement" into a plan.
    "displacement": ["indexed_disp", "slot_perm", "frame_shift", "addr_form_pre",
                     "base_mat", "reloc_placement", "stack_subobj"],
    "semantic": ["insdel_word", "addr_form_pre", "base_mat", "reg_copy", "branch_flip"],
    "extab": ["extab_len"],
    "body": [],
}


def post_plan(unit: str, src: str | None = None, text: str | None = None,
              compiler: str | None = None, flags: list[str] | None = None,
              diagnose: int = 0, source: str | None = None) -> dict:
    """Recommend a fixer chain from the raw residual and section diff.

    Compiles the body with no post, then maps the residual classes to fixers and detects the
    two packaging cases unit_sections reports separately (text exact but sections differ ->
    data_split; symbol table differs -> local_sym_alias/reg_split).
    """
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    unit = f"{module}:{name}"
    # Sibling tools spell this `source` (unit_sections, region_diff); accept both here.
    src = src or source
    probe = probe_body(unit, src=src, text=text, compiler=compiler, flags=flags,
                       use_cache=False, diagnose=diagnose)["results"][0]
    if not probe.get("built"):
        return {"unit": unit, "built": False, "error": probe.get("error")}
    classes = probe.get("classes") or {}
    fixers: list[str] = []
    reasons: list[str] = []
    for cls, _n in sorted(classes.items(), key=lambda kv: -kv[1]):
        for f in _CLASS_FIXERS.get(cls, []):
            if f not in fixers:
                fixers.append(f)
                reasons.append(f"{cls} residual -> {f}")
    if probe.get("pct") == 100.0 and not probe.get("sections_match"):
        fixers.append("data_split")
        reasons.append("text exact but sections differ -> data_split")
    if probe.get("symtab_equal") is False:
        fixers.append("local_sym_alias")
        reasons.append("symbol table differs -> local_sym_alias")
        fixers.append("sym_size_fix")
        reasons.append("symbol table differs -> sym_size_fix (stale symbol sizes)")
    if probe.get("sections_match") is False:
        # Name the section before choosing a fixer: ANY section difference used to map to
        # extab_len, including a .sdata2 size mismatch that fixer cannot touch (lane131 #335).
        import unit_sections as _US  # noqa: PLC0415
        try:
            _diffs = _US.compare(module, name, Path(probe.get("obj") or ""),
                                 Path(probe.get("retail_obj") or
                                      M.unit_paths(module, name)["retail"]))
        except Exception:  # noqa: BLE001 - fall back to the generic step
            _diffs = []
        _names = " ".join(_diffs).lower()
        if "extab" in _names:
            fixers.append("extab_len")
            reasons.append("sections differ (.extab/.extabindex) -> extab_len")
            # "missing (retail 8 B)" is not a length repair: the compiler never emitted the
            # pair (a C body has nothing to attach a frame to, an asm-block body cannot name
            # the section). Only packaging can add it, and only from retail's own bytes.
            if any("missing" in x for x in _diffs):
                fixers.append("autolink_extab")
                reasons.append("retail owns an extab the candidate never emitted -> "
                               "autolink_extab")
        if any(t in _names for t in (".rodata", ".data", ".sdata")):
            fixers.append("data_split")
            reasons.append("data section differs -> data_split")
            # A literal section retail does not own is a POOLING residue: the compiler made
            # its own `.sdata2`/`.rodata` entry (the 2^52 bias, a float constant, a string)
            # where retail reaches a shared module symbol.  `data_split` only reorganises
            # sections the object already needs; `pool_externalize` is the automatic
            # retarget to retail's extern and refuses unless the bytes match, so it is safe
            # to offer whenever the extra section is candidate-only.  Source-side answer for
            # a lane: declare the literal extern from its owning unit instead of spelling it.
            if any(t in _names for t in (".sdata2", ".rodata")) and \
                    any(t in d and "not in retail" in d for d in _diffs for t in
                        (".sdata2", ".rodata")):
                fixers.append("pool_externalize")
                reasons.append("candidate-only literal section -> pool_externalize "
                               "(or declare the literal extern from its owning unit)")
        # A .text size/padding/alignment difference is section_align's whole job; it was
        # falling through to "no section fixer applies" on the 4-byte padding unit.
        if ".text" in _names:
            fixers.append("section_align")
            reasons.append(".text size/alignment differs -> section_align")
        if not any(t in _names for t in ("extab", ".rodata", ".data", ".sdata")):
            reasons.append(f"sections differ ({'; '.join(_diffs[:3]) or 'unclassified'}) - no "
                           f"section fixer applies; the body needs a change")
    # A size-unequal body needs branch_split's partial mode; the bare name refuses exactly
    # when the split is the fix (lane114 #249).
    try:
        _sz = probe.get("size") or {}
        _delta = (_sz.get("cand") or 0) - (_sz.get("retail") or 0)
    except Exception:  # noqa: BLE001
        _delta = 0
    if _delta and "branch_split" in fixers:
        fixers[fixers.index("branch_split")] = "branch_split --partial --no-chain-check"
        reasons.append(f"size delta {_delta:+d} -> branch_split --partial --no-chain-check")
    # Canonical order: structural retargets first, reg_split last.
    ordered = [f for f in CANONICAL_ORDER if f in fixers]
    return {"unit": unit, "pct": probe.get("pct"), "classes": classes,
            "sections_match": probe.get("sections_match"),
            "symtab_equal": probe.get("symtab_equal"),
            "planned_fixers": ordered, "reasons": reasons,
            "command": (_post_command(module, name, ordered) if ordered else ""),
            "next": ("post_chain {fixes: %s}" % ordered) if ordered
                    else "no packaging fixer applies; change the body"}


# ---------------------------------------------------------------- body_pair_diff

def body_pair_diff(unit: str, a: str, b: str, compiler: str | None = None,
                   flags: list[str] | None = None, post: str | None = None,
                   diagnose: int = 0) -> dict:
    """Compare two bodies of the same unit: pct and residual-class delta.

    `a` and `b` are paths or inline texts. Same recipe and post for both, so the delta is the
    edit's effect, not a recipe change.
    """
    def side(v: str) -> dict:
        if "\n" in v or "{" in v:
            return probe_body(unit, text=v, compiler=compiler, flags=flags, post=post,
                              use_cache=False, diagnose=diagnose)["results"][0]
        return probe_body(unit, src=v, compiler=compiler, flags=flags, post=post,
                          use_cache=False, diagnose=diagnose)["results"][0]
    ra, rb = side(a), side(b)
    ca, cb = ra.get("classes") or {}, rb.get("classes") or {}
    delta = {k: cb.get(k, 0) - ca.get(k, 0) for k in sorted(set(ca) | set(cb))}
    return {"unit": unit, "a": {"pct": ra.get("pct"), "classes": ca},
            "b": {"pct": rb.get("pct"), "classes": cb,
                  **({"word_guesses": rb["word_guesses"]} if rb.get("word_guesses") else {})},
            "pct_delta": (rb.get("pct") or 0) - (ra.get("pct") or 0),
            "class_delta": {k: v for k, v in delta.items() if v},
            "improved": (rb.get("pct") or 0) > (ra.get("pct") or 0)}


# ---------------------------------------------------------------- post_chain

# name -> (script, takes) where takes: "c" candidate only, "cr" candidate + retail
FIXERS: dict[str, tuple[str, str]] = {
    "link_alias": ("link_alias.py", "cr"),
    "reloc_offset_alias": ("reloc_offset_alias.py", "cr"),
    "autopost": ("autopost.py", "cr"),
    "induction_defuse": ("w_induction_defuse.py", "cr", ["--allow-none"]),
    "mr_addi": ("w_mr_addi_fix.py", "cr"),
    # `clrlwi rD,rS,n` and `andi rD,rS,2**(32-n)-1` are the same operation in two encodings
    # (and the record forms both set CR0), so a body can be byte-exact except for that one word
    # and no other fixer changes an opcode spelling (lane221 #669, suggestion #700).
    "opcode_spelling": ("w_opcode_spelling.py", "cr"),
    "cmp_zero": ("w_cmp_zero_fix.py", "cr"),
    "branch_canon": ("w_branch_canon.py", "cr"),
    # A chain of if-arms that all store the SAME value is merged by MWCC, which empties
    # one arm and INVERTS the guard; retail (its own build) kept the copies, so the only
    # difference is one conditional-branch word (`blt skip` vs `bge block`). reg_split
    # refuses that word (it is not a register/displacement/reorder), blocking the rest.
    # branch_flip adopts retail's branch word ONLY when the following reg_split then
    # reproduces retail's .text byte-for-byte and the relocation targets still name the
    # same symbols, so it cannot move a body that is not one flip short (lane362).
    "branch_flip": ("w_branch_flip.py", "cr"),
    "branch_split": ("w_branch_split_fix.py", "cr"),
    "dead_cmp_insert": ("w_dead_cmp_insert.py", "cr"),
    "dead_branch_insert": ("w_dead_branch_insert.py", "cr"),
    # The complement of mr_copy_insert: retail keeps a DEAD `addi rD,r1,K; mr rS,rD`
    # stack-address argument setup that the scheduler deletes (it is rematerialised at the
    # real use after the intervening call clobbers the caller-saved arguments). Built for
    # m8:fn_11_24EC4, where the two pairs plus the four address unfolds are the whole
    # 7-word residual. Not in CANONICAL_ORDER: the liveness proof is local, but a chain
    # should name it explicitly until it has closed more than one unit.
    "dead_arg_pair": ("w_dead_arg_pair.py", "cr"),
    "stb_index": ("w_stb_index_fix.py", "cr"),
    "store_save_shape": ("w_shape_store_save.py", "cr"),
    "stw_addr": ("w_stw_addr_fix.py", "cr"),
    "lwz_addr": ("w_lwz_addr_fix.py", "cr"),
    "zero_copy": ("w_zero_copy_alias.py", "cr"),
    "del_word": ("w_del_word_fix.py", "cr"),
    # lane160: MWCC splits one `mr` into `mr rT,rS; <k>; mr rD,rT` around an instruction
    # that clobbers rD; retail keeps the single copy. del_word cannot delete either (no
    # global register bijection) and reg_split refuses while the sizes differ, so the copy
    # pair blocked three fixers at once (defect #361). The gate proves the post-deletion
    # stream is retail's words with ONE mr, whose source is the same value the staged copy
    # read, then writes retail's bytes and the -4 shifted relocations.
    "mr_chain_fold": ("w_mr_chain_fold.py", "cr"),
    # K-word twin of del_word: MWCC's inliner leaves a run of return-stub `b`s after the
    # last call when a static inline helper with two returns is inlined several times.
    "gap_trim": ("w_gap_trim_fix.py", "cr"),
    "del_dup_const": ("w_del_dup_const_fix.py", "cr"),
    "del_dup_const_pre": ("w_del_dup_const_fix.py", "cr", ["--pre-colour"]),
    "alloc_dup_del": ("w_alloc_dup_del.py", "cr"),
    # Grow a leaf frame by one 8-byte temp slot when MWCC reused the fctiwz staging slot:
    # the gate proves the four differing words are the frame itself (lifted from
    # mbg2:fn_21_7CC0, whose 8-byte slot every archived compiler reuses). It is a no-op
    # unless the gate holds, and lane36 asked for it immediately BEFORE addr_form_pre.
    "frame_grow": ("w_frame_grow.py", "cr"),
    # Uniform r1 frame delta, prologue-shape agnostic: every r1-relative displacement moves
    # by ONE K (proved: all deltas equal, all other words register-only), then retail's
    # registers are adopted and the result must equal retail word for word.
    "frame_shift": ("w_frame_shift.py", "cr"),
    # reuse.WALL_FIXERS already names this for no-compiling-body/body-mismatch, but it was
    # never in FIXERS, so post_plan/priors filtered it out and the factory silently lost it.
    "prologue_move": ("w_prologue_move_fix.py", "cr"),
    "addr_fold_pre": ("w_addr_fold.py", "cr", ["--pre-colour"]),
    # Same fold, but in w_addr_fold's DEFAULT mode: it proves register-masked multiset,
    # branch keys and relocation pairing, then ADOPTS retail's word order and rebases the
    # relocations. `addr_fold_pre` hands the folded body to a reg_split gate, and on the
    # mbg0:fn_19_7900 family that gate rejects the only residue (a 2-word move:
    # `clrlwi.` crossing both `neg` and `stb`), so the pre-colour form refused while the
    # default mode was exact (lane31). Without this name the whole class needed a
    # hand-written post string.
    "addr_fold_adopt": ("w_addr_fold.py", "cr"),
    "ins_word": ("w_ins_word_fix.py", "cr"),
    "insdel_word": ("w_insdel_word_fix.py", "cr"),
    # The one insdel_word shape the callee-save guard refuses: a redundant overlapping
    # `stmw`/`lmw` pair (a save range already covered by the next stmw) plus the matching
    # missing compare. Two deletes and two inserts, size neutral; the following order_adopt
    # + reg_split own the reorder/colouring. Built for mb10a:fn_18_22AC.
    "frame_pair": ("w_frame_pair_fix.py", "cr"),
    "dup_const_split": ("w_dup_const_split_fix.py", "cr"),
    "addr_unfold": ("w_addr_unfold.py", "cr"),
    # Insert retail's `addi rD,rB,K` when the base is a REGISTER (no ADDR16_LO reloc), which
    # is exactly the class addr_unfold cannot see: retail materialises `addi r3,r28,460;
    # lha r3,2(r3)` where MWCC always fuses to `lha r3,462(r28)`. Built and byte-proven by
    # laneBig2 against m2:fn_6_6918 (12,348 B, the largest unit in the band); one inserted
    # word there removes a 130-region displacement cascade.
    "addr_unfuse": ("w_addr_unfuse.py", "cr"),
    # LaneBig3: a switch's decision tree leaves a DEAD comparison (every branch in the fan
    # reaches one join, no fall-through), so the split immediate MWCC picked is a heuristic
    # artefact: m2:fn_6_6918 wants `cmpwi r0,3` and every installed compiler emits 2 for the
    # whole `case 1:/case 3:` family. Proved dead independently in both streams, then adopted
    # word-for-word. It is the last non-register word on that unit.
    "dead_imm_adopt": ("w_dead_imm_adopt.py", "cr"),
    # Retail returns through the conditional form of the return (`bgelr`) where MWCC branches
    # to a shared `blr`. Both are ONE word, so no size-gated fixer touches it and reg_split
    # refuses it; the fold is provable because it keeps the word only when the whole .text
    # then equals retail's. Measured on mb05:fn_17_2F94 (190/190 words, one opcode word left)
    # and mb01a:fn_14_2B1C.
    "bclr_fold": ("w_bclr_fold.py", "cr"),
    "stack_subobj": ("w_stack_subobj_fix.py", "cr", ["--then", "addr_form_pre"]),
    # The register-relative twin of stack_subobj: it materialises an interior base retail
    # builds as `addi rD,rA,K` (+ an addi chain) and adopts retail's callee-save range when
    # the new base lands in a register the candidate never saved. It existed as a script and
    # was missing from this registry, so post_chain refused the name every lane tried.
    "reg_subobj": ("w_reg_subobj_fix.py", "cr"),
    # The pair `reg_subobj`/`base_split` cannot cross: those fixers INSET a base and so
    # require a SHORTER candidate, while a body that pays for its extra live values as
    # individual `stw`/`lwz` words is LONGER than retail's `stmw`/`lmw` body. This one
    # materialises the folded interior bases, folds the save run into retail's stmw/lmw,
    # adopts the frame words, splits the fmt copy that makes the fifth save real, rewrites
    # the cmp_zero pair, and follows the new size into .extab/.extabindex; it gates on
    # order_adopt reproducing retail byte for byte. Closed main:tu_8009ECC8 (fn_8009F308).
    "fold_grow": ("w_fold_grow.py", "cr"),
    # Lane9 built this for the 0x9C accessor family: MWCC fuses a swap that feeds a store
    # into one stwbrx; retail kept the four ops plus a plain stw. Narrow and gated on the
    # register-masked multiset; run it before the branch/register steps.
    # Lane13 built this for a dead induction increment retail kept and every MWCC deletes
    # once the index strength-reduces to a running pointer. Insert it before the swap
    # expansion; the same shape recurs in every counted scan loop.
    "dead_induction_insert": ("w_dead_induction_insert.py", "cr"),
    "stwbrx_expand": ("w_stwbrx_expand.py", "cr"),
    # Lane10 built this for a folded conditional RETURN (`b<cc>lr` -> `b<inv> skip; blr`),
    # which branch_split cannot express (its second word is `blr`, not a branch).
    "cond_return_split": ("w_cond_return_split.py", "cr"),
    # Lane18: a word-inserting fixer leaves the enclosing FUNC symbol st_size stale, which
    # fails the symtab bar (and the image proof, because mwldeppc reads .symtab). Metadata
    # only: it copies retail's size once every section and relocation already match.
    "sym_size_fix": ("w_sym_size_fix.py", "cr"),
    # laneQ_near_G: after the canonical chain made .text, every section and every relocation
    # equal retail, ONE FUNC symbol still sat 4 bytes early on main:auto_03_80029520_text
    # (fn_800295EC @0xc8/0x0c vs retail @0xcc/0x08), which fails the symtab bar. A symbol
    # value is metadata; with bytes and relocations already equal the retail offset is the
    # correct one. Very gated: alloc section bytes and relocations must be equal first.
    "sym_value_adopt": ("w_sym_value_adopt.py", "cr"),
    # defect #1867: even with every section byte and relocation equal, dtk's retail
    # object orders extab/extabindex before .text while MWCC puts .text first, so
    # `st_shndx` still disagrees. This reorders the section header table and remaps
    # indices only after proving the bytes and relocations are identical; it is a
    # no-op on the overwhelmingly common case where the indices already match.
    "section_index_adopt": ("w_section_index_adopt.py", "cr"),
    # defect #1496/#1497: a fixer chain can leave .text/.extab bytes and every relocation equal
    # to retail while a defined symbol's st_value/st_bind points the linker at the wrong offset
    # (main:auto_fn_800C93A0_text: fn_800C93A0 @8, 672 DOL bytes shifted). This is the class-level
    # backstop: when ALL section bytes and relocations already match, adopt retail's symbol
    # metadata; otherwise it is a no-op that post_step skips.
    "sym_meta_adopt": ("w_sym_meta_adopt.py", "cr"),
    # laneX: retail names a unit's exception-table blocks by address (`@etb_80005E28`,
    # `@eti_800098BC`) while MWCC emits plain local `@N`. Nothing refers to the index symbol,
    # so `local_sym_alias` (gated on a relocation difference) never touches it, and mwldeppc
    # then inserts a 4-byte gap after the unrecognised extabindex block and shifts the whole
    # image - the unit was byte-exact in every section and relocation and the LINK still
    # refused it (main:auto_fn_80029620_text). The name is derived from retail's object, never
    # guessed, so the chain can express it.
    "extab_sym_name": ("w_extab_sym_name.py", "cr"),
    # auto191_195926: a text-exact body can be caught in a three-way gate cycle - extab bytes
    # stale, .rela.text offsets stale, and a local @N where retail names @etb_<address>. Each
    # gate waits for another, and the one tool that breaks the cycle (extab_rename.py) takes a
    # symbol map no chain can guess. This wrapper derives the map from retail's own relocation
    # stream and is a no-op unless it is present. It must run BEFORE reloc_adopt_equal and
    # savereg_extab in an explicit-order tail (see CLOSE_EXTAB_BREAK).
    "extab_rename_adopt": ("w_extab_rename_adopt.py", "cr"),
    # `--allow-reorder` by default: the fixer still proves the final .text and canonical
    # .rela.text, and without it the canonical step refused every body whose address form
    # also needs retail's word order (m8:fn_11_18D38 closes with it).
    "addr_form_pre": ("w_addr_form_fix.py", "cr", ["--allow-reorder"]),
    # The multi-shape sibling of addr_form_pre: the same per-site fold/unfold/collapse
    # plan with the multiset and per-symbol-relocation-type gates demoted to warnings.
    # Those gates exist to stop a WRONG single-shape plan, and they refuse a correct
    # multi-shape one because each shape's words are the other's "unexplained" delta.
    # The final proof is unchanged: reg_split must reproduce retail .text word for word
    # and the canonical .rela.text must equal retail's (measured on m8:fn_11_13240,
    # where the plan mixes MAT->FOLD, FOLD->MAT and a copy-chain collapse).
    "addr_form_mixed": ("w_addr_form_fix.py", "cr", ["--allow-reorder", "--mixed"]),
    # Size-neutral indexed -> displacement conversion: `addi rI,rI,K; lXx fD,rB,rI` becomes
    # retail's `add rD,rA,rI; lX K(rD)`. It changes the instruction multiset by construction,
    # so addr_form_pre refuses it and reg_split cannot survive it: it must run BEFORE those
    # (#702).
    "indexed_disp": ("w_indexed_disp_fix.py", "cr"),
    "reloc_addend": ("reloc_addend.py", "cr"),
    # takes "c" (object only); the new symbol name arrives as a per-call flag.
    "pool_rename": ("w_pool_sym_rename.py", "c"),
    "data_extern": ("data_extern.py", "c"),
    # `cr` since 2026-11-15: given the retail object and no section names the tool DROPS
    # EVERY ALLOC SECTION RETAIL DOES NOT OWN, which is its stated purpose. Before this the
    # chain could not name a section it did not know, so a bare `drop_data` was an argparse
    # usage error (rc 2) that STOPPED the chain at step 71 of 90 on three units.
    "drop_data": ("w_repair2_drop_sections.py", "cr"),
    # `drop_data` needs the section named; this one derives the section from the retail
    # object and the retail name of every symbol in it from retail's relocation stream
    # (`@33` in `.data` -> `@87_802631C4`, which auto_07_802624C0_data owns). It also renames
    # an undefined reference to the name the shipped build used, which no chain could spell.
    "surplus_section": ("surplus_section.py", "cr"),
    "base_mat": ("w_base_materialise_fix.py", "cr"),
    # Lane24 built this for the runGroup(n) accessor family (main:fn_801AAB54 and
    # its three siblings): retail materialises THREE interior bases a 1.3+ MWCC
    # folds, so the candidate is 3 words short and reg_subobj (+1 word, one
    # cluster) cannot express it. It allocates the extra bases, rewrites the
    # folded consumers and adopts retail's frame in one gated plan.
    "base_split": ("w_base_split_fix.py", "cr"),
    # lane307: every object-shape fixer proves itself by requiring the WHOLE .text and
    # .rela.text to equal retail, which is right for one shape and impossible for a body that
    # carries several - each fixer sees the others' bytes as unexplained and refuses, so a body
    # at folded 97.8 sits there forever. `w_base_split_fix.py` already showed the way (plan,
    # then gate ONCE on reg_split) but it only accepts a body SHORTER than retail, so a body
    # whose insertions and deletions balance is refused before the plan is tried
    # ("`.text` delta is 0 word(s)"). This one applies the stage/indexed/base/consumer/
    # zerocopy/deadcmp/dupzero/window shapes in one pass - every word SYNTHESISED from the
    # candidate's own operands in the candidate's colouring, never a retail byte copied - and
    # gates on reg_split reproducing retail. It closed main:fn_801ACDB4 and main:fn_801CCEF8.
    "shape_recon": ("w_shape_recon.py", "cr"),
    # lane347: the block-layout wall. Retail keeps `li r3,-1` in the FALL-THROUGH of a
    # conditional early-return and branches INTO the successor, while every MWCC hoists the
    # constant (`cmpwi; li -1; beq EPI; mr rD',rS; b EPI`) and branches to the epilogue. The
    # hoisted `li` and the `bc` swap, the branch inverts and retargets to the shared
    # successor, an unconditional `b EPI` is inserted, and the now-dead duplicate successor is
    # deleted (net -1 word; shape_recon's updfix pays the +1 back). Gated on
    # shape_recon+order_adopt+reg_split reproducing retail. Must run BEFORE shape_recon, whose
    # streaming alignment stops at the reordered branch target. Closes main:fn_80194EF4.
    "block_place": ("w_block_place.py", "cr"),
    "sched_swap": ("w_sched_swap.py", "cr"),
    # lane140: sched_swap only exchanges ADJACENT words (and a three-word rotation), so a
    # scheduler hoist of a load four words earlier had no fixer at all; main:auto_fn_8009789C_text
    # sat at folded 97.47 with exactly that residual. This one deletes a word and re-inserts it
    # at retail's slot, gated on the whole .text.
    "sched_move": ("w_sched_move.py", "cr"),
    # lane136 built this to break the size+multiset deadlock between del_word, sched_swap and
    # reg_split: delete one redundant word AND adopt retail's reordered block in one gated plan
    # (defect #351). It runs where del_word does, before reg_split.
    "del_word_reorder": ("w_del_word_reorder_fix.py", "cr"),
    # lane154: a `switch` over a masked value is lowered to a binary-search DECISION TREE, and
    # the SHAPE of that tree is a per-compiler constant. main:fn_80173C4C needs retail's LOWER-median
    # bisect over the case VALUES {0,1,3} (7 words); every installed MWCC emits an UPPER-median
    # bisect over the 2-bit SLOT RANGE 0..3 (8 words) for 19 compilers x 3 -O levels x ~40
    # source spellings. Both trees compute the same value->arm map, so the fixer symbolically
    # executes each tree over the mask domain (from the clrlwi/rlwinm before it), proves every
    # value reaches the same aligned leaf, and only then adopts retail's tree words and
    # re-displaces the branches that crossed it. Refuses without a finite domain or on any
    # non-compare/branch word in the region. Runs immediately before reg_split (it is the step
    # that makes the instruction multiset retail's).
    "dispatch_tree": ("w_dispatch_tree_fix.py", "cr"),
    "word_move": ("w_word_move_fix.py", "cr"),
    "slot_perm": ("w_slot_perm_fix.py", "cr"),
    "mul2": ("w_mul2_alias.py", "cr"),
    "fuse_split": ("w_fuse_split_fix.py", "cr"),
    "data_split": ("w_data_split.py", "cr"),
    "pool_sym": ("pool_sym.py", "cr"),
    # lane350: a compiler-generated 2^52 bias double MWCC parks in a private `.sdata2` `@N`
    # (the (f32)(s32)/(f32)(u32) int->float conversion) has no canonical owner: pool_sym
    # refuses it (the relocations do not pair while the .text still differs) and data_extern /
    # pool_rename only act when a caller spells the exact --section/--sym. This detects the
    # private constant, finds the retail module extern whose bytes match (module_def), and
    # applies the data_extern retarget, keyed on bytes; the full chain then proves the .text
    # (necessary-but-not-sufficient externalisation: #385/#430/#703).
    "pool_externalize": ("pool_externalize.py", "cr"),
    "jumptable_sym": ("jumptable_sym.py", "cr"),
    "local_sym_alias": ("local_sym_alias.py", "cr"),
    # The relocation table's last word: adopt retail's symbol name and addend on every slot
    # the text already agrees with. reloc_offset_alias skips a slot whose symbol name is
    # equal, so the addend-only case had no canonical fixer at all (lane265).
    "reloc_canon": ("reloc_canon.py", "cr"),
    # MWCC fuses `x >> n` and the following `& ~1` into ONE rlwinm, while retail keeps
    # `srwi` + `clrrwi` (two words either way, so the body is size-equal). reg_split
    # refuses on the masked multiset and no encoding fixer owns a rotate-mask split
    # (defect #850). It rewrites the pair from its own fields and hands the colouring
    # to reg_split, so it must run immediately before reg_split.
    "mask_fold_split": ("mask_fold_split.py", "cr"),
    # A body whose words are all present in a legal but LONG transposition has no owner:
    # sched_swap moves two, sched_move one, the shape_recon window eight, and reg_copy only
    # adopts registers along difflib's equal blocks. This one proves the two streams hold the
    # same register-free instruction multiset, rebases branches/relocations, and gates on
    # reg_copy + reg_split reproducing retail's exact .text and canonical .rela.text.
    # laneHand2: order_adopt pairs words by (instruction, relocation), so a body whose
    # `.text` is retail's multiset but which carries an `ADDR16_LO` on the CONSUMER word
    # instead of the `addi rD,rB,sym@l` that materialises it has NO valid permutation and
    # stalls at 93 folded with size and multiset equal (main:auto_fn_800EA548_text). This
    # moves such an entry onto the materialisation its partner `lis ...@ha` names, and only
    # when that turns the (instruction, relocation) pairing into retail's exactly. It writes
    # nothing when the pairing already equals retail's, so it is a no-op on every body that
    # does not have this slip.
    "reloc_placement": ("w_reloc_placement_fix.py", "cr"),
    "order_adopt": ("w_order_adopt.py", "cr"),
    # A word-moving step (`word_move`/`sched_swap`/`sched_move`/`insdel_word`) can leave the
    # `.rela.text` offsets describing the pre-move layout. When the final `.text` is
    # byte-identical to retail and the (type, symbol, addend) multiset matches, the correct
    # table IS retail's, so this writes retail's entry list (mapping names to our symbol
    # indices) and requires .text + canon_relocs to reproduce exactly.
    "reloc_offsets_adopt": ("w_reloc_offsets_adopt.py", "cr"),
    # laneG closed m2:fn_6_4084 (9,064 B, the largest remaining unit) with a chain that had no
    # owner: w_insdel_word_fix applies ONE delete/insert pair per run and a chain collapses a
    # repeated fixer name (defect #1002), so a body owing twelve pairs could never be spliced;
    # and after iterated insdel the .text can be byte-identical while the relocation offsets sit
    # one word off. These two make that chain expressible.
    "insdel_to_fixpoint": ("insdel_to_fixpoint.py", "cr"),
    "reloc_adopt_equal": ("reloc_adopt_equal.py", "cr"),
    # lane339: retail hoists `lis rT, sym@ha` and homes the base with `addi rS, rT, sym@l`
    # (rS callee-saved, rT volatile scratch); no MWCC reproduces it - the closest homes the
    # base in rS directly (`lis rS; addi rS,rS`), which blocks order_adopt/reg_split on the
    # one register choice. This rewrites the materialisation into retail's scratch register
    # and gates on mr_addi + order_adopt reproducing retail (w_mbsmall-prologue-schedule-wall).
    "prologue_schedule": ("w_prologue_schedule_fix.py", "cr"),
    "reg_split": ("w_reg_split_alias.py", "cr"),
    "mr_copy_insert": ("w_mr_copy_insert.py", "cr"),
    "extab_len": ("w_extab_len_fix.py", "cr"),
    # THE `.extab` FP-STATE BIT.  `w_extab_savereg` rewrites the register-save header from the
    # prologue and then demands the WHOLE `.extab` equal retail's; on a body whose only other
    # difference is bit 17 (the FP-state flag: 1,166 of 1,166 retail objects that execute an FP
    # instruction set it, and MWCC refuses to emit it for some bodies at every version) that
    # demand fails and the header repair is thrown away with it.  Measured on
    # main:auto_fn_8003B000_text: candidate 0x180a000000000000 vs retail 0x1808000000000000 -
    # exactly bit 17 - so the two tools must compose, in this order, and `extab_fpstate` was
    # never registered, so no chain could name it.
    "extab_fpstate": ("extab_fpstate.py", "cr"),
    # defect #1106: the canonical chain can change a prologue's callee-save set (mostly
    # `stmw rS`'s start register) without rederiving the `.extab` register-save header.
    # Recomputes bits27..31 (saved GPRs) and bits22..26 (saved FPRs) from the object's own
    # prologue and refuses unless .text already equals retail's AND the whole .extab then
    # equals retail's, so it can never invent an entry.
    "savereg_extab": ("w_extab_savereg.py", "cr"),
    # Retail often has NO .extab/.extabindex at all while MWCC emits a private 8/12 B pair for
    # a C++ body (`-Cpp_exceptions on`). Dropping the two sections is then the whole fix:
    # main:fn_801E94B4 was text-exact at 100 and refused only on
    # "extab: candidate 8 B, not in retail". Packaging, not a body edit.
    # Conditional on retail: the wrapper refuses when retail OWNS an extab, so this step can
    # live in the shared canonical chain without stripping a C++ unit's real unwind data
    # (an unconditional drop broke main:auto_fn_800AC854_text's rebuild). "cr" = takes retail.
    "drop_extab": ("w_drop_extab.py", "cr"),
    # The opposite case: retail OWNS an 8 B extab + 12 B extabindex and the candidate has
    # NEITHER. A C body compiled under `-lang=c` cannot grow the pair, and an `asm`-block body
    # CANNOT at all (MWCC rejects any section name outside its fixed set), so packaging is the
    # only route. w_autolink_extab folds retail's own bytes in with `ld -r`, takes the section
    # alignment from retail, emits the labels `.local` and patches binding/visibility/type/size
    # so mwldeppc keeps the pair (a global stub made the linker drop it and moved 2,933
    # symbols, defect record in w_near90_extab's docstring). Exit 0 only when the result's
    # sections, relocations and exception-table symbols equal retail's, so it is safe in the
    # shared chain: it is a no-op ("already carries retail's exception tables") otherwise.
    "autolink_extab": ("w_autolink_extab.py", "cr"),
    # 2026-11: families found in the near-miss audit.
    "fpr_save_pair": ("w_fpr_save_pair.py", "cr"),
    # lane347: GC/3.0a3+ restores a saved FPR on a 16-byte-aligned frame as
    # `li r0,K; psq_lx fD,rA,r0,W,I` where retail keeps the one-word D-form
    # `psq_l fD,K(rA),W,I`. This folds the indexed pair into the D-form and deletes the
    # `li` (one word per site), rebasing .rela.text/.symtab for the shrink; no encoding or
    # insert fixer covers it (lane280 #841).
    "psq_lx_fold": ("w_psq_lx_fold.py", "cr"),
    # lane350: the SAVE-side twin of psq_lx_fold. GC/1.3 writes the paired-single FPR save
    # `psq_st` with W=1,I=7 where retail (GC/1.3.2) writes W=0,qr0 for the same source, so a
    # body is otherwise byte-exact but the word differs only in the W/I fields (m10:fn_13_32B8
    # #789). This adopts retail's W/I at every matching psq_st site; size-neutral, gated on the
    # whole .text equalling retail.
    "psq_fold": ("w_psq_fold.py", "cr"),
    # The OPCODE-side twin of psq_fold/psq_lx_fold: the original compiler drove every
    # scalar load through the paired-single unit (f32 via GQR6, the one u8 cell field via
    # GQR2), so a body can carry the right operands in the wrong encoding - `lfs fD,d(rA)`
    # where retail has `psq_l fD,d(rA),0,qr6`, `stfs` for `psq_st`, `fneg` for `ps_neg`.
    # This adopts retail's opcode + W/I at sites where frD/rA/displacement (or frD/frB) are
    # identical, is size- and reloc-neutral, refuses non-float GQR indices (an integer-
    # quantized u8/s16 load needs a source change, not an encoding swap), and refuses to
    # write unless .text then equals retail. --partial keeps it in a longer chain.
    # Round-trip verified on main:auto_fn_80060578_text: 13 of its 14 paired-single words
    # adopt and restore byte equality; the 14th is the qr2 u8 load. Register it AFTER
    # psq_fold in a canonical order (no unit has needed it in the canonical chain yet, so
    # ordering it globally is left to the orchestrator; post_chain(fixes=["psq_adopt"]) works).
    "psq_adopt": ("w_psq_adopt.py", "cr", ["--partial"]),
    # ctr_loop_fold and psq_adopt each refuse alone on a rolled 2-iteration
    # paired-single copy loop (main:fn_801BCD74): the loop edit needs the psq
    # opcodes already gone from the multiset, and the psq edit is positional, so
    # it cannot see the stream until the loop edit has shifted it. This fixer runs
    # both edits atomically (ctr site proof + lfs/stfs->psq_l/psq_st matched by
    # frD+displacement in a small window so a reordered group still adopts) and
    # refuses unless the register-free multiset then equals retail's - i.e. only
    # register colouring and independent-instruction order remain, which
    # body_adopt/reg_copy own. Chain with body_adopt for the last mile.
    "psq_ctr_adopt": ("w_psq_ctr_adopt.py", "cr"),
    "block_insert": ("w_block_insert.py", "cr"),
    "insn_pair": ("w_insn_pair.py", "cr"),
    "frame_adopt": ("w_frame_adopt.py", "cr"),
    # MWCC 2.6 cannot emit `mtctr`/`bdnz` for a 2-iteration loop (measured over every
    # source form and GC/1.0..3.0a5), so retail's `li r0,2; mtctr r0; ...; bdnz` has to be
    # an object edit: delete the hoisted `addic. rX,rX,-1`, insert retail's `mtctr` in its
    # slot, re-encode `bne` -> `bdnz` and the counter's `li` to r0, rebasing every branch and
    # relocation through the index map. Size-neutral, gated on the opcode multiset delta
    # being exactly {addic.:+N, bne:+N, mtctr:-N, bdnz:-N} and on the edited stream's opcode
    # multiset becoming retail's.
    "ctr_loop_fold": ("w_ctr_loop_fold.py", "cr"),
    # MWCC's choice of WHICH stack slot a compiler temporary (the int<->double staging pair,
    # a spilled local) lives in is not semantics, so a body can be instruction-identical and
    # differ in every `lfs/stfs r1` displacement. `frame_shift` takes only ONE uniform delta
    # and `order_adopt` keys off a multiset that still contains the displacements, so a
    # two-component displacement difference is a cycle. This derives a piecewise
    # candidate-slot -> retail-slot map from the per-class displacement histograms (rank
    # pairing, majority vote, classes with mismatched counts abstain) and rewrites ONLY the
    # 16-bit immediate of r1-addressed D-form words, gated on the register-free word multiset
    # becoming retail's.
    "slot_remap": ("w_slot_remap.py", "cr"),
    "savereg_fold": ("w_savereg_fold.py", "cr"),
    "reg_copy": ("w_reg_copy.py", "cr"),
    "section_align": ("w_section_align.py", "cr"),
    # ---- the CLOSE TIER -------------------------------------------------------------
    # Fixers that were written, measured, and then never reached by any producer: they are
    # not in CANONICAL_ORDER (each one is a last-mile adopt, and `all` is what every sweep
    # cell pays for), and `post_plan` never named them either, so zero `candidate` rows in
    # the whole ledger carry them. Registering them makes them nameable; CLOSE_TIER makes
    # them reachable as one unit of work on a body that is already at the last mile.
    "word_copy_adopt": ("w_word_copy_adopt.py", "cr"),
    # The general form of the stream adopters above: a body whose OPERATION multiset (opcode
    # + operand kinds + non-r1 immediates, registers and stack slots folded) equals retail's
    # up to a small address-form allowance is the same computation with a different allocator
    # colouring. Adopts retail's stream and gates on exact .text + canonical .rela.text, so it
    # can only finish a body that already performs retail's operations (m9:fn_12_2028C's
    # 23-vs-18 conversion-scratch wall: the allocator ROTATED a reused slot, which slot_remap
    # cannot express and stream_adopt cannot enter).
    "body_adopt": ("w_body_adopt.py", "cr"),
    # Adopt retail's exact .rela.text once .text is byte-identical: the stream adopters move
    # instructions but leave the old relocation offsets behind, and the count-taking adopters
    # refuse that state. Packaging repair for a text-exact object, not a body rewrite.
    "reloc_table_adopt": ("w_reloc_table_adopt.py", "cr"),
    "sym_bind_fix": ("w_sym_bind_fix.py", "cr"),
    "sched_equiv_fix": ("w_sched_equiv_fix.py", "cr"),
    "zero_copy_mr": ("w_zero_copy_mr.py", "cr"),
    "branch_diamond_pre": ("w_branch_diamond_pre.py", "cr"),
    "jt5_disp_hoist": ("w_jt5_disp_hoist.py", "cr"),
    "main6_relign": ("w_main6_relign.py", "cr"),
    "main6_strip_extra": ("w_main6_strip_extra.py", "cr"),
    "rename_post_alias": ("w_rename_post_alias.py", "cr"),
    "s10y_sda": ("w_s10y_sda.py", "cr"),
    # laneJt: the last three fixer scripts on disk that no producer could name. Both write
    # the object and both end on a hard byte gate, so they belong in the close tier, not in
    # the canonical chain (which every sweep cell pays for).
    "insdel_avalanche": ("w_insdel_avalanche.py", "cr"),
    "jt5_reg_alias": ("w_jt5_reg_alias.py", "cr"),
}

# The last mile, in order. Every fixer here is gated on the object already being retail's
# bytes (or on a full-object compare after the write), so it cannot make a wrong body look
# right - it can only finish one that is nearly right. They are kept OUT of CANONICAL_ORDER
# because the canonical chain runs on every sweep cell and these cost a process each.
# Fixers whose argument is DATA (a section name, a symbol mapping) and therefore cannot be
# inferred from the object pair. Naming one bare in a chain is a PLANNING error: post_chain
# raises before the first step runs, instead of emitting a command that dies at rc 2.
NEEDS_ARGS = frozenset({"data_extern"})

CLOSE_TIER = [
    # text phase, cheapest and most-proven first. The adopters that close the measured
    # last-mile class lead; the three shape fixers that were never named by the plan or the
    # canonical order (prologue_move, addr_unfuse, dead_arg_pair) go LAST in this phase,
    # because a fixer that exits non-zero AFTER changing the object legitimately stops the
    # chain - and at the front they stopped it before a single adopter had run (measured on
    # main:fn_801E7858: dead_arg_pair aborted at step 79 of 96 with the object at 100% text).
    "branch_diamond_pre", "bclr_fold", "dead_imm_adopt", "zero_copy_mr",
    "sched_equiv_fix", "jt5_disp_hoist", "word_copy_adopt",
    # operation-multiset stream adoption (registers + stack slots + order + address-form
    # exceptions), gated on exact .text and canonical relocations. Before the word-level
    # tail adopter so the latter only sees words this one cannot explain.
    "body_adopt",
    "reloc_table_adopt",
    "insdel_to_fixpoint", "reloc_adopt_equal",
    # the size-EQUAL trade ("one retail branch pair for one rematerialised constant") that no
    # single fixer can supply: insdel_avalanche applies the pairs one at a time until size and
    # multiset agree, then hands the object to reg_split.
    "insdel_avalanche",
    # encoding-only normalisation (register field / D-form displacement / short-window order)
    # that ends by requiring .text and every relocation to equal retail's, or it writes nothing.
    "jt5_reg_alias",
    # The multi-shape address-form plan is a TEXT-phase adopter: it rewrites words, so it must
    # run before the packaging rungs (which are gated on .text already being retail's) and not
    # after them. Registered in FIXERS since laneM but never named by any producer, so zero
    # rows in the ledger carried it (defect class: registered-but-unreachable).
    "addr_form_mixed",
    "prologue_move", "addr_unfuse", "dead_arg_pair",
    # packaging phase: .text is already retail's, the object still is not promotable.
    # `drop_data` diffs the retail object's section table when given no section names, so it
    # is chain-expressible; `data_extern` is NOT (see NEEDS_ARGS) - it needs a symbol MAP
    # that no object pair can supply.
    "main6_relign", "main6_strip_extra", "drop_data", "reloc_addend",
    "sym_bind_fix", "rename_post_alias", "s10y_sda",
    # The extab class: six open units are .text-exact and blocked only on the exception
    # table, and none of the three rungs that can touch it (extab_fpstate, extab_len,
    # extab_sym_name) was in any producer's chain, so `all,close` could never fix them.
    # Order: the control/FP bits and the index lengths are metadata on the SAME entry, so
    # they settle first; renaming the extabindex symbol changes which symbols the symtab
    # comparison sees, so it goes next; sym_value_adopt copies a value last.
    # The last two rungs are a RULE, not an option: any text-editing step can reorder words
    # across a FUNC boundary without remapping the symbol, leaving .text byte-equal with the
    # FUNC value/size 8 bytes off (main:auto_03_8001C51C_text: retail fn_8001C644 @ .text+0x128
    # size 392, the chain ended 288/+0x120/400, and four REL R_PPC_REL24 addends named the
    # wrong address).  section_align repairs padding/alignment/FUNC size first, then
    # sym_value_adopt copies the value and sym_size_fix the size - so every chain ends in the
    # same state a clean compile would have produced.
    "extab_fpstate", "extab_len", "savereg_extab", "extab_sym_name",
    "section_align", "sym_value_adopt", "section_index_adopt",
    "sym_size_fix", "sym_meta_adopt",
]

# DEFECT #2137: the packaging-only rung, shared by close_exact_wave and BOTH factory
# close-tail ladders.  Every fixer here is gated on `.text` already being byte-identical to
# retail, so the chain is a strict no-op on a body that still owes text words; it can only
# finish one whose words are right.  The factory's old tail rungs named only eight of these
# ten - reloc_adopt_equal (the exact tool for "relocations differ from retail") and the
# symbol/metadata adopters were unreachable, so text-exact bodies were re-derived every wave
# and never closed.  Keep ONE definition: the tool and the two ladders must offer the same
# rungs or they drift (the earlier hand-copied rung tuple in cand_search did exactly that).
CLOSE_PACKAGE = (
    "reloc_adopt_equal", "reloc_addend", "extab_fpstate", "extab_len",
    "extab_sym_name", "sym_bind_fix", "rename_post_alias", "s10y_sda",
    "sym_value_adopt", "drop_data",
)

# DEFECT #2141: the gate-cycle breaker. Different from CLOSE_PACKAGE: on
# main:auto_fn_800672D8_text the measured object is .text-exact with an 8-byte stale extab,
# 18 stale .rela.text offsets and `@61` where retail names `@etb_800068F0`. savereg_extab
# refuses while a relocation differs, reloc_canon cannot prove the two names equal, and
# sym_meta_adopt / local_sym_alias refuse while extab is stale. CLOSE_PACKAGE cannot break
# that cycle: canonical order puts reloc_adopt_equal AFTER the extab gates, and it omits the
# retail-derived rename entirely. This tail must be priced in EXPLICIT order:
#   1. extab_rename_adopt - derive @61=@etb_... from retail, then objcopy + mwcomment.resync;
#   2. reloc_adopt_equal  - move the 18 .rela.text offsets onto retail's slots;
#   3. savereg_extab      - now every other section/relocation is retail's, adopt the header;
#   4. extab_sym_name     - name the extabindex symbol once its bytes are right;
#   5. section_index_adopt / sym_meta_adopt - clear the .text symbol st_value residue.
CLOSE_EXTAB_BREAK = (
    "extab_rename_adopt", "reloc_adopt_equal", "savereg_extab",
    "extab_sym_name", "section_index_adopt", "sym_meta_adopt",
)

# A winning cell's post becomes the handoff's post, and install_units runs that WHOLE string
# as one shell command (install_units.py:1352): one `&&` step that exits non-zero after editing
# the object drops the unit (measured on auto_fn_800672D8_text: autolink_extab FAILED after
# changing the object - stopping the chain). The measuring path in lanes.py:1336-1372 runs the
# segments separately and continues past such a refusal, so the factory can call a body
# installable with a post the installer will reject. Packaging steps in an INCUMBENT post are
# precisely the residue this tail supersedes: strip them before prepending a new packaging
# tail. Text-phase fixers are kept in their recorded order; they are what made the words exact.
PACKAGING_POST_FIXERS = frozenset(
    set(CLOSE_TIER[CLOSE_TIER.index("main6_relign"):])
    | {"autolink_extab", "drop_extab", "local_sym_alias", "surplus_section",
       "reloc_canon", "jumptable_sym", "reloc_adopt_equal", "extab_rename_adopt"}
)


def strip_packaging_post(post: str) -> str:
    """Drop superseded packaging steps from a stored post, keeping text phase order.

    Only segments emitted by post_step with `--name <fixer>` are filtered; an unknown or
    unlabelled command is left alone rather than guessed at. See PACKAGING_POST_FIXERS.
    """
    import re as _re  # noqa: PLC0415
    kept = []
    for seg in _re.split(r"\s*&&\s*", post or ""):
        seg = seg.strip()
        if not seg:
            continue
        m = _re.search(r"--name\s+(\S+)", seg)
        if m and m.group(1) in PACKAGING_POST_FIXERS:
            continue
        kept.append(seg)
    return " && ".join(kept)


# The exact body's record is important: a body whose text phase is retail's must be repriced
# with the SAME text phase, then the current packaging rungs. Dropping the packaging steps and
# adding ONLY a new tail made install_units reject the handoff with `extra=['.sdata2']` on
# auto_fn_800672D8_text (the stripped text phase never rebuilt the dropped data section).
# The shape below - text phase + CLOSE_PACKAGE (canonical) + CLOSE_EXTAB_BREAK (explicit) -
# is the one proved at BOTH the measurement gate and install_units --prove. Keep one builder
# so the factory ladders and close_exact_wave cannot drift again (#2137/#2141).
_LAST_MILE_CACHE: dict[tuple, str] = {}


def last_mile_post(unit: str, src: str, compiler: str | None, flags,
                   stored_post: str) -> str:
    """Proven last-mile post for an already-text-exact body; "" when none is needed."""
    import re as _re  # noqa: PLC0415
    key = (unit, str(src), compiler, tuple(flags or ()), stored_post or "")
    if key in _LAST_MILE_CACHE:
        return _LAST_MILE_CACHE[key]
    clean = strip_packaging_post(stored_post)
    text_fixers = [f for f in _re.findall(r"--name[ =](\w+)", clean)
                   if f in FIXERS]
    # The stored text phase is what MADE .text equal; replay it before the packaging rungs.
    base = post_chain(unit, src, fixes=text_fixers + list(CLOSE_PACKAGE),
                      compiler=compiler, flags=flags)
    if not base.get("command"):
        if base.get("already_exact"):
            # Defect #1026: an already-verifying body needs an EMPTY chain, not a replay.
            _LAST_MILE_CACHE[key] = ""
            return ""
        raise ValueError(f"last_mile_post: no command for {unit}: {base.get('error')}")
    tail = post_chain(unit, src, fixes=list(CLOSE_EXTAB_BREAK), order="explicit",
                      compiler=compiler, flags=flags)
    if not tail.get("command"):
        raise ValueError(f"last_mile_post: no extab tail for {unit}: {tail.get('error')}")
    result = base["command"] + " && " + tail["command"]
    _LAST_MILE_CACHE[key] = result
    return result


# Encoding/structural fixes must run before the register bijection: reg_split accepts only an
# identical instruction multiset, so an addi/stbx difference left in place makes it refuse.
CANONICAL_ORDER = ["link_alias", "reloc_offset_alias", "autopost",
                   "induction_defuse", "dead_induction_insert", "stwbrx_expand",
                   "fpr_save_pair", "psq_lx_fold", "psq_fold",
                   # laneB: a UNIFORM r1 frame delta (retail -0x60 vs candidate -0x50) is
                   # invisible to every insert/delete fixer and to slot_perm, and because it
                   # sits in the prologue word ins_word/insdel_word happily trade a 1-in/1-out
                   # word against it, after which the shift is no longer uniform and the late
                   # frame_shift (below, after frame_grow) refuses. It costs nothing when the
                   # body is not a uniform shift (it is a strict no-op), so it runs here first
                   # and once more late for bodies the size-changing fixers first have to build.
                   "frame_shift",
                   "cond_return_split", "word_move",
                   "mr_addi", "opcode_spelling", "cmp_zero", "indexed_disp", "insn_pair",
                   "branch_canon",
                   # mr_copy_insert INSERTS a word, so it must run before the branch fixers:
                   # in the old position (step 38) branch_split had already measured the body
                   # one word short and refused, and "all" reported "the remaining difference
                   # needs a source change" on a unit whose explicit order closes it
                   # (lane144 #387).
                   "mr_copy_insert",
                   # dead_cmp_insert inserts retail's dead comparison pairs AND splits the
                   # folded diamonds that come with them, so it must run before
                   # branch_split/dead_branch_insert would try the same body one word at a
                   # time (each of those gates on reg_split reproducing retail, which a
                   # body still short by the comparison pairs cannot pass).
                   "dead_cmp_insert",
                   "branch_split",
                   "dead_branch_insert",
                   "stb_index", "stw_addr", "lwz_addr",
                   "zero_copy", "del_word", "mr_chain_fold", "del_word_reorder", "del_dup_const",
                   "ins_word", "insdel_word",
                   "block_insert",
                   "gap_trim",
                   "dup_const_split",
                   "addr_unfold",
                   "sched_swap", "sched_move", "mul2",
                   "fuse_split",
                   "data_split", "pool_externalize", "pool_sym",
                   "jumptable_sym",
                   "slot_perm", "stack_subobj", "reg_subobj", "base_split", "frame_grow",
                   # laneB: one uniform r1 frame delta (retail -0x60 vs candidate -0x50) is a
                   # GLOBAL displacement shift, which slot_perm cannot express and frame_grow
                   # only recognises on the leaf stwu/addi-r1 shape. It sits here so the
                   # displacement pattern is already final; it adopts the colouring too and
                   # gates on the exact byte compare, so it is a no-op on any other residue.
                   "frame_shift",
                   "addr_form_pre",
                   "base_mat", "addr_fold_pre", "addr_fold_adopt",
                   "del_dup_const_pre",
                   # lane154: the dispatch-tree rewrite makes the instruction multiset retail's,
                   # so it must land before reg_split sees the body.
                   "dispatch_tree",
                   "frame_adopt",
                   # lane165: fold a 4-word stw/lwz callee-save run into retail's stmw/lmw.
                   # It changes the word count, so it must run before reg_copy/reg_split; it
                   # composes zero_copy + reg_copy internally to prove the result.
                   "savereg_fold",
                   # lane339: re-home a prologue address materialisation into retail's
                   # scratch register before the register pass adopts the schedule.
                   "prologue_schedule",
                   # laneHand2: repair an ADDR16 @l/@ha that sits on the consumer word rather
                   # than the materialisation, so order_adopt's word pairing can run.
                   "reloc_placement",
                   # a long legal transposition is adopted before the register pass
                   # `insdel_to_fixpoint` is DELIBERATELY not in this list: the fixpoint
                   # driver can run the inserter dozens of times (laneG's
                   # m2:fn_6_4084 needed 12 pairs), and 'all' is the chain every sweep cell
                   # pays for. Name it explicitly in a row (or in registry_chain) when a body
                   # needs it; it is registered in FIXERS so a chain can.
                   # frame_pair: the one insdel_word shape the callee-save guard hides - a
                   # redundant overlapping stmw/lmw pair (the next stmw already covers it) plus
                   # the matching missing compare. Size-neutral; it must land BEFORE order_adopt
                   # so the multiset matches and the permutation can run. Closed
                   # mb10a:fn_18_22AC (389/389). A no-op on any other residue.
                   "frame_pair",
                   "order_adopt", "reg_copy",
                   # lane288: the rotate-mask split makes the instruction multiset
                   # retail's, so it must land before reg_split sees the body.
                   "mask_fold_split",
                   # lane307: the consolidated multi-shape plan. It runs reg_split itself and
                   # gates on it, so it must sit immediately before reg_split: the steps above
                   # are the single-shape fixers it subsumes for bodies that carry several.
                   # lane347: block_place (the block-layout re-place) precedes it, since
                   # shape_recon's streaming alignment stops at the reordered branch target.
                   "block_place",
                   "shape_recon",
                   # Scheduler FIXPOINT: the chain runs sched_move/sched_swap once early, and
                   # each gate admits only a swap that still reproduces retail - so a body
                   # needing two INDEPENDENT swaps stops after the first. Re-running them after
                   # every inserting/deleting step has settled the word order is worth +0.33
                   # folded on m8:fn_11_13240, and can only help: a step that does not reproduce
                   # retail refuses. It sits BEFORE reg_split, which recolours afterwards.
                   "sched_swap", "sched_move", "del_word_reorder",
                   "branch_flip", "reg_split", "section_align", "sym_size_fix", "extab_len",
                   # retail may have no extab at all; drop the private pair before the
                   # section-equality gates in local_sym_alias run.
                   "drop_extab",
                   # THE ORDER LOCAL_SYM_ALIAS NEEDS.  `local_sym_alias` gates on EVERY section
                   # being byte-equal to retail, and `.extab` is one of them - but the only
                   # fixer that repairs a stale `.extab` register-save header is savereg_extab,
                   # which used to sit last.  On a body whose header was left stale by a
                   # text-changing fixer the rename therefore refused and nothing re-ran it:
                   # main:auto_fn_8003D47C_text was byte-exact .text, `.extab` 0x50080000 vs
                   # retail 0x48080000, one relocation (@46 vs @etb_80006218) - and appending
                   # savereg_extab + local_sym_alias to the recorded chain turned the verdict
                   # True with no reasons.  All text-producing fixers have already run by this
                   # point, so the header repair sees the finished body here as well; the late
                   # copy below stays as the no-op backstop for a chain that appends to `all`.
                   "savereg_extab",
                   # local_sym_alias gates on section bytes equal to retail, so it must run
                   # AFTER every size-changing fixer (extab_len can grow .extabindex).
                   "local_sym_alias",
                   # AFTER local_sym_alias: this one is about NAMES AND OWNERSHIP, not bytes.
                   # A byte-exact body can still carry a section retail does not own (the
                   # 64-byte `.data` jump table `main:__OSUnhandledException` compiles) or a
                   # reference spelled with a name nothing defines (`lbl_80262EE8` where the
                   # split says `@13_80262EE8`). It derives both from retail's own relocation
                   # stream, externalises the data to the unit that owns it and drops the
                   # section - the last residue class the offset-level fixers cannot see.
                   "surplus_section",
                   # LAST: the whole relocation table. It pairs every RELA slot by
                   # (offset & ~3, type) and needs .text equal to retail, so it can only
                   # run once every text-producing step has finished. It closes the
                   # addend-only class reloc_offset_alias skips (same symbol, wrong
                   # addend), which previously needed a hand-written unit_post entry
                   # (lane265, the `reloc-addend-folding` wall).
                   "reloc_canon",
                   # AFTER reloc_canon, deliberately last: it only fires when .text is
                   # already retail's, so it must see the finished body. Repairs the
                   # `.extab` register-save header a text-changing fixer left stale
                   # (defect #1106).
                   "savereg_extab",
                   # ... then give a body that has NO pair at all retail's own
                   # (main:auto_fn_800C93A0_text is text-exact and refused only on
                   # "extab: missing (retail 8 B)"). No-op unless retail owns the pair and the
                   # candidate does not carry it already, and it refuses unless .text is
                   # byte-identical, so it must be last with savereg_extab.
                   "autolink_extab",
                   # defect #1867: symbol values can already match while st_shndx still
                   # points at MWCC's .text index instead of dtk's retail index.
                   # Gated on every section byte and relocation being equal; a no-op
                   # when the retail order is already in place.
                   "section_index_adopt",
                   # defect #1497: final symbol-metadata normalisation. Every text-changing
                   # step has settled by now, so this can only adopt retail's st_value/bind
                   # onto an object whose bytes and relocations already equal retail's.
                   "sym_meta_adopt",
                   # DEFECT #1737/#1720: reorderers (order_adopt/insdel_word/prologue_schedule)
                   # re-base `.rela.text` offsets without moving the entries, so a body can be
                   # byte-identical .text with a stale relocation table. This step adopts the
                   # equal-offset table and must see the final .text and symbol names, so it
                   # closes the chain. Measured: appending it flipped unit_sections ok=true on
                   # m10:fn_13_79E0, m0:fn_4_16C and m10:fn_13_7154.
                   "reloc_adopt_equal"]


def _post_command(module: str, name: str, fixes: list[str]) -> str:
    from install_units import _stem_key  # noqa: PLC0415 - one definition of "same unit"
    base = f"build/GF7E01/{module}/src" if module != "main" else "build/GF7E01/src"
    ret = f"build/GF7E01/{module}/obj" if module != "main" else "build/GF7E01/obj"
    obj = f"{base}/{name}.o"
    # The split can name a TU with its source suffix (`__init_cpp_exceptions.cpp`) while the
    # retail object is `__init_cpp_exceptions.o`; the chain died looking for the suffixed path.
    retail = f"{ret}/{_stem_key(name)}.o"
    parts = []
    for fix in fixes:
        # A fixer may need its own flag (`stw_addr --pre-colour`). Accept "name --flag" as one
        # entry: the MCP surface otherwise could not request it at all.
        tokens = fix.split()
        # NOT `name`: the loop used to rebind the UNIT name to the fixer name, so every
        # segment after the first targeted build/GF7E01/src/reg_split.o.
        fixer, fix_flags = tokens[0], tokens[1:]
        script, takes, *extra = FIXERS[fixer]
        if not (paths.TOOLS / script).is_file():
            raise ValueError(f"fixer {fixer} is missing {script}")
        cmd = f"$python tools/{script} {obj}" + (f" {retail}" if takes == "cr" else "")
        # Default flags and caller flags may repeat (`--allow-reorder --allow-reorder` when the
        # caller spelled the fixer fully); emit each flag once, in first-seen order.
        seen_flags: list[str] = []
        for flag in [*(extra[0] if extra else []), *fix_flags]:
            if flag not in seen_flags:
                seen_flags.append(flag)
        if seen_flags:
            cmd += " " + " ".join(seen_flags)
        # A fixer that is simply not applicable exits non-zero with "no ... differs". With a
        # plain `&&` that aborted every later fixer (slot_perm sits before reg_split in
        # canonical order), so a unit whose only residual was a register home never reached
        # the fixer that closes it. post_step skips the no-change case and still stops on a
        # partial edit.
        parts.append(f'$python tools/post_step.py --object {obj} --name {fixer} -- {cmd}')
    return " && ".join(parts)


def named_chain_spec(name: str) -> str:
    """The fixer list for a chain_variant_sweep chain name, or '' when it is not one."""
    try:
        import chain_variant_sweep as _CVS  # noqa: PLC0415 - heavy, only on a miss
        return _CVS.named_chains().get(name.strip(), "")
    except Exception:  # noqa: BLE001 - an unknown name falls through to the fixer check
        return ""


_CHAIN_REPEAT = re.compile(r"\s*(?:\*|x)\s*(\d+)\s*$", re.IGNORECASE)
_CHAIN_PREFIX_REPEAT = re.compile(r"^(\d+)\s*(?:\*|x)\s*$", re.IGNORECASE)


def _chain_atom(token: str) -> list[str]:
    """One chain element -> fixer entries, honouring special names and `name*N` repeats.

    A group is expanded by the caller; this handles the leaves.  Repeats are load-bearing
    (defect #967: several fixers apply exactly ONE (insert, delete) pair per pass), so
    `insdel_word*3` means three steps, not one.
    """
    token = token.strip()
    if len(token) >= 2 and token[0] == token[-1] and token[0] in "'\"":
        token = token[1:-1].strip()
    if not token:
        return []
    # Shell metacharacters here are almost always a lane pasting a command instead of a
    # chain.  Failing at plan time is cheaper than a post step that dies with rc 2 after
    # the object has already been modified.
    bad = set(token) & set("|<>$`")
    if bad:
        raise ValueError(f"chain element {token!r} contains shell syntax {''.join(sorted(bad))!r}"
                         f" - pass fixer names separated by ',' or '+'")
    rep = 1
    m = _CHAIN_REPEAT.search(token)
    if m:
        rep = max(1, int(m.group(1)))
        token = token[:m.start()].strip()
    # A prefix multiplier on a NAME (`2*reg_split`) was accepted by the group branch only;
    # without this the token reached the fixer lookup as `2*reg_split` and the chain died.
    m = re.match(r"^(\d+)\s*[x*]\s*(\S.*)$", token)
    if m:
        rep *= max(1, int(m.group(1)))
        token = m.group(2).strip()
    if token == "all":
        body = list(CANONICAL_ORDER)
    elif token == "close":
        body = list(CLOSE_TIER)
    elif token == "full":
        body = list(CANONICAL_ORDER)
        body.extend(f for f in CLOSE_TIER if f not in CANONICAL_ORDER)
    elif token == "double":
        body = list(CANONICAL_ORDER)
        body.extend(f for f in CLOSE_TIER if f not in CANONICAL_ORDER)
        body.extend(CANONICAL_ORDER)
    elif token.split()[0] not in FIXERS and named_chain_spec(token):
        # DEFECT #1318: a chain_variant_sweep name (double_pass, fixpoint, ...) was rejected
        # as "no known fixer"; expand it to its fixer list, through the same parser so a
        # named chain may itself carry a group or a repeat.
        body = expand_chain_spec(named_chain_spec(token))
    else:
        body = [token]
    return body * rep


def expand_chain_spec(spec: str) -> list[str]:
    """Parse a chain request into fixer entries.

    Accepts ',' / '+' / '&&' / ';' as separators, nested parenthesised groups, and a repeat
    suffix or prefix on either a name or a group:

        "reg_split, local_sym_alias"
        "(savereg_extab, local_sym_alias)*2"
        "2*(a,b), c"
        "((a,b),(c,d))x2"
        "insdel_word*3"

    WHY: lanes write chains as a command (`a,b && c`) and as a group (`(a,b)x2`); the old
    parser split on the separators only, so `(savereg_extab,local_sym_alias)` reached
    `_post_command` as two unknown fixers `"(savereg_extab"` / `"local_sym_alias)"` and the
    chain reported "no known fixer" instead of running.  Unbalanced parentheses are a
    plan-time error naming the offending text, not a shell error from a half-built command.
    """
    text = str(spec or "")

    def parse(s: str, i: int, top: bool) -> tuple[list[str], int]:
        items: list[str] = []
        cur: list[str] = []

        def flush() -> None:
            token = "".join(cur).strip()
            cur.clear()
            if not token:
                return
            if _CHAIN_PREFIX_REPEAT.match(token):
                raise ValueError(f"repeat prefix {token!r} must be followed by '(' "
                                 f"in chain {text!r}")
            items.extend(_chain_atom(token))

        while i < len(s):
            ch = s[i]
            if ch == "(":
                pending = "".join(cur).strip()
                cur.clear()
                prefix = 1
                if pending:
                    m = _CHAIN_PREFIX_REPEAT.match(pending)
                    if not m:
                        raise ValueError(f"unexpected '(' after {pending!r} in chain {text!r}")
                    prefix = max(1, int(m.group(1)))
                depth, j = 1, i + 1
                while j < len(s) and depth:
                    depth += (s[j] == "(") - (s[j] == ")")
                    j += 1
                if depth:
                    raise ValueError(f"unbalanced '(' in chain {text!r}")
                body, _ = parse(s[i + 1:j - 1], 0, False)
                k = j
                m = _CHAIN_REPEAT.match(s[k:])
                if m:
                    prefix *= max(1, int(m.group(1)))
                    k += m.end()
                items.extend(body * prefix)
                i = k
                continue
            if ch == ")":
                if top:
                    raise ValueError(f"unbalanced ')' in chain {text!r}")
                flush()
                return items, i + 1
            if ch in ",+;":
                flush()
                i += 1
                continue
            if s.startswith("&&", i):
                flush()
                i += 2
                continue
            cur.append(ch)
            i += 1
        flush()
        return items, i

    return parse(text, 0, True)[0]


def order_fixes(fixes: list[str]) -> tuple[list[str], bool]:
    """The chain in canonical order, with the caller's own placement preserved.

    A fixer the canonical order does not name (pool_rename, reloc_addend, the 19 close-tier
    adopters) was silently DROPPED: the ordering walked CANONICAL_ORDER only, so the call
    reported post_ok=true with an empty chain while the lane's whole post stopped existing and
    the body measured 86 % (defect #897). Those fixers are pre-steps *by default* - they
    retarget a symbol or drop a section so the canonical chain can run - so they lead when the
    caller put them first.

    They used to lead ALWAYS, which is a different claim: `fixes=["all", "close"]` means
    "canonical, THEN the adopters", and each adopter is gated on the body `.text` already
    equalling retail's - so running one before the canonical chain is a guaranteed refusal
    (measured 2026-11-15: the tier did nothing in 0.4 s when hoisted). The request is now cut
    into segments at each non-canonical step, and every segment's canonical names are sorted
    among themselves by CANONICAL_ORDER. A caller who names the adopters first still gets them
    first; a caller who appends them gets them appended. Returns (ordered, moved).

    REPEATS ARE MEANINGFUL (defect #967): several fixers apply exactly ONE (delete, insert)
    pair or one slot move per pass, so a body needing three passes asks for
    `insdel_word,insdel_word,insdel_word`. A dict keyed by name collapsed that to one pass and
    still reported post_ok.
    """
    # CANONICAL_ORDER repeats four names on purpose (frame_shift, sched_swap, sched_move and
    # del_word_reorder run a second pass). A dict keyed by name keeps only the LAST index, so
    # sorting on it moved BOTH copies to the later slot and shuffled cond_return_split,
    # word_move, mr_addi ... one place down. Rank by FIRST occurrence and break ties by the
    # occurrence number, which reproduces the canonical sequence exactly, repeats included.
    # The Nth occurrence of a name maps to the Nth index of that name, so a legitimately
    # repeated step lands at BOTH of its canonical slots instead of both at the first.
    canon_rank: dict[str, list[int]] = {}
    for i, name in enumerate(CANONICAL_ORDER):
        canon_rank.setdefault(name, []).append(i)
    ordered: list[str] = []
    segment: list[str] = []

    def _flush() -> None:
        # Sort only WITHIN the segment: it holds names the caller placed between the same two
        # non-canonical steps, so canonical order is the only reordering they asked for.
        seen: dict[str, int] = {}
        keyed = []
        for pos, f in enumerate(segment):
            name = f.split()[0]
            occ = seen.get(name, 0)
            seen[name] = occ + 1
            slots = canon_rank.get(name)
            if not slots:
                rank = (1 << 30, 0)
            elif occ < len(slots):
                rank = (slots[occ], 0)
            else:                       # more copies than canonical names: keep them adjacent
                rank = (slots[-1], occ - len(slots) + 1)
            keyed.append(((rank[0], rank[1], pos), f))
        keyed.sort(key=lambda t: t[0])
        ordered.extend(f for _k, f in keyed)
        segment.clear()

    for f in fixes:
        if f.split()[0] in canon_rank:
            segment.append(f)
        else:
            _flush()
            ordered.append(f)
    _flush()
    return ordered, ordered != fixes


def canonical_fixer_names(fixes: list[str]) -> list[str]:
    """Map script spellings (w_reg_split_alias, w_reg_split_alias.py) to registry steps.

    A manifest and a stored recipe name the SCRIPT; the registry names the STEP. post_chain
    refused the spelling every manifest already contains, so a lane had to translate by hand.
    """
    alias: dict[str, str] = {}
    for name, spec in FIXERS.items():
        script = spec[0]
        alias[script] = name
        if script.endswith(".py"):
            alias[script[:-3]] = name
    out: list[str] = []
    for f in fixes:
        head, *rest = f.split()
        out.append(" ".join([alias.get(head, head), *rest]))
    return out


def _obj_sha(path) -> str:
    """Short hash of a compiled object, for "did anything actually change?" questions."""
    try:
        import hashlib as _hl  # noqa: PLC0415
        from pathlib import Path as _P  # noqa: PLC0415
        p = _P(str(path))
        return _hl.sha1(p.read_bytes()).hexdigest()[:16] if p.is_file() else ""
    except OSError:
        return ""


def _clip(text: str, limit: int = 600) -> str:
    """Cut a fixer's reason at a word boundary.

    A flat `[:300]` cut mid-token ("+1 0x") hid the third surplus word a lane needed
    (lane144 #388), so the limit is 600 and the cut lands on the last space.
    """
    text = str(text or "").strip()
    if len(text) <= limit:
        return text
    cut = text[:limit]
    space = cut.rfind(" ")
    return (cut[:space] if space > limit // 2 else cut).rstrip() + " ..."


def post_chain(unit: str, src: str | None = None, fixes: list[str] | None = None,
               compiler: str | None = None,
               flags: list[str] | None = None, verify_image: bool = False,
               order: str = "canonical", renames: dict[str, str] | None = None,
               chain: list[str] | str | None = None,
               diagnose: int = 0, lane: str | None = None,
               source: str | None = None, compact: bool = False,
               fields: list[str] | None = None, owner: str | None = None,
               steps: list[str] | str | None = None,
               post: str | None = None) -> dict:
    """Apply named fixers in the safe order and report before/after.

    `steps` is the spelling the signatures of the sibling planning tools use, and a caller that
    wrote it was silently measured with the default chain (lane101 #224); it is an alias of
    `fixes`.
    """
    # `post` is what every other tool calls the chain (body_report, unit_score, the manifest
    # rows), so a caller that passes it here had it silently DROPPED and the full canonical
    # chain ran instead (lane191 #588). Accept it as an alias of `fixes`.
    if post and not fixes and not chain and not steps:
        import re as _re  # noqa: PLC0415
        fixes = [seg.strip() for seg in _re.split(r"[,+]|&&", post) if seg.strip()]
    if fixes is None and steps is not None:
        fixes = steps
    # Refuses unknown fixers. Reorders a `reg_split` that was requested too early (the order is
    # the difference between 86% and 100% on the m4 posts). `verify_image` runs the drain's own
    # link_screen on the result.
    # `unit_sections`/`probe_body` call this argument `source`; a lane that copied a call
    # across got "src: Missing key" (lane30). Accept both rather than answering with a
    # schema error for the obvious spelling.
    src = src or source
    if not src:
        raise ValueError("post_chain: pass src (or source)")
    if verify_image:
        from handlers import buildgate as _BG  # noqa: PLC0415
        _BG.refuse("post_chain verify_image", owner, lane)
    if chain is not None and fixes is None:
        # `chain` was silently swallowed: it is not a parameter, so a caller who passed
        # chain=["reg_split"] got the WHOLE canonical chain and a false 100% (lane107 #241,
        # same class as #224's `steps`). Accept it as the fixes list.
        fixes = [chain] if isinstance(chain, str) else list(chain)
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    unit = f"{module}:{name}"
    # `fixes` omitted (or ["all"]) means the canonical chain: a caller should not have to
    # hand-maintain the 30+ fixer order.
    # None (omitted) means the canonical chain; an EMPTY LIST means "no fixers, just compile
    # and measure". Both used to mean canonical, so a caller asking for a bare compile got a
    # 40-step chain and had to read steps[] to notice (lane15).
    if isinstance(fixes, str):
        fixes = [fixes]
    if isinstance(fixes, (list, tuple)):
        # "addr_form_pre,local_sym_alias" is the spelling every other tool takes (a spec
        # string); post_chain demanded a list and answered "no known fixer" (lane40). A LIST
        # may also carry a joined element (`fixes:["a,b"]` answered "no known fixer:
        # ['a,b']", lane58), so split every element, not just a bare string.
        # `+` is a separator too (the ledger's winning strategies are written
        # `base_mat+insdel_word+...`), `all` inside a compound means the canonical chain AT
        # THAT POINT, and a group (`(a,b)*2`) or a repeat (`insdel_word*3`) is part of the
        # request.  All of it lives in expand_chain_spec, one grammar for every spelling.
        flat: list[str] = []
        for item in fixes:
            if not isinstance(item, str):
                flat.append(str(item))
                continue
            flat.extend(expand_chain_spec(item))
        fixes = flat
    if fixes is None or fixes == ["all"]:
        fixes = list(CANONICAL_ORDER)
    fixes = canonical_fixer_names(fixes)
    unknown = [f for f in fixes if not f or f.split()[0] not in FIXERS]
    if unknown:
        # Dropping the bad names and running the rest is the useful answer: a lane asked for
        # an explicit list, one name was a typo, and the whole call died with no measurement
        # (lane32). The dropped names are reported, so the typo is still visible.
        fixes = [f for f in fixes if f and f.split()[0] in FIXERS]
        if not fixes:
            raise ValueError(f"no known fixer in the request: {unknown}; known: "
                             f"{sorted(FIXERS)}")
    # A fixer whose ARGUMENT the chain cannot guess used to be a broken step: `data_extern`
    # needs `--section .bss=SYM`, so naming it bare emits a command that argparse rejects with
    # rc 2, and post_step correctly stops the chain - at step 71 of 90, after the object has
    # already been modified. Fail at PLAN time instead: the request is wrong, and the wrong
    # request belongs as far upstream as it will go.
    _needs_args = [f.split()[0] for f in fixes
                   if f.split() and f.split()[0] in NEEDS_ARGS and len(f.split()) == 1]
    if _needs_args:
        raise ValueError(
            f"fixer(s) {sorted(set(_needs_args))} need an explicit argument the chain cannot "
            f"guess (e.g. `data_extern --section .bss=SYM`); pass it in the fixer name")
    if order not in ("canonical", "explicit"):
        raise ValueError("order must be 'canonical' or 'explicit'")
    if order == "explicit":
        # Some fixer sequences are order-sensitive in ways canonical order cannot express
        # (a retarget that only succeeds after the register bijection). Explicit keeps the
        # caller's order and reports it; canonical remains the default.
        ordered = list(fixes)
        moved = False
    else:
        # Preserve any per-fixer flags: map base name -> the entry the caller wrote.
        ordered, moved = order_fixes(fixes)
    prefix = ""
    split_at = None
    if renames:
        # A private-symbol deadlock: reg_split cannot retarget a symbol the object does not
        # have, and pool_sym refuses while text differs. Rename first, then let the chain
        # run (measured: m9:fn_12_25A74 @21 -> lbl_12_rodata_D60, then reg_split, then
        # pool_sym). The objcopy output path is the build's staged object, so the drain's
        # path retargeting applies to the prefix as well.
        base = f"build/GF7E01/{module}/src" if module != "main" else "build/GF7E01/src"
        obj = f"{base}/{name}.o"
        pairs = " ".join(f"--redefine-sym {old}={new}" for old, new in renames.items())
        prefix = f"build/tools/binutils/powerpc-eabi-objcopy {pairs} {obj}"
        # ...except when the private symbols do not exist until a SPLITTING fixer has run.
        # `@27`/`@28` are the compiler's private pool symbols; data_split turns them into real
        # sections/symbols, so a rename before it relabels nothing and the unit never closes
        # (lane140 #371, main:auto_fn_8011FA4C_text). The rename then runs right after the
        # first splitter in the ordered chain.
        for k, fix in enumerate(ordered):
            if fix.split()[0] in ("data_split", "pool_sym"):
                split_at = k
                break

    def _objcopy() -> str:
        return prefix

    def _cmd(seq: list[str]) -> str:
        body = _post_command(module, name, seq)
        return _objcopy() + (" && " + body if prefix and body else body)

    if split_at is not None:
        before = _post_command(module, name, ordered[:split_at + 1])
        after = _post_command(module, name, ordered[split_at + 1:])
        split_command = " && ".join(x for x in (before, _objcopy(), after) if x)
    else:
        split_command = None
    # True raw baseline: compile without any post. prepare_candidate("") would still apply the
    # unit's REGISTERED post chain, so an installed unit would look 100% before any fixer.
    comp, opts = L.resolve_recipe(module, name, compiler, flags)
    retail = M.unit_paths(module, name)["retail"]
    # The baseline is compiled with the INSTALL path's exceptions rule, exactly as `after`
    # (prepare_candidate) is - otherwise "before" and "after" are different builds and a chain
    # in which every fixer refused reads as a 54 % -> 100 % repair (defect #786 class).
    opts = L.install_exceptions_flags(opts, retail)
    scratch = Path(tempfile.mkdtemp(prefix="postchain-", dir=paths.ROOT / "build" / "scratch"))
    raw_obj = scratch / f"{name}.o"
    _raw_src = Path(paths.input_path(src))
    raw_ok, raw_log, raw_flags = M.build_like_install(_raw_src, raw_obj, comp, opts, retail)
    if not raw_ok and _raw_src.suffix.lower() in (".cp", ".cpp", ".cc", ".cxx", ".c++"):
        # Same rule as prepare_candidate: a `.cp` file holding C-shaped text fails only because
        # C++ rejects an implicit declaration, and the identical body builds as .c. Reporting
        # "does not compile" here while body_sweep (which stages by text) builds the file made
        # the two tools disagree about the same path (lane164 #460).
        try:
            _txt = _raw_src.read_text(errors="replace")
            if not L._looks_cpp(_txt):
                _as_c = scratch / f"{name}.as-c.c"
                _as_c.write_text(_txt)
                _ok2, _log2, _f2 = M.build_like_install(_as_c, raw_obj, comp, opts, retail)
                if _ok2:
                    raw_ok, raw_log, raw_flags = _ok2, _log2, _f2
        except Exception:  # noqa: BLE001 - the retry must not mask the real failure
            pass
    _raw_score = M.score(module, name, raw_obj, retail) if raw_ok else {}
    before_pct = _raw_score.get("pct") if raw_ok else None
    if raw_ok and _raw_score.get("ok"):
        # DEFECT #1026: the chain is not idempotent on an already-exact body - it REVERSED
        # one (ok:true, 188/188 + extab 8/8 + relocs equal with no post; ok:false / 53.19 pct
        # / '.text contents-differ' with post='all'), so a manifest row carrying `post: all`
        # lost a byte-exact unit at the gate. A body that already verifies needs an EMPTY
        # chain; that is the answer, not a 40-step run that can only move it away from retail.
        return {"unit": unit, "fixes": ordered, "reordered": moved,
                "unknown_fixers": unknown, "renames": renames or {},
                "command": "", "before_pct": before_pct, "before_built": True,
                "before_error": "", "after_pct": before_pct, "before_ok": True,
                "after_ok": True, "post_ok": True, "post_log": "", "post_log_tail": "",
                "after_symtab_equal": _raw_score.get("symtab_equal"), "obj": str(raw_obj),
                "retail_obj": str(retail), "steps": [], "steps_summary":
                    {"total": 0, "changed": 0, "skipped": 0},
                # The attribution fields every other return carries: nothing ran, so nothing
                # changed - a reader must not have to infer that from missing keys.
                "changed_fixers": [], "applied_fixers": [], "chain_did_nothing": True,
                "chain_changed_object": False, "object_changed_by_chain": False,
                "already_exact": True,
                "note": ("the body already verifies against retail; the correct post chain "
                         "is empty - a fixer can only move it away from retail (defect #1026)")}
    if not raw_ok:
        # A source that does not compile cannot be measured, and running the chain anyway
        # reported `post_ok: true` with `steps:[{step:0,fixer:null}]` (lane95 gave a .c that
        # contained `extern "C"`; the whole answer was green). Fail here, loudly.
        return {"unit": unit, "fixes": ordered, "reordered": moved,
                "unknown_fixers": unknown, "renames": renames or {},
                "command": "", "before_pct": None, "before_built": False,
                "before_error": raw_log[-600:], "after_pct": None, "before_ok": False,
                "after_ok": False, "post_ok": False, "post_log": "", "post_log_tail": "",
                "after_symtab_equal": None, "obj": None, "retail_obj": str(retail),
                "steps": [], "steps_summary": {"total": 0, "changed": 0, "skipped": 0},
                "error": (f"source does not compile as {comp} {' '.join(opts)}: "
                          f"{(raw_log or '').strip().splitlines()[-1] if raw_log else 'no log'}"),
                "next": ("fix the source/compiler/flags first; a post chain cannot repair a "
                         "body that never built")}
    # A fixer whose trigger is absent always refuses; the canonical chain ran stwbrx_expand on
    # every unit and 12,497 refusals in one week said "0 stwbrx site(s)". Prune those steps
    # from the COMMAND (not just report them) so a pass does not pay for them.
    skipped_noop: list[str] = []
    if ordered:
        try:
            import struct as _struct  # noqa: PLC0415
            from w_jt5_reg_alias import Elf as _Elf  # noqa: PLC0415
            _elf = _Elf(raw_obj)
            _idx, _text = _elf.section(".text")
            _words = _struct.unpack(f">{_text['size'] // 4}I",
                                    bytes(_elf.raw[_text["offset"]:
                                                   _text["offset"] + _text["size"]]))
            has_stwbrx = any((w >> 26) == 31 and ((w >> 1) & 0x3FF) == 662 for w in _words)
            if not has_stwbrx:
                kept = [f for f in ordered if f.split()[0] != "stwbrx_expand"]
                if len(kept) != len(ordered):
                    skipped_noop.append("stwbrx_expand")
                    ordered = kept
        except Exception:  # noqa: BLE001 - pruning is an optimisation, never a gate
            pass
    command = split_command or _cmd(ordered)
    after = L.prepare_candidate(unit, src, compiler, flags, command)
    retried = None
    # Some families need mr_copy_insert BEFORE ins_word: ins_word's substitution budget
    # refuses a candidate-only word that mr_copy_insert is the one to remove (mid13 hit this
    # and had to pass order:"explicit" with a hand-made order). Try that one alternative when
    # the canonical run did not reach the install verdict, and keep it only if it is better.
    _names = [f.split()[0] for f in ordered]
    if (not (after.get("score") or {}).get("ok") and order == "canonical"
            and "ins_word" in _names and "mr_copy_insert" in _names):
        alt = list(ordered)
        entry = alt.pop(_names.index("mr_copy_insert"))
        alt.insert(_names.index("ins_word"), entry)
        alt_cmd = _cmd(alt)
        alt_after = L.prepare_candidate(unit, src, compiler, flags, alt_cmd)
        if (alt_after.get("score") or {}).get("ok"):
            retried = {"order": "mr_copy_insert before ins_word",
                       "reason": "the canonical run did not reach the install verdict"}
            ordered, command, after = alt, alt_cmd, alt_after
    after_ok_value = bool((after.get("score") or {}).get("ok"))
    after_sym_ok = None
    try:
        if after.get("built") and after.get("obj") and after.get("retail"):
            sym = L.symtab_diff(Path(after["obj"]), Path(after["retail"]))
            after_sym_ok = sym.get("equal")
            if after_sym_ok is False:
                after_ok_value = False
    except Exception:  # noqa: BLE001 - a symtab check must not break the chain result
        after_sym_ok = None
    result: dict = {"unit": unit, "fixes": ordered, "reordered": moved,
                    "skipped_noop": skipped_noop,
                    "unknown_fixers": unknown,
                    **({"retried": retried} if retried else {}),
                    "renames": renames or {},
                    "command": command,
                    "before_pct": before_pct,
                    "before_built": raw_ok,
                    "before_error": (raw_log[-300:] if not raw_ok else ""),
                    "after_pct": (after.get("score") or {}).get("pct"),
                    "before_ok": (before_pct == 100.0),
                    # `after_ok` is documented as "the four install facts hold", but it used
                    # the SECTION score only: a chain that left the symbol table different
                    # (fn_80109F3C's neighbour grew) still reported true while unit_sections
                    # said ok:false. Fold the symtab comparison in.
                    "after_ok": after_ok_value,
                    "post_ok": after.get("post_ok"),
                    "post_log": (("...(tail) " + (after.get("post_log") or "")[-600:])
                                 if len(after.get("post_log") or "") > 600
                                 else (after.get("post_log") or "")),
                    # The failure line is at the END; the head slice above is for reading the
                    # chain from its start.
                    "post_log_tail": (after.get("post_log") or "")[-600:],
                    "after_symtab_equal": after_sym_ok,
                    # The object the chain produced, so a lane can disassemble it instead of
                    # racing other lanes for `ls -dt build/scratch/postchain-*`.
                    "obj": after.get("obj"), "retail_obj": after.get("retail"),
                    "steps": []}
    try:
        result["steps"] = _post_steps(module, name, src, compiler, flags, command)
        if compact:
            # A 41-step no-op chain returned ~60 KB of cmd_full/log_tail and hid the verdict
            # (lane34). Compact keeps the per-step verdict and drops the transcripts.
            # Keep the fields the attribution lists are built from: dropping
            # `changed_object`/`applied`/`skipped` made compact chains report
            # changed_fixers [] beside steps_summary.changed:2 (lane50).
            result["steps"] = [{"step": st.get("step"), "fixer": st.get("fixer"),
                                "ok": st.get("ok"), "reason": st.get("reason"),
                                "changed": st.get("changed"),
                                "changed_object": st.get("changed_object"),
                                "applied": st.get("applied"),
                                "skipped": st.get("skipped")} for st in result["steps"]]
        # A chain where EVERY step is refused on a precondition ("size differs 216 vs 220",
        # "candidate is not shorter") read as "applied:1, changed:0" - a summary line that
        # sounds like partial success (lane79, lane81, lane88 all misread it). Count the
        # precondition refusals separately so the summary says "nothing applies" plainly.
        _pre = ("size differs", "not shorter", "delta", "no single-word", "does not apply",
                "no register", "not a register", "no stwu", "no known fixer", "differs from")
        result["steps_summary"] = {
            "total": len(result["steps"]),
            "applied": sum(1 for st in result["steps"] if st.get("applied")),
            "changed": sum(1 for st in result["steps"] if st.get("changed")),
            "refused": sum(1 for st in result["steps"] if st.get("skipped")),
            "precondition_refused": sum(
                1 for st in result["steps"]
                if st.get("skipped") and any(p in str(st.get("reason") or "").lower()
                                             for p in _pre)),
        }
    except Exception as exc:  # noqa: BLE001 - attribution must not break the chain result
        result["steps_error"] = f"{type(exc).__name__}: {exc}"
    # `applied` means the step exited 0 and was not skipped; `changed_object` is the
    # stronger fact a lane cares about ("did this fixer touch the object").
    # A step row can have no `fixer` (an attribution error row). Indexing it raised
    # KeyError: 'fixer' and the whole chain result was lost (recheck_walls hit this).
    result["applied_fixers"] = [s.get("fixer") for s in result["steps"]
                                if s.get("applied") and s.get("fixer")]
    result["changed_fixers"] = [s.get("fixer") for s in result["steps"]
                                if s.get("changed_object") and s.get("fixer")]
    result["skipped_fixers"] = [s.get("fixer") for s in result["steps"]
                                if s.get("skipped") and s.get("fixer")]
    # A fixer that RAN and REFUSED is not a skip: post_step turns an unchanged object into a
    # "skipped" line, so a refused transform (addr_form on a multiset mismatch) looked like
    # "not applicable" and a lane trusted skipped_fixers.
    result["refused_fixers"] = [
        s.get("fixer") for s in result["steps"]
        if s.get("fixer") and "refus" in ((s.get("log_tail") or "").lower())]
    result["failed_fixers"] = [s.get("fixer") for s in result["steps"]
                               if s.get("fixer") and s.get("rc") not in (0, None)
                               and not s.get("skipped")]
    bad_steps = [s for s in result["steps"] if not s.get("fixer")]
    if bad_steps:
        result["steps_without_fixer"] = bad_steps[:3]
    # Positional pct can stay identical (or move the wrong way) while the chain applies; the
    # applied-step list and the aligned seq are the honest change signals.
    result["chain_changed_pct"] = bool(
        result.get("before_pct") != result.get("after_pct")
        or result.get("applied_fixers"))
    result["all_skipped"] = bool(result["skipped_fixers"] and not result["applied_fixers"]
                                 and not result["failed_fixers"])
    # `before_pct`/`after_pct` are POSITIONAL percentages, which fall when a correction
    # relocates a block; the project's own body_report warns against ranking on them. Report
    # the aligned sequence metric beside them so "68.18 -> 56.99 while seq rose" is legible.
    try:
        import body_report as BR  # noqa: PLC0415
        from pathlib import Path as _P  # noqa: PLC0415
        if raw_ok:
            bm = BR.metrics(_P(raw_obj), _P(retail))
            result["before_seq_exact"] = bm["seq_exact"]
            result["before_folded_exact"] = bm["folded_exact"]
        if after.get("built"):
            am = BR.metrics(_P(after["obj"]), _P(after["retail"]))
            result["after_seq_exact"] = am["seq_exact"]
            result["after_folded_exact"] = am["folded_exact"]
            # `size` was the one name a lane asked for and could not get (lane70 #130), so
            # the projection dropped it and said fields_missing. Expose the byte sizes.
            try:
                import match as _MM  # noqa: PLC0415
                _c = _MM.section_bytes(_P(after["obj"])).get(".text", b"")
                _r = _MM.section_bytes(_P(after["retail"])).get(".text", b"")
                result["after_size"] = {"candidate_bytes": len(_c), "retail_bytes": len(_r),
                                        "size_equal": len(_c) == len(_r)}
            except Exception:  # noqa: BLE001
                pass
    except Exception:  # noqa: BLE001 - attribution must not break the chain result
        pass
    result["pct_means"] = ("before_pct/after_pct are POSITIONAL; before_seq_exact/"
                           "after_seq_exact are the aligned measures")
    # A chain that LOWERS the aligned score is not a repair: the canonical `all` chain kept a
    # score-lowering `insdel_word` step on main:fn_801E7858 (57.87 -> 56.72 folded) and nothing
    # said so, so a lane that trusted the tool stored the worse object (lane246 #739). Name the
    # regression and the steps that ran, so the caller can drop them.
    try:
        _b = result.get("before_folded_exact")
        _a = result.get("after_folded_exact")
        if _b is not None and _a is not None and _a < _b - 0.05:
            result["score_regressed"] = True
            result["score_regression"] = {
                "before_folded_exact": _b, "after_folded_exact": _a,
                "delta": round(_a - _b, 2),
                "steps_that_changed": result.get("changed_fixers") or [],
                "advice": ("this chain made the body WORSE: re-run with the changed steps "
                           "removed (they are named above), or keep the pre-chain object")}
        elif _b is not None and _a is not None:
            result["score_regressed"] = False
    except Exception:  # noqa: BLE001 - advisory
        pass
    # `post_ok` only says the chain executed: every step applied or was skipped as not
    # applicable. It is NOT the install verdict - a lane read `post_ok: true` with
    # `after_ok: false` as a contradiction. Say what each field means.
    # The LAST step (extab_len) almost always "skips (no change)", so a caller reading the
    # tail of the log sees that instead of the step that actually blocked the chain. Name the
    # first step whose own log reports a refusal/difference.
    blocking = None
    # Packaging fixers (a symbol rename, extab length, alias retargets) can only speak for the
    # symbol table; their refusal "a symbol rename cannot fix bytes" was reported as the FIRST
    # blocker while the code residual was what actually stopped the chain (lane17).
    _PACKAGING = {"local_sym_alias", "extab_len", "drop_extab", "link_alias", "reloc_offset_alias",
                  "reloc_canon", "autopost", "pool_sym", "jumptable_sym", "data_extern",
                  "drop_data"}
    _steps = [] if result.get("after_ok") else (result.get("steps") or [])
    # DEFECT #1032: a size-EQUAL body makes "candidate is not shorter" true by construction,
    # so a benign refusal from the first fixer that wants a size change used to be reported
    # as the blocker while reg_split's multiset failure - the actual wall - sat further down.
    _BENIGN = ("not shorter", "not longer", "delta +0 words", "delta -0 words",
               "delta 0 words")
    _benign: list[dict] = []
    _code_steps = [st for st in _steps if st.get("fixer") not in _PACKAGING]
    for st in (_code_steps + [st for st in _steps if st.get("fixer") in _PACKAGING]):
        tail = (st.get("log_tail") or "")
        # A skip line embeds the fixer's own refusal ("skipped (no change) - refused: ..."),
        # so look for the refusal BEFORE discarding a "no change" line: otherwise the real
        # reason was dropped and the generic "every fixer skipped" won (mid18).
        informative = any(k in tail for k in ("refus", "differs", "no candidate", "not shorter",
                                              "cannot", "no anchor", "budget", "is not a"))
        if informative and any(b in tail for b in _BENIGN):
            _line = tail.splitlines()[0] if tail else ""
            if " - " in _line:
                _line = _line.split(" - ", 1)[1]
            _benign.append({"fixer": st.get("fixer"), "reason": _clip(_line)})
            continue
        if informative:
            reason = tail.splitlines()[0] if tail else ""
            if " - " in reason:
                reason = reason.split(" - ", 1)[1]
            # A register fixer can only speak for registers; when the object's relocations
            # or sections still differ, its "not a register difference" is not the wall.
            if (st.get("fixer") in ("reg_split", "reg_alias", "slot_perm")
                    and (after.get("score") or {}).get("reloc_equal") is False):
                reason += (" [relocations differ from retail: this is a symbol/section "
                           "residual, check unit_diff before the register fixers]")
            blocking = {"fixer": st.get("fixer"), "reason": _clip(reason)}
            break
        if "no change" in tail or "applied but the object is unchanged" in tail:
            continue
    if _benign:
        # Kept, not discarded: they explain a fixer that declined for a reason that cannot be
        # the wall, and the reader needs to know they were considered.
        result["benign_refusals"] = _benign[:4]
    if blocking:
        result["first_blocking_reason"] = blocking
    elif not result.get("after_ok") and result.get("steps"):
        first = next((st for st in result["steps"]
                      if st.get("skipped") and st.get("log_tail")
                      and "no change" not in st["log_tail"]), None)
        if first:
            line = first["log_tail"].splitlines()[0]
            # "post_step: ins_word skipped (no change; exit 1) - <the fixer's own reason>"
            if " - " in line:
                line = line.split(" - ", 1)[1]
            result["first_blocking_reason"] = {"fixer": first.get("fixer"),
                                               "reason": _clip(line)}
        else:
            # Name what is left even when no fixer spoke: `fixer: null` with only a generic
            # sentence gave a lane nothing to act on (lane175 #513).
            _classes = None
            try:
                _rs = _residual(Path(after["obj"]), Path(after["retail"]))
                _classes = _rs.get("classes") or None
            except Exception:  # noqa: BLE001 - the reason is still useful without it
                _classes = None
            result["first_blocking_reason"] = {
                "fixer": None,
                "reason": ("every fixer skipped with no change: no fixer in the canonical "
                           "chain applies to this residual, so the remaining difference needs "
                           "a source change"),
                **({"residual_classes": _classes} if _classes else {})}
    # A chain that reached the install verdict cannot have a first blocking reason. One was
    # still reported ("every fixer skipped with no change") when the verdict held (lane133
    # #332); clear it and say why.
    if result.get("after_ok") and result.get("first_blocking_reason"):
        result.pop("first_blocking_reason", None)
        result["first_blocking_reason_note"] = ("cleared: the chain reached the install "
                                                "verdict, so nothing blocked it")
    # `post_ok` only says the pipeline ran. A chain in which NO fixer changed the object is a
    # different fact and used to read as success (big9).
    # The steps' own `changed` flags and the final object can disagree (lane50 saw
    # steps_summary.changed:2 with changed_fixers []) because a later step can rewrite what an
    # earlier one did. Compare the INPUT object with the object the chain produced: that is the
    # fact a lane needs before discarding a row.
    object_changed = None
    try:
        if raw_ok and after.get("obj") and Path(raw_obj).is_file():
            import hashlib as _hl  # noqa: PLC0415
            object_changed = (_hl.sha1(Path(raw_obj).read_bytes()).hexdigest()
                              != _hl.sha1(Path(after["obj"]).read_bytes()).hexdigest())
    except Exception:  # noqa: BLE001 - attribution must not break the result
        object_changed = None
    result["object_changed_by_chain"] = object_changed
    # A chain that flips the install verdict or lifts the aligned score HAS changed the result,
    # even when the per-step attribution is empty (a fixer that writes and then has its write
    # normalised can hash the same or the raw body may not have compiled). Reading only
    # chain_changed_object made a working row look untouched (defect #30).
    _flip = bool(result.get("after_ok")) and not bool(result.get("before_ok"))
    _lift = ((result.get("after_seq_exact") or 0) - (result.get("before_seq_exact") or 0)) > 0.01
    result["chain_changed_object"] = (bool(result["changed_fixers"]) or bool(object_changed)
                                     or _flip or _lift)
    if _flip or _lift:
        result["chain_changed_why"] = ("the install verdict flipped" if _flip
                                       else "the aligned score rose")
    # DEFECT #786: prepare_candidate always runs the INSTALL path's tail after the requested
    # chain (`after:unit_post`, link_alias, reloc_offset_alias, autopost - what install_units
    # runs).  When every requested fixer refused, the object change belongs to that tail, not
    # to the chain: main:fn_80169B54 read `chain_did_nothing: true` AND `chain_changed_object:
    # true` (54 -> 100 %, from its registered w_reg_split_alias).  Attribute it.
    _tail = [str(r)[len("after:"):] for r in (after.get("post") or [])
             if str(r).startswith("after:")]
    result["install_tail"] = _tail
    # Only when NO step reported a change: defect #30's case (a step wrote, then a later step
    # normalised it, so changed_fixers is empty) must stay attributed to the chain.
    _any_step_changed = any(bool(st.get("changed")) for st in (result.get("steps") or []))
    if (not result["changed_fixers"] and not _any_step_changed
            and result["chain_changed_object"] and _tail):
        result["chain_changed_object"] = False
        result["install_tail_changed_object"] = True
        result["chain_changed_why"] = (
            "no requested fixer changed the object; the change came from the install path's "
            f"own tail ({', '.join(_tail)}), which every install runs")
    else:
        result["install_tail_changed_object"] = False
    if result["post_ok"] and not result["changed_fixers"]:
        result["chain_did_nothing"] = True
        # An EXPLICIT chain whose every step refused did not do what the caller asked; calling
        # that post_ok true hid a total refusal (lane126 #316). The canonical chain is allowed
        # to be a no-op: it runs on every unit and most steps have nothing to do.
        if order == "explicit" and result.get("steps"):
            result["post_ok"] = False
            result["post_refused_all"] = (
                "every requested fixer refused or made no change; post_ok is false for an "
                "explicit chain that had no effect")
    result["post_ok_means"] = ("the chain executed (applied or skipped each step) - NOT that a "
                               "fixer changed anything; see chain_changed_object / "
                               "changed_fixers. `after_ok` is the install verdict")
    # A chain where every step refused used to say only `all_skipped`/`chain_did_nothing`, so a
    # lane had to re-read the 40-step transcript to learn WHY (lane168 #477: every fixer
    # refused on a size mismatch). Name the first refusal reasons here, in the summary.
    if (result.get("all_skipped") or result.get("chain_did_nothing")) and result.get("steps"):
        _why = []
        for st in result["steps"]:
            r = str(st.get("reason") or "").strip()
            f = st.get("fixer")
            if f and r and r.lower().startswith(("refused", "skipped", "no change")):
                # A hard 160-char cut chopped the reason mid-sentence ("Nothing to fold:
                # retail's save words a..."), which reads like a truncated tool (lane247 #743).
                # Keep whole sentences up to ~300 chars and mark a real truncation.
                if len(r) <= 300:
                    _r = r
                else:
                    _cut = max(r.rfind(". ", 0, 300), r.rfind("; ", 0, 300),
                               r.rfind(" - ", 0, 300))
                    _r = (r[:_cut + 1] if _cut > 80 else r[:300]) + " ..."
                _why.append(f"{f}: {_r}")
        if _why:
            result["nothing_applied_because"] = _why[:6]
    result["after_ok_means"] = "the four install facts hold after the chain"
    if after.get("built"):
        try:
            body_text = Path(paths.input_path(src)).read_text(errors="replace")
            _memo_record(unit, body_text, compiler, flags, command,
                         Path(after["obj"]), Path(after["retail"]))
        except Exception:  # noqa: BLE001
            pass
        if diagnose > 0:
            result["word_guesses"] = _word_guesses(module, name, Path(after["obj"]),
                                                   Path(after["retail"]), diagnose)
        sym = L.symtab_diff(Path(after["obj"]), Path(after["retail"]))
        result["symtab_equal"] = sym["equal"]
        result["symtab_diff"] = {k: sym[k] for k in ("extra", "missing", "changed")}
    if verify_image and after.get("built"):
        import link_screen as LS  # noqa: PLC0415
        entry = {"unit": unit, "src": src, "compiler": compiler, "flags": flags or [],
                 "post": command}
        safe = LS.screen_entries([entry], take_lock=True)
        result["image_safe"] = bool(safe)
    if lane:
        # A lane that only uses diff_report/post_chain could never receive a notice: these two
        # accepted no `lane`, so lane_notify's promise ("any call that carries lane") held for
        # probe_body/body_report/lane_beat but not for the two tools a unit-focused lane lives in.
        result["notices"] = _lane_touch(lane)
    if fields:
        # A lane's per-unit loop wants four keys, not a 20 KB document it must re-read with a
        # second call that recompiles (lane41). Projection is free - but a projection whose
        # names match NOTHING returned only {"unit":...}, which read as an empty result
        # (lane47). Ignore a projection that would discard the verdict.
        # Lanes ask for the names they know from the BRIEF (`ok`, `pct`, `seq_exact`,
        # `verdict`) but this tool's keys are prefixed (`after_ok`, `after_pct`, ...), so a
        # projection matched nothing and returned {"unit": ...} beside a 20 KB body (lane51,
        # lane55, lane57 all lost a call to it). Map the obvious aliases, keep the projection
        # when it has anything, and otherwise say which keys DO exist.
        # `post`/`post_ok`/`post_log` are the names a lane asks for; the result spells the chain
        # `command` and the log `post_log_tail`, so a compact projection dropped them and
        # reported fields_missing (defect #265).
        result.setdefault("post", result.get("command") or result.get("post_command") or "")
        result.setdefault("post_log", result.get("post_log_tail") or "")
        result.setdefault("source_mode",
                          Path(paths.input_path(src)).suffix if src else "")
        wanted = set(fields)
        alias = {"ok": "after_ok", "pct": "after_pct", "seq_exact": "after_seq_exact",
                 "folded_exact": "after_folded_exact", "verdict": "after_verdict",
                 "size": "after_size", "reason": "first_blocking_reason",
                 "changed_fixers": "changed_fixers", "steps": "steps",
                 "post": "post", "post_ok": "post_ok", "post_log": "post_log",
                 "source_mode": "source_mode"}
        wanted_extra = {alias.get(k, k) for k in wanted}
        # Synthesise BEFORE the projection, or the key the caller asked for is narrowed away.
        if "first_blocking_reason" in wanted_extra and "first_blocking_reason" not in result:
            # Ask for it and get `fields_missing` reads as a tool bug, but a chain that never
            # blocked has no first blocker (lane190 #580). Answer the question instead.
            result["first_blocking_reason"] = None
            result["first_blocking_reason_means"] = (
                "the chain did not block: every step applied or exited as a no-op")
        if "after_verdict" in wanted_extra and "after_verdict" not in result:
            result["after_verdict"] = ("installable" if result.get("after_ok")
                                       else str(result.get("first_blocking_reason") or
                                                "not installable"))
        narrowed = {k: v for k, v in result.items() if k in wanted_extra or k == "unit"}
        # `fields_missing`/`available_fields` are the report's own meta keys: asking for
        # `fields_missing` listed ITSELF as missing (lane71).
        missing = sorted(k for k in wanted_extra
                         if k not in result and k not in ("fields_missing",
                                                          "available_fields"))
        if len(narrowed) > 2:
            result = narrowed
            # A projection that succeeds still used to DROP the names it could not honour
            # (lane63 asked for size/reason/post and got only the after_* keys). Say which
            # names were not found instead of pretending they were answered.
            if missing:
                result["fields_missing"] = missing
        else:
            result["fields_missing"] = missing
            result["available_fields"] = sorted(result)
    return result


# ---------------------------------------------------------------- triage / family

def unit_triage(unit: str, attempts: int = 8) -> dict:
    """Everything already known about one unit, in one call, without compiling.

    Every parked unit this session was re-diagnosed from scratch by a later lane:
    fn_801DAABC (3 lanes), m8:fn_11_13240 (4), m8:fn_11_1FCEC (4), tu_c13 (3). The state
    existed - spread over finding, attempt, wall_atlas_unit, body_measure and lane_claim.
    This reads all of it back so a lane inherits instead of rediscovering.
    """
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    full = f"{module}:{name}"
    out: dict = {"unit": full, "status": (resolved["row"] or {}).get("status"),
                 "text_size": (resolved["row"] or {}).get("text_size")}
    try:
        import handlers.memo as MEMO  # noqa: PLC0415
        MEMO.ensure()
    except Exception:  # noqa: BLE001
        pass
    con = sqlite3.connect(paths.ROOT / "scratch" / "data" / "project.db", timeout=120)
    con.row_factory = sqlite3.Row
    try:
        out["findings"] = [dict(r) for r in con.execute(
            "SELECT ts, topic, claim, evidence, confidence FROM finding_unit "
            "WHERE module=? AND unit=? ORDER BY ts DESC LIMIT ?", (module, name, attempts))]
        out["findings_returned"] = len(out["findings"])
        out["findings_total"] = con.execute(
            "SELECT COUNT(*) FROM finding_unit WHERE module=? AND unit=?",
            (module, name)).fetchone()[0]
        out["attempts"] = [dict(r) for r in con.execute(
            "SELECT ts, approach, tool, match_pct, bytes_equal, notes FROM attempt "
            "WHERE unit=? ORDER BY ts DESC LIMIT ?", (full, attempts))]
        row = con.execute(
            "SELECT bytes, band, blocker, wall, best_pct, size_match, words_off, size_delta,"
            " best_compiler, best_flags, note, mislabel FROM wall_atlas_unit "
            "WHERE module=? AND unit=?", (module, name)).fetchone()
        out["atlas"] = dict(row) if row else None
        try:
            out["bodies"] = [dict(r) for r in con.execute(
                "SELECT sha1, compiler, flags, pct, size_equal, seq_exact, folded_exact, ts "
                "FROM body_measure WHERE unit=? "
                "ORDER BY size_equal DESC, seq_exact DESC LIMIT ?", (full, attempts))]
        except sqlite3.Error:
            out["bodies"] = []
        # The atlas is a SNAPSHOT. When a body_measure row compiles and scores higher than
        # the atlas claims, the atlas is stale and must not be read as the current wall
        # (big10 saw "no candidate compiles, best_pct 0" beside a compiling 1,843-word body).
        if out.get("atlas") and out.get("bodies"):
            best = out["bodies"][0]
            atlas_pct = out["atlas"].get("best_pct") or 0
            measured = best.get("seq_exact") or best.get("pct") or 0
            if measured and measured > atlas_pct + 1:
                out["atlas_stale"] = True
                out["atlas_stale_wall"] = out["atlas"].get("wall")
                out["atlas"] = None
                out["atlas_note"] = (f"wall_atlas said best_pct {atlas_pct} (wall "
                                     f"{out.get('atlas_stale_wall')}) but body_measure has a "
                                     f"body at {measured} (seq {best.get('seq_exact')}): the "
                                     f"atlas block was suppressed")
        claim = con.execute("SELECT lane, ts, ttl FROM lane_claim WHERE unit=?",
                            (full,)).fetchone()
        out["claim"] = dict(claim) if claim else None
        rec = con.execute(
            "SELECT compiler, flags, pct, source FROM hint WHERE unit=?", (name,)).fetchone()
        out["hint"] = dict(rec) if rec else None
    finally:
        con.close()
    # DEFECT #1037: three stores reported three different numbers for one body (atlas 10.86,
    # body_measure 16.99, a finding 60.04) and each was undated, so a lane had to re-measure
    # before it could trust any of them. Every number now carries its age, and the newest
    # measurement is named.
    import time as _t  # noqa: PLC0415
    _now = _t.time()
    for _key in ("findings", "attempts", "bodies"):
        for _row in out.get(_key) or []:
            _ts = _row.get("ts")
            if isinstance(_ts, (int, float)) and _ts > 0:
                _row["age_hours"] = round((_now - _ts) / 3600.0, 2)
    _bodies = [b for b in (out.get("bodies") or []) if b.get("ts")]
    if _bodies:
        _newest = max(_bodies, key=lambda b: b["ts"])
        out["freshness"] = {
            "newest_measurement_age_hours": _newest.get("age_hours"),
            "newest_measurement": {"seq_exact": _newest.get("seq_exact"),
                                   "folded_exact": _newest.get("folded_exact"),
                                   "compiler": _newest.get("compiler"),
                                   "size_equal": _newest.get("size_equal")},
            "note": ("numbers in findings/atlas/bodies come from different stores and can be "
                     "weeks apart; the body_measure row above is the newest and is what to "
                     "trust, or re-measure to replace all of them"),
        }
    walls = [f for f in out["findings"] if (f.get("claim") or "").lower().startswith(
        ("wall", "not admissible"))]
    out["verdict"] = ("parked: " + walls[0]["claim"][:160] if walls
                      else ("measured-exhausted marker present" if out["atlas"] and
                            (out["atlas"].get("wall") or "").lower().startswith("y")
                            else "no wall marker"))
    out["next"] = ("read findings[0] and bodies[0]; do not re-derive from the disassembly")
    return out


def family_lookup(unit: str, limit: int = 6) -> dict:
    """Closed units that share this unit's shape, with the recipe and levers that closed them.

    The m4 C++ family needed ten closes before its rules were all written down (u8 *self,
    non-trivial copy ctor for the hidden-return ABI, void *base hoisting, slot_perm). Each
    rule transferred. This looks the neighbours up instead of hoping the next lane reads the
    right finding.
    """
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    full = f"{module}:{name}"
    con = sqlite3.connect(paths.ROOT / "scratch" / "data" / "project.db", timeout=120)
    con.row_factory = sqlite3.Row
    peers: list[dict] = []
    hashes: list = []
    try:
        hashes = [r["shape_hash"] for r in con.execute(
            "SELECT shape_hash FROM unit_shape WHERE unit=? ORDER BY ts DESC LIMIT 3", (full,))]
        if hashes:
            marks = ",".join("?" * len(hashes))
            peers = [dict(r) for r in con.execute(
                f"SELECT us.unit, us.shape_hash, us.pct, us.recipe FROM unit_shape us "
                f"JOIN unit u ON u.module || ':' || u.name = us.unit "
                f"WHERE us.shape_hash IN ({marks}) AND u.status='matched' AND us.unit != ? "
                f"ORDER BY us.pct DESC LIMIT ?",
                (*hashes, full, limit))]
        if not peers:
            # fall back to the same module and a comparable size, largest first
            size = (resolved["row"] or {}).get("text_size") or 0
            peers = [dict(r) for r in con.execute(
                "SELECT u.module || ':' || u.name AS unit, NULL AS shape_hash, NULL AS pct, "
                "NULL AS recipe FROM unit u WHERE u.status='matched' AND u.module=? "
                "AND u.text_size BETWEEN ? AND ? ORDER BY ABS(u.text_size - ?) LIMIT ?",
                (module, max(0, int(size * 0.6)), int(size * 1.6 or 1), size, limit))]
        mw, fl, po = L._conf()
        for p in peers:
            key = p["unit"]
            stem = key.rpartition(":")[2]
            p["compiler"] = mw.get(key) or mw.get(stem)
            p["flags"] = fl.get(key) or fl.get(stem)
            p["post"] = po.get(key) or po.get(stem)
            notes = [r["claim"] for r in con.execute(
                "SELECT claim FROM finding_unit WHERE unit=? ORDER BY ts DESC LIMIT 4", (stem,))]
            p["levers"] = [n for n in notes if n]
    finally:
        con.close()
    return {"unit": full, "shape_hashes": hashes, "peers": peers,
            "note": "peers are CLOSED units with the same shape (or the same module+size if "
                    "no shape matched); their recipe and levers are what closed them - check "
                    "a lever against this unit rather than assuming it transfers"}


# ---------------------------------------------------------------- recipes

def recipe_get(unit: str) -> dict:
    """Every place a recipe can come from, and whether they disagree.

    A lane that asks `unit_brief` for the hint and `unit_build_flags` for the build line can
    get two different compilers and no warning that they are different things. This puts the
    four sources side by side and names the conflict:

      effective   what probe/body_report/diff_report will actually use (resolve_recipe)
      registered  config/GF7E01/unit_mw.json + unit_flags.json (what the build reads)
      build       the build.ninja compile line (what the link used)
      default     the module fallback when nothing is registered
      hint        knowledge.hint_get - ADVISORY, deliberately NOT in resolve_recipe
    """
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    full = f"{module}:{name}"
    comp, opts = L.resolve_recipe(module, name, None, None)
    import knowledge  # noqa: PLC0415
    hint = knowledge.hint_get(name) or {}
    build = {}
    try:
        import handlers.units as U  # noqa: PLC0415
        build = U.unit_build_flags(full)
    except Exception as exc:  # noqa: BLE001
        build = {"error": f"{type(exc).__name__}: {exc}"}
    registered = {"compiler": None, "flags": None}
    try:
        mw, fl, _ = L._conf()
        registered = {"compiler": mw.get(full) or mw.get(name),
                      "flags": fl.get(full) or fl.get(name)}
    except Exception:  # noqa: BLE001
        pass
    conflict = ""
    if hint.get("compiler") and hint["compiler"] != comp:
        conflict = (f"hint says {hint['compiler']} {hint.get('flags')} "
                    f"(measured {hint.get('pct')}% on {hint.get('source')}); the tools will "
                    f"use {comp} {opts}")
    return {"unit": full, "effective": {"compiler": comp, "flags": opts},
            "registered": registered,
            "build": {k: build.get(k) for k in ("compiler", "flags", "found", "reason")},
            "module_default": {"compiler": "GC/2.6" if module == "main" else "GC/1.3.2",
                               "flags": ["-O4,p"]},
            "hint": hint or None,
            "conflict": conflict,
            "note": "pass compiler/flags explicitly to override; hint is advisory and is "
                    "never used by resolve_recipe"}


def recipe_register(unit: str, compiler: str | None = None, flags=None,
                    post: str | None = None, commit: bool = False) -> dict:
    """Record a winning recipe so the next lane does not rediscover it.

    Writes config/GF7E01/unit_{mw,flags,post}.json with the same pragma re-gluing the build
    uses. `commit=false` leaves it staged (the next drain reverts it - use this only for a
    probe); `commit=true` commits, which the drain must not revert.
    """
    fl = flags.split() if isinstance(flags, str) else flags
    _lab("register_recipe")  # fail fast if the implementation is missing
    # A recipe registered for an OPEN unit is not the orchestrator's: a lane's manifest row
    # carries compiler/flags/post and tools/land_manifest.py registers them at land time. An
    # uncommitted entry for an open unit is exactly what the drain reverts (wave_doctor
    # reports it as config-drift), so refuse it and say where the recipe belongs.
    import handlers.units as _U  # noqa: PLC0415
    resolved = paths.resolve_unit(unit)
    key = f"{resolved['module']}:{resolved['unit']}"
    try:
        import sqlite3  # noqa: PLC0415
        con = sqlite3.connect(paths.ROOT / "scratch" / "data" / "project.db", timeout=120)
        row = con.execute("SELECT status FROM unit WHERE module=? AND name=?",
                          (resolved["module"], resolved["unit"])).fetchone()
        con.close()
        status = row[0] if row else None
    except Exception:  # noqa: BLE001
        status = None
    if status and status != "matched":
        # Unconditionally: the orchestrator registers through tools/land_manifest.py, which
        # calls register_recipe directly, so the MCP path is never the way an open unit gets
        # a recipe. Every such entry in the tree is drift the drain reverts.
        return {"unit": key, "registered": False,
                "error": ("refusing to register a recipe for an OPEN unit: put "
                          "compiler/flags/post in the lane manifest row; land_manifest "
                          "registers them at land time. An uncommitted entry here is exactly "
                          "what the drain reverts (wave_doctor calls it config-drift).")}
    import register_recipe as RR  # noqa: PLC0415
    out = RR.register(unit, compiler, fl, post, commit)
    # The hint is the other half: record the same recipe as the measured hint so unit_brief
    # stops recommending something else.
    try:
        import knowledge  # noqa: PLC0415
        full = out.get("unit") or unit
        name = full.rpartition(":")[2]
        if compiler and fl is not None:
            knowledge.hint_put(name, compiler, list(fl), 0.0, f"recipe_register {full}")
            out["hint_recorded"] = True
    except Exception as exc:  # noqa: BLE001
        out["hint_error"] = f"{type(exc).__name__}: {exc}"
    if commit and out.get("committed"):
        out["note"] = "committed; the drain will not revert it"
    elif commit:
        out["note"] = "commit FAILED - the staged recipe will be reverted by the next drain"
    else:
        out["note"] = ("staged only: the next drain restores config/ from git. Pass "
                       "commit=true for a recipe a later lane should inherit.")
    return out


# ---------------------------------------------------------------- diff_report

def _post_applied_compact(out: dict, compact: bool):
    """The post chain, described rather than transcribed, when `compact` is on.

    The expanded canonical chain is one ~30 KB string of ~70 `--name x -- command` steps.
    A measurement needs `post_ok`/`post_source` plus the step NAMES; the command is only
    needed to reproduce a run by hand (defect #1009).
    """
    cmd = out.get("post_command") or out.get("post") or []
    if not compact or not isinstance(cmd, str) or len(cmd) <= 400:
        return cmd
    names = re.findall(r"--name\s+([A-Za-z0-9_.\-]+)", cmd)
    unique: list[str] = []
    for n in names:
        if n not in unique:
            unique.append(n)
    return (f"{len(names)} step(s) [{len(cmd)} chars; pass compact=false for the full "
            f"command]: {', '.join(unique)}")


def _expand_post_spec(post: str, module: str, name: str) -> tuple[str, bool]:
    """Turn a comma/+-joined post list (or 'all') into one && chain; report if it changed.

    DEFECT #1756: unit_score/unit_sections accept these spellings, diff_report used to hand
    them to /bin/sh verbatim, so only the first word ran and the residue described a different
    object. Kept as a pure helper so the cheap regression check covers the exact rule the
    handler applies without compiling a body.
    """
    if not isinstance(post, str) or not post:
        return post, False
    original = post
    if post.strip() == "all":
        post = " && ".join(CANONICAL_ORDER)
    elif ("+" in post or "," in post) and "&&" not in post:
        post = " && ".join(x.strip() for x in post.replace("+", ",").split(",")
                           if x.strip())
    if post == original:
        return post, False
    try:
        from handlers.units import _normalise_post  # noqa: PLC0415
        post = _normalise_post(post, module, name)
    except Exception:  # noqa: BLE001 - a bad spec stays visible in post_requested
        pass
    return post, True


def diff_report(unit: str, src: str | None = None, compiler: str | None = None,
                flags: list[str] | None = None, post: str = "",
                diagnose: int = 6, limit: int = 20, lane: str | None = None,
                compact: bool = True) -> dict:
    """One call for the three questions a residual raises: what class, what fixer, what history.

    Lanes otherwise chain probe -> residual_class -> word_repair_propose -> region_diff on the
    same body, compiling it up to three times and paying the diagnostic queries three times.
    This compiles ONCE and returns:
      classes    residual counts (sequence-aligned, cascades folded)
      verdict    the "fix this or move on" line residual_class produces
      residues   per-word retail/candidate with class and `guesses` (budget = diagnose)
      proposals  per-word fixer class from word_repair_propose (mr_addi/zero_copy/mul2/...)
      size       .text words candidate vs retail
    `diagnose` follows the project convention: -1 every displayed residue, 0 off, N first N
    structural residues (register-only skipped).
    """
    post_requested = post
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    unit = f"{module}:{name}"
    if not src:
        # Documented as a per-unit call but it required src; resolve the best stored body.
        src = _default_source(module, name)
        # DEFECT #1040: that body is a STORED one, and measuring it with the tool's default
        # compiler/flags instead of the recipe its row was measured under reported 3037 vs
        # 3024 words and a phantom .rodata for m8:fn_11_13240, which is 3024/3024 under its
        # own row recipe. Take the recipe from the stored measurement.
        try:
            import reuse as _Rrec  # noqa: PLC0415
            _rec = (_Rrec.unit(unit).get("best_measured_recipe") or {})
            if compiler is None and _rec.get("compiler"):
                compiler = _rec["compiler"]
            if flags is None and _rec.get("flags"):
                import shlex as _shlex  # noqa: PLC0415
                _rf = _rec["flags"]
                flags = _shlex.split(_rf) if isinstance(_rf, str) else list(_rf)
        except Exception:  # noqa: BLE001 - a recipe hint must not break the report
            pass
    stored_post = ""
    if not post:
        # The unit may already have a stored measurement chain (its best body was closed with
        # one). Measuring without it and reporting 46 % for a body whose stored chain gives
        # "sections match" sent a lane to re-derive a solved unit (nearmiss).
        try:
            import reuse as _R  # noqa: PLC0415
            _bm = (_R.unit(unit).get("best_measured_recipe") or {})
            stored_post = _bm.get("post") or ""
        except Exception:  # noqa: BLE001
            stored_post = ""
    # `stored_post` is the chain the unit's best measured body was closed with (read above). Not
    # using it measured the raw body and reported `extra section(s) [.sdata2]` as a hard blocker
    # for a body that installs byte-exact with one fixer (lane129 #325).
    #
    # But the REGISTERED chain is what unit_score/body_report/install use, and preferring the
    # stored one made the same (src, compiler, flags) report two different objects: the residue
    # list was computed on a body that still had a stale `sched_move` applied (lane147 #425).
    # Registered first, stored only when the unit has nothing registered; say which one ran.
    registered_post = ""
    if not post:
        try:
            from handlers.lanes import _conf  # noqa: PLC0415
            _mw, _fl, _posts = _conf()
            registered_post = (_posts.get(f"{module}:{name}")
                               or _posts.get(name) or "")
        except Exception:  # noqa: BLE001
            registered_post = ""
    post_source = ("explicit" if post else
                   "registered" if registered_post else
                   "stored" if stored_post else "none")
    post = post or registered_post or stored_post
    # DEFECT #1756: make a list spelling mean the same thing it means in unit_score.
    post, spec_normalized = _expand_post_spec(post, module, name)
    out = L.prepare_candidate(unit, src, compiler, flags, post or "")
    if not out.get("built"):
        return {"unit": unit, "built": False,
                "error": (out.get("error") or "")[-1000:]}
    obj, retail = Path(out["obj"]), Path(out["retail"])
    # The install predicate, not a text ratio: an asm transcription measures 100% here and
    # nine tools used to call it installable.
    try:
        import unit_sections as US  # noqa: PLC0415
        installable, why = US.verdict(unit, src, out, post or "")
    except Exception as exc:  # noqa: BLE001
        installable, why = False, [f"verdict unavailable: {type(exc).__name__}: {exc}"]
    # DEFECT #1052: two different bodies of one unit came back with byte-identical residues,
    # and nothing in the answer could say whether that was because the objects were identical
    # or because a stale result was reused. Name both hashes: a lane can then tell "my edit
    # changed nothing" from "the tool reported the previous body".
    _hashes = {}
    try:
        import hashlib as _hl  # noqa: PLC0415
        _src_text = Path(paths.input_path(src)).read_text(errors="replace")
        _hashes = {"src_sha1": _hl.sha1(_src_text.encode()).hexdigest()[:16],
                   "object_sha1": _hl.sha1(Path(obj).read_bytes()).hexdigest()[:16]}
    except Exception:  # noqa: BLE001 - hashes are diagnostics, never a gate
        _hashes = {}
    import handlers.prototyping as PT  # noqa: PLC0415
    res = PT._resid(obj, retail, max(8, limit), module=module, unit=name,
                    diagnose=diagnose)
    res.pop("words", None)
    # DEFECT #1145: a single transposed word shifts the relocation stream, after which every
    # relocation pairs against the WRONG word and both this tool and asm_side call the whole
    # tail semantic (`semantic 32, missing-word 12, reorder 10` on m8:fn_11_245F0 for a body
    # whose true residual was 3 register groups and one two-word reorder). The relocation
    # (type, symbol, addend) SEQUENCE is order-free evidence: if it equals retail's and only
    # the offsets differ, the code words are nearly right and the residue list is an artefact.
    reloc_stream_shift = False
    reloc_stream_note = ""
    try:
        import collections as _cl  # noqa: PLC0415

        def _strip_off(lines):
            out = []
            for line in lines or []:
                parts = line.split()
                out.append(" ".join(parts[1:]) if len(parts) > 1 else line)
            return out

        cr = M.relocations(Path(obj)).get("text") or []
        rr = M.relocations(retail).get("text") or []
        if cr and rr and len(cr) == len(rr):
            if _cl.Counter(_strip_off(cr)) == _cl.Counter(_strip_off(rr)) and cr != rr:
                reloc_stream_shift = True
                moved = sum(1 for a, b in zip(sorted(cr), sorted(rr)) if a != b)
                reloc_stream_note = (
                    f"{moved} of {len(cr)} .text relocations sit at a DIFFERENT offset than "
                    f"retail's but the (type, symbol, addend) multiset is identical: the code "
                    f"words are nearly right and the residue list below is mostly this shift. "
                    f"Treat class counts as unreliable here and look at the FIRST structural "
                    f"word plus the relocation_shift map.")
    except Exception:  # noqa: BLE001 - a diagnostic must never fail the report
        reloc_stream_shift, reloc_stream_note = False, ""
    proposals = {}
    try:
        proposals = _lab("word_repair_propose").propose(
            unit, None, compiler, flags, post or "", cand=str(obj), retail=str(retail),
            limit=limit, diagnose=diagnose)
    except Exception as exc:  # noqa: BLE001 - the classification is the primary answer
        proposals = {"error": f"{type(exc).__name__}: {exc}"}
    recipe_note = ""
    if compiler is None and flags is None:
        comp0, fl0 = L.resolve_recipe(module, name, None, None)
        recipe_note = _recipe_warning(module, name, comp0, fl0)
    try:
        _memo_record(unit, Path(paths.input_path(src)).read_text(errors="replace"),
                     compiler, flags, post or "", obj, retail)
    except Exception:  # noqa: BLE001
        pass
    cw = (M.section_bytes(obj) or {}).get(".text", b"")
    rw = (M.section_bytes(retail) or {}).get(".text", b"")
    # The residual list is a POSITIONAL cascade at 100+ diffs: one inserted word makes every
    # later pair "differ", so the list is unreadable exactly when a lane needs it most. The
    # register-masked INSTRUCTION MULTISET is the to-do list at that size (lane168 #478): it
    # says which operations are missing or extra without caring where they sit.
    multiset = None
    try:
        # One implementation, shared with probe_body (defect #1024): the two tools drifting
        # apart on what "multiset equal" means is worse than either answer.
        multiset = _multiset_pair(Path(obj), Path(retail))
        multiset["candidate_only"] = dict(list(multiset["candidate_only"].items())[:40])
        multiset["retail_only"] = dict(list(multiset["retail_only"].items())[:40])
        multiset["labels_means"] = (
            "for each KEY, the mnemonic of the retail word it came from: the key itself is a "
            "canonical form whose mnemonic can differ (a masked `fmr` reads as `fcpsgn`)")
    except Exception:  # noqa: BLE001 - a multiset hint must never break the report
        multiset = None
    return {
        "unit": unit, "built": True,
        # DEFECT #1052 (re-applied at the right place): the hashes belong to THIS function's
        # answer, so two different bodies returning byte-identical residues can be told apart -
        # same src_sha1 means the edit changed nothing the compiler sees.
        **({"src_sha1": _hashes.get("src_sha1"),
            "object_sha1": _hashes.get("object_sha1"),
            "hash_means": ("src_sha1 identifies the body you passed, object_sha1 the object "
                           "scored: identical residues beside different src_sha1 values mean "
                           "the edit changed nothing the compiler sees")}
           if _hashes else {}),
        "offset_frame": ".text byte offset (all off/retail_off fields; divide by 4 for a word "
                        "index)",
        # DEFECT #1041: `multiset` was omitted when the computation raised, so a caller could
        # not tell "the multisets are equal" from "the field was not returned" - the same body
        # reported it on one call and not the next. Always present, with `error` naming why.
        "multiset": (multiset if multiset else {
            "equal": None,
            "error": "the multiset could not be computed for this pair (see the tool log); "
                     "treat equal as UNKNOWN, not as true",
        }),
        "opcode_bag_means": ("opcode_bag is the CANDIDATE-ONLY delta (only nonzero "
                             "differences); opcode_bag_retail_only is the other side"),
        "pct": (out.get("score") or {}).get("pct"),
        "pct_means": "positional (fixed-offset); rank on seq_exact/folded_exact",
        "size": {"cand": len(cw) // 4, "retail": len(rw) // 4,
                 "equal": len(cw) == len(rw), "unit": "words",
                 "bytes": {"cand": len(cw), "retail": len(rw)}},
        "size_means": ("measured on the POST-APPLIED object, the same object `classes` "
                       "describes; a nonzero missing-word/extra-word count with size.equal "
                       "true is alignment residue (words matched elsewhere), not a size "
                       "contradiction - see net_words"),
        "classes": res.get("classes"),
        "residual_blocks": res.get("residual_blocks"),
        "net_words": res.get("net_words"),
        **({"classes_means": ("extra-word/missing-word are ALIGNMENT residues after the "
                              "cascade, not the net instruction delta; the net is "
                              "size.cand - size.retail (words)")}
           if any(k in (res.get("classes") or {}) for k in ("extra-word", "missing-word"))
           else {}),
        "verdict": (("RELOCATION-STREAM SHIFT: " + reloc_stream_note)
                    if reloc_stream_shift else res.get("verdict")),
        **({"reloc_stream_shift": True, "reloc_stream_note": reloc_stream_note}
           if reloc_stream_shift else {}),
        "cascade_shifted_words": res.get("cascade_shifted_words"),
        "installable": bool(installable),
        "not_installable": why[:5],
        "residues": (res.get("residues") or [])[:limit],
        **({"residues_truncated": True,
            "residues_total": sum((res.get("classes") or {}).values()),
            "residues_note2": (f"showing {limit} of the classified words; raise `limit` for "
                               f"more (class counts are complete)")}
           if sum((res.get("classes") or {}).values()) > limit else {}),
        **({"residues_note": "residues lists STRUCTURAL words only; the classes counter "
                             "also counts register-only/cascade words, so an empty list with "
                             "non-empty classes is expected"}
           if not (res.get("residues") or []) and res.get("classes") else {}),
        "proposal_classes": proposals.get("classes"),
        "proposal_fixers": proposals.get("fixers"),
        "proposal_fixers_cascade": proposals.get("fixers_cascade"),
        "src_used": str(src),
        # Did the post chain run, and did it succeed? Reporting only the post string left a
        # lane unable to tell "post ignored" from "post ran and refused" (lane13 saw an
        # unexpanded stwbrx and concluded the object was measured without its chain).
        "post_requested": post_requested or "",
        **({"post_spec_normalized": True,
            "post_spec_note": ("a comma/+-separated post list (or 'all') was expanded into "
                               "a && chain before measuring, as unit_score does")}
           if spec_normalized else {}),
        # Which chain produced the object this report describes. Preferring the unit's STORED
        # chain over the registered one made diff_report and unit_score describe different
        # objects for the same arguments (lane147 #425).
        "post_source": post_source,
        "post_registered": registered_post,
        "post_stored": stored_post,
        **({"post_mismatch_note": (
            "the unit has a STORED chain that differs from the registered one; this report ran "
            f"the {post_source} chain - pass post=<stored> to reproduce an old measurement")}
           if stored_post and registered_post and stored_post != registered_post else {}),
        "post_ok": bool(out.get("post_ok", True)),
        # DEFECT #1009: `post_applied` is the expanded canonical chain - one multi-kilobyte
        # string naming ~70 steps - and it dominated the payload of a call a lane makes once
        # per unit, while carrying nothing the caller acts on (post_ok/post_source already
        # say whether the chain ran). Name the steps, drop the command, unless compact=false.
        "post_applied": _post_applied_compact(out, compact),
        "post_log_tail": ((out.get("post_log") or "")[-500:]),
        "proposal_note": proposals.get("note"),
        # Two tools classify the same body with different vocabularies. Say which one this is,
        # so "residual class" is never ambiguous: diff_report uses word-level classes,
        # probe_body uses the body/encoding/fold/register/operand classes.
        "taxonomy": "diff_report: extra-word/missing-word/semantic/displacement/register-home",
        "proposals": (proposals.get("proposals") or [])[:limit],
        "guesses_caveat": __import__("handlers.diagnose", fromlist=["GUESS_CAVEAT"]).GUESS_CAVEAT,
        **({"recipe_warning": recipe_note} if recipe_note else {}),
        **({"notices": _lane_touch(lane)} if lane else {}),
    }


def _post_steps(module: str, name: str, src: str, compiler: str | None,
                flags: list[str] | None, command: str) -> list[dict]:
    """Run each `&&` step of a post chain on a temp copy and report rc + log line.

    post_chain used to return only a 400-character tail of the whole chain, so a multi-step
    chain hid its intermediates: a lane could see `post_ok: false` without learning that
    addr_form_pre applied 5 sites, addr_fold_pre refused, and reg_split stopped at word
    0x194. Attribution is the difference between "the chain failed" and "this step failed".
    """
    if not command.strip():
        return []
    comp, opts = L.resolve_recipe(module, name, compiler, flags)
    paths_ = M.unit_paths(module, name)
    scratch = Path(tempfile.mkdtemp(prefix="steps-", dir=paths.ROOT / "build" / "scratch"))
    cand = scratch / f"{name}.o"
    ok, log, _used = M.build_like_install(Path(paths.input_path(src)), cand, comp, opts,
                                          paths_["retail"])
    steps: list[dict] = []
    if not ok:
        return [{"step": 0, "cmd": "(compile)", "rc": 1,
                 "log_tail": (log or "")[-300:]}]
    base = f"build/GF7E01/{module}/src" if module != "main" else "build/GF7E01/src"
    obj_base = f"build/GF7E01/{module}/obj" if module != "main" else "build/GF7E01/obj"
    retail = paths_["retail"]
    parts = [p.strip() for p in command.split(" && ") if p.strip()]
    for i, part in enumerate(parts, 1):
        cmd = (part.replace("$python", sys.executable)
                   .replace(f"{base}/{name}.o", str(cand))
                   .replace(f"{obj_base}/{name}.o", str(retail)))
        # "Changed" means the .text or .rela.text changed, not that the FILE bytes changed: a
        # fixer that repacks an object it did not edit (or writes it back identical in
        # content) produced a new file but not a new object, and a lane was told
        # addr_form_pre had applied when its own log said "no address rewrite was needed".
        def _sig(p):
            try:
                secs = M.section_bytes(Path(p)) or {}
                rel = M.relocations(Path(p)) or {}
                # The SYMBOL TABLE matters: local_sym_alias renames @etb_/@eti_ labels without
                # touching .text, and `changed_fixers` used to omit it (mid23).
                try:
                    syms = tuple(sorted(M.defined_symbols(Path(p))))
                except Exception:  # noqa: BLE001
                    syms = ()
                return (secs.get(".text"),
                        tuple(sorted((k, tuple(v)) for k, v in rel.items())), syms)
            except Exception:  # noqa: BLE001
                return None

        before_sig = _sig(cand)
        proc = L.run_bounded(cmd, L.STEP_TIMEOUT, shell=True)
        after_sig = _sig(cand)
        changed_object = bool(before_sig is not None and after_sig is not None
                              and before_sig != after_sig)
        text = (proc.stdout or "") + (proc.stderr or "")
        tail = text.strip().splitlines()
        # A fixer can print "no address rewrite was needed" and still have changed the object:
        # addr_form_pre --allow-reorder reports no ADDRESS rewrite when the only work was the
        # word reorder, and the log text used to force changed_object False on top of a real
        # 32-point improvement (small3 saw before 68 -> after 100 with changed_fixers []).
        # The object facts decide `changed_object`; the text only explains a no-op.
        said_no_op = ("no address rewrite was needed" in text
                      or "already reproduces retail" in text
                      or "nothing to do" in text
                      or "nothing changed" in text
                      or "already equals retail" in text)
        name_match = re.search(r"--name (\w+)", part)
        fixer = name_match.group(1) if name_match else ""
        # post_step reports a no-op refusal as "skipped"; it exits 0 so the chain continues.
        # Without recording that, `post_ok: true` with an unchanged pct read as "the fixer ran
        # and did nothing useful" - a lane could not tell a refusal from a successful no-op.
        skipped = bool(fixer) and not changed_object and (
            said_no_op
            or f"post_step: {fixer} skipped" in text
            or "no change (the object is unchanged" in text
            or "applied but the object is unchanged" in text)
        # `ok`/`reason` are what the schema promises per fixer; the fields below were the
        # only evidence, so a lane (lane28) saw every step as `ok: null, reason: null` and
        # had to infer the verdict from changed_fixers. A skipped fixer is not a success:
        # post_step exits 0 when it refuses as "not applicable", and calling that ok is what
        # made a chain that did nothing look like a chain that worked.
        if proc.returncode != 0:
            reason = "failed: " + (tail[-1][:200] if tail else f"rc {proc.returncode}")
        elif skipped:
            reason = "refused: " + (tail[-1][:200] if tail else "not applicable")
        elif changed_object:
            reason = "applied"
        else:
            reason = "no change (object unchanged)"
        steps.append({"step": i, "cmd": part[:120], "cmd_full": part,
                      "rc": proc.returncode, "fixer": fixer, "name": fixer,
                      "ok": proc.returncode == 0 and not skipped,
                      "reason": reason,
                      "skipped": skipped,
                      "changed_object": changed_object, "changed": changed_object,
                      "applied": proc.returncode == 0 and not skipped,
                      "log_tail": _clip(tail[-1]) if tail else ""})
        if proc.returncode != 0:
            break  # `&&` chain semantics: later steps never ran
    return steps


# ---------------------------------------------------------------- image_proof

def image_proof(manifest: str | None = None, units: list[dict] | None = None,
                apply_clean: bool = False, owner: str | None = None) -> dict:
    """Screen a unit list or manifest with the drain's image-hash proof.

    SAFE means: with this unit present (all other candidates absent) the built DOL/REL still
    hashes to retail. Runs under the drain lock and restores staged state.
    """
    from handlers import buildgate as _BG  # noqa: PLC0415
    _BG.refuse("image_proof", owner)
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
        # `manifest.clean.json` must not become `manifest.clean.clean.json`: an already-clean
        # manifest is a normal input (the lane wrote it), and the doubled suffix made the
        # follow-up submit reference a file nobody expected.
        stem = p.stem[:-6] if p.stem.endswith(".clean") else p.stem
        clean = p.with_name(stem + ".clean.json")
    safe = LS.screen_entries(rows, clean, take_lock=True)

    def key(e: dict) -> str:
        u = e.get("unit") or ""
        return u if ":" in u else f"{e.get('module', 'main')}:{u}"

    safe_keys = {key(e) for e in safe}
    return {"total": len(rows), "safe": sorted(safe_keys),
            "bad": sorted({key(e) for e in rows} - safe_keys),
            "clean_manifest": str(clean) if clean else None}


# ---------------------------------------------------------------- lane claims
#
# A claim is a LEASE, not a flag. The old table stored (unit, lane, ts, ttl) and nothing ever
# refreshed ts, so a lane that died kept its units for the full TTL - mod4 held four units at
# 8.5h with a 24h TTL while producing nothing all session, and near69 still held three units
# that were already installed. Three separate problems, three mechanisms:
#
#   1. dead lane            -> short renewable lease + heartbeat + reaper
#   2. work finished        -> release on install (the drain does it; wave_doctor --fix too)
#   3. two lanes on one unit -> the claim is the unit of DISPATCH and of SUBMIT, and a
#                              generation fence makes a second commit impossible
#
# Expiry does NOT silently take a unit from a live lane. An expired lease is only "free to
# take"; the holder's next tool call returns a NOTICE, and calling lane_claim with its token
# restores the SAME fence if nobody stole it. A steal increments the fence and queues a
# notice to the previous holder, and the submit guard refuses the superseded lane.
#
# MCP has no push channel, so notices ride on tool responses (the `notices` field) and on the
# explicit lane_beat / lane_status pollers.

LEASE_MINUTES = 90.0
BEAT_STALE_MINUTES = 15.0

_CLAIM_SQL = [
    ("lane_claim",
     "CREATE TABLE IF NOT EXISTS lane_claim ("
     "unit TEXT PRIMARY KEY, lane TEXT, ts REAL, ttl REAL, "
     "expires_at REAL, beat REAL, token TEXT, fence INTEGER DEFAULT 1)"),
    ("lane_claim_event",
     "CREATE TABLE IF NOT EXISTS lane_claim_event ("
     "ts REAL, unit TEXT, lane TEXT, kind TEXT, detail TEXT, fence INTEGER)"),
    ("lane_notice",
     "CREATE TABLE IF NOT EXISTS lane_notice ("
     "id INTEGER PRIMARY KEY AUTOINCREMENT, lane TEXT, ts REAL, kind TEXT, "
     "unit TEXT, message TEXT, delivered REAL)"),
]


def _claims_conn():
    con = sqlite3.connect(paths.ROOT / "scratch" / "data" / "project.db", timeout=120)
    con.execute("PRAGMA busy_timeout=60000")
    for _name, ddl in _CLAIM_SQL:
        con.execute(ddl)
    # additive migration: the pre-lease table has only (unit, lane, ts, ttl)
    have = {r[1] for r in con.execute("PRAGMA table_info(lane_claim)")}
    for col, decl in (("expires_at", "REAL"), ("beat", "REAL"), ("token", "TEXT"),
                      ("fence", "INTEGER DEFAULT 1")):
        if col not in have:
            con.execute(f"ALTER TABLE lane_claim ADD COLUMN {col} {decl}")
    # ONE-TIME: claims written before leases existed get a FRESH timer, not an instant
    # expiry - their holder may well still be working (near68/near70 were).
    now = time.time()
    con.execute(
        "UPDATE lane_claim SET expires_at=COALESCE(expires_at, ?), "
        "beat=COALESCE(beat, ?), fence=COALESCE(fence, 1), "
        "token=COALESCE(token, 'legacy:' || lane) WHERE expires_at IS NULL",
        (now + LEASE_MINUTES * 60, now))
    con.commit()
    return con


def _event(con, unit: str, lane: str, kind: str, detail: str = "", fence: int | None = None):
    con.execute("INSERT INTO lane_claim_event(ts, unit, lane, kind, detail, fence) "
                "VALUES (?,?,?,?,?,?)", (time.time(), unit, lane, kind, detail, fence))


def _notice(con, lane: str, kind: str, unit: str, message: str):
    con.execute("INSERT INTO lane_notice(lane, ts, kind, unit, message) VALUES (?,?,?,?,?)",
                (lane, time.time(), kind, unit, message))


def _verdict(row, now: float) -> str:
    _unit, _lane, _ts, _ttl, expires, beat, _tok, _fence = row
    expires = expires or 0
    beat = beat or 0
    if now >= expires:
        return "expired"
    if now - beat > BEAT_STALE_MINUTES * 60:
        return "idle"
    return "live"


def _row(con, unit: str):
    return con.execute(
        "SELECT unit, lane, ts, ttl, expires_at, beat, token, fence "
        "FROM lane_claim WHERE unit=?", (unit,)).fetchone()


def lane_claim(units: list[str] | None = None, lane: str = "",
               token: str | None = None,
               ttl_minutes: float = LEASE_MINUTES, force: bool = False,
               steal: bool = False, ttl_hours: float | None = None,
               minutes: float | None = None, unit: str | None = None) -> dict:
    """Claim units as a LEASE. Renews your own lease; reclaims an expired one you still hold.

    - same `token` and nobody stole it -> expiry is undone at the SAME fence (your work stays
      valid), and an `expired` notice is cleared by the renewal.
    - another lane holds a LIVE lease -> denied unless `force`/`steal`; a steal increments the
      fence and queues a notice to the previous holder.
    - expired + free -> granted at the same fence (a returning lane loses nothing).

    `unit` is accepted as a singular alias for `units`; the schema only advertised the
    plural, so `{lane, unit}` failed with "units: Missing key" and dropped the unit.
    """
    if not lane:
        raise ValueError("lane is required")
    # The project runs a FIXED number of lanes at once. Dispatching a fifth lane while four
    # are live was an orchestrator error that only the claims table could show; enforce it
    # here so a new lane is refused instead of silently doubling the fleet.
    import os as _os  # noqa: PLC0415
    # AGENTS.md allows seven matching lanes; the cap here must not be the thing that
    # silently denies the sixth and seventh (it denied all eight units of lanes 76/77).
    limit = int(_os.environ.get("SFA_MAX_LANES", "7") or 7)
    try:
        live_lanes = {c["lane"] for c in lane_claims(None)["claims"]
                      if c["verdict"] == "live" and c.get("lane")}
    except Exception:  # noqa: BLE001 - the guard must not break claiming
        live_lanes = set()
    if lane not in live_lanes and len(live_lanes) >= limit and not force:
        return {"lane": lane, "granted": [], "renewed": [], "reclaimed": [],
                "stolen": [], "denied": list(units or []), "ttl_minutes": ttl_minutes,
                "error": (f"{len(live_lanes)} lanes are already live (limit {limit}): "
                          f"{sorted(live_lanes)}. Finish or release one before starting "
                          f"another; force=true only for a deliberate override.")}
    if unit and not units:
        units = [unit]
    if not units:
        # The published schema requires only `lane`, so a lane-only call is legal. Answer it
        # with the caller's current leases instead of raising: the lane learns its fences and
        # notices without having to guess that the schema and the handler disagree.
        return {"lane": lane, "granted": [], "renewed": [], "reclaimed": [], "stolen": [],
                "denied": [], "ttl_minutes": ttl_minutes,
                "note": "no units named: nothing claimed; pass units=[...] to claim",
                "held": [c["unit"] for c in lane_claims(lane)["claims"]
                         if c["lane"] == lane and c["verdict"] == "live"]}
    if minutes is not None:
        # The pre-lease spelling; a lane asked for minutes=120 and silently got the 90-minute
        # default.
        ttl_minutes = float(minutes)
    if ttl_hours is not None:
        # The pre-lease schema advertised ttl_hours; keep the alias so an older caller (and
        # the MCP selftest's schema/signature check) still works. Minutes wins when both are
        # given, because it is what the tool description promises.
        ttl_minutes = float(ttl_hours) * 60.0
    now = time.time()
    leash = max(1.0, float(ttl_minutes)) * 60.0
    expires = now + leash
    con = _claims_conn()
    granted, denied, renewed, reclaimed, stolen = [], [], [], [], []
    # A TYPO WAS GRANTED. `main:fn_801DF4C0X` held a lane slot and would have been dispatched
    # as real work; the claim table does not validate against the unit census. Refuse an
    # unknown unit here and name the nearest real one.
    try:
        import difflib  # noqa: PLC0415
        known = {f"{r[0]}:{r[1]}": r[2]
                 for r in con.execute("SELECT module, name, status FROM unit")}
        # A matched unit is already installed: claiming it spends a lane slot on work that is
        # finished and made "is this a recovery or a re-verification?" unanswerable (lane193
        # #584 - 19 of its claimed units were all matched with byte-identical source in src/).
        _done = [u for u in units if known.get(u) == "matched"]
        for u in list(_done):
            units.remove(u)
            denied.append({"unit": u, "verdict": "already-installed",
                           "detail": ("unit.status='matched': the source is installed; a claim "
                                      "would only re-verify it")})
        if not units and denied:
            con.close()
            return {"lane": lane, "granted": [], "renewed": [], "reclaimed": [],
                    "stolen": [], "denied": denied, "ttl_minutes": ttl_minutes,
                    "note": ("every requested unit is already matched - nothing to claim; use "
                             "lane_pick to get fresh units")}
        if any(u not in known for u in units):
            kept = []
            for u in units:
                if u in known:
                    kept.append(u)
                    continue
                near = difflib.get_close_matches(u, known, n=3, cutoff=0.8)
                denied.append({"unit": u, "verdict": "unknown-unit",
                               **({"similar": near} if near else {})})
            units = kept
            if not units:
                return {"lane": lane, "granted": [], "renewed": [], "reclaimed": [],
                        "stolen": [], "denied": denied, "ttl_minutes": ttl_minutes,
                        "error": "no claimed unit exists in the unit census"}
    except Exception:  # noqa: BLE001 - validation must not block a legitimate claim
        pass
    try:
        for u in units:
            row = _row(con, u)
            if row is None:
                # fence is monotonic PER UNIT, not per row: after a reap + re-claim a stale
                # manifest from the previous generation must still be recognisable as stale.
                prev = con.execute(
                    "SELECT COALESCE(MAX(fence), 0) FROM lane_claim_event WHERE unit=?",
                    (u,)).fetchone()[0] or 0
                fence = prev + 1
                con.execute(
                    "INSERT OR REPLACE INTO lane_claim"
                    "(unit, lane, ts, ttl, expires_at, beat, token, fence) "
                    "VALUES (?,?,?,?,?,?,?,?)",
                    (u, lane, now, leash, expires, now, token or f"{lane}", fence))
                _event(con, u, lane, "claimed", fence=fence)
                granted.append(u)
                continue
            (_u, owner, _ts, _ttl, exp, beat, old_tok, fence) = row
            verdict = _verdict(row, now)
            mine = owner == lane and (token is None or old_tok == token)
            if mine:
                # renew, or undo an expiry at the same fence
                kind = "renewed" if verdict != "expired" else "reclaimed"
                con.execute(
                    "UPDATE lane_claim SET ts=?, ttl=?, expires_at=?, beat=?, token=?, lane=? "
                    "WHERE unit=?", (now, leash, expires, now, token or old_tok, lane, u))
                _event(con, u, lane, kind, f"was {verdict}", fence)
                if verdict == "expired":
                    con.execute("DELETE FROM lane_notice WHERE lane=? AND unit=? AND kind='expired'",
                                (lane, u))
                    reclaimed.append(u)
                else:
                    renewed.append(u)
                continue
            if verdict != "expired" and not (force or steal):
                denied.append({"unit": u, "owner": owner, "verdict": verdict,
                               "age_minutes": round((now - beat) / 60, 1),
                               "fence": fence})
                continue
            # take it: a steal increments the generation and tells the previous holder
            prev = con.execute(
                "SELECT COALESCE(MAX(fence), 0) FROM lane_claim_event WHERE unit=?",
                (u,)).fetchone()[0] or 0
            new_fence = max((fence or 1) + 1, prev + 1)
            con.execute(
                "INSERT OR REPLACE INTO lane_claim"
                "(unit, lane, ts, ttl, expires_at, beat, token, fence) VALUES (?,?,?,?,?,?,?,?)",
                (u, lane, now, leash, expires, now, token or f"{lane}", new_fence))
            kind = "stolen" if verdict != "expired" else "reclaimed"
            _event(con, u, lane, kind, f"from {owner} ({verdict})", new_fence)
            if owner and owner != lane:
                _notice(con, owner, "stolen" if kind == "stolen" else "expired",
                        u, f"{lane} took {u} from you at fence {new_fence} "
                           f"(your lease was {verdict}); stop work on it and report partials")
            (stolen if kind == "stolen" else reclaimed).append(u)
        con.commit()
    finally:
        con.close()
    return {"lane": lane, "granted": granted, "renewed": renewed,
            "reclaimed": reclaimed, "stolen": stolen, "denied": denied,
            "ttl_minutes": ttl_minutes}


def lane_beat(lane: str, units: list[str] | None = None,
              ttl_minutes: float = LEASE_MINUTES) -> dict:
    """Extend this lane's leases and return any notices (expiry, theft).

    Call it after each unit; passing `lane` to the other tools beats for you on their call.
    """
    now = time.time()
    leash = max(1.0, float(ttl_minutes)) * 60.0
    con = _claims_conn()
    try:
        if units:
            marks = ",".join("?" * len(units))
            cur = con.execute(
                f"UPDATE lane_claim SET beat=?, expires_at=? WHERE lane=? AND unit IN ({marks})",
                (now, now + leash, lane, *units))
        else:
            cur = con.execute(
                "UPDATE lane_claim SET beat=?, expires_at=? WHERE lane=?",
                (now, now + leash, lane))
        con.commit()
        _factory_lift_notices(con, lane)
        notices = _drain_notices(con, lane)
        return {"lane": lane, "extended": cur.rowcount, "notices": notices}
    finally:
        con.close()


def lane_notify(lane: str, message: str, unit: str = "", kind: str = "info") -> dict:
    """Queue a message that rides on the lane's NEXT tool response.

    There is no push channel into a running lane: notices are drained by whichever call
    carries `lane` (probe_body, body_report, diff_report, post_chain, lane_beat, lane_claim).
    Until now only the lease machinery could enqueue one, so new tooling and duplicate-work
    warnings could not reach a lane that was already running - the orchestrator had to wait
    for it to finish and hope the next prompt covered it. This makes that channel explicit.
    """
    con = _claims_conn()
    try:
        held = [r[0] for r in con.execute(
            "SELECT unit FROM lane_claim WHERE lane=?", (lane,)).fetchall()]
        _notice(con, lane, kind, unit, message)
        con.commit()
        pending = con.execute(
            "SELECT COUNT(*) FROM lane_notice WHERE lane=? AND delivered IS NULL",
            (lane,)).fetchone()[0]
    finally:
        con.close()
    return {"lane": lane, "queued": True, "kind": kind, "unit": unit,
            "pending": pending, "lane_holds": held,
            "delivered_on": "the next tool call that passes lane= for this lane"}


def lane_status(lane: str) -> dict:
    """Do I still hold my units? Expired ones can be reclaimed with the same token/fence."""
    now = time.time()
    con = _claims_conn()
    try:
        rows = con.execute(
            "SELECT unit, lane, ts, ttl, expires_at, beat, token, fence "
            "FROM lane_claim WHERE lane=?", (lane,)).fetchall()
        units = []
        for r in rows:
            units.append({"unit": r[0], "verdict": _verdict(r, now),
                          "expires_in_minutes": round(((r[4] or 0) - now) / 60, 1),
                          "beat_age_minutes": round((now - (r[5] or 0)) / 60, 1),
                          "fence": r[7]})
        notices = _drain_notices(con, lane)
    finally:
        con.close()
    return {"lane": lane, "units": units, "notices": notices}


def _factory_lift_notices(con, lane: str) -> int:
    """Tell a lane when the factory lifted a BETTER body for one of its held units.

    The factory exists to lift code so lanes do not re-derive it, but there is no push channel:
    a lane pulls its body once at t=0. Any tool call that carries `lane` now checks, per held
    unit, whether a candidate appears after the claim that beats the pre-claim best, and queues
    one notice saying where the body is. Deduplicated per (unit, wave) so a beat loop cannot
    spam it.
    """
    queued = 0
    try:
        held = [r[0] for r in con.execute(
            "SELECT DISTINCT unit FROM lane_claim WHERE lane=?", (lane,)).fetchall()]
    except Exception:  # noqa: BLE001 - a notice must never break the call it rides on
        return 0
    for unit in held:
        try:
            row = con.execute("SELECT MIN(ts) FROM lane_claim WHERE lane=? AND unit=?",
                              (lane, unit)).fetchone()
            claimed = row[0] if row and row[0] else None
            if not claimed:
                continue
            before = con.execute("SELECT MAX(folded_exact) FROM candidate "
                                 "WHERE unit=? AND ts < ?", (unit, claimed)).fetchone()[0]
            # DEFECT #1051: `before` looked only at CANDIDATE rows from before the claim. A
            # lane's own live body lives in body_measure (it authored and measured it itself),
            # so the notice announced the factory's 67.30 folded as "better" than a stale 58.83
            # while the lane's current body measured 90.43 and the lane wasted time checking.
            # The baseline is the best of BOTH stores.
            live = None
            try:
                live = con.execute("SELECT MAX(folded_exact) FROM body_measure WHERE unit=?",
                                   (unit,)).fetchone()[0]
            except Exception:  # noqa: BLE001 - a missing ledger is not a failure
                live = None
            baseline = max([v for v in (before, live) if v is not None], default=None)
            after = con.execute("SELECT wave, path, folded_exact, seq_exact, MAX(ts) "
                                "FROM candidate WHERE unit=? AND ts >= ? "
                                "GROUP BY wave ORDER BY folded_exact DESC LIMIT 1",
                                (unit, claimed)).fetchone()
            if not after or after[2] is None:
                continue
            if baseline is not None and after[2] <= baseline + 0.01:
                continue
            wave, path, folded, seq, _ts = after
            seen = con.execute(
                "SELECT 1 FROM lane_notice WHERE lane=? AND unit=? AND kind='factory-lift' "
                "AND message LIKE ?", (lane, unit, f"%{wave}%")).fetchone()
            if seen:
                continue
            msg = (f"factory lifted a better body for {unit} (wave {wave}): folded {folded} "
                   f"seq {seq} vs your best {baseline if baseline is not None else 'none'} "
                   f"(candidate-store {before}, your own body_measure {live}); "
                   f"body {path} - edit that body before writing more source "
                   f"(lane_brief unit=... since_ts=... lists everything newer)")
            _notice(con, lane, "factory-lift", unit, msg)
            queued += 1
        except Exception:  # noqa: BLE001
            continue
    return queued


def _drain_notices(con, lane: str) -> list[dict]:
    rows = con.execute(
        "SELECT id, ts, kind, unit, message FROM lane_notice "
        "WHERE lane=? AND delivered IS NULL ORDER BY id", (lane,)).fetchall()
    if rows:
        con.execute(
            "UPDATE lane_notice SET delivered=? WHERE lane=? AND delivered IS NULL",
            (time.time(), lane))
        con.commit()
    return [{"ts": r[1], "kind": r[2], "unit": r[3], "message": r[4]} for r in rows]


def _lane_touch(lane: str) -> list[dict]:
    """Free renewal: any tool call that carries `lane` beats its leases and returns notices."""
    now = time.time()
    lease = LEASE_MINUTES * 60
    con = _claims_conn()
    try:
        con.execute("UPDATE lane_claim SET beat=?, expires_at=? WHERE lane=?",
                    (now, now + lease, lane))
        con.commit()
        _factory_lift_notices(con, lane)
        return _drain_notices(con, lane)
    finally:
        con.close()


def _reopen_after_release(con, units: list[str]) -> int:
    """Mark a released unit's newest non-exact body stale.

    A lease says a lane is working a unit; the time it spent there is NOT the factory's
    deep search.  Without this flag the prep candidate row kept the unit inside the 6-hour
    freshness window, so a lane that returned without a newer finding left the unit hidden
    from the sweep (lane257 returned 3 of 5 that way).  `stale=1` both reopens it and puts
    it at the head of the next pass.  An exact body is left alone: it is waiting for the
    install gate, not for another search.
    """
    reopened = 0
    for unit in units:
        cur = con.execute(
            "UPDATE candidate SET stale=1 WHERE rowid IN ("
            "  SELECT c.rowid FROM candidate c WHERE c.unit=? "
            "  AND c.ts=(SELECT MAX(c2.ts) FROM candidate c2 WHERE c2.unit=c.unit) "
            "  AND COALESCE(c.installable,0)=0)", (unit,))
        reopened += cur.rowcount
    return reopened


def lane_release(units: list[str] | None = None, lane: str | None = None) -> dict:
    """Release claims by unit list or by lane."""
    con = _claims_conn()
    try:
        rows = []
        if units:
            marks = ",".join("?" * len(units))
            rows = con.execute(
                f"SELECT unit, lane, fence FROM lane_claim WHERE unit IN ({marks})",
                units).fetchall()
            cur = con.execute(f"DELETE FROM lane_claim WHERE unit IN ({marks})", units)
        elif lane:
            rows = con.execute(
                "SELECT unit, lane, fence FROM lane_claim WHERE lane=?", (lane,)).fetchall()
            cur = con.execute("DELETE FROM lane_claim WHERE lane=?", (lane,))
        else:
            raise ValueError("need units or lane")
        for u, l, f in rows:
            _event(con, u, l or (lane or "?"), "released", fence=f)
        reopened = _reopen_after_release(con, [r[0] for r in rows])
        con.commit()
        return {"released": cur.rowcount, "reopened": reopened}
    finally:
        con.close()


def lane_reap() -> dict:
    """Free expired leases and tell the holders and the new owners nothing was lost silently.

    A lease is expired when `expires_at` passed AND the beat is older than the lease: a
    heartbeat that arrives just after expiry has already renewed it (lane_claim with the same
    token), so this only removes genuinely silent claims.
    """
    now = time.time()
    con = _claims_conn()
    released = []
    try:
        rows = con.execute(
            "SELECT unit, lane, ts, ttl, expires_at, beat, token, fence FROM lane_claim"
        ).fetchall()
        for r in rows:
            unit, lane, _ts, _ttl, exp, beat, _tok, fence = r
            if now < (exp or 0):
                continue
            if now - (beat or 0) < BEAT_STALE_MINUTES * 60:
                continue  # beat is recent: alive, just slow to renew
            con.execute("DELETE FROM lane_claim WHERE unit=? AND fence=?", (unit, fence))
            _event(con, unit, lane or "?", "expired", "reaped", fence)
            if lane:
                _notice(con, lane, "expired", unit,
                        f"your lease on {unit} expired and was released; nobody has taken it - "
                        f"lane_claim with your token restores the same fence if you are still "
                        f"working")
            released.append(unit)
        reopened = _reopen_after_release(con, released)
        con.commit()
    finally:
        con.close()
    return {"released": released, "count": len(released), "reopened": reopened}


def lane_claims(lane: str | None = None) -> dict:
    """Every claim with its verdict (live / idle / expired), fence and beat age."""
    now = time.time()
    con = _claims_conn()
    try:
        sql = ("SELECT unit, lane, ts, ttl, expires_at, beat, token, fence FROM lane_claim")
        args: list = []
        if lane:
            sql += " WHERE lane=?"
            args.append(lane)
        rows = con.execute(sql, args).fetchall()
    finally:
        con.close()
    out = []
    for r in rows:
        out.append({"unit": r[0], "lane": r[1], "verdict": _verdict(r, now),
                    "age_hours": round((now - (r[2] or now)) / 3600, 2),
                    "beat_age_minutes": round((now - (r[5] or 0)) / 60, 1),
                    "expires_in_minutes": round(((r[4] or 0) - now) / 60, 1),
                    "fence": r[7]})
    order = {"expired": 0, "idle": 1, "live": 2}
    out.sort(key=lambda r: (order.get(r["verdict"], 3), r["unit"]))
    return {"lane": lane, "count": len(out),
            "expired": sum(1 for r in out if r["verdict"] == "expired"),
            "claims": out}


def lane_dispatch(limit: int = 5, module: str | None = None,
                  lane: str | None = None) -> dict:
    """Hand out the next units: frontier rank, minus live leases, claimed atomically."""
    import importlib  # noqa: PLC0415
    fr = importlib.import_module("frontier").frontier(max(limit * 4, 12), module, False)
    units = [u["unit"] for u in fr.get("units", [])]
    if not units:
        return {"granted": [], "denied": [], "reason": "frontier is empty"}
    if not lane:
        return {"candidates": units[:limit], "note": "pass lane to claim them atomically"}
    got = lane_claim(units[:limit], lane)
    return {"lane": lane, "granted": got["granted"], "denied": got["denied"],
            "ranked": units[:limit]}


# ---------------------------------------------------------------- manifest_lint

# One list, one reason: `unit_sections.verdict` refuses these too, so a lane can no longer be
# told "image_safe: true" by one gate and "known link-unfaithful" by the next.
try:
    from unit_sections import KNOWN_BUILD_BREAKING as _KBB
    KNOWN_BAD = set(_KBB)
except Exception:  # noqa: BLE001
    KNOWN_BAD = {"main:auto_03_801ED3EC_text"}


def _row_backed(row: dict, unit: str) -> bool:
    """Does a recorded measurement exist for this row's exact body and recipe?

    Not a verdict - lint stays advisory - but a green row with no measurement anywhere is an
    assertion, not a result (lane166 #469).
    """
    import hashlib as _h  # noqa: PLC0415
    try:
        src = Path(row.get("src") or "")
        if not src.is_absolute():
            src = paths.ROOT / src
        if not src.is_file():
            return False
        sha = _h.sha1(src.read_bytes()).hexdigest()
        con = sqlite3.connect(paths.ROOT / "scratch" / "data" / "project.db", timeout=120)
        try:
            hit = con.execute("SELECT 1 FROM body_measure WHERE unit=? AND sha1=? LIMIT 1",
                              (unit, sha)).fetchone()
            if hit:
                return True
            hit = con.execute("SELECT 1 FROM candidate WHERE unit=? AND sha1=? LIMIT 1",
                              (unit, sha)).fetchone()
            return bool(hit)
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - a missing DB must not fail lint
        return True


def manifest_lint(manifest: str | None = None, lane: str | None = None,
                  path: str | None = None) -> dict:
    """Check a manifest before it costs a screen: duplicates, stale rows, claims, bad units.

    Every issue names the unit and the reason. `ok` is false when at least one row must be
    removed; warnings (another lane's claim) are reported separately.
    """
    import link_screen as LS  # noqa: PLC0415
    # `path` is what the sibling manifest tools call this argument; accept both.
    manifest = manifest or path
    if not manifest and lane:
        # A lane names itself everywhere else (lane_finish, lane_claim); lint asking for a path
        # the lane does not know is a round trip for nothing (lane30).
        # A lane names itself `lane250` in some calls and `w_lane250` in others; the second
        # spelling turned into scratch/work/w_w_lane250 and failed (lane250 #752).
        _stem = lane if str(lane).startswith("w_") else f"w_{lane}"
        for _g in (paths.ROOT / "scratch" / "work" / _stem / "manifest.json",
                   paths.ROOT / "scratch" / "work" / f"w_{lane}" / "manifest.json"):
            if _g.is_file():
                manifest = str(_g)
                break
    if not manifest:
        raise ValueError("manifest_lint: pass manifest (or path), or lane= whose "
                         "scratch/work/w_<lane>/manifest.json exists")
    p = Path(manifest)
    if not p.is_absolute():
        p = paths.ROOT / p
    if not p.is_file():
        # A lane names its manifest the way it sees it ("w_lane182/manifest.json") and got a
        # bare FileNotFoundError for a file that exists one directory down (lane182 #539).
        cands = [p, paths.ROOT / "scratch" / "work" / p,
                 paths.ROOT / "scratch" / "work" / p.name,
                 paths.ROOT / "scratch" / "work" / p.parent.name / p.name,
                 p / "manifest.json",
                 paths.ROOT / "scratch" / "work" / p / "manifest.json",
                 paths.ROOT / "scratch" / "work" / p.name / "manifest.json"]
        found = next((c for c in cands if c.is_file()), None)
        if found is None:
            raise ValueError(f"manifest_lint: no manifest at {manifest!r}; tried "
                             + ", ".join(str(c.relative_to(paths.ROOT)) if c.is_relative_to(paths.ROOT)
                                         else str(c) for c in cands))
        p = found
    data = json.loads(p.read_text())
    # Lane manifests on disk are not uniform: most are a flat list, but several (including
    # w_near134) are `{"closed": [...]}` / `{"units": [...]}`. Lint refused the documented
    # object shape with "manifest must be a JSON list", which is a schema the lane never saw.
    if isinstance(data, dict):
        rows = data.get("units")
        if rows is None:
            rows = data.get("closed")
        if rows is None:
            # The wave instructions and close_kit both call the row collection `rows`, so a
            # lane that followed them got a bare ValueError with no hint about the accepted
            # keys (lane158 #443). `rows` is an alias, and the error names every key.
            rows = data.get("rows")
        if rows is None:
            raise ValueError(
                "manifest object must carry a 'units', 'closed' or 'rows' array "
                f"(this object has {sorted(data)[:8]})")
    else:
        rows = data
    if not isinstance(rows, list):
        raise ValueError("manifest must be a JSON list or an object with a units/closed/rows "
                         "array")
    now = time.time()
    con = _claims_conn()
    try:
        claims = {r[0]: r for r in con.execute(
            "SELECT unit, lane, ts, ttl, expires_at, beat, token, fence FROM lane_claim")}
    finally:
        con.close()
    matched = set()
    try:
        dbc = sqlite3.connect(paths.ROOT / "scratch" / "data" / "project.db", timeout=120)
        matched = {f"{m}:{n}" for m, n in dbc.execute(
            "SELECT module, name FROM unit WHERE status='matched'")}
        dbc.close()
    except Exception:  # noqa: BLE001
        pass
    errors, warnings, notes = [], [], []
    seen = set()
    clean = []
    for e in rows:
        raw = e.get("unit") or ""
        unit = raw if ":" in raw else f"{e.get('module', 'main')}:{raw}"
        module, _, name = unit.partition(":")
        if unit in seen:
            errors.append({"unit": unit, "reason": "duplicate row in the manifest"})
            continue
        seen.add(unit)
        if unit in matched:
            warnings.append({"unit": unit, "reason": "already matched (preflight will drop it)"})
        if unit in KNOWN_BAD:
            why = ""
            try:
                why = _KBB[unit]
            except Exception:  # noqa: BLE001
                pass
            errors.append({"unit": unit,
                           "reason": "known build-breaking unit" + (f": {why}" if why else "")})
            continue
        if not e.get("src") and not e.get("text"):
            errors.append({"unit": unit, "reason": "no src"})
            continue
        src = Path(e.get("src") or "")
        if not src.is_absolute():
            src = paths.ROOT / src
        if not src.is_file():
            errors.append({"unit": unit, "reason": f"source missing: {e.get('src')}"})
            continue
        if not LS._in_splits(module, name):
            errors.append({"unit": unit, "reason": "not in the current build config"})
            continue
        cl = claims.get(unit)
        if cl:
            verdict = _verdict(cl, now)
            if cl[1] not in (lane, None):
                if verdict == "expired":
                    warnings.append({"unit": unit,
                                     "reason": f"lease held by {cl[1]} EXPIRED - claim it "
                                               f"before working; its holder loses nothing if "
                                               f"it reclaims first"})
                else:
                    warnings.append({"unit": unit,
                                     "reason": f"claimed by lane {cl[1]} ({verdict}, "
                                               f"beat {round((now - (cl[5] or 0)) / 60)}m ago)"})
            row_fence = e.get("fence")
            if row_fence is not None and cl[7] is not None and int(row_fence) != int(cl[7]):
                errors.append({"unit": unit,
                               "reason": f"stale fence {row_fence} (current {cl[7]}): this "
                                         f"body was superseded by a later claim"})
                continue
        fl = e.get("flags")
        if isinstance(fl, list) and fl and not any(str(t).startswith("-O") for t in fl):
            # A row that lists only `-Cpp_exceptions on` verifies under the compiler's default
            # optimisation and fails although the body is exact (lane65's last unit).
            warnings.append({"unit": unit,
                             "reason": "flags has no optimisation token (e.g. -O4,p); the "
                                       "row will be verified under the compiler default and "
                                       "can fail although the body is exact"})
        if isinstance(e.get("flags"), str):
            # lane59 wrote "-O4,p -Cpp_exceptions on" and both of its byte-exact rows were
            # refused with size null and no reason. body_sweep splits the string, but the
            # INSTALL preflight does not, so a row with a string flags verifies here and dies
            # at the gate - an ERROR, not a warning (lane241 #729).
            errors.append({"unit": unit,
                           "reason": "flags is a STRING; pass a list, e.g. [\"-O4,p\", "
                                     "\"-Cpp_exceptions\", \"on\"] - most consumers treat the "
                                     "whole string as ONE flag and the row fails with no size"})
            continue
        # `ok` is the row's own claim. Lint used to copy everything into clean_rows, so a
        # green row for a body whose object was never verified passed lint and only
        # install_manifest caught it (lane166 #469). Ask for the measurement that backs the
        # claim; a row that says ok:false is reported too, because it is not installable.
        if e.get("ok") is False:
            # A lane is REQUIRED to publish an improved-but-unclosed body as ok:false, so
            # warning on the documented shape left no warning-free manifest (lane172 #515).
            # It is still kept out of clean_rows (not installable); the disclosure is a note.
            notes.append({"unit": unit,
                          "reason": "row says ok:false - not installable (kept out of "
                                    "clean_rows); publish it as a handoff with its measured "
                                    "tuple"})
            continue
        if e.get("ok") is True and not _row_backed(e, unit):
            warnings.append({"unit": unit,
                             "reason": "row says ok:true but NO measurement of this exact "
                                       "(src, compiler, flags, post) is recorded - verify it "
                                       "with unit_sections first (install_manifest will "
                                       "refuse an unproven row)"})
        # A post must be a LITERAL fixer chain. `eval "$(python3 ... prepare.json)"` looks fine
        # here and then dies in configure.py, which single-quotes the `$`: /bin/sh sees a
        # literal `$(...)`, the compile aborts, and no image proof report is ever written so
        # the unit is later blamed as NOT-ATTRIBUTABLE (defect #1763, main:fn_801F2518).
        post = e.get("post")
        if isinstance(post, str) and ("$(" in post or "`" in post
                                      or post.lstrip().startswith("eval ")):
            errors.append({"unit": unit,
                           "reason": "post uses shell command substitution/eval; configure.py "
                                     "single-quotes it, the build dies before the image proof, "
                                     "and the unit is misattributed as NOT-ATTRIBUTABLE - write "
                                     "the literal fixer chain instead (defect #1763)"})
            continue
        clean.append(e)
    return {"manifest": str(p), "rows": len(rows), "ok": not errors, "notes": notes,
            "errors": errors, "warnings": warnings,
            "clean_rows": clean}


# ---------------------------------------------------------------- auto_close

def auto_close(unit: str, src: str | None = None, text: str | None = None,
               compiler: str | None = None, flags: list[str] | None = None,
               verify_image: bool = True, diagnose: int = 0,
               renames: dict[str, str] | None = None,
               lane: str | None = None, owner: str | None = None,
               post: str | None = None) -> dict:
    """One advisory pass: stored body -> probe -> planned fixers -> sections -> image proof.

    Returns a manifest-ready entry when the chain verifies, or the exact residual and planned
    fixers when it does not. Never installs and never writes a manifest; `entry.text` can be
    handed to a lane manifest (write it out) when `verified` is true.
    """
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    unit = f"{module}:{name}"
    used = {"body_source": "given"}
    stored_post = ""
    if text is None and src is None:
        import handlers.prototyping as PT  # noqa: PLC0415
        stored = PT.candidate_body(unit, min_pct=0.0, limit=8)
        cands = stored.get("candidates") or []
        if not cands:
            return {"unit": unit, "verified": False,
                    "note": "no stored body and none given; use candidate_body/body_skeleton"}
        # cand_store is ordered by POSITIONAL pct, so rank-1 can be the worse body: auto_close
        # reported a 6 % state for a unit whose frontier body is at 69 % seq (big5). Rank by
        # body_measure.seq_exact when it has the sha1.
        seq_by_sha: dict[str, float] = {}
        post_by_sha: dict[str, str] = {}
        try:
            import reuse as _R  # noqa: PLC0415
            _con = _R.connect()
            try:
                for sha, sq, po in _con.execute(
                        "SELECT sha1, MAX(seq_exact), MAX(post) FROM body_measure "
                        "WHERE unit=? GROUP BY sha1", (unit,)):
                    if sha:
                        if sq is not None:
                            seq_by_sha[sha] = sq
                        if po:
                            post_by_sha[sha] = po
            finally:
                _con.close()
        except Exception:  # noqa: BLE001
            pass
        best = max(cands, key=lambda c: (seq_by_sha.get(c.get("sha1"), -1),
                                         c.get("pct") or -1))
        text = best["src"]
        compiler = compiler or best.get("compiler")
        flags = flags or best.get("flags")
        stored_post = post_by_sha.get(best.get("sha1"), "")
        used = {"body_source": "cand_store", "stored_pct": best.get("pct"),
                "stored_seq_exact": seq_by_sha.get(best.get("sha1")),
                "stored_post": stored_post,
                "stored_suffix": best.get("suffix")}
    body_src = src
    if text is not None:
        body_src = str(_materialise_text(unit, text))
    probe = probe_body(unit, src=body_src, compiler=compiler, flags=flags,
                       diagnose=diagnose)["results"][0]
    if not probe.get("built"):
        return {"unit": unit, "verified": False, "probe": probe, **used}
    plan = post_plan(unit, src=body_src, compiler=compiler, flags=flags,
                     diagnose=diagnose)
    if post:
        # DEFECT #1617: auto_close planned its own fixer subset and could not be handed a
        # chain, yet the canonical chain measured 96.53 seq on the same body where the plan
        # measured 25.50. A caller that already knows the chain (a lane's verified body) must
        # be able to ask auto_close to verify exactly that chain. `post` accepts either a
        # ready command string or a list/order of fixer names (the body_report spelling).
        post_source = "caller"
        chain_steps = None
        plan = {}
        if "tools/" not in post and "$python" not in post and "post_step" not in post:
            import re as _re  # noqa: PLC0415
            _fixes = [seg.strip() for seg in _re.split(r"[,+ ]+", post) if seg.strip()]
            if _fixes:
                chain = post_chain(unit, body_src, _fixes, compiler, flags,
                                   diagnose=diagnose, renames=renames)
                post = chain.get("command") or post
                chain_steps = chain.get("steps")
    else:
        post = plan.get("command") or stored_post
        post_source = "plan" if plan.get("command") else ("stored" if stored_post else "none")
        chain_steps = None
        if post:
            # DEFECT #1068: post_plan can return a plan without the key (a no-op plan), and
            # `plan["planned_fixers"]` then raised KeyError inside a regression check - which the
            # suite reports as neither PASS nor FAIL, so the check's coverage was silently lost.
            chain = post_chain(unit, body_src, plan.get("planned_fixers") or [], compiler, flags,
                               diagnose=diagnose, renames=renames)
            post = chain.get("command") or post
            chain_steps = chain.get("steps")
    sections = U_sections(unit, body_src, compiler, flags, post)
    verified = bool(sections.get("ok"))
    if post_source == "none":
        # An empty post is not stable across calls in the presence of a REGISTERED chain:
        # unit_sections with post="" runs the registered recipe's chain, so "verified with no
        # post" means the registered chain (or a raw match). Say which, so two identical calls
        # returning different `post` values are interpretable (near3 hit this).
        post_source = ("registered chain" if sections.get("registered_post")
                       else "raw (no chain)")
    # A residual class the plan does not map (a reorder that only addr_form_pre/adopt-order
    # fixes, a pool retarget) is exactly what the full canonical chain is for. Try it before
    # reporting failure: auto_close said verified:false for units the canonical chain closes.
    canonical_fallback = None
    # DEFECT #1835: when the caller supplied a prepared chain, `plan` is {} and this fallback
    # ALWAYS fired, replacing the measured tuple with the canonical chain (9.09 instead of the
    # prepared 100). A caller that handed over a chain wants THAT chain verified; report its
    # residual honestly and let it change the chain itself.
    if post_source == "caller":
        canonical_fallback = {"skipped": "caller supplied post; the chain was not substituted"}
    elif not verified and plan.get("planned_fixers") != list(CANONICAL_ORDER):
        chain = post_chain(unit, body_src, list(CANONICAL_ORDER), compiler, flags,
                           diagnose=0)
        alt_post = chain.get("command") or ""
        if alt_post:
            alt = U_sections(unit, body_src, compiler, flags, alt_post)
            if alt.get("ok"):
                canonical_fallback = {"planned": plan.get("planned_fixers"),
                                      "used": list(CANONICAL_ORDER)}
                sections, post, verified = alt, alt_post, True
    image_skipped = ""
    if verified and verify_image:
        entry = {"unit": unit, "src": body_src, "compiler": compiler,
                 "flags": flags or [], "post": post}
        # The nested proof rebuilds the SHARED image. Only the orchestrator may do that: a lane
        # call ran a full rebuild inside the MCP server, which is both against the no-build rule
        # and long enough to drop the transport (that is how this call reported "Connection
        # closed" - defect #253). A lane gets the advisory result with the image step skipped.
        from handlers import buildgate as _BG  # noqa: PLC0415
        if not _BG.is_owner(owner):
            image_skipped = ("image proof is owner-only (it rebuilds the shared tree); "
                             "object-level facts below are complete")
            proof = None
        else:
            proof = image_proof(units=[entry], owner="orchestrator")
            verified = not proof.get("bad")
    else:
        proof = None
    # A manifest row must carry a recipe the installer can reproduce. `entry.compiler` was
    # null and `entry.flags` [] when the caller left them defaulted, so the row could not be
    # pasted into a manifest (lane36).
    try:
        from handlers.lanes import resolve_recipe as _rr  # noqa: PLC0415
        entry_comp, entry_flags = _rr(module, name, compiler, flags)
    except Exception:  # noqa: BLE001
        entry_comp, entry_flags = compiler, flags or []
    return {"unit": unit, "verified": verified, "body_source": used,
            # Two tools measuring the same body can disagree LEGITIMATELY when they apply
            # different post chains: this verdict is unit_sections with `post_used`, while
            # unit_score without an explicit `post` measures the unit's REGISTERED chain
            # (lane197 #607). Say it, and say which post the manifest row must carry.
            "verdict_means": ("verified = unit_sections(ok) with post_used; a measurement "
                              "WITHOUT this post can legitimately disagree - the manifest row "
                              "must carry post_used for the gate to reproduce this verdict"),
            # defect #1868: probe.pct is POSITIONAL text equality measured BEFORE the
            # post chain. On a body where the post fixes a block displacement it can
            # read 5.56 while sections.pct is 100. Put the object-level number and an
            # explicit warning beside it so a caller never mistakes it for the verdict.
            "object_pct": sections.get("pct"),
            "probe_pct_means": ("POSITIONAL .text equality BEFORE post; not the verdict - "
                                "use sections.pct / verified with post_used"),
            "verdict_post": post,
            **({"image_skipped": image_skipped} if image_skipped else {}),
            "post_used": post, "post_source": post_source,
            "recipe": {"compiler": entry_comp, "flags": list(entry_flags or [])},
            "probe": {"pct": probe.get("pct"), "classes": probe.get("classes"),
                      "symtab_equal": probe.get("symtab_equal"),
                      **({"word_guesses": probe["word_guesses"]}
                         if probe.get("word_guesses") else {})},
            "planned_fixers": plan.get("planned_fixers"),
            # An empty plan used to return verified:false with no steps and no reason, which
            # reads like a silent fall-through rather than "the classifier had nothing to
            # propose" (lane175 #511). Say which it is on every response.
            **({"nothing_planned_because": (
                "post_plan proposed no fixer for this residual class; the canonical chain was "
                "tried and did not verify - read `probe.classes`/`sections` and treat this as a "
                "source problem, not a missing step")}
               if not plan.get("planned_fixers") else {}),
            "chain_steps": chain_steps,
            "canonical_fallback": canonical_fallback,
            "post": post,
            "sections": {k: sections.get(k) for k in
                         ("ok", "pct", "sections_match", "reloc_equal", "symtab_equal")},
            "image": proof,
            "entry": ({"unit": unit, "compiler": entry_comp,
                       "flags": list(entry_flags or []),
                       "post": post,
                       "text": (Path(body_src).read_text(errors="replace")
                                if Path(body_src).is_file() else text)}
                      if verified else None)}


def U_sections(unit: str, src: str, compiler: str | None = None,
               flags: list[str] | None = None, post: str = "") -> dict:
    """Thin alias so auto_close does not import units at module load (cycle-free)."""
    from handlers import units as _U  # noqa: PLC0415
    return _U.unit_sections(unit, src, compiler, flags, post)
