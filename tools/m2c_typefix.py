#!/usr/bin/env python3
"""Make an m2c lift that mwcc rejects on a *type* error compile, without rewriting the body.

`m2c_repair.py` fixes the declaration side (undeclared stack slots, undeclared lbl_/fn_).
It has no rule for the three type errors that m2c leaves behind, and those errors are the
only thing standing between twelve mbg0 bodies and a score:

  undeclared `saved_reg_rN`   m2c calls the ABI spill area by register name and never
                              declares it.  Declaring it is the missing declaration, not a
                              new statement.
  `pointer/array required`    m2c typed a parameter or temp as `s32`/`u32` and then
                              dereferenced it with `*(x + n)`.  The body already treats x
                              as a byte base, so the faithful repair is a `(u8 *)` cast at
                              the reported column - never a retype, which would change the
                              scaling of every other use of that symbol.
  `illegal implicit conversion from '<A>' to '<B> *'`
                              an integer operand is the left side of `int + pointer`.
                              Addition is commutative, so swapping the two operands is a
                              no-op that gives C the pointer on the left.

The tool compiles after each round and stops when the unit builds or when no rule matches the
reported error, so a lift that needs real authoring says so instead of silently producing a
wrong body.

    python3 tools/m2c_typefix.py --unit mbg0:fn_19_820 --src lift.c -o fixed.c
    python3 tools/m2c_typefix.py --unit mbg0:fn_19_6360 --src lift.c --check
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
from unit_sections import parse_flags  # noqa: E402

FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off"]
ERR_RE = re.compile(r"^\s*#\s+(\d+):\s?(.*)$")


def compile_errors(text: str, unit: str, work: Path,
                   compiler: str = "GC/1.3",
                   flags: list[str] | None = None,
                   suffix: str = ".c") -> list[tuple[int, str]]:
    """(line, error message) per diagnostic block.

    mwcc prints a diagnostic as `#  <line>: <code>` followed by `#   Error:  ^^^` and the
    message.  Only the message names the *class* of error, so it is what the rules match on;
    the code line is carried along so a no-match report is readable.
    """
    src = work / ("t" + (suffix if suffix in (".c", ".cp", ".cpp", ".cc") else ".c"))
    obj = work / "t.o"
    src.write_text(text)
    ok, log = M.build(src, obj, compiler, list(flags if flags is not None else FLAGS))
    if ok:
        return []
    out: list[tuple[int, str]] = []
    cur: int | None = None
    msg: list[str] = []
    for raw in log.splitlines():
        m = ERR_RE.match(raw)
        if m:
            if cur is not None:
                out.append((cur, " ".join(msg).strip() or "(no message)"))
            cur = int(m.group(1))
            msg = []
            continue
        if cur is None:
            continue
        s = raw.lstrip("# ").strip()
        if not s or s.startswith("Error:"):
            continue
        if s.startswith("^"):
            continue
        msg.append(s)
    if cur is not None:
        out.append((cur, " ".join(msg).strip() or "(no message)"))
    return out


def _guard_declared(text: str, name: str) -> bool:
    return re.search(rf"(?m)^\s*(?:static\s+)?[A-Za-z_][\w ]*\*\s*{re.escape(name)}\b",
                     text) is not None


def rule_undeclared(text: str, line: int, msg: str) -> str | None:
    m = re.search(r"undefined identifier '([^']+)'", msg, re.S)
    if not m:
        return None
    name = m.group(1)
    if name.startswith("lbl_"):
        return f"extern unsigned char {name};\n" + text
    if name.startswith("fn_") or name.startswith("loc_"):
        return f"extern unsigned int {name}();\n" + text
    if not (name == "sp" or name.startswith("saved_reg_r")):
        # An SDK symbol the context header did not cover (`OSReport`, `memcpy`). The call
        # site is the evidence for which it is: a name followed by `(` is a function, and an
        # unprototyped declaration passes its arguments at the ABI slots the machine code
        # already uses; anything else is a data reference, so it gets an object.
        if re.search(rf"\b{re.escape(name)}\s*\(", text):
            return f"extern unsigned int {name}();\n" + text
        return f"extern unsigned int {name};\n" + text
    if _guard_declared(text, name):
        return None
    # `unsigned char` rather than `u8`: the declaration goes above the includes, so it
    # must not depend on the project header.
    return f"static unsigned int {name};\n" + text


def _split_args(s: str) -> list[str]:
    out, depth, cur = [], 0, ""
    for ch in s:
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur)
            cur = ""
        else:
            cur += ch
    out.append(cur)
    return out


def rule_arity(text: str, line: int, msg: str) -> str | None:
    """m2c types a callee from one call site; the body calls it with other arities/types.

    The callee is declared once and called several ways, so no fixed parameter list can be
    right.  Making the tail of the declaration variadic is the only repair that does not
    invent parameters - and for a caller on the PowerPC EABI it does not change how the
    arguments it does pass are passed.  A declaration that is ALREADY variadic and still
    mismatches has the wrong FIRST parameter type; retyping it to `void *` lets every
    pointer argument pass without inventing a narrower type.
    """
    m = re.search(r"function call '(\w+)\(", msg)
    if not m:
        return None
    fn = m.group(1)
    lines = text.split("\n")
    for i, l in enumerate(lines):
        mm = re.search(rf"\b{re.escape(fn)}\s*\(([^)]*)\)\s*(/\*[^*]*\*/)?\s*;", l)
        if not mm or l.lstrip().startswith("if") or "=" in l.split(fn)[0]:
            continue
        raw = mm.group(1).strip()
        if raw == "...":
            continue  # already variadic
        if raw == "":
            # `fn()` in C++ means "no args"; a call with args needs a variadic tail.
            lines[i] = l[: mm.start(1)] + "..." + l[mm.end(1):]
            return "\n".join(lines)
        params = [p.strip() for p in _split_args(raw)]
        if not params or params == ["..."]:
            continue
        # One pass must fix BOTH mismatches the compiler reports on this call (the fix
        # loop keys on the first 80 chars of the message, which are identical for an
        # arity mismatch and its follow-on first-arg type mismatch). Retype a pointer
        # first parameter to `void *` (any pointer argument passes; EABI slots unchanged)
        # and make the tail variadic so any arity passes.
        first = "void *" if "*" in params[0] else params[0]
        lines[i] = l[: mm.start(1)] + f"{first}, ..." + l[mm.end(1):]
        return "\n".join(lines)
    return None


def rule_conversion(text: str, line: int, msg: str) -> str | None:
    """An m2c register temp typed as a pointer but used arithmetically.

    `temp_rN`/`var_rN` are *guesses*: m2c infers the type from the first use.  When the
    body does `temp = int_expr` into it and then adds offsets, the declaration is what is
    wrong, so retype the temp to `u32`; the dereferences then get a cast from
    rule_pointer_required.  Never cast the assignment: that makes every later arithmetic
    use a pointer.
    """
    lines = text.split("\n")
    ln = line - 1
    if not (0 <= ln < len(lines)):
        return None
    src = lines[ln]
    if "illegal type" in msg and "M2C_UNK" in src:
        lines[ln] = src.replace("M2C_UNK", "u32")
        return "\n".join(lines)
    if "illegal type" in msg and "void **" in src:
        lines[ln] = src.replace("void **", "u32 **")
        return "\n".join(lines)
    if "illegal type" in msg:
        # `void *` has no size, so `int + voidptr` is illegal; m2c typed the temp as void
        # because it only ever saw it as an address.  Retype the declaration.
        m3 = re.search(r"\+\s*([A-Za-z_]\w*)", src)
        if m3:
            name = m3.group(1)
            dm = re.search(rf"(?m)^(\s*)void\s*\*\s*{re.escape(name)}\s*;", text)
            if dm:
                return text[: dm.start()] + f"{dm.group(1)}u32 {name};" + text[dm.end():]
    # `int + &sym`: addition is commutative, so give C the pointer on the left.
    swapped, n = re.subn(r"\(\s*([^()]*?)\s*\+\s*(&[A-Za-z_]\w*)\s*\)",
                         r"(\2 + \1)", src, count=1)
    if n:
        lines[ln] = swapped
        return "\n".join(lines)
    if "implicit conversion" not in msg and "type mismatch" not in msg:
        return None
    m = re.match(r"^(\s*)([A-Za-z_]\w*)\s*=\s*(.+);\s*$", src)
    if m:
        name = m.group(2)
        # The RHS of a CALL has the implicit-int type of an undeclared callee. Retyping
        # the pointer temp to u32 breaks every later use; casting the call result keeps the
        # temp's type and the returned bits (lane318: fn_80127C90 callers).
        if re.match(r"\s*[A-Za-z_]\w*\s*\(", m.group(3)):
            return None
        dm = re.search(rf"(?m)^(\s*)[A-Za-z_]\w*\s*\*+\s*{re.escape(name)}\s*;", text)
        if dm:
            return text[: dm.start()] + f"{dm.group(1)}u32 {name};" + text[dm.end():]
    # `void *` used in arithmetic: the earlier cast was the wrong direction, so the
    # operand is an integer after all.
    if "type mismatch" in msg and "(void *)" in src:
        lines[ln] = src.replace("(void *)", "(u32)", 1)
        return "\n".join(lines)
    # A pointer assigned to an integer: the value is an address, so keep the bits.
    if re.search(r"conversion from '[^']*\*' to '", msg):
        m2 = re.match(r"^(\s*)([A-Za-z_]\w*)\s*=\s*(.+);\s*$", src)
        if m2:
            lines[ln] = f"{m2.group(1)}{m2.group(2)} = (u32) ({m2.group(3)});"
            return "\n".join(lines)
    # Otherwise cast the first argument of a REAL call on this line (paren-aware).
    # Never the first `(` of an `if`/`while`/`switch`/`return`, never an M2C_FIELD base:
    # rewriting those produced `if ((void *) (cond))` and `M2C_FIELD((void *) (p), ...)`,
    # which cascade into errors the body never had (lane318 #904 outside the four classes).
    skip = {"if", "while", "for", "switch", "return", "sizeof", "M2C_FIELD",
            "M2C_BITWISE", "M2C_ERROR", "M2C_PREFETCH", "M2C_PREFETCH_STORE"}
    cm = next((m for m in re.finditer(r"\b(\w+)\s*\(", src)
               if m.group(1) not in skip
               and not re.match(r"\(\s*\*", src[m.end() - 1:])), None)
    if not cm:
        return None
    depth, start = 0, cm.end()
    for j in range(cm.end(), len(src)):
        if src[j] == "(":
            depth += 1
        elif src[j] == ")":
            if depth == 0:
                break
            depth -= 1
        elif src[j] == "," and depth == 0:
            break
    end = j
    arg = src[start:end].strip()
    if not arg:
        return None
    lines[ln] = src[:start] + f" (void *) ({arg})" + src[end:]
    return "\n".join(lines)



def _cast_first_deref_base(line: str, allow_ident: bool = True) -> str | None:
    """Wrap the base of the first `*(<base> + <rest>)` in `(u8 *)`.

    Paren-aware, so it also handles a base that is itself a dereference
    (`*(*(p + i) + j)`), which is what m2c emits for a table of pointers.
    """
    for i in range(len(line) - 1):
        if line[i] != "*" or line[i + 1] != "(":
            continue
        depth, j = 0, i + 1
        while j < len(line):
            if line[j] == "(":
                depth += 1
            elif line[j] == ")":
                depth -= 1
                if depth == 0:
                    break
            j += 1
        if j >= len(line):
            continue
        inner = line[i + 2:j]
        depth2, k = 0, 0
        for k, ch in enumerate(inner):
            if ch in "([":
                depth2 += 1
            elif ch in ")]":
                depth2 -= 1
            elif ch == "+" and depth2 == 0:
                break
        else:
            continue
        base = inner[:k].strip()
        if not base or base.startswith("(u8 *)"):
            continue
        if not allow_ident and re.fullmatch(r"[A-Za-z_]\w*", base):
            continue
        return line[: i + 2] + f"(u8 *) {base}" + line[i + 2 + k:]
    return None

def rule_illegal_operand(text: str, line: int, msg: str) -> str | None:
    """m2c printed a dereference or a NULL test on a value it typed as an integer.

    Three shapes, one cause: the C says "pointer", the declaration says "number".
      `<var> != NULL`            the value is a word; zero is the same word
      `*(void *) ADDR`           `void` has no size, so the load cannot pick a width
      `*<word expr>`             the load target is an address, not a value
    Each repair keeps the bits and the address; only the type spelling changes.
    """
    if "illegal operand" not in msg and "pointer/array required" not in msg:
        return None
    lines = text.split("\n")
    ln = line - 1
    if not (0 <= ln < len(lines)):
        return None
    src = lines[ln]
    if re.search(r"[!=]=\s*NULL\b", src):
        lines[ln] = re.sub(r"([!=]=\s*)NULL\b", r"\g<1>0", src)
        return "\n".join(lines)
    if re.search(r"\bNULL\s*[!=]=", src):
        lines[ln] = re.sub(r"\bNULL(\s*[!=]=)", r"0\1", src)
        return "\n".join(lines)
    if " + &" in src:
        out = _wrap_plus_addr(src)
        if out is not None:
            lines[ln] = out
            return "\n".join(lines)
    # A `(void *)` operand compared to a `(u32)` operand: the comparison is on the word,
    # so keep both sides words. (m2c prints the mask test this way.)
    if "(void *)" in src and re.search(r"[=!]=", src) and "(u32)" in src:
        lines[ln] = src.replace("(void *)", "(u32) ", 1)
        return "\n".join(lines)
    # `(T *) (u32) name` compared to a word: the outer pointer cast is noise the repair
    # left behind (the `(u32)` already yields the address). Strip it so word == word.
    if re.search(r"[=!]=", src) and re.search(r"\(\s*[A-Za-z_]\w*\s*\*+\s*\)\s*\(u32\)", src):
        new = re.sub(r"\(\s*[A-Za-z_]\w*\s*\*+\s*\)\s*\(u32\)\s*", "(u32) ", src)
        if new != src:
            lines[ln] = new
            return "\n".join(lines)
    # A pointer temp compared to a word: the machine compares 32-bit values, so cast the
    # pointer side. m2c typed the temp from a different use (lane318 pool F560). The
    # lookbehind must NOT include `(`: `(sp1C < (u32) x)` is exactly the value use that
    # needs the cast, and the old `(?<![\w*(])` blocked it because the grouping paren is in
    # the class.
    if re.search(r"[=!]=", src):
        out = src
        lhs = _lhs_name(src)
        for pm in PTR_DECL.finditer(text):
            n = pm.group(1)
            if lhs and n == lhs:
                continue
            out = re.sub(rf"(?<![\w*.>]){re.escape(n)}\b(?!\s*\[)", f"(u32) {n}", out)
        out = out.replace("(u32) (u32)", "(u32)")
        if out != src:
            lines[ln] = out
            return "\n".join(lines)
    if "*(void *)" in src:
        lines[ln] = src.replace("*(void *)", "*(u32 *)")
        return "\n".join(lines)
    m = re.search(r"\*\s*(M2C_FIELD\s*\(.*\))(\s*;)\s*$", src)
    if m:
        lines[ln] = (src[:m.start()] + f"*(u32 *) ({m.group(1)})"
                     + m.group(2) + src[m.end():])
        return "\n".join(lines)
    m = re.search(r"=\s*\*\s*([A-Za-z_]\w*)\s*;", src)
    if m:
        lines[ln] = src[:m.start(1)] + f"(u32 *) {m.group(1)}" + src[m.end(1):]
        return "\n".join(lines)
    return None


def _wrap_plus_addr(src: str) -> str | None:
    """`<expr> + &sym` where <expr> is a pointer value: C needs an integer on both sides.

    m2c prints the address of a symbol as a pointer and adds a loaded pointer to it; mwcc
    rejects pointer+pointer. The machine code is an add of two 32-bit values, so the faithful
    spelling is an add of the two bit patterns - `(u32) <expr> + (u32) &sym`.
    """
    i = src.find("+ &")
    if i < 0:
        return None
    # the left operand is the balanced group (or identifier) that ends at `i`
    j = i - 1
    while j >= 0 and src[j] in " \t":
        j -= 1
    if j < 0:
        return None
    if src[j] == ")":
        depth, k = 0, j
        while k >= 0:
            if src[k] == ")":
                depth += 1
            elif src[k] == "(":
                depth -= 1
                if depth == 0:
                    break
            k -= 1
        start = k
        # the group may be the argument list of a call: `FOO(...)` is one operand
        while start > 0 and (src[start - 1].isalnum() or src[start - 1] == "_"):
            start -= 1
    else:
        start = j
        while start >= 0 and (src[start].isalnum() or src[start] == "_"):
            start -= 1
        start += 1
    left = src[start:i].strip()
    if not left or left.startswith("(u32)"):
        return None
    k = src.find("&", i)
    depth, m = 0, k
    while m < len(src):
        ch = src[m]
        if ch == "(":
            depth += 1
        elif ch == ")":
            if depth == 0:
                break
            depth -= 1
        elif ch in " ,;" and depth == 0:
            break
        m += 1
    right = src[k:m].strip()
    return src[:start] + f"(u32) {left} + (u32) {right}" + src[m:]


PTR_DECL = re.compile(r"(?m)^\s*(?:static\s+|extern\s+)?[A-Za-z_][\w ]*\*+\s*"
                      r"([A-Za-z_]\w*)\s*;")


def rule_ptr_int_mismatch(text: str, line: int, msg: str) -> str | None:
    """A pointer and a word in the same expression.

    m2c typed every temp from its first use, so a value that is an address in one branch and
    an integer in another ends up compared or added across the two. The machine code compares
    or adds 32-bit words, so the faithful spelling casts the pointer operand to `u32`; the
    bits are unchanged and the other operand keeps its type.
    """
    if "type mismatch" not in msg and "implicit conversion" not in msg:
        return None
    if "'void'" in msg or " to 'void'" in msg:
        lines = text.split("\n")
        ln = line - 1
        if 0 <= ln < len(lines) and "(void *)" in lines[ln]:
            lines[ln] = lines[ln].replace("(void *)", "(u32 *)")
            return "\n".join(lines)
        return None
    if "*" not in msg:
        return None
    lines = text.split("\n")
    ln = line - 1
    if not (0 <= ln < len(lines)):
        return None
    src = lines[ln]
    # `<ptr> = <word>` / `call(<word>)` where the target type is the pointer named in the
    # diagnostic: cast the operand to it. The bits do not change, only the type does.
    m = re.search(r"conversion from '[^']*' to '([^']*\*)'", msg)
    if m:
        ty = m.group(1).strip()
        mm = re.match(r"^(\s*)([A-Za-z_][\w\[\].>* ]*?)\s*=\s*(.+);\s*$", src)
        if mm and not mm.group(2).startswith("M2C_FIELD"):
            lines[ln] = f"{mm.group(1)}{mm.group(2)} = ({ty}) ({mm.group(3)});"
            return "\n".join(lines)
    out = src
    lhs = _lhs_name(src)
    for n in sorted(_ptr_names(text), key=len, reverse=True):
        if lhs and n == lhs:
            continue
        out = re.sub(rf"(?<![\w*.>]){re.escape(n)}\b(?!\s*\[)", f"(u32) {n}", out)
    out = out.replace("(u32) (u32)", "(u32)")
    if out == src:
        return None
    lines[ln] = out
    return "\n".join(lines)


def _field_assign(src: str) -> tuple[int, int] | None:
    """(rhs_start, rhs_end) of `M2C_FIELD(<args>) = <rhs>;`, paren-aware."""
    j = src.find("M2C_FIELD")
    if j < 0:
        return None
    k = src.find("(", j)
    if k < 0:
        return None
    depth = 0
    for i in range(k, len(src)):
        if src[i] == "(":
            depth += 1
        elif src[i] == ")":
            depth -= 1
            if depth == 0:
                break
    else:
        return None
    rest = src[i + 1:]
    m = re.match(r"\s*=\s*", rest)
    if not m:
        return None
    start = i + 1 + m.end()
    end = src.rfind(";")
    if end < start:
        return None
    return start, end


def rule_field_conversion(text: str, line: int, msg: str) -> str | None:
    """A store into `M2C_FIELD(p, T *, off)` whose RHS is not assignable to T.

    m2c types the field from another use, so `void **` is common where the store carries a
    word or a `const` object address. The store target's type is in the diagnostic; casting
    the RHS to it preserves the stored bits (defect #904's const-qualifier remainder).
    """
    if "conversion" not in msg and "type mismatch" not in msg:
        return None
    cm = re.search(r"conversion from '[^']*' to '([^']+)'", msg)
    if not cm:
        return None
    ty = cm.group(1).strip()
    if "(*" in ty or ty.endswith(")"):
        return None  # function-pointer targets are retyped by m2c_repair
    lines = text.split("\n")
    ln = line - 1
    if not (0 <= ln < len(lines)):
        return None
    src = lines[ln]
    if "M2C_FIELD" not in src:
        return None
    span = _field_assign(src)
    if span is None:
        return None
    start, end = span
    rhs = src[start:end].strip()
    if not rhs or rhs.startswith(f"({ty})"):
        return None
    lines[ln] = src[:start] + f" ({ty}) ({rhs})" + src[end:]
    return "\n".join(lines)


def rule_call_prototype(text: str, line: int, msg: str) -> str | None:
    """`function call does not match prototype` on a body m2c typed from ONE call site.

    m2c gives a function-pointer field or a local pointer the parameter list of the first
    call it saw; the same pointer is then called with another arity. No fixed list can be
    right, and an empty parameter list in C means "unspecified", which is exactly what the
    machine code does. So the declaration loses its parameter list, not the call its args.
    """
    if "does not match prototype" not in msg and "does not match" not in msg:
        return None
    lines = text.split("\n")
    ln = line - 1
    if not (0 <= ln < len(lines)):
        return None
    src = lines[ln]
    if "M2C_FIELD" in src:
        new = re.sub(r"\(\s*\*\s*\)\s*\([^()]*\)", "(*)()", src, count=1)
        if new != src:
            lines[ln] = new
            return "\n".join(lines)
    m = re.match(r"^(\s*)([A-Za-z_]\w*)\s*\(", src)
    if m:
        name = m.group(2)
        dm = re.search(rf"(?m)^(\s*)[A-Za-z_][\w ]*\(\s*\*\s*{re.escape(name)}\s*\)"
                       r"\s*\([^;]*\)\s*;", text)
        if dm:
            decl = dm.group(0)
            newd = re.sub(r"\)\s*\([^;]*\)\s*;$", ")();", decl)
            return text[:dm.start()] + newd + text[dm.end():]
    # a plain call to a named function whose local prototype is too specific
    m = re.match(r"^(\s*)([A-Za-z_]\w*)\s*\(", src)
    if m:
        name = m.group(2)
        dm = re.search(rf"(?m)^\s*extern(?:\s+\"C\")?\s+[A-Za-z_][\w \*]*\b{re.escape(name)}\s*"
                       r"\([^;]*\)\s*;", text)
        if dm:
            cpp = "\"C\" " if "\"C\"" in dm.group(0) else ""
            return text[:dm.start()] + f"extern {cpp}u32 {name}();" + text[dm.end():]
    return None


def _wrap_nonfunction_call(src: str) -> str | None:
    """`*(<expr>)(args)` where the deref has a byte type: cast it to a function pointer."""
    # `*ident(args)` where `ident` is a function-pointer variable: m2c printed the
    # dereference-and-call without the grouping parens, so C parses it as a call of
    # `ident` (not callable) followed by a deref. Wrap the callee: `(*ident)(args)`.
    m = re.search(r"\*\s*([A-Za-z_]\w*)\s*\(", src)
    if m and not re.match(r"^\s*(?:case|default)\b", src):
        open_paren = src.find("(", m.start())
        if open_paren > 0:
            return src[:m.start()] + f"(*{m.group(1)})" + src[open_paren:]
    i = src.find("*(")
    while i >= 0:
        depth = 0
        for j in range(i + 1, len(src)):
            if src[j] == "(":
                depth += 1
            elif src[j] == ")":
                depth -= 1
                if depth == 0:
                    break
        else:
            return None
        k = j + 1
        while k < len(src) and src[k] in " \t":
            k += 1
        if k < len(src) and src[k] == "(":
            expr = src[i:j + 1]
            return src[:i] + f"((u32 (*)()) {expr})" + src[j + 1:]
        i = src.find("*(", i + 1)
    return None


def rule_call_nonfunction(text: str, line: int, msg: str) -> str | None:
    if "call of non-function" not in msg:
        return None
    lines = text.split("\n")
    ln = line - 1
    if not (0 <= ln < len(lines)):
        return None
    out = _wrap_nonfunction_call(lines[ln])
    if out is None:
        return None
    lines[ln] = out
    return "\n".join(lines)


def rule_pointer_required(text: str, line: int, msg: str) -> str | None:
    if "pointer/array required" not in msg:
        return None
    lines = text.split("\n")
    ln = line - 1
    if not (0 <= ln < len(lines)):
        return None
    # `*ident = ...` where ident was typed as an integer: the declaration is the guess
    # that is wrong, so make it a byte pointer rather than casting a store target.
    # `*(s32) &sym` is a load through a cast of the address to an integer: the cast is the
    # pointee type, so give it a `*` (`*(s32 *) &sym`). Bits unchanged.
    m = re.search(r"\*\s*\(\s*(u8|s8|u16|s16|u32|s32|f32|f64|int|char)\s*\)\s*&", lines[ln])
    if m:
        lines[ln] = (lines[ln][:m.start()] + "*(" + m.group(1) + " *) &"
                     + lines[ln][m.end():])
        return "\n".join(lines)
    # A load from the NULL operand m2c emits (`*0`, left by M2C_ERROR->0) has no pointee
    # type; give it a word width so the load can be spelled.
    if re.search(r"(?<![\w)])\*\s*0\b", lines[ln]) and "*(u32 *) 0" not in lines[ln]:
        lines[ln] = re.sub(r"(?<![\w)])\*\s*0\b", "*(u32 *) 0", lines[ln])
        return "\n".join(lines)
    lv = re.match(r"^(\s*)\*\s*([A-Za-z_]\w*)\s*=", lines[ln])
    lv_done = False
    if lv:
        name = lv.group(2)
        # Only a target m2c typed as an INT needs the cast. A target that is already a
        # pointer (`*(u8 *) p = *(base + i)`) must fall through, or the actual offending
        # dereference on the right of the `=` never gets fixed (lane318, mbg1:fn_20_D3C).
        if re.search(rf"(?m)^\s*[A-Za-z_]\w*\s*\*+\s*{re.escape(name)}\s*;", text):
            pass
        else:
            # A store through an m2c temp that it typed as an integer: cast the target.  Do
            # not retype the temp - it is also assigned from integer arithmetic elsewhere.
            # The same line usually also has a `*(int_base + off)` LOAD; fix both now, since
            # the rule is only allowed to fire once per (line, message).
            lines[ln] = f"{lv.group(1)}*(u8 *) {name}" + lines[ln][lv.end(2):]
            lv_done = True
    out = lines[ln]
    # A line can hold two `*(base + off)` terms (m2c's byte-merge idiom); the compiler
    # reports them one at a time on the same line, so cast every one before returning.
    for _ in range(8):
        nxt = _cast_first_deref_base(out)
        if nxt is None:
            nxt = _cast_first_deref_base(out, allow_ident=False)
        if nxt is None:
            nxt = _cast_bare_deref_base(out)
        if nxt is None or nxt == out:
            break
        out = nxt
    if out == lines[ln] and not lv_done:
        return None
    lines[ln] = out
    return "\n".join(lines)


def _cast_bare_deref_base(line: str) -> str | None:
    """Wrap the base of a bare `*name` load in `(u32 *)` when `name` is an int temp.

    `rule_pointer_required` sees `temp_r0 = *temp_r4 - 1;` and `M2C_FIELD(*temp_r3_6, ...)`
    where `temp_r4`/`temp_r3_6` were typed `u32` (they hold an address m2c cast to a word).
    The dereference proves they are pointers, so the load target gets a word type. A deref
    followed by `(`/`=`/`[` is a store target, a `*(`-group, or a subscript, all owned by
    other branches.
    """
    m = re.search(r"\*\s*([A-Za-z_]\w*)\b(?!\s*[\[(=])", line)
    if not m:
        return None
    name = m.group(1)
    return line[:m.start()] + f"*(u32 *) {name}" + line[m.end():]


def rule_not_lvalue(text: str, line: int, msg: str) -> str | None:
    """`&(cast) expr` and `&literal` take the address of a non-lvalue.

    m2c writes `&(u32) sp2C` for "the address of sp2C as a word", `&(void *) x` for the
    pointer value itself, and `&8` for a literal address. Each is a hard error; the machine
    code computes a word, so the faithful spelling casts the ADDRESS (`(u32) &sp2C`), keeps
    the value (`x`), or keeps the literal (`8`).
    """
    if "not an lvalue" not in msg:
        return None
    lines = text.split("\n")
    ln = line - 1
    if not (0 <= ln < len(lines)):
        return None
    src = lines[ln]
    # `(TYPE) name = expr` assigns to a cast, which is never an lvalue. The cast is noise a
    # pointer-word rule (rule_ptr_int_mismatch / rule_ptr_sub_arith) left on the STORE TARGET,
    # and m2c's assignment-in-condition idiom prints it as `((u32) temp_rN = call(...), ...)`.
    # Both shapes strip the cast: the value on the right already has the width the store
    # needs, and MWCC's `or. r31, r3, r3` re-tests the assigned value for the condition.
    new = re.sub(r"\(\s*(?:u32|s32|u16|s16|u8|s8|int|unsigned|signed|char|short|long"
                 r"|float|double|f32|f64|BOOL|undefined|M2C_UNK)\s*\)\s*"
                 r"([A-Za-z_]\w*)\s*=(?!=)", r"\1 =", src)
    # &(void *) -> nothing (the cast already yields the pointer value)
    new = re.sub(r"&\s*\(\s*void\s*\*+\s*\)\s*", "", new)
    # &(TYPE) name -> (u32) &name
    new = re.sub(r"&\s*\(\s*(?:u32|s32|u16|s16|u8|s8|int|unsigned|signed|char|M2C_UNK)"
                 r"\s*\)\s*([A-Za-z_]\w*)", r"(u32) &\1", new)
    # &8 / &0x10 -> the literal itself (it is already the address)
    new = re.sub(r"&\s*(\b0[xX][0-9A-Fa-f]+\b|\b\d+\b)", r"\1", new)
    if new == src:
        return None
    lines[ln] = new
    return "\n".join(lines)


def _assign_rhs(src: str) -> tuple[str, str] | None:
    """(prefix, rhs) for the first plain `=` on the line, or None.

    The prefix runs up to (not including) `=`; the rhs is the trimmed text before the
    trailing `;`. `==`/`!=`/`<=`/`>=`/compound assigns are not a plain assignment, so a
    comparison line never yields a span.
    """
    m = re.search(r"(?<![=!<>+\-*/%&|^])=(?!=)\s*(.+);\s*$", src)
    if not m:
        return None
    return src[:m.start()], m.group(1).strip()


def _lhs_name(src: str) -> str | None:
    """The store target of a plain assignment, or None.

    A pointer-word rule that casts every pointer-declared name would otherwise wrap the STORE
    TARGET (`lbl_80385E40 = fn_X;` -> `(u32) lbl_80385E40 = fn_X;`) and MWCC then reports the
    cast as `not an lvalue`. The target is the trailing identifier of the text before the plain
    `=`; an `M2C_FIELD(...)` target ends in `)` so it never yields one.
    """
    m = re.search(r"(?<![=!<>+\-*/%&|^])=(?!=)", src)
    if not m:
        return None
    mm = re.search(r"\b([A-Za-z_]\w*)\s*$", src[:m.start()].rstrip())
    return mm.group(1) if mm else None


def rule_cast_to_target(text: str, line: int, msg: str) -> str | None:
    """`conversion from A to B` the other rules do not own: cast the operand to B.

    The residual shapes are a function pointer target (`int (*)(...)`, `void (*)(...)`, or a
    plain function type used as a word), a float source (`float` -> pointer is a bit
    reinterpret, so it goes through `(u32)`), a store through a deref (`*(u8 *) p = voidptr`)
    and a member store (`obj->f00 = u8`). Casting the assignment RHS to the target type
    keeps the bits; the machine code already stores/calls the word.
    """
    m = re.search(r"(?:conversion from '([^']*)' to '([^']+)'"
                  r"|cannot convert '([^']*)' to '([^']+)')", msg)
    if not m:
        return None
    src_ty = (m.group(1) or m.group(3) or "").strip()
    tgt_ty = (m.group(2) or m.group(4) or "").strip()
    if not tgt_ty:
        return None
    lines = text.split("\n")
    ln = line - 1
    if not (0 <= ln < len(lines)):
        return None
    src = lines[ln]
    span = _assign_rhs(src)
    if span is None:
        return None
    prefix, rhs = span
    if prefix.lstrip().startswith("M2C_FIELD"):
        return None  # rule_field_conversion owns the field store
    if re.match(rf"\(\s*{re.escape(tgt_ty)}\s*\)", rhs):
        return None  # already spelled with the target cast
    if src_ty in ("float", "double", "f32", "f64") and "*" in tgt_ty:
        lines[ln] = f"{prefix}= ({tgt_ty}) (u32) ({rhs});"
    else:
        lines[ln] = f"{prefix}= ({tgt_ty}) ({rhs});"
    return "\n".join(lines)


def _ptr_names(text: str) -> set[str]:
    """Names used as pointers anywhere: declared `T *name` or dereferenced `*name`.

    A function parameter (`M2C_UNK **arg1`, `u8 *arg1`) and a local (`u8 *var_r5_2`) both
    carry a `*` before the name; so does a deref site. A name that is only ever an integer
    (`u32 arg2`, `u32 var_r27`) carries none. This is the operand split for a pointer-word
    arithmetic line: cast the `*`-named operand, leave the word operand alone.
    """
    return {m.group(1) for m in re.finditer(r"(?<![A-Za-z0-9_])\*\s*([A-Za-z_]\w*)", text)}


def rule_ptr_sub_arith(text: str, line: int, msg: str) -> str | None:
    """Pointer arithmetic/subtraction m2c left as `(T) (ptr - int)` or `(void *) (p + n)`.

    `illegal operand` on `(s32) (var_r27 - arg1)` and `(void *) (arg0 + 0xC)` means one
    operand is a pointer the other an int, or a `void *` has no size. The machine code
    subtracts/adds 32-bit words, so cast the pointer operand to `(u8 *)` (byte base) or
    `(u32)` and let the surrounding cast keep the result's type.
    """
    if "illegal operand" not in msg:
        return None
    lines = text.split("\n")
    ln = line - 1
    if not (0 <= ln < len(lines)):
        return None
    src = lines[ln]
    # (void *) (p + n) where p is void * -> (void *) ((u8 *) p + n)
    if "(void *)" in src:
        new = re.sub(r"\(void\s*\*\)\s*\(\s*([A-Za-z_]\w*)\s*\+",
                     r"(void *) ((u8 *) \1 +", src, count=1)
        if new != src:
            lines[ln] = new
            return "\n".join(lines)
    # (T) (ptr OP int) where ptr is a pointer-declared temp -> (T) ((u32) ptr OP int)
    m = re.search(r"\(\s*[A-Za-z_]\w*\s*\)\s*\(\s*([A-Za-z_]\w*)\s*([+-])\s*"
                  r"([A-Za-z_]\w*|[0-9A-Fa-fxX]+)\s*\)", src)
    if m:
        name, op, rhs = m.group(1), m.group(2), m.group(3)
        dm = re.search(rf"(?m)^\s*[A-Za-z_][\w ]*\*+\s*{re.escape(name)}\s*;", text)
        if dm:
            cast = m.group(0).split(")", 1)[0] + ")"
            lines[ln] = (src[:m.start()] + f"{cast} ((u32) {name} {op} {rhs})"
                         + src[m.end():])
            return "\n".join(lines)
    # A pointer in the *second* operand, or a pointer value held in a word temp:
    # `(s32) (arg2 - arg1)` where arg1 is `M2C_UNK **` (a parameter) -- the machine code
    # subtracts two 32-bit words, so cast whichever operand is pointer-typed to (u32).
    if not re.search(r"[+-]", src):
        return None
    # pointer subtraction of two M2C_FIELD loads of differing pointee type: cast both
    # loads to (u32) so the address subtraction is spelled. Handled first so one pass fixes
    # the whole line (the fix loop will not re-run this rule on the same diagnostic).
    if src.count("M2C_FIELD") >= 2:
        new = re.sub(r"M2C_FIELD\(", "(u32) M2C_FIELD(", src)
        new = new.replace("(u32) (u32)", "(u32)")
        if new != src:
            lines[ln] = new
            return "\n".join(lines)
    ptrs = _ptr_names(text)
    out = src
    lhs = _lhs_name(src)
    for n in sorted(ptrs, key=len, reverse=True):
        if lhs and n == lhs:
            continue
        out = re.sub(rf"(?<![\w*.>]){re.escape(n)}\b(?!\s*\[)", f"(u32) {n}", out)
    out = out.replace("(u32) (u32)", "(u32)")
    if out != src:
        lines[ln] = out
        return "\n".join(lines)
    return None


def rule_float_to_ptr(text: str, line: int, msg: str) -> str | None:
    """`conversion from 'float' to '<T *>'` m2c leaves inside a cast cascade.

    m2c prints a float-returning call (or an `(f32)`/`f32 *` operand) wrapped in a run of
    `(T *)` casts, e.g. `(int *) ( ((int *) ( (fn_ret_f32(...))`. The innermost `(T *)`
    is a float->pointer reinterpret, which C spells through `(u32)`. Inserting `(u32)` after
    the LAST pointer cast makes the float a word first; the outer casts are redundant but
    legal, so the body compiles without inventing a value.
    """
    m = re.search(r"conversion from 'float' to '([^']*\*)'", msg)
    if not m:
        return None
    lines = text.split("\n")
    ln = line - 1
    if not (0 <= ln < len(lines)):
        return None
    src = lines[ln]
    casts = list(re.finditer(r"\(\s*[A-Za-z_]\w*(?:\s*\*+)\s*\)\s*\(", src))
    if not casts:
        return None
    ins = casts[-1].end()
    if src[ins:ins + 5] == "(u32)":
        return None
    lines[ln] = src[:ins] + "(u32) " + src[ins:]
    return "\n".join(lines)


RULES = (rule_undeclared, rule_arity, rule_call_prototype, rule_call_nonfunction,
         rule_conversion, rule_field_conversion, rule_illegal_operand,
         rule_ptr_int_mismatch, rule_pointer_required, rule_not_lvalue,
         rule_float_to_ptr, rule_cast_to_target, rule_ptr_sub_arith)


def fix(text: str, unit: str, work: Path, rounds: int = 400,
        compiler: str = "GC/1.3",
        flags: list[str] | None = None,
        suffix: str = ".c") -> tuple[str, list[str], str]:
    applied: list[str] = []
    tried: set[tuple[int, str]] = set()
    for _ in range(rounds):
        errs = compile_errors(text, unit, work, compiler, flags, suffix)
        if not errs:
            return text, applied, ""
        line, msg = errs[0]
        for rule in RULES:
            # Key on the diagnostic too: a new complaint about the same line is a new
            # opportunity (m2c's byte-merge lines carry two independent errors), while the
            # identical message coming back means this rule already did its one fix.
            key = (line, rule.__name__, msg.strip().splitlines()[0][:80])
            if key in tried:
                # This rule already rewrote this line and the compiler moved on to a new
                # complaint about the same line (or came back to it): applying it again
                # deepens the same cast instead of converging. Let the next rule try.
                continue
            out = rule(text, line, msg)
            if out is not None and out != text:
                tried.add(key)
                text = out
                applied.append(f"{rule.__name__}@{line}:{msg.strip().splitlines()[0][:60]}")
                break
        else:
            return text, applied, f"no rule for line {line}: {msg.strip()[:120]}"
    return text, applied, "round limit"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--src", required=True)
    ap.add_argument("-o", "--out", default=None)
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--compiler", default="GC/1.3",
                    help="mwcc version the unit is built with")
    ap.add_argument("--flags", default=None,
                    help="mwcc flags (default: -O4,p -sdata 0 -sdata2 0 -use_lmw_stmw off)")
    args = ap.parse_args(argv)
    work = ROOT / "build" / "scratch" / "typefix"
    work.mkdir(parents=True, exist_ok=True)
    text = Path(args.src).read_text()
    flags = args.flags.split() if args.flags else None
    out, applied, why = fix(text, args.unit, work, compiler=args.compiler, flags=flags)
    for a in applied:
        print("  fixed:", a)
    if why:
        print("  stopped:", why)
    print(f"{args.unit}: {'compiles' if not why else 'still broken'} after {len(applied)} fixes")
    if args.out and not args.check:
        Path(args.out).write_text(out)
    return 0 if not why else 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
