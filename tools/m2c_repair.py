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
                                declaration's type.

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


def retype_m2c_bw(text: str) -> tuple[str, bool]:
    """`__typeof__(call(...)) __m2c_bw1;` -> a declaration of the type the body reads.

    m2c prints this when it needs the BIT PATTERN of a value whose C type it cannot name:
    the declaration is `__typeof__(<the whole call>)`, which is not legal C, so mwcc stops
    with `expression syntax error` and the body never scores. The body itself says what the
    slot holds - it reads it back through `*( T *)(void *)&__m2c_bwN` - so the faithful
    declaration is exactly that `T`; the assignment then stores the value the pattern came
    from. Nothing else in the body moves.

    m2c prints these declarations in the middle of the body, often after a statement (the
    `0;` a stripped `M2C_ERROR(/* unknown instruction */)` leaves behind), and mwcc is a C89
    compiler: a declaration after a statement is a syntax error of its own. They are
    function-scoped temporaries, so they are hoisted to the top of the local block.
    """
    decls: list[str] = []
    changed = False
    for m in list(BW_DECL.finditer(text)):
        name = m.group(1)
        use = re.search(r"\*\s*\(\s*([A-Za-z_][A-Za-z0-9_]*)\s*\*\s*\)\s*"
                        r"\(\s*void\s*\*\s*\)\s*&\s*" + name + r"\b", text)
        ty = use.group(1) if use else "u32"
        decls.append(f"    {ty} {name};")
        text = text.replace(m.group(0) + "\n", "")
        changed = True
    if not decls:
        return text, False
    anchor = DECL_LINE.search(text)
    if anchor is not None:
        text = text[:anchor.start()] + "\n".join(decls) + "\n" + text[anchor.start():]
    else:
        brace = text.find("{")
        if brace < 0:
            return text, False
        text = text[:brace + 1] + "\n" + "\n".join(decls) + text[brace + 1:]
    return text, changed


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


def declare_missing(text: str, names: list[str]) -> tuple[str, list[str]]:
    """Declare identifiers mwcc says are undefined, at the top of the function that uses them."""
    fixed = text
    done: list[str] = []
    lines = fixed.splitlines()
    for name in names:
        if not re.fullmatch(r"[A-Za-z_]\w*", name or ""):
            continue
        if re.search(rf"\b{re.escape(name)}\b", fixed.split("{\n")[0]) and \
                re.search(rf"(?:extern|typedef|[;)])\s+\b{re.escape(name)}\b", fixed):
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
        elif re.search(rf"\b{re.escape(name)}\s*\(", text):
            # A `lbl_` that is *called* is a function in a pointer table, not an object: m2c
            # prints `lbl_8021D268(arg0)`, and declaring it `extern u8 lbl_[]` makes mwcc say
            # "call of non-function" - a declaration defect that reads as a body defect.
            decl = f"extern u32 {name}();"
        elif name.startswith("fn_"):
            decl = f"extern void {name}(void);"
        elif name.startswith("lbl_") or name.startswith("g_"):
            decl = f"extern u8 {name}[];"
        else:
            continue
        head = next((i for i, l in enumerate(lines) if l.rstrip().endswith("{")), 0)
        lines.insert(head + 1, decl)
        done.append(f"{name} -> {decl.strip()}")
        fixed = "\n".join(lines) + "\n"
    return fixed, done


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


def repair(text: str, compiler: str = "GC/2.6",
           flags: list[str] | None = None, work: Path | str | None = None,
           rounds: int = 12) -> tuple[str, list[str]]:
    """Apply the rules until the body compiles or the rules run out."""
    import match as M  # noqa: PLC0415

    applied: list[str] = []
    current = text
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
    work = Path(work) if work is not None else ROOT / "build" / "scratch" / "_m2c_repair"
    work.parent.mkdir(parents=True, exist_ok=True)
    for _ in range(rounds):
        fixed_err, c1 = strip_m2c_error(current)
        if c1:
            current = fixed_err
            applied.append("m2c-error->0")
        current, c2 = declare_untyped_helper(current)
        if c2:
            applied.append("declare:m2c_untyped_call")
        src = work.with_suffix(".c")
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
