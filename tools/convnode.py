#!/usr/bin/env python3
"""Sweep explicit-conversion-node placement to move a value's register home.

The measured rule this tool exists for: Metrowerks hands out r6, r7, r8 ascending
in the order the front end *creates* each value, and an explicit conversion node
derers a value to the END of that order. So `x = (u32)lbl->field;` can move x's
home one register later than `x = lbl->field;` at the same size, the same
instructions and identical relocations. Declaration order is inert, which is why
statement-order and declaration-order sweeps never found it.

    python3 tools/convnode.py --unit main:fn_8019D228 --source cand.c
    python3 tools/convnode.py --unit m8:fn_11_1720 --source cand.c --flag -O4,p \\
        --cast u32 s32 u8 --record
    python3 tools/convnode.py --unit main:fn_X --source cand.c --remove

Every generated variant is (source text, one cast inserted at one expression
span) or (one existing cast deleted). Each is compiled and word-diffed against
retail; the ranking is by words off, so a home move that closes the residual
sorts to the top even when the instruction stream is unchanged.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as D  # noqa: E402

OUT = Path("/var/tmp/w_convnode")

CASTS = {
    # Prefix cast text. `variants()` closes the parenthesis it opens, so the
    # inserted node wraps the *whole* operand: `(u32)(expr)`. A cast written
    # without the closing paren silently produced `(u32) expr)` for every
    # variant, i.e. a compile error for the entire matrix.
    "u32": "(u32)(",
    "s32": "(s32)(",
    "u16": "(u16)(",
    "s16": "(s16)(",
    "u8": "(u8)(",
    "s8": "(s8)(",
    "voidp": "(void *)(",
    "charp": "(char *)(",
    "uint": "(unsigned int)(",
    "u32p": "(void *)(u32)(",
    "s32p": "(void *)(s32)(",
}

OPEN = "(["
CLOSE = ")]"
BIN = ["||", "&&", "|", "^", "&", "==", "!=", "<=", ">=", "<<", ">>",
       "<", ">", "+", "-", "*", "/", "%"]


# --------------------------------------------------------------------------- lexer
TOKEN = re.compile(r"""
    (?P<ws>\s+)
  | (?P<str>"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*')
  | (?P<num>0[xX][0-9a-fA-F]+[uUlL]*|\d+\.?\d*(?:[eE][+-]?\d+)?[fFuUlL]*)
  | (?P<id>[A-Za-z_]\w*)
  | (?P<op><<=|>>=|\.\.\.|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||\+=|-=|\*=|/=|%=|&=|\|=|\^=|[-+*/%<>=!~&|^?:;,.(){}\[\]])
""", re.X)


def lex(text: str) -> list[tuple[str, str, int, int]]:
    """(kind, text, start, end) with comments and preprocessor lines dropped."""
    toks: list[tuple[str, str, int, int]] = []
    i, n = 0, len(text)
    at_line_start = True
    while i < n:
        if at_line_start:
            j = i
            while j < n and text[j] in " \t":
                j += 1
            if j < n and text[j] == "#":  # preprocessor line (with continuations)
                while j < n:
                    if text[j] == "\n" and text[j - 1] != "\\":
                        break
                    j += 1
                i = j
                continue
            at_line_start = False
        if text.startswith("//", i):
            j = text.find("\n", i)
            i = n if j < 0 else j
            continue
        if text.startswith("/*", i):
            j = text.find("*/", i + 2)
            i = n if j < 0 else j + 2
            continue
        m = TOKEN.match(text, i)
        if not m:
            i += 1
            continue
        kind = m.lastgroup
        if kind == "ws":
            if "\n" in m.group():
                at_line_start = True
            i = m.end()
            continue
        if kind == "str":
            toks.append((kind, m.group(), m.start(), m.end()))
            i = m.end()
            continue
        toks.append((kind, m.group(), m.start(), m.end()))
        i = m.end()
    return toks


def body_spans(text: str) -> list[tuple[int, int]]:
    """Statement regions: everything inside a top-level `{ ... }` block, plus the
    file-scope statements between them (declarations, which we skip anyway)."""
    toks = lex(text)
    spans = []
    depth = 0
    start = None
    for kind, tok, s, e in toks:
        if tok == "{":
            if depth == 0:
                start = e
            depth += 1
        elif tok == "}":
            depth -= 1
            if depth == 0 and start is not None:
                spans.append((start, s))
                start = None
    return spans


# --------------------------------------------------------------- expression splitting
def split_top(toks: list[tuple[str, str, int, int]]) -> list[list[tuple[str, str, int, int]]]:
    """Split a token run on depth-0 commas."""
    parts, cur, depth = [], [], 0
    for t in toks:
        if t[1] in OPEN:
            depth += 1
        elif t[1] in CLOSE:
            depth -= 1
        if t[1] == "," and depth == 0:
            parts.append(cur)
            cur = []
            continue
        cur.append(t)
    if cur:
        parts.append(cur)
    return parts


def binary_operands(toks: list[tuple[str, str, int, int]]):
    """Yield (left, right) token runs around each depth-0 binary operator."""
    depth = 0
    for i, t in enumerate(toks):
        if t[1] in OPEN:
            depth += 1
            continue
        if t[1] in CLOSE:
            depth -= 1
            continue
        if depth == 0 and t[1] in BIN and 0 < i < len(toks) - 1:
            # skip unary uses: `*p`, `&x`, `-1`, and pointer declarators
            prev = toks[i - 1][1]
            if t[1] in ("*", "&", "+", "-") and prev in ["(", "[", ",", "=", "?", ":", "!",
                                                         "~", "&&", "||", "<", ">",
                                                         "==", "!=", "<=", ">="]:
                continue
            yield toks[:i], toks[i + 1:]


def statements(span_toks):
    """Yield token runs for each simple statement inside a body region.

    Brace depth is not paren depth: a `;` ends a statement whenever it is outside
    parentheses, at *any* block nesting, which is what makes the statements inside
    an `if { ... }` body reachable at all.
    """
    cur = []
    depth = 0
    for t in span_toks:
        if t[1] in ("{", "}"):
            if cur:
                yield cur
            cur = []
            continue
        if t[1] in OPEN:
            depth += 1
        elif t[1] in CLOSE:
            depth -= 1
        if t[1] == ";" and depth == 0:
            if cur:
                yield cur
            cur = []
            continue
        cur.append(t)
    if cur:
        yield cur


def paren_groups(run):
    """Contents of every parenthesised group in `run`, outermost first."""
    out = []
    i = 0
    n = len(run)
    while i < n:
        if run[i][1] == "(":
            d = 0
            j = i
            while j < n:
                if run[j][1] == "(":
                    d += 1
                elif run[j][1] == ")":
                    d -= 1
                    if d == 0:
                        break
                j += 1
            if j > i + 1:
                out.append(run[i + 1:j])
            i = j + 1
            continue
        i += 1
    return out


def expr_regions(stmt):
    """Every expression region a conversion node could be attached to.

    A value can be created as an assignment right-hand side, a condition, a
    returned value, a call argument, or a parenthesised subexpression of any of
    those; the front end's creation order is what the home follows, so all of
    them are sites. Only whole operands are wrapped: wrapping half a postfix
    chain is not a conversion node the front end would ever see.
    """
    regs: list[tuple[str, int, int]] = []
    seen: set[tuple[int, int]] = set()

    def add(tag, run, depth=0):
        if not run:
            return
        key = (run[0][2], run[-1][3])
        if key not in seen:
            seen.add(key)
            regs.append((tag, key[0], key[1]))
        if depth >= 4:
            return
        parts = split_top(run)
        if len(parts) > 1:
            for part in parts:
                add(tag, part, depth + 1)
            return
        for left, right in binary_operands(run):
            add(f"opL", left, depth + 1)
            add(f"opR", right, depth + 1)
        for grp in paren_groups(run):
            add(f"grp", grp, depth + 1)
        for leaf in primaries(run, tag):
            key2 = (leaf[1], leaf[2])
            if key2 not in seen:
                seen.add(key2)
                regs.append(leaf)

    toks = stmt
    if toks and toks[0][1] == "return":
        add("return", toks[1:])
        return regs
    if toks and toks[0][1] in ("if", "while", "switch", "for"):
        depth = 0
        start = None
        for i, t in enumerate(toks):
            if t[1] == "(":
                depth += 1
                if depth == 1:
                    start = i + 1
            elif t[1] == ")":
                depth -= 1
                if depth == 0 and start is not None:
                    cond = toks[start:i]
                    if toks[0][1] == "for":
                        for k, part in enumerate(split_top(cond)):
                            if k >= 2:
                                add("forstep", part)
                    else:
                        add("cond", cond)
                    break
        return regs
    depth = 0
    eq = None
    for i, t in enumerate(toks):
        if t[1] in OPEN:
            depth += 1
        elif t[1] in CLOSE:
            depth -= 1
        elif t[1] == "=" and depth == 0:
            eq = i
    if eq is not None:
        lhs = toks[:eq]
        name = next((t[1] for t in lhs if t[0] == "id"), "?")
        add(f"rhs:{name}", toks[eq + 1:])
    elif any(x[1] == "(" for x in toks):
        name = next((t[1] for t in toks if t[0] == "id"), "?")
        add(f"call:{name}", toks)
    return regs


def primaries(rhs, name):
    out = []
    depth = 0
    i = 0
    n = len(rhs)
    while i < n:
        t = rhs[i]
        if t[1] in OPEN:
            depth += 1
            i += 1
            continue
        if t[1] in CLOSE:
            depth -= 1
            i += 1
            continue
        if t[0] == "id" and depth == 0:
            j = i
            # extend through postfix chain: ident, ->, ., [ ... ], ( ... )
            while j + 1 < n:
                nx = rhs[j + 1][1]
                if nx in ("->", ".", "["):
                    if nx == "[":
                        k = j + 1
                        d = 0
                        while k < n:
                            if rhs[k][1] == "[":
                                d += 1
                            elif rhs[k][1] == "]":
                                d -= 1
                                if d == 0:
                                    break
                            k += 1
                        j = k
                    else:
                        j += 2
                    continue
                break
            if j > i:
                out.append((f"leaf:{name}", rhs[i][2], rhs[j][3]))
            i = j + 1
            continue
        i += 1
    return out


def sites(text: str) -> list[tuple[str, int, int]]:
    found = []
    for lo, hi in body_spans(text):
        span = text[lo:hi]
        toks = lex(span)
        for stmt in statements(toks):
            for label, s, e in expr_regions(stmt):
                found.append((label, lo + s, lo + e))
    # de-duplicate identical spans, keep first label
    seen = {}
    for label, s, e in found:
        key = (s, e)
        if key in seen:
            if len(label) < len(seen[key]):
                seen[key] = label
        else:
            seen[key] = label
    return [(lab, s, e) for (s, e), lab in seen.items()]


def existing_casts(text: str) -> list[tuple[str, int, int, int]]:
    """(cast_text, start, end_of_cast_tokens, end_of_operand) for removable casts."""
    out = []
    rx = re.compile(r"\(\s*(u8|u16|u32|s8|s16|s32|unsigned int|int|void|char)\s*\*?\s*\)\s*")
    for m in rx.finditer(text):
        out.append((m.group(0).strip(), m.start(), m.end()))
    return out


def operand_end(text: str, pos: int) -> int:
    """End of the primary that follows a prefix cast starting at pos."""
    n = len(text)
    j = pos
    while j < n and text[j] in " \t":
        j += 1
    if j < n and text[j] == "(":
        d = 0
        while j < n:
            if text[j] == "(":
                d += 1
            elif text[j] == ")":
                d -= 1
                if d == 0:
                    return j + 1
            j += 1
        return n
    # identifier chain with -> . [] and calls
    start = j
    while j < n:
        if text[j].isalnum() or text[j] in "_":
            j += 1
            continue
        if text.startswith("->", j) or text[j] == ".":
            j += 2 if text[j] == "-" else 1
            continue
        if text[j] == "[":
            d = 0
            while j < n:
                if text[j] == "[":
                    d += 1
                elif text[j] == "]":
                    d -= 1
                    if d == 0:
                        j += 1
                        break
                j += 1
            continue
        if text[j] == "(":
            d = 0
            while j < n:
                if text[j] == "(":
                    d += 1
                elif text[j] == ")":
                    d -= 1
                    if d == 0:
                        j += 1
                        break
                j += 1
            continue
        break
    return j if j > start else start + 1


def variants(text: str, casts: list[str], remove: bool):
    out = []
    for label, s, e in sites(text):
        for c in casts:
            ctext = CASTS[c]
            new = text[:s] + ctext + text[s:e] + ")" + text[e:]
            out.append({"name": f"add[{c}]{label}@{s}", "text": new, "op": "add",
                        "cast": c, "site": label, "offset": s})
    if remove:
        for ctext, s, e in existing_casts(text):
            end = operand_end(text, e)
            new = text[:s] + text[e:end] + text[end:]
            out.append({"name": f"del[{ctext}]{s}", "text": new, "op": "del",
                        "cast": ctext, "site": "existing", "offset": s})
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--source", required=True)
    ap.add_argument("--compiler", action="append", default=[],
                    help="repeatable; 'all' sweeps every installed GC/ProDG compiler")
    ap.add_argument("--flag", action="append", default=[])
    ap.add_argument("--profile", action="append", default=[],
                    help="NAME=flag;flag profile to cross with the compilers; "
                         "with --profile only the baseline source is compiled")
    ap.add_argument("--cast", nargs="*", default=["u32", "s32"])
    ap.add_argument("--remove", action="store_true", help="also try deleting existing casts")
    ap.add_argument("--jobs", type=int, default=16)
    ap.add_argument("--top", type=int, default=12)
    ap.add_argument("--keep", help="directory to keep every generated source in")
    ap.add_argument("--variant-dir", action="append", default=[],
                    help="also score every *.c/*.cp in this directory (hand shapes)")
    ap.add_argument("--record", action="store_true")
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)

    module, _, stem = args.unit.rpartition(":")
    if not stem:
        module, stem = "main", args.unit
    retail = Path(M.unit_paths(module, stem)["retail"])
    if not retail.is_file():
        raise SystemExit(f"no retail object for {args.unit}")
    flags = list(args.flag) or ["-O4,p"]
    profiles = [("default", list(flags))]
    for spec in args.profile:
        name, _, body = spec.partition("=")
        # ';' separates flags: ',' is part of `-O4,p` and splitting on it
        # silently turned every profile into `-O4 p`, i.e. a missing-file error
        # that read as a compiler failure.
        profiles.append((name, [x for x in body.split(";") if x]))
    compilers = args.compiler or ["GC/1.3"]
    if "all" in compilers:
        compilers = sorted(p.name for p in (M.COMPILERS / "GC").iterdir() if p.is_dir())
        compilers = [f"GC/{c}" for c in compilers]

    src = Path(args.source)
    text = src.read_text()
    work = OUT / f"{module}_{stem}"
    work.mkdir(parents=True, exist_ok=True)
    os.environ.setdefault("MWCC_TMP", str(OUT / "tmp"))
    (OUT / "tmp").mkdir(parents=True, exist_ok=True)

    base = variants(text, [], False)[:0]
    allv = [{"name": "baseline", "text": text, "op": "base", "cast": "", "site": "",
             "offset": -1}] + variants(text, args.cast, args.remove)
    for d in args.variant_dir:
        for f in sorted(Path(d).glob("*.c")) + sorted(Path(d).glob("*.cp")):
            allv.append({"name": f"file:{f.stem}", "text": f.read_text(), "op": "file",
                         "cast": "", "site": f.stem, "offset": -1,
                         "suffix": f.suffix})

    def one(job):
        idx, compiler, v, prof, pflags = job
        suffix = v.get("suffix") or src.suffix or ".c"
        tag = f"v{idx:05d}_{compiler.replace('/', '_')}_{prof}"
        cpath = work / f"{tag}{suffix}"
        cpath.write_text(v["text"])
        obj = work / f"{tag}.o"
        ok, log = M.build(cpath, obj, compiler, pflags)
        if not ok:  # wibo intermittently aborts one build in a few hundred
            ok, log = M.build(cpath, obj, compiler, pflags)
        if not ok:
            return {**v, "compiler": compiler, "compile": False,
                    "error": " / ".join((log.strip().splitlines() or [""])[-3:])[:240]}
        d = D.diff(obj, retail, 6)
        return {**v, "compiler": compiler, "profile": prof, "flags": pflags,
                "compile": True, "diff": d["difference_count"],
                "bytes": d["candidate_bytes"], "retail_bytes": d["retail_bytes"],
                "size_match": d["size_match"], "reloc": d["relocations_equal"],
                "first": d["first_differences"][:2], "obj": str(obj),
                "cpath": str(cpath)}

    for i, v in enumerate(allv):
        v["i"] = i
    if args.profile:
        allv = allv[:1]
    jobs = [(v["i"], c, v, pn, pf) for v in allv for c in compilers
            for pn, pf in profiles]
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        res = list(pool.map(one, jobs))

    base = next((r for r in res if r["i"] == 0 and r["compiler"] == compilers[0]
                 and r["profile"] == "default"), None)
    if base and base.get("compile"):
        print(f"{args.unit}  baseline({compilers[0]}) diff={base['diff']} "
              f"bytes={base['bytes']}/{base['retail_bytes']} "
              f"reloc={'ok' if base['reloc'] else 'NO'}  "
              f"variants={len(res) - len(compilers)}")
    else:
        print(f"{args.unit}  baseline did not compile")
    fails = [r for r in res if not r.get("compile")]
    if fails:
        print(f"  {len(fails)} build(s) failed, e.g. {fails[0]['compiler']} "
              f"{fails[0].get('profile','')}: {fails[0].get('error','')}")
    res = [r for r in res if r.get("compile")]
    # one line per (variant, compiler) that beats the baseline
    bd = base["diff"] if (base and base.get("compile")) else 1 << 30
    res.sort(key=lambda r: (r["diff"], not r["reloc"], r["name"], r["compiler"]))
    winners = [r for r in res if r["diff"] == 0 and r["reloc"]]
    for r in res[:args.top]:
        mark = " EXACT" if r["diff"] == 0 and r["reloc"] else ""
        print(f"  {r['name']:40s} {r['compiler']:9s} {r['profile']:16s} diff={r['diff']:<3} "
              f"{r['bytes']}/{r['retail_bytes']} "
              f"reloc={'ok' if r['reloc'] else 'NO'}{mark}")
        if r["diff"] <= 1 and r.get("first"):
            for x in r["first"][:2]:
                print(f"      {x['offset']} R {x['retail']}  | C {x['candidate']}")
    if winners:
        print(f"\nwinning sources: {winners[0]['cpath']} ({winners[0]['compiler']})")
    if args.keep:
        keep = Path(args.keep)
        keep.mkdir(parents=True, exist_ok=True)
        for r in res[:max(8, args.top)]:
            (keep / f"{r['name'].replace('/', '_').replace(':', '_')}_{r['compiler'].replace('/','_')}.c").write_text(r["text"])

    if args.record:
        import db
        conn = db.connect()
        db.init(conn)
        now = time.time()
        key = ",".join(flags)
        rows = []
        for r in res:
            rows.append((now, args.unit, r["name"], r["compiler"], key,
                         json.dumps({"op": r["op"], "cast": r["cast"], "site": r["site"],
                                     "offset": r["offset"]}, sort_keys=True),
                         r["diff"], r["bytes"], r["retail_bytes"], int(bool(r["reloc"])),
                         r["cpath"]))
        with conn:
            conn.executemany(
                "INSERT OR REPLACE INTO variant_home (ts, unit, stem, compiler, flags,"
                " homes, diff_words, bytes, retail_bytes, reloc_ok, source)"
                " VALUES (?,?,?,?,?,?,?,?,?,?,?)", rows)
        print(f"recorded {len(rows)} rows in variant_home")
    if args.json:
        print(json.dumps([{k: v for k, v in r.items() if k != "text"} for r in res[:40]],
                         indent=1))
    return 0 if winners else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
