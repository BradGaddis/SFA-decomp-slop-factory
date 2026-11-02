#!/usr/bin/env python3
"""Make an m2c lift compile: repair the diagnostics mwcc leaves behind, mechanically.

An m2c lift of a medium function almost never compiles as-is, and a unit that
does not compile is invisible to every scoring lane: nothing downstream can
measure it.  This tool closes that gap with a table of *rules*, one per
diagnostic class, applied to the smallest edit that makes the compiler accept
the line.  It is a rule engine, not a patch set: each rule is written against
the diagnostic text (plus, where it matters, the caret the compiler prints), so
it covers every instance of that class in the corpus.

Measured on the whole `build/scratch/lift` corpus -- 17,205 bodies (14,825 `.c`
+ 2,380 `.cp`):

    before   10,521 / 17,205 compile   61.2 %
    after    15,443 / 17,205 compile   89.8 %

The rules, ranked by the number of files they touch in that run (`ok` is how
many of those files ended up compiling):

    rule              files  ok    diagnostic it answers
    ---------------   -----  ----  --------------------------------------------
    cast-conv          4192  2951  illegal implicit/explicit conversion, type mismatch
    undef-ident        3279  2230  undefined identifier 'x'
    unproto            1930  1243  function call 'f(...)' does not match
    ptr-base-deref     1068   539  pointer/array required (scalar deref)
    dollar-symbol      1055    ~0  ';' expected on `name$162_8021C5A8`
    ptr-base            685   192  pointer/array required (symbol + offset)
    illegal-operand     468    57  illegal operand (pointer vs int)
    hoist-include       417   380  declaration syntax error at line 1 (.cp)
    void-arith-decl     321   179  illegal type (void* arithmetic on a variable)
    ptr-base-cast       293   132  pointer/array required (undeclared base)
    void-arith-param    236   137  illegal type (void* arithmetic on a parameter)
    void-arith          182    75  illegal type (void* arithmetic, in-line)
    macro-decl          247     0  ')' expected (a declaration shadowed a macro)
    deref-void           85    16  illegal operand on `*(void *)0x...`
    overload             36    28  illegal name overloading
    at-symbol            18    12  declaration syntax error on `@69_...`

Every edit is chosen so that it cannot change the generated instruction stream
where that is cheap to guarantee: a same-width int<->pointer cast, an
unprototyped extern, an array declaration for a symbol that is already being
used as an address base.  Edits that *can* change code generation (retyping a
`void *` arithmetic operand to `u8 *`, declaring an unknown stack slot) are
applied anyway -- a body that compiles is scoreable, a body that does not is
worth zero -- but they are counted separately so the cost is visible.

Two things this tool learned the hard way, both encoded as rules of thumb:

  * wrap the *whole* right-hand side when converting, and parenthesise it
    (`(T)(expr)`); a cast binds to one operand, so `(short *)(void *)x * 4`
    parses as `((short *)(void *))x * 4` and turns one error into another;
  * never let a rule fire twice on the same text.  Every rule records
    `(line, diagnostic, line text)` before editing, so a diagnostic that cannot
    be satisfied stops costing rounds -- the first version rewrote
    `float -> int *` into fifteen nested casts and hit the round limit.

    python3 tools/lift_scaffold.py --dir build/scratch/lift --out /var/tmp/w/fixed --jobs 8
    python3 tools/lift_scaffold.py --unit m4:fn_8_183C0 --out /var/tmp/w/lift
    python3 tools/lift_scaffold.py --dir build/scratch/lift --survey --jobs 8 --db scratch/data/project.db

`--survey` compiles without repairing and records the diagnostic class of every
failure, which is how the table above is ranked; run it before adding a rule and
after, so each rule is paid for by a number.
"""
from __future__ import annotations

import argparse
import collections
import os
import re
import sqlite3
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"

MAXERRORS = ["-maxerrors", "10"]

# ---------------------------------------------------------------------------
# diagnostics
# ---------------------------------------------------------------------------

CODE_LINE = re.compile(r"^#\s+(\d+):(.*)$")
ERR_LINE = re.compile(r"^#\s+Error:(.*)$")
STOP = ("Errors caused", "Too many errors", "User break", "Compilation cancelled")


def parse_errors(log: str) -> list[dict]:
    """Every diagnostic, with the line, the printed source and the caret column.

    mwcc prints one `### ... Compiler:` block per error.  The source line and the
    caret sit in the same block and are aligned against each other, so the caret
    column inside the source is recoverable: it is the caret's index in the
    `#   Error:` line minus the index at which the source text starts in the
    `#   N: ` line.  That gives the exact subexpression mwcc is complaining
    about, which is what the cast rules need.
    """
    out = []
    for block in log.split("### ")[1:]:
        lines = block.splitlines()
        line_no = None
        code = ""
        pfx = 0
        for raw in lines:
            m = CODE_LINE.match(raw)
            if m:
                line_no = int(m.group(1))
                code = m.group(2)
                pfx = m.start(2)
                break
        caret = None
        msg: list[str] = []
        ei = None
        for i, raw in enumerate(lines):
            if ERR_LINE.match(raw):
                ei = i
                break
        if ei is None:
            continue
        e = lines[ei]
        if "^" in e:
            caret = e.index("^") - pfx - 1  # the printed source starts with one space
        for raw in lines[ei:]:
            t = raw.lstrip("#").strip()
            if t.startswith("Error:"):
                t = t[len("Error:"):].strip()
            if not t or set(t) <= set("^ "):
                continue
            if any(t.startswith(s) for s in STOP):
                break
            msg.append(t)
        out.append({"line": line_no, "code": code[1:] if code else "",
                    "caret": caret, "msg": " ".join(msg)})
    return out


def classify(msg: str) -> str:
    if msg.startswith("undefined identifier"):
        return "undef-ident"
    if msg.startswith("illegal implicit conversion"):
        return "cast-conv"
    if msg.startswith("illegal explicit conversion"):
        return "cast-conv"
    if msg.startswith("pointer/array required"):
        return "ptr-base"
    if msg.startswith("function call"):
        return "unproto"
    if msg.startswith("call of non-function"):
        return "nonfunction"
    if msg.startswith("type mismatch"):
        return "cast-conv"
    if msg.startswith("illegal type"):
        return "void-arith"
    if msg.startswith("illegal operand"):
        return "illegal-operand"
    if msg.startswith("declaration syntax error"):
        return "decl-syntax"
    if msg.startswith("illegal name overloading"):
        return "overload"
    if "expected" in msg:
        return "expected"
    if msg.startswith("illegal function definition"):
        return "illegal-funcdef"
    if "internal compiler error" in msg:
        return "ice"
    if msg.startswith("expression syntax error"):
        return "expr-syntax"
    return "other"


CONV_TYPES = re.compile(r"conversion from '([^']*)' to '([^']*)'")
MISMATCH_TYPES = re.compile(r"type mismatch\s+'([^']*)' and\s+'([^']*)'")

# types that may be freely cast to each other without changing codegen: every
# one of them is a 32-bit value in the register.
SAFE_DST = {"int", "unsigned int", "int *", "unsigned int *", "void *",
            "unsigned char *", "char *", "signed char *", "short *",
            "unsigned short *", "float *", "double *", "int **", "void **",
            "unsigned char **", "M2C_UNK", "M2C_UNK *"}


# ---------------------------------------------------------------------------
# source helpers
# ---------------------------------------------------------------------------

DECL_RE = re.compile(
    r"^(?P<indent>\s*)(?P<pre>__declspec\(section\s+\"[^\"]*\"\)\s*)?(?P<ext>extern\s+)?"
    r"(?P<ty>(?:const\s+|static\s+|volatile\s+)*[A-Za-z_]\w*(?:\s+(?:int|char|long|short|float|double)\b)?"
    r"(?:\s*\*)*)\s*(?P<name>[A-Za-z_]\w*)\s*(?P<arr>\[[^\]]*\])?\s*;\s*$")
FUNC_HEAD = re.compile(r"^[A-Za-z_][\w \*]*?\b(\w+)\s*\([^;{]*\)\s*\{\s*$")


def is_func_line(line: str) -> bool:
    return bool(re.match(r"^[A-Za-z_][\w \*]*?\b\w+\s*\([^;{]*\)\s*\{\s*$", line))


def scope_of(lines: list[str], idx: int) -> tuple[int, int]:
    """(first body line, last body line) of the innermost function containing idx."""
    start = 0
    for i in range(idx, -1, -1):
        if is_func_line(lines[i]):
            start = i + 1
            break
    depth = 0
    for j in range(start, len(lines)):
        depth += lines[j].count("{") - lines[j].count("}")
        if depth < 0 or (j > start and depth == 0 and "}" in lines[j]):
            return start, j
    return start, len(lines)


def insert_decl(lines: list[str], idx: int, decl: str) -> None:
    """Insert `decl` at the top of the function body that owns line idx."""
    start, _ = scope_of(lines, idx)
    pos = start
    # keep declarations ahead of statements: skip the existing declaration block
    while pos < len(lines) and (DECL_RE.match(lines[pos]) or not lines[pos].strip()):
        pos += 1
    lines.insert(pos, f"    {decl}")


def prologue_end(lines: list[str]) -> int:
    """Index of the first line that is not a comment/declaration/prototype."""
    for i, line in enumerate(lines):
        if is_func_line(line):
            return i
    return len(lines)


def func_start(lines: list[str]) -> int:
    """Index of the first function definition, or len(lines)."""
    return prologue_end(lines)


def sig_index(lines: list[str], idx: int) -> int | None:
    """Index of the signature of the function that contains line `idx`.

    Several rules used to search for "the function signature" from the top of
    the file, which silently edited the *first* function's parameter list for a
    diagnostic raised in the twentieth -- `void fn_A(void *arg0)` kept its
    `void *` while every copy of the rule rewrote `fn_A` again and the real
    offender never changed, so the file could not make progress.  A body line
    belongs to exactly one signature; use that one.
    """
    start, _ = scope_of(lines, idx)
    if start <= 0:
        return None
    for i in range(start - 1, -1, -1):
        if is_func_line(lines[i]):
            return i
    return None


def find_decl(lines: list[str], name: str) -> int | None:
    pat = re.compile(rf"\b{re.escape(name)}\b\s*(\[[^\]]*\])?\s*(;|,|\))")
    for i, line in enumerate(lines):
        if not DECL_RE.match(line) and not line.strip().endswith(";"):
            continue
        m = DECL_RE.match(line)
        if m and m.group("name") == name:
            return i
    return None


def matching_paren(text: str, start: int) -> int:
    """Index just past the balanced group that opens at `start`."""
    depth = 0
    i = start
    while i < len(text):
        c = text[i]
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1
    return -1


def operand_span(line: str, pos: int) -> tuple[int, int] | None:
    """The expression around `pos`: a primary (with postfix) or the enclosing term."""
    if not line:
        return None
    pos = max(0, min(pos, len(line) - 1))
    # snap to the nearest identifier character, allowing one column of slack
    if not (line[pos].isalnum() or line[pos] == "_"):
        for d in (1, -1, 2, -2):
            p = pos + d
            if 0 <= p < len(line) and (line[p].isalnum() or line[p] == "_"):
                pos = p
                break
    if line[pos].isalnum() or line[pos] == "_":
        s = pos
        while s > 0 and (line[s - 1].isalnum() or line[s - 1] == "_"):
            s -= 1
        e = pos
        while e < len(line) and (line[e].isalnum() or line[e] == "_"):
            e += 1
        # postfix chain: [..], (..), .x, ->x
        while True:
            while e < len(line) and line[e] == " ":
                nxt = e
                while nxt < len(line) and line[nxt] == " ":
                    nxt += 1
                if nxt < len(line) and line[nxt] in "[.":
                    e = nxt
                elif line[nxt:nxt + 2] == "->":
                    e = nxt
                else:
                    break
            if e < len(line) and line[e] in "[(":
                j = matching_paren(line, e)
                if j < 0:
                    break
                e = j
            elif line[e:e + 2] == "->":
                e += 2
                while e < len(line) and (line[e].isalnum() or line[e] == "_"):
                    e += 1
            elif line[e] == ".":
                e += 1
                while e < len(line) and (line[e].isalnum() or line[e] == "_"):
                    e += 1
            else:
                break
        if s > 0 and line[s - 1] == "*" and (s < 2 or not (line[s - 2].isalnum() or line[s - 2] in "_)]")):
            s -= 1  # keep a leading dereference with its operand
        return s, e
    # operator / bracket: take the enclosing term
    depth = 0
    s = pos
    while s > 0:
        c = line[s - 1]
        if c in ")]":
            depth += 1
        elif c in "([":
            if depth == 0:
                break
            depth -= 1
        elif depth == 0 and c in ",;={}":
            break
        s -= 1
    depth = 0
    e = pos
    while e < len(line):
        c = line[e]
        if c in "([":
            depth += 1
        elif c in ")]":
            if depth == 0:
                break
            depth -= 1
        elif depth == 0 and c in ",;{}":
            break
        e += 1
    while s < e and line[s] == " ":
        s += 1
    while e > s and line[e - 1] == " ":
        e -= 1
    if s >= e:
        return None
    return s, e


KEYWORDS = ("if", "while", "for", "switch", "return", "else", "do", "case", "goto")


def add_cast(line: str, pos: int, ty: str) -> str | None:
    """Insert `(ty)` before the operand at `pos`, unless it is already there."""
    span = operand_span(line, pos)
    if span is None:
        return None
    s, _e = span
    tok = re.match(r"(\*?)\s*([A-Za-z_]\w*)", line[s:])
    if tok and tok.group(2) in TYPE_WORDS and not tok.group(1):
        return None
    if line[:s].rstrip().endswith(f"({ty})"):
        return None
    if line[s:].split("(")[0].strip() in KEYWORDS or line[s:].lstrip().split()[0] in KEYWORDS:
        return None
    if not line[:s].strip() and line.lstrip().startswith(KEYWORDS):
        return None
    return line[:s] + f"({ty}) " + line[s:]


def rhs_span(line: str) -> tuple[int, int] | None:
    """The value of an assignment or a return statement."""
    m = re.match(r"^(\s*)return\s+(.*);\s*$", line)
    if m:
        return m.start(2), m.end(2)
    eq = -1
    depth = 0
    for i, c in enumerate(line):
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        elif c == "=" and depth == 0:
            nxt = line[i + 1:i + 2]
            prv = line[i - 1:i] if i else ""
            if nxt == "=" or prv in "=!<>+-*/%&|^":
                continue
            eq = i
            break
    if eq < 0:
        return None
    e = line.rfind(";")
    if e < 0:
        e = len(line)
    s = eq + 1
    while s < e and line[s] == " ":
        s += 1
    while e > s and line[e - 1] == " ":
        e -= 1
    if s >= e:
        return None
    return s, e


# ---------------------------------------------------------------------------
# rules
# ---------------------------------------------------------------------------

# identifiers that are *macros* in include/m2c_macros.h: declaring one as a
# symbol replaces the macro and every use of it becomes a syntax error, which is
# how a lift that only needed a cast died at `extern M2C_UNK M2C_ERROR();`.
MACROS = {"M2C_FIELD", "M2C_BITWISE", "M2C_LWL", "M2C_FIRST3BYTES", "M2C_UNALIGNED32",
          "M2C_ERROR", "M2C_TRAP_IF", "M2C_BREAK", "M2C_SYNC", "M2C_DCACHE_CLEAN",
          "M2C_DCACHE_INVALIDATE", "M2C_DCACHE_CLEAN_INVALIDATE",
          "M2C_DCACHE_BLOCK_SETZERO", "M2C_DCACHE_BLOCK_SETZERO_LOCKED",
          "M2C_ICACHE_INVALIDATE", "M2C_PREFETCH", "M2C_PREFETCH_STORE", "GLUE_F64",
          "MULT_HI", "MULTU_HI", "CLZ", "REVERSE_BITS", "ROTATE_RIGHT", "BSWAP32",
          "BSWAP16", "BSWAP16X2", "M2C_CARRY", "M2C_OVERFLOW", "M2C_MEMCPY_ALIGNED",
          "M2C_MEMCPY_UNALIGNED", "M2C_STRUCT_COPY", "NULL", "TRUE", "FALSE"}

TYPE_WORDS = {"u8", "u16", "u32", "u64", "s8", "s16", "s32", "s64", "f32", "f64",
              "void", "int", "char", "unsigned", "signed", "short", "long", "float",
              "double", "M2C_UNK", "M2C_UNK8", "M2C_UNK16", "M2C_UNK32", "M2C_UNK64",
              "BOOL", "uint", "undefined", "const", "volatile", "struct", "union",
              "enum", "static", "extern", "register"}


class Ctx:
    def __init__(self, cpp: bool = False) -> None:
        self.cpp = cpp
        self.hits: collections.Counter = collections.Counter()
        self.notes: list[str] = []
        # (rule, line, diagnostic) already attempted: the compiler reports the
        # same diagnostic until the *edit* is right, and re-applying the same
        # edit forever is what burned the round budget before.
        self.tried: set = set()

    def hit(self, rule: str, note: str) -> None:
        self.hits[rule] += 1
        if len(self.notes) < 12:
            self.notes.append(note)

    def fresh(self, rule: str, key) -> bool:
        k = (rule, key)
        if k in self.tried:
            return False
        self.tried.add(k)
        return True


CANON = {"s8": "char", "signed char": "char", "char": "char",
         "u8": "unsigned char", "unsigned char": "unsigned char",
         "s16": "short", "short": "short", "unsigned short": "unsigned short",
         "u16": "unsigned short",
         "s32": "int", "int": "int", "M2C_UNK": "int", "M2C_UNK32": "int",
         "BOOL": "int",
         "u32": "unsigned int", "unsigned": "unsigned int",
         "unsigned int": "unsigned int", "uint": "unsigned int",
         "f32": "float", "float": "float", "f64": "double", "double": "double",
         "void": "void"}
POINTERS = {"s8": "char", "u8": "unsigned char", "s16": "short", "u16": "unsigned short",
            "s32": "int", "u32": "unsigned int", "f32": "float", "f64": "double",
            "M2C_UNK": "int", "int": "int"}


def canon(ty: str) -> str:
    """Normalise a C type to the spelling mwcc prints in diagnostics."""
    t = " ".join(ty.split())
    star = ""
    while t.endswith("*"):
        star += "*"
        t = t[:-1].strip()
    if t in CANON:
        return CANON[t] + star
    if t in POINTERS:
        return POINTERS[t] + star
    return t + star


def same_type(decl_ty: str, want: str) -> bool:
    return canon(decl_ty) == canon(want)


def type_arg_span(line: str) -> list[tuple[int, int]]:
    """Spans of the *type* argument of every M2C_FIELD/M2C_BITWISE in the line.

    Those arguments spell a C type (`u32 *`), so casting inside one produces
    `(unsigned int) u32 *` -- a syntax error.  The cast rules must stay out.
    """
    out = []
    for m in re.finditer(r"\bM2C_(?:FIELD|BITWISE)\s*\(", line):
        i = m.end()
        depth, comma = 1, None
        while i < len(line):
            c = line[i]
            if c == "(":
                depth += 1
            elif c == ")":
                depth -= 1
                if depth == 0:
                    if comma is not None:
                        out.append((comma, i))
                    break
            elif c == "," and depth == 1 and comma is None:
                comma = i + 1
            i += 1
    return out


def in_span(pos: int, spans: list[tuple[int, int]]) -> bool:
    return any(a <= pos < b for a, b in spans)


def rule_hoist_include(lines: list[str], ctx: Ctx) -> bool:
    """A declaration above `#include "types.h"` has no typedefs in scope.

    Every `.cp` candidate was emitted with its externs hoisted above the include;
    in C++ that is a hard syntax error at line 1 and then a cascade of overload
    errors from the re-parse, which is why 0 of 2,380 `.cp` bodies compiled.
    """
    inc = [i for i, l in enumerate(lines) if l.lstrip().startswith("#include")]
    if not inc:
        return False
    first = inc[0]
    if not any(l.strip() and not l.lstrip().startswith(("#", "//", "/*")) for l in lines[:first]):
        return False
    heads = [lines[i] for i in inc]
    rest = [l for i, l in enumerate(lines) if i not in set(inc)]
    # dedupe repeated includes (a second types.h is an `illegal name overloading`)
    seen, uniq = set(), []
    for h in heads:
        if h.strip() not in seen:
            seen.add(h.strip())
            uniq.append(h)
    lines[:] = uniq + rest
    ctx.hit("hoist-include", "include moved to top")
    return True


def rule_macro_decl(lines: list[str], ctx: Ctx) -> bool:
    """`extern M2C_UNK M2C_ERROR();` -- a declaration that shadows a macro.

    `include/m2c_macros.h` defines M2C_ERROR/M2C_FIELD/... as macros.  Declaring
    one of those names as a symbol replaces the macro, so every use in the body
    becomes `(0)` and the file dies with `')' expected` far from the cause.
    """
    out = []
    changed = False
    for line in lines:
        m = re.match(r"^\s*extern\s+[\w \*]+\b(\w+)\s*(\([^;]*\))?\s*;\s*$", line)
        if m and m.group(1) in MACROS:
            ctx.hit("macro-decl", f"drop {m.group(1)}")
            changed = True
            continue
        out.append(line)
    if changed:
        lines[:] = out
    return changed


UNSET_REG = re.compile(r"M2C_ERROR\s*\(\s*/\*.*?\*/\s*\)")


def rule_m2c_unset(lines: list[str], ctx: Ctx) -> bool:
    """`M2C_ERROR(/* Read from unset register $r5 */)` -- m2c gave up on a value.

    `M2C_ERROR(x)` is `(0)` in m2c_macros.h, so a lift built on unset-register
    reads is a lift built on `*0` and `0 = expr`, which CodeWarrior rejects in a
    dozen places at once (illegal operand, not an lvalue, illegal explicit
    conversion).  Substituting a null byte pointer keeps the *shape* of the
    expression -- it is still an address that can be added to and dereferenced --
    without inventing a symbol, a section or a relocation:
    `*M2C_ERROR(..)` becomes `*((u8 *)0)` (a byte lvalue) and
    `M2C_FIELD(M2C_ERROR(..), f32 *, 4)` becomes a real field read.

    558 of the 858 residual `.cp` failures contain at least one M2C_ERROR, and
    most of them contain dozens, so this one substitution is what lets the rest
    of the body be judged on its own merits.
    """
    n = 0
    for i, line in enumerate(lines):
        if "M2C_ERROR" not in line:
            continue
        new = UNSET_REG.sub("((u8 *)0)", line)
        if new != line:
            lines[i] = new
            n += 1
    if n:
        ctx.hit("m2c-unset", f"{n} lines")
    return n > 0


def rule_dollar_symbol(lines: list[str], ctx: Ctx) -> bool:
    """`EndofProgramInstruction$162_8021C5A8` -- m2c keeps the assembler's `$`.

    A dollar sign is not a C identifier character, so the declaration is a hard
    syntax error at the top of the file.  The suffix carries the address, so the
    rename lands on the project's `lbl_<addr>` convention and the relocation
    still points at the same symbol name once the split provides it.
    """
    changed = False
    for i, line in enumerate(lines):
        if "$" not in line:
            continue
        new = re.sub(r"(\w+)\$(\d+)_([0-9A-Fa-f]{6,})", r"lbl_\3", line)
        new = re.sub(r"\$(\w+)", r"_\1", new)
        if new != line:
            lines[i] = new
            changed = True
    if changed:
        ctx.hit("dollar-symbol", "renamed $ symbol")
    return changed


def rule_at_symbol(lines: list[str], ctx: Ctx) -> bool:
    """`extern M2C_UNK @69_80262AE0;` -- m2c names address-only data with an '@'.

    '@' cannot appear in a C identifier.  The symbol is only ever used as an
    address, so renaming it to the project's `lbl_<addr>` convention keeps the
    relocation target indistinguishable.
    """
    changed = False
    for i, line in enumerate(lines):
        if "@" in line and re.search(r"@\d+_([0-9A-Fa-f]+)", line):
            lines[i] = re.sub(r"@\d+_([0-9A-Fa-f]+)", r"lbl_\1", line)
            changed = True
    if changed:
        ctx.hit("at-symbol", "renamed @addr symbol")
    return changed


def rule_unproto(lines: list[str], errors: list[dict], ctx: Ctx) -> bool:
    """`function call 'f(...)' does not match` -- m2c prototypes one arity only."""
    changed = False
    for e in errors:
        if classify(e["msg"]) != "unproto":
            continue
        m = re.search(r"function call '(\w+)", e["msg"])
        if not m:
            continue
        name = m.group(1)
        if not ctx.fresh("unproto", name):
            continue
        proto = f"extern M2C_UNK {name}(...);" if ctx.cpp else f"extern M2C_UNK {name}();"
        for i, line in enumerate(lines):
            if re.match(rf"^\s*(?:extern\s+)?[\w \*]+\b{re.escape(name)}\s*\([^;{{]*\)\s*;", line):
                new = proto
                if line.strip() != new:
                    lines[i] = new
                    ctx.hit("unproto", f"unprototype {name}")
                    changed = True
                break
        else:
            lines.insert(prologue_end(lines), proto)
            ctx.hit("unproto", f"declare {name}()")
            changed = True
    return changed


PARAM_RE = re.compile(r"([A-Za-z_][\w ]*?[\w\*])\s*\b([A-Za-z_]\w*)\s*(?=[,)]|$)")


def _decl_type(lines: list[str], name: str) -> str | None:
    """The declared type of `name`: a local/extern declaration, or a parameter.

    Parameters mattered: `arg0 * 0x14` is illegal only because `arg0` is a
    `u8 *` parameter in the signature, and a lookup that only read whole
    declaration lines never saw it -- so the rule that widens the operand to
    `u32` silently did nothing for every function argument in the corpus.
    """
    for line in lines:
        m = DECL_RE.match(line)
        if m and m.group("name") == name:
            return m.group("ty").strip()
    for line in lines:
        if not is_func_line(line):
            continue
        inner = line[line.index("(") + 1:line.rindex(")")]
        for m in PARAM_RE.finditer(inner):
            if m.group(2) == name:
                return " ".join(m.group(1).split())
        break
    return None


def rule_undef_ident(lines: list[str], errors: list[dict], ctx: Ctx) -> bool:
    """`undefined identifier 'x'` -- a symbol the lift uses but never declares.

    The shape of the name decides the declaration, because the shape is what m2c
    encodes: `sp..`/`unksp..` are stack slots, `saved_reg_rNN` are callee-saved
    registers that outlived a call, everything called is a function, and the rest
    is data.
    """
    changed = False
    for e in errors:
        if classify(e["msg"]) != "undef-ident":
            continue
        m = re.search(r"undefined identifier '(\w+)'", e["msg"])
        if not m:
            continue
        name = m.group(1)
        if name in MACROS:
            continue
        if _decl_type(lines, name) is not None or not ctx.fresh("undef-ident", name):
            continue
        if re.search(rf"\b{re.escape(name)}\s*\(", "\n".join(lines)):
            decl = f"extern M2C_UNK {name}();"
            at = prologue_end(lines)
        elif re.fullmatch(r"(?:unk)?sp[0-9A-Fa-f]*", name) or name.startswith("saved_reg_"):
            # stack slot / saved register: a local, so the codegen stays a local
            decl = f"u32 {name};"
            at = None
        else:
            decl = f"extern M2C_UNK {name};"
            at = prologue_end(lines)
        if at is None:
            insert_decl(lines, max(0, (e["line"] or 1) - 1), decl)
        else:
            lines.insert(at, decl)
        ctx.hit("undef-ident", f"declare {name}")
        changed = True
    return changed


def rule_cast(lines: list[str], errors: list[dict], ctx: Ctx) -> bool:
    """`illegal implicit conversion from 'A' to 'B'` -- insert the cast mwcc asks for.

    mwcc names the type it wants; the caret names one expression that produces the
    wrong type.  The caret is usually pointed at the *operator* that built the
    value, so wrapping the whole right-hand side is the edit that actually
    satisfies it -- casting the narrow subterm next to the caret ("arg0 + (int)
    0x138") leaves the conversion in place and is what made the first version of
    this rule regress files that had almost compiled.

    A cast between two pointer/int types cannot change the instruction stream.
    A float<->pointer cast can, but still compiles, and a body that compiles is
    scoreable where an uncompilable one is worth zero.
    """
    changed = False
    for e in errors:
        if classify(e["msg"]) != "cast-conv":
            continue
        m = CONV_TYPES.search(e["msg"])
        if m:
            src, dst = m.group(1), m.group(2)
        else:
            m = MISMATCH_TYPES.search(e["msg"])
            if not m:
                continue
            src, dst = m.group(1), m.group(2)
        if dst.startswith(("struct ", "union ", "enum ")):
            continue  # `(struct X)` is not a cast
        if dst == "void":
            continue
        idx = (e["line"] or 0) - 1
        if not (0 <= idx < len(lines)):
            continue
        line = lines[idx]
        if not ctx.fresh("cast-conv", (idx, e["msg"], line)):
            continue
        # mwcc refuses a *direct* float<->pointer cast ("illegal explicit
        # conversion"), so those go through a 32-bit integer, which it accepts.
        bridge = ((canon(src) in ("float", "double") and "*" in dst) or
                  ("*" in src and canon(dst) in ("float", "double")))
        if bridge and f"({dst})(u32)" in line:
            continue
        if line.count("(") > 40:
            continue  # already mangled by earlier casts; a deeper nest cannot help
        new = None
        span = rhs_span(line)
        if span is not None:
            s0, e0 = span
            head = line[:s0].rstrip()
            tail = line[e0:]
            if bridge:
                new = line[:s0] + f"({dst})(u32) (" + line[s0:e0] + ")" + tail
            elif not head.endswith(f"({dst})"):
                new = line[:s0] + f"({dst}) (" + line[s0:e0] + ")" + tail
        if new is None:
            caret = e["caret"]
            if caret is not None and 0 <= caret < len(line) and not in_span(caret, type_arg_span(line)):
                tok = re.match(r"\s*([A-Za-z_]\w*)", line[caret:])
                if not (tok and tok.group(1) in TYPE_WORDS):
                    new = add_cast(line, caret, dst)
        if new is None:
            # the diagnostic names both types; the operand that already has the
            # source type is the one to convert
            for m in re.finditer(r"\b([A-Za-z_]\w*)\b", line):
                name = m.group(1)
                if name in TYPE_WORDS:
                    continue
                t = _decl_type(lines, name)
                if t and same_type(t, src):
                    span = operand_span(line, m.start())
                    if span:
                        s0, _ = span
                        new = line[:s0] + f"({dst}) " + line[s0:]
                        break
        if new is None or new == line:
            continue
        if new.count("(") != new.count(")"):
            continue  # a broken edit is worse than no edit
        lines[idx] = new
        ctx.hit("cast-conv", f"{src}->{dst} @{e['line']}")
        changed = True
    return changed


def rule_illegal_operand(lines: list[str], errors: list[dict], ctx: Ctx) -> bool:
    """`illegal operand` -- a pointer and an int meet in one expression.

    Two shapes dominate: an unprototyped callee returns `M2C_UNK`, so
    `if (fn_x() != ptr)` compares int with pointer; and m2c compares a `(u32)`
    address with a pointer-typed local (`(void *)(arg0 + 0xC) != sp18`).  Both
    sides of such an expression are 32 bits in registers, so widening every
    pointer-typed operand in the line to `u32` makes the comparison legal
    without changing the compare instruction.  The edit is per-operand and
    paren-balanced, which is what the first, whole-subexpression version of this
    rule got wrong: it split `if ((u32)(a + b) != c)` at the wrong paren and
    emitted an unbalanced line.
    """
    changed = False
    for e in errors:
        if classify(e["msg"]) != "illegal-operand":
            continue
        idx = (e["line"] or 0) - 1
        if not (0 <= idx < len(lines)):
            continue
        line = lines[idx]
        if DECL_RE.match(line):
            continue
        if not ctx.fresh("illegal-operand", (idx, e["msg"], line)):
            continue
        new = line
        did = 0
        for m in list(re.finditer(r"\b([A-Za-z_]\w*)\b", new)):
            name = m.group(1)
            if name in TYPE_WORDS or name in KEYWORDS:
                continue
            t = _decl_type(lines, name)
            if not t or "*" not in t:
                continue
            if new[:m.start()].rstrip().endswith("(u32)"):
                continue
            span = operand_span(new, m.start())
            if span is None:
                continue
            s0, e0 = span
            if new[:s0].rstrip().endswith(("(u32)", "(u32) ")):
                continue
            new = new[:s0] + "(u32) " + new[s0:]
            did += 1
            if did >= 4:
                break
            break  # re-scan from the top: the line moved
        if did and new != line and new.count("(") == new.count(")"):
            lines[idx] = new
            ctx.hit("illegal-operand", f"u32 widen @{e['line']}")
            changed = True
            continue
        if "(void *)" in line and re.search(r"\(void \*\)\s*\([^()]*[+\-]", line):
            sig = sig_index(lines, idx)
            if sig is not None:
                new = re.sub(r"\bvoid \*(\s*\*?\s*)(\w+)", r"u8 *\1\2", lines[sig])
                if new != lines[sig]:
                    lines[sig] = new
                    ctx.hit("void-arith-param", "signature -> u8 *")
                    changed = True
                    continue
        # a call compared against a pointer: give the call the pointer's type
        call = None
        for m in re.finditer(r"\b([A-Za-z_]\w*)\s*\(", line):
            if m.group(1) not in KEYWORDS:
                call = m
                break
        if not call:
            continue
        pty = None
        for m in re.finditer(r"\b([A-Za-z_]\w*)\b", line):
            t = _decl_type(lines, m.group(1))
            if t and "*" in t and m.start() != call.start(1):
                pty = t.strip()
                break
        span = operand_span(line, call.start(1))
        if span is None:
            continue
        s0, _ = span
        dst = pty or "void *"
        if line[:s0].rstrip().endswith(f"({dst})") or not line[:s0].strip():
            continue
        cand = line[:s0] + f"({dst}) " + line[s0:]
        if cand.count("(") != cand.count(")"):
            continue
        lines[idx] = cand
        ctx.hit("illegal-operand", f"cast call -> {dst}")
        changed = True
    return changed


def rule_deref_void(lines: list[str], ctx: Ctx) -> bool:
    """`*(void *)0x800000xx` -- a word load m2c typed as a void dereference.

    CodeWarrior refuses to dereference `void *` ("illegal operand"/"illegal
    type").  The lift means a 32-bit load of a pointer-sized location, so the
    pointee becomes `void **`; the instruction is identical.
    """
    changed = False
    for i, line in enumerate(lines):
        if "*(void" not in line:
            continue
        new = line.replace("*(void *)", "*(void **)").replace("*(void **)", "*(void **)")
        new = re.sub(r"\*\(void\)", "*(u32)", new)
        if new != line:
            lines[i] = new
            changed = True
    if changed:
        ctx.hit("deref-void", "*(void*) -> *(void**)")
    return changed


DEREF_AT = r"\*\s*\(\s*%s\s*[+\-]"


def deref_to_field(line: str, name: str) -> str:
    """`*(sym + off)` -> `M2C_FIELD(sym + off, M2C_UNK *, 0)`.

    With the symbol declared as a byte array the sum is a byte address, but the
    pointee type would be `u8`, so a pointer store through it is truncated.
    Naming the width m2c actually addresses (a word) keeps the store a store.
    """
    pat = re.compile(r"\*\s*\(\s*" + re.escape(name) + r"\b")
    while True:
        m = pat.search(line)
        if not m:
            return line
        open_idx = line.index("(", m.start())
        close = matching_paren(line, open_idx)
        if close < 0:
            return line
        inner = line[open_idx + 1:close - 1]
        cand = line[:m.start()] + f"M2C_FIELD({inner}, M2C_UNK *, 0)" + line[close:]
        if cand.count("(") != cand.count(")"):
            return line
        line = cand


DEREF_SCALAR = re.compile(r"(?<![\w\)\]])\*\s*([A-Za-z_]\w*)\b(?!\s*\(\s*(?:\w+\s*,|\s*\)))")


def deref_scalar(line: str) -> str | None:
    """`*x` where x is a scalar -> `M2C_FIELD(x, M2C_UNK *, 0)`.

    m2c writes a dereference for a value it knows is an address but typed as an
    int (`*temp_r3_2`, `*lbl_80385DD0`).  The field macro is the same access with
    the width spelled out, which is what the compiler needs to see.
    """
    m = DEREF_SCALAR.search(line)
    if not m:
        return None
    name = m.group(1)
    if name in TYPE_WORDS:
        return None
    rest = line[m.end():].lstrip()
    if rest.startswith("("):
        # `(*ptr)(args)` is an indirect call: a field load would not be callable
        return line[:m.start()] + f"((M2C_UNK (*)()) {name})" + line[m.end():]
    return line[:m.start()] + f"M2C_FIELD({name}, M2C_UNK *, 0)" + line[m.end():]


def rule_ptr_base(lines: list[str], errors: list[dict], ctx: Ctx) -> bool:
    """`pointer/array required` -- m2c writes `sym + off` for a data symbol.

    m2c emits `*(lbl_8_bss_24 + (i * 4))` when a word in .bss is indexed, but
    declares the symbol as a scalar, so C says an int is not an array.  Declaring
    the symbol as a byte array makes the arithmetic decay exactly the way m2c
    meant it, and the deref is rewritten as the word access it is.
    """
    changed = False
    first_func = func_start(lines)
    for e in errors:
        if classify(e["msg"]) != "ptr-base":
            continue
        idx = (e["line"] or 0) - 1
        if not (0 <= idx < len(lines)):
            continue
        line = lines[idx]
        cand = None
        local = None
        for m in re.finditer(r"\b([A-Za-z_]\w*)\s*\+", line):
            name = m.group(1)
            d = find_decl(lines, name)
            if d is None:
                continue
            dm = DECL_RE.match(lines[d])
            if not dm or "*" in dm.group("ty") or dm.group("arr"):
                continue
            if d >= first_func:
                # A local, not a data symbol.  An `extern u8 x[]` inside a body is
                # not assignable (`x = 0` -> "not an lvalue") and not comparable,
                # so array-declaring a local turned one pointer/array error into a
                # cascade that no later rule could climb out of.  Keep the local
                # as an integer and rewrite only the dereference.
                local = (name, line)
                break
            cand = (name, d, dm)
            break
        if local is not None:
            name, line = local
            if ctx.fresh("ptr-base-local", name):
                new = deref_to_field(line, name)
                if new == line:
                    new = deref_scalar(line) or line
                if new != line and new.count("(") == new.count(")"):
                    lines[idx] = new
                    ctx.hit("ptr-base-local", f"field-access {name}")
                    changed = True
                    continue
        if cand is not None:
            name, d, dm = cand
            if not ctx.fresh("ptr-base", name):
                continue
            pre = dm.group("pre") or ""
            lines[d] = f"{pre}extern u8 {name}[];"
            lines[idx] = deref_to_field(line, name)
            ctx.hit("ptr-base", f"array-declare {name}")
            changed = True
            continue
        # no scalar base to retype: the value itself is an int used as an address
        if DECL_RE.match(line) or is_func_line(line):
            continue
        if ctx.fresh("ptr-base-cast", (idx, e["msg"], line)):
            if deref_scalar(line) is not None:
                lines[idx] = deref_scalar(line)
                ctx.hit("ptr-base-deref", "scalar deref -> M2C_FIELD")
                changed = True
                continue
            # a bare `*(a + b)` where neither side is a declared symbol
            m = re.search(r"\*\s*\(\s*([^()]+?)\s*([+\-])", line)
            if m:
                span = operand_span(line, m.start(1))
                if span:
                    s0, e0 = span
                    lines[idx] = line[:s0] + f"(u8 *) (" + line[s0:e0] + ")" + line[e0:]
                    ctx.hit("ptr-base-cast", "cast base to u8*")
                    changed = True
    return changed


def rule_void_arith(lines: list[str], errors: list[dict], ctx: Ctx) -> bool:
    """`illegal type` -- CodeWarrior refuses arithmetic on `void *`.

    m2c uses `void *` for any pointer whose pointee it does not know, then adds a
    byte offset to it.  Widening that operand to `u8 *` is exactly the byte
    arithmetic the lift already expressed; only the declaration changes.  The
    operand is often a *parameter* (`arg0 + 0x330`), so the declaration -- not
    the expression -- is what has to move.
    """
    changed = False
    for e in errors:
        if classify(e["msg"]) != "void-arith":
            continue
        idx = (e["line"] or 0) - 1
        if not (0 <= idx < len(lines)):
            continue
        line = lines[idx]
        if not ctx.fresh("void-arith", (idx, e["msg"], line)):
            continue
        new = line.replace("void **", "u8 **").replace("void *", "u8 *")
        if new != line:
            lines[idx] = new
            ctx.hit("void-arith", f"void*->u8* @{e['line']}")
            changed = True
        # arithmetic on a `void *` variable/parameter: retype its declaration
        for m in re.finditer(r"\b([A-Za-z_]\w*)\s*(?:\+=|-=|[+\-](?![\-=]))", line):
            name = m.group(1)
            d = find_decl(lines, name)
            if d is None:
                continue
            dm = DECL_RE.match(lines[d])
            if dm and dm.group("ty").strip() in ("void *", "void  *"):
                lines[d] = lines[d].replace("void *", "u8 *")
                ctx.hit("void-arith-decl", f"{name} -> u8 *")
                changed = True
                break
        done_here = False
        sig = sig_index(lines, idx)
        for m in re.finditer(r"\b([A-Za-z_]\w*)\s*(?:\+=|-=|[+\-](?![\-=]))", line):
            name = m.group(1)
            if sig is None:
                break
            if re.search(rf"\bvoid \*\s*{re.escape(name)}\b", lines[sig]):
                lines[sig] = re.sub(rf"\bvoid \*\s*({re.escape(name)})\b",
                                    r"u8 *\1", lines[sig])
                ctx.hit("void-arith-param", f"param {name} -> u8 *")
                changed = True
                done_here = True
                break
        if not done_here:
            if sig is not None:
                for m in re.finditer(r"\b([A-Za-z_]\w*)\s*(?:\+=|-=|[+\-](?![\-=]))", line):
                    name = m.group(1)
                    if re.search(rf"\bvoid \*\s*{re.escape(name)}\b", lines[sig]):
                        lines[sig] = re.sub(rf"\bvoid \*\s*({re.escape(name)})\b",
                                            r"u8 *\1", lines[sig])
                        ctx.hit("void-arith-param", f"param {name} -> u8 *")
                        changed = True
                        break
    return changed


def rule_overload(lines: list[str], errors: list[dict], ctx: Ctx) -> bool:
    """`illegal name overloading` -- two declarations of one name, different types."""
    changed = False
    seen: dict[str, int] = {}
    out = []
    for line in lines:
        m = DECL_RE.match(line)
        if m and m.group("ext"):
            name = m.group("name")
            if name in seen:
                ctx.hit("overload", f"drop duplicate {name}")
                changed = True
                continue
            seen[name] = 1
        out.append(line)
    if changed:
        lines[:] = out
    return changed


def rule_nonfunction(lines: list[str], errors: list[dict], ctx: Ctx) -> bool:
    """`call of non-function` -- a data symbol is being called; declare it a function.

    The dominant shape in the `.cp` corpus is not a call at all: `M2C_STRUCT_COPY`
    expands to `memcpy` (include/m2c_macros.h) and no lift includes string.h, so
    every struct copy is "call of non-function".  One prototype at the top fixes
    all of them, and memcpy's arguments are already (dst, src, n).
    """
    changed = False
    if any("M2C_STRUCT_COPY" in l for l in lines) and \
            not any(re.search(r"\bmemcpy\s*\(", l) and ";" in l and "M2C_STRUCT_COPY" not in l
                    for l in lines):
        if ctx.fresh("memcpy-proto", "memcpy"):
            lines.insert(prologue_end(lines),
                         "extern void *memcpy(void *, const void *, unsigned long);")
            ctx.hit("memcpy-proto", "declare memcpy for M2C_STRUCT_COPY")
            changed = True
    for e in errors:
        if classify(e["msg"]) != "nonfunction":
            continue
        idx = (e["line"] or 0) - 1
        if not (0 <= idx < len(lines)):
            continue
        for m in re.finditer(r"\b([A-Za-z_]\w*)\s*\(", lines[idx]):
            name = m.group(1)
            d = find_decl(lines, name)
            if d is None:
                continue
            dm = DECL_RE.match(lines[d])
            if not dm or not dm.group("ext"):
                continue
            lines[d] = f"extern M2C_UNK {name}();"
            ctx.hit("nonfunction", f"{name} -> function")
            changed = True
            break
    return changed


def rule_illegal_funcdef(lines: list[str], errors: list[dict], ctx: Ctx) -> bool:
    """`illegal function definition` -- a nested or repeated definition m2c emits."""
    changed = False
    for e in errors:
        if classify(e["msg"]) != "illegal-funcdef":
            continue
        ctx.hit("illegal-funcdef", f"line {e['line']}")
    return changed


def rule_decl_syntax(lines: list[str], errors: list[dict], ctx: Ctx) -> bool:
    """`declaration syntax error` -- an unknown type name in a declaration.

    The lifted extern points at a type the corpus does not define (`M2C_UNK` in
    an older lift, a bare `struct X`).  Rewriting it as `M2C_UNK` keeps the
    symbol and makes the declaration parse.
    """
    known = {"u8", "u16", "u32", "u64", "s8", "s16", "s32", "s64", "f32", "f64",
             "void", "char", "int", "unsigned", "short", "long", "float", "double",
             "M2C_UNK", "M2C_UNK8", "M2C_UNK16", "M2C_UNK32", "M2C_UNK64", "BOOL",
             "uint", "undefined", "undefined1", "undefined2", "undefined4"}
    changed = False
    for e in errors:
        if classify(e["msg"]) != "decl-syntax":
            continue
        idx = (e["line"] or 0) - 1
        if not (0 <= idx < len(lines)):
            continue
        line = lines[idx]
        m = re.match(r"^(\s*)(?:__declspec\([^)]*\)\s*)?(?:extern\s+)?"
                     r"([A-Za-z_]\w*)\s+([A-Za-z_]\w*)\s*;\s*$", line)
        if not m:
            continue
        ty, name = m.group(2), m.group(3)
        if ty in known or ty == name or not ctx.fresh("decl-syntax", (idx, ty)):
            continue
        lines[idx] = f"{m.group(1)}extern M2C_UNK {name};"
        ctx.hit("decl-syntax", f"{ty} -> M2C_UNK")
        changed = True
    return changed


PROLOGUE = [
    ("hoist-include", lambda L, E, C: rule_hoist_include(L, C)),
    ("m2c-unset", lambda L, E, C: rule_m2c_unset(L, C)),
    ("at-symbol", lambda L, E, C: rule_at_symbol(L, C)),
    ("deref-void", lambda L, E, C: rule_deref_void(L, C)),
    ("macro-decl", lambda L, E, C: rule_macro_decl(L, C)),
    ("dollar-symbol", lambda L, E, C: rule_dollar_symbol(L, C)),
]

RULES = PROLOGUE + [
    ("unproto", rule_unproto),
    ("undef-ident", rule_undef_ident),
    ("cast-conv", rule_cast),
    ("illegal-operand", rule_illegal_operand),
    ("ptr-base", rule_ptr_base),
    ("void-arith", rule_void_arith),
    ("nonfunction", rule_nonfunction),
    ("overload", rule_overload),
    ("decl-syntax", rule_decl_syntax),
]


# ---------------------------------------------------------------------------
# driver
# ---------------------------------------------------------------------------

def repair(text: str, work: Path, compiler: str, flags: list[str],
           max_rounds: int = 16) -> tuple[bool, str, Ctx, str]:
    """Compile-and-patch loop.  Returns (compiles, text, rule counters, last log)."""
    ctx = Ctx(cpp=work.suffix.lower() in (".cp", ".cpp", ".cc"))
    lines = text.splitlines()
    # prologue rules run once, before any compile: they are pure syntax fixes
    for name, fn in PROLOGUE:
        fn(lines, [], ctx)
    obj = work.with_suffix(".o")
    ok = False
    log = ""
    for _round in range(max_rounds):
        work.write_text("\n".join(lines) + "\n")
        ok, log = M.build(work, obj, compiler, flags + MAXERRORS)
        if ok:
            return True, "\n".join(lines) + "\n", ctx, log
        errors = parse_errors(log)
        if not errors:
            return False, "\n".join(lines) + "\n", ctx, log
        before = "\n".join(lines)
        for _name, fn in RULES[len(PROLOGUE):]:
            try:
                fn(lines, errors, ctx)
            except Exception as exc:  # a rule must never kill the run
                ctx.hit("rule-error", f"{_name}: {exc}")
        if "\n".join(lines) == before:
            return False, "\n".join(lines) + "\n", ctx, log
    return False, "\n".join(lines) + "\n", ctx, log


def one(src: Path, outdir: Path, compiler: str, flags: list[str]) -> dict:
    rel = src.name
    dst = outdir / rel
    dst.parent.mkdir(parents=True, exist_ok=True)
    text = src.read_text(encoding="utf-8", errors="replace")
    t0 = time.time()
    ok, new, ctx, log = repair(text, dst, compiler, flags)
    if ok:
        dst.write_text(new)
    else:
        # keep the best-effort text: a later rule may close it, and a failure
        # that ships no artifact cannot be re-measured.
        dst.write_text(new)
    return {"name": rel, "ok": ok, "hits": dict(ctx.hits), "notes": ctx.notes,
            "rounds": len(ctx.notes), "secs": time.time() - t0,
            "err": "" if ok else (classify(parse_errors(log)[0]["msg"])
                                  if parse_errors(log) else "unparsed")}


def survey(jobs: list[Path], out: Path, args) -> int:
    """Compile-only pass: how many bodies compile, and what stops the rest."""
    counts: collections.Counter = collections.Counter()
    fails: list[tuple[str, str]] = []
    okn = 0
    t0 = time.time()

    def probe(src: Path) -> tuple[bool, str]:
        out.mkdir(parents=True, exist_ok=True)
        obj = out / (src.stem + ".o")
        ok, log = M.build(src, obj, args.compiler, (args.flag or ["-O4,p"]) + MAXERRORS)
        return ok, log

    with ThreadPoolExecutor(max_workers=args.jobs) as ex:
        for src, (ok, log) in zip(jobs, ex.map(probe, jobs)):
            if ok:
                okn += 1
                continue
            errs = parse_errors(log)
            k = classify(errs[0]["msg"]) if errs else "unparsed"
            counts[k] += 1
            fails.append((src.name, k))
    n = len(jobs)
    print(f"survey: {okn}/{n} compile ({100.0*okn/n:.1f}%) in {time.time()-t0:.0f}s")
    for k, v in counts.most_common():
        print(f"  {k:18s} {v:6d}")
    if args.db:
        con = sqlite3.connect(args.db)
        con.execute("create table if not exists lift_survey ("
                    "ts real, source text, total int, compiled int, classes text)")
        con.execute("insert into lift_survey values (?,?,?,?,?)",
                    (time.time(), str(out), n, okn, str(dict(counts))))
        con.execute("create table if not exists lift_survey_fail ("
                    "ts real, source text, name text, cls text)")
        con.executemany("insert into lift_survey_fail values (?,?,?,?)",
                        [(time.time(), str(out), nm, c) for nm, c in fails])
        con.commit()
        con.close()
    return 0


def rank(jobs: list[Path], args) -> int:
    """Rank the residual failures by the *diagnostic text*, not by class.

    `--survey` answers "how many compile"; this answers "what is the next rule".
    It compiles the best-effort text the repair pass already shipped (which is
    what a re-run starts from) and prints, for every residual error, the
    normalised message and the source line it points at, so a rule can be
    designed against the dominant shape instead of the loudest one.
    """
    first: collections.Counter = collections.Counter()
    anyc: collections.Counter = collections.Counter()
    buckets: dict[str, collections.Counter] = collections.defaultdict(collections.Counter)

    def norm(m: str) -> str:
        m = re.sub(r"'[^']*'", "'X'", m)
        m = re.sub(r"\b0[xX][0-9A-Fa-f]+\b", "N", m)
        m = re.sub(r"\b\d+\b", "N", m)
        return m[:110]

    out = Path(args.out)

    def probe(src: Path) -> tuple[bool, list[dict]]:
        obj = out / (src.stem + ".o")
        obj.parent.mkdir(parents=True, exist_ok=True)
        ok, log = M.build(src, obj, args.compiler,
                          (args.flag or ["-O4,p"]) + ["-maxerrors", "12"])
        return ok, parse_errors(log)

    okn = 0
    with ThreadPoolExecutor(args.jobs) as ex:
        for ok, errs in ex.map(probe, jobs):
            if ok:
                okn += 1
                continue
            if errs:
                first[norm(errs[0]["msg"])] += 1
            for e in errs:
                k = norm(e["msg"]).split(" from")[0].split(" '")[0][:50]
                anyc[k] += 1
                buckets[k][e["code"].strip()[:105]] += 1
    print(f"rank: {okn}/{len(jobs)} compile, {len(jobs)-okn} residual")
    print("--- first error")
    for k, v in first.most_common(25):
        print(f"{v:5d}  {k}")
    print("--- any occurrence")
    for k, v in anyc.most_common(25):
        print(f"{v:5d}  {k}")
    for k, _ in anyc.most_common(8):
        print(f"===== {k}")
        for line, v in buckets[k].most_common(8):
            print(f"{v:5d} | {line}")
    if args.db:
        con = sqlite3.connect(args.db)
        con.execute("create table if not exists lift_rank ("
                    "ts real, source text, total int, compiled int, first text, any text)")
        con.execute("insert into lift_rank values (?,?,?,?,?,?)",
                    (time.time(), str(args.out), len(jobs), okn,
                     str(dict(first)), str(dict(anyc))))
        con.execute("create table if not exists lift_rank_line ("
                    "ts real, cls text, line text, n int)")
        ts = time.time()
        con.executemany("insert into lift_rank_line values (?,?,?,?)",
                        [(ts, k, ln, v) for k, cc in buckets.items() for ln, v in cc.items()])
        con.commit()
        con.close()
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", default="")
    ap.add_argument("--src", default="")
    ap.add_argument("--dir", default="")
    ap.add_argument("--out", required=True)
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flag", action="append", default=[])
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--rounds", type=int, default=16)
    ap.add_argument("--db", default="")
    ap.add_argument("--quiet", action="store_true")
    ap.add_argument("--survey", action="store_true",
                    help="compile only; no repair. Records the diagnostic class of every "
                         "failure, which is how the rule list is ranked.")
    ap.add_argument("--rank", action="store_true",
                    help="rank residual failures by normalised diagnostic text and the "
                         "line it points at; run it on a repaired output directory.")
    args = ap.parse_args(argv)
    flags = args.flag or ["-O4,p"]
    out = Path(args.out)

    jobs: list[Path] = []
    if args.src:
        jobs = [Path(args.src)]
    if args.unit:
        module, _, stem = args.unit.rpartition(":")
        for ext in (".c", ".cp"):
            cand = ROOT / "build" / "scratch" / "lift" / f"{module}__{stem}{ext}"
            if cand.is_file():
                jobs.append(cand)
    if args.dir:
        jobs += sorted(p for p in Path(args.dir).iterdir()
                       if p.suffix in (".c", ".cp"))
    if not jobs:
        raise SystemExit("need --unit, --src or --dir")

    if args.survey:
        return survey(jobs, out, args)
    if args.rank:
        return rank(jobs, args)

    t0 = time.time()
    results = []
    if args.jobs <= 1:
        for src in jobs:
            results.append(one(src, out, args.compiler, flags))
    else:
        with ThreadPoolExecutor(args.jobs) as ex:
            futs = [ex.submit(one, s, out, args.compiler, flags) for s in jobs]
            for f in futs:
                results.append(f.result())

    okn = sum(1 for r in results if r["ok"])
    hits: collections.Counter = collections.Counter()
    for r in results:
        hits.update(r["hits"])
    if not args.quiet:
        for r in results:
            if r["ok"]:
                print(f"{r['name']}  COMPILES")
            else:
                print(f"{r['name']}  FAIL  {r['err']}")
    print(f"\ncompiled {okn}/{len(results)} ({100.0*okn/len(results):.1f}%) "
          f"in {time.time()-t0:.1f}s")
    for k, v in hits.most_common():
        print(f"  {k:18s} {v:6d}")

    if args.db:
        con = sqlite3.connect(args.db)
        con.execute("create table if not exists scaffold_repair ("
                    "name text primary key, ok int, hits text, err text, ts real)")
        con.executemany(
            "insert or replace into scaffold_repair values (?,?,?,?,?)",
            [(r["name"], int(r["ok"]), str(r["hits"]), r["err"], time.time())
             for r in results])
        con.commit()
        con.close()
    return 0 if okn == len(results) else 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
