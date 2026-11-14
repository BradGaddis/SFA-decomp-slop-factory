#!/usr/bin/env python3
"""Whole-body type repair for m2c lifts that build but do not compile.

Why: `match.lift` produces a body whose DECLARATIONS and whose EXPRESSIONS come from two
different type models. m2c types every unknown address operand from its own (empty) data
knowledge, then the post-lift declaration pass declares the same symbols from their SIZE in
the split object, and m2c's join variables are declared from ONE branch's assignment while
another branch assigns a value of a different type. The compiler then reports a different
symptom per unit, `autofix_compile` fixes ONE diagnostic per round (the build is pinned at
`-maxerrors 1`), and a body with 40 diagnostics therefore never converges.

This tool builds ONE model per body and repairs the body against it:

  * every `void *` in the body becomes `u8 *`. m2c uses `void *` as its byte pointer, so its
    arithmetic is byte-scaled already; MWCC rejects arithmetic on `void *` outright
    ("illegal type"), which is the most common first diagnostic in this class.
  * a word-sized data symbol the body uses as a pointer BASE (`sym + n`, `M2C_FIELD(sym, ...)`,
    `*(sym + n)`, `sym[i]`) is declared `extern u8 *sym;` - a pointer-valued slot with byte
    arithmetic, which is exactly what m2c's unscaled `sym + n` expression means.
  * stack pseudo-vars m2c references but never declares (`sp34`, `sp38`, ...) are declared at
    the width the body accesses them at.
  * the compiler's own diagnostics are applied IN BATCH (`-maxerrors 60`): a round repairs
    every conversion on the page instead of the first, and the loop stops when a round
    changes nothing, so it terminates and reports the residue instead of spinning.

Every rule changes a declaration or inserts a cast the compiler asked for; nothing invents a
statement. The score still decides whether the body is faithful.

    python3 tools/w_liftypes.py --unit m4:fn_8_4843C --src lift.c -o fixed.c
    python3 tools/w_liftypes.py --census            # every open no-compile unit
    python3 tools/w_liftypes.py --census --limit 8
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import m2c_repair as R  # noqa: E402

ERR_RE = re.compile(r"^\s*#\s+(\d+):\s?(.*)$")
CONV_RE = re.compile(r"illegal (implicit|explicit) conversion from '([^']*)' to\s*'([^']*)'")
MISMATCH_RE = re.compile(r"type mismatch\s*'([^']*)' and\s*'([^']*)'")

SCALARS = ("u8", "u16", "u32", "s8", "s16", "s32", "f32", "f64", "char", "int", "short",
           "long", "unsigned", "signed", "float", "double", "BOOL", "uint")
# Base types whose dereference is a byte; MWCC scales by the pointee so `u8 *` is the byte
# pointer m2c already assumes (its `sym + n` offsets are unscaled).
BYTE_POINTEE = ("u8", "s8", "char")


# --------------------------------------------------------------------------- diagnostics

def split_diagnostics(log: str) -> list[dict]:
    """Every diagnostic block in a compiler log, with the caret COLUMN resolved."""
    lines = log.splitlines()
    out = []
    for i, line in enumerate(lines):
        m = ERR_RE.match(line.replace("\t", " "))
        if not (m and i + 1 < len(lines) and "Error:" in lines[i + 1]):
            continue
        text = " ".join(l.lstrip("# ").strip() for l in lines[i + 2:i + 8])
        # The source line and the `#   Error:` line carry the same `#  <pad>` prefix width,
        # so the caret position in the Error line is the source column.
        pre = len(re.match(r"^\s*#\s*\d+:\s?", line.replace("\t", " ")).group(0))
        caret = lines[i + 1].find("^")
        col = max(0, caret - pre) if caret >= 0 else 0
        out.append({"line": int(m.group(1)), "src": m.group(2), "msg": text, "col": col})
    return out


def classify(msg: str) -> str:
    if CONV_RE.search(msg):
        return "conversion"
    if MISMATCH_RE.search(msg):
        return "mismatch"
    if "pointer/array required" in msg:
        return "deref"
    if "undefined identifier" in msg:
        return "undefined"
    if "illegal type" in msg:
        return "illegal-type"
    if "illegal operand" in msg:
        return "illegal-operand"
    if "function call" in msg and "does not match" in msg:
        return "call"
    if "call of non-function" in msg:
        return "non-function"
    if "syntax error" in msg:
        return "syntax"
    return "other"


def diagnostics(text: str, work: Path, compiler: str = "GC/2.6",
                flags: list[str] | None = None) -> tuple[bool, list[dict], str]:
    """Compile with a raised error ceiling so one round sees EVERY diagnostic."""
    src = Path(str(work) + ".c")
    obj = Path(str(work) + ".o")
    src.parent.mkdir(parents=True, exist_ok=True)
    src.write_text(text)
    ok, log = M.build(src, obj, compiler, (flags or []) + ["-maxerrors", "60"], tail=0)
    return ok, split_diagnostics(log), log


# --------------------------------------------------------------------------- the type model

def file_scope_names(text: str) -> set[str]:
    """Names declared before the function body (externs, prototypes, data decls)."""
    out: set[str] = set()
    for line in text.splitlines():
        s = line.strip()
        if s.startswith(("#", "{", "}")):
            continue
        if re.match(r"^(?:[\w\s\*]+)\w+\s*\([^;]*\)\s*\{\s*$", s):
            break  # the function header: file scope ends here
        s = re.sub(r'__declspec\s*\([^)]*\)\s*', '', s)
        if not s.endswith(";"):
            continue
        if "extern" in s or re.match(r"^(?:static\s+)?[\w\s\*]+$", s.rstrip(";")):
            nm = re.findall(r"\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*;", s)
            out |= set(nm)
        fm = re.search(r"\b(\w+)\s*\(", s)
        if fm:
            out.add(fm.group(1))
    return out


def declarations(text: str) -> dict[str, str]:
    """name -> declared type for parameters, locals and file-scope symbols.

    A plain type/name scan, not a heuristic: `u8 *var_r31;` and `u32 sp10;` both have to be
    seen, because the comparison rule decides "is this side a pointer" from here.
    """
    out: dict[str, str] = {}
    known = set(SCALARS) | {"M2C_UNK", "void"}
    for line in text.splitlines():
        s = line.strip()
        if not s or s.startswith(("#", "//", "/*", "*")):
            continue
        s = re.sub(r'__declspec\s*\([^)]*\)\s*', '', s)
        for seg in s.split(";"):
            seg = seg.strip().lstrip("}").strip()
            if seg.endswith(")") or "(" in seg.split("=")[0]:
                # a prototype or a definition: `T name(args)`
                if "(" in seg and seg.endswith(")") and not seg.rstrip().endswith("{"):
                    head = seg.split("(")[0].strip()
                    m = re.match(r"^(.*?)(\*+)?\s*([A-Za-z_]\w*)$", head)
                    if m and m.group(1).strip().split()[:1] and \
                            m.group(1).strip().split()[0] in known:
                        out.setdefault(m.group(3),
                                       (m.group(1).strip() + (m.group(2) or "")))
                continue
            m = re.match(r"^(.*?)(\*+)?\s*([A-Za-z_]\w*)\s*(\[[^\]]*\])?$", seg)
            if not m:
                continue
            base = m.group(1).strip()
            if not base or base.split()[0] not in known:
                continue
            ty = base + (m.group(2) or "")
            out.setdefault(m.group(3), ty)
    return out


def pointer_bases(text: str) -> set[str]:
    """Symbols the body uses as an address base (not as a value)."""
    out: set[str] = set()
    for pat in (r"M2C_FIELD\(\s*((?:lbl|jumptable)_\w+)\s*,",
                r"\*\s*\(\s*\*?\s*((?:lbl|jumptable)_\w+)\s*[+\-]",
                r"\*\s*((?:lbl|jumptable)_\w+)\s*[+\-]",
                r"\b((?:lbl|jumptable)_\w+)\s*\[",
                r"(?<![&(])\b((?:lbl|jumptable)_\w+)\s*[+\-]"):
        out |= {m.group(1) for m in re.finditer(pat, text)}
    return out


def retype_globals(text: str) -> tuple[str, int]:
    """One model for data: a word-sized symbol used as a base is a byte pointer."""
    try:
        import ctx_data as CD  # noqa: PLC0415
        sizes = CD.symbols()
    except Exception:  # noqa: BLE001
        return text, 0
    bases = pointer_bases(text)
    changed = 0
    out = []
    decl_re = re.compile(r"(\s*)(?:__declspec\([^)]*\)\s*)?extern\s+([^;]*?)\b"
                         r"((?:lbl|jumptable)_\w+)\s*(\[[^\]]*\])?\s*;\s*$")
    for line in text.splitlines():
        m = decl_re.match(line)
        if m and m.group(3) in bases and sizes.get(m.group(3)) == 4 \
                and "[" not in (m.group(4) or ""):
            new = f"{m.group(1)}extern u8 *{m.group(3)};"
            if new.strip() != line.strip():
                changed += 1
            out.append(new)
            continue
        out.append(line)
    text = "\n".join(out) + "\n"
    named = {m.group(0) for m in re.finditer(r"\b(?:lbl|jumptable)_\w+", text)}
    have = file_scope_names(text) | set(declarations(text))
    missing = sorted(n for n in named - have if n in sizes)
    if missing:
        decls = []
        for n in missing:
            if n in bases and sizes[n] == 4:
                decls.append(f"extern u8 *{n};")
            else:
                decls.append(CD.declaration(n, sizes[n]))
        text = insert_decls(text, decls)
        changed += len(decls)
    return text, changed


def insert_decls(text: str, decls: list[str]) -> str:
    """Insert declaration lines after the last #include (typedefs must be in scope)."""
    if not decls:
        return text
    lines = text.splitlines()
    pos = 0
    for i, ln in enumerate(lines):
        if ln.startswith("#include"):
            pos = i + 1
    lines[pos:pos] = list(decls)
    return "\n".join(lines) + "\n"


def void_to_u8(text: str) -> tuple[str, int]:
    """m2c's `void *` is its byte pointer; MWCC rejects arithmetic on it ("illegal type")."""
    return re.subn(r"\bvoid(\s*)\*(?!\s*\()", r"u8\1*", text)


# --------------------------------------------------------------------------- expression edges

def _skip_ws(s: str, i: int, step: int) -> int:
    while 0 <= i < len(s) and s[i].isspace():
        i += step
    return i


def expr_at(line: str, col: int) -> tuple[int, int]:
    """Byte range of the expression at `col`, bounded by brackets, commas and operators.

    This is the unit the compiler points at when it reports a conversion, so casting exactly
    this range is the smallest edit that answers the diagnostic.
    """
    col = max(0, min(col, len(line) - 1))
    stops_l = ",;{}=<>!&|+-*/%?:"
    i = col
    while i > 0:
        c = line[i - 1]
        if c in stops_l:
            break
        if c == "(" or c == "[":
            # a cast `(T)` belongs to the operand after it, but a call/group opener is a wall
            j = i - 2
            while j > 0 and line[j] not in stops_l + "()[]":
                j -= 1
            if line[j] in stops_l and line[j] != ")":
                i = j + 1
                break
            break
        i -= 1
    j = col
    while j < len(line):
        c = line[j]
        if c in ",;)}":
            break
        if c in "([":
            depth = 0
            while j < len(line):
                if line[j] in "([":
                    depth += 1
                elif line[j] in ")]":
                    depth -= 1
                    if depth == 0:
                        j += 1
                        break
                j += 1
            continue
        if c in stops_l and c not in "/*+-":
            break
        j += 1
    while i < j and line[i].isspace():
        i += 1
    while j > i and line[j - 1].isspace():
        j -= 1
    return i, j


def split_operands(line: str, op_at: int, op_len: int) -> tuple[int, int, int, int]:
    """(left_start, left_end, right_start, right_end) around a binary operator."""
    i = op_at
    depth = 0
    while i > 0:
        c = line[i - 1]
        if c in ")]":
            depth += 1
        elif c in "([":
            if depth == 0:
                break
            depth -= 1
        elif depth == 0 and (c in ";{}," or line[i - 2:i] in ("&&", "||")):
            break
        i -= 1
    ls, le = i, op_at
    j = op_at + op_len
    depth = 0
    while j < len(line):
        c = line[j]
        if c in "([":
            depth += 1
        elif c in ")]":
            if depth == 0:
                break
            depth -= 1
        elif depth == 0 and (c in ";{}," or line[j:j + 2] in ("&&", "||")):
            break
        j += 1
    rs, re = op_at + op_len, j
    while ls < le and line[ls].isspace():
        ls += 1
    while le > ls and line[le - 1].isspace():
        le -= 1
    while rs < re and line[rs].isspace():
        rs += 1
    while re > rs and line[re - 1].isspace():
        re -= 1
    return ls, le, rs, re


def cast_expr(line: str, start: int, end: int, target: str) -> str:
    text = line[start:end]
    if text.startswith(f"({target})"):
        return line
    return line[:start] + f"({target})({text})" + line[end:]


# --------------------------------------------------------------------------- repairs

def fix_conversion(line: str, target: str, col: int = 0, explicit: bool = False) -> str | None:
    """Insert (or replace) the cast the compiler asked for, on the expression it pointed at."""
    # `M2C_FIELD(x, T *, off) = v` has lvalue type T: when the compiler's message names an
    # unprototyped function-pointer type ('int (*)(...)') the field's own cast is the exact
    # type the assignment needs, so prefer it.
    fm = re.match(r"^\s*M2C_FIELD\(\s*[^,]+,\s*([A-Za-z_][\w ]*?\s*\([^()]*\))\s*,", line)
    if fm or target.endswith(")"):
        mm = re.match(r"^(\s*)(M2C_FIELD\([^;=]*?\))\s*=\s*(?!\s*=)(.+?);\s*$", line)
        if mm:
            ty = re.match(r"^M2C_FIELD\(\s*[^,]+,\s*(.+?),\s*(?:0x[0-9A-Fa-f]+|[0-9]+)\s*\)$",
                          mm.group(2).strip())
            if ty:
                lty = ty.group(1).strip()
                # the field's type is the cast's POINTEE: one star fewer (`s32 (**)()` ->
                # `s32 (*)()`), which is the type of the value the field stores.
                lty = lty.replace("**", "*", 1)
                rhs = mm.group(3).strip()
                if rhs.startswith(f"({lty})"):
                    return None
                lead = re.match(r"^\(([^()]*)\)\s*", rhs)
                if lead and re.fullmatch(r"[\w\s\*\(\)\.]+", lead.group(1)):
                    rhs = rhs[lead.end():]
                return f"{mm.group(1)}{mm.group(2)} = ({lty})({rhs});"
    m = re.match(r"^(\s*)([^;=]+?)\s*=\s*(.+?);\s*$", line)
    if m:
        lhs, rhs = m.group(2).strip(), m.group(3).strip()
        if explicit and rhs.startswith(f"({target})"):
            # An EXPLICIT conversion the compiler rejects is one a previous round added for a
            # message that no longer applies: drop it instead of re-adding it.
            return f"{m.group(1)}{lhs} = {rhs[len(f'({target})'):].strip()};"
        run = re.match(r"^(?:\([^()]*\)\s*)+", rhs)
        while run and re.fullmatch(r"[\(\w\s\*\)]+", run.group(0)):
            inner = re.match(r"^\(([^()]*)\)\s*", rhs)
            if not inner:
                break
            rhs2 = rhs[inner.end():]
            if rhs2 == rhs:
                break
            rhs = rhs2
            if rhs.startswith(f"({target})") or rhs.startswith("M2C_FIELD"):
                break
        if rhs.startswith(f"({target})"):
            return None
        return f"{m.group(1)}{lhs} = ({target})({rhs});"
    # not an assignment: cast the expression at the caret (a call argument, a return value, ...)
    i, j = expr_at(line, col)
    # Casting an operand of `+` to a POINTER makes pointer+pointer ("illegal operand"); the
    # additive expression as a whole is what has the pointer type.
    k = i - 1
    while k > 0 and line[k].isspace():
        k -= 1
    if k > 0 and line[k] in "+-" and "*" in target:
        i2, j2 = expr_at(line, k)
        if i2 < i:
            i, j = i2, j
    if i > 0 and line[i - 1] == "&":
        # `&(u32)(x)` is not an lvalue: cast the ADDRESS instead, which is a plain value.
        i -= 1
    if i == j:
        return None
    if line[i:j].startswith(f"({target})"):
        if explicit:
            return line[:i] + line[i + len(f"({target})"):].lstrip()
        return None
    return line[:i] + f"({target})({line[i:j]})" + line[j:]


def _pointerish(text: str, types: dict[str, str] | None = None) -> bool:
    text = text.strip()
    if re.match(r"^\([^()]*\*[^()]*\)", text):
        return True
    if text.startswith("M2C_FIELD("):
        return True
    m = re.match(r"^\(*\s*([A-Za-z_]\w*)", text)
    if m and types:
        ty = types.get(m.group(1), "")
        return "*" in ty
    return False


def fix_comparison(line: str, col: int, msg: str,
                   types: dict[str, str] | None = None) -> str | None:
    """Make one comparison legal: MWCC refuses pointer-vs-integer and pointer-vs-pointer.

    The message carries both operand types in source order, which is the only reliable way to
    know which side is the pointer; the operands are then the bracket-bounded expressions
    around the reported operator.
    """
    mtypes = MISMATCH_RE.search(msg)
    conv = CONV_RE.search(msg)
    lptr = rptr = None
    if mtypes:
        lptr, rptr = "*" in mtypes.group(1), "*" in mtypes.group(2)
    elif conv:
        lptr, rptr = "*" in conv.group(2), "*" in conv.group(3)
    ops = list(re.finditer(r"(<=|>=|==|!=|<|>)", line))
    if not ops:
        return None
    op = min(ops, key=lambda m: abs(m.start() - col))
    op_at = op.start()
    op_txt = op.group(1)
    ls, le, rs, re_ = split_operands(line, op_at, len(op_txt))
    left, right = line[ls:le], line[rs:re_]
    if not left or not right:
        return None
    lptr = _pointerish(left, types) if lptr is None else (lptr or _pointerish(left, types))
    rptr = _pointerish(right, types) if rptr is None else (rptr or _pointerish(right, types))
    if lptr and rptr:
        # both pointers: one common type makes the comparison legal and keeps the addresses
        lnew = left if left.startswith("(u8 *)") else f"(u8 *)({left})"
        rnew = right if right.startswith("(u8 *)") else f"(u8 *)({right})"
    elif lptr or rptr:
        lnew = left if left.startswith("(u32)") else f"(u32)({left})"
        rnew = right if right.startswith("(u32)") else f"(u32)({right})"
    else:
        return None
    if lnew == left and rnew == right:
        return None
    return line[:ls] + f"{lnew} {op_txt} {rnew}" + line[re_:]


def _lhs_type(line: str, types: dict[str, str]) -> str | None:
    m = re.match(r"^\s*([A-Za-z_]\w*)\s*=", line)
    if m and m.group(1) in types:
        return types[m.group(1)]
    return None


def fix_illegal_operand(line: str, col: int, msg: str,
                        types: dict[str, str] | None = None) -> str | None:
    # `u32 = pointer` is "illegal operand" in MWCC (not "illegal conversion"): cast the value.
    if types:
        ty = _lhs_type(line, types)
        if ty and "*" not in ty:
            m = re.match(r"^(\s*[A-Za-z_]\w*\s*=\s*)(.+?);\s*$", line)
            if m and _pointerish(m.group(2)) and not m.group(2).startswith(f"({ty})"):
                return f"{m.group(1)}({ty})({m.group(2)});"
    """`(T *) (u32) (x)`: the pointer cast this pass added outside a u32 cast. Unwrap it."""
    stripped = re.sub(r"\(\s*([A-Za-z_]\w*(?:\s+\w+)*)\s*(\*+)\s*\)\s*(?=\(u32\)\s)",
                      "", line)
    if stripped != line:
        return stripped
    if types:
        for m in re.finditer(r"([A-Za-z_]\w*)\s*-\s*([A-Za-z_]\w*)", line):
            a, b = m.group(1), m.group(2)
            if a not in types or b not in types:
                continue
            pa = "*" in types[a]
            pb = "*" in types[b]
            # subtracting two POINTERS of different types: compare the addresses as integers.
            # (`p - 1` is scaled pointer arithmetic and must be left alone.)
            if pa and pb and abs(m.start() - col) <= 12:
                return (line[:m.start()] + f"(u32) {a} - (u32) {b}" + line[m.end():])
    # `(T *)(0x164)` - a pointer cast a previous round put around an integer constant.
    stripped2 = re.sub(r"\(\s*[A-Za-z_]\w*(?:\s+\w+)*\s*\*+\s*\)\s*(?=\(?0x[0-9A-Fa-f]+\)?)",
                       "", line)
    if stripped2 != line:
        return stripped2
    # m2c's own `(M2C_UNK *) lbl_x == 4`: the symbol holds an address, so drop the cast.
    for m in re.finditer(r"\(\s*([A-Za-z_]\w*(?:\s+\w+)*)\s*(\*+)\s*\)\s*([\w]+)\s*"
                         r"(<=|>=|==|!=|<|>)\s*(?=\(u32\)|[0-9])", line):
        return line[:m.start()] + f"{m.group(3)} {m.group(4)} " + line[m.end():]
    return fix_comparison(line, col, msg, types)


def fix_field_call(text: str) -> tuple[str, int]:
    """`M2C_FIELD(x, T (**)(a), n)(...)` - one star too many for the call site.

    `M2C_FIELD` already dereferences, so the field's type is `T (*)(a)`; with the extra star
    the body calls a pointer-to-pointer-to-function and MWCC reports the return type as
    `T *` (the "illegal explicit conversion from 'float' to 'int *'" symptom).
    """
    pat = re.compile(r"(M2C_FIELD\(\s*[^,]+,\s*[A-Za-z_][\w ]*?\(\s*)\*\*(\s*\)"
                     r"\([^()]*(?:\([^()]*\)[^()]*)*\)\s*\))(\s*\()")
    return re.subn(pat, r"\1*\2\3", text)


def fix_deref(line: str, col: int, types: dict[str, str]) -> str | None:
    """`*(EXPR)` where EXPR is an integer: keep the ACCESS WIDTH retail has (a word).

    m2c drops the type when the base is a global it could not classify, so the deref has no
    width. Casting to `u8 *` would compile but turn the load into a byte load; the width the
    body's neighbours use is a word, so cast to `u32 *` (or the sibling's own type when one
    side is a known variable).
    """
    target = "u32"
    m_assign = re.match(r"^\s*(\w+)\s*=\s*\*\s*\((.*)\)\s*;\s*$", line)
    m_store = re.match(r"^\s*\*\s*\((.*)\)\s*=\s*(\w+)\s*;\s*$", line)
    if m_assign and m_assign.group(1) in types:
        ty = types[m_assign.group(1)]
        target = ty.replace("*", "").strip() or "u32"
    elif m_store and m_store.group(2) in types:
        ty = types[m_store.group(2)]
        target = ty.replace("*", "").strip()
        if target.endswith("*"):
            target = "u32"
    i, j = expr_at(line, col)
    if i < j:
        k = i - 1
        while k >= 0 and line[k].isspace():
            k -= 1
        if k >= 0 and line[k] == "*" and (k == 0 or line[k - 1] not in "*/(&"):
            return line[:k] + f"*(u32 *){line[i:j]}" + line[j:]
    # fallback: the column drifts with the line-number field width, so find any deref of a
    # declared non-pointer on the line.
    for m in re.finditer(r"(?<![\w\)\]])\*\s*([A-Za-z_]\w*)", line):
        name = m.group(1)
        if name in types and "*" not in types[name]:
            return line[:m.end() - len(name)] + f"(u32 *){name}" + line[m.end():]
    # locate the `*(...)` group at the caret
    for m in re.finditer(r"\*\s*\(([^;]*)\)\s*(?:=|;)", line):
        inner = m.group(1)
        if inner.lstrip().startswith(("u8 *", "s8 *", "u32 *", "s32 *", "f32 *", "f64 *",
                                      "void *", "u16 *", "s16 *", "M2C_UNK *")):
            continue
        return line[:m.start()] + f"*({target} *)({inner})" + line[m.end():]
    return None


def pre_normalise(text: str) -> tuple[str, list[str]]:
    """m2c's own artifacts, in the order `tools/m2c_repair.py` established.

    These rules exist and are self-tested; running them here (rather than re-deriving them)
    means the type pass sees the same body shape every other repair path sees: field
    function pointers with the right star count, `__typeof__` temporaries retyped, duplicate
    declarations dropped, `M2C_ERROR` operands zeroed.
    """

    applied: list[str] = []
    steps = [
        ("dedupe:decl", R.dedupe_decls),
        ("declarator:reverse", R.reverse_declarator),
        ("nested-cast:collapse", R.collapse_nested_casts),
        ("M2C_BITWISE", R.reinterpret_float_bitwise),
        ("typeof:retype", R.retype_m2c_bw),
        ("@stringBase0", R.sanitize_identifiers),
        ("drop:bad-extern", R.drop_bad_externs),
        ("drop:redundant-fn-decl", R.drop_redundant_fn_decls),
        ("hoist:pre-include", R.hoist_pre_include_decls),
        ("extern-temp->local", R.fix_shadowed_temps),
        ("fnptr-field", R.fix_fnptr_fields),
        ("orphan-switch", R.wrap_orphan_switches),
        ("duplicate-case", R.dedupe_cases),
        ("-1()->untyped", R.fix_bad_calls),
        ("lhs-cast->lvalue", R.strip_lhs_cast),
        ("m2c-error->0", R.strip_m2c_error),
        ("declare:untyped", R.declare_untyped_helper),
    ]
    for name, fn in steps:
        try:
            new, flag = fn(text)
        except Exception:  # noqa: BLE001 - a repair rule must never lose the body
            continue
        if flag and new != text:
            applied.append(name)
            text = new
    return text, applied


def repair(text: str, work: Path, compiler: str = "GC/2.6",
           flags: list[str] | None = None, rounds: int = 40,
           verbose: bool = False) -> tuple[str, dict]:
    """Converge the body: one round = every diagnostic the compiler can print."""
    stats: Counter = Counter()
    text, pre = pre_normalise(text)
    stats["pre"] = len(pre)
    # `extern extern`: two declaration passes that both saw the name missing.
    text, n = re.subn(r"\bextern\s+extern\s+", "extern ", text)
    stats["ext_extern"] += n
    # m2c prints `x + = y` (it keeps the IR's operator spacing); that is a syntax error.
    text, n = re.subn(r"([+\-*/%&|^])\s+=\s*", r"\1= ", text)
    stats["op_space"] += n
    text, n = void_to_u8(text)
    stats["void_u8"] += n
    # NULL is the one null pointer constant; m2c emits it in comparisons with integers it
    # typed as pointers, and `int != (void *)0` is a "type mismatch" MWCC refuses.
    text, n = re.subn(r"\bNULL\b", "0", text)
    stats["null0"] += n
    # m2c prints a pointer-to-array-of-function-pointers cast for a `void *` argument
    # (`(s32 *(*)[]) &sp8[0]`), which is not declarator syntax MWCC accepts.
    text, n = re.subn(r"\(\s*([A-Za-z_]\w*\s*\*)\s*\(\s*\*\s*\)\s*\[\s*\]\s*\)",
                      r"(\1)", text)
    stats["cast_array"] += n
    # `&sp8[0]` is m2c spelling the ADDRESS of stack slot 8; sp slots are scalars, and a scalar
    # cannot be indexed.
    text, n = re.subn(r"&\s*(sp[0-9A-Fa-f]+)\s*\[\s*0\s*\]", r"&\1", text)
    stats["sp_index"] += n
    # `*(*SYM + n)`: SYM's slot holds a pointer, and the word at it is itself an address.
    # m2c knows SYM is a byte base, but the inner deref has no type; it is a pointer read.
    text, n = re.subn(r"\*\s*\(\s*\*\s*([A-Za-z_]\w*)\s*([+\-])", r"*(*(u8 **)\1 \2", text)
    stats["deref_ptr"] += n
    text, n = fix_field_call(text)
    stats["field_call"] += n
    text, n = retype_globals(text)
    stats["global_decls"] += n
    seen: set[tuple[int, str]] = set()
    blocked: set[tuple[int, str]] = set()
    prev_text, prev_count = text, 1 << 30
    for _ in range(rounds):
        ok, diags, log = diagnostics(text, work, compiler, flags)
        if ok:
            stats["compiles"] = 1
            return text, dict(stats)
        if not diags:
            stats["no-diagnostics"] += 1
            stats["_log"] = log[-400:]
            return text, dict(stats)
        cur_lines = text.splitlines()
        def _key(d):
            body = cur_lines[d["line"] - 1] if 0 < d["line"] <= len(cur_lines) else ""
            return (d["line"], d["msg"], body)
        fresh = [d for d in diags if _key(d) not in seen
                 and (d["line"], d["msg"]) not in blocked]
        if not fresh:
            stats["stuck"] += 1
            stats["_last"] = [f"{d['line']}:{d['col']}: {d['msg'][:100]}" for d in diags][:8]
            return text, dict(stats)
        types = declarations(text)
        by_line: dict[int, list[dict]] = {}
        for d in diags:
            by_line.setdefault(d["line"], []).append(d)
        # Declarations first, for EVERY diagnostic on the page: an undeclared identifier stops
        # the compiler before it can type the rest of the statement, and declaring it is
        # independent of the per-line patch below (which breaks after one edit).
        missing = [re.search(r"undefined identifier '(\w+)'", d["msg"]).group(1)
                   for d in diags if classify(d["msg"]) == "undefined"]
        if missing:
            text, done = R.declare_missing(text, sorted(set(missing)))
            # Names `declare_missing` does not recognise (a libc/SDK function the sync never
            # named, e.g. udp_cc_initialize) still need A declaration: a callee returns u32
            # under this ABI, and an object is declared as a byte array so any use resolves.
            left = [n for n in sorted(set(missing))
                    if not re.search(rf"(?m)^\s*(?:extern\s+|static\s+)?[A-Za-z_][\w \*]*\b"
                                     rf"{re.escape(n)}\b\s*(?:\([^;]*\)|\[[^\]]*\])?\s*;",
                                     text)]
            extra = [f"extern u32 {n}();" if re.search(rf"\b{re.escape(n)}\s*\(", text)
                     else f"extern u8 {n}[];" for n in left]
            if extra:
                text = insert_decls(text, extra)
                done = list(done) + [e.strip() for e in extra]
            if done:
                stats["declared"] += len(done)
                if verbose:
                    for dd in done:
                        print(f"  declare: {dd}", file=sys.stderr)
                continue
            # Nothing left to declare: fall through and let the type rules see the page.
        lines = text.splitlines()
        call_fix: set[str] = set()
        patches: list[tuple[int, str]] = []
        for lineno in sorted(by_line, reverse=True):
            if not (1 <= lineno <= len(lines)):
                continue
            cur = lines[lineno - 1]
            for d in by_line[lineno]:
                k = classify(d["msg"])
                stats[k] += 1
                new = None
                if k == "conversion":
                    cm = CONV_RE.search(d["msg"])
                    new = fix_conversion(cur, cm.group(3), d["col"], cm.group(1) == "explicit")
                    if new is None and "*" in cm.group(2) and "*" in cm.group(3):
                        new = fix_comparison(cur, d["col"], d["msg"], types)
                elif k == "mismatch":
                    new = fix_comparison(cur, d["col"], d["msg"], types)
                elif k in ("illegal-type", "illegal-operand"):
                    new = fix_illegal_operand(cur, d["col"], d["msg"], types)
                elif k == "call":
                    fm2 = re.search(r"M2C_FIELD\([^,]+,\s*[A-Za-z_][\w ]*?\(\s*\*\s*\)"
                                    r"\s*\([^()]*(?:\([^()]*\)[^()]*)*\)", cur)
                    if fm2:
                        n2 = re.sub(r"\(\s*\*\s*\)\s*\([^()]*(?:\([^()]*\)[^()]*)*\)",
                                    "(*)()", cur)
                        if n2 != cur:
                            new = n2
                    name = re.search(r"function call '?(\w+)", d["msg"])
                    if name:
                        call_fix.add(name.group(1))
                        # The callee's prototype is in scope (its own definition, or a header
                        # type): call it through an unprototyped function pointer, which is
                        # the same function and the same register ABI.
                        n2 = re.sub(rf"\b{name.group(1)}\s*\(", 
                                    f"((M2C_UNK (*)()){name.group(1)})(", cur, count=1)
                        if n2 != cur:
                            new = n2
                elif k == "deref":
                    new = fix_deref(cur, d["col"], types)
                if new is not None and new != cur:
                    bal = lambda t: t.count("(") - t.count(")")
                    if bal(new) != bal(cur):
                        new = None  # an unbalanced edit is a syntax error by construction
                if new is not None and new != cur:
                    cur = new
                    stats["patched_lines"] += 1
                    seen.add(_key(d))
                    # ONE patch per line per round: every later diagnostic on this line carries
                    # a caret column measured against the OLD text, and applying it to the new
                    # text is what produced the malformed expressions ("(u8 *(unsigned int)").
                    # The next round recompiles and reports the rest with fresh columns.
                    break
                if new is None:
                    stats["unhandled_" + k] += 1
            if cur != lines[lineno - 1]:
                patches.append((lineno, cur))
        if call_fix:
            # The declaration the call disagrees with is on ANOTHER line, so this edit is
            # applied to the whole body: an unprototyped declaration keeps every existing call
            # site legal without changing how the call is compiled.
            for name in sorted(call_fix):
                text, n = re.subn(
                    rf"(?m)^((?:extern\s+)?[A-Za-z_][\w \*]*?\b){name}\s*\([^;]*\)\s*;",
                    rf"\1{name}();", text)
                stats["call_proto"] += n
            lines = text.splitlines()
        if not patches and not call_fix:
            stats["stuck"] += 1
            stats["_last"] = [f"{d['line']}:{d['col']}: {d['msg'][:100]}" for d in diags][:8]
            return text, dict(stats)
        # VERIFY THE BATCH. A batch that trades two conversions for forty syntax errors is a
        # regression, and blind batching cannot tell. If the batch makes the page worse, each
        # line patch is retried ALONE and kept only when it does not increase the diagnostic
        # count; the loop is therefore monotone and always terminates with the best text seen.
        def _apply(base: str, ps: list[tuple[int, str]]) -> str:
            ls = base.splitlines()
            for ln, new in ps:
                if 1 <= ln <= len(ls):
                    ls[ln - 1] = new
            return "\n".join(ls) + "\n"

        trial = _apply(text, patches)
        ok2, diags2, _ = diagnostics(trial, work, compiler, flags)
        if ok2:
            stats["compiles"] = 1
            return trial, dict(stats)
        if len(diags2) > len(diags):
            stats["rolled_back"] += 1
            base, base_n = text, len(diags)
            kept = 0
            for ln, new in patches:
                one = _apply(base, [(ln, new)])
                ok3, d3, _ = diagnostics(one, work, compiler, flags)
                if ok3:
                    stats["compiles"] = 1
                    return one, dict(stats)
                if len(d3) <= base_n:
                    base, base_n = one, len(d3)
                    kept += 1
            if not kept:
                # Nothing on the page individually improves it: retire the first diagnostic so
                # the loop moves on to the next, and keep the best text seen.
                first = fresh[0]
                blocked.add((first["line"], first["msg"]))
                text = prev_text
                continue
            text = base
            if verbose:
                print(f"  round(partial): {len(diags)} -> {base_n} diag(s)", file=sys.stderr)
            prev_text = text
            continue
        text = trial
        prev_text, prev_count = text, len(diags2)
        if verbose:
            print(f"  round: {len(diags)} -> {len(diags2)} diag(s)", file=sys.stderr)
        if len(diags2) == len(diags) and text == prev_text:
            stats["stuck"] += 1
            stats["_last"] = [f"{d['line']}:{d['col']}: {d['msg'][:100]}" for d in diags2][:8]
            return text, dict(stats)
    return text, dict(stats)


# --------------------------------------------------------------------------- census / CLI

def open_units() -> list[str]:
    """Every unit that lifts but has no compiling candidate (the class this tool exists for)."""
    import sqlite3  # noqa: PLC0415
    con = sqlite3.connect(ROOT / "scratch" / "data" / "project.db")
    try:
        rows = con.execute(
            "select u.module||':'||u.name from unit u where u.status!='matched' "
            "and not exists (select 1 from candidate c "
            " where c.unit=u.module||':'||u.name and c.built=1) "
            "order by u.text_size desc").fetchall()
    finally:
        con.close()
    return [r[0] for r in rows]


def one_unit(unit: str, verbose: bool = False) -> dict:
    mod, name = unit.split(":", 1)
    work = ROOT / "scratch" / "work" / "w_laneLiftModel" / f"{mod}__{name}"
    work.mkdir(parents=True, exist_ok=True)
    src = work / f"{mod}__{name}.c"
    try:
        M.lift(mod, name, out=src)
    except SystemExit as exc:
        return {"unit": unit, "compiles": False, "error": f"lift failed: {exc}"}
    text = src.read_text(errors="replace")
    ok0, diags0, _ = diagnostics(text, work / "plain")
    out, stats = repair(text, work / "fix", verbose=verbose)
    ok1, diags1, _ = diagnostics(out, work / "check")
    (work / "fixed.c").write_text(out)
    return {"unit": unit, "compiles_before": ok0, "compiles": ok1,
            "before": dict(Counter(classify(d["msg"]) for d in diags0)),
            "after": dict(Counter(classify(d["msg"]) for d in diags1)),
            "stats": stats, "first_after": diags1[0]["msg"][:120] if diags1 else ""}


def measure(units: list[str] | None = None, limit: int | None = None) -> int:
    """Score every repaired body against retail: built / folded / seq, and the ok:true set."""
    import relift as R  # noqa: PLC0415
    units = units or open_units()
    units = [u for u in units if not u.split(":")[1].startswith(("tu_", "auto_tu_"))]
    if limit:
        units = units[:limit]
    rows, manifest = [], []
    for u in units:
        mod, name = u.split(":", 1)
        d = ROOT / "scratch" / "work" / "w_laneLiftModel" / f"{mod}__{name}"
        src = d / "fixed.c"
        if not src.is_file():
            continue
        flags = ["-O4,p", "-sdata", "0", "-sdata2", "0"]
        try:
            m = R.measure(u, src, "GC/1.3", flags, "all", seq=True)
        except Exception as exc:  # noqa: BLE001
            rows.append({"unit": u, "built": False, "why": f"{type(exc).__name__}: {exc}"})
            continue
        row = {"unit": u, "built": m.get("built"), "pct": round(m.get("pct") or 0, 2)}
        try:
            import body_report as BR  # noqa: PLC0415
            met = BR.metrics(Path(m["obj"]), M.unit_paths(mod, name)["retail"])
            row.update({"folded": met.get("folded_exact"), "seq": met.get("seq_exact"),
                        "size_equal": met.get("size_equal")})
        except Exception:  # noqa: BLE001
            pass
        rows.append(row)
        if row.get("folded") in (100.0, 100) or row.get("pct") == 100.0:
            manifest.append({"unit": u, "src": str(src), "compiler": "GC/1.3",
                             "flags": flags})
    rows.sort(key=lambda r: -(r.get("pct") or 0))
    print(json.dumps({"rows": rows, "manifest": manifest}, indent=1, default=str))
    return 0


def census(limit: int | None, verbose: bool) -> int:
    from concurrent.futures import ProcessPoolExecutor  # noqa: PLC0415
    units = [u for u in open_units()
             if not u.split(":")[1].startswith(("tu_", "auto_tu_"))]
    if limit:
        units = units[:limit]
    print(f"{len(units)} unit(s) in class", file=sys.stderr)
    from functools import partial  # noqa: PLC0415
    with ProcessPoolExecutor(max_workers=max(1, (os.cpu_count() or 4) // 2)) as pool:
        rows = list(pool.map(partial(one_unit, verbose=verbose), units))
    rows.sort(key=lambda r: (not r.get("compiles"), r["unit"]))
    print(json.dumps(rows, indent=1, default=dict))
    return 0 if all(r.get("compiles") for r in rows) else 1


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", default=None, help="module:unit")
    ap.add_argument("--src", default=None)
    ap.add_argument("-o", "--out", default=None)
    ap.add_argument("--census", action="store_true")
    ap.add_argument("--measure", action="store_true",
                    help="score every repaired body against retail")
    ap.add_argument("--limit", type=int, default=None)
    ap.add_argument("--verbose", action="store_true")
    a = ap.parse_args(argv)
    WORK = ROOT / "scratch" / "work" / "w_laneLiftModel"
    WORK.mkdir(parents=True, exist_ok=True)
    if a.census:
        return census(a.limit, a.verbose)
    if a.measure:
        return measure(limit=a.limit)
    if not (a.unit and a.src):
        ap.error("--unit and --src are required (or --census)")
    mod, unit = a.unit.split(":", 1)
    text = Path(a.src).read_text(errors="replace")
    work = WORK / f"{mod}__{unit}.probe"
    out, stats = repair(text, work, verbose=a.verbose)
    dest = Path(a.out) if a.out else Path(a.src).with_suffix(".fixed.c")
    dest.write_text(out)
    ok, diags, _ = diagnostics(out, WORK / f"{mod}__{unit}.check")
    print(json.dumps({"unit": a.unit, "compiles": ok,
                      "remaining": dict(Counter(classify(d["msg"]) for d in diags)),
                      "stats": stats}, default=dict))
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
