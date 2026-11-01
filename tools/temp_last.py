#!/usr/bin/env python3
"""Give a value its own local, declared LAST, and re-measure the register home.

`fn_8019A1E0` sat at 96.60% with one register wrong: retail keeps the byte offset of
`arg0->f5C` in a different GPR than the fused address expression produced. Spelling the
value as its own temp local and declaring it *after every other local* moved the home and
made the unit byte-exact. Declaring the same local in positions 0-5 changed nothing, and
`decl_permute`'s 720 orders never produce it because the fix is an inserted declaration
plus a hoisted expression, not a permutation.

Metrowerks hands out callee-saved homes in declaration order from r31 down, so a value
added at the tail of the block is the *last* one considered and takes the next home. That
makes this a mechanical, unit-local lever: for each statement, lift one subexpression into
a new local of the operand's own type and append the declaration.

    python3 tools/temp_last.py --unit main:fn_8019A1E0 --source /var/tmp/x/fn.c \
        --compiler GC/1.3 --flags -O4,p
    python3 tools/temp_last.py --report /var/tmp/w_lever/base_rep.json \
        --min 85 --max 99.999 --manifest /var/tmp/w_lever/last_man.json --jobs 8

A variant is only accepted when it reaches text equality, matching relocations and no
extra section after the build's own post chain -- the same bar `tools/audit_tree.py
--unit` applies. Everything else is recorded with the percentage it reached.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import decl_permute as DP  # noqa: E402

OUT = ROOT / "build" / "scratch" / "temp_last"
POST = ("link_alias.py", "reloc_offset_alias.py", "autopost.py")

KEYWORD = re.compile(r"^\s*(?:if|else|for|while|do|return|switch|case|default|goto|break|"
                     r"continue|\}|\{|#)")
ASSIGN = re.compile(r"^(?P<indent>\s+)(?P<lhs>[A-Za-z_]\w*)\s*=\s*(?P<rhs>.+);$")
MEMBER = re.compile(r"[A-Za-z_]\w*(?:\s*(?:->|\.)\s*\w+)+")
BINOP = re.compile(r"\(?\s*([A-Za-z_]\w*|\d+)\s*(<<|>>|\+|-|\*)\s*([A-Za-z_]\w*|\d+)\s*\)?")
ADDR = re.compile(r"(?:\(\s*[A-Za-z_]\w*\s*\*+\s*\)\s*)?&\s*[A-Za-z_]\w*")
SCALARS = ("u8", "u16", "u32", "u64", "s8", "s16", "s32", "s64", "f32", "f64",
           "int", "unsigned", "float", "char")


def strip_comments(text: str) -> str:
    text = re.sub(r"/\*.*?\*/", lambda m: re.sub(r"[^\n]", " ", m.group(0)), text, flags=re.S)
    return re.sub(r"//[^\n]*", lambda m: " " * len(m.group(0)), text)


def locals_block(text: str) -> tuple[list[str], int, int] | None:
    """The leading declaration block of the first function and its line span."""
    return DP.declare_block(strip_comments(text))


def local_types(lines: list[str], start: int, end: int) -> dict[str, str]:
    """name -> type as written, for every declaration in the block."""
    out: dict[str, str] = {}
    for line in lines[start:end]:
        m = re.match(r"^\s*(?P<type>(?:const\s+|static\s+|volatile\s+|unsigned\s+)*"
                     r"(?:[A-Za-z_]\w*)\s*\**)\s*(?P<rest>\w+.*);$", line)
        if not m:
            continue
        typ = m.group("type").strip()
        for part in m.group("rest").split(","):
            nm = re.match(r"\s*\**\s*(\w+)", part)
            if nm:
                out[nm.group(1)] = typ
    return out


def infer_type(expr: str, text: str, types: dict[str, str]) -> str:
    """The declared type of the value `expr` names, or a scalar fallback."""
    atom = expr.strip().strip("()")
    cast = re.match(r"^\(\s*([A-Za-z_]\w*\s*\*+)\s*\)\s*&", expr.strip())
    if cast:
        return re.sub(r"\s+", "", cast.group(1))
    if expr.strip().startswith("&"):
        return "u32 *"
    mem = MEMBER.search(atom)
    if mem:
        member = re.findall(r"\w+", mem.group(0))[-1]
        # the struct member's own declaration anywhere in this file
        m = re.search(rf"\b([A-Za-z_]\w*)\s+(\**)\s*{re.escape(member)}\s*(?:\[[^\]]*\])*\s*;",
                      strip_comments(text))
        if m:
            return m.group(1) + m.group(2)
    base = re.match(r"\s*\**\s*([A-Za-z_]\w*)", atom)
    if base and base.group(1) in types:
        return types[base.group(1)]
    if re.fullmatch(r"\d+", atom):
        return "s32"
    return "u32"


def type_variants(inferred: str) -> list[str]:
    out = [inferred]
    for t in ("u32", "s32"):
        if t not in out:
            out.append(t)
    if inferred.endswith("*"):
        for t in ("u8*", "u16*"):
            if t not in out:
                out.append(t)
    return out[:4]


def sites(lines: list[str], start: int) -> list[dict]:
    """Candidate hoist points: (line index, atom text, char span) in body order."""
    out: list[dict] = []
    for i in range(start, len(lines)):
        line = lines[i]
        if not line.strip() or KEYWORD.match(line) or not line.rstrip().endswith(";"):
            continue
        if line.count("(") != line.count(")") or "{" in line or "}" in line:
            continue
        body = line.strip()
        for m in MEMBER.finditer(body):
            atom = m.group(0)
            rest = body.replace(atom, "", 1).strip()
            if len(rest) <= 3:
                continue
            out.append({"line": i, "atom": atom, "span": (m.start(), m.end()),
                        "family": "member"})
        for m in BINOP.finditer(body):
            atom = m.group(0).strip()
            rest = body.replace(atom, "", 1).strip()
            if len(rest) <= 3 or not any(c.isalpha() for c in atom):
                continue
            # a match that starts or ends in the middle of a member chain is not an
            # expression: `n * arg0->f0E` must not yield the atom `n * arg0`.
            if body[m.start() - 1:m.start()] in (">", ".", "-"):
                continue
            if body[m.end():m.end() + 2] in ("->", ".") or body[m.end():m.end() + 1] in (".", ">"):
                continue
            out.append({"line": i, "atom": atom, "span": (m.start(), m.end()),
                        "family": "binop"})
        am = ASSIGN.match(line)
        if am and not MEMBER.fullmatch(am.group("rhs").strip()):
            rest = am.group("rhs").strip()
            if any(op in rest for op in "+-*<>|&") and not re.search(r"[=;{}]|\)\s*\(", rest):
                out.append({"line": i, "atom": rest, "span": None, "family": "rhs"})
    return out


def split_body(text: str) -> tuple[str, list[dict], str] | None:
    """(prefix, statements, suffix) for the first brace-delimited function body.

    A statement carries whether it needs a trailing `;` (everything except the text that
    ends with a block's `}`), so the body is rebuilt by concatenation. Splitting inside
    nested blocks matters: the statement that holds a register residual is usually a few
    levels in, and treating a whole `if` block as one unit hides it.
    """
    masked = strip_comments(text)
    depth, body_start = 0, None
    for i, ch in enumerate(masked):
        if ch == "{":
            if depth == 0:
                # a function body: the nearest non-space character before it is ')'. A
                # struct/union body is preceded by an identifier, so this skips the
                # typedefs and struct definitions that begin most of these files.
                k = i - 1
                while k >= 0 and masked[k] in " \t\r\n":
                    k -= 1
                if k >= 0 and masked[k] == ")":
                    body_start = i
                    break
            depth += 1
        elif ch == "}":
            depth = max(0, depth - 1)
    if body_start is None:
        return None
    depth, j = 0, body_start
    while j < len(masked):
        if masked[j] == "{":
            depth += 1
        elif masked[j] == "}":
            depth -= 1
            if depth == 0:
                break
        j += 1
    else:
        return None
    body = text[body_start + 1:j]
    segs: list[dict] = []
    cur: list[str] = []
    par = 0

    def close(semi: bool) -> None:
        s = "".join(cur)
        if s.strip() or not semi:
            segs.append({"text": s, "semi": semi})
        cur.clear()

    for ch in body:
        if ch == "(":
            par += 1
        elif ch == ")":
            par -= 1
        if ch == ";" and par == 0:
            close(True)
            continue
        cur.append(ch)
        if ch == "}" and par == 0:
            close(False)
    close(False)
    return text[:body_start + 1], segs, text[j:]


DECL_STMT = re.compile(r"^\s*(?:(?:const|static|volatile|register|unsigned|signed)\s+)*"
                       r"(?P<type>[A-Za-z_]\w*(?:\s*\*+)?)\s+(?P<decl>\**\s*\w+.*)$")


def decl_of(seg: str) -> tuple[str, str, str] | None:
    """(type, name, initializer) for a declaration statement, else None."""
    body = seg.strip()
    if not body or body.startswith(("if", "for", "while", "return", "switch", "do", "goto")):
        return None
    m = DECL_STMT.match(body)
    if not m or "(" in m.group("decl").split("=")[0]:
        return None
    typ = m.group("type").strip()
    rest = m.group("decl")
    name = re.match(r"\**\s*(\w+)", rest)
    if not name:
        return None
    init = ""
    if "=" in rest:
        init = rest.split("=", 1)[1].strip()
    return typ, name.group(1), init


def variants(text: str, limit: int = 48) -> list[dict]:
    """Every declare-last hoist the body allows, cheapest first (identity is first)."""
    parts = split_body(text)
    out: list[dict] = [{"text": text, "temp": "", "type": "", "expr": "identity", "line": -1}]
    if not parts:
        return out[:limit]
    prefix, segs, suffix = parts

    # leading declarations (with or without initializer) and their types
    types: dict[str, str] = {}
    last_decl = -1
    for i, seg in enumerate(segs):
        d = decl_of(seg["text"])
        if not d:
            if seg["text"].strip():
                break
            continue
        types[d[1]] = d[0]
        last_decl = i
    if last_decl < 0:
        return out[:limit]

    def assemble(segs2: list[dict]) -> str:
        return prefix + "".join(s["text"] + (";" if s["semi"] else "") for s in segs2) + suffix

    seen: set[str] = set()

    def emit(segs2: list[dict], name: str, typ: str, expr: str, line: int) -> None:
        text2 = assemble(segs2)
        if text2 in seen:
            return
        seen.add(text2)
        out.append({"text": text2, "temp": name, "type": typ, "expr": expr, "line": line})

    n = 0
    for i in range(last_decl + 1, len(segs)):
        seg = segs[i]
        stripped = seg["text"].strip()
        if not stripped or not seg["semi"]:
            continue
        if stripped.startswith(("if", "else", "for", "while", "do", "return", "switch",
                                "case", "default", "goto", "break", "continue")):
            continue
        indent = re.search(r"\n([ \t]*)[^\n]*$", "\n" + seg["text"])
        pad = indent.group(1) if indent else "    "
        sites: list[tuple[str, int, int, str]] = []
        for m in MEMBER.finditer(stripped):
            rest = stripped.replace(m.group(0), "", 1).strip()
            if len(rest) <= 3:
                continue
            sites.append((m.group(0), m.start(), m.end(), "member"))
        for m in BINOP.finditer(stripped):
            atom = m.group(0).strip()
            rest = stripped.replace(atom, "", 1).strip()
            if len(rest) <= 3 or not any(c.isalpha() for c in atom):
                continue
            if stripped[m.start() - 1:m.start()] in (">", ".", "-"):
                continue
            if stripped[m.end():m.end() + 2] in ("->", ".") or \
                    stripped[m.end():m.end() + 1] in (".", ">"):
                continue
            sites.append((atom, m.start(), m.end(), "binop"))
        am = ASSIGN.match(seg["text"])
        if am and not MEMBER.fullmatch(am.group("rhs").strip()):
            rest = am.group("rhs").strip()
            if any(op in rest for op in "+-*<>|&") and not re.search(r"[=;{}]|\)\s*\(", rest):
                sites.append((rest, -1, -1, "rhs"))
        # address-of a global: the `lis`/`addi` pair that materialises it is exactly the
        # value whose home the allocator chooses freely (retail r5 where the fused
        # expression lands in r4), so it is the same declare-last lever as a struct member.
        for m in ADDR.finditer(stripped):
            atom = m.group(0).strip()
            rest = stripped.replace(atom, "", 1).strip()
            if len(rest) <= 3:
                continue
            sites.append((atom, m.start(), m.end(), "addr"))
        for expr, s, e, family in sites:
            inferred = infer_type(expr, text, types)
            for typ in type_variants(inferred):
                n += 1
                name = f"tl{n}"
                segs2 = [dict(x) for x in segs]
                if family == "rhs":
                    lhs = ASSIGN.match(seg["text"]).group("lhs")
                    segs2[i]["text"] = (f"{seg['text']}\n{pad}{name} = {expr};\n"
                                        f"{pad}{lhs} = {name}")
                else:
                    offset = len(seg["text"]) - len(seg["text"].lstrip("\n \t"))
                    segs2[i]["text"] = (f"{seg['text'][:offset]}{name} = {expr};\n{pad}"
                                        f"{stripped[:s]}{name}{stripped[e:]}")
                    # every later use in this block reads the same home, because a value
                    # that is re-materialised from the original expression keeps the
                    # fused address and the declaration buys nothing
                    depth = 0
                    for k in range(i + 1, len(segs)):
                        if expr in segs[k]["text"]:
                            segs2[k]["text"] = segs[k]["text"].replace(expr, name)
                        depth += segs[k]["text"].count("{") - segs[k]["text"].count("}")
                        if depth < 0:
                            break
                segs2.insert(last_decl + 1, {"text": f"\n{pad}{typ} {name}", "semi": True})
                emit(segs2, name, typ, expr, i)
                if len(out) >= limit:
                    return out
    return out


def score_text(module: str, unit: str, text: str, compiler: str, flags: list[str],
               tag: str, suffix: str = ".c") -> dict:
    OUT.mkdir(parents=True, exist_ok=True)
    src = OUT / f"{unit}__{tag}{suffix}"
    src.write_text(text)
    obj = OUT / f"{unit}__{tag}.o"
    ok, log = M.build(src, obj, compiler, flags)
    if not ok:
        return {"ok": False, "pct": 0.0, "why": "does not compile", "src": str(src)}
    if not obj.is_file():
        return {"ok": False, "pct": 0.0, "why": "no object", "src": str(src)}
    retail = M.unit_paths(module, unit)["retail"]
    sc = M.score(module, unit, obj, retail)
    if sc["pct"] == 100.0:
        for tool in POST:
            t = ROOT / "tools" / tool
            if t.is_file():
                M.run([sys.executable, str(t), str(obj), str(retail)])
        sc = M.score(module, unit, obj, retail)
    done = (sc["pct"] == 100.0 and sc.get("reloc_equal") and not sc.get("extra_sections"))
    return {"ok": done, "pct": sc["pct"], "reloc_equal": sc.get("reloc_equal"),
            "extra": sc.get("extra_sections"), "src": str(src), "obj": str(obj),
            "why": "" if done else "text/reloc not equal"}


def try_unit(unit_key: str, source: Path, compiler: str, flags: list[str],
             limit: int = 48) -> dict:
    module, _, unit = unit_key.partition(":")
    if not unit:
        module, unit = "main", unit_key
    text = source.read_text(errors="replace")
    if re.search(r"^\s*(?:static\s+)?asm\s", text, re.M):
        return {"unit": unit_key, "hit": False, "why": "asm body", "best": 0.0}
    cands = variants(text, limit)
    suffix = source.suffix if source.suffix in (".c", ".cp", ".cpp", ".cc") else ".c"
    best = {"unit": unit_key, "hit": False, "best": 0.0, "src": str(source)}
    for k, c in enumerate(cands):
        r = score_text(module, unit, c["text"], compiler, flags, f"{k:03d}", suffix)
        if r["pct"] > best["best"]:
            best.update({"best": r["pct"], "src": r["src"], "temp": c["temp"],
                         "type": c["type"], "expr": c["expr"], "line": c["line"],
                         "reloc_equal": r.get("reloc_equal"), "extra": r.get("extra")})
        if r["ok"]:
            best.update({"hit": True, "src": r["src"], "temp": c["temp"],
                         "type": c["type"], "expr": c["expr"], "line": c["line"],
                         "reloc_equal": True, "extra": []})
            break
    return best


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit")
    ap.add_argument("--source")
    ap.add_argument("--compiler", default="")
    ap.add_argument("--flags", default=None,
                    help="compiler flags as one string, e.g. '-O4,p -schedule off'")
    ap.add_argument("--report", help="prior-harvest report JSON to read best sources from")
    ap.add_argument("--min", type=float, default=85.0)
    ap.add_argument("--max", type=float, default=99.999)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--variants", type=int, default=48)
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--manifest", default="")
    ap.add_argument("--json", default="")
    args = ap.parse_args(argv)

    conf = ROOT / "config" / "GF7E01"
    try:
        mw = json.loads((conf / "unit_mw.json").read_text())
        fl = json.loads((conf / "unit_flags.json").read_text())
    except Exception:
        mw, fl = {}, {}

    todo: list[tuple[str, Path, str, list[str]]] = []
    if args.report:
        rows = json.loads(Path(args.report).read_text())
        for r in rows:
            if r.get("hit") or not r.get("src"):
                continue
            if not (args.min <= r["pct"] <= args.max):
                continue
            unit_key = r["unit"]
            module, _, unit = unit_key.partition(":")
            todo.append((unit_key, Path(r["src"]), r.get("compiler") or mw.get(unit) or "GC/1.3",
                         list(r.get("flags") or fl.get(unit) or ["-O4,p"])))
    else:
        if not (args.unit and args.source):
            print("--unit and --source are required without --report", file=sys.stderr)
            return 1
        module, _, unit = args.unit.partition(":")
        todo.append((args.unit, Path(args.source), args.compiler or mw.get(unit) or "GC/1.3",
                     list((args.flags.split() if args.flags else None)
                          or fl.get(unit) or ["-O4,p"])))
    if args.limit:
        todo = todo[: args.limit]
    if not todo:
        print("nothing to do", file=sys.stderr)
        return 1
    print(f"{len(todo)} candidate unit(s) in band", file=sys.stderr)

    def work(item):
        unit_key, src, compiler, flags = item
        res = try_unit(unit_key, src, compiler, flags, args.variants)
        res["compiler"] = compiler
        res["flags"] = flags
        print(f"  {'HIT ' if res.get('hit') else 'miss'} {unit_key:26s} {res['best']:6.2f}"
              f"  {res.get('temp', '')} {res.get('type', '')} {res.get('expr', '')}"[:150],
              flush=True)
        return res

    results = []
    if args.jobs > 1:
        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            for r in pool.map(work, todo):
                results.append(r)
    else:
        results = [work(t) for t in todo]

    hits = [r for r in results if r.get("hit")]
    if args.manifest:
        man = [{"unit": r["unit"], "src": r["src"], "compiler": r["compiler"],
                "flags": r["flags"], "post": ""} for r in hits]
        Path(args.manifest).write_text(json.dumps(man, indent=1) + "\n")
    if args.json:
        Path(args.json).write_text(json.dumps(results, indent=1) + "\n")
    results.sort(key=lambda r: -(r.get("best") or 0))
    hit_bytes = 0
    for r in hits:
        module, _, unit = r["unit"].partition(":")
        try:
            hit_bytes += len(M.section_bytes(M.unit_paths(module or "main", unit)["retail"])
                             .get(".text", b""))
        except Exception:
            pass
    print(json.dumps({"tried": len(results), "hits": len(hits), "bytes": hit_bytes}, indent=1))
    for r in results[:15]:
        print(f"  {r['best']:6.2f} {r['unit']:26s} {r.get('temp','')} {r.get('type','')} "
              f"{r.get('expr','')}"[:150])
    return 0 if hits else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
