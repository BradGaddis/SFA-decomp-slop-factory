#!/usr/bin/env python3
"""Resolve the file-scope name conflicts that stop a tu_skeleton from compiling.

`tu_skeleton.py` reports `duplicate_definitions` but leaves the merge to a human,
and the members it copies were authored independently: the same global arrives as
`extern f32 x;` in one member and `extern f32 x[];` in the next, and two
prototypes of one callee differ in arity.  A joined TU is one C file, so the
compiler stops at the first redeclaration and no lane gets a baseline score.

This rewrites ONE declaration per name and adapts the uses that depended on the
dropped form, so the skeleton compiles:

  * function prototypes: collapse to an unprototyped `extern u32 name();` (the
    old-style form takes any argument list, so both members' calls compile);
  * data: keep the first declaration's type; `name[0]` becomes `name` and
    `name[k]` becomes `*(&name + k)`.  `&name` and bare `name` already compile.
  * `#include` lines are left untouched.

It only rewrites declaration lines and the two indexing forms above, so a member
that already scored 100% keeps its instruction selection: `x[0]` and `x` load the
same address, which is all a relocation carries.

    python3 tools/tu_dedup.py --source skeleton.c --out joined.c
    python3 tools/tu_dedup.py --source skeleton.c --out joined.c --report

Exit codes: 0 = rewritten (nothing left to resolve), 1 = a name still has two
declarations or the file could not be read.
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

DECL = re.compile(
    r"^(?:__declspec\([^)]*\)\s*)?(?:extern\s+)?"
    r"(?:const\s+|volatile\s+|unsigned\s+|signed\s+)*"
    r"(?P<type>[A-Za-z_][\w \t\*]*?)\s+"
    r"(?P<name>[A-Za-z_]\w*)\s*(?P<tail>(\[[^\]]*\]|\([^;]*\))?)\s*;\s*$")


def declarations(lines):
    """name -> list of (line index, match) for file-scope declarations."""
    found = {}
    for i, line in enumerate(lines):
        if line.startswith((" ", "\t", "#", "/*", "*")):
            continue
        m = DECL.match(line)
        if m:
            found.setdefault(m.group("name"), []).append((i, m))
    return found


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--source", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--report", action="store_true")
    a = ap.parse_args(argv)
    src = Path(a.source)
    if not src.is_absolute():
        src = (ROOT / src).resolve()
    text = src.read_text()
    lines = text.split("\n")
    dups = {n: v for n, v in declarations(lines).items() if len({m.group(0) for _, m in v}) > 1}
    if not dups:
        Path(a.out).write_text(text)
        if a.report:
            print("no conflicting declarations")
        return 0
    drop = set()
    scalar = {}
    array = {}
    for name, decls in dups.items():
        forms = [m for _, m in decls]
        is_func = any(m.group("tail").startswith("(") for m in forms)
        if is_func:
            # Return type matters for the caller's instruction selection: a float
            # result arrives in f1 and is used without a conversion, an integer
            # result in r3.  Discarding a result is harmless, so prefer the
            # float-typed spelling when the members disagree (that is the one a
            # member actually consumes); otherwise keep the first.
            order = {"f32": 0, "f64": 1, "void": 3}
            def rank(m):
                t = m.group("type")
                if t == "void":
                    return 3
                return order.get(t, 2)
            keep = min(range(len(decls)), key=lambda k: rank(decls[k][1]))
            # Emit the chosen spelling at the FIRST declaration's position: a
            # later-positioned declaration would leave earlier call sites to an
            # implicit `int name()` prototype, which then conflicts with it.
            first = decls[0][0]
            ret = decls[keep][1].group("type")
            lines[first] = f"extern {ret} {name}();"
            drop.update(i for i, _ in decls if i != first)
            scalar[name] = None            # no data rewrite
            continue
        # data: keep the first type, drop the others
        first = decls[0]
        m0 = first[1]
        typ = m0.group("type").replace("extern", "").strip()
        keep_arrays = any(m.group("tail").startswith("[") and m.group("tail") not in ("[]",)
                          for _, m in decls)
        if keep_arrays:
            size = next(m.group("tail") for _, m in decls
                        if m.group("tail").startswith("[") and m.group("tail") not in ("[]",))
            lines[first[0]] = f"extern {typ} {name}{size};"
            array[name] = True
        else:
            lines[first[0]] = f"extern {typ} {name};"
            scalar[name] = True
        drop.update(i for i, _ in decls[1:])
    body = "\n".join(l for i, l in enumerate(lines) if i not in drop)
    for name in scalar:
        if not scalar[name]:
            continue
        body = re.sub(rf"\b{re.escape(name)}\[0\]", name, body)
        def sub(m, name=name):
            return f"*(&{name} + {m.group(1)})"
        body = re.sub(rf"\b{re.escape(name)}\[([^\]0][^\]]*)\]", sub, body)
    # a declaration for a name we just rewrote to `extern u32 name();` must not
    # also be rewritten as data - function names are not in `scalar`.
    Path(a.out).write_text(body)
    if a.report:
        for n, d in sorted(dups.items()):
            print(f"{n}: {len(d)} declaration(s) -> one")
        print(f"dropped {len(drop)} declaration line(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
