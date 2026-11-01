#!/usr/bin/env python3
"""Close SDK-scan hits whose only blocker is a file-scope static or helper of their own TU.

`tools/sdk_emit.py` reproduces an SDK function byte-exactly, but a split unit is one
function lifted out of a translation unit, so every file-scope object, typedef and
same-file callee it touched is gone.  The functions that sdk_emit leaves as
"does not compile" are exactly those, and the information needed to put them back is
still in `src/sdk`:

  1. the object's own declaration (`static u32 __AXOutDspReady;` -> `extern u32
     __AXOutDspReady;`) for every identifier the compiler reports as undefined;
  2. the retail label it must be bound to, which is free: sdk_match already proved the
     retail .text is byte-identical, so the candidate's relocation at an offset and
     retail's relocation at the same offset are the same reference.  Pairing the two
     tables by offset yields name -> retail symbol with no disassembly reading.

Two classes of hit need more than an `extern`, and both are mechanical:

  * a `static` helper the shipped TU defines is *inlined* into the function it is called
    from. Declaring it extern turns the inlined body into a call and the unit measures 0%.
    The definition is reproduced instead, so the compiler repeats retail's decision, and
    an object that does not reproduce the reference is reported rather than accepted.
  * a file-scope array the TU defines is addressed differently by MWCC (the `lis`/`addi`
    is hoisted above the intervening calls) from one it only sees declared. The definition
    is reproduced, the alias map renames it to the retail label, and the `data_extern`
    post step then makes it undefined again so this object owns no storage.

Acceptance is the same bar `tools/audit_tree.py --unit` applies: the unit's post step
(if any), the build's own chain (link_alias + autopost), then text equal, relocations
equal, no extra section.  A manifest entry therefore names the unit the way the
installer/build writes it (`module:unit` outside main).

Anything the pairing cannot settle (an offset that has a reloc on one side only) is
reported with its cause rather than guessed at.

    python3 tools/sdk_sweep.py --json /var/tmp/w/runs.json     # one index, all modules
    python3 tools/sdk_statics.py --runs /var/tmp/w/runs.json --out /var/tmp/w/st \\
        --manifest /var/tmp/w/st.json --report /var/tmp/w/st_report.json --jobs 8
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import make_tu  # noqa: E402
import sdk_emit  # noqa: E402

# The build's own post chain, in the order configure.py appends it.  audit_tree runs exactly
# these before scoring, so a unit is only "clean" here for the chain it will really get.
BUILD_CHAIN = ("link_alias.py", "autopost.py")

# A statement start: the type of a file-scope object begins after one of these.
_STMT_START = ";}{"


def _mask_directives(text: str) -> str:
    """Blank out preprocessor lines and comments without moving any other character.

    A declaration under `#if DEBUG` / `#else` is two declarations at the same indent; leaving
    the directives in place makes the statement before it look like `if DEBUG\\nconst char*`
    and the recovered type is garbage. Comments matter just as much: a `}` inside
    `/* ... */` or `// ...` moves the brace depth and swallows the declaration that follows,
    which shows up as a name the TU "does not declare".
    """
    out = list(text)
    i, n = 0, len(text)
    while i < n:
        ch = text[i]
        if ch in "\"'":
            i = _skip_literals(text, i)
            continue
        if ch == "/" and i + 1 < n and text[i + 1] == "/":
            j = text.find("\n", i)
            j = n if j < 0 else j
            for k in range(i, j):
                out[k] = " "
            i = j
            continue
        if ch == "/" and i + 1 < n and text[i + 1] == "*":
            j = text.find("*/", i + 2)
            j = n if j < 0 else j + 2
            for k in range(i, j):
                if out[k] != "\n":
                    out[k] = " "
            i = j
            continue
        i += 1
    # A multi-line directive continues on lines that do not start with '#', and those lines are
    # *code* to a brace counter: `#define M(reg,...)\n do {\n ...\n } while (0);` left a
    # file-scope `while (0);` behind, which GXTev.c then emitted above GXSetTevOp.
    return re.sub(r"(?m)^[ \t]*#(?:[^\n]*\\\n)*[^\n]*$",
                  lambda m: re.sub(r"[^\n]", " ", m.group(0)), "".join(out))


def _skip_literals(masked: str, i: int) -> int:
    """Index just past a string/character literal starting at `i`."""
    quote, j, n = masked[i], i + 1, len(masked)
    while j < n:
        if masked[j] == "\\":
            j += 2
            continue
        if masked[j] == quote:
            return j + 1
        j += 1
    return n


def _split_commas(text: str) -> list[str]:
    """Split a declarator list on top-level commas."""
    out, depth, cur = [], 0, ""
    for ch in text:
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur)
            cur = ""
            continue
        cur += ch
    out.append(cur)
    return out


def _last_ident(text: str) -> str:
    ids = re.findall(r"[A-Za-z_]\w*", text)
    return ids[-1] if ids else ""


def _strip_storage(head: str) -> str:
    """Drop storage classes/qualifiers a declaration's type does not need when injected."""
    return re.sub(r"\b(?:extern|static|register|auto)\b", "", head).strip()


def _declarator(group: str) -> tuple[str, str, str]:
    """(name, type head, declarator) for one declarator in a declaration statement.

    Handles the three shapes these SDK sources use: `u32 name[4]`,
    `CARDControl __CARDBlock[2]` and the function pointer `void (*LastState)(DVDCommandBlock*)`.
    A trailing attribute macro (`ATTRIBUTE_ALIGN(32)`) is not part of the declarator.
    """
    body = re.sub(r"\s+[A-Za-z_]\w*\s*\([^()]*\)\s*$", "", group)  # ATTRIBUTE_ALIGN(32)
    fp = re.search(r"\(\s*\*\s*(\w+)\s*\)\s*\([^()]*\)", body)
    if fp:
        head = _strip_storage(body[:fp.start()])
        return fp.group(1), head, body[fp.start():fp.end()]
    bare = re.sub(r"(?:\[[^\]]*\]\s*)+$", "", body)
    name = _last_ident(bare)
    if not name:
        return "", "", ""
    # Every dimension, not just the last: `static s16 __AXOutBuffer[3][320];` recovered as
    # `[3]` and every `__AXOutBuffer[x][y]` in the body then failed with "pointer/array required".
    m = re.search(rf"\b{re.escape(name)}\b\s*((?:\[[^\]]*\])*)", body)
    head = _strip_storage(body[:m.start()]) if m else ""
    return name, head, name + (m.group(1) if m and m.group(1) else "")


ATTRIBUTE_RE = re.compile(r"\b(?:ATTRIBUTE_ALIGN|__declspec|__attribute__|DECL_ALIGN|ASM_DECL)\b")


def _record(out: dict, text: str, start: int, end: int, func: bool,
            order: list | None = None, raw: str | None = None) -> None:
    """Record one file-scope declaration/definition by the names it declares.

    `text` is the masked copy used for *parsing*; `raw` is the same span of the original
    source, which is what gets reproduced. Slicing the masked copy instead threw away the
    preprocessor and kept both branches of every `#if DEBUG` block, so a reproduced helper
    was twice its real size and the compiler refused to inline it (GXTransform.c's
    __GXSetProjection, and GXSetProjectionv measured 0%).
    """
    stmt = text[start:end].strip()
    if not stmt or stmt.startswith(("*", "/")) or "asm" == stmt.split()[0]:
        return
    span = text[start:end]
    lead = len(span) - len(span.lstrip())
    emit = (raw[start + lead:end] if raw is not None else span).strip() or stmt
    _record_body(out, stmt, start, func, emit)
    if order is not None and not func:
        # one entry per source statement, with the names it declared, in source order
        order.append({"start": start, "stmt": emit,
                      "names": [n for n, d in out.items() if d.get("pos") == start]})


def _record_body(out: dict, stmt: str, start: int, func: bool, emit: str = "") -> None:
    """The body of _record, on an already-extracted statement."""
    emit = emit or stmt
    if func:
        # the signature, not the body: a body holds ';' on nearly every line
        m = re.search(r"([A-Za-z_]\w*)\s*\([^;{]*$", stmt.split("{", 1)[0], re.S)
        if not m:
            return
        name = m.group(1)
        prev = out.get(name)
        if prev and prev["kind"] != "proto":
            return
        # A TU that prototypes its helper at the top and defines it 600 lines down (reverb_hi.c's
        # ReverbHICallback): the *definition* is what has to be reproduced. Keeping the first
        # record made the helper an extern call, so the 260-byte unit measured 1.5%.
        out[name] = {"kind": "func", "text": emit, "pos": start,
                     "static": bool(re.match(r"^\s*static\b", stmt))}
        return
    if re.match(r"^typedef\b", stmt):
        m = re.search(r"\(\s*\*\s*(\w+)\s*\)", stmt)
        name = m.group(1) if m else _last_ident(re.sub(r"(?:\[[^\]]*\]\s*)+$", "", stmt))
        if name:
            out.setdefault(name, {"kind": "typedef", "text": emit + ";", "pos": start})
        return
    # Prototypes (`static void Foo(void);`) are the TU's own declarations, not definitions.
    proto = re.match(r"^(.*?)\b(\w+)\s*\(([^;]*)\)\s*$", stmt, re.S)
    if proto and "=" not in stmt and not ATTRIBUTE_RE.search(stmt):
        name = proto.group(2)
        head = _strip_storage(proto.group(1))
        if name and head and not re.search(r"\b(struct|union|enum)\s*$", head):
            out.setdefault(name, {"kind": "proto", "pos": start,
                                  "text": f"extern {head} {name}({proto.group(3)});"})
            return
    eq = stmt.find("=")
    if eq >= 0:
        decl_part = stmt[:eq]
    else:
        close = stmt.rfind("}")
        decl_part = stmt[close + 1:] if close >= 0 else stmt
        if not decl_part.strip():
            return
    for group in _split_commas(decl_part):
        name, head, declarator = _declarator(group)
        if not name:
            continue
        out.setdefault(name, {
            "kind": "extern" if re.match(r"^\s*extern\b", stmt) else "def",
            "text": emit + ";", "pos": start,
            "decl": f"{head or 'u32'} {declarator};",
            "verbatim": emit + ";",
        })


def file_scope_decls(text: str, order: list | None = None) -> dict[str, dict]:
    """name -> {kind, text, decl, ...} for every file-scope declaration in the TU.

    One pass over the translation unit instead of a regex per undefined identifier: the
    previous version recovered `u32 __AXPB[pvpb->index];` from a *use* inside a function body
    and then failed to compile, which is a far more expensive failure than a missing name.
    """
    masked = _mask_directives(text)
    out: dict[str, dict] = {}
    n = len(masked)
    start = i = depth = 0
    while i < n:
        ch = masked[i]
        if ch in "\"'":
            i = _skip_literals(masked, i)
            continue
        if ch == "{":
            depth += 1
        elif ch == "}":
            depth -= 1
            if depth == 0:
                j = i + 1
                while j < n and masked[j] in " \t\r\n":
                    j += 1
                if j >= n or masked[j] not in ";,":
                    head = masked[start:i + 1]
                    brace = head.rfind("{")
                    # `struct S { ... } name;` is one declaration that continues after the
                    # closing brace; `T name(args) { ... }` ended at it.
                    if re.search(r"\b(?:struct|union|enum)\b", head[:brace]) \
                            and ")" not in head[:brace]:
                        pass
                    else:
                        _record(out, masked, start, i + 1, True, order, raw=text)
                        start = i = j
                        continue
        elif ch == ";" and depth == 0:
            _record(out, masked, start, i, False, order, raw=text)
            start = i + 1
        i += 1
    return out


def decl_for(text: str, name: str, decls: dict | None = None) -> str | None:
    """An `extern` declaration for `name`, taken from the TU's own declaration.

    The split object references an object or function the retail translation unit defined
    itself (`static u32 __CARDEncode;`, `const char* __CARDVersion = "...";`), so the
    declaration only has to make the name reachable with the right type: drop `static`,
    keep the type, drop any initialiser.
    """
    d = (decls if decls is not None else file_scope_decls(text)).get(name)
    if not d:
        return None
    if d["kind"] == "typedef":
        return None
    if d["kind"] == "proto":
        return d["text"]
    if d["kind"] == "func":
        sig = d["text"].split("{")[0].strip()
        return f"extern {_strip_storage(sig)};".replace("  ", " ")
    return "extern " + d["decl"]


def defn_for(text: str, name: str, decls: dict | None = None) -> str | None:
    """The TU's own file-scope *definition* of `name`, initialiser dropped.

    Reproducing the definition (rather than declaring it extern) is what makes MWCC emit
    retail's code for an object it knows is defined in this translation unit; `data_extern`
    removes the storage again afterwards.
    """
    d = (decls if decls is not None else file_scope_decls(text)).get(name)
    if not d or d["kind"] != "def" or "decl" not in d:
        return None
    return d["decl"]


def verbatim_def(text: str, name: str, decls: dict | None = None) -> str | None:
    """The TU's declaration of `name` exactly as written, initialiser included.

    A constant the SDK source loads from an inline `asm` block (`lis r10, i2fMagic@ha`) is a
    label in *this* translation unit: MWCC rejects an undeclared or extern one with "illegal
    use of label ... can only use label difference". It has to be defined here, values and
    all, and retail's unit owns those bytes too.
    """
    if not re.search(rf"\b{re.escape(name)}\s*@(?:ha|h|lha|h|l|lo)\b", text):
        return None
    d = (decls if decls is not None else file_scope_decls(text)).get(name)
    if not d or d["kind"] not in ("def", "extern") or "verbatim" not in d:
        return None
    return d["verbatim"]


def typedef_for(text: str, name: str, decls: dict | None = None) -> str | None:
    d = (decls if decls is not None else file_scope_decls(text)).get(name)
    if d and d["kind"] == "typedef":
        return d["text"]
    return None


def source_macros(text: str, upto: int) -> dict[str, str]:
    """name -> the full `#define` text for every macro the TU defined before `upto`.

    A split unit is one function lifted out of a translation unit, so the TU's own macros are
    gone too: AXOut.c's `BUFFER_MEMSET(buffer,size)` is a six-line `for` loop defined at line
    136, and without it `__AXOutInit` compiles to a call to an undeclared function instead of
    the loop retail has (928 bytes of retail, 472 of candidate).
    """
    out: dict[str, str] = {}
    lines = text[:upto].splitlines()
    i = 0
    while i < len(lines):
        m = re.match(r"\s*#\s*define\s+(\w+)", lines[i])
        if not m:
            i += 1
            continue
        block = [lines[i]]
        while block[-1].rstrip().endswith("\\") and i + 1 < len(lines):
            i += 1
            block.append(lines[i])
        out.setdefault(m.group(1), "\n".join(b.lstrip() if n else b
                                             for n, b in enumerate(block)))
        i += 1
    return out


def needed_macros(macro_defs: dict[str, str], texts: list[str]) -> list[str]:
    """The macros `texts` use, transitively, in definition order."""
    order = {name: i for i, name in enumerate(macro_defs)}
    seen: set[str] = set()
    stack = list(texts)
    while stack:
        t = stack.pop()
        for name in set(re.findall(r"[A-Za-z_]\w*", t)):
            if name in macro_defs and name not in seen:
                seen.add(name)
                stack.append(macro_defs[name])
    return [macro_defs[n] for n in sorted(seen, key=lambda n: order[n])]


def type_closure(stmt: str, decls: dict, order: list[dict]) -> list[dict]:
    """The TU's own type statements that `stmt` needs, in source order, transitively.

    An object reproduced from the TU (`static XY XYNTSC[12] = {...}`) names a typedef the
    emitted translation unit does not have: injecting the object without its type is a
    "'{' expected" on the very line the object came from. A `typedef struct XY {...} XY;` is
    the definition, so the struct tag it uses has to come along too.
    """
    tags: dict[str, dict] = {}
    for rec in order:
        m = re.match(r"(?:typedef\s+)?(?:struct|union|enum)\s+(\w+)\s*\{", rec["stmt"])
        if m:
            tags.setdefault(m.group(1), rec)
    out: list[tuple[int, str]] = []
    seen: set[str] = set()

    def visit(text: str, depth: int = 0) -> None:
        if depth > 8:
            return
        for ident in sorted(set(re.findall(r"[A-Za-z_]\w*", text))):
            d = decls.get(ident)
            if not d or d.get("kind") != "typedef" or d["text"] in seen:
                continue
            seen.add(d["text"])
            visit(d["text"], depth + 1)
            out.append((d["pos"], d["text"]))
        for tag in sorted(set(re.findall(r"\b(?:struct|union|enum)\s+(\w+)", text))):
            rec = tags.get(tag)
            if not rec:
                continue
            body = rec["stmt"] + ";"
            if body in seen:
                continue
            seen.add(body)
            visit(body, depth + 1)
            out.append((rec["start"], body))

    visit(stmt)
    return [{"pos": p, "text": t} for p, t in sorted(set(out))]


def symbol_offset(obj: Path, names: list[str]) -> int:
    """Offset of the first defined symbol in `names`, or 0."""
    want = set(names)
    best = 0
    for line in subprocess.run([str(M.BIN / "powerpc-eabi-readelf"), "-sW", str(obj)],
                               capture_output=True, text=True).stdout.splitlines():
        p = line.split()
        if len(p) < 8 or not p[6].isdigit() or p[6] == "0":
            continue
        if p[7] in want:
            val = int(p[1], 16)
            best = val if not best else min(best, val)
    return best


def reloc_entries(obj: Path) -> dict[tuple[str, int], tuple[str, str]]:
    """(section, offset) -> (reloc type, symbol) for every relocation in the object."""
    out: dict[tuple[str, int], tuple[str, str]] = {}
    cur = ""
    for line in subprocess.run([str(M.BIN / "powerpc-eabi-readelf"), "-rW", str(obj)],
                               capture_output=True, text=True).stdout.splitlines():
        m = re.match(r"Relocation section '\.rela?(\S+)'", line)
        if m:
            cur = m.group(1)
            continue
        m = re.match(r"([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]+)\s+(\S+)\s+([0-9A-Fa-f]+)\s+(\S+)",
                     line.strip())
        if m and cur:
            out[(cur, int(m.group(1), 16) & ~3)] = (m.group(3), m.group(5))
    return out


def symbol_size(obj: Path, names: list[str]) -> int:
    """Size of the first defined symbol in `names`, or 0."""
    want = set(names)
    for line in subprocess.run([str(M.BIN / "powerpc-eabi-readelf"), "-sW", str(obj)],
                               capture_output=True, text=True).stdout.splitlines():
        p = line.split()
        if len(p) < 8 or not p[6].isdigit() or p[6] == "0":
            continue
        if p[7] in want:
            # readelf prints a symbol's Size in *decimal* (its Value is hex): reading it as hex
            # made every size comparison true, so the retraction guard silently passed.
            return int(p[2])
    return 0


def reloc_pairs(obj: Path, retail: Path, shift: int = 0) -> tuple[dict[str, str], list[str]]:
    """Candidate reloc name -> retail reloc name, paired by (section, offset).

    `shift` is the candidate's own start offset for the unit's function. A candidate object can
    carry reproduced helper bodies above the function it was built for, and pairing from the
    section start then compares unrelated instructions: the alignment is the *function*, not the
    section, because retail's split object holds nothing but the function.
    """
    cand = {k: v[1] for k, v in reloc_entries(obj).items()}
    ret = {k: v[1] for k, v in reloc_entries(retail).items()}
    if shift:
        cand = {(s, o - shift): n for (s, o), n in cand.items() if s == ".text" and o >= shift}
    mapping: dict[str, str] = {}
    problems: list[str] = []
    for key, name in cand.items():
        if name.startswith(("@", "...")):
            # compiler-local pool/extab labels and section pseudo-symbols have no C name;
            # they are resolved in the object (autopost / data_extern), never by a #define.
            continue
        other = ret.get(key)
        if other is None:
            problems.append(f"{key[0]}+{key[1]:X}: candidate {name} has no retail reloc")
            continue
        if name != other:
            mapping[name] = other
    return mapping, problems


def retail_call_targets(obj: Path, retail: Path, shift: int, names: set[str]) -> dict[str, str]:
    """Same-TU helpers that retail *calls* out of line, with the symbol it calls.

    Only a call relocation counts. Any other pairing at the same offset is an artefact of the
    candidate being longer than retail (a helper retail inlined is absent from retail's table
    entirely), and retracting a definition on that evidence removes an inlined helper: with
    just offset pairing, GXTransform.c's static WriteProjPS was dropped because retail's table
    has a *data* relocation where the candidate has the call.
    """
    cand = reloc_entries(obj)
    ret = reloc_entries(retail)
    out: dict[str, str] = {}
    for (sec, off), (typ, name) in cand.items():
        if sec != ".text" or name not in names or "REL24" not in typ:
            continue
        other = ret.get((sec, off - shift))
        if other and "REL24" in other[0] and other[1] != name:
            out[name] = other[1]
    return out


def reloc_names(obj: Path) -> set[str]:
    return {n for n in M.referenced_symbols(obj) if not n.startswith("@")}


def section_symbols(obj: Path) -> dict[str, list[tuple[int, str]]]:
    """section -> [(value, name)] for defined symbols, from the object's own headers."""
    secs: dict[str, str] = {}
    for line in subprocess.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(obj)],
                               capture_output=True, text=True).stdout.splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)", line)
        if m:
            secs[m.group(1)] = m.group(2)
    out: dict[str, list[tuple[int, str]]] = {}
    for line in subprocess.run([str(M.BIN / "powerpc-eabi-readelf"), "-sW", str(obj)],
                               capture_output=True, text=True).stdout.splitlines():
        p = line.split()
        if len(p) < 8 or not p[6].isdigit() or p[3] not in ("OBJECT", "NOTYPE"):
            continue
        sec = secs.get(p[6])
        if not sec:
            continue
        out.setdefault(sec, []).append((int(p[1], 16), p[7]))
    return out


def externize_args(obj: Path, retail: Path, alias: dict[str, str] | None = None) -> list[str]:
    """`data_extern.py` arguments that move this object's own storage to the retail data units.

    Only sections retail's unit does not own are touched: a section retail does own here is
    real content of this unit and must keep its bytes.  Each symbol is made undefined under
    the retail name the relocation pairing already found for it (a symbol nothing references
    keeps its own name - it stays unreferenced either way).
    """
    alias = alias or {}
    have = set(M.section_bytes(retail))
    mine = section_symbols(obj)
    args: list[str] = []
    for sec, syms in sorted(mine.items()):
        if sec in (".text",) or sec in have or not syms:
            continue
        named = [(v, n) for v, n in syms if not n.startswith("...")]
        if not [(v, n) for v, n in named if not n.startswith("@")]:
            # Only the compiler's own pool entries (`@38`). Those are not storage this object
            # can give up: retail reaches the same constant through a module-level symbol, and
            # tools/pool_sym.py is what retargets them. Externizing the section first made the
            # label undefined and pool_sym then refused ("public symbols must already agree").
            continue
        base = min(named)[1] if named else min(syms)[1]
        target = alias.get(base, base)
        args += ["--section", f"{sec}={target}"]
        for _value, name in sorted(syms):
            # keep the symbol's own (already retail) name; --sym only unbinds it. Mapping it to
            # the section base would point every static in the block at the first one.
            args += ["--sym", f"{name}={alias.get(name, name)}"]
    return args


def unit_obj(module: str, unit: str) -> str:
    sub = "src" if module == "main" else f"{module}/src"
    return f"build/GF7E01/{sub}/{unit}.o"


def post_command(module: str, unit: str, trim: list[str], args: list[str]) -> str:
    """The unit's registered post step: the object rewrites this unit needed."""
    path = unit_obj(module, unit)
    parts = []
    if trim:
        parts.append(f"$python tools/trim_dead.py {path} " + " ".join(trim))
    if args:
        parts.append(f"$python tools/data_extern.py {path} " + " ".join(args))
    return " && ".join(parts)


def apply_post(obj: Path, retail: Path, trim: list[str], args: list[str]) -> None:
    if trim:
        subprocess.run([sys.executable, str(ROOT / "tools" / "trim_dead.py"), str(obj), *trim],
                       capture_output=True, cwd=ROOT, check=False)
    if args:
        subprocess.run([sys.executable, str(ROOT / "tools" / "data_extern.py"), str(obj), *args],
                       capture_output=True, cwd=ROOT, check=False)


def apply_chain(obj: Path, retail: Path) -> None:
    """Run the build's own post chain on a compiled object (audit_tree does the same)."""
    for tool in BUILD_CHAIN:
        t = ROOT / "tools" / tool
        if t.is_file():
            subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                           capture_output=True, cwd=ROOT, check=False)


def reloc_diff(obj: Path, retail: Path, limit: int = 3) -> list[str]:
    """The first few (section, offset, kind, name) rows the two tables disagree on."""
    def rows(p: Path) -> list[str]:
        out: list[str] = []
        cur = ""
        for line in subprocess.run([str(M.BIN / "powerpc-eabi-readelf"), "-rW", str(p)],
                                   capture_output=True, text=True).stdout.splitlines():
            m = re.match(r"Relocation section '\.rela?(\S+)'", line)
            if m:
                cur = m.group(1)
                continue
            m = re.match(r"([0-9A-Fa-f]{8})\s+\S+\s+(\S+)\s+\S+\s+(\S+)", line.strip())
            if m and cur:
                out.append(f".{cur}+{m.group(1)} {m.group(2)} {m.group(3)}")
        return out
    a, b = rows(obj), rows(retail)
    return [f"cand {x}" for x in a if x not in b][:limit] + \
           [f"retail {x}" for x in b if x not in a][:limit]


def diagnostic_names(log: str) -> set[str]:
    """Every identifier a compiler diagnostic points at.

    `undefined identifier` is the common one, but the SDK sources reach for a constant from
    an inline `asm` block (`illegal use of label (i2fMagic)`) and for a file-local type,
    and both name the identifier in a different sentence.
    """
    names: set[str] = set()
    for pattern in (r"undefined identifier '(\w+)'",
                    r"illegal use of label \((\w+)\)",
                    r"'call of non-function': \w+ '?\s*(\w+)'",
                    r"non-function '?(\w+)'?",
                    r"'?(\w+)'? is not a member",
                    r"undeclared identifier '?(\w+)'?"):
        names |= set(re.findall(pattern, log))
    return names


def first_error(log: str) -> str:
    """The first compiler diagnostic as `line text -- message`."""
    lines = log.splitlines()
    for i, line in enumerate(lines):
        if "Error:" in line:
            msg = next((l.lstrip("# ").strip() for l in lines[i + 1:i + 4]
                        if l.lstrip("# ").strip()), "")
            return f"{line.lstrip('# ').strip()[:70]} -- {msg[:90]}"
    return log.strip().splitlines()[-1][:160] if log.strip() else ""


def snapshot_retail(module: str, unit: str, out_dir: Path) -> Path:
    """A private, *sticky* copy of the unit's retail object.

    Sticky because the tree is re-split by every install: a snapshot refreshed mid-rebuild
    captures a half-written object and the same unit flips between green and red from run to
    run. A copy is only taken when there is none, and only if the live object is readable and
    has .text.
    """
    live = M.unit_paths(module, unit)["retail"]
    snap = out_dir / "retail" / f"{module}__{unit}.o"
    if not live.is_file():
        return snap
    try:
        if not M.section_bytes(live).get(".text"):
            return snap
    except Exception:
        return snap
    # Refresh whenever the live object is readable and an install is not mid-staging it. An
    # out_dir reused across passes used to keep a snapshot from a *previous split*: the unit
    # then scored 100% against an object that no longer exists, and install_units dropped it
    # with extra sections the lane had never seen.
    if snap.is_file() and snap.stat().st_size and not install_running():
        try:
            if snap.read_bytes() == live.read_bytes():
                return snap
        except OSError:
            pass
    snap.parent.mkdir(parents=True, exist_ok=True)
    snap.write_bytes(live.read_bytes())
    return snap


def install_running() -> bool:
    """True while another process holds the install lock (the tree is being re-split)."""
    import fcntl

    lock_path = ROOT / "build" / "scratch" / "install.lock"
    if not lock_path.is_file():
        return False
    with open(lock_path, "a+") as lock:
        try:
            fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except OSError:
            return True
        fcntl.flock(lock, fcntl.LOCK_UN)
    return False


def attempt(cand: dict, unit: str, module: str, out_dir: Path, flags: list[str],
            level: int, max_rounds: int = 12) -> dict:
    """Emit, compile, derive external/definitions/aliases, accept only when audit-clean.

    `level` 0 declares everything the TU defined externally; `level` 1 reproduces the TU's
    own definitions (static helpers, file-scope arrays) so inlining and address scheduling
    are the shipped TU's.
    """
    sdk = ROOT / cand["file"]
    func = cand["func"]
    compiler = cand["compiler"]
    retail = snapshot_retail(module, unit, out_dir)
    if not retail.is_file():
        return {"why": "no retail object"}
    # The build chain reads the *module*, not just this unit: pool_sym verifies the bytes of a
    # pool constant by finding the symbol in a sibling retail object, and the snapshot's
    # directory holds one file. Point the chain at the live object so its neighbours are there;
    # every verdict is still scored against the snapshot.
    live_retail = M.unit_paths(module, unit)["retail"]
    chain_retail = live_retail if live_retail.is_file() else retail
    text = sdk.read_text(errors="replace")
    recipe: dict = {"extern": [], "alias": {}, "proto": [], "def": [], "func": [],
                    "type": []}
    src = out_dir / f"{unit}.c"
    obj = out_dir / f"{unit}.o"
    declared: set[str] = set()
    injected: set[str] = set()
    globalise = sdk_emit.retail_symbol_type(module, unit) == "T"
    why = "round limit"
    # retail was linked with `-sdata 0 -sdata2 0` (dtk-template's REL flags), so a literal the
    # source does not declare lives in the module's named rodata and is reached with lis/addi.
    # The default flags give the unit a private .sdata2 pool entry and an SDA21 `@N` reference,
    # which no #define can rename; the retry is what lets tools/pool_sym.py pair and retarget.
    post_args: list[str] = []
    flags_now = list(flags)
    tried_pool_flags = any(f in ("-sdata2",) for f in flags_now)

    stmts: list[dict] = []
    decls = file_scope_decls(text, stmts)
    body_text = make_tu.extract(sdk, func)
    # The TU's own macros, defined above the function it defines.
    # Position of the *definition*, not the first mention: a macro the function's inline asm
    # uses (`#define qr0 0` above GXLoadTexMtxImm) is defined long after the first prototype
    # that names the function, and keying on `text.find(func)` cut it off.
    at = decls.get(func, {}).get("pos")
    macro_defs = source_macros(text, at if at is not None else
                               (text.find(func) if func in text else len(text)))
    # Same-TU functions reproduced as definitions. A name that retail *calls* out of line is a
    # split unit of its own, not an inlined helper: retract the definition (see below).
    func_defs: dict[str, str] = {}
    # Names retail resolves as a call into another split unit: never reproduce their body.
    extern_only: set[str] = set()
    # Level 3: do not reproduce same-TU helper bodies at all. A helper retail kept as its own
    # split unit (CARDBios.c's __CARDSetDiskID, called by CARDInit) is inlined by MWCC as soon
    # as its definition is visible; the call, the register allocation and the frame all change
    # and the unit measures 25%. Retracting every helper definition is the complementary
    # assumption to level 2, and it is exactly what retail's own split proves when the call
    # survives: the helper is not in this unit.
    no_inline_defs = level >= 3

    def fill(name: str) -> str | None:
        """Declare or define `name`; return a cause when the TU cannot supply it."""
        if name in declared:
            return None
        declared.add(name)
        d = decls.get(name)
        # A helper is "called" if the target calls it *or* a reproduced helper does: retail
        # inlined WriteProjPS into __GXSetProjection, which is inlined into GXSetProjectionv,
        # and only the reproduced __GXSetProjection body mentions it.
        in_body = bool(re.search(rf"\b{re.escape(name)}\s*\(",
                                 body_text + "\n" + "\n".join(recipe["func"])))
        if level >= 1 and d and d["kind"] == "func" and in_body \
                and name not in extern_only and not no_inline_defs:
            # A function the shipped TU defines itself - static or not - is inlined when its
            # definition is visible. Reproduce the definition and let trim_dead drop the
            # out-of-line copy if the compiler made one and nothing references it.
            recipe["func"].append(d["text"])
            func_defs[name] = d["text"]
            injected.add(name)
            # A reproduced helper is called by another reproduced helper that the emitter
            # places *above* it; without a prototype the first call is an implicit `int`
            # declaration and the definition is a redeclaration error.
            # The prototype has to keep the definition's own linkage: an `extern F(...)`
            # emitted above a `static void F(...) {...}` makes MWCC treat the helper as
            # externally visible and it stops inlining the single call site retail inlined
            # (reverb_hi.c's ReverbHICallback: 252-byte call instead of a 260-byte body).
            sig = re.sub(r"^\s*asm\s+", "", d["text"].split("{", 1)[0]).strip()
            proto = sig + ";"
            if proto not in recipe["proto"]:
                recipe["proto"].append(proto)
            return None
        if level >= 1:
            v = verbatim_def(text, name, decls)
            if v:
                recipe["def"].append(v)
                injected.add(name)
                return None
            o = defn_for(text, name, decls)
            if o:
                recipe["def"].append(o)
                injected.add(name)
                return None
        t = typedef_for(text, name, decls)
        if t:
            # A file-local type (`typedef struct XY {...} XY;`) the body mentions: without it
            # the unit does not compile at all (`no declaration for XY`).
            recipe["type"].append(t)
            return None
        d2 = decl_for(text, name, decls)
        if d2:
            if d and d["kind"] == "proto":
                recipe["proto"].append(d2)
            else:
                recipe["extern"].append(d2)
            return None
        return name

    def pairs(o: Path) -> tuple[dict[str, str], list[str]]:
        """Reloc pairing aligned on the unit's function, not the section start."""
        return reloc_pairs(o, retail, shift=symbol_offset(o, [unit, func]))

    def resolve(obj: Path) -> tuple[dict[str, str], list[str]]:
        """Alias map for this compile, filling in anything the aliases need declared."""
        mapping, problems = pairs(obj)
        keep = {}
        for name, target in mapping.items():
            if name in recipe["alias"]:
                continue
            if name not in declared and fill(name) not in (None,):
                # Nothing in the TU can name this symbol (a header declares it under its own
                # name); renaming it would leave an undeclared identifier. link_alias does the
                # same rename in the object, so let the build chain own it.
                continue
            keep[name] = target
        return keep, problems

    if level >= 2:
        # MWCC folds a reference to a file-scope static into a *section-relative constant*
        # (`.text` says `addi r5,r5,0x4d00` = &__AXPB - .bss), so the constant only matches
        # retail if every static before it has the same size in the same section.  Reproduce
        # the TU's whole file-scope data layout in declaration order, each statement once;
        # the sections that belong to other split units are externized again below.
        for rec in stmts:
            if not rec["names"]:
                continue
            if not all(decls[n]["kind"] in ("def", "extern") for n in rec["names"]):
                continue
            # The object's own type (a file-local typedef, and the struct tag behind it) is
            # part of reproducing the statement, not something to discover from a diagnostic:
            # MWCC reports a missing type as "';' expected" and never names it.
            for t in type_closure(rec["stmt"], decls, stmts):
                if t["text"] not in recipe["type"]:
                    recipe["type"].append(t["text"])
            recipe["def"].append(rec["stmt"] + ";")
            for name in rec["names"]:
                declared.add(name)
                injected.add(name)

    for _ in range(max_rounds):
        used = [body_text]
        for key in ("extern", "proto", "def", "func", "type"):
            used += [str(x) for x in recipe.get(key) or []]
        recipe["macro"] = needed_macros(macro_defs, used)
        src.write_text(sdk_emit.emit(sdk, func, unit, recipe, globalise=globalise))
        ok, log = M.build(src, obj, compiler, flags_now)
        if not ok:
            missing = sorted(set(re.findall(r"'([^']+)' cannot be opened", log)))
            if missing:
                return {"why": f"missing include {missing[0]}"}
            names = sorted(diagnostic_names(log))
            todo = [n for n in names if n not in declared]
            if not todo:
                return {"why": "does not compile", "detail": first_error(log)}
            bad = [c for c in (fill(n) for n in todo) if c]
            if bad:
                return {"why": f"no declaration for {bad[0]}"}
            continue
        trim_done: list[str] = []
        if level >= 1 and func_defs:
            # A reproduced helper that retail *calls* is not an inlined helper at all: it is
            # another split unit of the same shipped TU (AXVPB.c's __AXServiceVPB is fn_80147BFC).
            # Reproducing its body put 1.8 KB of another unit's code in this unit's .text and
            # measured 1%. Retract the definition so the call is the cross-unit call retail
            # made, and let the alias map bind the name to the retail symbol.
            # Pairing only means anything when the candidate's function is exactly as long as
            # retail's: with a different instruction count the k-th call is not the same call,
            # and retracting on that evidence removed helpers dvd.c genuinely inlines.
            same_shape = symbol_size(obj, [unit, func]) == len(M.section_bytes(retail)
                                                               .get(".text", b""))
            calls = retail_call_targets(obj, retail, symbol_offset(obj, [unit, func]),
                                        set(func_defs) - {func}) if same_shape else {}
            if calls:
                for n, target in calls.items():
                    block = func_defs.pop(n)
                    if block in recipe["func"]:
                        recipe["func"].remove(block)
                    injected.discard(n)
                    declared.discard(n)
                    extern_only.add(n)
                    d2 = decl_for(text, n, decls)
                    if d2:
                        recipe["extern"].append(d2)
                    recipe["alias"].setdefault(n, target)
                continue
        if level >= 1:
            mine, theirs = M.defined_symbols(obj), M.defined_symbols(retail)
            trim_done = sorted(n for n in injected if n in mine and n not in theirs
                               and decls.get(n, {}).get("kind") == "func")
            if trim_done:
                apply_post(obj, retail, trim_done, [])
        if level >= 1:
            # A definition the TU owns can only be learned from a reference the body makes: a
            # header-declared array (`__CARDBlock`) is never reported undefined. This has to
            # run before the text check - the text is wrong *because* the definition is not
            # there to be inlined or hoisted - and it is what makes level 1 different.
            added = False
            for name in sorted(reloc_names(obj)):
                if name in declared:
                    continue
                before = len(recipe["def"]) + len(recipe["func"])
                fill(name)
                added |= len(recipe["def"]) + len(recipe["func"]) > before
            if added:
                continue
        score = M.score(module, unit, obj, retail=retail)
        if score.get("pct", 0) < 100.0:
            if level >= 2:
                return {"why": f"text {score.get('pct'):.1f}% with the TU's own data layout",
                        "detail": sorted(injected)[:6]}
            return {"escalate": True, "detail": first_error(log)}
        # The build's structural retargets (a private pool constant, a jump table, a local
        # symbol) have to run *before* any section is externized: data_extern makes the
        # compiler's @N pool label undefined, and pool_sym can then no longer see that this
        # object owns bytes retail reaches through a module-level .sdata2 symbol.
        apply_chain(obj, chain_retail)
        new, problems = resolve(obj)
        if new:
            recipe["alias"].update(new)
            continue
        if problems and externize_args(obj, retail, recipe["alias"]):
            # A relocation inside a section this unit should not own (a static's initialiser
            # pointer, say) has no retail counterpart. Move the storage out, then pair again.
            # The arguments are kept: the *source* re-creates the section on the next compile,
            # and the caller's post step is the only thing that removes it again.
            early = externize_args(obj, retail, recipe["alias"])
            post_args.extend(a for a in early if a not in post_args)
            subprocess.run([sys.executable, str(ROOT / "tools" / "data_extern.py"), str(obj),
                            *early], capture_output=True, cwd=ROOT, check=False)
            new2, problems = resolve(obj)
            if new2:
                recipe["alias"].update(new2)
                continue
        if problems:
            return {"why": "candidate has a reference retail resolves at compile time",
                    "detail": problems[:4]}
        # Final, reproducible pass: compile the converged recipe again and derive the post step
        # from *that* object. Arguments accumulated from earlier rounds name symbols the final
        # compile does not have (".data=@3"), the post step then fails quietly, and the unit
        # looks clean here while install_units recompiles it with extra sections.
        src.write_text(sdk_emit.emit(sdk, func, unit, recipe, globalise=globalise))
        ok2, log2 = M.build(src, obj, compiler, flags_now)
        if not ok2:
            return {"why": "does not compile", "detail": first_error(log2)}
        # A `static` helper the compiler inlined *and* emitted a standalone body for is not part
        # of retail's unit (dtk split it into its own); its body was trimmed above.
        trim = trim_done
        apply_chain(obj, chain_retail)
        args = externize_args(obj, retail, recipe["alias"])
        apply_post(obj, retail, trim, args)
        apply_chain(obj, chain_retail)
        verdict = M.score(module, unit, obj, retail=retail)
        good = bool(verdict.get("ok")) and bool(verdict.get("reloc_equal")) \
            and not verdict.get("extra_sections")
        if good:
            return {"done": True, "src": str(src), "compiler": compiler, "flags": flags_now,
                    "recipe": recipe, "obj": str(obj), "post_args": args,
                    "post_trim": trim}
        if verdict.get("extra_sections"):
            return {"why": f"extra sections {verdict['extra_sections']}",
                    "post_args": args}
        if not verdict.get("reloc_equal"):
            if not tried_pool_flags and any(n.startswith("@") for n in reloc_names(obj)):
                tried_pool_flags = True
                flags_now = flags_now + [f for f in ("-sdata", "0", "-sdata2", "0")
                                         if f not in flags_now]
                continue
            return {"why": "relocations differ after alias fixpoint",
                    "detail": reloc_diff(obj, retail), "post_args": args, "flags": flags_now}
        why = f"score {verdict.get('pct')}%"
        return {"why": why, "post_args": args}
    return {"why": why}


LEVELS = (0, 1, 2, 3)

# Rank for reporting: a text or relocation mismatch is more informative than a compile error a
# higher level reintroduced, and the deepest result is the one worth reporting. A compile error
# at a low level is not terminal either - the next level supplies the definitions that make it
# compile - so every level is attempted.


def rank(res: dict) -> int:
    """How far a failure got: a text or relocation mismatch is more informative than a
    compile error a higher level reintroduced, and the reported cause must be the deepest one."""
    why = str(res.get("why", ""))
    if res.get("done"):
        return 5
    if why.startswith(("relocations differ", "extra sections")):
        return 4
    if why.startswith("text "):
        return 3
    if why.startswith("does not compile"):
        return 1
    return 2


def try_unit(run: dict, out_dir: Path, flags: list[str]) -> dict:
    unit = run["units"][0]
    module = run.get("module") or "main"
    cands = [{"file": run["file"], "func": run["funcs"][0], "compiler": run["compiler"]}]
    for alt in run.get("alts") or []:
        if not any(alt["file"] == c["file"] and alt["func"] == c["func"] for c in cands):
            cands.append(alt)
    last: dict = {"why": "no candidate source"}
    best = -1
    for cand in cands:
        # Climb the ladder for one candidate as far as it goes: a level that cannot name a
        # cause other than "this level's recipe was not enough" is a reason to escalate, not
        # to stop.  Stopping at level 1 was hiding the data-layout recipe from every unit
        # whose helper list only settled at level 0.
        for level in LEVELS:
            res = attempt(cand, unit, module, out_dir, flags, level)
            if res.get("done"):
                res.update({"unit": unit, "module": module, "size": run["size"],
                            "file": cand["file"], "func": cand["func"]})
                return res
            if res.get("why") and rank(res) >= best:
                best = rank(res)
                last = dict(res)
        if last.get("why") not in (None, "no candidate source"):
            last["file"] = cand["file"]
            if str(last.get("why", "")).startswith(("text ", "extra sections",
                                                    "relocations differ")):
                break
    last.update({"unit": unit, "module": module, "size": run["size"]})
    return last


def key_of(res: dict) -> str:
    return res["unit"] if res.get("module") in (None, "", "main") else f"{res['module']}:{res['unit']}"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--runs", required=True)
    ap.add_argument("--out", default="/var/tmp/sdk_statics")
    ap.add_argument("--manifest", default="")
    ap.add_argument("--report", default="")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--module")
    ap.add_argument("--unit", action="append", default=[], help="restrict to these units")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--jobs", type=int, default=8)
    args = ap.parse_args(argv)
    runs = json.loads(Path(args.runs).read_text())["runs"]
    singles = [r for r in runs if len(r["units"]) == 1]
    if args.module:
        singles = [r for r in singles if (r.get("module") or "main") == args.module]
    if args.unit:
        want = set(args.unit)
        singles = [r for r in singles if r["units"][0] in want]
    if args.limit:
        singles = singles[: args.limit]
    out_dir = Path(args.out)
    out_dir.mkdir(parents=True, exist_ok=True)
    flags = args.flags.split()
    singles.sort(key=lambda r: r["size"])

    def work(r: dict) -> dict:
        res = try_unit(r, out_dir, flags)
        status = "ready" if res.get("done") else "miss "
        print(f"  {status} {key_of(res):24s} {r['size']:5d}B  "
              f"{'' if res.get('done') else res.get('why', '')}", flush=True)
        return res

    if args.jobs > 1:
        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            results = list(pool.map(work, singles))
    else:
        results = [work(r) for r in singles]
    hits = [r for r in results if r.get("done")]
    fails = [r for r in results if not r.get("done")]
    if args.manifest:
        entries = []
        for h in hits:
            e = {"unit": key_of(h), "src": h["src"], "compiler": h["compiler"],
                 "flags": h["flags"]}
            if h.get("post_args") or h.get("post_trim"):
                e["post"] = post_command(h["module"], h["unit"], h.get("post_trim") or [],
                                         h.get("post_args") or [])
            entries.append(e)
        Path(args.manifest).write_text(json.dumps(entries, indent=1) + "\n")
    if args.report:
        Path(args.report).write_text(json.dumps({
            "ready": [{"unit": key_of(h), "module": h["module"], "size": h["size"],
                       "src": h["src"], "file": h["file"], "func": h["func"],
                       "recipe": h["recipe"], "post": h.get("post_args") or [],
                       "trim": h.get("post_trim") or []}
                      for h in hits],
            "failed": [{"unit": key_of(f), "module": f["module"], "size": f["size"],
                        "why": f.get("why"), "detail": f.get("detail"),
                        "file": f.get("file")} for f in fails]}, indent=1) + "\n")
    by_cause: dict[str, int] = {}
    for f in fails:
        cause = re.sub(r"\d+(\.\d+)?", "N", str(f.get("why", "")))
        by_cause[cause] = by_cause.get(cause, 0) + 1
    print(json.dumps({"hits": len(singles), "ready": len(hits), "failed": len(fails),
                      "bytes_ready": sum(h["size"] for h in hits),
                      "failed_bytes": sum(f["size"] for f in fails),
                      "with_post": sum(1 for h in hits if h.get("post_args")),
                      "by_cause": dict(sorted(by_cause.items(), key=lambda kv: -kv[1]))},
                     indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
