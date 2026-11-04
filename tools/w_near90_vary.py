#!/usr/bin/env python3
"""Generate mechanical source variants for a near-miss unit, one lever family at a time.

Every family here is a *minimal text edit*: no rewriting, no re-typing of the body, so a
variant that closes a unit also tells you exactly which lever closed it. Families are the
ones this project has measured:

  declorder   reverse / rotate / swap the declaration block of a function (stack slots and
              caller-saved homes both follow declaration order; retail's slot order is the
              reverse of the declaration order for 4-byte locals)
  init        `T x;` + `x = e;`  <->  `T x = e;`   (moves a load across the zero-init)
  assignorder swap two adjacent simple assignment statements
  ternary     swap the arms of a `?:`
  ifelse      invert `if (c) A else B`  (picks branch layout)
  const       fold a repeated non-volatile load into a named local, and the reverse
  striptemp   remove a copy temp `T t = e; ... t` -> `e` at the uses

    python3 tools/w_near90_vary.py main:fn_X /path/src.c --families declorder,ternary
    # writes /var/tmp/w_near90/work/v/<unit>/<family>-<n>.c and prints a JSON index
"""
from __future__ import annotations

import argparse
import itertools
import json
import re
import sys
from pathlib import Path

WORK = Path("/var/tmp/w_near90/work/v")

DECL = re.compile(r"^(?P<indent>\s{4})(?P<type>(?:const\s+)?[A-Za-z_]\w*(?:\s*\*+\s*|\s+))"
                  r"(?P<name>[A-Za-z_]\w*)(?P<arr>\[[^\]]*\])?;\s*$")
# A function-pointer declaration (`u32 (*fn)(s32);`) has no usable name group above but is
# still a declaration and must keep its place in the run, or one declaration-order probe
# silently degenerates into "no variants" for the whole function.
DECL_ANY = re.compile(r"^\s{4}(?!(?:return|if|else|for|while|do|switch|case|break|continue)\b)"
                      r"[^;{}]+;\s*$")


def lines_of(src: str) -> list[str]:
    return src.splitlines(keepends=True)


def func_blocks(lines: list[str]):
    """Yield (start, end) line indices of each function body (brace depth 0 -> 0)."""
    depth = 0
    start = None
    for i, ln in enumerate(lines):
        if depth == 0 and ln.rstrip().endswith("{") and "=" not in ln.split("(")[0]:
            start = i
        depth += ln.count("{") - ln.count("}")
        if depth == 0 and start is not None:
            yield start, i
            start = None


def decl_runs(lines: list[str], s: int, e: int):
    """Yield (a, b) index ranges of consecutive simple declarations inside a block."""
    run = []
    for i in range(s + 1, e):
        if DECL.match(lines[i].rstrip("\n")) or DECL_ANY.match(lines[i].rstrip("\n")):
            run.append(i)
            continue
        if run:
            yield run[0], run[-1]
            run = []
    if run:
        yield run[0], run[-1]


def fam_declorder(lines: list[str]) -> list[list[str]]:
    out = []
    for s, e in func_blocks(lines):
        for a, b in decl_runs(lines, s, e):
            block = lines[a:b + 1]
            if len(block) < 2:
                continue
            seen = set()
            cands = [list(reversed(block))]
            # move one declaration to the end / to the front: the single move that the
            # allocation model says changes exactly one home (and everything it displaces)
            for i in range(len(block)):
                v = block[:i] + block[i + 1:] + [block[i]]
                cands.append(v)
                v = [block[i]] + block[:i] + block[i + 1:]
                cands.append(v)
            for k in range(1, len(block)):
                cands.append(block[k:] + block[:k])
            for i in range(len(block) - 1):
                v = block[:]
                v[i], v[i + 1] = v[i + 1], v[i]
                cands.append(v)
            for c in cands:
                key = tuple(c)
                if key in seen:
                    continue
                seen.add(key)
                nl = lines[:]
                nl[a:b + 1] = c
                out.append(nl)
    return out


def fam_init(lines: list[str]) -> list[list[str]]:
    """Merge `T x;` with a following `x = e;` and split the reverse."""
    out = []
    for s, e in func_blocks(lines):
        for i in range(s + 1, e):
            m = DECL.match(lines[i].rstrip("\n"))
            if not m:
                continue
            name = m.group("name")
            for j in range(i + 1, min(i + 8, e)):
                t = lines[j].strip()
                mm = re.match(rf"^{re.escape(name)}\s*=\s*(.+);$", t)
                if mm and lines[j].startswith("    ") and \
                        not lines[j].startswith("        "):
                    nl = lines[:]
                    nl[i] = (f"{m.group('indent')}{m.group('type')} {name}"
                             f"{m.group('arr') or ''} = {mm.group(1)};\n")
                    del nl[j]
                    out.append(nl)
                    break
                if t and not t.startswith(name):
                    break
        # split initializer into declaration + assignment
        for i in range(s + 1, e):
            m = DECL.match(lines[i].rstrip("\n"))
            if m:
                continue
            t = lines[i].strip()
            mm = re.match(r"^(?P<type>(?:const\s+)?[A-Za-z_]\w*(?:\s*\*+\s*|\s+))"
                          r"(?P<name>[A-Za-z_]\w*)\s*=\s*(?P<expr>.+);$", t)
            if mm and lines[i].startswith("    ") and not lines[i].startswith("        "):
                ind = lines[i][:len(lines[i]) - len(lines[i].lstrip())]
                nl = lines[:]
                nl[i:i + 1] = [f"{ind}{mm.group('type')} {mm.group('name')};\n",
                               f"{ind}{mm.group('name')} = {mm.group('expr')};\n"]
                out.append(nl)
    return out


def fam_assignorder(lines: list[str]) -> list[list[str]]:
    out = []
    for s, e in func_blocks(lines):
        for i in range(s + 1, e - 1):
            a, b = lines[i].rstrip("\n"), lines[i + 1].rstrip("\n")
            sa, sb = a.strip(), b.strip()
            simple = (sa.endswith(";") and sb.endswith(";") and "=" in sa and "=" in sb
                      and "==" not in sa and "==" not in sb and not sa.startswith(("if", "for", "while", "return"))
                      and not sb.startswith(("if", "for", "while", "return")))
            if simple and lines[i].startswith("    ") and lines[i + 1].startswith("    "):
                nl = lines[:]
                nl[i], nl[i + 1] = lines[i + 1], lines[i]
                out.append(nl)
    return out


def fam_ternary(lines: list[str]) -> list[list[str]]:
    out = []
    pat = re.compile(r"^(?P<pre>.*?)(?P<a>[^?,;]+?)\s*\?\s*(?P<b>[^?:;]+?)\s*:\s*(?P<c>[^?;]+?)(?P<post>;.*)$")
    for i, ln in enumerate(lines):
        m = pat.match(ln.strip())
        if not m:
            continue
        cand = (f"{m.group('pre')}{m.group('b')} ? {m.group('a')} : {m.group('c')}"
                f"{m.group('post')}")
        nl = lines[:]
        nl[i] = cand + ("\n" if ln.endswith("\n") else "")
        out.append(nl)
    return out


def fam_ifelse(lines: list[str]) -> list[list[str]]:
    """Swap the two arms of a brace-enclosed if/else at statement level."""
    out = []
    text = "".join(lines)
    for m in re.finditer(r"if \((?P<c>[^\n{}]*)\) \{\n(?P<a>(?:.*?\n)*?)\} else \{\n"
                         r"(?P<b>(?:.*?\n)*?)\}", text):
        ind = ""
        start = text.rfind("\n", 0, m.start()) + 1
        ind = text[start:m.start()]
        a = "".join("    " + ln + "\n" for ln in m.group("a").rstrip("\n").split("\n"))
        b = "".join("    " + ln + "\n" for ln in m.group("b").rstrip("\n").split("\n"))
        cand = f"if (!({m.group('c')})) {{\n{b}}} else {{\n{a}}}"
        out.append((text[:m.start()] + cand + text[m.end():]).splitlines(keepends=True))
    return out


def _idents(text: str) -> set[str]:
    return set(re.findall(r"[A-Za-z_]\w*", text))


def fam_stmtorder(lines: list[str]) -> list[list[str]]:
    """Swap adjacent simple statements whose identifier sets are disjoint.

    MWCC schedules and colours by the order values become live, so two independent
    statements can change which register a later load lands in without changing semantics.
    """
    out = []
    simple = re.compile(r"^\s{4}[^;{}]+;\s*$")

    def usable(ln: str) -> bool:
        t = ln.strip()
        if not simple.match(ln):
            return False
        return not re.match(r"^(return|if|for|while|do|switch|case|break|continue|goto|"
                            r"asm|__asm)\b", t) and t.endswith(";")

    for s, e in func_blocks(lines):
        for i in range(s + 1, e - 1):
            a, b = lines[i], lines[i + 1]
            if not usable(a) or not usable(b):
                continue
            if a.strip().startswith("}") or b.strip().startswith("}"):
                continue
            ia, ib = _idents(a), _idents(b)
            # `b` reading what `a` writes is a dependence; identical sets are ambiguous.
            if ia & ib:
                continue
            nl = lines[:]
            nl[i], nl[i + 1] = b, a
            out.append(nl)
        # move one statement one slot earlier/later across an independent neighbour
        for i in range(s + 1, e):
            if not usable(lines[i]):
                continue
            for j in (i - 1, i + 1):
                if j <= s or j >= e or not usable(lines[j]):
                    continue
                if _idents(lines[i]) & _idents(lines[j]):
                    continue
                nl = lines[:]
                nl[i], nl[j] = nl[j], nl[i]
                out.append(nl)
    return out


FAMILIES = {"stmtorder": fam_stmtorder, "declorder": fam_declorder, "init": fam_init, "assignorder": fam_assignorder,
            "ternary": fam_ternary, "ifelse": fam_ifelse}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--families", default="declorder,init,assignorder,ternary,ifelse")
    ap.add_argument("--limit", type=int, default=40, help="max variants per family")
    a = ap.parse_args(argv)
    module, _, name = a.unit.partition(":")
    if not name:
        module, name = "main", a.unit
    base = Path(a.source).read_text()
    src_lines = lines_of(base)
    outdir = WORK / f"{module}__{name}"
    outdir.mkdir(parents=True, exist_ok=True)
    index = []
    for fam in a.families.split(","):
        fn = FAMILIES.get(fam)
        if fn is None:
            continue
        seen = {base}
        n = 0
        for variant in fn(src_lines):
            text = "".join(variant)
            if text in seen:
                continue
            seen.add(text)
            path = outdir / f"{fam}-{n}.c"
            path.write_text(text)
            index.append({"unit": a.unit, "src": str(path), "family": fam, "n": n})
            n += 1
            if n >= a.limit:
                break
    print(json.dumps(index, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
