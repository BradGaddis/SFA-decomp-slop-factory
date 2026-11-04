#!/usr/bin/env python3
"""Turn a retail unit's `.s` listing into a C file of `asm void` blocks, verbatim.

A large part of the SDK is hand-written assembly and the retail object keeps it as assembly.
For those units the source is the listing: every instruction, every label and every branch is
already final, so the reconstruction is a transcription, not a reconstruction.  Emitting one
asm block per `.fn` and compiling it reproduces the unit without a single allocation guess.

    python3 tools/w_mainmid_asmify.py main:OSContext -o /var/tmp/w_mainmid/src/OSContext.c
    python3 tools/w_mainmid_asmify.py main:OSContext --only __OSSaveFPUContext,OSLoadContext
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

INSN = re.compile(r"/\* [0-9A-F]{8} [0-9A-F]{8}\s+[0-9A-F ]+\*/\s+(\S+)\s*(.*)$")
FN = re.compile(r"^\.fn\s+(\w+),\s*(\w+)")

# dtk disassembles the way binutils prints; mwcc's assembler wants its own spelling.
#   f0..f31     -> fp0..fp31          (mwcc FPR names)
#   qr0         -> 0                  (numeric quantiser selector)
#   255         -> 0xFF               (mtfsf mask must be a hex literal)
#   .L_XXXXXXXX -> LX_XXXXXXXX        (a leading dot is not an identifier)
_QR = re.compile(r"\bqr([0-7])\b")
_FPR = re.compile(r"(?<![\w.])(f)(\d{1,2})\b")


def translate(text: str) -> str:
    text = re.sub(r"\.L_([0-9A-Fa-f]+)", r"LX_\1", text)
    text = _QR.sub(lambda m: m.group(1), text)
    text = _FPR.sub(lambda m: "fp" + m.group(2), text)
    text = re.sub(r"\bmtfsf 255\b", "mtfsf 0xFF", text)
    text = re.sub(r'"@\d+_([0-9A-Fa-f]+)"', r"lbl_\1", text)
    text = re.sub(r"\bHID2\b", "920", text)
    text = re.sub(r"\bcrclr cr(\d)eq\b", r"crclr 4*cr\1+eq", text)
    text = re.sub(r"\bcrset cr(\d)eq\b", r"crset 4*cr\1+eq", text)
    # An sda21 reference is `sym(r0)` in mwcc and carries the same SDA21 relocation the
    # retail object does. The `li rN, sym` form is the sda21 *address*, i.e. `addi rN, r0, sym`;
    # it has to be rewritten after the @sda21 suffix is gone or the pattern never matches.
    text = re.sub(r"@sda21\(r0\)", "(r0)", text)
    text = re.sub(r"@sda21", "", text)
    text = re.sub(r"\bli (r\d+), ([A-Za-z_]\w*)$", r"addi \1, r0, \2", text)
    return text


def parse(path: Path) -> list[dict]:
    fns: list[dict] = []
    cur = None
    for line in path.read_text().splitlines():
        m = FN.match(line)
        if m:
            cur = {"name": m.group(1), "scope": m.group(2), "lines": []}
            fns.append(cur)
            continue
        if line.startswith(".endfn"):
            cur = None
            continue
        if cur is None:
            continue
        ins = INSN.search(line)
        if ins:
            cur["lines"].append(translate(f"{ins.group(1)} {ins.group(2)}".rstrip()))
            continue
        lab = re.match(r"^(\.L_[0-9A-Fa-f]+):\s*$", line)
        if lab:
            cur["lines"].append(translate(lab.group(1)) + ":")
    return fns


EXT = re.compile(r"\b([A-Za-z_]\w*)@(?:ha|h|l)\b")
CALL = re.compile(r"^\s*b(?:l|lr|ctrl)?\s+([A-Za-z_]\w*)\s*$")
# a small-data reference survives translation as `sym(r0)`; a literal offset such as
# `0x1c(r0)` or `-0x4(r1)` starts with a digit/sign and must not be mistaken for a symbol.
SDA = re.compile(r"([A-Za-z_]\w*)\(r0\)")
# `addi rN, r0, sym` is the sda21 *address* form mwcc wants instead of dtk's `li rN, sym@sda21`.
ADDR0 = re.compile(r"addi r\d+, r0, ([A-Za-z_]\w*)$")


def externs(fns: list[dict]) -> list[str]:
    """Symbols the asm blocks reference by name: mwcc needs a declaration for each.

    Without one the assembler reports "illegal use of label (X), can only use label
    difference in this context" for `lis r4, X@ha`, so every @ha/@l operand and every
    `bl`/`b` target that is not defined in this listing has to exist as a symbol.
    """
    internal = {f["name"] for f in fns}
    labels = {line.rstrip(":") for f in fns for line in f["lines"] if line.endswith(":")}
    data: set[str] = set()
    code: set[str] = set()
    for f in fns:
        for line in f["lines"]:
            data.update(EXT.findall(line))
            data.update(SDA.findall(line))
            data.update(ADDR0.findall(line))
            m = CALL.match(line)
            if m and m.group(1) not in internal and m.group(1) not in labels:
                code.add(m.group(1))
    # A data symbol must not be declared as a function: mwcc's asm assembler dies with
    # "internal compiler error: PCodeAssembly.c Line: 510" when a `lfd sym@ha` targets a
    # function-typed symbol. Anything reached by `bl` must be function-typed.
    out: list[str] = []
    for n in sorted(data - internal - labels - code):
        # A *scalar* declaration is what makes mwcc emit the R_PPC_EMB_SDA21 relocation the
        # retail object carries; an array declaration turns the same reference into
        # R_PPC_ADDR16 and the sda21 form of the instruction disappears.
        out.append(f"extern u32 {n};")
    for n in sorted(code - internal - labels):
        out.append(f"extern void {n}(void);")
    return out


def emit(fns: list[dict], include, skip) -> str:
    out = [
        "/* Verbatim transcription of the retail listing: this unit is hand-written",
        " * assembly in the shipped SDK, so the body is the listing itself. */",
        "",
        "typedef unsigned int u32;",
        "typedef int s32;",
        "typedef unsigned char u8;",
        "",
    ]
    out.extend(externs(fns))
    out.append("")
    for fn in fns:
        if not fn["lines"]:
            continue
        if include and fn["name"] not in include:
            continue
        if fn["name"] in skip:
            continue
        storage = "static " if fn["scope"] == "local" else ""
        out.append(f"{storage}asm void {fn['name']}(void) {{")
        out.append("    nofralloc")
        for line in fn["lines"]:
            out.append("    " + line)
        out.append("}")
        out.append("")
    return "\n".join(out)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("-o", "--out", default="-")
    ap.add_argument("--only", default="")
    ap.add_argument("--skip", default="")
    a = ap.parse_args(argv)
    module, _, name = a.unit.rpartition(":")
    module = module or "main"
    path = (ROOT / "build" / "GF7E01" / ("" if module == "main" else module)
            / "asm" / f"{name}.s")
    if not path.is_file():
        sys.exit(f"no listing: {path}")
    fns = parse(path)
    text = emit(fns, {s for s in a.only.split(",") if s}, {s for s in a.skip.split(",") if s})
    if a.out == "-":
        print(text)
    else:
        Path(a.out).write_text(text)
        print(f"{a.out}: {len(fns)} function(s), "
              f"{sum(len(f['lines']) for f in fns)} listing lines", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
