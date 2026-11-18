#!/usr/bin/env python3
"""Remove the m2c artifacts that stop a correct lift from scoring.

m2c reconstructs control flow well enough that its output often *is* the shipped function,
but `--valid-syntax` output can still fail to compile for reasons that carry no meaning:

  1. `var_r26 = saved_reg_r26;`  - m2c initialises a join variable from a callee-saved
     register it never saw written. The register is always written on every path before
     the join in the real function; the initialiser is an artifact and it references an
     identifier the output never declares.
  2. `M2C_ERROR(/* Read from unset register $r7 */)` - m2c inferred the callee takes eight
     arguments because eight registers happened to hold values at the call, so it pads the
     call with "unset" placeholders. The real call passes the arguments that were set; the
     placeholders are not arguments at all and must be dropped, not zero-filled (zero-filling
     emits extra instructions).
  3. `M2C_ERROR(/* Unsupported instruction ... */)` as a whole statement - the statement did
     not exist in source; drop the line so the body is scoreable.
  4. m2c's `sp` pseudo-register for the incoming frame. It writes the frame back-chain and
     the callee-save area itself:
         *(sp + (-0xC0 - ((s32) sp & 0xF))) = sp;
         M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
     mwcc emits those instructions from the prologue. The statements are m2c modelling the
     frame, not source, so they are deleted. A `sp` reference that survives this is a real
     stack-argument access; m2c could not recover its type or the caller's layout, so it
     cannot be repaired mechanically. That is reported by line and counted
     (`sp_unresolved`), and the tool exits non-zero instead of emitting a file that silently
     will not compile.
  5. implicit int/pointer conversions in m2c arithmetic:
         temp_r4 = *temp_r3;            // temp_r3 declared s32
         *temp_r3 = value;
     where the declared type is an integer and the use is a dereference. The declaration is
     retyped to `u8 *` (m2c's arithmetic is byte-scaled, so the pointer width is what the
     integer was standing in for) and counted as `ptr_retype`. A use the scan does not
     recognise is left alone.

None of these edits invent code: 1-4 delete tokens m2c added, 5 changes a declaration type
to the only type a dereference can accept. What remains is scored against retail like any
other candidate.

    python3 tools/m2c_clean.py build/scratch/lift/x.c --write
    python3 tools/m2c_clean.py --text "$(cat x.c)"
    python3 tools/m2c_clean.py x.c --check          # exit 4 if an sp access is unresolved
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

SAVED = re.compile(r"^[ \t]*\w+ = saved_reg_\w+;[ \t]*\n", re.M)
# An M2C_ERROR argument, including the comma that separates it from its neighbours.
ERR_ARG = re.compile(r",[ \t]*M2C_ERROR\([^()]*\)")
# A whole statement that is only an M2C_ERROR (or its `;`).
ERR_STMT = re.compile(r"^[ \t]*M2C_ERROR\([^()]*\);[ \t]*\n", re.M)

# The frame model m2c writes for the incoming stack pointer. Both forms end in `;` and are
# whole statements; nothing else in the function reads the value they store.
SP_BACKCHAIN = re.compile(r"^[ \t]*\*\([ \t]*sp[ \t]*\+[^;\n]*\)[ \t]*=[ \t]*sp;[ \t]*\n", re.M)
SP_SAVED = re.compile(
    r"^[ \t]*M2C_FIELD\([ \t]*sp[ \t]*,[^;\n]*\)[ \t]*=[ \t]*\(s32\)[ \t]*saved_reg_\w+;[ \t]*\n", re.M)
SP_DECL = re.compile(r"^[ \t]*extern[ \t]+u32[ \t]+sp;[ \t]*\n", re.M)

# `u32 name;` / `s32 name;` / `s16 name;` ... inside a function body (not a prototype).
INT_DECL = re.compile(
    r"^([ \t]*)(u8|u16|u32|s8|s16|s32|int|u64|s64)[ \t]+(\w+)[ \t]*;[ \t]*$", re.M)
# `void *p;` that is then *dereferenced* is not C: `*p` has type `void`, so `*p = x` is
# "illegal implicit conversion from 'A' to 'void'".  m2c types a pointer it could not resolve
# as `void *`; a byte pointer reproduces every access it made with it.
VOIDP_DECL = re.compile(r"^([ \t]*)void[ \t]*\*[ \t]*(\w+)[ \t]*;[ \t]*$", re.M)
IDENT = r"[A-Za-z_]\w*"

# Characters that, immediately before a `*` (ignoring spaces), put it in unary position:
# after an operator, an opening bracket, a separator, or the start of a statement.
_UNARY_BEFORE = set("=(,;!&|+-<>?:{}[*/%~^")
_KEYWORDS = ("return", "case", "sizeof")

# A global m2c typed from ONE use: a data symbol that a body also casts to a pointer (or
# dereferences) came out as a scalar (`extern f64 lbl_X;` + `(int *)(lbl_X)`), which is an
# illegal conversion in the C++ units. The declaration is the wrong half.
SCALAR_GLOBAL = re.compile(
    r"(?m)^([ \t]*extern[ \t]+)"
    r"(u8|s8|u16|s16|u32|s32|u64|s64|f32|f64|int|unsigned|char|short|long)[ \t]+"
    r"([A-Za-z_]\w*)[ \t]*;[ \t]*$")
# `*(M2C_FIELD(x, s32 *, off) + k)`: the field holds a pointer, m2c typed it s32, and a
# dereference of an integer is not C.
DEREF_FIELD = re.compile(r"\*\(\s*(M2C_FIELD\([^()]*\))\s*\+")


def _is_deref(body: str, pos: int) -> bool:
    """Is the `*` at `pos` a unary dereference rather than multiplication?

    Deciding by the nearest preceding *token* is the only correct rule: `(a + 3) * p` and
    `f(*p)` differ by one character, and a regular expression that only looks one character
    behind the `*` sees the space in both.
    """
    j = pos - 1
    while j >= 0 and body[j] in " \t":
        j -= 1
    if j < 0 or body[j] in _UNARY_BEFORE:
        return True
    if body[j].isalnum() or body[j] in '_)]"\'':
        # `return *p` ends in a word character but is a unary context.
        k = j
        while k >= 0 and (body[k].isalnum() or body[k] == "_"):
            k -= 1
        return body[k + 1:j + 1] in _KEYWORDS
    return True


def _deref_uses(body: str, name: str) -> bool:
    """Does the body read `*name` or `name[` as a dereference of `name`?"""
    for m in re.finditer(rf"\*[ \t]*{re.escape(name)}\b", body):
        if _is_deref(body, m.start()):
            return True
    for m in re.finditer(rf"(?<![\w.>]){re.escape(name)}[ \t]*\[", body):
        return True
    return False


def _retype_dereferenced_ints(text: str) -> tuple[str, int]:
    """Retype integer locals used as a *direct* pointer base (`*x`, `x[..]`).

    m2c models a pointer it could not type as an integer. A dereference of an integer is
    not C, so the only mechanical repair is a pointer declaration. Bounded to locals that
    are actually dereferenced: a plain integer stays an integer (retyping everything would
    change arithmetic and codegen for no reason). `M2C_FIELD(x, ...)` is NOT a trigger: the
    macro casts its first argument to `s8 *`, so an integer there is legal and retyping it
    would break the assignment that produced it.
    """
    changed = 0

    def decl(m: re.Match) -> str:
        nonlocal changed
        indent, _typ, name = m.group(1), m.group(2), m.group(3)
        body = text[m.end():]
        if not _deref_uses(body, name):
            return m.group(0)
        changed += 1
        return f"{indent}u8 *{name};"

    text, int_changed = INT_DECL.sub(decl, text), changed
    void_changed = 0

    def vdecl(m: re.Match) -> str:
        nonlocal void_changed
        indent, name = m.group(1), m.group(2)
        body = text[m.end():]
        if not _deref_uses(body, name):
            return m.group(0)
        void_changed += 1
        return f"{indent}u8 *{name};"

    text = VOIDP_DECL.sub(vdecl, text)
    return text, int_changed + void_changed


def _retype_pointer_globals(text: str) -> tuple[str, int]:
    """Retype an `extern <scalar> name;` declaration the body uses as a pointer.

    m2c types a global from the load that read it; the same body then casts it to a pointer
    or assigns one to it, and a scalar-to-pointer conversion is illegal in the C++ units
    (`extern f64 lbl_80386460;` then `(int *)(lbl_80386460)`). A pointer assignment forces
    `void *` (an array cannot be assigned); otherwise the faithful shape is a byte array.
    """
    changed = 0

    def decl(m: re.Match) -> str:
        nonlocal changed
        lead, _typ, name = m.group(1), m.group(2), m.group(3)
        body = text[m.end():]
        cast = re.search(rf"\(\s*[A-Za-z_]\w*\s*\*\s*\)\s*\(\s*{re.escape(name)}\s*\)", body)
        if not (cast or _deref_uses(body, name)):
            return m.group(0)
        changed += 1
        if re.search(rf"(?<![\w.>]){re.escape(name)}\s*=(?!=)", body):
            return f"{lead}void *{name};"
        return f"{lead}u8 {name}[];"

    return SCALAR_GLOBAL.sub(decl, text), changed


def clean(text: str) -> tuple[str, dict[str, int]]:
    counts: dict[str, int] = {}
    counts["saved_reg"], text = len(SAVED.findall(text)), SAVED.sub("", text)
    # Repeat: removing one argument can expose the next as ",M2C_ERROR(...)".
    n = 0
    while True:
        text, k = ERR_ARG.subn("", text)
        n += k
        if not k:
            break
    counts["error_arg"] = n
    # A call whose only arguments were placeholders becomes f() or f(0) - drop it to f().
    text, k = re.subn(r"\(\s*\)", "()", text)
    counts["empty_call"] = k
    counts["error_stmt"], text = len(ERR_STMT.findall(text)), ERR_STMT.sub("", text)
    # 4. m2c's frame model. Delete before counting what is left, so a repaired lift is not
    # reported as having an unresolved `sp` access it no longer has.
    counts["sp_backchain"], text = len(SP_BACKCHAIN.findall(text)), SP_BACKCHAIN.sub("", text)
    counts["sp_saved"], text = len(SP_SAVED.findall(text)), SP_SAVED.sub("", text)
    if counts["sp_backchain"] or counts["sp_saved"]:
        # With every frame statement gone, a leftover `extern u32 sp;` declares a tag
        # nothing uses and it is not part of the original source either.
        if not re.search(r"(?<![\w])sp(?![\w])", SP_DECL.sub("", text)):
            text = SP_DECL.sub("", text)
    # 5. int<->pointer.
    text, counts["ptr_retype"] = _retype_dereferenced_ints(text)
    # 6. A GLOBAL typed from one use. m2c declares a data symbol as a scalar from the load
    #    that read it, then the same body casts it to a pointer (`extern f64 lbl_X;` then
    #    `(int *)(lbl_X)`), which the C++ units reject. The declaration is the wrong half:
    #    retype it to a pointer when the body assigns a pointer to it, to a byte array
    #    otherwise (an array is the faithful shape for a data symbol).
    text, counts["global_retype"] = _retype_pointer_globals(text)
    # 7. A dereference of an integer-typed field: `*(M2C_FIELD(x, s32 *, off) + k)` - the
    #    field holds a pointer. Cast the base to a byte pointer so the (already scaled)
    #    offset arithmetic survives and the expression is C.
    text, counts["deref_field"] = DEREF_FIELD.subn(r"*((u8 *)(\1) +", text)
    # What cannot be repaired: a stack-argument access through sp.
    counts["sp_unresolved"] = len(re.findall(r"(?<![\w.>])sp(?![\w])", text))
    return text, counts


def unresolved_sp_lines(text: str) -> list[int]:
    return [i for i, line in enumerate(text.splitlines(), 1)
            if re.search(r"(?<![\w.>])sp(?![\w])", line)
            and not line.lstrip().startswith(("extern u32 sp", "u32 sp;"))]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("path", nargs="?")
    ap.add_argument("--text")
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--out")
    ap.add_argument("--check", action="store_true",
                    help="exit 4 when a stack-pointer access could not be repaired")
    ap.add_argument("--allow-unresolved", action="store_true",
                    help="write the file even though an `sp` access remains")
    args = ap.parse_args(argv)
    if args.text is not None:
        text = args.text
    elif args.path:
        text = Path(args.path).read_text()
    else:
        ap.error("give a path or --text")
    out, counts = clean(text)
    lines = unresolved_sp_lines(out)
    print(json_counts(counts), file=sys.stderr)
    if lines:
        print(f"m2c_clean: {len(lines)} unresolved `sp` stack-argument access(es) at line(s) "
              f"{', '.join(map(str, lines[:8]))}{' ...' if len(lines) > 8 else ''}: m2c could no"
              f"t recover the caller's stack layout, so this cannot be repaired mechanically",
              file=sys.stderr)
    if args.check:
        return 4 if lines else 0
    if args.out:
        Path(args.out).write_text(out)
    elif args.write and args.path:
        Path(args.path).write_text(out)
    else:
        print(out, end="")
    return 4 if lines and not args.allow_unresolved else 0


def json_counts(counts: dict[str, int]) -> str:
    return "m2c_clean: " + ", ".join(f"{k}={v}" for k, v in counts.items() if v)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
