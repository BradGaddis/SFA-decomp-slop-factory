#!/usr/bin/env python3
"""Lift a pool-family REL unit and rewrite the m2c output into retail source shape.

This is the mechanical half of the recipe (prologue removal, aligned local, allocator
state, M2C_FIELD -> pointer casts, function designators as words, scalar rodata reads).
It is not a solution on its own: the lift path has closed nothing without the hand
corrections recorded in `finding`.  It exists to make the first compile cheap.

    python3 tools/wpool2_poolize.py m8:fn_11_B24C /var/tmp/w_pool2/src/x.c
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402
import relpool_repair as R  # noqa: E402

SCALAR_RODATA = re.compile(r"^(lbl_\w*_rodata_\w+|lbl_rodata_\w+)$")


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


def field(text: str) -> str:
    """M2C_FIELD(a, T *, off) -> *(T *)(a + off), recursively (fields nest)."""
    while "M2C_FIELD(" in text:
        start = text.index("M2C_FIELD(")
        i, depth = start + len("M2C_FIELD("), 1
        while i < len(text) and depth:
            if text[i] == "(":
                depth += 1
            elif text[i] == ")":
                depth -= 1
            i += 1
        inner = text[start + len("M2C_FIELD("):i - 1]
        args = _split_args(inner)
        if len(args) != 3:
            break
        a, t, off = (x.strip() for x in args)
        off = off.rstrip("Uu")
        if a.startswith("&") and SCALAR_RODATA.match(a[1:]):
            a = a[1:]
        deref = f"( {a} )" if off in ("0", "0x0", "(s32)0") else f"( {a} + {off} )"
        if i < len(text) and text[i] == "(":
            call = f"(*( {t} ){deref})"
        elif "(*" in t:
            # A function address is stored as a plain word in retail.
            call = f"*( u32 * ){deref}"
        else:
            call = f"*( {t} ){deref}"
        text = text[:start] + call + text[i:]
    return text


def _argc(s: str) -> int:
    s = s.strip()
    if not s or s == "void":
        return 0
    return len(_split_args(s))


def proto_arity(text: str) -> str:
    """Drop a prototype whose arity disagrees with the retail call.

    m2c takes prototypes from ctx.h, which describes the callee's own signature; the
    caller may legitimately pass fewer registers (only the live-in ones).  A strict
    prototype then fails the compile.  `T name();` accepts the retail arity and the
    call is the source of truth.
    """
    pat = re.compile(r"(?m)^((?:__declspec\([^)]*\)\s*)?(?:extern\s+)?[\w *]+?\b(fn_\w+)\s*\()([^;{]*)(\)\s*;)")

    def fix(m: re.Match) -> str:
        name, args = m.group(2), m.group(3)
        want = _argc(args)
        if want == 0:
            return m.group(0)
        for c in re.finditer(rf"\b{re.escape(name)}\s*\(", text):
            i, depth = c.end(), 1
            while i < len(text) and depth:
                if text[i] == "(":
                    depth += 1
                elif text[i] == ")":
                    depth -= 1
                i += 1
            got = _argc(text[c.end():i - 1])
            if got != want:
                return f"extern u32 {name}();"
        return m.group(0)

    return pat.sub(fix, text)


def poolize(text: str) -> str:
    # The alignment prologue and the callee-save spills are m2c's model of the frame,
    # not statements in the function.  `repair` drops the canonical spellings; these
    # catch the hex-offset and converted forms it leaves behind.
    text = "\n".join(
        ln for ln in text.splitlines()
        if "saved_reg_" not in ln
        and not re.match(r"^\s*\*\([^;]*\( sp \+ [^)]*\) = sp;\s*$", ln))
    # M2C_UNK is m2c's "unknown type": every use is a byte offset or a word.
    text = text.replace("M2C_UNK **", "u8 **").replace("M2C_UNK *", "u8 *")
    text = text.replace("M2C_UNK", "u8")
    text = field(text)
    # A stored function address is a word, not an address-of-function.  Only function
    # designators are rewritten: `= &lbl_data;` is a real address of a data symbol.
    text = re.sub(r"= &(fn_\w+);", r"= (u32) \1;", text)
    text = re.sub(r"= (fn_\w+);", r"= (u32) \1;", text)
    # A pointer field holding a function address takes a pointer cast, not an integer.
    text = re.sub(r"(\*\( ?u8 \*\* ?\) ?\([^;]*?\)) = \(u32\) (fn_\w+);",
                  r"\1 = (u8 *) \2;", text)
    # Scalar rodata: retail loads lfs/lwz from a symbol; declare the array and index it.
    scalars = sorted(set(re.findall(r"^__declspec\(section \"\.data\"\) extern f32 (\w+);",
                                    text, re.M)))
    for s in scalars:
        text = re.sub(rf"^__declspec\(section \"\.data\"\) extern f32 {s};",
                      f"extern const f32 {s}[];", text, flags=re.M)
        text = re.sub(rf"\(f32\) {s}\b", f"{s}[0]", text)
    # A scalar rodata symbol used without a cast (m2c emits `x = lbl_...;`) is still
    # a load from that symbol's address in retail.
    for s in scalars:
        text = re.sub(rf"(?<![\w]){s}(?![\w\[])", f"{s}[0]", text)
    # m2c's `void *` parameters and temporaries take byte-offset arithmetic, which mwcc
    # rejects on void; the retail code addresses them as bytes.
    text = re.sub(r"\bvoid \*(arg\w+)", r"u8 *\1", text)
    text = re.sub(r"\bvoid \*(temp_\w+)", r"u8 *\1", text)
    # m2c sometimes types a pointer parameter `u32` yet dereferences it in a store.
    text = re.sub(r"(?<![\w*])\*(arg\d+)\b(?=\s*;)", r"*(s32 *)(\1)", text)
    # A function whose address is stored is often missing its prototype in the lift;
    # without a declaration mwcc treats the identifier as undefined.
    used = set(re.findall(r"\b(fn_[0-9A-Za-z_]+)\b", text))
    declared = set(re.findall(r"(?m)^\s*(?:extern\s+)?[\w *]+?\b(fn_[0-9A-Za-z_]+)\s*\(",
                              text))
    defined = set(re.findall(r"(?m)^[\w *]+?\b(fn_[0-9A-Za-z_]+)\s*\([^;]*\)\s*\{", text))
    missing = sorted(used - declared - defined)
    if missing:
        head = "\n".join(f"extern u32 {m}();" for m in missing)
        text = re.sub(r"(#include \"types.h\"\n)", r"\1" + head + "\n", text, count=1)
    text = re.sub(r"__declspec\(section \"\.data\"\) ", "", text)
    # m2c emits a bit-cast for an argument register it could not type.
    text = re.sub(r"M2C_BITWISE\(f32, \w+\)", "0", text)
    text = re.sub(r", M2C_ERROR\([^)]*\)", "", text)
    text = re.sub(r"M2C_ERROR\([^)]*\)", "0", text)
    return proto_arity(text)


def main(argv: list[str]) -> int:
    spec, dst = argv[0], Path(argv[1])
    module, _, unit = spec.partition(":")
    if not unit:
        module, unit = "main", module
    tmp = Path("/var/tmp/w_pool2/lift") / f"{module}__{unit}.c"
    M.lift(module, unit, tmp)
    text = R.repair(tmp.read_text(), module, unit)
    dst.parent.mkdir(parents=True, exist_ok=True)
    dst.write_text(poolize(text))
    print(dst)
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
