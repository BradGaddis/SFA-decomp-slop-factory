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


def variants(text: str, limit: int = 48) -> list[dict]:
    """Every declare-last hoist the block allows, cheapest first."""
    masked = strip_comments(text)
    found = locals_block(text)
    if not found:
        return []
    lines, start, end = found
    types = local_types(lines, start, end)
    body_start = end
    out: list[dict] = []
    seen: set[str] = set()
    n = 0
    for site in sites(lines, body_start):
        expr = site["atom"]
        inferred = infer_type(expr, text, types)
        for typ in type_variants(inferred):
            n += 1
            name = f"tl{n}"
            decl = f"{' ' * 4}{typ} {name};"
            new = list(lines)
            line = lines[site["line"]]
            if site["family"] == "rhs":
                # `lhs = expr;` -> `tl = expr; lhs = tl;` (the temp takes the value's home)
                am = ASSIGN.match(line)
                indent = am.group("indent")
                lhs = am.group("lhs")
                new[site["line"]] = f"{indent}{name} = {expr};\n{indent}{lhs} = {name};"
            else:
                s, e = site["span"]
                stripped = line.strip()
                offset = len(line) - len(line.lstrip())
                indent = line[:offset]
                hoisted = f"{indent}{name} = {expr};"
                rewritten = f"{indent}{stripped[:s]}{name}{stripped[e:]}"
                new[site["line"]] = f"{hoisted}\n{rewritten}"
                # The value is now a live local: every *later* use in this block (and the
                # blocks nested in it) must read the same home, or the compiler keeps the
                # fused expression alive and the declaration has no effect. Stop at the
                # brace that closes the block the hoist lives in.
                base_indent = offset
                for j in range(site["line"] + 1, len(lines)):
                    nxt = lines[j]
                    if not nxt.strip():
                        continue
                    ind = len(nxt) - len(nxt.lstrip())
                    if nxt.lstrip().startswith("}") and ind <= base_indent:
                        break
                    if ind < base_indent:
                        break
                    if expr in nxt:
                        new[j] = nxt.replace(expr, name)
            new.insert(end, decl)
            text2 = "\n".join(new) + ("\n" if text.endswith("\n") else "")
            if text2 in seen:
                continue
            seen.add(text2)
            out.append({"text": text2, "temp": name, "type": typ, "expr": expr,
                        "line": site["line"]})
            if len(out) >= limit:
                return out
    return out


def score_text(module: str, unit: str, text: str, compiler: str, flags: list[str],
               tag: str) -> dict:
    OUT.mkdir(parents=True, exist_ok=True)
    src = OUT / f"{unit}__{tag}.c"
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
    best = {"unit": unit_key, "hit": False, "best": 0.0, "src": str(source)}
    for k, c in enumerate(cands):
        r = score_text(module, unit, c["text"], compiler, flags, f"{k:03d}")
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
    print(json.dumps({"tried": len(results), "hits": len(hits),
                      "bytes": sum(1 for _ in hits)}, indent=1))
    for r in results[:15]:
        print(f"  {r['best']:6.2f} {r['unit']:26s} {r.get('temp','')} {r.get('type','')} "
              f"{r.get('expr','')}"[:150])
    return 0 if hits else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
