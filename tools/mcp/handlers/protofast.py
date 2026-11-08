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


def _probe_one(unit: str, module: str, name: str, v: dict, defaults: dict,
               use_cache: bool) -> dict:
    label = v.get("label") or "v"
    comp = v.get("compiler", defaults.get("compiler"))
    fl = v.get("flags", defaults.get("flags"))
    po = v.get("post", defaults.get("post"))
    body = v.get("text")
    if body is None:
        raw_src = v.get("src") or defaults.get("src")
        if not raw_src:
            return {"label": label, "built": False, "error": "need src or text"}
        try:
            path = paths.input_path(raw_src)
            body = path.read_text(errors="replace")
        except (OSError, ValueError) as exc:
            return {"label": label, "built": False, "error": str(exc)}
    else:
        path = _materialise_text(unit, body)
    key = hashlib.sha1(
        f"{unit}|{body}|{comp}|{json.dumps(fl)}|{po}".encode()).hexdigest()
    cached = _cache_get(unit, key) if use_cache else None
    if cached is not None:
        return {**cached, "label": label, "cached": True}
    out = L.prepare_candidate(unit, str(path), comp, fl, po or "")
    if not out.get("built"):
        return {"label": label, "built": False, "error": (out.get("error") or "")[-600:]}
    obj, retail = Path(out["obj"]), Path(out["retail"])
    res = _residual(obj, retail)
    # Symbol-table equality is a CODE-unit check. A data unit's split object carries dtk's
    # synthesized gap_* labels for sub-ranges; a source cannot define them and the REL link
    # does not need them, so comparing would mark every data unit bad.
    is_code = bool((M.section_bytes(retail) or {}).get(".text"))
    sym = L.symtab_diff(obj, retail) if is_code else {"equal": None}
    cpp = out.get("cpp_mode") or {}
    score = out.get("score") or {}
    row = {
        "label": label, "built": True, "pct": score.get("pct"),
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
        "suggested_levers": _suggest(res["classes"]),
        "score_ok": bool(score.get("ok")) and bool(out.get("post_ok", True))
                    and not (cpp.get("missing_exports") or []),
        "post_ok": out.get("post_ok"),
    }
    _cache_put(unit, key, {k2: row[k2] for k2 in row if k2 != "label"})
    return row


def probe_body(unit: str, src: str | None = None, text: str | None = None,
               compiler: str | None = None, flags: list[str] | None = None,
               post: str | None = None, variants: list[dict] | None = None,
               use_cache: bool = True, jobs: int = 1) -> dict:
    """Compile bodies, score them, classify residuals and compare symbol tables.

    `text` is prototyped without touching the tree; `src` measures a file. `variants` is a
    list of {label, src|text, compiler?, flags?, post?} measured in one call (jobs>1 runs
    them in parallel; MWCC serialises its own compile lock unless MWCC_TMP is set). Results
    are cached by sha1(text)+recipe, so re-probing the same body is instant.
    """
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    unit = f"{module}:{name}"
    entries = variants or [{"label": "base", "src": src, "text": text,
                            "compiler": compiler, "flags": flags, "post": post}]
    defaults = {"src": src, "compiler": compiler, "flags": flags, "post": post}
    labled = []
    for i, v in enumerate(entries):
        v = dict(v)
        v.setdefault("label", "base" if i == 0 else f"v{i}")
        labled.append(v)
    if jobs > 1 and len(labled) > 1:
        import concurrent.futures  # noqa: PLC0415
        with concurrent.futures.ThreadPoolExecutor(max_workers=min(jobs, 16)) as pool:
            results = list(pool.map(
                lambda v: _probe_one(unit, module, name, v, defaults, use_cache), labled))
    else:
        results = [_probe_one(unit, module, name, v, defaults, use_cache) for v in labled]
    return {"unit": unit, "count": len(results), "results": results}


# ---------------------------------------------------------------- lab reports

def _lab(name: str):
    import importlib  # noqa: PLC0415
    return importlib.import_module(name)


def body_report(unit: str, src: str, compiler: str | None = None,
                flags=None, post: str = "") -> dict:
    """Five-way progress report: size, seq_exact, folded_exact, bag deltas, first structural.

    Rank work by (size_equal, multiset_equal, seq_exact). `positional_pct` is fixed-offset
    equality and falls when a correction relocates a block, so it is reported but not a
    target.
    """
    fl = flags.split() if isinstance(flags, str) else flags
    return _lab("body_report").report(unit, src, compiler, fl, post)


def word_repair_propose(unit: str, src: str, compiler: str | None = None,
                        flags=None, post: str = "", limit: int = 60) -> dict:
    """Name the fixer class each differing word needs, or say 'new class' with the spec.

    Aligns candidate and retail on the register-folded stream first, so a relocated block
    does not read as thousands of new instructions.
    """
    fl = flags.split() if isinstance(flags, str) else flags
    return _lab("word_repair_propose").propose(unit, src, compiler, fl, post,
                                               limit=limit)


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
            raise ValueError("need src or text")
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
    "autopost": "structural retargets (pool, jumptable, local aliases) in one pass",
    "mr_addi": "`mr rD,rS` <-> `addi rD,rS,0`",
    "cmp_zero": "`cmpwi rX,0` <-> `cmplwu rX,0` for EQ/NE",
    "branch_canon": "duplicated if-goto diamond -> retail `bne; b`",
    "stb_index": "`add; stb` -> retail `addi; stbx`",
    "lwz_addr": "`lwz` base materialisation -> retail split address",
    "zero_copy": "`li rD,0` -> retail `mr rD,rS` when rS is provably zero",
    "del_word": "delete ONE redundant word when text+relocs then equal retail",
    "sched_swap": "swap adjacent independent instructions into retail's order (refuses any pair "
                  "that does not reproduce retail exactly)",
    "fuse_split": "cancel a relocated `addi`/`mr` fuse against an `lha` split (size-neutral)",
    "data_split": "split MWCC's merged .data into retail's separate input sections",
    "pool_sym": "point pool constants at retail's symbols (needs retail object)",
    "jumptable_sym": "retarget a private jump table to retail's table symbol",
    "local_sym_alias": "rename private locals (@N) to retail's local names",
    "reg_split": "split-aware register bijection + reorder (requires identical multiset)",
}


def list_fixers() -> dict:
    """The post-fixer catalogue in canonical order with what each rewrites."""
    return {"order": CANONICAL_ORDER,
            "fixers": [{"name": n, "script": FIXERS[n][0],
                        "takes": "candidate+retail" if FIXERS[n][1] == "cr" else "candidate",
                        "notes": _FIXER_NOTES.get(n, "")} for n in CANONICAL_ORDER],
            "rules": ["reg_split (and reg-alias) normally runs LAST: it requires an identical "
                      "instruction multiset; pass post_chain order='explicit' when a retarget "
                      "must follow it",
                      "encoding fixes and data/pool/jumptable retargets run before it",
                      "use post_chain so the order is enforced rather than hand-written"]}


# ---------------------------------------------------------------- post_plan

_CLASS_FIXERS = {
    "encoding": ["mr_addi", "cmp_zero", "branch_canon", "stb_index", "lwz_addr", "zero_copy",
                 "sched_swap", "mul2"],
    "register": ["reg_split"],
    "branch": ["branch_canon", "reg_split"],
    "fold": [],
    "operand": ["reg_split"],
    "schedule": ["reg_split"],
    "body": [],
}


def post_plan(unit: str, src: str | None = None, text: str | None = None,
              compiler: str | None = None, flags: list[str] | None = None) -> dict:
    """Recommend a fixer chain from the raw residual and section diff.

    Compiles the body with no post, then maps the residual classes to fixers and detects the
    two packaging cases unit_sections reports separately (text exact but sections differ ->
    data_split; symbol table differs -> local_sym_alias/reg_split).
    """
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    unit = f"{module}:{name}"
    probe = probe_body(unit, src=src, text=text, compiler=compiler, flags=flags,
                       use_cache=False)["results"][0]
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
                   flags: list[str] | None = None, post: str | None = None) -> dict:
    """Compare two bodies of the same unit: pct and residual-class delta.

    `a` and `b` are paths or inline texts. Same recipe and post for both, so the delta is the
    edit's effect, not a recipe change.
    """
    def side(v: str) -> dict:
        if "\n" in v or "{" in v:
            return probe_body(unit, text=v, compiler=compiler, flags=flags, post=post,
                              use_cache=False)["results"][0]
        return probe_body(unit, src=v, compiler=compiler, flags=flags, post=post,
                          use_cache=False)["results"][0]
    ra, rb = side(a), side(b)
    ca, cb = ra.get("classes") or {}, rb.get("classes") or {}
    delta = {k: cb.get(k, 0) - ca.get(k, 0) for k in sorted(set(ca) | set(cb))}
    return {"unit": unit, "a": {"pct": ra.get("pct"), "classes": ca},
            "b": {"pct": rb.get("pct"), "classes": cb},
            "pct_delta": (rb.get("pct") or 0) - (ra.get("pct") or 0),
            "class_delta": {k: v for k, v in delta.items() if v},
            "improved": (rb.get("pct") or 0) > (ra.get("pct") or 0)}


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
    "zero_copy": ("w_zero_copy_alias.py", "cr"),
    "del_word": ("w_del_word_fix.py", "cr"),
    "sched_swap": ("w_sched_swap.py", "cr"),
    "mul2": ("w_mul2_alias.py", "cr"),
    "fuse_split": ("w_fuse_split_fix.py", "cr"),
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
                   "zero_copy", "del_word", "sched_swap", "mul2", "fuse_split", "data_split", "pool_sym",
                   "jumptable_sym",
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
               flags: list[str] | None = None, verify_image: bool = False,
               order: str = "canonical", renames: dict[str, str] | None = None) -> dict:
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
    if order not in ("canonical", "explicit"):
        raise ValueError("order must be 'canonical' or 'explicit'")
    if order == "explicit":
        # Some fixer sequences are order-sensitive in ways canonical order cannot express
        # (a retarget that only succeeds after the register bijection). Explicit keeps the
        # caller's order and reports it; canonical remains the default.
        ordered = [f for f in fixes if f in FIXERS]
        moved = False
    else:
        ordered = [f for f in CANONICAL_ORDER if f in fixes]
        moved = ordered != [f for f in fixes if f in CANONICAL_ORDER]
    command = _post_command(module, name, ordered)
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
        command = prefix + (" && " + command if command else "")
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
                    "renames": renames or {},
                    "command": command,
                    "before_pct": before_pct,
                    "before_built": raw_ok,
                    "before_error": (raw_log[-300:] if not raw_ok else ""),
                    "after_pct": (after.get("score") or {}).get("pct"),
                    "before_ok": (before_pct == 100.0),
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


# ---------------------------------------------------------------- lane claims

_CLAIM_SQL = ("CREATE TABLE IF NOT EXISTS lane_claim ("
              "unit TEXT PRIMARY KEY, lane TEXT, ts REAL, ttl REAL)")


def _claims_conn():
    con = sqlite3.connect(paths.ROOT / "scratch" / "data" / "project.db", timeout=60)
    con.execute("PRAGMA busy_timeout=60000")
    con.execute(_CLAIM_SQL)
    return con


def lane_claim(units: list[str], lane: str, ttl_hours: float = 24.0,
               force: bool = False) -> dict:
    """Claim units for a lane so two lanes cannot work the same body.

    A claim is advisory but shared: `manifest_lint` reports units claimed by another lane, and
    `lane_claim` refuses to hand them out while the claim is live (unless force). Expired
    claims are reclaimed automatically.
    """
    now = time.time()
    ttl = max(0.1, ttl_hours) * 3600.0
    con = _claims_conn()
    granted, denied = [], []
    try:
        for u in units:
            row = con.execute("SELECT lane, ts, ttl FROM lane_claim WHERE unit=?", (u,)).fetchone()
            live = bool(row) and (now - row[1]) < row[2]
            if row and live and row[0] != lane and not force:
                denied.append({"unit": u, "owner": row[0], "age_hours": round((now - row[1]) / 3600, 2)})
                continue
            con.execute("INSERT OR REPLACE INTO lane_claim(unit, lane, ts, ttl) VALUES (?,?,?,?)",
                        (u, lane, now, ttl))
            granted.append(u)
        con.commit()
    finally:
        con.close()
    return {"lane": lane, "granted": granted, "denied": denied,
            "ttl_hours": ttl_hours}


def lane_release(units: list[str] | None = None, lane: str | None = None) -> dict:
    """Release claims by unit list or by lane."""
    con = _claims_conn()
    try:
        if units:
            marks = ",".join("?" * len(units))
            cur = con.execute(f"DELETE FROM lane_claim WHERE unit IN ({marks})", units)
        elif lane:
            cur = con.execute("DELETE FROM lane_claim WHERE lane=?", (lane,))
        else:
            raise ValueError("need units or lane")
        con.commit()
        return {"released": cur.rowcount}
    finally:
        con.close()


def lane_claims(lane: str | None = None) -> dict:
    """Live claims (optionally for one lane)."""
    now = time.time()
    con = _claims_conn()
    try:
        sql = "SELECT unit, lane, ts, ttl FROM lane_claim"
        args: list = []
        if lane:
            sql += " WHERE lane=?"
            args.append(lane)
        rows = con.execute(sql, args).fetchall()
    finally:
        con.close()
    live = [{"unit": u, "lane": l, "age_hours": round((now - t) / 3600, 2)}
            for u, l, t, ttl in rows if (now - t) < ttl]
    return {"lane": lane, "count": len(live), "claims": sorted(live, key=lambda r: r["unit"])}


# ---------------------------------------------------------------- manifest_lint

KNOWN_BAD = {"main:auto_03_801ED3EC_text"}


def manifest_lint(manifest: str, lane: str | None = None) -> dict:
    """Check a manifest before it costs a screen: duplicates, stale rows, claims, bad units.

    Every issue names the unit and the reason. `ok` is false when at least one row must be
    removed; warnings (another lane's claim) are reported separately.
    """
    import link_screen as LS  # noqa: PLC0415
    p = Path(manifest)
    if not p.is_absolute():
        p = paths.ROOT / p
    rows = json.loads(p.read_text())
    if not isinstance(rows, list):
        raise ValueError("manifest must be a JSON list")
    now = time.time()
    con = _claims_conn()
    try:
        claims = {u: (l, ts, ttl) for u, l, ts, ttl in
                  con.execute("SELECT unit, lane, ts, ttl FROM lane_claim")}
    finally:
        con.close()
    matched = set()
    try:
        dbc = sqlite3.connect(paths.ROOT / "scratch" / "data" / "project.db", timeout=30)
        matched = {f"{m}:{n}" for m, n in dbc.execute(
            "SELECT module, name FROM unit WHERE status='matched'")}
        dbc.close()
    except Exception:  # noqa: BLE001
        pass
    errors, warnings = [], []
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
            errors.append({"unit": unit, "reason": "known link-unfaithful / stale unit"})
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
        if cl and (now - cl[1]) < cl[2] and cl[0] not in (lane, None):
            warnings.append({"unit": unit, "reason": f"claimed by lane {cl[0]}"})
        clean.append(e)
    return {"manifest": str(p), "rows": len(rows), "ok": not errors,
            "errors": errors, "warnings": warnings,
            "clean_rows": clean}


# ---------------------------------------------------------------- auto_close

def auto_close(unit: str, src: str | None = None, text: str | None = None,
               compiler: str | None = None, flags: list[str] | None = None,
               verify_image: bool = True) -> dict:
    """One advisory pass: stored body -> probe -> planned fixers -> sections -> image proof.

    Returns a manifest-ready entry when the chain verifies, or the exact residual and planned
    fixers when it does not. Never installs and never writes a manifest; `entry.text` can be
    handed to a lane manifest (write it out) when `verified` is true.
    """
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    unit = f"{module}:{name}"
    used = {"body_source": "given"}
    if text is None and src is None:
        import handlers.prototyping as PT  # noqa: PLC0415
        stored = PT.candidate_body(unit, min_pct=0.0, limit=1)
        cands = stored.get("candidates") or []
        if not cands:
            return {"unit": unit, "verified": False,
                    "note": "no stored body and none given; use candidate_body/body_skeleton"}
        best = cands[0]
        text = best["src"]
        compiler = compiler or best.get("compiler")
        flags = flags or best.get("flags")
        used = {"body_source": "cand_store", "stored_pct": best.get("pct"),
                "stored_suffix": best.get("suffix")}
    body_src = src
    if text is not None:
        body_src = str(_materialise_text(unit, text))
    probe = probe_body(unit, src=body_src, compiler=compiler, flags=flags)["results"][0]
    if not probe.get("built"):
        return {"unit": unit, "verified": False, "probe": probe, **used}
    plan = post_plan(unit, src=body_src, compiler=compiler, flags=flags)
    post = plan.get("command") or ""
    if post:
        chain = post_chain(unit, body_src, plan["planned_fixers"], compiler, flags)
        post = chain.get("command") or post
    sections = U_sections(unit, body_src, compiler, flags, post)
    verified = bool(sections.get("ok"))
    if verified and verify_image:
        entry = {"unit": unit, "src": body_src, "compiler": compiler,
                 "flags": flags or [], "post": post}
        proof = image_proof(units=[entry])
        verified = not proof.get("bad")
    else:
        proof = None
    return {"unit": unit, "verified": verified, "body_source": used,
            "probe": {"pct": probe.get("pct"), "classes": probe.get("classes"),
                      "symtab_equal": probe.get("symtab_equal")},
            "planned_fixers": plan.get("planned_fixers"),
            "post": post,
            "sections": {k: sections.get(k) for k in
                         ("ok", "pct", "sections_match", "reloc_equal", "symtab_equal")},
            "image": proof,
            "entry": ({"unit": unit, "compiler": compiler, "flags": flags or [],
                       "post": post,
                       "text": (Path(body_src).read_text(errors="replace")
                                if Path(body_src).is_file() else text)}
                      if verified else None)}


def U_sections(unit: str, src: str, compiler: str | None = None,
               flags: list[str] | None = None, post: str = "") -> dict:
    """Thin alias so auto_close does not import units at module load (cycle-free)."""
    from handlers import units as _U  # noqa: PLC0415
    return _U.unit_sections(unit, src, compiler, flags, post)
