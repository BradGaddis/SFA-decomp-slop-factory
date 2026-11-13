#!/usr/bin/env python3
"""Default post-lift repairs that make an m2c body match the shipped frame.

m2c models a stack frame it does not own: it seeds one pseudo-argument per
`sp<offset>` access and, for the dynamically-aligned frame MWCC emits here,
emits its own prologue (`*(sp + (-0x2F0 - ((s32) sp & 0xF))) = sp;`).  A body
written that way either does not compile (`sp` is undeclared) or pays a second
prologue, and every local access is relative to the wrong base.

Three measured levers live here, all default-on in `match.lift`:

1. **frame base.**  `u8 sp_frame[N] __attribute__((aligned(16)))` replaces the
   pseudo-arguments.  MWCC places that array at `r1 + O`, so the m2c slot
   `sp<off>` (which retail addresses as `off(r1)`) must be defined as
   `sp_frame + (off - O)`.  O is not constant: it is 0x20 on m8:fn_11_13240
   and 0x10 on main:fn_800ACF04.  `calibrate_shift()` therefore measures it
   from the candidate's own access offsets against retail's instead of
   assuming a value.
2. **frame size.**  The array length decides the prologue's `subfic -N`.  A
   fresh guess is `frame_total - 0x60`; `calibrate_size()` reads the candidate
   prologue and corrects the length until it equals retail's total.
3. **one-addis compare.**  m2c rewrites retail's `addis rD,rS,1; cmplwi
   rD,0xffff` as `(u32)(x + 0x10000) == -1U`.  `== -1U` compiles to two
   `addis`; `== 0xFFFF` compiles to the one retail has.  The rewrite is only
   applied when the asm really contains a `cmplwi ..., 0xffff`.

`strip_protos()` removes call arities m2c invented (a phantom argument the body
passes still compiles; a wrong prototype makes MWCC reject the call).

Nothing here installs or writes to src/; it rewrites a lifted body in place.
"""
from __future__ import annotations

import collections
import re
from pathlib import Path

WIDTH = (("stfs", "f32"), ("lfs", "f32"), ("stfd", "f64"), ("lfd", "f64"),
         ("lhz", "u16"), ("sth", "u16"), ("lha", "s16"), ("sha", "s16"),
         ("lbz", "u8"), ("stb", "u8"), ("lwz", "s32"), ("stw", "s32"))

SLOT = re.compile(r"\barg_sp([0-9A-Fa-f]+)\b")
SIG = re.compile(r"^(\w[\w ]*)\((.*)\)\s*\{$")


def detect_frame_total(asm_text: str) -> int | None:
    """The dynamic frame size in bytes, from the retail prologue.

    Only the dynamically-aligned idiom is a frame this module owns:
    `clrlwi r11,r1,28; mr r12,r1; subfic r11,r11,-N; stwux r1,r1,r11`.  A plain
    `stwu r1,-N(r1)` is a conventional frame whose m2c `sp` slots are a
    different problem, and rewriting it here regressed main:tu_c15 from 11.48
    to 2.57, so it is deliberately not detected.
    """
    for line in asm_text.splitlines():
        if "*/" in line:
            line = line.split("*/", 1)[1]
        m = re.search(r"\bsubfic\s+r\d+\s*,\s*r\d+\s*,\s*(-?0x[0-9A-Fa-f]+|-?\d+)", line)
        if m:
            value = int(m.group(1), 0)
            if value < 0:
                return -value
    return None


def _split_args(s: str) -> list[str]:
    out, depth, cur = [], 0, ""
    for ch in s:
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def _slot_widths(asm_text: str) -> dict[int, collections.Counter]:
    width: dict[int, collections.Counter] = collections.defaultdict(collections.Counter)
    for line in asm_text.splitlines():
        if "*/" not in line:
            continue
        rest = line.split("*/", 1)[1].strip()
        if not rest:
            continue
        parts = rest.split(None, 1)
        op = parts[0]
        ops = parts[1] if len(parts) > 1 else ""
        for off in re.findall(r"(-?0x[0-9A-Fa-f]+)\(r1\)", ops):
            width[int(off, 16)][op] += 1
    return width


def _slot_type(width, off: int, default: str = "s32") -> str:
    ops = width.get(off)
    if ops:
        for op, ty in WIDTH:
            if op in ops:
                return ty
    return default


def frameify(text: str, asm_text: str, size: int, shift: int,
             slot_default: str = "s32") -> str:
    """Replace m2c's `sp` pseudo-arguments with one aligned local array.

    `shift` is `-O`, the placement offset of the array below r1: slot `sp<off>`
    is defined at `sp_frame + (off + shift)`.
    """
    width = _slot_widths(asm_text)
    lines = text.split("\n")
    sig_i = next((i for i, l in enumerate(lines)
                  if SIG.match(l) and l.rstrip().endswith("{")), None)
    if sig_i is None:
        return text
    sig = lines[sig_i]
    ret, params = SIG.match(sig).groups()
    ftypes: dict[str, str] = {}
    kept: list[str] = []
    for arg in _split_args(params):
        m = re.match(r"^(.*?)(\**)\s*(arg_sp[0-9A-Fa-f]+)$", arg)
        if m:
            ftypes[m.group(3)] = (m.group(1).strip() + m.group(2)).strip()
            continue
        kept.append(arg)

    body_text = "\n".join(lines[sig_i:])
    for name in set(SLOT.findall(body_text)):
        slot = f"arg_sp{name}"
        if slot not in ftypes:
            ftypes[slot] = _slot_type(width, int(name, 16), slot_default)

    defines = []
    for name in sorted(ftypes, key=lambda n: int(n[6:], 16)):
        off = int(name[6:], 16) + shift
        sign = "-" if off < 0 else "+"
        defines.append(f"#define {name} (*(%s *)(sp_frame {sign} 0x%X))"
                       % (ftypes[name], abs(off)))

    drop = re.compile(r"^\s*(M2C_FIELD\(sp,|saved_reg_|\*\(sp\s*\+)")
    body = [l for l in lines if not drop.match(l)]
    new_sig = "%s(%s) {" % (ret, ", ".join(kept))
    out = "\n".join(body).replace(sig, new_sig, 1)
    out = re.sub(r"^(\s*)void \*(\w+);", r"\1u8 *\2;", out, flags=re.M)
    decl = "\n    u8 sp_frame[%d] __attribute__((aligned(16)));\n%s\n" % (
        size, "\n".join(defines))
    return out.replace(new_sig, new_sig + decl, 1)


def strip_protos(text: str) -> tuple[str, int]:
    """Drop every call arity (keep the return type); mwcc then accepts any call."""
    lines = text.split("\n")
    sig_i = next((i for i, l in enumerate(lines)
                  if SIG.match(l) and l.rstrip().endswith("{")), None)
    if sig_i is None:
        return text, 0
    head = "\n".join(lines[:sig_i])
    body = "\n".join(lines[sig_i:])
    decl = re.compile(r"^(?:extern\s+)?([A-Za-z_]\w*(?:\s*\*+)?)\s+([A-Za-z_]\w*)"
                      r"\s*\(([^;]*)\)\s*;", re.M)
    head, n = decl.subn(lambda m: "extern %s %s();" % (m.group(1), m.group(2)), head)
    return head + "\n" + body, n


def normalize_wide_compare(text: str, asm_text: str) -> str:
    """`(u32)(x + 0x10000) == -1U` -> `== 0xFFFF` when retail compares 0xffff.

    m2c renders the retail `cmplwi rD,0xffff` as a full-width -1 comparison.
    `== -1U` needs two `addis` to materialise 0xffffffff; `== 0xFFFF` is the
    single `addis` retail has.  Guarded on the asm really containing the
    compare so the rewrite cannot touch an unrelated -1.
    """
    if not re.search(r"\bcmplwi\s+r\d+\s*,\s*0xffff\b", asm_text, re.I):
        return text
    out = []
    for line in text.splitlines():
        if ("(u32)" in line and re.search(r"\+\s*0x[0-9A-Fa-f]+", line)
                and re.search(r"[!=]=\s*-1U\b", line)):
            line = re.sub(r"([!=]=\s*)-1U\b", r"\g<1>0xFFFF", line)
        out.append(line)
    return "\n".join(out)


def _split_call(text: str, open_idx: int) -> tuple[list[str], int] | None:
    """Split the argument list of the call whose `(` is at open_idx.

    Returns (args, index_after_close).  Handles nesting; a top-level comma
    separates arguments.
    """
    if open_idx >= len(text) or text[open_idx] != "(":
        return None
    depth, start, args = 0, open_idx + 1, []
    for i in range(open_idx, len(text)):
        ch = text[i]
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
            if depth == 0:
                args.append(text[start:i].strip())
                return args, i + 1
        elif ch == "," and depth == 1:
            args.append(text[start:i].strip())
            start = i + 1
    return None


def materialize_bitwise(text: str) -> str:
    """Rewrite M2C_BITWISE so both lvalue and rvalue uses compile.

    - a bare-identifier operand is an lvalue: inline reinterpretation;
    - any other operand is an rvalue, which cannot have its address taken.
      It is stored in a `void *` temporary (4 bytes, matching the 32-bit
      registers m2c's bitwise conversions are defined on) and the temporary is
      reinterpreted, which is exactly what the machine code does.

    Runs to a fixed point because the replacement is itself nested inside
    other M2C_BITWISE calls in some lifts.
    """
    counter = 0
    temps: list[tuple[str, str]] = []
    for _ in range(10000):
        if "M2C_BITWISE(" not in text:
            break
        idx = text.index("M2C_BITWISE(")
        parsed = _split_call(text, idx + len("M2C_BITWISE"))
        if parsed is None:
            break
        args, end = parsed
        if len(args) != 2:
            break
        ty, expr = args[0], args[1]
        if re.fullmatch(r"[A-Za-z_]\w*", expr):
            repl = "(*( %s *)(void *)&(%s))" % (ty, expr)
            text = text[:idx] + repl + text[end:]
            continue
        counter += 1
        name = "__m2c_bw%d" % counter
        temps.append((name, expr))
        repl = "(*( %s *)(void *)&%s)" % (ty, name)
        text = text[:idx] + repl + text[end:]
        # Insert the materialisation before the statement containing it.  m2c
        # emits one statement per line; a multi-line statement is handled by
        # backing up to the previous newline.
        stmt = text.rfind("\n", 0, idx) + 1
        indent = re.match(r"[ \t]*", text[stmt:]).group(0)
        text = (text[:stmt] + "%s%s = (%s);\n"
                % (indent, name, expr) + text[stmt:])
    if temps:
        # A block-scope declaration must precede the block's statements in
        # MWCC's C, and `__typeof__` must see m2c's own temporaries, so the
        # declarations go after the last local declaration following the
        # function's opening brace.
        lines = text.split("\n")
        sig = next((i for i, l in enumerate(lines)
                    if SIG.match(l) and l.rstrip().endswith("{")), None)
        if sig is not None:
            at = sig + 1
            decl = re.compile(r"^\s*(?:#define\b|#undef\b|"
                              r"(?:u8|s8|u16|s16|u32|s32|f32|f64|void|M2C_UNK|"
                              r"[A-Za-z_]\w*(?:\s*\*+)?)\b\s*"
                              r"[A-Za-z_]\w*\s*(?:\[[^\]]*\])?\s*;\s*$)")
            # A declaration must be `<type> <name>;` or `<type> <name>[N];`.  The
            # looser `[^=;]*;` form this replaces also matched a *call statement*
            # (`fn_80106DBC(&sp8, &x);` has no `=` and ends in `;`), so the
            # materialised `__m2c_bw` temporaries were declared after the first
            # statement and MWCC rejected the body as a C89 declaration-after-
            # statement ("expression syntax error" at `f32 __m2c_bw1;`).  Any unit
            # whose first body statement is a call hit this.
            while at < len(lines) and (not lines[at].strip()
                                       or decl.match(lines[at])):
                at += 1
            def _readback(name: str) -> str | None:
                # The body reads the temp back through `*(T *)(void *)&name`, so T
                # is the type the materialisation must produce.  `__typeof__(expr)`
                # is not legal C under MWCC (it reports "expression syntax error" at
                # `__typeof__`), so a call/expression whose return type m2c could not
                # name is typed from that read-back instead of from the expression.
                for pat in (
                    r"\*\s*\(\s*([A-Za-z_]\w*)\s*\*\s*\)\s*\(\s*void\s*\*\s*\)\s*&\s*" + re.escape(name),
                    r"\*\s*\(\s*([A-Za-z_]\w*)\s*\*\s*\)\s*&\s*" + re.escape(name),
                    r"\(\s*([A-Za-z_]\w*)\s*\*\s*\)\s*&\s*" + re.escape(name),
                ):
                    m = re.search(pat, text)
                    if m:
                        return m.group(1)
                return None

            def decl(n: str, e: str) -> str:
                # A const float operand would make `__typeof__(expr)` a `const`
                # type, which a temporary cannot be assigned; a plain float type
                # is what the machine code actually stores.  A call expression's
                # type is the temp's read-back type (the bit pattern the body
                # reinterprets), never `__typeof__(expr)` (illegal under MWCC).
                if re.search(r"\b(f64|double)\b", e):
                    ty = "f64"
                elif re.search(r"\b(f32|float)\b", e):
                    ty = "f32"
                else:
                    ty = _readback(n) or "u32"
                return "    %s %s;" % (ty, n)
            lines[at:at] = [decl(n, e) for n, e in temps]
            text = "\n".join(lines)
    return text


def bitwise_reinterpret(text: str) -> str:
    """Reinterpret only the lvalue M2C_BITWISE spellings; keep the macro numeric.

    m2c's M2C_BITWISE is a bit reinterpretation, but the repo macro
    (include/m2c_macros.h) is a numeric cast.  A blanket reinterpretation macro
    (`*(type *)(void *)&(expr)`) cannot take the address of an rvalue, which is
    most of m2c's uses (`M2C_BITWISE(s32 *, (f32)x / y)`), and a blanket numeric
    cast rejects the float-to-pointer uses (`M2C_BITWISE(f32 *, lbl)`).

    Both appear in one body, so the spelling is rewritten per occurrence: a
    bare identifier is an lvalue and gets the reinterpretation inline, and
    everything else stays on the numeric macro.  No new macro is defined, so
    the body still compiles against the project's own header.
    """
    return re.sub(r"M2C_BITWISE\(\s*([A-Za-z_]\w*(?:\s*\*+)?)\s*,\s*"
                  r"([A-Za-z_]\w*)\s*\)",
                  r"(*( \1 *)(void *)&(\2))", text)


def normalize_void_compare(text: str) -> str:
    """`(u32) x == (void *) y` -> compare the address as the same width.

    m2c types one side of a pointer equality as `u32` and the other as
    `void *`; MWCC rejects the mixed comparison ("illegal operand").  Gekko
    pointers are 32-bit, so the value comparison is unchanged.
    """
    out = []
    for line in text.splitlines():
        if re.search(r"\(u32\)", line) and re.search(r"[!=]=", line):
            line = re.sub(r"(\(u32\)[^=!<>;]*?[=!]=)\s*\(void \*\)", r"\1 (u32)", line)
        out.append(line)
    return "\n".join(out)


def access_offsets(objdump_text: str) -> set[int]:
    """r1-relative memory offsets in an objdump stream, for calibration."""
    out = set()
    for line in objdump_text.splitlines():
        m = re.search(r"\b(?:lwz|stw|lbz|stb|lhz|sth|lha|sha|lfs|stfs|lfd|stfd|"
                      r"lmw|stmw|addi|la)\s+r?\d+\s*,\s*(-?0x[0-9A-Fa-f]+|-?\d+)\(r1\)",
                      line)
        if m:
            out.add(int(m.group(1), 0))
    return out


def _retail_offsets(asm_text: str) -> set[int]:
    out = set()
    for line in asm_text.splitlines():
        if "*/" not in line:
            continue
        rest = line.split("*/", 1)[1]
        m = re.search(r"\b(?:lwz|stw|lbz|stb|lhz|sth|lha|sha|lfs|stfs|lfd|stfd|"
                      r"lmw|stmw|addi|la)\s+r?\d+\s*,\s*(-?0x[0-9A-Fa-f]+|-?\d+)\(r1\)",
                      rest)
        if m:
            out.add(int(m.group(1), 0))
    return out


def calibrate_shift(candidate_offsets: set[int], retail_offsets: set[int]) -> int:
    """Best `shift` such that `{c + shift}` lines up with retail's offsets.

    shift = -placement: slot sp<off> must become `sp_frame + (off - O)`.
    """
    if not candidate_offsets or not retail_offsets:
        return -0x20
    best, best_score = -0x20, -1
    for shift in range(-0x80, 0x84, 4):
        score = len({c + shift for c in candidate_offsets} & retail_offsets)
        if score > best_score or (score == best_score and abs(shift) < abs(best)):
            best, best_score = shift, score
    return best


def calibrate_size(total: int, candidate_total: int | None, size: int) -> int:
    if candidate_total is None or candidate_total == total:
        return size
    return max(0x10, size + (total - candidate_total))
