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
                   flags: list[str] | None = None) -> list[tuple[int, str]]:
    """(line, error message) per diagnostic block.

    mwcc prints a diagnostic as `#  <line>: <code>` followed by `#   Error:  ^^^` and the
    message.  Only the message names the *class* of error, so it is what the rules match on;
    the code line is carried along so a no-match report is readable.
    """
    src = work / "t.c"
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
    """m2c types a callee from one call site; the body calls it with other arities.

    The callee is declared once and called several ways, so no fixed parameter list can be
    right.  Making the tail of the declaration variadic is the only repair that does not
    invent parameters - and for a caller on the PowerPC EABI it does not change how the
    arguments it does pass are passed.
    """
    m = re.search(r"function call '(\w+)\(([^)]*)\)' does not match '(\w+)\(([^)]*)\)'", msg)
    if not m:
        return None
    fn = m.group(1)
    lines = text.split("\n")
    for i, l in enumerate(lines):
        mm = re.search(rf"\b{re.escape(fn)}\s*\(([^)]*)\)\s*(/\*[^*]*\*/)?\s*;", l)
        if not mm or l.lstrip().startswith("if") or "=" in l.split(fn)[0]:
            continue
        params = [p.strip() for p in _split_args(mm.group(1))]
        if not params or params[-1] == "...":
            continue
        keep = params[:1] + ["..."] if len(params) > 1 else ["..."]
        lines[i] = l[: mm.start(1)] + ", ".join(keep) + l[mm.end(1):]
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
    m = re.match(r"^(\s*)([A-Za-z_]\w*)\s*=\s*.+;\s*$", src)
    if m:
        name = m.group(2)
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
    # Otherwise cast the first argument of the call on this line (paren-aware).
    cm = re.search(r"\b(\w+)\s*\(", src)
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
    for m in PTR_DECL.finditer(text):
        n = m.group(1)
        out = re.sub(rf"(?<![\w*(]){re.escape(n)}\b(?!\s*\[)", f"(u32) {n}", out)
    out = out.replace("(u32) (u32)", "(u32)")
    if out == src:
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
    lv = re.match(r"^(\s*)\*\s*([A-Za-z_]\w*)\s*=", lines[ln])
    if lv:
        # A store through an m2c temp that it typed as an integer: cast the target.  Do not
        # retype the temp - it is also assigned from integer arithmetic elsewhere.
        lines[ln] = f"{lv.group(1)}*(u8 *) {lv.group(2)}" + lines[ln][lv.end(2):]
        return "\n".join(lines)
    out = _cast_first_deref_base(lines[ln])
    if out is None:
        out = _cast_first_deref_base(lines[ln], allow_ident=False)
    if out is None:
        return None
    lines[ln] = out
    return "\n".join(lines)


RULES = (rule_undeclared, rule_arity, rule_conversion, rule_illegal_operand,
         rule_ptr_int_mismatch, rule_pointer_required)


def fix(text: str, unit: str, work: Path, rounds: int = 60,
        compiler: str = "GC/1.3",
        flags: list[str] | None = None) -> tuple[str, list[str], str]:
    applied: list[str] = []
    tried: set[tuple[int, str]] = set()
    for _ in range(rounds):
        errs = compile_errors(text, unit, work, compiler, flags)
        if not errs:
            return text, applied, ""
        line, msg = errs[0]
        for rule in RULES:
            key = (line, rule.__name__)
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
