#!/usr/bin/env python3
"""Finish a carve whose only obstacle is a private type: inject the SDK file's typedefs.

`tools/w_sdkcarve.py` adds a file-scope aggregate block only when the compiler reports the
block's *name* as an undefined identifier.  A `typedef struct { ... } T;` that is only used
as a *member type* produces "' ;' expected" instead, `UNDEF_RE` matches nothing, the block is
never added, and the carve dies as "no exact recipe" -- measured on `__DVDInitWA`
(`DVDCommand CommandList[3]`) and `GXInitTlutRegion` (`__GXTlutObjInt tlutObj`).

It takes the source carve already produced (its include set and `extern` list are right),
adds the SDK file's typedef blocks in file order, and lets the compiler drive the set: a
`tag ... redefined` error drops that block (the public header already has it), an
`undefined identifier` adds the block that declares it.  Then it runs the same
compile -> text compare -> relocation rename -> score loop as the carve.

    python3 tools/w2b_typedef_fix.py --unit main:GXInitTlutRegion --sdk src/sdk/gx/GXTexture.c
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import w_sdkcarve as W  # noqa: E402

RECIPES = [
    ("GC/1.2.5n", ["-O4,p"]),
    ("GC/1.2.5n", ["-O4,p", "-DDEBUG"]),
    ("GC/1.2.5n", ["-O4,p", "-schedule", "off"]),
    ("GC/1.2.5n", ["-O4,p", "-DDEBUG", "-schedule", "off"]),
    ("GC/1.2.5n", ["-O3,p"]),
    ("GC/1.3", ["-O4,p"]),
]

UNDEF = re.compile(r"undefined identifier '([A-Za-z_]\w*)'")
REDEF = re.compile(r"tag '([A-Za-z_]\w*)' redefined|identifier '([A-Za-z_]\w*)' redefined")


def typedef_snippets(path: Path) -> list[tuple[list[str], str]]:
    """Every `typedef ... ;` at column 0, in file order: (declared names, snippet)."""
    text = path.read_text(errors="replace")
    out: list[tuple[list[str], str]] = []
    i = 0
    while True:
        m = re.search(r"(?m)^typedef\b", text[i:])
        if not m:
            break
        j = i + m.start()
        depth, k = 0, j
        while k < len(text):
            c = text[k]
            if c == "/" and text[k + 1:k + 2] == "*":
                e = text.find("*/", k + 2)
                k = len(text) if e < 0 else e + 2
                continue
            if c == "/" and text[k + 1:k + 2] == "/":
                e = text.find("\n", k)
                k = len(text) if e < 0 else e
                continue
            if c == "{":
                depth += 1
            elif c == "}":
                depth -= 1
            elif c == ";" and depth == 0:
                break
            k += 1
        snippet = text[j:k + 1]
        tail = snippet[snippet.rfind("}") + 1:snippet.rfind(";")] if "}" in snippet \
            else snippet[len("typedef"):]
        names = re.findall(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\])*\s*(?=[,;]|$)", tail)
        out.append(([n for n in names if n], snippet))
        i = k + 1
    return out


DEFINE = re.compile(r"(?m)^#define\s+([A-Za-z_]\w*)")


def macro_snippets(path: Path) -> list[tuple[list[str], str]]:
    """Every `#define` at column 0, with its backslash-continued body: (name, snippet).

    carve drops preprocessor lines entirely (its file-scope reader skips every line that
    starts with `#`), so a function that uses a file-private macro -- `SOME_SET_REG_MACRO`
    in GXInit.c, `GX_WRITE_SOME_REG5` in GXBump.c -- compiles as a call to an undefined
    function, or not at all.  Carrying the definition across is what the SDK source means.
    """
    text = path.read_text(errors="replace")
    out: list[tuple[list[str], str]] = []
    for m in DEFINE.finditer(text):
        j = m.start()
        k = m.end()
        while True:
            e = text.find("\n", k)
            if e < 0:
                break
            if text[e - 1:e] == "\\":
                k = e + 1
                continue
            k = e          # the terminating line belongs to the macro
            break
        out.append(([m.group(1)], text[j:k]))
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--sdk", required=True)
    ap.add_argument("--src", default="")
    ap.add_argument("--out", default="")
    a = ap.parse_args(argv)
    module, _, stem = a.unit.rpartition(":")
    module = module or "main"
    sdk = ROOT / a.sdk
    src = Path(a.src) if a.src else Path("/var/tmp/w_sdk2b/src") / f"{module}__{stem}.c"
    out = Path(a.out) if a.out else src
    retail_path = M.unit_paths(module, stem)["retail"]
    rtext = M.section_bytes(retail_path).get(".text", b"")
    base = src.read_text()
    lines = base.splitlines(True)
    n_inc = 0
    while n_inc < len(lines) and lines[n_inc].startswith("#include"):
        n_inc += 1
    inc = "".join(lines[:n_inc])
    rest = "".join(lines[n_inc:]).lstrip("\n")
    # carve narrows the include set when the first variant does not compile, and a *narrow*
    # set silently changes what the ASSERT macros expand to: GXInitTlutRegion measured 264 B
    # under `<dolphin/gx.h>` alone against retail's 56 B. The file's own include list is what
    # produced the working sibling (GXInitTexCacheRegion), so prefer it and fall back.
    full_inc = "".join(l + "\n" for l in W.includes(sdk))
    all_blocks = typedef_snippets(sdk)
    macros = macro_snippets(sdk)
    extra = ["-i", f"src/sdk/{sdk.parent.name}"]
    built = out.with_name(f"{module}__{stem}.tf.o")

    def write(blocks, use_inc=None):
        text = (use_inc or inc) + "\n"
        if blocks:
            text += "\n".join(s for _n, s in blocks) + "\n\n"
        text += rest
        out.write_text(text)
        return text

    def index_of(snippet):
        return [s for _n, s in all_blocks].index(snippet)

    chosen: list[tuple[list[str], str]] = []
    blob = rest
    # carve's `aggregate_blocks` may already have emitted some of these (the union type of
    # a global it declared); injecting a second copy is a hard `tag ... redefined`.
    declared = {s for _n, s in all_blocks
                if all(re.search(rf"\b{re.escape(n)}\b\s*(?:\[[^\]]*\])?\s*[;,)]", blob)
                       for n in _n)}
    for _pass in range(6):                       # closure: a member type can follow its use
        grew = False
        for names, snippet in macros:
            if any(re.search(rf"\b{re.escape(n)}\b", blob) for n in names) and \
                    not any(n in rest for n in names):
                chosen.append((names, snippet))
                blob += "\n" + snippet
                grew = True
        for names, snippet in all_blocks:
            if snippet in declared or any(re.search(
                    rf"\b{re.escape(n)}\b\s*(?:\[[^\]]*\])?\s*[;,)]", blob) for n in names):
                continue
            if any(re.search(rf"\b{re.escape(n)}\b", blob) for n in names):
                chosen.append((names, snippet))
                blob += "\n" + snippet
                grew = True
        if not grew:
            break
    cur_inc = full_inc
    logs = []
    text = ""
    for _round in range(12):
        chosen.sort(key=lambda b: index_of(b[1]))
        text = write(chosen, cur_inc)
        ok, log = M.build(out, built, "GC/1.2.5n", extra + ["-O4,p"])
        if ok:
            break
        ids = UNDEF.findall(log)
        refs = [x or y for x, y in REDEF.findall(log)]
        dropped = added = False
        for tag in refs:
            for names, snippet in list(chosen):
                if tag in names or re.search(rf"\b{tag}\b", snippet):
                    chosen.remove((names, snippet))
                    dropped = True
                    break
        for n in ids:
            for names, snippet in macros:
                if n in names and (names, snippet) not in chosen:
                    chosen.append((names, snippet))
                    added = True
                    break
        for n in ids:
            for names, snippet in all_blocks:
                if n in names and (names, snippet) not in chosen:
                    chosen.append((names, snippet))
                    added = True
                    break
        logs.append({"fix": "drop" if dropped else ("add" if added else "none"),
                     "ids": ids[:4], "refs": refs[:4], "log": log[-200:]})
        if not (dropped or added):
            if cur_inc != inc:      # the narrow set carve settled on: try it before giving up
                cur_inc = inc
                continue
            print(json.dumps({"unit": a.unit, "error": "compile", "logs": logs[-3:]})[:1200])
            return 0
    # a syntactic success does not mean the exact recipe: loop the known SDK recipes
    text = write(chosen, cur_inc)
    for cc, fl in RECIPES:
        out.write_text(text)
        ok, log = M.build(out, built, cc, extra + list(fl))
        if not ok:
            continue
        got = M.section_bytes(built).get(".text", b"")
        if got != rtext:
            logs.append({"compiler": cc, "flags": fl, "error": "text differs",
                         "len": [len(rtext), len(got)]})
            if len(logs) == 1 and cur_inc != inc:   # recipe miss: the narrow set may differ
                cur_inc = inc
                text = write(chosen, cur_inc)
                out.write_text(text)
                ok, log = M.build(out, built, cc, extra + list(fl))
                got = M.section_bytes(built).get(".text", b"") if ok else b""
                if got == rtext:
                    break
                logs.append({"compiler": cc, "flags": fl, "narrow": "text differs",
                             "len": [len(rtext), len(got)]})
            continue
        pairs, miss = W.reloc_map(built, retail_path)
        if pairs:
            out.write_text(W.rename(text, pairs))
            ok2, log2 = M.build(out, built, cc, extra + list(fl))
            got2 = M.section_bytes(built).get(".text", b"") if ok2 else b""
            if got2 != rtext:
                out.write_text(text)
                logs.append({"compiler": cc, "flags": fl, "renamed": "text broke"})
                continue
        sc = M.score(module, stem, built)
        print(json.dumps({"unit": a.unit, "src": str(out), "compiler": cc, "flags": fl,
                          "bytes": len(rtext), "pct": sc.get("pct"),
                          "reloc_equal": sc.get("reloc_equal"),
                          "sections": sc.get("sections"), "renamed": pairs or None,
                          "miss": miss[:6]})[:1200])
        return 0
    print(json.dumps({"unit": a.unit, "error": "no exact recipe", "logs": logs[-3:]})[:1200])
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
