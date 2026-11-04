#!/usr/bin/env python3
"""w_auto_s: repair the m2c artefacts that stop a lift from compiling at all.

`m2c_clean.py` removes four artefacts (saved_reg initialisers, M2C_ERROR call arguments,
empty-call `( )`, whole-statement M2C_ERROR). 59 % of the 460 units in the small band still
fail to compile, and every one of them is unmeasurable until it builds. The remaining
artefacts are mechanical and this pass removes them:

  * an identifier m2c used but never declared (`unkspB`, `sp40`, `temp_r9`, `var_r3_2`) -
    declared at the top of the body with the width its name implies (f32 for `*_fN`,
    otherwise u32);
  * a dereference of one of those pseudo-registers (`*var_r3`) - given an explicit cast so
    the expression is a pointer. Declaration lines are skipped: rewriting `void *temp_r3;`
    into `void *((u32 *) temp_r3);` is what a section-wide regex did to the first 60 units;
  * an `M2C_ERROR(...)` left inside an expression - replaced with `0`;
  * a function address assigned to a u32 field - cast through `void *`.

None of this invents code: every edit is a type or a token m2c added, and the body is then
scored like any other candidate. A unit repaired here that scores 100 % still has to pass
`unit_sections.py` before it can be submitted.

    python3 tools/w_auto_s_clean2.py /var/tmp/w_auto_s/src/x.c --write
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

PSEUDO = re.compile(r"^(?:unksp|sp)[0-9A-Fa-f]+$|^(?:temp|var)_[rf]\w+$|^saved_reg_[rf]\w+$")
DECL = re.compile(r"^[ \t]*(?:[A-Za-z_]\w*[ \t]+)+\*?[A-Za-z_]\w*[ \t]*"
                  r"(?:\[[^\]]*\])?[ \t]*;")
DEREF = re.compile(r"\*([A-Za-z_]\w*)(?![(\w])")
KEYWORDS = {
    "return", "if", "else", "while", "for", "do", "switch", "case", "default", "break",
    "continue", "goto", "sizeof", "void", "u8", "u16", "u32", "u64", "s8", "s16", "s32",
    "s64", "f32", "f64", "char", "int", "short", "long", "unsigned", "signed", "float",
    "double", "const", "static", "extern", "struct", "union", "enum", "M2C_FIELD",
    "M2C_UNK", "M2C_ERROR", "__declspec", "section", "BOOL", "TRUE", "FALSE", "NULL",
}


def clean(text: str) -> tuple[str, int]:
    edits = 0

    def drop_err(_m: "re.Match[str]") -> str:
        nonlocal edits
        edits += 1
        return "0"

    text = re.sub(r"\*?[ \t]*M2C_ERROR\([^()]*\)", drop_err, text)

    def deref_line(line: str) -> str:
        nonlocal edits
        if DECL.match(line):
            return line

        def one(m: "re.Match[str]") -> str:
            nonlocal edits
            edits += 1
            return f"*((u32 *) {m.group(1)})"
        return DEREF.sub(lambda m: one(m) if PSEUDO.match(m.group(1)) else m.group(0), line)

    text = "\n".join(deref_line(line) for line in text.split("\n"))
    text = re.sub(r"\(u32\)[ \t]*(fn_[0-9A-Fa-f]+)", r"(u32) (void *) \1", text)

    body_start = text.find("{", text.find("fn_"))
    if body_start < 0:
        return text, edits
    body = text[body_start:]
    declared = set(re.findall(r"\b(\w+)\s*(?:\[[^\]]*\])?\s*;", body))
    used = set(re.findall(r"\b[A-Za-z_]\w*\b", body))
    unknown = sorted(n for n in (used - declared - KEYWORDS)
                     if PSEUDO.match(n) and not n.startswith("fn_"))
    if not unknown:
        return text, edits
    decls = [f"    f32 {n};" if re.search(r"_f\d", n) else f"    u32 {n};"
             for n in unknown]
    nl = text.find("\n", body_start)
    text = text[:nl + 1] + "\n".join(decls) + "\n" + text[nl + 1:]
    return text, edits + len(unknown)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("path")
    ap.add_argument("--write", action="store_true")
    a = ap.parse_args(argv)
    p = Path(a.path)
    text, edits = clean(p.read_text())
    if a.write:
        p.write_text(text)
    else:
        print(text, end="")
    print(f"w_auto_s_clean2: {edits} edit(s)", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
