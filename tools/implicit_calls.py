#!/usr/bin/env python3
"""Report calls the source makes without a declaration in scope (defect #1189).

CodeWarrior compiles C89, so `fn_80012345(x, 1.5f);` with no prototype is legal: the argument
is promoted or DROPPED according to the implicit-int rule, the object loses a word or two at
every such call site, and the body scores as "close" for a reason no diff of the SOURCE can
explain. Nothing in the toolchain says a word about it, so a lane can spend a wave editing a
call that silently lost its float.

This is a text-level check, deliberately conservative and never a gate:

  * a call to `name(` counts only when `name` also appears in the object's UNDEFINED symbols
    (so local helpers, macros and static functions never trip it);
  * `name` must not be declared in the source itself: no prototype line, no `extern`
    declaration, no function definition;
  * a source that includes a project header may still have the prototype in the header, so the
    report says "possibly declared in an included header" rather than claiming certainty.

    python3 tools/implicit_calls.py <source.c> <object.o>
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

_KEYWORDS = {
    "if", "for", "while", "switch", "return", "sizeof", "do", "else", "case", "goto", "break",
    "continue", "default", "typedef", "struct", "union", "enum", "static", "extern", "const",
    "volatile", "unsigned", "signed", "void", "char", "short", "int", "long", "float", "double",
    "defined", "__declspec", "__attribute__", "asm", "__asm", "defined", "alignof",
}
_CALL = re.compile(r"\b([A-Za-z_]\w*)\s*\(")


def undefined_symbols(obj: Path) -> set[str]:
    """The object's UNDEFINED symbols (what the linker has to resolve)."""
    try:
        import match as M  # noqa: PLC0415

        out = set()
        for line in M.run([str(M.BIN / "powerpc-eabi-readelf"), "-sW", str(obj)]).stdout.splitlines():
            if " UND " not in line:
                continue
            parts = line.split()
            if parts:
                out.add(parts[-1].split("@")[0])
        return out
    except Exception:  # noqa: BLE001 - no object means no answer
        return set()


def declared_in_source(text: str) -> set[str]:
    """Names the source itself declares: prototypes, externs, definitions.

    A CALL must never count as a declaration: `fn_80123456(a, 1.5f);` matches "identifier,
    parens, semicolon" just as a prototype does, and treating it as declared made the scan
    report nothing at all. A declaration has a TYPE token before the name, so the name can
    never be the first token on the line.
    """
    names: set[str] = set()
    decl = re.compile(
        r"^(?:extern\s+)?((?:unsigned|signed|const|volatile|static|struct\s+\w+|\w+)"
        r"(?:\s*\*+)?)\s+(\w+)\s*\(")
    for line in text.splitlines():
        ls = line.strip()
        if not ls or ls.startswith(("#", "//", "/*", "*")):
            continue
        m = decl.match(ls)
        if m and m.group(1) not in ("return", "else"):
            names.add(m.group(2))
        if ls.startswith("extern"):
            for m2 in re.finditer(r"\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*;", ls):
                names.add(m2.group(1))
    return names


def scan(source: Path, obj: Path) -> dict:
    text = source.read_text(errors="replace")
    undefined = undefined_symbols(obj)
    declared = declared_in_source(text)
    included = bool(re.search(r'(?m)^\s*#\s*include\s*"', text))
    suspects, seen = [], set()
    for m in _CALL.finditer(text):
        name = m.group(1)
        if name in _KEYWORDS or name in declared or name in seen:
            continue
        if name not in undefined:
            continue
        seen.add(name)
        suspects.append(name)
    return {
        "implicit_calls": suspects,
        "possibly_declared_in_header": included,
        "means": ("these functions are called with no declaration in this source and are "
                  "undefined in the object, so the compiler used C89 implicit-int: any float "
                  "argument at those call sites is DROPPED and the object loses words there. "
                  "Declare the prototype (or include the header) and re-measure before "
                  "editing the call"
                  + ("; this source includes a project header, so a prototype MAY be there - "
                     "check before adding a duplicate declaration" if included else "")),
    }


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: implicit_calls.py <source.c> <object.o>")
    out = scan(Path(argv[0]), Path(argv[1]))
    print(out["means"])
    print(", ".join(out["implicit_calls"]) or "(none)")
    return 0 if not out["implicit_calls"] else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
