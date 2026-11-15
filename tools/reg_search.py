#!/usr/bin/env python3
"""Register-sourcing search: close near-miss units whose residual is a register permutation.

The decomposition is at the wall: bodies compile to 75-94 % with `reloc_equal=True`, and the
residual is 1-3 words of pure register assignment -- the same instruction with a different
register (`r6/r8/r0`), a materialisation retail folds differently (`addi r4,r5,0x154`), or an
operand flip (`fdivs f1,f1,f0` vs the `f0,f1,f0` every build emits). Nothing that exists
searches this residual:

* `decl_permute` moves leading declarations,
* `stmt_permute` moves statement runs,
* `reg_homes` only *reports* homes.

Those are a *library of transforms*. This tool is the missing *search*: it reads the residual
(not the whole body), composes the transform library mechanically, compiles every candidate the
way an install would (through `prepare_candidate`, under `install_lock`), scores each against the
retail object, keeps the best, and records every candidate so the next wave inherits it instead
of re-searching.

A transform is a source edit the tool can apply without inventing decompilation knowledge. A
transform that fails to close a unit is a finding: it tells the tool what to stop trying.

    python3 tools/reg_search.py --unit m0:fn_4_34C8 --source scratch/work/w_regsearch/src/x.c
    python3 tools/reg_search.py --unit mb01b:fn_15_5698 --source ... --only fdiv_reuse
    python3 tools/reg_search.py --unit main:ddh_cc_write --source ... --budget 60 --emit manifest

Tables in scratch/data/project.db:
    reg_search_run   one row per candidate scored (unit, transforms, pct, residual words, ts)
"""
from __future__ import annotations

import argparse
import itertools
import json
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
DEFAULT_OUT = ROOT / "scratch" / "work" / "w_regsearch"


SCHEMA = """
CREATE TABLE IF NOT EXISTS reg_search_run (
    ts REAL NOT NULL,
    unit TEXT NOT NULL,
    transforms TEXT NOT NULL,
    pct REAL NOT NULL,
    residual_words INTEGER NOT NULL,
    ok INTEGER NOT NULL DEFAULT 0,
    reloc_equal INTEGER NOT NULL DEFAULT 0,
    source TEXT,
    note TEXT
);
CREATE INDEX IF NOT EXISTS reg_search_run_unit ON reg_search_run(unit);
"""


# --------------------------------------------------------------------------- measure / residual

def measure(unit: str, source: str, compiler: str | None, flags: list[str] | None,
            post: str = "") -> dict:
    """Compile and score one candidate the way an install would, under the install lock."""
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    from install_lock import wait_for_install  # noqa: PLC0415
    try:
        with wait_for_install():
            out = prepare_candidate(unit, source, compiler, flags, post)
    except Exception as exc:  # noqa: BLE001 - one bad variant must not kill the search
        # `match.run` decodes subprocess output as utf-8; an mwcc diagnostic that carries a
        # non-utf8 byte raises UnicodeDecodeError out of the whole search. Record it as a
        # candidate that does not compile instead of abandoning the unit.
        return {"built": False, "unit": unit,
                "error": f"measurement raised {type(exc).__name__}: {exc}"[-1200:]}
    if not out.get("built"):
        return {"built": False, "unit": unit, "error": out.get("error", "")[-1200:]}
    score = out.get("score") or {}
    return {
        "built": True, "unit": unit, "module": out.get("module"),
        "compiler": out.get("compiler"), "flags": out.get("flags"),
        "obj": out["obj"], "retail": out["retail"],
        "pct": score.get("pct"), "ok": bool(score.get("ok")),
        "reloc_equal": bool(score.get("reloc_equal")),
        "sections": score.get("sections"), "extra_sections": score.get("extra_sections"),
    }


_REG = re.compile(r"\b(r\d+|f\d+|cr\d+)\b")


def _opcode_and_regs(insn: str) -> tuple[str, list[str]]:
    """('addi', ['r4','r5','0x0']) -> opcode and just the register operands, in order."""
    if not insn:
        return "", []
    op = insn.split()[0]
    return op, _REG.findall(insn[len(op):])


def residual(unit: str, obj: str, retail: str, limit: int = 64) -> dict:
    """The diff facts: where the candidate and retail diverge, per word.

    Returns `facts`: one dict per diverging word with the address, opcode, candidate registers
    and retail registers -- the "read the residual, not the body" contract. `align` is the
    sequence alignment a human needs (which instruction is missing / substituted).
    """
    import insn_diff  # noqa: PLC0415
    d = insn_diff.diff(Path(obj), Path(retail), limit)
    facts = []
    for row in d.get("first_differences", []):
        rop, rregs = _opcode_and_regs(row.get("retail", ""))
        cop, cregs = _opcode_and_regs(row.get("candidate", ""))
        facts.append({
            "address": row.get("offset"),
            "retail_op": rop, "retail_regs": rregs,
            "cand_op": cop, "cand_regs": cregs,
            "reg_delta": [(a, b) for a, b in zip(cregs, rregs) if a != b],
        })
    d["facts"] = facts
    d["align"] = insn_diff.align(Path(obj), Path(retail))
    return d


# --------------------------------------------------------------------------- transform library

def t_fdiv_reuse(text: str) -> list[tuple[str, str]]:
    """Emit the divide as `num = num / den`, so the quotient lands in the dividend's register.

    The named near-miss `fdivs f1,f1,f0` (retail) vs `f0,f1,f0` (every build): a value is
    accumulated with a quotient of two named floats. Writing `x += A / B` folds the quotient
    into a fresh temp (dst=f0); naming the dividend and assigning the quotient back to it
    (`num = num / B`) makes MWCC overwrite the dividend register (dst=f1), which is retail.
    The value is hoisted so the sum keeps the value's register, as retail's body does.
    """
    out: list[tuple[str, str]] = []
    # dst OP= A / B ;   (dst is a `*(f32 *)(base + off)` lvalue)
    pat = re.compile(
        r"(?P<lval>\*\(f32 \*\)\((?P<base>\w+) \+ (?P<off>0x[0-9A-Fa-f]+)\))\s*"
        r"(?P<op>[+\-])=\s*(?P<a>\w+)\s*/\s*(?P<b>\w+)\s*;")
    def repl(m: "re.Match[str]") -> str:
        lval, base, off, op, a, b = (m.group("lval"), m.group("base"), m.group("off"),
                                     m.group("op"), m.group("a"), m.group("b"))
        read = f"*(f32 *)({base} + {off})"
        return (f"{{ f32 num_ = {a}; f32 val_ = {read}; "
                f"num_ = num_ / {b}; val_ = val_ {op} num_; {lval} = val_; }}")
    before = text
    text2 = pat.sub(repl, text)
    if text2 != before:
        out.append(("fdiv_reuse", text2))
    return out


def t_gt_to_ge(text: str) -> list[tuple[str, str]]:
    """Change each `>` to `>=`: the `fcmpo;cror eq,gt,eq;mfcr;extrwi` shape is `>=` only.

    `->` and `>=` are not comparison operators and are left alone; matching them generated
    variants that edited struct arrows and did not compile.
    """
    out: list[tuple[str, str]] = []
    for m in re.finditer(r"(?<![-])>(?!\s*=)", text):
        out.append((f"gt_to_ge@{m.start()}", text[:m.start()] + ">=" + text[m.end():]))
    return out


def t_swap_commutative(text: str) -> list[tuple[str, str]]:
    """Swap the operands of one commutative binary op (`+`, `*`, `==`, `&`, `|`)."""
    out: list[tuple[str, str]] = []
    for op in ("+", "*", "==", "&", "|"):
        exp = re.compile(r"\b([A-Za-z_][\w.\[\]()>-]*)\s*\%s\s*([A-Za-z_][\w.\[\]()>-]*)"
                         % re.escape("\\" + op if op in "+*" else op))
        for m in exp.finditer(text):
            a, b = m.group(1), m.group(2)
            new = text[:m.start()] + f"{b} {op} {a}" + text[m.end():]
            out.append((f"swap_commutative:{a}{op}{b}", new))
    return out


def t_materialise_const(text: str) -> list[tuple[str, str]]:
    """Hoist a repeated materialised constant into a named local declared early.

    A value the source repeats (`lbl_...` read twice) can make retail materialise it once into a
    callee-saved register; naming it as a local changes the home.
    """
    out: list[tuple[str, str]] = []
    # count identifier occurrences inside the first function body
    m = re.search(r"\n\w[\w \*]*\w+\s*\([^;]*\)\s*\{\n(.*)\n\}\s*$", text, re.S)
    if not m:
        return out
    body = m.group(1)
    counts: dict[str, int] = {}
    for ident in re.findall(r"\b(lbl_\w+|fn_\w+)\b", body):
        counts[ident] = counts.get(ident, 0) + 1
    for ident, n in counts.items():
        if n < 2:
            continue
        # declare a pointer local just inside the body and replace the symbol uses
        head_end = text.index("{\n", m.start()) + 2
        new = (text[:head_end] + f"    f32 *hoist_{ident} = (f32 *)&{ident};\n"
               + text[head_end:])
        new = re.sub(rf"\b{ident}\b(?!\s*=)", f"(*hoist_{ident})", new)
        out.append((f"materialise_const:{ident}", new))
    return out


# Declaration and statement permutation, reusing the project's one definition of each.
def t_decl_permute(text: str, cap: int = 24) -> list[tuple[str, str]]:
    try:
        import decl_permute as DP  # noqa: PLC0415
    except Exception:  # noqa: BLE001
        return []
    found = DP.declare_block(text)
    if not found:
        return []
    lines, start, end = found
    decls = [l.strip() for l in lines[start:end]]
    if len(decls) < 2:
        return []
    out = []
    for i, perm in enumerate(itertools.permutations(decls)):
        if i >= cap:
            break
        out.append((f"decl_permute:{'>'.join(p.split()[0] for p in perm)}",
                    "\n".join(lines[:start] + ["    " + p for p in perm] + lines[end:]) + "\n"))
    return out


def t_stmt_permute(text: str, cap: int = 24) -> list[tuple[str, str]]:
    try:
        import stmt_permute as SP  # noqa: PLC0415
    except Exception:  # noqa: BLE001
        return []
    runs = SP.statement_runs(text)
    if not runs:
        return []
    start, end = max(runs, key=lambda r: r[1] - r[0])
    lines = text.splitlines()
    block = [l.strip() for l in lines[start:end]]
    if len(block) < 2:
        return []
    out = []
    for i, order in enumerate(itertools.permutations(block)):
        if i >= cap:
            break
        out.append((f"stmt_permute:{'>'.join(o.split('=')[0].strip()[:8] for o in order)}",
                    "\n".join(lines[:start] + ["    " + s for s in order] + lines[end:]) + "\n"))
    return out


def t_redundant_reload(text: str) -> list[tuple[str, str]]:
    """Add a redundant reload to an empty true arm so a conditional-null block stays non-empty.

    `mb02:fn_16_20D8` closed by writing `if (p) { p = p; }`: retail keeps the null test and a
    (dead) reload in the taken arm, and every build that folds the empty arm away loses the
    block. The edit is a no-op for behaviour and changes only the emitted shape.
    """
    out: list[tuple[str, str]] = []
    pat = re.compile(r"if\s*\((?P<cond>[^)]*)\)\s*\{\s*\}")
    for m in pat.finditer(text):
        cond = m.group("cond")
        ident = re.search(r"[A-Za-z_]\w*", cond)
        if not ident:
            continue
        name = ident.group(0)
        new = text[:m.start()] + f"if ({cond}) {{ {name} = {name}; }}" + text[m.end():]
        out.append((f"redundant_reload:{name}", new))
    return out


def t_macro_predicate(text: str) -> list[tuple[str, str]]:
    """Emit a repeated `static` predicate as a macro; MWCC will not inline the static.

    `mb02:fn_16_24C8` closed when a helper used twice became `#define`. The static form keeps a
    call the retail body does not have; a macro expands at each site, which is retail.
    """
    out: list[tuple[str, str]] = []
    # find `static <type> name(args) { return expr; }` and a call to name elsewhere
    m = re.search(r"static\s+(?:inline\s+)?([A-Za-z_]\w*)\s+([A-Za-z_]\w*)\s*\(([^)]*)\)\s*"
                  r"\{\s*return\s+([^;]+);\s*\}", text)
    if not m:
        return out
    rtype, name, args, expr = m.group(1), m.group(2), m.group(3), m.group(4)
    if len(re.findall(rf"\b{name}\s*\(", text)) < 2:
        return out
    args_used = re.findall(r"[A-Za-z_]\w*", expr)
    macro = f"#define {name}({args}) ({expr})"
    new = text[:m.start()] + macro + text[m.end():]
    out.append((f"macro_predicate:{name}", new))
    return out


def t_reverse_stack_decl(text: str) -> list[tuple[str, str]]:
    """Declare stack objects in reverse order (retail's frame order is the reverse of source).

    `mb10a:fn_18_35C0` closed by sizing the frame from retail and reversing the declaration
    order. This reverses the longest run of array/struct locals; the caller supplies the sizes
    by editing the source first.
    """
    out: list[tuple[str, str]] = []
    lines = text.splitlines()
    decl = re.compile(r"^(\s+)(u8|u16|u32|s8|s16|s32|f32|char)\s+(\w+)\s*\[(\d+)\]\s*;")
    i = 0
    while i < len(lines):
        if decl.match(lines[i]):
            j = i
            run = []
            while j < len(lines) and decl.match(lines[j]):
                run.append(lines[j])
                j += 1
            if len(run) >= 2:
                new = lines[:i] + list(reversed(run)) + lines[j:]
                out.append(("reverse_stack_decl", "\n".join(new) + "\n"))
                break
            i = j
        else:
            i += 1
    return out


# Each entry: (base name, callable(text) -> [(variant_name, new_text)], primary?)
# Ordered so the register-targeting transforms run before the broad permutations: a source
# with many comparison operators would otherwise spend the whole budget on gt_to_ge variants
# and never try the divide transform that actually closes a unit.
TRANSFORMS = {
    "fdiv_reuse":        (t_fdiv_reuse, True),
    "swap_commutative":  (t_swap_commutative, True),
    "gt_to_ge":          (t_gt_to_ge, True),
    "redundant_reload":  (t_redundant_reload, True),
    "macro_predicate":   (t_macro_predicate, True),
    "materialise_const": (t_materialise_const, False),
    "reverse_stack_decl": (t_reverse_stack_decl, False),
    "decl_permute":      (t_decl_permute, True),
    "stmt_permute":      (t_stmt_permute, True),
}
MAX_VARIANTS_PER_TRANSFORM = 6


# --------------------------------------------------------------------------- recording

def _conn() -> sqlite3.Connection:
    conn = sqlite3.connect(DB, timeout=120)
    conn.row_factory = sqlite3.Row
    conn.execute("PRAGMA busy_timeout=120000")
    conn.executescript(SCHEMA)
    conn.commit()
    return conn


def record(conn: sqlite3.Connection, unit: str, transforms: list[str], res: dict,
           source: str, note: str = "") -> None:
    conn.execute(
        "INSERT INTO reg_search_run(ts,unit,transforms,pct,residual_words,ok,reloc_equal,"
        "source,note) VALUES (?,?,?,?,?,?,?,?,?)",
        (time.time(), unit, json.dumps(transforms),
         float(res.get("pct") or 0.0),
         int(res.get("residual_words", -1) if res.get("residual_words") is not None else -1),
         1 if res.get("ok") else 0,
         1 if res.get("reloc_equal") else 0,
         source, note),
    )
    conn.commit()


# --------------------------------------------------------------------------- search

def _safe_name(name: str) -> str:
    return re.sub(r"[^A-Za-z0-9_.-]+", "_", name)[:80]


# Flag sets that move the allocator rather than the body. `-opt nocommonsubs` is the one that
# closed the divide residual on mb01b:fn_15_5698: common-subexpression merging had folded the
# quotient into a fresh temp, and disabling it kept the dividend register. The rest are the
# cheap neighbourhood of the module default. `--scan-flags` tries these on every candidate.
FLAGSETS = [
    [],                                  # the recipe as given
    ["-opt", "nocommonsubs"],
    ["-opt", "noschedule"],
    ["-O3,p"],
    ["-O2,p"],
]


def search(unit: str, source: str, compiler: str | None, flags: list[str] | None,
           budget: int, only: list[str] | None, post: str, out_root: Path,
           quiet: bool = False, scan_flags: bool = False) -> dict:
    """Compose the transform library and keep the best candidate.

    Every transform is tried alone; the winning single transform is then combined with the
    declaration/statement permutations and with each other transform, until `budget` compiles
    are spent. With `scan_flags`, each candidate is also tried under the small flag neighbourhood
    (common-subexpression merging is the allocator lever that closed the divide residual). A
    candidate that fails to compile or regresses is recorded (a failing transform is a finding)
    but kept out of the best row.
    """
    src = Path(source)
    if not src.is_file():
        return {"error": f"source not found: {source}"}
    base_text = src.read_text(errors="replace")
    out_root = Path(out_root)
    out_root.mkdir(parents=True, exist_ok=True)
    conn = _conn()

    names = [n for n in (only or TRANSFORMS) if n in TRANSFORMS]

    def flag_variants():
        for fl in (FLAGSETS if scan_flags else [[]]):
            yield fl

    base = measure(unit, source, compiler, flags, post)
    baseline_words = None
    if base.get("built"):
        resid = residual(unit, base["obj"], base["retail"])
        baseline_words = resid.get("difference_count")
        base["residual_words"] = baseline_words
        base["diff"] = resid
    record(conn, unit, [], base, str(src), "baseline")
    if not quiet:
        print(f"baseline {unit}: {base.get('pct', 0.0):.2f}% residual {baseline_words} words")
        if base.get("built"):
            for f in base["diff"]["facts"][:8]:
                print(f"  {f['address']}  retail {f['retail_op']} {f['retail_regs']}  "
                      f"cand {f['cand_op']} {f['cand_regs']}")

    results: list[dict] = [{"t": [], "pct": base.get("pct", 0.0) if base.get("built") else 0.0,
                            "residual": baseline_words, "res": base, "source": str(src)}]
    spent = 0

    def score_variant(tname: str, text: str, flagset: list[str] | None = None) -> dict | None:
        """Compile one (transform, flagset) pair, score it, record it, return its result row."""
        nonlocal spent
        if spent >= budget:
            return None
        vpath = out_root / "gen" / f"{_safe_name(src.stem)}.{_safe_name(tname)}.c"
        vpath.parent.mkdir(parents=True, exist_ok=True)
        vpath.write_text(text)
        call_flags = flags
        if flagset:
            from match import with_module_flags  # noqa: PLC0415
            call_flags = with_module_flags(unit.rpartition(":")[0], list(flagset))
        res = measure(unit, str(vpath), compiler, call_flags, post)
        spent += 1
        tag = f"{tname}@{'+'.join(flagset) if flagset else 'base'}"
        if not res.get("built"):
            record(conn, unit, [tag], {"ok": False, "pct": 0.0, "reloc_equal": False,
                                       "residual_words": -1}, str(vpath),
                   f"does not compile: {res.get('error', '')[:160]}")
            return None
        resid = residual(unit, res["obj"], res["retail"])
        w = resid.get("difference_count")
        res["residual_words"] = w
        res["diff"] = resid
        res["flags_used"] = res.get("flags")
        record(conn, unit, [tag], res, str(vpath))
        row = {"t": [tag], "pct": res.get("pct", 0.0), "residual": w,
               "res": res, "source": str(vpath), "text": text, "flagset": flagset}
        results.append(row)
        if not quiet:
            print(f"  [{tag}] {res.get('pct', 0.0):.2f}% residual {w}")
        return row

    # pass 1: each transform alone under the recipe as given (breadth before depth)
    for name in names:
        fn, _ = TRANSFORMS[name]
        produced = 0
        for tname, new_text in fn(base_text):
            if spent >= budget or produced >= MAX_VARIANTS_PER_TRANSFORM:
                break
            produced += 1
            score_variant(f"{name}:{tname}", new_text)

    # pass 2: retry the best transform bodies under the flag neighbourhood; the allocator lever
    # (-opt nocommonsubs) is what closed the divide residual on mb01b, and it costs one compile
    # per candidate to discover.
    if scan_flags and spent < budget:
        ranked0 = sorted([r for r in results if r.get("text")],
                         key=lambda r: (r.get("pct") or 0.0, -(r.get("residual") or 9999)),
                         reverse=True)[:4]
        for row in ranked0:
            for fl in FLAGSETS[1:]:
                if spent >= budget:
                    break
                score_variant(row["t"][0], row["text"], fl)

    # pass 3: compose the two best single transforms
    ranked = sorted(results, key=lambda r: (r.get("pct") or 0.0, -(r.get("residual") or 9999)),
                    reverse=True)
    top = [r for r in ranked if r["t"] and r.get("res")]
    if len(top) >= 2 and spent < budget:
        a, b = top[0], top[1]
        ta = TRANSFORMS[a["t"][0].split(":")[0]][0]
        for tn2, txt2 in ta(Path(b["source"]).read_text(errors="replace")):
            if spent >= budget:
                break
            score_variant(f"{a['t'][0]}+{tn2}", txt2)

    conn.close()
    results.sort(key=lambda r: (r.get("pct") or 0.0, -(r.get("residual") or 9999)), reverse=True)
    winner = results[0]
    return {"unit": unit, "best": winner, "baseline_pct": base.get("pct", 0.0),
            "baseline_residual": baseline_words, "spent": spent, "results": results[:20]}


# --------------------------------------------------------------------------- CLI

def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--unit", required=True, help="module:unit whose retail object is the target")
    ap.add_argument("--source", required=True, help="candidate C source to search from")
    ap.add_argument("--compiler", default=None)
    # REMAINDER, because a flag list starts with a dash (`-O4,p`), which argparse reads as
    # another option; nargs="*" rejected the whole call.
    ap.add_argument("--flags", nargs=argparse.REMAINDER, default=None)
    ap.add_argument("--post", default="")
    ap.add_argument("--budget", type=int, default=40, help="max compile+score operations")
    ap.add_argument("--only", nargs="*", default=None, help="restrict to these transforms")
    ap.add_argument("--out", default=str(DEFAULT_OUT), help="directory for generated candidates")
    ap.add_argument("--emit", default="", help="write the best winner to this manifest path")
    ap.add_argument("--scan-flags", action="store_true",
                    help="also try the small flag neighbourhood (-opt nocommonsubs, ...)")
    ap.add_argument("--quiet", action="store_true")
    # DEFECT #1232: `--flags` is REMAINDER, so every token after it - including a later
    # `--post` - is swallowed as a flag and the chain the caller asked for never runs. Pull
    # --post out BEFORE argparse sees the list.
    argv = list(argv)
    post_arg, i = "", 0
    while i < len(argv):
        tok = argv[i]
        if tok == "--post" and i + 1 < len(argv):
            post_arg = argv[i + 1]
            del argv[i:i + 2]
            continue
        if tok.startswith("--post="):
            post_arg = tok.split("=", 1)[1]
            del argv[i]
            continue
        i += 1
    a = ap.parse_args(argv)

    result = search(a.unit, a.source, a.compiler, a.flags, a.budget, a.only,
                    post_arg or a.post, Path(a.out), a.quiet, a.scan_flags)
    if "error" in result:
        print(result["error"], file=sys.stderr)
        return 1
    w = result["best"]
    if not w.get("res"):
        # DEFECT #1232: printing 0.00% for a trial that never produced a usable result reads as
        # "the body is at zero" instead of "nothing measured".
        print(f"\nbest {a.unit}: no usable result - every trial failed to compile or score "
              f"(residual {w.get('residual')}, transforms {w.get('t')})")
        return 1
    print(f"\nbest {a.unit}: {w.get('pct', 0.0):.2f}% residual {w.get('residual')}  "
          f"transforms {w.get('t')}")
    print(f"  source: {w.get('source')}")
    if a.emit and w.get("res"):
        entry = {"unit": a.unit, "src": w["source"],
                 "compiler": a.compiler or w["res"].get("compiler") or "GC/1.3",
                 "flags": (a.flags or w["res"].get("flags") or ["-O4,p"]),
                 "post": post_arg or a.post}
        Path(a.emit).write_text(json.dumps([entry], indent=1) + "\n")
        print(f"  manifest written: {a.emit}")
    return 0 if w.get("res", {}).get("ok") else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
