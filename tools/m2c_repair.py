#!/usr/bin/env python3
"""Mechanical repairs for m2c output that mwcc refuses to compile.

A lift that does not compile is not a statement about the unit: it is a statement about the
decompiler's *tooling* gaps. Three of them are mechanical, appear in thousands of lifts, and
have exactly one faithful repair each:

  M2C_ERROR(/* ... */)          m2c could not type the operand. It is an operand, not an
                                error: replace the call with `0` so the surrounding body is
                                scoreable. The score then says how far the body is, which is
                                information; "does not compile" is not.

  undeclared stack slot          m2c names a stack location `spXX`/`unkspB`/`var_r0` and then
                                assigns to it without declaring it. The name is the evidence:
                                a slot is a stack byte, so declare it as a local. Width comes
                                from the cast on the assignment when there is one.

  undeclared `lbl_`/`fn_`        a reference the context header did not cover. Declare it as
                                an object/function so the reference resolves; the relocation
                                is what the score compares, and it does not care about the
                                declaration's type. A `fn_` always returns `u32`: m2c prints
                                `void` when it only saw the address, and that same name is
                                called for its value three lines later (defect #904b).

  function-pointer field         m2c writes the struct field as `T (**)(args)` - one star too
                                many - and then calls it. The call site is the evidence for
                                the real field type: `T (*)(args)` (defect #904a). When the
                                field is only STORED, the value is a word, so the project
                                idiom is `M2C_FIELD(p, u32 *, off) = (u32) fn_X;`.

  `__typeof__(...) __m2c_bwN`    a Ghidra bit-pattern temp whose declaration is not legal C,
                                and whose declaration block lands after a statement (a C89
                                syntax error). Retype it from the dereference that reads it
                                and hoist the WHOLE declaration run, not just the `__typeof__`
                                lines (defect #904c).

  duplicate `case`, `-1()`       m2c repeats a `case N:` label when two labels share a body
                                (`case constant defined more than once`), and prints
                                `(M2C_UNK (*)())-1();` for a call target it could not resolve.
                                The first is a redundant label, the second is an untyped call
                                (defect #904d).

Nothing here invents statements: every rule only makes the *declaration* side match what the
body already says. That is why a repaired lift can still be byte-exact and a rewritten one
cannot.

    python3 tools/m2c_repair.py --src body.c --unit main:fn_80012900 --compiler GC/1.3 \\
        --flags "-O4,p -Cpp_exceptions on" -o body.fixed.c
    python3 tools/m2c_repair.py --self-test

Library use: `repair(text, compiler, flags, work)` returns (text, [rules applied]).
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))


ERROR_RE = re.compile(r"^\s*#\s+(\d+):")
IDENT_RE = re.compile(r"undefined identifier '([^']+)'")

STACK_SLOT = re.compile(
    r"^(?:unk)?(?:sp|var_)[0-9A-Fa-f]+$|^unksp[0-9A-Fa-f]*$|^var_r\d+$"
    r"|^temp_[rf]\d+$|^var_[rf]\d+$|^temp_r\d+_\d+$")
# m2c names a stack slot or a register temp `spXX`, `unkspB`, `temp_r5`, `temp_f9`, `var_r0`
# and then assigns to it without a declaration. The name is the evidence: it is a temporary,
# so the declaration the body is missing is the only thing to add.
#
# Two more names are bases, not scalars: bare `sp` (m2c's unidentified stack pointer) and
# `saved_reg_rN` (a spill area). The body writes `sp + 0x10`, i.e. it already treats them as
# byte offsets, so they are declared `u8 *` - a `u32 *` would scale the offset by four and
# silently produce a different body than the one m2c printed.
REG_BASE = re.compile(r"^sp$|^saved_reg_r\d+$")


FLOAT_DECL = re.compile(r"^\s*(?:register\s+)?(?:f32|float|double)(?:\s*\*+\s*|\s+)([^;]+);",
                        re.MULTILINE)
INT_DECL = re.compile(r"^\s*(?:register\s+)?(?:s32|u32|s16|u16|s8|u8|int|unsigned|signed)"
                      r"(?:\s*\*+\s*|\s+)([^;]+);", re.MULTILINE)
BITWISE = re.compile(r"M2C_BITWISE\(\s*([A-Za-z_][A-Za-z0-9_]*)\s*,\s*"
                     r"([A-Za-z_][A-Za-z0-9_]*)\s*\)")


def _declared_names(pattern: re.Pattern, text: str) -> set[str]:
    names: set[str] = set()
    for m in pattern.finditer(text):
        for part in m.group(1).split(","):
            name = part.split("=")[0].split("[")[0].strip().lstrip("*").strip()
            if re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", name or ""):
                names.add(name)
    return names


def reinterpret_float_bitwise(text: str) -> tuple[str, bool]:
    """`M2C_BITWISE(T, x)` on a NON-matching scalar type is a bit reinterpret, not a cast.

    m2c prints the helper for a bitwise operation whose operand type differs, so
    `M2C_BITWISE(s32, spC)` on a float slot means "the IEEE bits of spC", and the helper's
    `((type)(expr))` silently emits an FP->int CONVERSION instead: `fctiwz`/`stfd`/`lwz`
    where retail has `stfs`/`lwz`, i.e. a different VALUE in a body that still scores 84 %
    because everything around it is byte-identical (lane159 #429). Rewriting to
    `(*((T *) &(x)))` is the reinterpret the helper is standing for.

    Only rewrites an operand that is a PLAIN LOCAL declared with the other classification,
    so an `M2C_BITWISE(f32, call(...))` (a genuine numeric conversion) is left alone.
    """
    floats = _declared_names(FLOAT_DECL, text)
    ints = _declared_names(INT_DECL, text)
    # A `void *` temp is an address whose bits are being reinterpreted: it is not a float,
    # so `((f32)(voidptr))` is an illegal explicit conversion, not a numeric cast.
    ints |= _declared_names(re.compile(r"(?m)^\s*(?:register\s+)?void\s*\*\s*([^;]+);"),
                            text)

    def sub(m: re.Match) -> str:
        tgt, name = m.group(1), m.group(2)
        if tgt in ("f32", "float", "double"):
            if name not in ints:
                return m.group(0)
        elif name not in floats:
            return m.group(0)
        return f"(*(({tgt} *) &({name})))"

    new = BITWISE.sub(sub, text)
    return new, new != text


BW_DECL = re.compile(r"^[ \t]*__typeof__\(.*\)[ \t]+(__m2c_bw[0-9]+);[ \t]*$",
                     re.MULTILINE)


DECL_LINE = re.compile(r"^[ \t]*(?:u8|u16|u32|u64|s8|s16|s32|s64|f32|f64|void|int|char|"
                       r"M2C_UNK|BOOL|undefined)\b[^;{}]*;[ \t]*$", re.MULTILINE)


def _bw_type(name: str, text: str) -> str:
    """The type the body reads `__m2c_bwN` back as, or `u32` when it never says."""
    for pat in (
        r"\*\s*\(\s*([A-Za-z_][A-Za-z0-9_]*)\s*\*\s*\)\s*\(\s*void\s*\*\s*\)\s*&\s*" + name,
        r"\*\s*\(\s*([A-Za-z_][A-Za-z0-9_]*)\s*\*\s*\)\s*&\s*" + name,
        r"\(\s*([A-Za-z_][A-Za-z0-9_]*)\s*\*\s*\)\s*&\s*" + name,
    ):
        m = re.search(pat, text)
        if m:
            return m.group(1)
    return "u32"


def retype_m2c_bw(text: str) -> tuple[str, bool]:
    """`__typeof__(call(...)) __m2c_bw1;` -> a declaration of the type the body reads.

    m2c prints this when it needs the BIT PATTERN of a value whose C type it cannot name:
    the declaration is `__typeof__(<the whole call>)`, which is not legal C, so mwcc stops
    with `expression syntax error` and the body never scores. The body itself says what the
    slot holds - it reads it back through `*( T *)(void *)&__m2c_bwN` - so the faithful
    declaration is exactly that `T`; the assignment then stores the value the pattern came
    from. Nothing else in the body moves.

    The declarations land in the middle of the body, after a statement, and a C89 compiler
    rejects any declaration that is not at the start of its block. Defect #904c is that the
    old rule hoisted only the `__typeof__` lines and left their siblings (`f32 __m2c_bw2;`)
    behind, so the *next* line was still a late declaration. The whole contiguous
    declaration run is hoisted now, and a name that is already declared is not re-added.
    """
    lines = text.splitlines()
    decl_idxs = [i for i, l in enumerate(lines) if BW_DECL.match(l)]
    if not decl_idxs:
        return text, False

    def is_decl(l: str) -> bool:
        return bool(BW_DECL.match(l) or DECL_LINE.match(l))

    block: set[int] = set()
    for i in decl_idxs:
        j, k = i, i
        while j - 1 >= 0 and is_decl(lines[j - 1]) and (j - 1) not in block:
            j -= 1
        while k + 1 < len(lines) and is_decl(lines[k + 1]) and (k + 1) not in block:
            k += 1
        block.update(range(j, k + 1))

    for i in decl_idxs:
        m = BW_DECL.match(lines[i])
        name = m.group(1)
        lines[i] = f"    {_bw_type(name, text)} {name};"

    decl_lines = [lines[i] for i in sorted(block)]
    rest = [l for i, l in enumerate(lines) if i not in block]
    kept: list[str] = []
    for line in decl_lines:
        m = re.search(r"([A-Za-z_]\w*)\s*;", line)
        name = m.group(1) if m else ""
        if name and re.search(rf"(?m)^\s*(?:extern\s+)?[A-Za-z_][\w \*]*\b"
                              rf"{re.escape(name)}\b\s*;", "\n".join(rest)):
            continue
        kept.append(line)
    decl_lines = kept
    text2 = "\n".join(rest) + ("\n" if text.endswith("\n") else "")
    anchor = DECL_LINE.search(text2)
    if anchor is not None:
        text2 = text2[:anchor.start()] + "\n".join(decl_lines) + "\n" + text2[anchor.start():]
    else:
        brace = text2.find("{")
        if brace < 0:
            return text, False
        text2 = text2[:brace + 1] + "\n" + "\n".join(decl_lines) + text2[brace + 1:]
    return text2, True


def strip_m2c_error(text: str) -> tuple[str, bool]:
    """`M2C_ERROR(/* why */)` -> `0`, and drop the now-dangling argument separators.

    m2c writes the marker in three shapes: `M2C_ERROR(/* x */)`, `M2C_ERROR(/* x */, 4)` (a
    width hint) and as a whole call. The replacement is the same in all of them: a zero of
    unknown type reads as an operand, and any operand at all lets the body compile.

    One shape is not an operand: `M2C_ERROR(/* unset register $r12 */)(a, b)` is a call
    through an unknown register, and `0(a, b)` is a syntax error rather than a measurement.
    That one becomes an unprototyped helper call - C mode passes the arguments at the ABI
    slots the machine code already uses, so the body still scores what it says.
    """
    changed = False
    out = []
    i = 0
    while True:
        j = text.find("M2C_ERROR(", i)
        if j < 0:
            out.append(text[i:])
            break
        out.append(text[i:j])
        depth, k = 0, j + len("M2C_ERROR")
        while k < len(text):
            if text[k] == "(":
                depth += 1
            elif text[k] == ")":
                depth -= 1
                if depth == 0:
                    k += 1
                    break
            k += 1
        after = text[k:].lstrip()
        if after.startswith("("):
            out.append("m2c_untyped_call")
        else:
            out.append("0")
        i = k
        changed = True
    return "".join(out), changed


def declare_untyped_helper(text: str) -> tuple[str, bool]:
    if "m2c_untyped_call" not in text:
        return text, False
    if "extern u32 m2c_untyped_call();" in text:
        return text, False
    lines = text.splitlines()
    head = next((i for i, l in enumerate(lines) if l.startswith("#include")), -1)
    lines.insert(head + 1, "extern u32 m2c_untyped_call();")
    return "\n".join(lines) + "\n", True


def _declaration_width(line: str, name: str) -> str:
    m = re.search(rf"\(\s*(u8|s8|u16|s16|u32|s32|f32|f64)\s*\)\s*\(?\s*{re.escape(name)}\b",
                  line)
    if m:
        return m.group(1)
    return "u32"


CALLEE_RE = re.compile(r"call of non-function\s*'?([A-Za-z_]\w*)'?")


def retype_callee(text: str, name: str) -> tuple[str, bool]:
    """A `lbl_` that mwcc says is called is a function, not the object `extern u8 lbl_[]`.

    m2c prints a call through a pointer table as `lbl_8021D268(arg0)`, and the context header
    declares that label as an object. The program then says "call of non-function", which is
    a declaration defect: retyping the declaration to a function keeps the call the machine
    code already makes.
    """
    changed = False
    for pat in (rf"extern\s+[A-Za-z_][\w \*]*\s+{re.escape(name)}\s*\[[^\]]*\];",
                rf"extern\s+[A-Za-z_][\w \*]*\s+{re.escape(name)}\s*;"):
        new, n = re.subn(pat, f"extern u32 {name}();", text)
        if n:
            text, changed = new, True
    return text, changed


def _already_declared(text: str, name: str) -> bool:
    """True when `name` has a declaration or a definition anywhere in this file."""
    n = re.escape(name)
    if re.search(rf"(?m)^\s*(?:extern\s+|static\s+)?[A-Za-z_][\w \*]*\b{n}\b"
                 r"\s*(?:\[[^\]]*\])?\s*;", text):
        return True
    # a same-file definition: `u32 fn_X(...) {`
    return re.search(rf"(?m)^[A-Za-z_][\w \*]*\b{n}\s*\([^;]*\)\s*\{{", text) is not None


def declare_missing(text: str, names: list[str]) -> tuple[str, list[str]]:
    """Declare identifiers mwcc says are undefined, at the top of the function that uses them.

    Defect #904b: a `fn_` m2c only saw as an address got `extern void fn_X(void);`, and the
    very next use was `temp = fn_X(...)`. A function whose call site consumes a value is not
    void, so every `fn_` is declared `extern u32 fn_X();` - unprototyped, so the call sites
    keep the register assignment the machine code already uses. A `lbl_` used only in an
    address gets an object, never a function. Names that the header (or an earlier round)
    already declared are not re-inserted: that was the `identifier redeclared` half of
    #904b.
    """
    fixed = text
    done: list[str] = []
    lines = fixed.splitlines()
    head = next((i for i, l in enumerate(lines) if l.rstrip().endswith("{")), 0)
    inserted = 0
    for name in names:
        if not re.fullmatch(r"[A-Za-z_]\w*", name or ""):
            continue
        if _already_declared(fixed, name):
            continue
        use = next((i for i, l in enumerate(lines) if re.search(rf"\b{re.escape(name)}\b", l)),
                   None)
        if use is None:
            continue
        if STACK_SLOT.match(name):
            width = _declaration_width(lines[use], name)
            decl = f"    {width} {name};"
        elif REG_BASE.match(name):
            decl = f"    u8 *{name};"
        elif re.search(rf"\b{re.escape(name)}\s*\(", fixed):
            # A `lbl_` that is *called* is a function in a pointer table, not an object: m2c
            # prints `lbl_8021D268(arg0)`, and declaring it `extern u8 lbl_[]` makes mwcc say
            # "call of non-function" - a declaration defect that reads as a body defect.
            decl = f"extern u32 {name}();"
        elif name.startswith("fn_"):
            # Used only as an address here, but `fn_` names are functions and the store that
            # holds one is a word (see fix_fnptr_fields). A value-returning declaration is
            # legal in both positions; `void` is not.
            decl = f"extern u32 {name}();"
        elif name.startswith(("lbl_", "g_", "jumptable_")):
            decl = f"extern u8 {name}[];"
        else:
            continue
        lines.insert(head + 1 + inserted, decl)
        inserted += 1
        done.append(f"{name} -> {decl.strip()}")
        fixed = "\n".join(lines) + "\n"
    return fixed, done


def _field_type_arg(text: str, start: int, end: int) -> tuple[int, int, list[str]]:
    """Split `M2C_FIELD(<args>)` at [start, end) into (type_start, type_end, args)."""
    args: list[str] = []
    depth, cur, begins = 0, "", []
    for i in range(start, end):
        ch = text[i]
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        if ch == "," and depth == 0:
            args.append(cur)
            cur = ""
        else:
            cur += ch
    args.append(cur)
    # locate the second argument in the original text
    pos = start
    for arg in args[:1]:
        pos += len(arg) + 1
    return pos, pos + len(args[1]), [a.strip() for a in args]


def _match_paren(text: str, open_idx: int) -> int:
    depth = 0
    for i in range(open_idx, len(text)):
        if text[i] == "(":
            depth += 1
        elif text[i] == ")":
            depth -= 1
            if depth == 0:
                return i
    return -1


FUNC_NAME = re.compile(r"^(?:&)?\s*([A-Za-z_]\w*)$")
EXTERN_DECL = re.compile(r"^(\s*)extern\b[^;]*?\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*;\s*$")


def fix_shadowed_temps(text: str) -> tuple[str, bool]:
    """An `extern u8 temp_rN[];` in a local declaration block is not a temp, it is a bug.

    Earlier repair passes declared a name m2c uses as a register temporary (`temp_r28`,
    `var_r25`) as an external array. The body then ASSIGNS it (`temp_r28 = arg0 + 8;`) and
    MWCC says `illegal operand` - not "not an lvalue", so the real cause is invisible.
    A name with a stack/register-temp spelling that the body assigns is a local.
    """
    lines = text.splitlines()
    changed = False
    for i, line in enumerate(lines):
        m = EXTERN_DECL.match(line)
        if not m:
            continue
        name = m.group(2)
        if not (STACK_SLOT.match(name) or REG_BASE.match(name)):
            continue
        if not re.search(rf"(?m)(?:^\s*|\b){re.escape(name)}\s*(?:[-+*/%&|^]|\<\<|\>\>)?=",
                         text):
            continue
        lines[i] = f"{m.group(1)}u32 {name};"
        changed = True
        text = "\n".join(lines) + ("\n" if text.endswith("\n") else "")
    return (("\n".join(lines) + ("\n" if text.endswith("\n") else "")), changed)


def _looks_function(name: str, text: str) -> bool:
    if name.startswith(("fn_", "lbl_", "g_", "loc_")):
        return True
    return re.search(rf"\b{re.escape(name)}\s*\(", text) is not None


def fix_fnptr_fields(text: str) -> tuple[str, list[str]]:
    """Retype an m2c function-pointer field from its use (defect #904a).

    Two shapes, both a *declaration* defect:
      store  `M2C_FIELD(p, T (**)(args), off) = fn_X;`  the value is a word, so the project
             idiom is `M2C_FIELD(p, u32 *, off) = (u32) fn_X;`
      call   `M2C_FIELD(p, T (**)(args), off)(a, b)`    the call proves the field is
             `T (*)(args)`, one star less than m2c printed.
    A load into a temp that is called later is treated like the direct call.
    """
    edits: list[tuple[int, int, str]] = []
    rules: list[str] = []
    i = 0
    while True:
        j = text.find("M2C_FIELD(", i)
        if j < 0:
            break
        open_idx = j + len("M2C_FIELD")
        end = _match_paren(text, open_idx)
        if end < 0:
            break
        tstart, tend, args = _field_type_arg(text, open_idx + 1, end)
        ty = args[1] if len(args) > 1 else ""
        i = end + 1
        if "(**)" not in ty.replace(" ", ""):
            continue
        after = text[end + 1:end + 200]
        ws = len(after) - len(after.lstrip())
        k = end + 1 + ws
        if k < len(text) and text[k] == "=":
            semi = text.find(";", k)
            rhs = text[k + 1:semi].strip()
            m = FUNC_NAME.match(rhs)
            fn = m.group(1) if m else None
            if fn is None:
                # m2c sometimes prints a CASCADE of redundant function-pointer casts around
                # the function name (`(void (*)(...)) ((void (*)(...)) (fn_X))`). If the RHS
                # is nothing but casts/parens around one fn_/lbl_ name, the value is the
                # name's address; keep it, drop the fiction.
                names = re.findall(r"\b((?:fn_|lbl_)[A-Za-z0-9_]+)\b", rhs)
                if len(set(names)) == 1 and re.fullmatch(
                        r"[\s()A-Za-z_0-9*,.\\]+", rhs):
                    fn = names[0]
            if fn and _looks_function(fn, text):
                edits.append((tstart, tend, " u32 *"))
                edits.append((k + 1, semi, f" (u32) {fn}"))
                rules.append("fnptr-field->u32*")
            continue
        called = k < len(text) and text[k] == "("
        if not called:
            before = text[max(0, j - 80):j]
            m = re.search(r"([A-Za-z_]\w*)\s*=\s*$", before)
            if m:
                name = m.group(1)
                called = re.search(rf"\b{re.escape(name)}\s*\(", text[end:]) is not None
        if called:
            newty = re.sub(r"\(\s*\*\s*\*\s*\)", "(*)", ty)
            edits.append((tstart, tend, " " + newty))
            rules.append("fnptr-field->call-arity")
    if not edits:
        return text, []
    for a, b, rep in sorted(edits, reverse=True):
        text = text[:a] + rep + text[b:]
    return text, sorted(set(rules))


ORPHAN_SWITCH = re.compile(r"^(\s*)switch\s*\(.*\)\s*;\s*(/\*.*\*/)?\s*$")
CASE_LABEL = re.compile(r"^\s*(case\s+[^:]+|default)\s*:\s*(/\*.*\*/)?\s*$")


def wrap_orphan_switches(text: str) -> tuple[str, bool]:
    """`switch (expr);` followed by `case` labels is m2c refusing a jump table.

    m2c prints the `switch` as an EMPTY statement when it could not read the table, then
    prints the recovered labels at column 0. In C those labels are outside any switch
    (`illegal use of keyword`). Wrapping the switch and the rest of its enclosing block in
    braces makes the labels belong to the switch again; control flow is unchanged because
    m2c's bodies reach their cases through `goto` labels.

    Applied only when there is exactly ONE such switch in the body: with several nested
    reconstructions, where each one closes is a re-lift question, not a repair.
    """
    lines = text.splitlines()
    hits = [i for i, l in enumerate(lines) if ORPHAN_SWITCH.match(l)]
    if len(hits) != 1:
        return text, False
    i = hits[0]
    j = i + 1
    while j < len(lines) and not lines[j].strip():
        j += 1
    if j >= len(lines) or not CASE_LABEL.match(lines[j]):
        return text, False
    m = ORPHAN_SWITCH.match(lines[i])
    indent = m.group(1)
    comment = ("  " + m.group(2)) if m.group(2) else ""
    lines[i] = re.sub(r";\s*(/\*.*\*/)?\s*$", " {" + comment, lines[i])
    # m2c prints one function per body, so the switch can close immediately before the
    # function's final `}`. Indentation cannot be trusted: nested `if` blocks close with
    # the same indent as the switch.
    close = None
    for k in range(len(lines) - 1, i, -1):
        if lines[k].strip() == "}":
            close = k
            break
    if close is None:
        return text, False
    lines.insert(close, indent + "}")
    return "\n".join(lines) + ("\n" if text.endswith("\n") else ""), True


def dedupe_cases(text: str) -> tuple[str, bool]:
    """Drop a `case N:` that repeats a label in the same run of labels (defect #904d).

    m2c prints `case 4:` twice when two labels share one body; the second is a redundant
    label and MWCC calls it `case constant defined more than once`. Only labels that are
    adjacent through other labels are touched, so a `case` in a different switch is never
    removed - that shape (merged switches) is a re-lift, not a repair.
    """
    lines = text.splitlines()
    out: list[str] = []
    seen: set[str] = set()
    changed = False
    for line in lines:
        m = CASE_LABEL.match(line)
        if m:
            key = re.sub(r"\s+", " ", m.group(1).strip())
            if key in seen:
                changed = True
                continue
            seen.add(key)
        elif line.strip() and not line.strip().startswith("/*"):
            seen.clear()
        out.append(line)
    if not changed:
        return text, False
    return "\n".join(out) + ("\n" if text.endswith("\n") else ""), True


LHS_CAST = re.compile(r"^(\s*)\(\s*[A-Za-z_]\w*\s*\)\s*([A-Za-z_]\w*)\s*=(?!=)")


def strip_lhs_cast(text: str) -> tuple[str, bool]:
    """`(s16) arg_sp18 = ...;` assigns to a cast, which is not an lvalue.

    m2c prints the width cast it wanted on the STORE TARGET; the width belongs to the value
    on the right (or the declaration), never to the lvalue.
    """
    lines = text.splitlines()
    changed = False
    for i, line in enumerate(lines):
        m = LHS_CAST.match(line)
        if m:
            lines[i] = f"{m.group(1)}{m.group(2)} =" + line[m.end():]
            changed = True
    if not changed:
        return text, False
    return "\n".join(lines) + ("\n" if text.endswith("\n") else ""), True


BAD_CALL = re.compile(r"\(\s*[A-Za-z_]\w*\s*\(\s*\*\s*\)\s*\([^)]*\)\s*\)\s*-\s*1\s*\(\s*\)")


def fix_bad_calls(text: str) -> tuple[str, bool]:
    """`(T (*)())-1();` is a call through a value m2c could not resolve (defect #904d).

    The call itself is in the machine code, so it is kept as an unprototyped helper call -
    `declare_untyped_helper` emits its declaration and the EABI passes the same registers.
    """
    new, n = BAD_CALL.subn("m2c_untyped_call()", text)
    new, n2 = re.subn(r"(?<![\w)])-1\s*\(\s*\)", "m2c_untyped_call()", new)
    return new, bool(n or n2)


STRING_BASE = re.compile(r"@([a-zA-Z]*)stringBase0_([0-9A-Fa-f]+)")


def sanitize_identifiers(text: str) -> tuple[str, bool]:
    """`@stringBase0_8021CB18` / `@wstringBase0_80385A98` is Ghidra notation, not a C
    identifier.

    The tree names that .rodata base `__stringBase0_8021CB18_` (see
    src/GF7E01/auto_06_80219CA0_rodata.c), so the rename is the symbol's real name, not a
    new invention. A `w`-prefixed wide-string base gets the same treatment.
    """
    new, n = STRING_BASE.subn(r"__\1stringBase0_\2_", text)
    return new, bool(n)


BAD_EXTERN = re.compile(
    r"^[ \t]*extern[ \t]+(?:extern[ \t]+)?[A-Za-z_]\w*[ \t]*\([ \t]*\)[ \t]*;[ \t]*"
    r"(?:/\*.*\*/[ \t]*)?$", re.MULTILINE)
BAD_EXTERN_ZERO = re.compile(
    r"^[ \t]*extern[ \t]+[A-Za-z_][\w \t*]*[ \t]+0[ \t]*;[ \t]*(?:/\*.*\*/[ \t]*)?$",
    re.MULTILINE)


def drop_bad_externs(text: str) -> tuple[str, bool]:
    """Drop `extern extern u32();` and `extern M2C_UNK 0;` - nameless/broken declarations.

    m2c prints a symbol reference whose name it could not recover as a bare function type
    (`extern extern u32();`) or as the literal `0` (`extern M2C_UNK 0;`). Neither is a legal
    declaration and neither names a symbol the body can use; dropping the line lets the body
    compile, and a symbol the body still references is re-declared by the undeclared rules.
    """
    new, n = BAD_EXTERN.subn("", text)
    new, n2 = BAD_EXTERN_ZERO.subn("", new)
    return new, bool(n or n2)


# `extern "C" M2C_UNK fn_X();` re-declaring a function that is DEFINED in this file. m2c
# drops a forward declaration in the MIDDLE of the body (inside an `if`), and the redundant
# declaration then conflicts with the definition and MWCC reports `implicit 'int' is no
# longer supported` (lane343 fn_8_AB18 / fn_8_B728).
REDUNDANT_FN_DECL = re.compile(
    r"^[ \t]*extern[ \t]+\"C\"[ \t]+[A-Za-z_][\w \t*]*[ \t]+([A-Za-z_]\w*)[ \t]*\([^)]*\)"
    r"[ \t]*;[ \t]*(?:/\*.*\*/[ \t]*)?$")


def drop_redundant_fn_decls(text: str) -> tuple[str, bool]:
    """Drop an `extern "C" <type> fn_X();` that re-declares a function defined in this file.

    The definition is authoritative; m2c's mid-body forward declaration is noise and, placed
    inside a function, is a C++ linkage-specification-in-function error. Only a name that has a
    real `... fn_X(...) {` definition in the same file is dropped, so an extern-only function
    keeps its declaration.
    """
    lines = text.splitlines()
    changed = False
    out: list[str] = []
    for line in lines:
        m = REDUNDANT_FN_DECL.match(line)
        if m and re.search(rf"(?m)\b{re.escape(m.group(1))}\s*\([^;{{}}]*\)\s*\{{",
                           text):
            changed = True
            continue
        out.append(line)
    if not changed:
        return text, False
    return "\n".join(out) + ("\n" if text.endswith("\n") else ""), True


PRE_INC_DECL = re.compile(
    r"^[ \t]*(?:extern[ \t]+|static[ \t]+)?(?:u8|u16|u32|u64|s8|s16|s32|s64|f32|f64|"
    r"void|int|char|unsigned|signed|float|double|M2C_UNK|BOOL|undefined)\b[^;{}]*;"
    r"[ \t]*(?:/\*.*\*/[ \t]*)?$")


def hoist_pre_include_decls(text: str) -> tuple[str, bool]:
    """Move a declaration that landed before the includes to after them.

    A stack-slot declaration (`u32 sp3A;`) printed before `#include "types.h"` is a
    declaration syntax error: the typedef `u32` does not exist yet. Every top-level
    declaration line that precedes the first include is moved to just after the last
    include; the `extern unsigned int spNN;` lines use built-in types and move with no
    effect, and the ones that need a typedef now see it.
    """
    lines = text.splitlines()
    first_inc = next((i for i, l in enumerate(lines)
                      if l.lstrip().startswith("#include")), None)
    if first_inc is None:
        return text, False
    decl_idxs = [i for i in range(first_inc) if PRE_INC_DECL.match(lines[i])]
    if not decl_idxs:
        return text, False
    moved = [lines[i] for i in decl_idxs]
    rest = [l for i, l in enumerate(lines) if i not in decl_idxs]
    last_inc = max((i for i, l in enumerate(rest)
                    if l.lstrip().startswith("#include")), default=-1)
    rest[last_inc + 1:last_inc + 1] = moved
    return "\n".join(rest) + ("\n" if text.endswith("\n") else ""), True


def localise_prefetch(text: str) -> tuple[str, list[str]]:
    """Give a lift a REAL prefetch without touching the shared header.

    `include/m2c_macros.h` defines M2C_PREFETCH as `(0)`, so every m2c lift silently dropped
    retail's `dcbt` (defect #894). Editing that header is not free - it is included by types.h, so
    every matched source rebuilds - and its own comment warns that adding an identifier there
    shifts MWCC's private-symbol numbering and can break registered `--redefine-sym` posts. So the
    override is emitted INSIDE the lift, after the includes, where it affects exactly this body:
    `__dcbt(addr, 0)` lowers to one `dcbt` word in retail's TH=0 form.
    """
    if "M2C_PREFETCH" not in text or "#undef M2C_PREFETCH" in text:
        return text, []
    lines = text.splitlines()
    idx = max((i for i, line in enumerate(lines) if line.lstrip().startswith("#include")),
              default=-1)
    if idx < 0:
        return text, []
    lines[idx + 1:idx + 1] = [
        "#undef M2C_PREFETCH",
        "#define M2C_PREFETCH(addr) (__dcbt((void *)(addr), 0))",
        "#undef M2C_PREFETCH_STORE",
        "#define M2C_PREFETCH_STORE(addr) (__dcbtst((void *)(addr), 0))",
    ]
    return "\n".join(lines) + "\n", ["prefetch->dcbt"]


# A reversed declarator is `NAME * TYPE` (m2c prints the declarator before the type). The
# distinguishing feature that makes it safe to reverse is the TYPE: it is always one of the
# known scalar/struct type tokens. A NORMAL declaration (`u8 *spC;`, `M2C_UNK *lbl_...;`)
# has its TYPE first and its name is NOT a type token, so the alternation never matches it.
_REV_TYPE = (r"(?:void|u8|s8|u16|s16|u32|s32|u64|s64|f32|f64|float|double|char|"
             r"int|unsigned|signed|M2C_UNK|BOOL|undefined|S_[A-Za-z_]\w*|T_[A-Za-z_]\w*)")

# A trailing `/* extern */` (or any comment) is m2c's annotation, not part of the
# declaration; it must not defeat the `$` anchor (defect: lane343 fn_8_E37C).
_REV_TAIL = r"(?:\s*(?:/\*.*?\*/)?)?\s*$"

# File-scope/struct-field reversed declarator: `f00 * void;`, `extern lbl_7_bss_0 * void;`.
DECL_REVERSED = re.compile(
    r"^(\s*)(extern\s+(?:\"C\"\s+)?)?([A-Za-z_]\w*)\s*\*\s*(" + _REV_TYPE + r")\s*;" +
    _REV_TAIL, re.MULTILINE)

# Parameter-list reversed declarator: `(arg3 * void, ...)`, `(arg0 * u8, ...)`.
PARAM_REVERSED = re.compile(
    r"([(,]\s*)([A-Za-z_]\w*)\s*\*\s*(" + _REV_TYPE + r")\s*(?=[,)])")

# Function-pointer reversed declarator: `fn_8_4AB4 * void(M2C_UNK, u32);`.
FNPTR_REVERSED = re.compile(
    r"^(\s*)(extern\s+(?:\"C\"\s+)?)?([A-Za-z_]\w*)\s*\*\s*(" + _REV_TYPE +
    r")\s*(\([^;]*?\))\s*;" + _REV_TAIL, re.MULTILINE)


def reverse_declarator(text: str) -> tuple[str, bool]:
    """Rewrite m2c's reversed declarator `name * type` to `type *name`.

    m2c has a path that prints an untyped variable's declaration with the declarator
    first: `spC * void;`, `var_r4_3 * M2C_UNK;`, `f00 * void;` (a struct field), `arg3 *
    void` (a parameter), `fn_8_4AB4 * void(M2C_UNK, u32);` (a function pointer), and the
    file-scope `extern lbl_8_bss_28 * M2C_UNK;`. Every one is a hard syntax error and the
    trailing token is unmistakably the type, so the intent is a pointer of that type. A real
    declaration (`u8 *spC;`) has a TYPE first and never matches because its name is not a
    type token.
    """
    changed = False

    def fix_decl(m: re.Match) -> str:
        nonlocal changed
        changed = True
        return f"{m.group(1)}{m.group(2) or ''}{m.group(4)} *{m.group(3)};"

    def fix_param(m: re.Match) -> str:
        nonlocal changed
        changed = True
        return f"{m.group(1)}{m.group(3)} *{m.group(2)}"

    def fix_fnptr(m: re.Match) -> str:
        nonlocal changed
        changed = True
        name = m.group(3)
        # A `fn_` name is a FUNCTION, so `fn_8_4AB4 * void(M2C_UNK, u32)` means a function
        # RETURNING `void *`, not a pointer-to-function. A non-`fn_` name (`lbl_` holding a
        # function pointer) keeps the pointer-to-function reading (lane343 fn_8_E37C: the old
        # reading produced `void (*fn_8_4AB4)(...)`, whose call returned `void` and failed the
        # next line's `(unsigned char *)` cast).
        if name.startswith("fn_"):
            return f"{m.group(1)}{m.group(2) or ''}{m.group(4)} * {name}{m.group(5)};"
        return f"{m.group(1)}{m.group(2) or ''}{m.group(4)} (*{name}){m.group(5)};"

    text = FNPTR_REVERSED.sub(fix_fnptr, text)
    text = DECL_REVERSED.sub(fix_decl, text)
    text = PARAM_REVERSED.sub(fix_param, text)
    return text, changed


def collapse_nested_casts(text: str) -> tuple[str, bool]:
    """Collapse m2c's (and a prior typefix run's) redundant adjacent casts to one.

    A rule that casts the same operand repeatedly leaves the flat `(T) (T) (T) x`. Each is
    a legal but noise-carrying expression whose extra parens shift the compiler's caret and
    hide the real error on the line. `(T) (T) x` means `(T) x`, so collapse the flat run; a
    cast of a DIFFERENT type (`(u32) (unsigned int) x`) is left alone. The nested
    `(T) ((T) x)` is left as-is: it is already legal, and a regex that drops its outer paren
    can unbalance the expression.
    """
    T = r"[A-Za-z_][A-Za-z0-9_ \t]*?(?:\s*\*+)*?"
    # `(T) (T) x` -> `(T) x`
    flat = re.compile(r"\(\s*(" + T + r")\s*\)\s*\(\s*\1\s*\)")
    # `(T) ((T) x)` -> `(T) (x)` (exactly one paren deeper, so the drop stays balanced)
    nested = re.compile(r"\(\s*(" + T + r")\s*\)\s*\(\s*\(\s*\1\s*\)")
    changed = False
    for _ in range(128):
        new, n1 = flat.subn(r"(\1)", text)
        new, n2 = nested.subn(r"(\1) (", new)
        if n1 or n2:
            text, changed = new, True
            continue
        break
    return text, changed


TYPEDEF_BLOCK = re.compile(
    r"^typedef\s+struct(?:\s+\w+)?\s*\{.*?\}\s*\w+\s*;\s*$", re.MULTILINE | re.DOTALL)
CLASS_BLOCK = re.compile(r"^class\s+\w+\s*\{.*?\};\s*$", re.MULTILINE | re.DOTALL)
FIELD_MACRO = re.compile(
    r"^#undef M2C_FIELD\n#define M2C_FIELD\(expr, type_ptr, offset\)"
    r"[^\n]*\n", re.MULTILINE)


def dedupe_decls(text: str) -> tuple[str, bool]:
    """Drop duplicate top-level declarations a stitched m2c lift repeats.

    A corpus lift assembled from several m2c runs carries one copy of the same
    struct/class per run, and mwcc rejects the second with `identifier 'X'
    redeclared`. Copies agree except that one run may have typed extra fields
    (the `__m2c_bw` bitwise temporaries), so the LONGEST copy per tag is kept
    and the others removed; the body's member accesses are a subset of it.
    Two genuinely different layouts of the same tag therefore do not silently
    pass - the longest one wins and any member only the shorter one had still
    fails to compile.
    """
    changed = False

    def dedupe(pattern: re.Pattern, text: str) -> str:
        nonlocal changed
        matches = list(pattern.finditer(text))
        if not matches:
            return text
        best: dict[str, str] = {}
        for m in matches:
            name = re.search(r"(\w+)\s*;\s*$", m.group(0))
            if not name:
                continue
            key = name.group(1)
            body = m.group(0)
            if key not in best or len(body.strip()) > len(best[key].strip()):
                best[key] = body
        keep = {key: best[key].strip() for key in best}
        out: list[str] = []
        last = 0
        used: set[str] = set()
        for m in matches:
            name = re.search(r"(\w+)\s*;\s*$", m.group(0))
            out.append(text[last:m.start()])
            last = m.end()
            if not name:
                out.append(m.group(0))
                continue
            key = name.group(1)
            if key in used or m.group(0).strip() != keep[key]:
                changed = True
                continue
            used.add(key)
            out.append(m.group(0))
        out.append(text[last:])
        return "".join(out)

    text = dedupe(TYPEDEF_BLOCK, text)
    text = dedupe(CLASS_BLOCK, text)
    seen_macro = False

    def keep_macro(m: re.Match) -> str:
        nonlocal changed, seen_macro
        if seen_macro:
            changed = True
            return ""
        seen_macro = True
        return m.group(0)

    text = FIELD_MACRO.sub(keep_macro, text)
    return text, changed


def repair(text: str, compiler: str = "GC/2.6",
           flags: list[str] | None = None, work: Path | str | None = None,
           rounds: int = 12) -> tuple[str, list[str]]:
    """Apply the rules until the body compiles or the rules run out."""
    import match as M  # noqa: PLC0415

    applied: list[str] = []
    current = text
    current, ded = dedupe_decls(current)
    if ded:
        applied.append("dedupe:decl")
    current, rev = reverse_declarator(current)
    if rev:
        applied.append("declarator:reverse")
    current, col = collapse_nested_casts(current)
    if col:
        applied.append("nested-cast:collapse")
    # A VALUE repair, applied first: it does not change compilation, only which value the
    # body computes, so it must not wait for a compile error that it cannot cause (#429).
    current, pref = localise_prefetch(current)
    if pref:
        applied.extend(pref)
    current, bitw = reinterpret_float_bitwise(current)
    if bitw:
        applied.append("M2C_BITWISE->reinterpret")
    current, bw = retype_m2c_bw(current)
    if bw:
        applied.append("typeof(__m2c_bw)->use-type")
    current, san = sanitize_identifiers(current)
    if san:
        applied.append("@stringBase0->real-name")
    current, bad = drop_bad_externs(current)
    if bad:
        applied.append("drop:bad-extern")
    current, rfn = drop_redundant_fn_decls(current)
    if rfn:
        applied.append("drop:redundant-fn-decl")
    current, hoist = hoist_pre_include_decls(current)
    if hoist:
        applied.append("hoist:pre-include-decls")
    current, sh = fix_shadowed_temps(current)
    if sh:
        applied.append("extern-temp->local")
    current, fp = fix_fnptr_fields(current)
    if fp:
        applied.extend(fp)
    current, ow = wrap_orphan_switches(current)
    if ow:
        applied.append("orphan-switch->braced")
    current, dc = dedupe_cases(current)
    if dc:
        applied.append("duplicate-case->one-label")
    current, bc = fix_bad_calls(current)
    if bc:
        applied.append("-1()->m2c_untyped_call")
    current, lc = strip_lhs_cast(current)
    if lc:
        applied.append("lhs-cast->plain-lvalue")
    work = Path(work) if work is not None else ROOT / "build" / "scratch" / "_m2c_repair"
    work.parent.mkdir(parents=True, exist_ok=True)
    # A C++ unit's body carries `extern "C"` and must be compiled with -lang=c++, which
    # match.py selects from the file SUFFIX. Preserve the caller's suffix (.cp/.cpp).
    suffix = work.suffix if work.suffix in (".c", ".cp", ".cpp", ".cc") else ".c"
    for _ in range(rounds):
        fixed_err, c1 = strip_m2c_error(current)
        if c1:
            current = fixed_err
            applied.append("m2c-error->0")
        current, c2 = declare_untyped_helper(current)
        if c2:
            applied.append("declare:m2c_untyped_call")
        src = work.with_suffix(suffix)
        obj = work.with_suffix(".o")
        src.parent.mkdir(parents=True, exist_ok=True)
        src.write_text(current)
        ok, log = M.build(src, obj, compiler, list(flags or []))
        if ok:
            return current, applied
        lines = log.replace("\t", " ").splitlines()
        names: list[str] = []
        for i, line in enumerate(lines):
            if ERROR_RE.match(line):
                m = IDENT_RE.search(" ".join(l.lstrip("# ").strip()
                                             for l in lines[i:i + 5]))
                if m and m.group(1) not in names:
                    names.append(m.group(1))
        if not names:
            # "call of non-function 'X'" is not an undefined identifier, so it never reaches
            # `names`; it needs the declaration retyped, not added.
            callee = CALLEE_RE.search(log.replace("\t", " "))
            if callee:
                current, done = retype_callee(current, callee.group(1))
                if done:
                    applied.append(f"callee:{callee.group(1)}")
                    continue
            break
        current, done = declare_missing(current, names)
        if not done:
            break
        applied.extend(f"declare:{d}" for d in done)
    return current, applied


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--src")
    ap.add_argument("--unit")
    ap.add_argument("--compiler", default="GC/2.6")
    ap.add_argument("--flags", default="-O4,p -Cpp_exceptions on")
    ap.add_argument("-o", "--out")
    ap.add_argument("--self-test", action="store_true")
    a = ap.parse_args(argv)
    if a.self_test:
        t, c = strip_m2c_error("f(M2C_ERROR(/* x */), M2C_ERROR(/* y */, 4));")
        assert t == "f(0, 0);", t
        assert c
        t2, d = declare_missing("u32 f(u32 a) {\n    unkspB = 1;\n    return a;\n}\n",
                                ["unkspB"])
        assert "u32 unkspB;" in t2 and d, t2
        print("m2c_repair: self-test ok (m2c-error->0, stack-slot declaration)")
        return 0
    if not a.src or not a.out:
        ap.error("need --src and -o, or --self-test")
    sys.path.insert(0, str(ROOT / "tools"))
    import unit_sections as US  # noqa: PLC0415
    text = Path(a.src).read_text()
    fixed, applied = repair(text, a.compiler, US.parse_flags(a.flags) or [], a.out)
    Path(a.out).write_text(fixed)
    print(f"{len(applied)} repair(s): {applied[:6]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
