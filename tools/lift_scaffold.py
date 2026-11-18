#!/usr/bin/env python3
"""Make an m2c lift compile: repair the diagnostics mwcc leaves behind, mechanically.

An m2c lift of a medium function almost never compiles as-is, and a unit that
does not compile is invisible to every scoring lane: nothing downstream can
measure it.  This tool closes that gap with a table of *rules*, one per
diagnostic class, applied to the smallest edit that makes the compiler accept
the line.  It is a rule engine, not a patch set: each rule is written against
the diagnostic text (plus, where it matters, the caret the compiler prints), so
it covers every instance of that class in the corpus.

Measured on the whole `build/scratch/lift` corpus, wave w_cpp, `GC/1.3 -O4,p`,
`-Cpp_exceptions` on for `.cp` and off for `.c` (the project default):

    corpus  before                 after
    .c      13,831 / 14,825  93.3%  14,343 / 14,825  96.7%
    .cp      1,521 /  2,380  63.9%   2,038 /  2,380  85.6%

The `.cp` half is entirely `main`-module (`2380/2380` files are `main__*`; every
`m4`/`m8`/`m9` lift in this corpus is a `.c`), so what the C++ rules buy is the
main-image virtual-dispatch/allocator bodies, not the REL game code.

The rules, ranked by the number of files they touch in a `.cp` run (`files_ok`
is how many of those files ended up compiling):

    rule                 hits  files  files_ok  diagnostic it answers
    -------------------  ----  -----  --------  ---------------------------------
    undef-ident         11252   1564      1297  undefined identifier 'x'
    unproto              7154   1617      1379  function call does not match
    cast-conv            4710   1246      1041  illegal implicit/explicit conversion
    ptr-base-deref       1340    406       358  pointer/array required (scalar deref)
    m2c-unset            1175   1175      1006  M2C_ERROR(/* unset register */)
    void-arith-decl       677    198       158  illegal type (void* arithmetic)
    ptr-base-wrap         601    194       161  pointer/array required (word at address)
    hoist-include         400    400       396  declaration syntax error above the include
    illegal-operand       386    123        71  illegal operand (pointer vs int)
    void-arith-param      307    176       151  illegal type on a parameter
    void-arith            245     76        53  illegal type, in-line void*
    illegal-operand-addr  203     18         9  illegal operand on `&local`
    cast-bridge           202     82        16  float<->pointer cast needs a u32 bridge
    ptr-base-local        144    104        85  pointer/array required on a local
    ptr-base               69     50        42  pointer/array required on a symbol
    overload               42     18        11  illegal name overloading (duplicate extern)
    deref-void             40     40        32  illegal operand on `*(void *)0x..`
    illegal-operand-load   23     11         9  int arithmetic on a `*(void **)` load
    void-cast              16     16        16  `= (void)(x)` value-discarding cast
    at-symbol               9      9         8  `@69_80262AE0` is not an identifier
    voidptr-store           6      6         4  `*(void **)0x.. = int`
    dollar-symbol           4      4         2  `name$162_8021C5A8` is not an identifier

The `.c` half is touched by the same rules with different weights: cast-conv
9,606 hits / 2,793 files, m2c-unset 6,169 / 6,169, undef-ident 6,495 / 1,725.

Three lessons are encoded as structure, not as patches:

  * **one line numbering per round.**  Inserting a declaration shifts every line
    after it, and the diagnostics were parsed against the pre-insert numbering, so
    a cast rule running later in the same round edited a line N above the one it
    was told about (`(unsigned int *) var_r4_2 = 1;` on an innocent assignment).
    Declaration inserts are deferred to the end of the round; this alone took
    `.cp` from 77.1 % to 82.4 %.
  * **`*` is ambiguous.**  `a * M2C_FIELD(..)` and `*M2C_FIELD(..)` read the same
    to a regex; treating the first as a dereference rewrote the macro into an
    indirect call.  `is_binary_op` resolves it by looking left, and treats a
    `)` that closes a *cast* as an operator (not an operand), which is what made
    `(s32) * M2C_ERROR(..)` look like multiplication.
  * **a placeholder has a position.**  m2c's unset-register marker is a number in
    `x = M2C_ERROR(..)` and an address in `M2C_FIELD(M2C_ERROR(..), ..)`.  One
    substitution cannot serve both: a null byte pointer in an arithmetic position
    is an "illegal operand", a null integer in a dereference position is a
    "pointer/array required".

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
    python3 tools/lift_scaffold.py --dir /var/tmp/w/fixed --rank --out /var/tmp/w/rank
    python3 tools/lift_scaffold.py --dir /var/tmp/w/fixed --score --out /var/tmp/w/s --manifest /var/tmp/w/s/manifest.json

`--rank` is the rule-design loop: it compiles the repaired text and prints the
normalised diagnostic *text* (and the line it points at) for every residual
failure, so the next rule is written against the dominant shape rather than the
loudest class.  `--score` is the delivery step: it rebuilds each body the way the
installer will -- `-Cpp_exceptions` follows the retail object's `.extab`, because
a `.cp` compiled with exceptions on but no `.extab` in retail fails the *section*
comparison and is reported as a relocation problem -- scores it, and writes the
manifest of the units that came out byte-exact.

`--survey` compiles without repairing and records the diagnostic class of every
failure, which is how the table above is ranked; run it before adding a rule and
after, so each rule is paid for by a number.
"""
from __future__ import annotations

import argparse
import collections
import json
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


def caret_in_line(e: dict, line: str) -> int | None:
    """The diagnostic's caret column, mapped into the FULL source line.

    `parse_errors` reads the caret out of the `#   N: <source>` block, but mwcc WRAPS a
    long source line: the printed block is a *fragment* (`, 0), f32 (*)(void *, ...`),
    and the caret index is relative to that fragment.  Using it as a column of the full
    line points at the wrong subexpression, or past its end, and the cast rule then
    silently did nothing - which is exactly why m4:fn_8_16BE0 and 13 other units sat
    "uncompilable" on `illegal implicit conversion from 'int' to 'void *'` with a rule
    that already handles that diagnostic.

    Returns None when the fragment cannot be located: a wrong column is worse than no
    column, and every caller treats None as "use the structural path instead".
    """
    caret = e.get("caret")
    if caret is None:
        return None
    frag = e.get("code") or ""
    stripped = frag.strip()
    if not stripped:
        return None
    at = line.find(stripped)
    if at < 0:
        # mwcc may break the line at a different point than the file's own text (tabs
        # expanded), in which case there is no honest mapping.
        return None
    lead = len(frag) - len(frag.lstrip())
    cols = at + caret - lead
    return cols if 0 <= cols < len(line) else None


def classify(msg: str) -> str:
    if msg.startswith("undefined identifier"):
        return "undef-ident"
    if msg.startswith("illegal implicit conversion"):
        return "cast-conv"
    # mwcc spells the same diagnostic two ways: "illegal implicit conversion from 'A' to
    # 'B'" and "cannot convert 'A' to 'B'".  Only the first was classified, so every
    # instance of the second was `other` and no rule answered it - seven of `w_relift`'s
    # 231 units sat uncompilable on a diagnostic the engine already had a rule for.
    if msg.startswith("cannot convert"):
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


CONV_TYPES = re.compile(r"(?:conversion from|cannot convert)\s+'([^']*)'\s*to\s*'([^']*)'")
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


def insert_position(lines: list[str], idx: int) -> int:
    """Where `insert_decl` would put a declaration for the function owning idx."""
    start, _ = scope_of(lines, idx)
    pos = start
    while pos < len(lines) and (DECL_RE.match(lines[pos]) or not lines[pos].strip()):
        pos += 1
    return pos


def insert_decl(lines: list[str], idx: int, decl: str) -> None:
    """Insert `decl` at the top of the function body that owns line idx."""
    lines.insert(insert_position(lines, idx), f"    {decl}")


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


def find_decl(lines: list[str], name: str, idx: int = -1) -> int | None:
    """Index of the declaration of `name`, preferring the innermost scope.

    A file can have twenty functions that each declare `var_r4` -- one as
    `void *`, one as `u8 *`, one as `s32`.  Returning the first declaration in
    the file made every rule that retypes an operand act on (or skip) the wrong
    function's variable: `var_r4 += 0x14` stayed an "illegal type" because the
    `u8 *var_r4` in function 1 shadowed the `void *var_r4` in function 4.
    """
    if idx >= 0:
        start, end = scope_of(lines, idx)
        for i in range(start, min(end + 1, len(lines))):
            m = DECL_RE.match(lines[i])
            if m and m.group("name") == name:
                return i
    for i, line in enumerate(lines):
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


def field_arg_spans(line: str) -> list[tuple[int, int]]:
    """Spans of M2C_FIELD's expression and type arguments.

    The macro is `(*(type *)((s8 *)(expr) + off))`: it already casts the
    expression to a byte pointer, so a cast inserted there is at best redundant
    and at worst illegal (`(s8 *)((int) arg0)` is an int-to-pointer conversion --
    "illegal explicit conversion").  The offset argument stays castable.
    """
    out = []
    for m in re.finditer(r"\bM2C_FIELD\s*\(", line):
        i = m.end()
        depth, commas = 1, []
        while i < len(line):
            c = line[i]
            if c == "(":
                depth += 1
            elif c == ")":
                depth -= 1
                if depth == 0:
                    if len(commas) >= 2:
                        out.append((m.end(), commas[0]))
                        out.append((commas[0] + 1, commas[1]))
                    break
            elif c == "," and depth == 1:
                commas.append(i)
            i += 1
    return out


def in_field_arg(pos: int, line: str) -> bool:
    return any(a <= pos < b for a, b in field_arg_spans(line))


def is_assign_target(line: str, e: int) -> bool:
    """True when the operand ending at `e` is the thing being assigned to.

    A caret-driven cast that lands on the left-hand side turns
    `var_r4 = &WaitingQueue;` into `(u32) var_r4 = &WaitingQueue;`, which is not
    an lvalue -- one edit, two new errors, and no rule can climb back out.  The
    compiler asks for a conversion *to* the type of the left side; the value to
    convert is always on the right.
    """
    rest = line[e:].lstrip()
    if not rest:
        return False
    if rest.startswith("=") and not rest.startswith("=="):
        return True
    return rest.startswith(("+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>="))


def add_cast(line: str, pos: int, ty: str) -> str | None:
    """Insert `(ty)` before the operand at `pos`, unless it is already there."""
    span = operand_span(line, pos)
    if span is None:
        return None
    s, e = span
    # A CAST WRAPS THE WHOLE OPERAND, NOT THE NAME INSIDE IT.  `operand_span` snaps to the
    # identifier, so a diagnostic pointing at `&sp3C` produced `&(void *) sp3C` - the
    # address of a cast, which mwcc rejects on the NEXT round instead of this one, leaving
    # the body with the same error count forever (m4:fn_8_16BE0 and its block).  Extend
    # left over unary prefix operators so the cast goes outside them.
    while True:
        t = s
        while t > 0 and line[t - 1] == " ":
            t -= 1
        if t > 0 and line[t - 1] in "&*":
            s = t - 1
            continue
        break
    if is_assign_target(line, e) or in_field_arg(s, line):
        return None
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
MACROS = {"M2C_FIELD", "M2C_BITWISE", "M2C_LWL", "M2C_FIRST3BYTES", "M2C_UNALIGNED32", "M2C_F32_BITS", "M2C_BITS_F32",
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
        # Declarations to add *after* this round's rules have run.  Inserting a
        # line shifts every line after it, and the diagnostics this round were
        # parsed against the pre-insert numbering -- so a cast rule running later
        # in the same round edited a line N above the one it was told about, and
        # produced things like `(unsigned int *) var_r4_2 = 1;` on an innocent
        # assignment.  Deferring the insert keeps one numbering per round.
        self.pending: list[tuple[int, str]] = []
        # (rule, line, diagnostic) already attempted: the compiler reports the
        # same diagnostic until the *edit* is right, and re-applying the same
        # edit forever is what burned the round budget before.
        self.tried: set = set()
        # insertion order of `tried`, so restore() can undo exactly the burns after a mark
        self.burned: list = []

    def defer(self, at: int, decl: str) -> None:
        self.pending.append((at, decl))

    def flush(self, lines: list[str]) -> None:
        for at, decl in sorted(self.pending, key=lambda p: -p[0]):
            lines.insert(at, f"    {decl}")
        self.pending.clear()

    def hit(self, rule: str, note: str) -> None:
        self.hits[rule] += 1
        if len(self.notes) < 12:
            self.notes.append(note)

    def fresh(self, rule: str, key) -> bool:
        k = (rule, key)
        if k in self.tried:
            return False
        self.tried.add(k)
        self.burned.append(k)
        return True

    def mark(self) -> int:
        """How many edits have been burned so far, so a revert can un-burn them."""
        return len(self.burned)

    def restore(self, mark: int) -> None:
        """Release the burn of a round that was REVERTED.

        `repair()` reverts a round whose error count jumped, but the keys of the edits it
        made stayed in `tried` - and a key is per (line text, diagnostic).  So after a
        revert the same edit could never be tried again, and a body whose ONLY applicable
        edit had been in the reverted round deadlocked at "no rule for line N" and fell
        through to the declaration fallback.  That is what kept m4:fn_8_16BE0 and its
        block uncompilable while `rule_cast` fixed its diagnostic on a clean line.

        `tried` is a set, so the burns are not ordered; undo them by dropping every key
        added after the mark.  They are (rule, key) tuples and `tried` preserves no order,
        so the driver keeps the ordered list instead (see `burned`).
        """
        for k in reversed(self.burned[mark:]):
            self.tried.discard(k)
        del self.burned[mark:]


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


def _unset_placeholder(line: str, m: re.Match) -> str:
    """The placeholder that fits the position: an address, or a number.

    m2c's unset-register marker stands for a *value* most of the time
    (`x = M2C_ERROR(..)`, `M2C_ERROR(..) == 1.0f`), and for an *address* when it
    is dereferenced or used as an M2C_FIELD base.  A null byte pointer in an
    arithmetic or comparison position is an "illegal operand"/"type mismatch";
    a null integer in a dereference position is a "pointer/array required".
    Choosing by position is what makes one substitution satisfy both.
    """
    before = line[:m.start()].rstrip()
    if before.endswith("*") and not is_binary_op(before, len(before) - 1):
        return "((u8 *)0)"
    for macro in ("M2C_FIELD", "M2C_LWL", "M2C_FIRST3BYTES", "M2C_UNALIGNED32"):
        if before.endswith(macro + "(") or before.endswith(macro + " ("):
            return "((u8 *)0)"
    return "((s32)0)"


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
        new = UNSET_REG.sub(lambda m: _unset_placeholder(line, m), line)
        if new != line:
            lines[i] = new
            n += 1
    if n:
        ctx.hit("m2c-unset", f"{n} lines")
    return n > 0


def is_binary_op(line: str, pos: int) -> bool:
    """True when the operator at `pos` has a left operand.

    `*` is both multiplication and dereference, and the two read identically to a
    regex.  Getting this wrong is expensive: treating `temp_f8 * M2C_FIELD(...)`
    as a dereference rewrote the macro into an indirect call
    `((M2C_UNK (*)()) M2C_FIELD)(...)`, and treating `*((u8 *)0)` as
    multiplication turned the unset-register placeholder into `*((s32)0)`, which
    is a fresh "pointer/array required" on every single line that used it.
    """
    i = pos - 1
    while i >= 0 and line[i] == " ":
        i -= 1
    if i < 0:
        return False
    c = line[i]
    if c == ")":
        # `(f32) * ptr` -- the `)` closes a cast, so the `*` is a dereference
        depth = 0
        for j in range(i, -1, -1):
            if line[j] == ")":
                depth += 1
            elif line[j] == "(":
                depth -= 1
                if depth == 0:
                    inner = line[j + 1:i]
                    words = re.findall(r"[A-Za-z_]\w*", inner)
                    if words and all(w in TYPE_WORDS for w in words):
                        return False
                    break
        return True
    return c.isalnum() or c in "_]"


NULLPTR_ARITH = re.compile(r"([-+*/%])\s*\(\s*\(\s*u8\s*\*\s*\)\s*0\s*\)")


def rule_nullptr_arith(lines: list[str], ctx: Ctx) -> bool:
    """`-((u8 *)0)` -- the unset-register placeholder used as a number.

    m2c-unset makes an unset register a null *byte pointer*, which is what a
    dereference or a field base needs; where m2c instead did arithmetic on the
    value (`-x`, `a * x`), a pointer operand is illegal.  Swapping that one
    occurrence for a null integer keeps the expression a number.
    """
    n = 0
    for i, line in enumerate(lines):
        if "((u8 *)0)" not in line:
            continue
        out = line
        for m in reversed(list(NULLPTR_ARITH.finditer(out))):
            if m.group(1) in "*/%" and not is_binary_op(out, m.start(1)):
                continue
            out = out[:m.start()] + f"{m.group(1)} ((s32)0)" + out[m.end():]
        if out != line:
            lines[i] = out
            n += 1
    if n:
        ctx.hit("nullptr-arith", f"{n} lines")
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


def _decl_type(lines: list[str], name: str, idx: int = -1, strict: bool = False) -> str | None:
    """The declared type of `name`: a local/extern declaration, or a parameter.

    Parameters mattered: `arg0 * 0x14` is illegal only because `arg0` is a
    `u8 *` parameter in the signature, and a lookup that only read whole
    declaration lines never saw it -- so the rule that widens the operand to
    `u32` silently did nothing for every function argument in the corpus.

    With `idx`, the lookup is scoped to the function that contains that line:
    `var_r4` in function 3 is not the `var_r4` declared in function 1.
    """
    if idx >= 0:
        start, end = scope_of(lines, idx)
        for i in range(start, min(end + 1, len(lines))):
            m = DECL_RE.match(lines[i])
            if m and m.group("name") == name:
                return m.group("ty").strip()
        sig = sig_index(lines, idx)
        if sig is not None:
            inner = lines[sig][lines[sig].index("(") + 1:lines[sig].rindex(")")]
            for m in PARAM_RE.finditer(inner):
                if m.group(2) == name:
                    return " ".join(m.group(1).split())
        if strict:
            return None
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
        local = bool(re.fullmatch(r"(?:unk)?(?:sp|var|temp)\w*", name)
                     or name.startswith("saved_reg_"))
        idx = max(0, (e["line"] or 1) - 1)
        if _decl_type(lines, name, idx if local else -1, strict=local) is not None:
            continue
        # a local declaration belongs to one function, so the same name can be
        # missing in several of them; a file-scope extern only has to be added once
        key = (name, insert_position(lines, idx)) if local else name
        if not ctx.fresh("undef-ident", key):
            continue
        if name == "sp" or re.fullmatch(r"(?:unk)?sp\w+", name):
            # m2c refers to the stack pointer itself and to numbered stack slots
            # (`sp14`, `sp38`, `sp3C`). Both are used exclusively through
            # `M2C_FIELD(sp38, T*, off)` and `*(sp38 + off)`, which need a POINTER, so a
            # `u32 sp38;` declaration compiles one use and then fails the next: five units
            # in the switch slice stayed unmeasurable (277 uses of `sp38` in one body)
            # because the rule only knew the bare name `sp`.
            ctx.defer(insert_position(lines, idx), f"u8 *{name};")
            ctx.hit("undef-ident", f"declare stack slot {name}")
            changed = True
            continue
        if re.search(rf"\b{re.escape(name)}\s*\(", "\n".join(lines)):
            decl = f"extern M2C_UNK {name}();"
            ctx.defer(prologue_end(lines), decl)
        elif local:
            # stack slot / saved register: a local, so the codegen stays a local
            ctx.defer(insert_position(lines, idx), f"u32 {name};")
        else:
            ctx.defer(prologue_end(lines), f"extern M2C_UNK {name};")
        ctx.hit("undef-ident", f"declare {name}")
        changed = True
    return changed


CANON_ALT = {
    "float": r"(?:float|f32)", "double": r"(?:double|f64)",
    "int": r"(?:int|s32)", "unsigned int": r"(?:unsigned\s+int|unsigned|u32|uint)",
    "short": r"(?:short|s16)", "unsigned short": r"(?:unsigned\s+short|u16)",
    "char": r"(?:char|s8)", "unsigned char": r"(?:unsigned\s+char|u8)",
    "void": r"void",
}


def cast_re(ty: str) -> re.Pattern:
    """A regex for `(ty)` as it can appear in source, aliases included.

    The diagnostic prints the type the way mwcc canonicalises it (`f32` becomes
    `float`, `u32` becomes `unsigned int`); the source line still spells the
    lift's typedef.  Matching only the printed spelling never found the cast the
    compiler was complaining about.
    """
    t = canon(" ".join(ty.replace("const", "").replace("volatile", "").split()))
    star = ""
    while t.endswith("*"):
        star += r"\s*\*"
        t = t[:-1].strip()
    word = CANON_ALT.get(t, re.escape(t))
    return re.compile(r"\(\s*" + word + star + r"\s*\)")


def operand_type(line: str, pos: int, lines: list[str], idx: int = -1) -> str | None:
    """Best-effort type of the expression that starts at `pos`."""
    s = pos
    while s < len(line) and line[s] == " ":
        s += 1
    if s >= len(line):
        return None
    if line[s] == "&":
        return "pointer"
    m = re.match(r"M2C_FIELD\s*\([^,]*,\s*([A-Za-z_]\w*\s*\*)", line[s:])
    if m:
        return m.group(1).strip()
    m = re.match(r"([A-Za-z_]\w*)", line[s:])
    if m:
        t = _decl_type(lines, m.group(1), idx)
        if t:
            return t
        if m.group(1) in ("M2C_ERROR",):
            return "pointer"
    return None


def bridge_cast(line: str, src: str, dst: str, lines: list[str], idx: int = -1) -> str | None:
    """`(T *)(float_expr)` -> `(T *)(u32)(float_expr)` in place.

    mwcc refuses a *direct* float<->pointer cast, and it refuses the direct cast
    even when an enclosing `(u32)` was added around it -- the inner cast is the
    one that is diagnosed, so wrapping the whole right-hand side produced
    `(void *)(u32)((void *)(f32expr))`, which still contains the illegal cast and
    then grew another layer every round.  The bridge belongs *at* the offending
    cast.
    """
    if not ((canon(src).startswith(("float", "double", "const float", "const double"))
             and "*" in dst) or
            ("*" in src and canon(dst).split()[-1] in ("float", "double"))):
        return None
    pat = cast_re(dst)
    fallback = None
    for m in pat.finditer(line):
        if line[m.end():].lstrip().startswith("(u32)"):
            continue
        ot = operand_type(line, m.end(), lines, idx)
        if ot and same_type(ot, src):
            return line[:m.end()] + "(u32)" + line[m.end():]
        if fallback is None:
            fallback = m
    if fallback is not None:
        return line[:fallback.end()] + "(u32)" + line[fallback.end():]
    return None


def type_family(ty: str) -> str:
    """Coarse class of a type: pointer / float / int.

    mwcc prints `int` where the source says `u32` and `double` where it says
    `f64`, so the comparison that decides "is this assignment's conversion the
    one being diagnosed" has to be about the register class, not the spelling.
    """
    t = canon(" ".join(ty.split()))
    if "*" in t:
        return "ptr"
    if t in ("float", "double"):
        return "float"
    return "int"


def lhs_type(line: str, eq: int, lines: list[str], idx: int = -1) -> str | None:
    """Declared type of the value stored by the assignment that ends at `eq`."""
    left = line[:eq].rstrip()
    m = re.search(r"(M2C_FIELD|M2C_BITWISE)\s*\([^,]*,\s*([A-Za-z_]\w*\s*\*)\s*,", left)
    if m:
        # the macro stores into the *pointee*, so `M2C_FIELD(x, f32 *, 4) = ...`
        # is an f32 assignment, not a pointer one
        return m.group(2).strip().rstrip("*").strip()
    m = re.search(r"\*\s*\(\s*([A-Za-z_]\w*)\s*(\*+)\s*\)\s*\([^()]*\)\s*$", left)
    if m:
        return m.group(1) + " " + "*" * (len(m.group(2)) - 1)
    m = re.search(r"([A-Za-z_]\w*)\s*$", left)
    if m:
        return _decl_type(lines, m.group(1), idx)
    return None


def bitwise_bridge(line: str, dst: str) -> str | None:
    """`M2C_BITWISE(void *, floatexpr)` -> `M2C_BITWISE(void *, (u32) (floatexpr))`.

    M2C_BITWISE's first argument is a *type*, so the pointer cast mwcc complains
    about never appears as `(void *)` in the source and the cast rules cannot see
    it.  The macro is `((type)(expr))`; putting the 32-bit bridge on the operand
    is where it belongs.
    """
    if "*" not in dst:
        return None
    for m in re.finditer(r"\bM2C_BITWISE\s*\(", line):
        open_i = line.index("(", m.start())
        close = matching_paren(line, open_i)
        if close < 0:
            continue
        inner = line[open_i + 1:close - 1]
        parts = inner.split(",", 1)
        if len(parts) != 2:
            continue
        ty, expr = parts[0].strip(), parts[1]
        if not ty.endswith("*") or expr.lstrip().startswith("(u32)"):
            continue
        cand = (line[:open_i + 1] + parts[0] + ", (u32) (" + expr + ")"
                + line[close - 1:])
        if cand.count("(") == cand.count(")"):
            return cand
    return None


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
        bridge = ((canon(src) in ("float", "double", "const float", "const double") and "*" in dst) or
                  ("*" in src and canon(dst) in ("float", "double")))
        if bridge:
            fixed = bridge_cast(line, src, dst, lines, idx)
            if fixed is None:
                fixed = bitwise_bridge(line, dst)
            if fixed is not None and fixed != line and fixed.count("(") == fixed.count(")"):
                lines[idx] = fixed
                ctx.hit("cast-bridge", f"{src}->{dst} @{e['line']}")
                changed = True
                continue
            if f"(u32)" in line:
                continue
        # A LINE THAT ALREADY NAMES THE TARGET TYPE IS NOT A CAST PROBLEM ANY MORE.
        # Each round used to wrap the previous round's cast - m4:fn_8_16BE0 ended with
        # `temp_f1 = (u8 *)((((((M2C_FIELD(...)((int) temp, ...)))))))` and the SAME
        # diagnostic - because once the line is mangled the wrapped caret lands on the
        # closing parens, and the "revert when it gets worse" rule compares the error
        # COUNT, which never rose.  A cast stack six deep is the engine fighting itself,
        # so stop before it starts: 25 parens is already twice a normal line, and a line
        # that already contains the demanded type has had its chance.
        if line.count("(") > 25:
            continue
        if line.count("(") > 12 and re.search(
                rf"\(\s*{re.escape(dst.strip())}\s*\*?\s*\)", line):
            continue
        new = None
        span = rhs_span(line)
        if span is not None:
            s0, e0 = span
            head = line[:s0].rstrip()
            tail = line[e0:]
            eq = -1 if re.match(r"^\s*return\b", line) else line.rfind("=", 0, s0)
            lt = lhs_type(line, eq, lines, idx) if eq > 0 else None
            # An assignment's conversion is always *to* the type of the left
            # side.  When the diagnostic names a different destination, the
            # conversion it saw is inside a sub-expression on this line, and
            # wrapping the whole right-hand side with the wrong type is how
            # `sp18 = 1.0f;` became `sp18 = (void *)(u32)(1.0f);`.
            if lt is not None and type_family(lt) != type_family(dst):
                span = None
            else:
                if not head.endswith(f"({dst})"):
                    new = line[:s0] + f"({dst}) (" + line[s0:e0] + ")" + tail
        if new is None:
            caret = caret_in_line(e, line)
            if caret is not None and not in_span(caret, type_arg_span(line)):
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
                t = _decl_type(lines, name, idx)
                if t and same_type(t, src):
                    span = operand_span(line, m.start())
                    if span:
                        s0, e0 = span
                        if is_assign_target(line, e0) or in_field_arg(s0, line):
                            continue
                        new = line[:s0] + f"({dst}) " + line[s0:]
                        break
        if caret is not None:
            # THE OPERAND THAT ALREADY CARRIES THE SOURCE TYPE IS THE ONE TO CONVERT.
            # mwcc points its caret at the END of a call expression for an argument
            # conversion (`... ((int) temp_r3_2, arg0 + 0x84, &sp3C)` and the caret under
            # the closing paren), so the caret alone names the wrong operand: casting
            # there produced `(void *) &sp3C` and the SAME diagnostic came back next round,
            # forever.  When the line already contains a cast to the SOURCE type, rewriting
            # THAT cast is the exact edit mwcc is asking for.  Nearest match to the caret,
            # and only within the call it points into.
            best_at = None
            for m_old in re.finditer(rf"\(\s*{re.escape(src.strip())}\s*\)\s*(?=[A-Za-z_(])",
                                     line):
                d = abs(m_old.start() - caret)
                if d < 60 and (best_at is None or d < best_at[0]):
                    best_at = (d, m_old)
            if best_at is not None:
                m_old = best_at[1]
                cand = line[:m_old.start()] + f"({dst}) " + line[m_old.end():]
                if cand.count("(") == cand.count(")") and cand != line:
                    lines[idx] = cand
                    ctx.hit("cast-rewrite", f"{src}->{dst} @{e['line']}")
                    changed = True
                    continue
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
        # `type mismatch 'A *' and 'unsigned int'` is the same defect in a different
        # diagnostic: a pointer and an integer meeting in one expression.  `rule_cast`
        # already claims that message, but its repair works on an assignment's right-hand
        # side and a comparison (`if (arg0 >= -0x10U)`) has none, so the line was never
        # edited and the unit stayed uncompilable.  Both rules may fire; the fresh-key
        # guard keeps them from undoing each other.
        if classify(e["msg"]) != "illegal-operand" \
                and not e["msg"].startswith("type mismatch"):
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
            t = _decl_type(lines, name, idx)
            if not t or "*" not in t:
                continue
            if new[:m.start()].rstrip().endswith("(u32)"):
                continue
            span = operand_span(new, m.start())
            if span is None:
                continue
            s0, e0 = span
            if is_assign_target(new, e0):
                continue  # `(u32) x = ...` is not an lvalue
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
        # `(u32) x != NULL` -- NULL is a pointer, the other side is not
        if re.search(r"\bNULL\b", line) and ctx.fresh("null-vs-int", (idx, line)):
            if re.search(r"\(u32\)|\b[0-9]", line):
                lines[idx] = re.sub(r"\bNULL\b", "0", line)
                ctx.hit("illegal-operand", f"NULL -> 0 @{e['line']}")
                changed = True
                continue
        # `&sp10 == (u32) *0x800000D8` -- the address is the pointer operand, and
        # an address is a 32-bit register value like any other.
        m = re.search(r"(?<![\w\)])&\s*[A-Za-z_]\w*", line)
        if m and line[:m.start()].rstrip()[-6:] != "(u32)":
            if ctx.fresh("illegal-operand-addr", (idx, line)):
                new = line[:m.start()] + "(u32) " + line[m.start():]
                if new.count("(") == new.count(")"):
                    lines[idx] = new
                    ctx.hit("illegal-operand-addr", f"u32 address @{e['line']}")
                    changed = True
                    continue
        # `*(void **)0x800000F8 / 240`: m2c loaded a pointer where the code does
        # integer arithmetic on the value.  Loading the same word as u32 is the
        # same instruction and makes the arithmetic legal.
        if "*(void **)" in line and re.search(r"<<|>>|[/%]|&\s*0[xX]|\|\s*0[xX]|\^", line):
            if ctx.fresh("illegal-operand-load", (idx, line)):
                lines[idx] = line.replace("*(void **)", "*(u32 *)")
                ctx.hit("illegal-operand-load", f"void** load -> u32* @{e['line']}")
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
            t = _decl_type(lines, m.group(1), idx)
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


MEMCPY_DECL = "extern void *memcpy(...);"


def normalize_memcpy(lines: list[str]) -> bool:
    """One memcpy prototype, or none -- never a data declaration beside it.

    `M2C_STRUCT_COPY` is `memcpy`, so a lift that uses it needs a prototype; but
    the undefined-identifier rule first sees `memcpy` in an expression and
    declares it as data (`extern M2C_UNK memcpy;`).  Retyping it produced two
    declarations and "identifier 'memcpy' redeclared" -- so collapse every
    memcpy declaration to exactly one correct prototype.
    """
    want = any("M2C_STRUCT_COPY" in l for l in lines)
    decls = [i for i, l in enumerate(lines)
             if re.match(r"^\s*extern\b", l) and re.search(r"\bmemcpy\b", l)]
    if not want and not decls:
        return False
    if want and len(decls) == 1 and lines[decls[0]].strip() == MEMCPY_DECL:
        return False
    if not want:
        return False
    keep = decls[0] if decls else None
    for i in reversed(decls):
        if i != keep:
            del lines[i]
    if keep is not None:
        lines[keep] = MEMCPY_DECL
    else:
        lines.insert(prologue_end(lines), MEMCPY_DECL)
    return True


VOIDPTR_STORE = re.compile(r"\*\(\s*void\s*\*\s*\*\)\s*(0[xX][0-9A-Fa-f]+)\s*=")


def rule_voidptr_store(lines: list[str], ctx: Ctx) -> bool:
    """`*(void **)0xCC003000 = 2;` -- a store to an absolute address.

    The value is data, not an address, so the pointee has to be an integer type;
    `void **` makes the assignment "illegal implicit conversion from 'int' to
    'void *'".  Same instruction, and the load form (`*(void **)p` used as a
    pointer) is left alone, which is why this is keyed on the store.
    """
    n = 0
    for i, line in enumerate(lines):
        if "*(void **)" not in line:
            continue
        new = VOIDPTR_STORE.sub(r"*(u32 *)\1 =", line)
        if new != line:
            lines[i] = new
            n += 1
    if n:
        ctx.hit("voidptr-store", f"{n} lines")
    return n > 0


_ADDR_OF_CAST = re.compile(
    r"&\s*\(\s*(?:const\s+)?"
    r"(?:u8|s8|u16|s16|u32|s32|u64|s64|f32|f64|void|M2C_UNK)"
    r"(?:\s*\*+)?\s*\)\s*([A-Za-z_]\w*)"
)


def rule_addr_of_cast(lines: list[str], ctx: Ctx) -> bool:
    """`&(u32) sp40` -- the address of a cast, which is not addressable.

    m2c prints a stack slot's address with its declared type cast on the operand
    (`&(u32) sp40`) instead of casting the address (`(u32) &sp40`), and CodeWarrior
    rejects `&` applied to a cast ("illegal operand" / "expression syntax error").
    Dropping the inner cast is the faithful spelling: `sp40` is declared with
    exactly that type, so `&sp40` has the same address and the outer cast still
    produces the integer m2c asked for.  Measured on m4:fn_8_C880
    (`(u32) &(u32) sp40`) and main:auto_fn_80066988_text
    (`(u8 *) &(void *) lbl_802B2CD0`).
    """
    n = 0
    for i, line in enumerate(lines):
        if "&(" not in line and "& (" not in line:
            continue
        new = _ADDR_OF_CAST.sub(r"&\1", line)
        if new != line:
            lines[i] = new
            n += 1
    if n:
        ctx.hit("addr-of-cast", f"{n} lines")
    return n > 0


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
    the width spelled out, which is what the compiler needs to see.  A `*` with a
    left operand is multiplication, not a dereference.
    """
    for m in DEREF_SCALAR.finditer(line):
        break
    else:
        return None
    name = m.group(1)
    rest = line[m.end():].lstrip()
    if name in MACROS:
        # `*M2C_FIELD(x, u32 *, 0)` dereferences a word; the macro already names
        # the width, so the access is a field of the loaded value
        if rest.startswith("(") and "M2C_FIELD" in line[:m.end() + 1]:
            open_i = line.index("(", m.end())
            close = matching_paren(line, open_i)
            if close > 0:
                inner = line[m.start():close]
                return line[:m.start()] + f"M2C_FIELD({inner[1:]}, M2C_UNK *, 0)" + line[close:]
        return None
    if name in TYPE_WORDS:
        return None
    if rest.startswith("("):
        # `(*ptr)(args)` is an indirect call: a field load would not be callable
        return line[:m.start()] + f"((M2C_UNK (*)()) {name})" + line[m.end():]
    return line[:m.start()] + f"M2C_FIELD({name}, M2C_UNK *, 0)" + line[m.end():]


VOID_CAST = re.compile(r"\(\s*void\s*\)\s*(?=\()")


def rule_void_cast_strip(lines: list[str], ctx: Ctx) -> bool:
    """`= (void)(0x61)` -- m2c's value-discarding cast used where a value is wanted.

    m2c writes `(void)(x)` when the instruction stores a value into a location it
    typed `void`, so the lift reads `*(void *)0xCC008000 = (void)(0x61);`.  The
    cast throws the value away, which is a C error on the right of an assignment
    ("illegal implicit conversion from 'void'"), and the cast rule then answered
    that by wrapping the whole expression in `(void *)`, round after round, into
    a hundred-deep nest that could never compile.  Dropping the cast leaves the
    value where m2c meant it and the ordinary conversion rules take over.
    """
    n = 0
    for i, line in enumerate(lines):
        if "(void)" not in line.replace(" ", ""):
            continue
        new = VOID_CAST.sub("", line)
        if new != line and new.count("(") == new.count(")"):
            lines[i] = new
            n += 1
    if n:
        ctx.hit("void-cast", f"{n} lines")
    return n > 0


def wrap_deref(line: str) -> str | None:
    """`*(A + B)` -> `M2C_FIELD(A + B, M2C_UNK *, 0)`.

    m2c writes a dereference when the *value* it loads is an address, so the base
    is an int expression: `*(M2C_FIELD(arg0, s32 *, 0) + (arg1 * 0xC))` is a word
    load at that address, but C says you cannot dereference an int.  Spelling the
    access as the field macro keeps the width (word) and the address arithmetic
    intact, and it does not invent a declaration.
    """
    for m in re.finditer(r"\*\s*\(", line):
        open_idx = line.index("(", m.start())
        close = matching_paren(line, open_idx)
        if close < 0:
            continue
        inner = line[open_idx + 1:close - 1]
        # a cast expression is already a real pointer: leave it alone
        if re.match(r"\s*(?:const\s+|volatile\s+)*[A-Za-z_]\w*\s*\*", inner):
            continue
        depth = 0
        top = False
        for c in inner:
            if c in "([":
                depth += 1
            elif c in ")]":
                depth -= 1
            elif depth == 0 and c in "+-":
                top = True
                break
        if not top:
            continue
        cand = line[:m.start()] + f"M2C_FIELD({inner}, M2C_UNK *, 0)" + line[close:]
        if cand.count("(") == cand.count(")"):
            return cand
    return None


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
            d = find_decl(lines, name, idx)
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
        # A struct field used as a base. m2c types the field as the word it loads
        # (`M2C_FIELD(arg1, s32 *, 0x2C)`) and then does pointer arithmetic on it, which C
        # rejects: "pointer/array required (scalar deref)". The field holds a POINTER, so the
        # honest declaration is a pointer-to-pointer and the index is element-sized. This one
        # shape is all that keeps four of the switch slice's units from compiling at all.
        fld = re.search(r"M2C_FIELD\(([^,]+),\s*([A-Za-z_]\w*)\s*\*\s*,", line)
        if fld and "*" in line and ctx.fresh("ptr-base-field", (idx, fld.group(0))):
            lines[idx] = (line[:fld.start(2)] + "u8 **"
                          + line[fld.end(2) + 1:])
            ctx.hit("ptr-base-field", f"field {fld.group(1).strip()} holds a pointer")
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
            wrapped = wrap_deref(line)
            if wrapped is not None:
                lines[idx] = wrapped
                ctx.hit("ptr-base-wrap", "deref int expr -> M2C_FIELD")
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
            d = find_decl(lines, name, idx)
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
    for e in errors:
        if classify(e["msg"]) != "nonfunction":
            continue
        idx = (e["line"] or 0) - 1
        if not (0 <= idx < len(lines)):
            continue
        line = lines[idx]
        # `*ident(args)` is m2c's dereference-and-call without grouping parens:
        # C parses it as `*(ident(args))`, so a function-pointer variable `ident`
        # is "called" directly and the compiler reports "call of non-function".
        # The callee is the dereferenced pointer, so group it: `(*ident)(args)`.
        m = re.search(r"\*\s*([A-Za-z_]\w*)\s*\(", line)
        if m:
            open_paren = line.find("(", m.start())
            if open_paren > 0:
                lines[idx] = line[:m.start()] + f"(*{m.group(1)})" + line[open_paren:]
                ctx.hit("nonfunction", f"*{m.group(1)}(args) -> (*{m.group(1)})(args)")
                changed = True
                break
        for m in re.finditer(r"\b([A-Za-z_]\w*)\s*\(", line):
            name = m.group(1)
            d = find_decl(lines, name, idx)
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


DECL_STAR_SWAP = re.compile(r"^(\s*)([A-Za-z_]\w*)\s*\*\s*([A-Za-z_]\w*)\s*;\s*$")

DECL_TYPE_WORDS = {
    "M2C_UNK", "M2C_UNK8", "M2C_UNK16", "M2C_UNK32", "M2C_UNK64", "BOOL",
    "void", "u8", "s8", "u16", "s16", "u32", "s32", "u64", "s64", "f32", "f64",
    "char", "int", "short", "long", "float", "double", "unsigned", "signed",
    "undefined", "undefined1", "undefined2", "undefined4",
}


def rule_decl_star_swap(lines: list[str], ctx: Ctx) -> bool:
    """`sp68 * M2C_UNK;` -- m2c printed the declarator on the wrong side of the star.

    A declaration is `<type> *<name>;`; m2c occasionally emits `<name> * <type>;`
    (7 of the 32 unbuildable m4 lift bodies, one per body).  The line is a
    *declaration*, not an expression, so the repair is a swap -- the two spellings
    name the same object with the same type.  A guard on the right-hand word being
    a type (and the left-hand word not being one) keeps real declarations such as
    `u8 * var_r3;` and real statements such as `a * b;` untouched.
    """
    changed = False
    for i, line in enumerate(lines):
        m = DECL_STAR_SWAP.match(line)
        if not m:
            continue
        left, right = m.group(2), m.group(3)
        if right not in DECL_TYPE_WORDS or left in DECL_TYPE_WORDS:
            continue
        if not ctx.fresh("decl-star-swap", (i, line)):
            continue
        lines[i] = f"{m.group(1)}{right} *{left};"
        ctx.hit("decl-star-swap", f"{left} * {right} -> {right} *{left}")
        changed = True
    return changed


STAR_ASSIGN = re.compile(r"^(\s*)([A-Za-z_]\w*)\s*=\s*\*\s*\2\s*;\s*$")


def rule_star_assign_self(lines: list[str], ctx: Ctx) -> bool:
    """`var_r3 = *var_r3;` -- a word loaded through a mis-typed pointer.

    m2c types the destination pointer from its later uses, then reads the word it
    points at; MWCC refuses the int -> pointer assignment (`illegal implicit
    conversion`).  An explicit pointer cast is a bit copy, so the emitted code is
    unchanged.  Only applied when the variable is actually declared as a pointer,
    otherwise the deref would be the error, not the assignment.
    """
    changed = False
    for i, line in enumerate(lines):
        m = STAR_ASSIGN.match(line)
        if not m:
            continue
        name = m.group(2)
        ty = _decl_type(lines, name, i, strict=True)
        if not ty or "*" not in ty:
            continue
        if not ctx.fresh("star-assign-self", (i, line)):
            continue
        lines[i] = f"{m.group(1)}{name} = ({ty.strip()}) *{name};"
        ctx.hit("star-assign-self", f"cast self load through {name}")
        changed = True
    return changed


def _field_spans(line: str) -> list[tuple[int, int]]:
    """(start, end) of every `M2C_FIELD(...)` call, parens balanced."""
    out = []
    for m in _M2C_FIELD_RE.finditer(line):
        k = line.find("(", m.start())
        close = matching_paren(line, k)
        if close < 0:
            continue
        out.append((m.start(), close + 1))
    return out


def _wrap_u32(line: str, spans: list[tuple[int, int]]) -> str:
    for s, e in reversed(spans):
        line = line[:s] + "(u32) " + line[s:e] + line[e:]
    return line


def _field_type(line: str, start: int, end: int) -> str | None:
    """The spelled type argument of the M2C_FIELD call occupying [start, end)."""
    k = line.find("(", start)
    if k < 0 or k >= end:
        return None
    close = end - 1
    span = _field_type_span(line, k, close)
    if span is None:
        return None
    return " ".join(line[span[0]:span[1]].split())


def rule_field_diff(lines: list[str], errors: list[dict], ctx: Ctx) -> bool:
    """`M2C_FIELD(a, T1 *, k) - M2C_FIELD(b, T2 *, k)` -- a pointer difference.

    m2c types each side of a "distance between two addresses" from its own later
    use, so the two operands come out as different pointer depths (`u32 *` and
    `s32 **`); MWCC refuses the subtraction with `illegal operand`.  The machine
    code subtracts two 32-bit values and shifts, so widening both sides to `u32`
    is exact.  This is the field-spelling sibling of `rule_pointer_sub_rhs`,
    which only fires on `type mismatch` and only for identifier operands -- the
    whole m4 cluster is built from M2C_FIELD terms, so nothing answered it.
    """
    changed = False
    for e in errors:
        if classify(e["msg"]) != "illegal-operand":
            continue
        idx = (e["line"] or 0) - 1
        if not (0 <= idx < len(lines)):
            continue
        line = lines[idx]
        if "M2C_FIELD" not in line:
            continue
        spans = _field_spans(line)
        if len(spans) < 2:
            continue
        if not ctx.fresh("field-diff", (idx, line)):
            continue
        # adjacent field terms separated by a binary + or -
        pairs = []
        for (s0, e0), (s1, e1) in zip(spans, spans[1:]):
            between = line[e0:s1].strip()
            if between not in ("-", "+"):
                continue
            t0 = _field_type(line, s0, e0)
            t1 = _field_type(line, s1, e1)
            # Only a genuine type clash: same-type pointer terms are a real,
            # scaled pointer difference (m2c's `/ 4` then divides it), while two
            # different pointer types cannot be subtracted at all.  Widening is
            # then exact and cannot change a scaled difference into a byte one.
            if not t0 or not t1 or t0 == t1:
                continue
            pairs += [(s0, e0), (s1, e1)]
        if not pairs:
            continue
        new = _wrap_u32(line, sorted(set(pairs)))
        if new == line or new.count("(") != new.count(")"):
            continue
        lines[idx] = new
        ctx.hit("field-diff", f"(u32) on a field difference @{e['line']}")
        changed = True
    return changed


PROLOGUE = [
    ("hoist-include", lambda L, E, C: rule_hoist_include(L, C)),
    ("decl-star-swap", lambda L, E, C: rule_decl_star_swap(L, C)),
    ("star-assign-self", lambda L, E, C: rule_star_assign_self(L, C)),
    ("m2c-unset", lambda L, E, C: rule_m2c_unset(L, C)),
    ("nullptr-arith", lambda L, E, C: rule_nullptr_arith(L, C)),
    ("void-cast", lambda L, E, C: rule_void_cast_strip(L, C)),
    ("at-symbol", lambda L, E, C: rule_at_symbol(L, C)),
    ("voidptr-store", lambda L, E, C: rule_voidptr_store(L, C)),
    ("deref-void", lambda L, E, C: rule_deref_void(L, C)),
    ("macro-decl", lambda L, E, C: rule_macro_decl(L, C)),
    ("dollar-symbol", lambda L, E, C: rule_dollar_symbol(L, C)),
    ("addr-of-cast", lambda L, E, C: rule_addr_of_cast(L, C)),
]

_CTYPE = {
    "unsigned char": "u8", "signed char": "s8", "char": "u8",
    "unsigned short": "u16", "short": "s16",
    "unsigned int": "u32", "unsigned long": "u32", "int": "s32", "long": "s32",
    "float": "f32", "double": "f64", "void": "void",
}


def _ctype(text: str) -> str:
    """`unsigned char **` -> `u8 **` (the project's own spelling)."""
    text = (text or "").strip()
    stars = len(text) - len(text.rstrip("*"))
    base = text.rstrip("*").strip()
    return f"{_CTYPE.get(base, base)} {'*' * stars}"


def rule_pointer_sub_rhs(lines: list[str], errors: list[dict], ctx: Ctx) -> bool:
    """`a - b` where the two pointers have different depth: cast the right operand.

    m2c emits `(u8 *)(void *) load(p) - M2C_FIELD(q, u8 ***, off)` and MWCC refuses with
    `type mismatch 'unsigned char *' and 'unsigned char **'`. Widening both to u32 (what
    rule_illegal_operand does for a comparison) would silently change a scaled pointer
    difference into a byte difference, so the repair is to cast the RIGHT operand to the
    LEFT operand's type and let the compiler scale. Without it all 13 m2c modes fail to
    build and lift_matrix reports zero measurable rows (defect #892).
    """
    changed = False
    for e in errors:
        if not str(e.get("msg", "")).startswith("type mismatch"):
            continue
        m = MISMATCH_TYPES.search(e["msg"])
        if not m:
            continue
        left, right = m.group(1).strip(), m.group(2).strip()
        if not (left.endswith("*") and right.endswith("*")):
            continue
        idx = (e["line"] or 0) - 1
        if not (0 <= idx < len(lines)):
            continue
        line = lines[idx]
        if not ctx.fresh("ptr-sub-rhs", (idx, left, right, line)):
            continue
        # The RHS is the call after the MINUS, not the first M2C_FIELD on the line: a body like
        # `(u8 *) load(p) - M2C_FIELD(q, u8 ***, 4)` has two calls and only the second one is
        # the wrong-typed operand.
        mrhs = re.search(r"-\s*M2C_FIELD\(", line)
        if not mrhs:
            continue
        pos = mrhs.end() - len("M2C_FIELD(")
        span = operand_span(line, pos)
        if span is None:
            continue
        s0, e0 = span
        if not line[:s0].rstrip().endswith("-") or line[:s0].rstrip().endswith("->"):
            continue
        cast = _ctype(left)
        lines[idx] = line[:s0] + f"({cast}) " + line[s0:]
        ctx.hit("ptr-sub-rhs", f"({cast}) @{e['line']}")
        changed = True
    return changed


PTR_SCALE_CAST = re.compile(
    r"\(\s*(u8|M2C_UNK|void|s8|s16|u16|s32|u32|char|unsigned char|"
    r"unsigned int|unsigned short|short|int)\s*\*\s*\)\s*")


def _field_type_span(out: str, open_paren: int, close: int) -> tuple[int, int] | None:
    """(type_start, type_end) of M2C_FIELD's second argument, or None."""
    inner = out[open_paren + 1:close - 1]
    depth, commas = 0, []
    for p, c in enumerate(inner):
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
        elif c == "," and depth == 0:
            commas.append(p)
    if len(commas) < 2:
        return None
    return open_paren + 1 + commas[0] + 1, open_paren + 1 + commas[1]


_M2C_FIELD_RE = re.compile(r"\bM2C_FIELD\s*\(")


def _fix_ptr_scale(line: str) -> str:
    """`(T *) M2C_FIELD(x, P, off) * K` / `M2C_FIELD(x, PTRTYPE, off) * K` / `(T *) id * K`.

    m2c guesses the field/operand type from a pointer use and then scales the result by a
    constant (`* 4`), which is `pointer * int` -- always illegal C.  The machine code loads a
    32-bit word and multiplies it: the faithful spelling is an integer field.  Retyping the
    M2C_FIELD to `u32 *` (or the cast to `(u32)`) keeps the loaded bits and makes the scale
    legal.  A pointer-typed field scaled WITHOUT a leading cast (`M2C_FIELD(x, u8 ***, 0) * 4`)
    is the same defect one spelling later.
    """
    out = line
    i = 0
    while True:
        m = PTR_SCALE_CAST.search(out, i)
        if m:
            j = m.end()
            if out[j:j + len("M2C_FIELD")] == "M2C_FIELD":
                k = out.find("(", j)
                close = matching_paren(out, k)
                if close < 0:
                    i = j + 1
                    continue
                nxt = out[close:].lstrip()
                if not re.match(r"\*\s*\d", nxt):
                    i = close
                    continue
                span = _field_type_span(out, k, close)
                if span is None:
                    i = close
                    continue
                type_start, type_end = span
                removed = m.end() - m.start()
                new = out[:m.start()] + out[m.end():]
                new = new[:type_start - removed] + " u32 *" + new[type_end - removed:]
                if new == out:
                    i = close
                    continue
                out = new
                i = 0
                continue
            idm = re.match(r"\s*([A-Za-z_]\w*)", out[j:])
            if idm:
                name_end = j + idm.end(1)
                if re.match(r"\*\s*\d", out[name_end:].lstrip()):
                    new = out[:m.start()] + "(u32)" + out[m.end():]
                    if new != out:
                        out = new
                        i = 0
                        continue
            i = j + 1
            continue
        # A pointer-typed M2C_FIELD scaled without a leading cast.
        mf = _M2C_FIELD_RE.search(out, i)
        if not mf:
            return out
        k = out.find("(", mf.start())
        close = matching_paren(out, k)
        if close < 0 or not re.match(r"\*\s*\d", out[close:].lstrip()):
            i = k + 1
            continue
        span = _field_type_span(out, k, close)
        if span is None:
            i = close
            continue
        type_start, type_end = span
        ty = out[type_start:type_end].strip()
        if "*" not in ty or ty == "u32 *":
            i = close
            continue
        new = out[:type_start] + " u32 *" + out[type_end:]
        if new == out:
            i = close
            continue
        out = new
        i = 0


def rule_ptr_scale(lines: list[str], errors: list[dict], ctx: Ctx) -> bool:
    """`illegal operand` on a pointer that is SCALED (`* 4`), not compared.

    `rule_illegal_operand` widens pointer-typed operands to `u32`, but a pointer cast around
    an M2C_FIELD (`(u8 *) M2C_FIELD(x, u8 ***, 8) * 4`) has no identifier for the `_decl_type`
    loop to key on, so the line is never edited and the unit stays uncompilable.  This rule
    rewrites the pointer-scaled index to the integer field the machine code actually loads.
    """
    changed = False
    for e in errors:
        if classify(e["msg"]) != "illegal-operand":
            continue
        idx = (e["line"] or 0) - 1
        if not (0 <= idx < len(lines)):
            continue
        line = lines[idx]
        if not ctx.fresh("ptr-scale", (idx, line)):
            continue
        new = _fix_ptr_scale(line)
        if new != line and new.count("(") == new.count(")"):
            lines[idx] = new
            ctx.hit("ptr-scale", f"ptr *K -> u32 index @{e['line']}")
            changed = True
    return changed


LHS_CAST_RE = re.compile(
    r"^(\s*)\(\s*(?:unsigned\s+|signed\s+)?[A-Za-z_]\w*\s*\)\s*([A-Za-z_]\w*)\s*=(?!=)")


def rule_not_lvalue(lines: list[str], errors: list[dict], ctx: Ctx) -> bool:
    """`not an lvalue` on `(T) var = ...` -- m2c put the width cast on the STORE TARGET.

    The cast belongs on the value (or the declaration), never the lvalue; dropping it keeps
    the store and the bits.  `rule_cast`/`rule_illegal_operand` never answer this diagnostic
    (it is classed `other`), so the body used to reach the declaration fallback's keyword
    gate and be refused.
    """
    changed = False
    for e in errors:
        if "not an lvalue" not in e["msg"]:
            continue
        idx = (e["line"] or 0) - 1
        if not (0 <= idx < len(lines)):
            continue
        line = lines[idx]
        m = LHS_CAST_RE.match(line)
        if not m:
            continue
        if not ctx.fresh("not-lvalue", (idx, line)):
            continue
        lines[idx] = f"{m.group(1)}{m.group(2)} =" + line[m.end():]
        ctx.hit("not-lvalue", f"strip lhs cast @{e['line']}")
        changed = True
    return changed


RULES = PROLOGUE + [
    ("unproto", rule_unproto),
    ("undef-ident", rule_undef_ident),
    ("cast-conv", rule_cast),
    ("ptr-scale", rule_ptr_scale),
    ("illegal-operand", rule_illegal_operand),
    ("not-lvalue", rule_not_lvalue),
    ("ptr-sub-rhs", rule_pointer_sub_rhs),
    ("field-diff", rule_field_diff),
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
    best_n: int | None = None
    best_lines: list[str] | None = None
    best_mark: int | None = None
    for _round in range(max_rounds):
        normalize_memcpy(lines)
        work.write_text("\n".join(lines) + "\n")
        ok, log = M.build(work, obj, compiler, flags + MAXERRORS)
        if ok:
            return True, "\n".join(lines) + "\n", ctx, log
        errors = parse_errors(log)
        if not errors:
            return False, "\n".join(lines) + "\n", ctx, log
        # Never keep a round that made the file worse.  A rule cannot know
        # whether its edit will satisfy the *next* diagnostic chain, and the
        # expensive failure mode of this tool is a cast rule answering its own
        # output ("(void *)(u32)((void *)(float))") for ten rounds until the line
        # is a hundred casts deep.  The keys of the reverted edits stay burned in
        # `ctx.tried`, so the next round tries a *different* rule instead of
        # repeating the same damage -- and a body that was at three errors is
        # never abandoned at nine.
        n = len(errors)
        if best_n is not None and n > best_n + 3:
            lines[:] = best_lines
            if best_mark is not None:
                # The edits of the reverted round never landed, so their keys must not
                # stay burned: otherwise the only rule that applies to this body is the
                # one the revert just undid, and the loop ends on "no rule for line N".
                ctx.restore(best_mark)
            continue
        best_n, best_lines = n, list(lines)
        best_mark = ctx.mark()
        before = "\n".join(lines)
        for _name, fn in RULES[len(PROLOGUE):]:
            try:
                fn(lines, errors, ctx)
            except Exception as exc:  # a rule must never kill the run
                ctx.hit("rule-error", f"{_name}: {exc}")
        ctx.flush(lines)
        if "\n".join(lines) == before:
            return _declaration_fallback(lines, work, compiler, flags, ctx, log)
    return _declaration_fallback(lines, work, compiler, flags, ctx, log)


def _declaration_class(log: str) -> bool:
    """Is this compile failure one the m2c_repair + m2c_typefix pair can own?

    The pair now owns MORE than the declaration side: lane333/340 extended m2c_repair and
    m2c_typefix to the pointer/conversion/operand/switch/arity classes (regress d97-d107),
    and `nobody_pass` is the project's compile-enable toolchain. This gate lets those new
    error shapes through to `_declaration_fallback`; without them the factory records a body
    as "no compiling body" even though the toolchain would fix it (lane333: "pointer/array
    required" and "mismatch" were NOT in the old list, so 0 of those bodies reached it).
    """
    _decl = ("syntax error", "undefined", "undeclared", "does not match", "mismatch",
             "illegal", "identifier", "unrecognized", "cannot convert", "conversion",
             "incomplete type", "pointer/array required", "operand", "keyword",
             "variadic", "member", "cast")
    return any(k in (log or "").lower() for k in _decl)


def _declaration_fallback(lines: list[str], work: Path, compiler: str, flags: list[str],
                          ctx: "Ctx", log: str) -> tuple[bool, str, "Ctx", str]:
    """Last resort: let m2c_repair + m2c_typefix own the declaration side.

    This rule engine fixes STATEMENTS.  The failure mode it cannot see is m2c's declaration
    side: a temporary typed `__typeof__(call(...))`, `M2C_ERROR(...)` operands, a
    declaration printed after a statement (illegal in C89), an undeclared SDK name.  Those
    bodies report "syntax error" with no identifier to anchor a rule on, so the loop exits
    with the body still broken.  `nobody_pass` proved the pair turns 0/12 such no-body
    units into 12/12 compiling bodies; running it here means a factory pass lifts those
    bodies instead of recording them as compile failures (95 of 730 in one pass).
    """
    text = "\n".join(lines) + "\n"
    # Only a DECLARATION-class failure is worth ~24 extra compiles (repair compiles each
    # round, typefix compiles each round).  A body that fails on a limit of the optimizer or
    # a missing header is not this fallback's problem, and running it there would double a
    # factory pass for nothing.
    if not _declaration_class(log):
        return False, text, ctx, log
    try:
        import m2c_repair as _R  # noqa: PLC0415
        import m2c_typefix as _T  # noqa: PLC0415
    except Exception:  # noqa: BLE001 - a missing helper is not a crash
        return False, text, ctx, log
    try:
        repaired, rules = _R.repair(text, compiler, flags, work.with_suffix(""))
    except Exception as exc:  # noqa: BLE001 - a repair that crashes is data
        ctx.hit("m2c-repair-error", f"{type(exc).__name__}: {exc}")
        return False, text, ctx, log
    if rules:
        ctx.hit("m2c-declaration-repair", ",".join(sorted(set(rules)))[:120])
    try:
        fixed, applied, why = _T.fix(repaired, work.stem, work.parent, rounds=12,
                                     compiler=compiler, flags=flags)
    except Exception as exc:  # noqa: BLE001
        ctx.hit("m2c-typefix-error", f"{type(exc).__name__}: {exc}")
        return False, repaired, ctx, log
    if applied:
        ctx.hit("m2c-typefix", ",".join(sorted(set(applied)))[:120])
    if why:
        return False, fixed, ctx, why
    ok, newlog = M.build(work, work.with_suffix(".o"), compiler, flags + MAXERRORS)
    return ok, fixed, ctx, newlog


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
    fails: list[tuple[str, str, str]] = []
    with ThreadPoolExecutor(args.jobs) as ex:
        for src, (ok, errs) in zip(jobs, ex.map(probe, jobs)):
            if ok:
                okn += 1
                continue
            if errs:
                first[norm(errs[0]["msg"])] += 1
            for e in errs:
                k = norm(e["msg"]).split(" from")[0].split(" '")[0][:50]
                anyc[k] += 1
                buckets[k][e["code"].strip()[:105]] += 1
                fails.append((src.name, norm(e["msg"]), e["code"].strip()[:115]))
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
        con.execute("create table if not exists lift_rank_fail ("
                    "ts real, name text, cls text, line text)")
        con.executemany("insert into lift_rank_fail values (?,?,?,?)",
                        [(ts, n, m, ln) for n, m, ln in fails])
        con.commit()
        con.close()
    return 0


def score_dir(jobs: list[Path], args) -> int:
    """Score repaired bodies against retail and write the install manifest.

    A `.cp` body is scored the way the installer will build it, with one C++
    specific rule: the game's retail object for a unit either owns `.extab` or it
    does not, and CodeWarrior only emits exception tables with
    `-Cpp_exceptions on`.  Compiling everything with exceptions on therefore
    makes every unit that has no `.extab` fail the *section* comparison, which is
    reported as "relocations differ" and sends the whole lane chasing a phantom.
    So the flag follows the retail object.
    """
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from concurrent.futures import ThreadPoolExecutor  # noqa: PLC0415
    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    rows: list[dict] = []

    def one(src: Path) -> dict:
        stem = src.stem
        module, _, unit = stem.partition("__")
        if not unit:
            module, unit = "main", stem
        retail = M.unit_paths(module, unit)["retail"]
        has_extab = bool(M.section_bytes(retail).get("extab")) if retail.is_file() else True
        flags = list(args.flag or ["-O4,p"])
        if not any(f.startswith("-Cpp_exceptions") for f in flags):
            flags = ["-Cpp_exceptions", "on" if has_extab else "off"] + flags
        try:
            out = prepare_candidate(f"{module}:{unit}", str(src), args.compiler, flags)
        except Exception as exc:  # noqa: BLE001 - a bad row is data
            return {"unit": unit, "module": module, "src": str(src), "ok": False,
                    "pct": 0.0, "why": f"{type(exc).__name__}: {exc}"}
        if not out.get("built"):
            return {"unit": unit, "module": module, "src": str(src), "ok": False,
                    "pct": 0.0, "why": (out.get("error") or "").strip().splitlines()[-1:] or "no build"}
        sc = out["score"]
        return {"unit": unit, "module": module, "src": str(src), "ok": bool(sc.get("ok")),
                "pct": sc.get("pct", 0.0), "sections": sc.get("sections", {}),
                "why": sc.get("why", ""), "flags": flags, "compiler": out.get("compiler")}

    with ThreadPoolExecutor(max_workers=args.jobs) as ex:
        rows = list(ex.map(one, jobs))
    ok = [r for r in rows if r["ok"]]
    exact_text = [r for r in rows if r["pct"] == 100.0]
    print(f"scored {len(rows)}: {len(exact_text)} text-exact, {len(ok)} fully exact")
    if args.db:
        con = sqlite3.connect(args.db)
        con.execute("create table if not exists lift_score_cpp ("
                    "ts real, unit text primary key, module text, src text, ok int,"
                    " pct real, sections text, why text)")
        con.executemany(
            "insert or replace into lift_score_cpp values (?,?,?,?,?,?,?,?)",
            [(time.time(), r["unit"], r["module"], r["src"], int(r["ok"]), r["pct"],
              str(r.get("sections", "")), str(r.get("why", ""))) for r in rows])
        con.commit()
        con.close()
    manifest = Path(args.manifest or (Path(args.out) / "manifest.json"))
    manifest.parent.mkdir(parents=True, exist_ok=True)
    manifest.write_text(json.dumps(
        [{"module": r["module"], "unit": r["unit"], "src": r["src"],
          "compiler": r.get("compiler") or args.compiler, "flags": r.get("flags")}
         for r in ok], indent=1) + "\n")
    print(f"manifest: {manifest} ({len(ok)} units)")
    for r in rows:
        if not r["ok"] and r["pct"] == 100.0:
            print(f"  text-exact-not-clean {r['module']}:{r['unit']} {r['why']}")
    return 0 if ok else 1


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
    ap.add_argument("--manifest", default="")
    ap.add_argument("--score", action="store_true",
                    help="score the repaired directory against retail and write the "
                         "install manifest (extab decides -Cpp_exceptions)")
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
    if args.score:
        return score_dir(jobs, args)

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
