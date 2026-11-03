#!/usr/bin/env python3
"""w_sdkall workbench: carve one shipped SDK function into a single-unit source.

The w2b wave proved the recipe (carve one function, keep the file's includes, its
`#define` block and its typedefs, compile at GC/1.2.5n -O4,p -opt nopeephole).  What it
never did was say *where* a near-miss diverges, so 51 units were recorded as "text
differs" with only a length pair and no next action.  This tool answers the next action:

  1. compile the whole SDK translation unit and confirm the target function's bytes there
     equal retail.  If they do not, the source revision differs and the unit is a join
     job, not a carve job -- reported immediately, with no wasted variants.
  2. build the single-function candidate with the whole TU as the oracle for *inlining*:
     the helpers the TU kept as calls and the helpers it inlined are two different sets,
     and both are tried.  Declarations (typedefs, aggregate blocks, externs, `#define`
     blocks) are grown and pruned by what the compiler actually says, in both directions:
     `undefined identifier` adds, `redeclared`/`redefined` removes.
  3. disassemble both objects and print the first differing instruction on each side, so
     a failure has a name instead of a length pair.

    python3 tools/wsa_probe.py --unit main:fn_801443A4
    python3 tools/wsa_probe.py --units-file /var/tmp/w_sdkall/resid.json --jobs 3
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import w_sdkcarve as W  # noqa: E402
from w2b_typedef_fix import macro_snippets, typedef_snippets  # noqa: E402

OUT = Path(os.environ.get("WSA_OUT", "/var/tmp/w_sdkall/probe"))

FLAG_MATRIX = [
    ["-O4,p"],
    ["-O4,p", "-opt", "nopeephole"],
    ["-O4,p", "-DDEBUG"],
    ["-O4,p", "-DDEBUG", "-opt", "nopeephole"],
]


# --------------------------------------------------------------------------- objects
def _dis(path: Path, start: int = 0, stop: int | None = None) -> list[str]:
    cmd = [str(M.BIN / "powerpc-eabi-objdump"), "-dr", "-M", "gekko",
           f"--start-address={start}"]
    if stop is not None:
        cmd.append(f"--stop-address={stop}")
    cmd.append(str(path))
    return [l for l in M.run(cmd).stdout.splitlines() if re.match(r"^\s+[0-9a-f]+:", l)]


def func_ranges(obj: Path) -> dict[str, tuple[int, int]]:
    out = M.run([str(M.BIN / "powerpc-eabi-nm"), "-S", "--defined-only", str(obj)]).stdout
    d = {}
    for line in out.splitlines():
        p = line.split()
        if len(p) == 4 and p[2] in ("T", "t") and int(p[1], 16):
            d[p[3]] = (int(p[0], 16), int(p[1], 16))
    return d


def first_diff(cand: Path, retail: Path, cstart: int, rstart: int,
               csize: int | None = None) -> dict:
    """First differing instruction between cand's function and retail's."""
    cb = M.section_bytes(cand).get(".text", b"")
    rb = M.section_bytes(retail).get(".text", b"")
    cfun = cb[cstart:cstart + csize] if csize else cb[cstart:]
    rfun = rb[rstart:]
    n = min(len(cfun), len(rfun))
    off = 0
    while off + 4 <= n and cfun[off:off + 4] == rfun[off:off + 4]:
        off += 4
    cw = _dis(cand, cstart + off, cstart + off + 40) if off < len(cfun) else []
    rw = _dis(retail, rstart + off, rstart + off + 40) if off < len(rfun) else []
    return {"off": off, "cand": cw[:6], "retail": rw[:6],
            "len": [len(rfun), len(cfun)], "byte": off}


def whole(sdk: Path, funcname: str, rtext: bytes, extra: list[str],
          prefer: tuple[str, list[str]] | None = None, tag: str = "") -> dict:
    """Compile the whole TU; return the recipe whose function bytes == retail."""
    OUT.mkdir(parents=True, exist_ok=True)
    obj = OUT / f"wtu_{sdk.stem}{('_' + tag) if tag else ''}.o"
    tries = []
    recipes = [(v, f) for v in ("GC/1.2.5n", "GC/1.3", "GC/1.3.2", "GC/2.0")
               for f in FLAG_MATRIX + [["-O4,s"], ["-O3,p"],
                                       ["-O4,p", "-schedule", "off"]]]
    if prefer:
        want = (prefer[0], list(prefer[1]))
        recipes = [want] + [r for r in recipes
                            if (r[0], list(r[1])) != (want[0], list(want[1]))]
    for ver, fl in recipes:
        ok, log = M.build(sdk, obj, ver, extra + list(fl))
        if not ok:
            continue
        data = M.section_bytes(obj).get(".text", b"")
        rr = func_ranges(obj)
        hit = rr.get(funcname)
        if hit is None:
            return {"error": f"{funcname} not emitted"}
        body = data[hit[0]:hit[0] + hit[1]]
        if body == rtext:
            rels = M.relocations(obj).get(".text", [])
            refs = set()
            for line in rels:
                p = line.split()
                o = int(p[0], 16)
                if hit[0] <= o < hit[0] + hit[1]:
                    refs.add(p[2].split("+")[0])
            return {"compiler": ver, "flags": list(fl), "refs": refs}
        tries.append({"compiler": ver, "flags": list(fl), "len": len(body)})
    return {"error": "whole-TU bytes != retail", "tried": tries[-4:]}


# ------------------------------------------------------------- top-level declarations
def _segments(text: str):
    """Top-level statements, with preprocessor lines and comments skipped.

    The line-based reader in w_sdkcarve misses every declaration whose `;` is not on the
    first line, which is most of them: `static u16 HankakuToCode[]` puts its initializer on
    the next line and `static u8 CardData[352] ATTRIBUTE_ALIGN(4) = {` has an attribute
    between the declarator and the `=`.  Both then fail as `undefined identifier`.
    """
    i, n = 0, len(text)
    while i < n:
        while i < n and text[i] in " \t\r\n":
            i += 1
        if i >= n:
            return
        if text[i] == "#":
            # a `#define` whose body is backslash-continued is still one preprocessor
            # line; consuming only its first line left the rest to be parsed as C, which
            # swallowed the declarations that followed (`ResettingChan` in Pad.c).
            j = i
            while True:
                e = text.find("\n", j)
                if e < 0:
                    j = n
                    break
                if text[e - 1] == "\\":
                    j = e + 1
                    continue
                j = e + 1
                break
            i = j
            continue
        if text[i] in "};":
            i += 1
            continue
        j, depth, end, in_init = i, 0, None, False
        while j < n:
            c = text[j]
            if c == "/" and text[j + 1:j + 2] == "*":
                e = text.find("*/", j + 2)
                j = n if e < 0 else e + 2
                continue
            if c == "/" and text[j + 1:j + 2] == "/":
                e = text.find("\n", j)
                j = n if e < 0 else e
                continue
            if c in "\"'":
                q, k = c, j + 1
                while k < n:
                    if text[k] == "\\":
                        k += 2
                        continue
                    if text[k] == q:
                        break
                    k += 1
                j = k + 1
                continue
            if c == "{":
                depth += 1
                if depth == 1:
                    in_init = text.rfind("=", i, j) > text.rfind(")", i, j)
            elif c == "}":
                depth -= 1
                if depth == 0 and not in_init:
                    end = j + 1
                    break
            elif c == ";" and depth == 0:
                end = j + 1
                break
            j += 1
        if end is None:
            return
        yield text[i:end]
        i = end


ATTR2 = re.compile(r"__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)|"
                   r"\bATTRIBUTE_ALIGN\s*\([^)]*\)")
QUAL2 = re.compile(r"^(?:static|extern|register|inline|const|volatile|"
                   r"__declspec\([^)]*\))\s+")


def strip_comments(text: str) -> str:
    """Remove comments but keep strings, newlines and offsets' line structure."""
    out, i, n = [], 0, len(text)
    while i < n:
        c = text[i]
        if c == "/" and text[i + 1:i + 2] == "*":
            e = text.find("*/", i + 2)
            e = n if e < 0 else e + 2
            out.append("\n" * text.count("\n", i, e))
            i = e
            continue
        if c == "/" and text[i + 1:i + 2] == "/":
            e = text.find("\n", i)
            e = n if e < 0 else e
            blank = re.sub(r"[^\n]", " ", text[i:e])
            out.append(blank)
            i = e
            continue
        if c in "\"'":
            q, k = c, i + 1
            while k < n:
                if text[k] == "\\":
                    k += 2
                    continue
                if text[k] == q:
                    break
                k += 1
            out.append(text[i:k + 1])
            i = k + 1
            continue
        out.append(c)
        i += 1
    return "".join(out)


def scope_decls(path: Path) -> tuple[dict[str, str], dict[str, str]]:
    """name -> extern declaration (objects), name -> prototype (functions)."""
    text = strip_comments(path.read_text(errors="replace"))
    data: dict[str, str] = {}
    funcs: dict[str, str] = {}
    for seg in _segments(text):
        head0 = seg.lstrip()
        if head0.startswith(("typedef", "struct", "union", "enum", "#")):
            continue
        body = ATTR2.sub("", seg)
        brace, eq = body.find("{"), body.find("=")
        is_def = brace >= 0 and (eq < 0 or eq > brace)
        work = body[:brace] if is_def else body.split("=")[0]
        quals, line = [], work.strip()
        while True:
            m = QUAL2.match(line)
            if not m:
                break
            quals.append(m.group(0).strip())
            line = line[m.end():]
        if not line:
            continue
        m = re.match(r"^([A-Za-z_][\w \t\*]*?)\s*\(\s*\*\s*([A-Za-z_]\w*)\s*\)"
                     r"\s*\(([^)]*)\)", line)
        if m:
            data[m.group(2)] = f"{m.group(1).strip()} (*{m.group(2)})({m.group(3)});"
            continue
        head = line.rstrip(";{").strip()
        m = re.match(r"^([A-Za-z_][\w \t\*]*?)\b([A-Za-z_]\w*)\s*"
                     r"(\([^;{]*\))?\s*((?:\[[^\]]*\])*)\s*$", head)
        if not m:
            continue
        typ, name, args, arr = m.group(1).strip(), m.group(2), m.group(3), m.group(4)
        keep = " ".join(q for q in quals if q in ("const", "volatile"))
        pref = (keep + " ") if keep else ""
        if args is not None:
            # a definition declares the symbol just as a prototype does, and a carve of
            # a *different* function in the same file must still see it
            # (`AlarmHandlerForTimeout` is passed as a callback seven units away).
            funcs[name] = f"{typ} {name}{args};"
        else:
            data[name] = f"extern {pref}{typ} {name}{arr};"
    return data, funcs


class Decls:
    """The declarations a carve needs, grown and pruned by what the compiler says.

    The old carver only reacted to `undefined identifier`; a typedef used as a *member
    type* fails `';' expected` instead and the block was never added (`__DVDInitWA`), and
    a block that the public header already defines fails `redeclared` and was never
    removed (`VITiming` was emitted twice, `GX_WRITE_SOME_REG5` redefined).  Both
    directions are handled here, because both are compile errors with an unambiguous
    answer.
    """

    def __init__(self, sdk: Path):
        self.sdk = sdk
        self.data, self.funcs = scope_decls(sdk)
        self.typedefs = typedef_snippets(sdk)
        self.blocks = [b for b in W.aggregate_blocks(sdk)
                       if not b[1].lstrip().startswith("typedef")]
        self.chosen_types: list[int] = []
        self.chosen_blocks: list[int] = []
        self.excluded: set[int] = set()
        self.externs: dict[str, str] = {}
        # A macro defined twice (the `#if DEBUG ... #else ... #endif` idiom, which the
        # carve cannot carry because it drops preprocessor conditionals) must be emitted
        # once: emitting both makes the compiler reject the second as a redefinition, the
        # note() then drops both, and the carve silently falls back to the *header's*
        # version -- which expands to a call, so a leaf function grows an `mflr`/`stwu`
        # frame (__GXSetIndirectMask: 68 B against retail's 48 B).  The last definition is
        # the release branch, which is what the retail build used.
        _last: dict[str, tuple[list[str], str]] = {}
        for names, snip in macro_snippets(sdk):
            _last[names[0]] = (names, snip)
        self.macros = list(_last.values())
        self.macro_chosen: list[int] = []
        self.macro_excluded: set[int] = set()

    def add_type(self, name: str) -> bool:
        for i, (names, _s) in enumerate(self.typedefs):
            if i in self.chosen_types or i in self.excluded:
                continue
            if name in names:
                self.chosen_types.append(i)
                return True
        return False

    def add_block(self, name: str) -> bool:
        for i, (names, _s) in enumerate(self.blocks):
            if i in self.chosen_blocks or i in self.excluded:
                continue
            if name in names:
                self.chosen_blocks.append(i)
                return True
        return False

    def resolve(self, name: str) -> bool:
        if name in self.externs:
            return False
        if name in self.data:
            self.externs[name] = self.data[name]
            return True
        if self.add_type(name):
            return True
        if self.add_block(name):
            return True
        if name in self.funcs:
            self.externs[name] = self.funcs[name]
            return True
        return False

    def add_all_types(self) -> bool:
        grew = False
        for i in range(len(self.typedefs)):
            if i not in self.chosen_types and i not in self.excluded:
                self.chosen_types.append(i)
                grew = True
        for i in range(len(self.blocks)):
            if i not in self.chosen_blocks and i not in self.excluded:
                self.chosen_blocks.append(i)
                grew = True
        return grew

    def drop(self, name: str) -> bool:
        for i, (names, _s) in enumerate(self.typedefs):
            if i in self.chosen_types and name in names:
                self.chosen_types.remove(i)
                self.excluded.add(i)
                return True
        for i, (names, _s) in enumerate(self.blocks):
            if i in self.chosen_blocks and name in names:
                self.chosen_blocks.remove(i)
                self.excluded.add(i)
                return True
        return False

    def note(self, text: str) -> bool:
        """Apply one compile log; True if anything changed."""
        grew = False
        for n in set(re.findall(r"macro '([A-Za-z_]\w*)' redefined", text)):
            for i, (names, _s) in enumerate(self.macros):
                if names[0] == n and i not in self.macro_excluded:
                    self.macro_excluded.add(i)
                    if i in self.macro_chosen:
                        self.macro_chosen.remove(i)
                    grew = True
        for n in set(re.findall(r"undefined identifier '([A-Za-z_]\w*)'", text)):
            grew |= self.resolve(n)
        for a, b in re.findall(r"(?:identifier|tag) '([A-Za-z_]\w*)' redefined", text):
            grew |= self.drop(a or b)
        if "';' expected" in text or "declaration syntax error" in text:
            grew |= self.add_all_types()
        return grew


def compose(d: Decls, body: str, helpers: list[str], narrowed: bool,
            force_inline: bool = False) -> str:
    inc_lines = W.includes(d.sdk)
    if narrowed:
        priv = [l for l in inc_lines if '"' in l]
        if priv:
            inc_lines = priv
    head = ["\n".join(inc_lines)]
    if d.macro_chosen:
        und = [f"#undef {d.macros[i][0][0]}" for i in sorted(d.macro_chosen)]
        head.append("\n".join(und))
        head.append("\n".join(d.macros[i][1] for i in sorted(d.macro_chosen)))
    if d.chosen_types:
        head.append("\n".join(d.typedefs[i][1] for i in sorted(d.chosen_types)))
    if d.chosen_blocks:
        head.append("\n".join(d.blocks[i][1] for i in sorted(d.chosen_blocks)))
    if d.externs:
        head.append("\n".join(d.externs[n] for n in sorted(d.externs)))
    if helpers:
        if force_inline:
            helpers = [re.sub(r"^static\s+(?!inline)", "static inline ", h.lstrip())
                       for h in helpers]
        protos = []
        for h in helpers:
            open_ = h.find("(")
            depth, k, close = 0, open_, len(h) - 1
            while k < len(h):
                if h[k] == "(":
                    depth += 1
                elif h[k] == ")":
                    depth -= 1
                    if depth == 0:
                        close = k
                        break
                k += 1
            proto = " ".join(h[:close + 1].split())
            if not proto.lstrip().startswith("static"):
                proto = "static " + proto
            protos.append(proto + ";")
        head.append("\n".join(protos))
        head.append("\n\n".join(helpers))
    return "\n\n".join(head) + "\n\n" + body + "\n"


def seed(d: Decls, blob: str) -> None:
    """Choose every declaration whose name appears in the source, in dependency order."""
    for _ in range(6):
        grew = False
        for m in re.finditer(r"\b([A-Za-z_]\w*)\b", blob):
            grew |= d.resolve(m.group(1))
        for i, (names, _s) in enumerate(d.typedefs):
            if i not in d.chosen_types and i not in d.excluded and \
                    any(re.search(rf"\b{re.escape(n)}\b", blob) for n in names):
                d.chosen_types.append(i)
                grew = True
        for i, (names, _s) in enumerate(d.blocks):
            if i not in d.chosen_blocks and i not in d.excluded and \
                    any(re.search(rf"\b{re.escape(n)}\b", blob) for n in names):
                d.chosen_blocks.append(i)
                grew = True
        for i, (names, _s) in enumerate(d.macros):
            if i not in d.macro_chosen and i not in d.macro_excluded and \
                    re.search(rf"\b{re.escape(names[0])}\b", blob):
                d.macro_chosen.append(i)
                grew = True
        if not grew:
            break


def probe(unit: str, fn: str = "", sdk_hint: Path | None = None,
          verify_only: bool = False, prefer: tuple[str, list[str]] | None = None) -> dict:
    module, _, stem = unit.rpartition(":")
    module = module or "main"
    idx = W.sdk_index()
    fn = fn or stem
    sdk = sdk_hint or (idx[fn][0] if fn in idx else None)
    if sdk is None:
        return {"unit": unit, "error": "not an SDK symbol"}
    rp = M.unit_paths(module, stem)
    rtext = M.section_bytes(rp["retail"]).get(".text", b"")
    if not rtext:
        return {"unit": unit, "error": "no retail text"}
    extra = ["-i", f"src/sdk/{sdk.parent.name}"]
    tu = whole(sdk, fn, rtext, extra, prefer, tag=stem)
    if "error" in tu:
        return {"unit": unit, "sdk_src": str(sdk.relative_to(ROOT)), **tu}
    if verify_only:
        return {"unit": unit, "sdk_src": str(sdk.relative_to(ROOT)),
                "compiler": tu["compiler"], "flags": tu["flags"],
                "bytes": len(rtext), "whole_exact": True}
    OUT.mkdir(parents=True, exist_ok=True)
    dest = OUT / f"{module}__{stem}.c"
    built = OUT / f"{module}__{stem}.o"
    rstart = func_ranges(rp["retail"]).get(stem, (0, 0))[0]
    body = W.extract(sdk, fn)
    if body is None:
        return {"unit": unit, "error": "extract failed"}
    if fn != stem:
        body = re.sub(rf"\b{re.escape(fn)}\b", stem, body)
    statics = set()
    for line in sdk.read_text(errors="replace").splitlines():
        m = re.match(r"^static\s+[A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)\s*\([^;]*\)", line)
        if m:
            statics.add(m.group(1))

    # Which static helpers travel with the body is a measurement, not a guess: a helper
    # the whole TU kept as a call must stay a call (including it can make the standalone
    # compiler inline it -- SIInterruptHandler came out 928 B against retail's 836 B),
    # while a helper it inlined must have its definition present or the carve emits a
    # call (__ARChecksize: 1284 B of retail's 6132 B).  Both sets are tried.
    def helper_set(skip_calls: bool) -> tuple[list[str], set[str]]:
        out, names = [], set()
        pending = [n for n in statics if n not in (fn, stem)
                   and re.search(rf"\b{re.escape(n)}\s*\(", body)
                   and not (skip_calls and n in tu["refs"])]
        while pending:
            n = pending.pop()
            if n in names:
                continue
            h = W.extract(sdk, n)
            names.add(n)
            if h is None:
                continue
            out.append(h)
            pending += [m for m in statics if m not in names and m not in (fn, stem)
                        and re.search(rf"\b{re.escape(m)}\s*\(", h)
                        and not (skip_calls and m in tu["refs"])]
        return out, names

    best = None
    cache = {k: helper_set(k) for k in (True, False)}
    variants = [(True, True, False), (False, True, False), (True, False, False),
                (False, False, False), (True, True, True), (False, True, True),
                (True, False, True), (False, False, True)]
    for skip_calls, force_inline, narrowed in variants:
            helpers, hnames = cache[skip_calls]
            blob = body + "\n" + "\n".join(helpers)
            d = Decls(sdk)
            seed(d, blob)
            for _rnd in range(8):
                text = compose(d, body, helpers, narrowed, force_inline)
                dest.write_text(text)
                fixed = False
                for fl in FLAG_MATRIX:
                    ok, log = M.build(dest, built, tu["compiler"], extra + list(fl))
                    if not ok:
                        if best is None:
                            best = {"unit": unit, "error": "build failed",
                                    "log": log[-400:]}
                        if d.note(log):
                            fixed = True
                            break
                        continue
                    ranges = func_ranges(built)
                    csym = ranges.get(stem) or ranges.get(fn)
                    got = (M.section_bytes(built).get(".text", b"")
                           [csym[0]:csym[0] + csym[1]] if csym else b"")
                    if got != rtext:
                        d2 = first_diff(built, rp["retail"], csym[0] if csym else 0,
                                        rstart, csym[1] if csym else None)
                        d2.update({"unit": unit, "flags": fl, "narrowed": narrowed,
                                   "skip_calls": skip_calls, "force_inline": force_inline,
                                   "src": str(dest), "compiler": tu["compiler"]})
                        if best is None or "cand" not in best or \
                                abs(d2["len"][1] - d2["len"][0]) < \
                                abs(best["len"][1] - best["len"][0]):
                            best = d2
                        continue
                    # Confirm on a clean object path before claiming exactness: two
                    # concurrent probes sharing a work directory once produced exact
                    # results from each other's objects, and every one failed on
                    # recompile.  A candidate is only exact if it recompiles exact.
                    final_c = dest.with_suffix(".final.c")
                    final_o = dest.with_suffix(".final.o")
                    final_c.write_text(text)
                    ok3, _ = M.build(final_c, final_o, tu["compiler"], extra + list(fl))
                    rg = func_ranges(final_o)
                    fsym = rg.get(stem) or rg.get(fn)
                    ftxt = M.section_bytes(final_o).get(".text", b"")
                    unit_exact = ftxt == rtext
                    fgot = ftxt[fsym[0]:fsym[0] + fsym[1]] if fsym else b""
                    if ok3 and fgot == rtext and not unit_exact:
                        # the body is right but a helper definition travelled with it and
                        # the install compares the whole section: record it as a near miss
                        # rather than claim an exactness the gate will reject.
                        d3 = {"unit": unit, "error": "extra helper in .text",
                              "len": [len(rtext), len(ftxt)], "flags": fl,
                              "narrowed": narrowed, "skip_calls": skip_calls,
                              "force_inline": force_inline, "src": str(final_c),
                              "compiler": tu["compiler"]}
                        if best is None or "cand" not in best:
                            best = d3
                    if ok3 and fgot == rtext and unit_exact:
                        return {"unit": unit, "sdk_src": str(sdk.relative_to(ROOT)),
                                "src": str(final_c), "compiler": tu["compiler"],
                                "flags": fl, "extra_flags": extra, "bytes": len(rtext),
                                "narrowed": narrowed, "skip_calls": skip_calls,
                                "force_inline": force_inline, "text_exact": True}
                if not fixed:
                    break
    if best is None:
        best = {"unit": unit, "error": "no variant built"}
    best.setdefault("bytes", len(rtext))
    best.setdefault("sdk_src", str(sdk.relative_to(ROOT)))
    return best


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", action="append", default=[])
    ap.add_argument("--units-file", default="")
    ap.add_argument("--jobs", type=int, default=1)
    ap.add_argument("--json", default="")
    ap.add_argument("--verify-only", action="store_true")
    a = ap.parse_args(argv)
    units = list(a.unit)
    if a.units_file:
        for h in json.loads(Path(a.units_file).read_text()):
            if isinstance(h, dict) and "file" in h:
                u = f"main:{h['unit']}|{h['file']}|{h['func']}|{h.get('compiler','')}|" \
                    f"{','.join(h.get('flags') or [])}"
            else:
                u = h["unit"] if isinstance(h, dict) else h
            units.append(u)
    jobspec = []
    for u in units:
        if "|" in u:
            parts = u.split("|")
            prefer = (parts[3], parts[4].split(",")) if len(parts) > 4 and parts[3] else None
            jobspec.append((parts[0], parts[2], ROOT / parts[1], prefer))
        else:
            jobspec.append((u if ":" in u else f"main:{u}", "", None, None))
    rows = []
    if a.jobs > 1:
        from concurrent.futures import ThreadPoolExecutor
        with ThreadPoolExecutor(max_workers=a.jobs) as pool:
            rows = list(pool.map(
                lambda s: probe(s[0], s[1], s[2], a.verify_only, s[3]), jobspec))
    else:
        rows = [probe(s[0], s[1], s[2], a.verify_only, s[3]) for s in jobspec]
    for r in rows:
        if r.get("text_exact") or r.get("whole_exact"):
            print(f"EXACT {r['unit']:38} {r['bytes']:5} B  {r['flags']}")
        else:
            print(f"MISS  {r['unit']:38} {r.get('error', '')} "
                  f"len={r.get('len')} off={r.get('off')}")
            for l in (r.get("retail") or [])[:3]:
                print(f"        retail {l.strip()}")
            for l in (r.get("cand") or [])[:3]:
                print(f"        cand   {l.strip()}")
    if a.json:
        Path(a.json).write_text(json.dumps(rows, indent=1) + "\n")
    n = sum(1 for r in rows if r.get("text_exact"))
    print(f"{n}/{len(rows)} text-exact", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
