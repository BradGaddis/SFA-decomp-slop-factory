#!/usr/bin/env python3
"""Lift an unmatched unit against its translation unit's recovered prelude.

`tools/tu_join.py` says which split units were compiled together and
`tools/tu_decls.py` reconciles their declarations. That gives a *prelude*: the
prototypes, aggregate layouts and object types the TU really had, recovered from
the members that already match. An m2c lift written against that prelude is a
different artifact from one written blind, because m2c decides call arity, call
argument types and object element types from the context header it is handed:

    blind    extern u32 fn_8015D660(u32, u32, u32, f32 x8);   (ctx.h heuristic)
             -> fn_8015D660(0x8000U, M2C_ERROR(...) x10)
    prelude  extern void fn_8015D660(s32);                    (a matched sibling)
             -> fn_8015D660(0x8000)

This tool lifts the same unit both ways, scores both across the compiler matrix,
and records the pair. The comparison is the product; a unit that closes is a
bonus. It also writes the prelude itself, so a hand author starts from the TU's
real declarations instead of guessing them again.

    python3 tools/lift_prelude.py --cluster m9:fn_12_6EFC --lift --score
    python3 tools/lift_prelude.py --units m9:fn_12_96DC --lift --score --db
    python3 tools/lift_prelude.py --sweep --modules m2,m9,m10,m3,m5,m6,mb05 \
        --limit 40 --jobs 6 --db --report

Modes:
    blind     m2c context = build/GF7E01/ctx.h (what lift_batch used)
    prelude   m2c context = the cluster's reconciled prelude + ctx.h fill-in
    prelude-fn  the same with the prelude's object declarations left out
    *-rw      the same lift after the body rewrite: M2C_UNK and extern object
              declarations replaced by what the prelude proves, and callee
              arity repaired from the call site where the context was absent

What the context header may contain is not free: m2c parses it with pycparser,
so a `__declspec(...)` or a preprocessor line makes the *whole* context fail and
m2c emits no body at all, and a typedef given to it in fragments (a per-line
split of a `typedef struct { ... } T;`) makes its scope stack assert. Both read
as "the unit cannot be lifted" rather than "the prelude was malformed", which is
why they are stripped and re-split here.

    python3 tools/lift_prelude.py --report
    python3 tools/lift_prelude.py --manifest /var/tmp/m.json
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sqlite3
import sys
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
CONF = ROOT / "config" / "GF7E01"
OUT = Path("/var/tmp/w_lift2")

COMPILERS = ["GC/1.3.2", "GC/1.3", "GC/1.2.5n", "GC/2.6", "GC/1.0", "GC/1.1p1",
             "GC/3.0a3"]
FLAGSETS = [["-O4,p"], ["-O3,p"], ["-O2,p"], ["-O4,s"],
            ["-O4,p", "-sdata", "0"], ["-O3,p", "-sdata", "0"],
            ["-O4,p", "-fp_contract", "off"], ["-O4,p", "-sdata2", "0"],
            # The per-unit levers this project has measured: a shipped TU that had
            # an asm block in it, a scheduler that keeps a load above the callee
            # saves, and a TU the compiler was not allowed to inline across.
            ["-O4,p", "-opt", "nopeephole"], ["-O4,p", "-schedule", "off"],
            ["-O4,p", "-inline", "off"], ["-O3,s"]]

BASE_TYPES = """typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;
typedef signed long long s64;
typedef float f32;
typedef double f64;
"""

SCHEMA = """
CREATE TABLE IF NOT EXISTS lift_prelude (
    cluster   TEXT NOT NULL,
    unit      TEXT NOT NULL,
    mode      TEXT NOT NULL,
    tag       TEXT NOT NULL DEFAULT '',
    ctx       TEXT NOT NULL,
    compiler  TEXT,
    flags     TEXT,
    pct       REAL,
    exact     INTEGER NOT NULL DEFAULT 0,
    reloc_equal INTEGER NOT NULL DEFAULT 0,
    built     INTEGER NOT NULL DEFAULT 0,
    first_diff TEXT,
    err       TEXT,
    src       TEXT,
    ts        REAL NOT NULL,
    PRIMARY KEY (cluster, unit, mode, tag)
);
CREATE TABLE IF NOT EXISTS lift_prelude_cluster (
    cluster   TEXT PRIMARY KEY,
    module    TEXT NOT NULL,
    units     INTEGER NOT NULL,
    matched   INTEGER NOT NULL,
    unmatched INTEGER NOT NULL,
    decls     INTEGER NOT NULL,
    types     INTEGER NOT NULL,
    ctx       TEXT NOT NULL,
    ts        REAL NOT NULL
);
"""


# ----------------------------------------------------------------- prelude
def cluster_units(name: str) -> list[str]:
    import tu_decls as TD  # noqa: PLC0415 - heavy import, only when needed
    return TD.cluster_members(name)


def unmatched(units: list[str]) -> tuple[list[str], list[str]]:
    """(matched, unmatched) by whether the unit has a reconstructed source."""
    import tu_decls as TD  # noqa: PLC0415
    have, lack = [], []
    for u in units:
        module, _, stem = u.rpartition(":")
        (have if TD.source_of(module or "main", stem) else lack).append(u)
    return have, lack


def prelude(units: list[str], drop: set[str] | None = None) -> tuple[str, dict]:
    """Declarations the TU proves, from its already-matched members.

    Only members with a source contribute, and a symbol the target itself
    defines is excluded: a sibling's *guess* at an unmatched member's signature
    (`extern void fn_12_96DC(void)`, written because the sibling only took its
    address) must not overwrite the arity m2c reads off the target's own body.
    """
    import tu_decls as TD  # noqa: PLC0415
    drop = drop or set()
    members = TD._members(units)
    rc = TD.Reconciler(members, TD.project_definitions())
    rc.run()
    out: list[str] = []
    seen: set[str] = set()
    ntypes = 0
    for m in members:
        for inc in m.pp_includes:
            key = re.sub(r"\s+", " ", inc)
            if key not in seen:
                seen.add(key)
                out.append(inc)
    out.append("")
    for m in members:
        for d in m.types:
            key = re.sub(r"\s+", " ", d.text)
            if key in seen:
                continue
            seen.add(key)
            out.append(d.text)
            out.append("")
            ntypes += 1
    names: set[str] = set()
    ndecls = 0
    for name, sym in rc.by_symbol.items():
        if name in drop:
            continue
        proto = sym.get("prototype")
        if proto is None:
            continue
        out.append(TD.decl_text(proto))
        names.add(name)
        ndecls += 1
    text = "\n".join(out).strip() + "\n"
    return text, {"decls": ndecls, "types": ntypes, "names": sorted(names),
                  "members": [m.stem for m in members]}


DECLSPEC = re.compile(r"__declspec\s*\([^)]*\)\s*")
ATTRIBUTE = re.compile(r"__attribute__\s*\(\([^;]*?\)\)\s*")


def m2c_decl(line: str) -> str:
    """A prelude declaration m2c's context parser accepts.

    m2c parses the context with pycparser, which rejects `__declspec(...)` and
    any preprocessor line; a single one of those makes the whole context fail to
    parse and m2c then emits no body at all. The qualifier only pins the section
    for mwcc, so dropping it costs nothing here.
    """
    return ATTRIBUTE.sub("", DECLSPEC.sub("", line)).strip()


def split_parts(text: str) -> tuple[str, str, str]:
    """(types, objects, functions) of a prelude, as text blocks.

    A typedef spanning lines has to stay one item, so the prelude is split with
    the same brace-aware scanner `tu_decls` uses rather than line by line: a
    per-line split cut `typedef struct { u32 x, y, z; } Vec3;` in half and the
    fragments made m2c's context parser assert.
    """
    import tu_decls as TD  # noqa: PLC0415
    types, objs, funcs = [], [], []
    for _kind, item in TD.scan_items(text):
        s = m2c_decl(item)
        if not s or s.startswith("#"):
            continue
        head = re.match(r"^(?:extern\s+)?([\w \*]+?)\b(\w+)\s*\(", s)
        if s.startswith("extern ") and head and s.endswith(");"):
            funcs.append(s)
        elif s.startswith("extern "):
            objs.append(s)
        elif "typedef" in s or s.startswith("struct ") or s.startswith("union "):
            types.append(s)
        elif head and not s.endswith(";"):
            funcs.append(s)
    return "\n".join(types), "\n".join(objs), "\n".join(funcs)


def context(prelude_text: str, target: str, module: str, stem: str,
            drop: set[str] | None = None, parts: str = "all") -> str:
    """A header m2c can parse: primitives, the prelude, then ctx.h fill-in."""
    import callseq  # noqa: PLC0415 - only needed for the arity repair
    drop = drop or set()
    types, objs, funcs = split_parts(prelude_text)
    body = [types, objs, funcs] if parts == "all" else [types, funcs]
    body = "\n".join(body)
    # A dropped symbol's declaration must leave the body, not just the fill-in:
    # a sibling's guess at the target's signature (`extern void fn_12_96DC(void)`,
    # written because the sibling only stored its address) otherwise replaces the
    # arity m2c reads from the target's own prologue.
    kept, dropped = [], []
    for line in body.splitlines():
        names = re.findall(r"\b(\w+)\s*[\(\[;]", line)
        if line.strip().startswith("extern ") and names and names[-1] in drop:
            dropped.append(line.strip())
            continue
        kept.append(line)
    body = "\n".join(kept)
    covered = set(re.findall(r"\b(fn_[0-9A-Fa-f]+|lbl_[0-9A-Fa-f_]+)\s*[\(\[]", body))
    covered |= set(re.findall(r"\b(fn_[0-9A-Fa-f]+|lbl_[0-9A-Fa-f_]+)\s*;", body))
    covered |= drop
    # Call-site arity: a ctx.h prototype with an absurd arity (an 11-argument
    # leaf that takes r3) turns into ten M2C_ERROR argument slots, which is
    # worse than the arity the caller actually set up.
    site: dict[str, tuple[int, int]] = {}
    asm = M.unit_paths(module, stem)["asm"]
    if asm.is_file():
        for c in callseq.scan(asm):
            g, f = len(c["gpr"]), len(c["fpr"])
            if c["call"] in site:
                g = max(g, site[c["call"]][0])
                f = max(f, site[c["call"]][1])
            site[c["call"]] = (g, f)
    fill: list[str] = []
    ctx = (M.ROOT / "build" / "GF7E01" / "ctx.h")
    if ctx.is_file():
        for line in ctx.read_text().splitlines():
            m = re.match(r"^extern\s+([^;]*?)\b(fn_[0-9A-Fa-f]+)\s*\(([^)]*)\);", line)
            if not m:
                continue
            name = m.group(2)
            if name in covered:
                continue
            params = [p for p in m.group(3).split(",") if p.strip()]
            if len(params) > 6 and name in site:
                g, f = site[name]
                if g + f and g + f < len(params):
                    params = ["u32"] * g + ["f32"] * f
            fill.append(f"extern {m.group(1)}{name}({', '.join(params) or 'void'});")
    return BASE_TYPES + "\n" + body + "\n" + "\n".join(fill) + "\n"


# --------------------------------------------------------------------- lift
def m2c(asm: Path, ctx: Path, gotos: bool = False) -> str:
    cmd = [sys.executable, "-m", "m2c", "-t", "ppc-mwcc", "--valid-syntax",
           "--context", str(ctx)]
    if gotos:
        cmd.append("--gotos-only")
    cmd.append(str(asm))
    proc = M.run(cmd, cwd=str(ROOT), env={**os.environ, "PYTHONPATH": str(ROOT / "tools")})
    text = proc.stdout
    if not text.strip() or "Decompilation failure" in text:
        return ""
    return text


def lift(module: str, stem: str, ctx: Path, work: Path,
         gotos: bool = False) -> str:
    """m2c lift of one unit against one context; augmented with jump tables."""
    asm = M.unit_paths(module, stem)["asm"]
    if not asm.is_file():
        return ""
    text = asm.read_text(errors="replace")
    aug = M.augment_with_jump_tables(text, module)
    if aug != text:
        asm = work / f"{module}__{stem}.lift.s"
        asm.parent.mkdir(parents=True, exist_ok=True)
        asm.write_text(aug)
    out = m2c(asm, ctx, gotos)
    if not out and not gotos:
        out = m2c(asm, ctx, True)
    if not out:
        return ""
    if "#include" not in out:
        out = '#include "types.h"\n\n' + out
    return M.sanitize_source(out, module)


def prelude_decls(text: str) -> tuple[dict[str, str], dict[str, str]]:
    """(object declarations, function declarations) keyed by symbol name."""
    objs, funcs = {}, {}
    for line in text.splitlines():
        line = line.strip()
        if "extern " not in line:
            continue
        m = re.match(r"^(?:__declspec\s*\([^)]*\)\s*)?extern\s+(?:const\s+)?"
                     r"[\w \*]+?\b(\w+)\s*\(([^)]*)\);$", line)
        if m:
            funcs[m.group(1)] = line
            continue
        m = re.match(r"^(?:__declspec\s*\([^)]*\)\s*)?extern\s+(?:const\s+)?"
                     r"[\w \*]+?\b(\w+)((?:\[\d*\])*);$", line)
        if m:
            objs[m.group(1)] = line
    return objs, funcs


def apply_prelude(text: str, prelude_text: str, parts: str = "all",
                  adjust: bool = False) -> tuple[str, list[str]]:
    """Compile the lifted body against the prelude's declarations.

    m2c treats a context declaration as already in scope, so a symbol the prelude
    declares as `const f32 lbl_x[]` is used by the body as an array and never
    declared in the output - which autofix then "repairs" into `extern u32 lbl_x;`
    and the unit stops compiling. The prelude's declaration is the one that must
    reach the object, so it replaces whatever the lift emitted for that symbol.

    `adjust` additionally rewrites the *uses* to match (the edit tu_decls records
    as U1: same address, same load). It is off by default because an array
    decays into an argument, and a blind rewrite there is a guess; the caller
    turns it on only when the declaration-only body does not compile.
    """
    objs, funcs = prelude_decls(prelude_text)
    if parts != "all":
        objs = {}
    notes: list[str] = []
    body_names = set(re.findall(r"\b[A-Za-z_]\w*\b", text))
    kept: list[str] = []
    for line in text.splitlines():
        m = re.match(r"^(?:__declspec\([^)]*\)\s*)?extern\s+[^;]*?\b(\w+)\s*[\(\[]?[^;]*;$",
                     line.strip())
        if m:
            name = m.group(1)
            decl = objs.get(name) or funcs.get(name)
            if decl is not None:
                if line.strip() != decl:
                    notes.append(f"{name}: {line.strip()} -> {decl}")
                continue
        kept.append(line)
    add = [d for n, d in objs.items() if n in body_names]
    add += [d for n, d in funcs.items() if re.search(rf"\b{re.escape(n)}\s*\(", text)]
    head = []
    for i, line in enumerate(kept):
        if line.startswith("#include"):
            head = kept[:i + 1]
            kept = kept[i + 1:]
            break
    body = "\n".join(kept)
    if not adjust:
        text = "\n".join(head + [""] + add + [body]).rstrip() + "\n"
        return re.sub(r"\n{3,}", "\n\n", text), notes
    # The declaration decides how the *use* has to read. m2c typed the symbol
    # from the instruction alone, so a pool literal the prelude declares
    # `const f32 x[]` is used as `x` and a scalar one as `*x`. Adjusting the use
    # is the same edit tu_decls records as U1: same address, same load, and
    # without it the body does not compile against the TU's real declaration.
    for name, decl in objs.items():
        if not re.search(rf"\b{re.escape(name)}\b", body):
            continue
        if "[" in decl:
            pat = re.compile(r"(&)\s*\b%s\b(?!\s*[\[.(])|"
                             r"(?<![\w.>&*])\b%s\b(?!\s*[\[.(])"
                             % (re.escape(name), re.escape(name)))

            def repl(m, n=name):
                return n if m.group(1) else f"{n}[0]"

            body, n = pat.subn(repl, body)
            if n:
                notes.append(f"{name}: {n} use(s) read as {name}[0]")
        else:
            pat = re.compile(r"\*\s*(?:\(\s*)?\b%s\b(?!\s*[\[.(])" % re.escape(name))
            body, n = pat.subn(name, body)
            if n:
                notes.append(f"{name}: {n} deref(s) dropped (scalar in the prelude)")
    text = "\n".join(head + [""] + add + [body]).rstrip() + "\n"
    text = re.sub(r"\n{3,}", "\n\n", text)
    return text, notes


def rewrite(text: str, prelude_text: str, target: str,
            parts: str = "all") -> tuple[str, list[str]]:
    """Replace what the prelude proves about types, and nothing else.

    `M2C_UNK` is m2c saying "I could not tell"; the prelude often can, from the
    callee's prototype (its return type) or an object's declaration. Struct
    member naming is deliberately *not* attempted: `M2C_FIELD(p, u32 *, 0xA8)`
    and `p->field_0xA8` compile to the same `lwz`, so renaming it would not move
    a byte and would hide the delta this tool exists to measure.
    """
    objs, funcs = prelude_decls(prelude_text)
    if parts != "all":
        objs = {}
    notes: list[str] = []
    # 1. an extern object the prelude declares with a type/element the body lost
    for name, decl in objs.items():
        if not re.search(rf"\b{re.escape(name)}\b", text):
            continue
        pat = re.compile(rf"^(extern|__declspec\([^)]*\)\s*extern)\s+[^;\n]*\b"
                         rf"{re.escape(name)}\b[^;\n]*;$", re.M)
        cur = pat.search(text)
        if cur and cur.group(0).strip() == decl:
            continue
        if cur:
            text = pat.sub(decl.replace("\\", "\\\\"), text, count=1)
            notes.append(f"object {name}: {cur.group(0).strip()} -> {decl}")
    # 2. a local whose initialiser is a call with a known return type
    for name, decl in funcs.items():
        m = re.match(r"^extern\s+([\w \*]+?)\s*" + re.escape(name) + r"\(", decl)
        if not m:
            continue
        ret = m.group(1).strip()
        if ret in ("M2C_UNK", "void", "M2C_UNK32"):
            continue
        pat = re.compile(rf"\bM2C_UNK(\s+)(\w+)\s*=\s*{re.escape(name)}\s*\(")
        if pat.search(text):
            text = pat.sub(rf"{ret}\1\2 = {name}(", text)
            notes.append(f"local init from {name} typed {ret}")
    # 3. the target's own parameters: the prelude's arity for it is a sibling's
    #    guess, but when the guess has the arity the body has, its pointer
    #    parameters are better than m2c's `void *` for pointer arithmetic.
    return text, notes


# -------------------------------------------------------------------- score
def post(obj: Path, retail: Path) -> None:
    for tool in ("jumptable_sym.py", "pool_sym.py"):
        t = ROOT / "tools" / tool
        if t.is_file():
            M.run([sys.executable, str(t), str(obj), str(retail)])


def score_text(module: str, stem: str, src: Path, quick: bool = False) -> dict:
    retail = M.unit_paths(module, stem)["retail"]
    obj = src.with_suffix(".o")
    comps = COMPILERS[:2] if quick else COMPILERS
    flagsets = FLAGSETS[:2] if quick else FLAGSETS
    best: dict | None = None
    first_err = ""
    for comp in comps:
        for flags in flagsets:
            ok, log, used = M.build_like_install(src, obj, comp, list(flags), retail)
            if not ok:
                first_err = first_err or log[-400:]
                continue
            post(obj, retail)
            r = M.score(module, stem, obj)
            cand = {"unit": f"{module}:{stem}" if module != "main" else stem,
                    "pct": r.get("pct") or 0.0,
                    "exact": bool(r.get("ok")),
                    "reloc_equal": bool(r.get("reloc_equal")),
                    "extra": r.get("extra") or [],
                    "compiler": comp, "flags": flags, "built": True,
                    "first_diff": str(r.get("first_diff") or "")[:200]}
            if best is None or cand["pct"] > best["pct"]:
                best = cand
            if cand["exact"]:
                return best
    if best is None:
        return {"unit": stem, "pct": 0.0, "exact": False, "built": False,
                "compiler": "", "flags": [], "err": first_err}
    return best


# ------------------------------------------------------------------ driver
def one(job: dict) -> list[dict]:
    """Lift, adapt and score one unit in one mode. Returns one row per mode."""
    module, _, stem = job["unit"].rpartition(":")
    module = module or "main"
    # One directory per (unit, mode): the modes of one unit run concurrently in
    # the pool, and a shared scratch path has a probe file from one mode overwrite
    # the other's mid-compile (which reads as "does not compile").
    work = OUT / "work" / f"{module}__{stem}" / job["mode"]
    work.mkdir(parents=True, exist_ok=True)
    os.environ.setdefault("MWCC_TMP", str(OUT / "tmp"))
    ctx = Path(job["ctx"])
    pre_text = Path(job["prelude"]).read_text() if job.get("use_prelude") else ""
    parts = job.get("parts", "all")
    stem_base = f"{job['cluster'].replace(':', '_')}__{stem}"

    def variant(text: str, adjust: bool) -> str:
        if not text:
            return ""
        if pre_text:
            text, _ = apply_prelude(text, pre_text, parts, adjust)
        if job.get("do_rewrite") and pre_text:
            t2, notes = rewrite(text, pre_text, stem, parts)
            if notes:
                text = t2
        return text

    def compiles(text: str, tag: str) -> bool:
        p = work / f"{stem_base}__{tag}.c"
        p.write_text(text)
        ok, _log = M.build(p, p.with_suffix(".o"), "GC/1.3", ["-O4,p"])
        return ok

    def put(text: str, tag: str) -> Path:
        p = work / f"{job['mode']}.c" if tag == "a" else work / f"{job['mode']}_{tag}.c"
        p.write_text(text)
        return p

    base = lift(module, stem, ctx, work)
    if not base:
        return [dict(cluster=job["cluster"], unit=job["unit"], mode=job["mode"],
                     ctx=str(ctx), pct=0.0, exact=0, built=0,
                     err="lift failed (m2c produced no body)")]
    # The structured body is what the tree should carry, so it is tried first and
    # in preference order. The goto-shaped body is the same machine code with the
    # frame spelled out and only wins when the structured one cannot be measured.
    cands: list[tuple[str, str]] = [("a", variant(base, False))]
    src = put(cands[0][1], "a")
    if not compiles(cands[0][1], "p0"):
        for tag, text in (("b", variant(base, True)),):
            if text and text != cands[0][1]:
                cands.append((tag, text))
        g = lift(module, stem, ctx, work, gotos=True)
        for tag, text in (("g", variant(g, False)), ("ga", variant(g, True))):
            if text and all(text != c[1] for c in cands):
                cands.append((tag, text))
        chosen = next(((t, x) for t, x in cands if compiles(x, f"p{t}")), None)
        if chosen is None:
            fixed = M.autofix_compile(cands[0][1], work=work / f"_autofix_{job['mode']}")
            if fixed:
                cands.insert(0, ("fix", fixed))
                src = put(fixed, "fix")
        else:
            src = put(chosen[1], chosen[0])
    r = score_text(module, stem, src)
    out = [dict(cluster=job["cluster"], unit=job["unit"], mode=job["mode"],
                ctx=str(ctx), pct=r.get("pct", 0.0),
                exact=int(bool(r.get("exact"))),
                reloc_equal=int(bool(r.get("reloc_equal"))),
                built=int(bool(r.get("built"))),
                compiler=r.get("compiler", ""),
                flags=" ".join(r.get("flags") or []),
                first_diff=r.get("first_diff", ""), err=r.get("err", ""),
                src=str(src))]
    return out


def prepare(cluster: str, modes: list[str], do_rewrite: bool) -> list[dict]:
    units = cluster_units(cluster)
    have, lack = unmatched(units)
    module = cluster.split(":", 1)[0]
    jobs = []
    if not have or not lack:
        return []
    drop = {u.rpartition(":")[2] for u in lack}
    pre_dir = OUT / "prel"
    pre_dir.mkdir(parents=True, exist_ok=True)
    pre = pre_dir / f"{cluster.replace(':', '_')}.h"
    text, info = prelude(have, drop)
    pre.write_text(text)
    record_cluster(cluster, module, len(units), len(have), len(lack), info, pre)
    for u in lack:
        _m, _, stem = u.rpartition(":")
        for mode in modes:
            if mode == "blind":
                ctx, rw, use, parts = M.ROOT / "build" / "GF7E01" / "ctx.h", False, False, "all"
            else:
                base = mode[:-3] if mode.endswith("-rw") else mode
                parts = "fn" if base.endswith("-fn") else "all"
                ctx = pre_dir / f"{cluster.replace(':', '_')}__{base}__{stem}.h"
                src_text = pre.read_text() if base.startswith("prelude") else ""
                ctx.write_text(context(src_text, u, module, stem, drop, parts))
                rw = do_rewrite and mode.endswith("-rw")
                use = base == "prelude"
            jobs.append(dict(cluster=cluster, unit=u, mode=mode, ctx=str(ctx),
                             prelude=str(pre), do_rewrite=rw, use_prelude=use,
                             parts=parts))
    return jobs


def target_clusters(modules: list[str]) -> list[str]:
    con = sqlite3.connect(DB)
    out = []
    for (cluster,) in con.execute(
            "select cluster from tu_cluster where unmatched>0 and "
            "text_bytes>unmatched_bytes order by (text_bytes-unmatched_bytes) desc"):
        if modules and cluster.split(":", 1)[0] not in modules:
            continue
        out.append(cluster)
    return out


def record_cluster(cluster, module, n, matched, un, info, path) -> None:
    con = sqlite3.connect(DB)
    con.executescript(SCHEMA)
    con.execute("insert or replace into lift_prelude_cluster values (?,?,?,?,?,?,?,?,?)",
                (cluster, module, n, matched, un, info["decls"], info["types"],
                 str(path), time.time()))
    con.commit()
    con.close()


def record(rows: list[dict], tag: str = "") -> None:
    con = sqlite3.connect(DB)
    con.executescript(SCHEMA)
    now = time.time()
    for r in rows:
        con.execute(
            "insert or replace into lift_prelude (cluster,unit,mode,tag,ctx,compiler,"
            "flags,pct,exact,reloc_equal,built,first_diff,err,src,ts) "
            "values (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
            (r["cluster"], r["unit"], r["mode"], tag, r.get("ctx", ""),
             r.get("compiler", ""), r.get("flags", ""), r.get("pct", 0.0),
             r.get("exact", 0), r.get("reloc_equal", 0), r.get("built", 0),
             r.get("first_diff", ""), r.get("err", ""), r.get("src", ""), now))
    con.commit()
    con.close()


def write_manifest(path: str, tag: str = "") -> int:
    """The exact rows of one tag, as an install manifest.

    One command turns a sweep into an install: every row here is a unit that
    measured byte-exact with equal relocations and no extra sections, which is
    the bar `install_units` verifies again before it touches the tree.
    """
    con = sqlite3.connect(DB)
    con.row_factory = sqlite3.Row
    tag = tag or (con.execute("select max(tag) from lift_prelude").fetchone()[0] or "")
    rows = con.execute(
        "select unit, src, compiler, flags from lift_prelude where tag=? and exact=1 "
        "order by unit", (tag,)).fetchall()
    out = []
    for r in rows:
        src = Path(r["src"])
        if not src.is_file():
            print(f"  {r['unit']}: source missing ({src})")
            continue
        module, _, stem = r["unit"].rpartition(":")
        mw = json.loads((CONF / "unit_mw.json").read_text())
        fl = json.loads((CONF / "unit_flags.json").read_text())
        out.append({"unit": r["unit"], "src": str(src),
                    "compiler": r["compiler"] or mw.get(stem) or "GC/1.3",
                    "flags": (r["flags"].split() if r["flags"] else None)
                    or fl.get(stem) or ["-O4,p"]})
    Path(path).write_text(json.dumps(out, indent=1) + "\n")
    print(f"{len(out)} exact unit(s) -> {path}")
    return 0


def report() -> int:
    con = sqlite3.connect(DB)
    con.row_factory = sqlite3.Row
    tag = con.execute("select max(tag) from lift_prelude").fetchone()[0] or ""
    rows = con.execute("select * from lift_prelude where tag=?", (tag,)).fetchall()
    print(f"# tag={tag}")
    if not rows:
        print("no rows")
        return 0
    by: dict[tuple, dict] = {}
    for r in rows:
        k = (r["cluster"].split(":", 1)[0], r["mode"])
        b = by.setdefault(k, {"n": 0, "built": 0, "exact": 0, "sum": 0.0,
                              "ge90": 0, "ge60": 0, "exact_units": []})
        b["n"] += 1
        b["built"] += bool(r["built"])
        b["exact"] += bool(r["exact"])
        b["sum"] += r["pct"] or 0.0
        b["ge90"] += (r["pct"] or 0) >= 90
        b["ge60"] += (r["pct"] or 0) >= 60
        if r["exact"]:
            b["exact_units"].append(r["unit"])
    lines = []
    for k in sorted(by):
        b = by[k]
        lines.append(f"{k[0]:6s} {k[1]:12s} n={b['n']:4d} built={b['built']:4d} "
                     f"mean={b['sum'] / b['n']:5.1f} "
                     f"mean|built={b['sum'] / max(b['built'], 1):5.1f} "
                     f">=60={b['ge60']:3d} "
                     f">=90={b['ge90']:3d} exact={b['exact']:2d}"
                     + (f"  {','.join(b['exact_units'][:4])}" if b["exact"] else ""))
    # the paired delta: one line per (unit, mode pair) that has a blind row
    pairs: dict[tuple[str, str], dict[str, float]] = {}
    for r in rows:
        pairs.setdefault((r["cluster"], r["unit"]), {})[r["mode"]] = r["pct"] or 0.0
    modes = sorted({m for p in pairs.values() for m in p})
    if "blind" in modes:
        for m in modes:
            if m == "blind":
                continue
            d = [p[m] - p["blind"] for p in pairs.values() if m in p and "blind" in p]
            if not d:
                continue
            better = sum(1 for x in d if x > 1.0)
            worse = sum(1 for x in d if x < -1.0)
            same = len(d) - better - worse
            lines.append(f"delta {m:12s} vs blind: n={len(d)} better={better} "
                         f"worse={worse} same={same} mean={sum(d) / len(d):+.2f}pt "
                         f"max={max(d):+.1f}")
    print("\n".join(lines))
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--cluster", default="")
    ap.add_argument("--units", default="", help="comma-separated module:unit")
    ap.add_argument("--sweep", action="store_true", help="every mixed cluster")
    ap.add_argument("--modules", default="m2,m9,m10,m3,m5,m6,mb05")
    ap.add_argument("--limit", type=int, default=0, help="cluster limit when sweeping")
    ap.add_argument("--modes", default="blind,prelude,prelude-rw")
    ap.add_argument("--lift", action="store_true")
    ap.add_argument("--score", action="store_true")
    ap.add_argument("--rewrite", action="store_true")
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--db", action="store_true")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--manifest", default="", help="write the byte-exact rows of "
                    "this tag as a tools/install_units.py manifest")
    ap.add_argument("--tag", default="", help="label this run so a revised pipeline "
                    "can be compared against the one it replaced")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--json", default="")
    a = ap.parse_args(argv)
    OUT.mkdir(parents=True, exist_ok=True)
    if a.manifest:
        return write_manifest(a.manifest, a.tag)
    if a.report:
        return report()
    modes = [m.strip() for m in a.modes.split(",") if m.strip()]
    clusters: list[str] = []
    if a.units:
        con = sqlite3.connect(DB)
        for u in a.units.split(","):
            u = u.strip()
            rows = con.execute("select cluster,units from tu_cluster").fetchall()
            hit = [c for c, js in rows if u in json.loads(js)]
            if hit:
                clusters.append(hit[0])
            else:
                print(f"  {u}: not in any cluster")
    elif a.cluster:
        clusters = [a.cluster]
    elif a.sweep:
        modules = [m for m in a.modules.split(",") if m]
        clusters = target_clusters(modules)
        if a.limit:
            clusters = clusters[:a.limit]
    else:
        ap.error("give --cluster, --units or --sweep")
    jobs: list[dict] = []
    for c in clusters:
        js = prepare(c, modes, a.rewrite)
        if not js:
            print(f"  {c}: skipped (needs both a matched and an unmatched member)")
        jobs.extend(js)
    print(f"{len(clusters)} cluster(s), {len(jobs)} lift(s)")
    if a.dry_run or not (a.lift or a.score):
        for j in jobs:
            print(f"  {j['unit']:22s} {j['mode']:12s} {j['ctx']}")
        return 0
    t0 = time.time()
    rows: list[dict] = []
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for res in pool.map(one, jobs, chunksize=1):
            for r in res:
                rows.append(r)
                print(f"  {r['unit']:22s} {r['mode']:12s} "
                      f"{r['pct']:5.1f}% {'exact' if r['exact'] else ''}")
            if a.db and len(rows) >= 40:
                record(rows, a.tag)
                rows = []
    if rows and a.db:
        record(rows, a.tag)
    if a.json:
        Path(a.json).write_text(json.dumps(rows, indent=1))
    print(f"{len(jobs)} lifts in {time.time() - t0:.0f}s")
    return report() if a.db else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
