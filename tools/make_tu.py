#!/usr/bin/env python3
"""Assemble a joined-TU candidate from consecutive functions of a shipped SDK source.

usage:
    make_tu.py <out.c> <sdkfile> <unit:func> [<unit:func> ...]
               [--define A=B ...]
               [--extern "VAR=extern TYPE lbl_ADDR[N];" ...]

--define renames an SDK identifier to its retail symbol (a callee or a setter).
--extern replaces an SDK file/function-local static -- which retail owns as a
   separate data unit -- with a declaration of that data object, plus a #define so
   the body keeps its original spelling.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def extract(path: Path, func: str) -> str:
    text = path.read_text()
    m = re.search(rf"^(?:[A-Za-z_][\w \*]*?\b)?{re.escape(func)}\s*\([^;{{]*\)\s*\{{",
                  text, re.M)
    if not m:
        raise SystemExit(f"function {func} not found in {path}")
    start = text.rfind("\n", 0, m.start()) + 1
    depth = 0
    j = m.end() - 1
    while j < len(text):
        if text[j] == "{":
            depth += 1
        elif text[j] == "}":
            depth -= 1
            if depth == 0:
                return text[start:j + 1]
        j += 1
    raise SystemExit("unbalanced braces")


def declared_ident(decl: str) -> str:
    ids = re.findall(r"([A-Za-z_]\w*)\s*(?=\[|\s*;|\s*$)", decl)
    return ids[-1]


def main(argv):
    out = Path(argv[0])
    sdk = ROOT / argv[1]
    pairs, defines, externs, inject, protos = [], {}, {}, [], []
    i = 2
    while i < len(argv):
        if argv[i] == "--define":
            k, v = argv[i + 1].split("=")
            defines[k] = v
            i += 2
            continue
        if argv[i] == "--proto":
            protos.append(argv[i + 1])
            i += 2
            continue
        if argv[i] == "--extern":
            var, decl = argv[i + 1].split("=", 1)
            externs[var] = (declared_ident(decl), decl)
            i += 2
            continue
        if argv[i] == "--inject":
            inject.append(Path(argv[i + 1]).read_text().rstrip("\n").split("\n"))
            i += 2
            continue
        unit, func = argv[i].split(":")
        pairs.append((unit, func))
        i += 1

    first = int(pairs[0][0].split("_")[-1], 16)
    last = int(pairs[-1][0].split("_")[-1], 16)
    header = [f"/* {sdk.name} - reconstructed retail translation unit.",
              " *",
              f" * One object = one unit: .text 0x{first:08X}-0x{last:08X} covers these",
              " * retail split units, in order:"]
    for unit, func in pairs:
        header.append(f" *   0x{int(unit.split('_')[-1], 16):08X}  {unit}   ({func})")
    header.append(" */")

    lines = list(header)
    lines.append("")
    if "/gx/" in str(sdk):
        lines += ["#include <dolphin/gx.h>", "#include <dolphin/os.h>", "",
                  '#include "__gx.h"', ""]
    elif "/card/" in str(sdk):
        lines += ["#include <dolphin/card.h>", "", '#include "__card.h"', ""]
    else:
        lines += ["#include <dolphin/os.h>", ""]

    lines += [f"#define {func} {unit}" for unit, func in pairs]
    lines += [f"#define {k} {v}" for k, v in defines.items()]
    lines += [p + ";" for p in protos]
    for _var, (_ident, decl) in externs.items():
        lines.append(decl)
    for var, (ident, _decl) in externs.items():
        lines.append(f"#define {var} {ident}")
    for block in inject:
        lines += block
    lines.append("")

    for unit, func in pairs:
        body = extract(sdk, func)
        for var in externs:
            body = re.sub(r"\n[ \t]*static[^;{]*?\b" + re.escape(var) +
                          r"\s*\[[^\]]*\]\s*=\s*\{[^}]*\};", "", body)
        lines.append(body)
        lines.append("")
    out.write_text("\n".join(lines))
    print(f"wrote {out} ({len(pairs)} functions)")


if __name__ == "__main__":
    main(sys.argv[1:])
