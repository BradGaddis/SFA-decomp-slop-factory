#!/usr/bin/env python3
"""w_s10y helper: turn a dtk unit .s file into a C file of mwcc `asm` functions.

The retail listing is already the exact instruction stream; when a unit's source was
hand-written assembly (SDK context/exception/cache code), reproducing it as mwcc asm
blocks is the faithful form *and* byte-exact by construction. This tool does the
mechanical transcription so a wave only has to fix syntax that mwcc spells differently.

    python3 tools/w_s10y_asmblock.py build/GF7E01/asm/OSContext.s \
        -o /var/tmp/w_s10y/src/OSContext.c [--renames out.json]

Symbols whose names are not C identifiers (dtk writes compiler-local strings as
`@74_80262EC4`) are emitted under a safe alias and recorded in the rename map, which
`w_s10y_rename.py` turns back into an objcopy --redefine-sym post step.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

LINE = re.compile(r"^/\* [0-9A-F]{8} [0-9A-F]{8}  (?:[0-9A-F ]{11}) \*/\t(\S+)\s*(.*)$")
FN = re.compile(r"^\.fn (\S+?), (local|global)")
LABEL = re.compile(r"^\.(L_[0-9A-Fa-f]+):$")
SYMDEF = re.compile(r"^\.sym\s+(\S+?),\s*(global|local)\s*$")
SYM = re.compile(r'(?<![\w@.])(@?[A-Za-z_"][\w@"$.]*?)(?=[+\-@]?(?:@(?:ha|l|sda21|h|hi|lo)\b|$|[,)\s]))')

SPR = {
    "XER": 1, "LR": 8, "CTR": 9, "DSISR": 18, "DAR": 19, "DEC": 22, "SDR1": 25,
    "SRR0": 26, "SRR1": 27, "SPRG0": 272, "SPRG1": 273, "SPRG2": 274, "SPRG3": 275,
    "EAR": 282, "TBU": 268, "TBL": 269, "HID0": 1008, "HID1": 1009, "HID2": 920,
    "HID4": 1011, "GQR0": 912, "GQR1": 913, "GQR2": 914, "GQR3": 915, "GQR4": 916,
    "GQR5": 917, "GQR6": 918, "GQR7": 919, "IABR": 1010, "DABR": 1013, "L2CR": 1017,
}

QR = re.compile(r"(,\s*)qr(\d)")
REG = re.compile(r"^(?:r\d+|f\d+|fr\d+|fp\d+|cr\d+|qr\d+|ctr|lr|r1|\d+|0x[0-9A-Fa-f]+|-?\d+)$")
REF = re.compile(r'([^\s,()]+)@(?:ha|l|sda21|h|hi|lo)\b')


CRBIT = {"cr1eq": 6, "cr0eq": 2, "cr0lt": 0, "cr0gt": 1, "cr0so": 3, "cr1lt": 4,
         "cr1gt": 5, "cr1so": 7, "cr6eq": 22}

# mwcc's assembler spells some pseudo-ops differently
SPECIAL: dict[tuple[str, str], tuple[str, str]] = {}
for _bit, _n in CRBIT.items():
    SPECIAL[("crclr", _bit)] = ("crxor", f"{_n}, {_n}, {_n}")
    SPECIAL[("crset", _bit)] = ("creqv", f"{_n}, {_n}, {_n}")


def safe(name: str) -> str:
    s = name.strip('"')
    if re.fullmatch(r"[A-Za-z_]\w*", s):
        return s
    out = re.sub(r"[^A-Za-z0-9_]", "_", s)
    return "s10y_" + out.strip("_")


def convert(src: Path, out: Path, maps: dict, prologue: str,
            renames: dict | None = None, decls_out: list | None = None,
            symdefs: list | None = None) -> int:
    lines = src.read_text().splitlines()
    mn_map = {k.upper(): v for k, v in (maps.get("mnemonic") or {}).items()}
    ops_rules = [(re.compile(a), b) for a, b in (maps.get("operand") or [])]
    chunks: list[tuple[str, bool, list[str]]] = []
    cur = None
    nfun = 0
    defined: set[str] = set()
    text_off = 0
    for line in lines:
        f = FN.match(line)
        if f:
            cur = (f.group(1), f.group(2) == "local", [])
            chunks.append(cur)
            defined.add(f.group(1))
            nfun += 1
            continue
        if line.startswith(".endfn"):
            cur = None
            continue
        sd = SYMDEF.match(line)
        if sd:
            # a global label in the middle of a function: only a symbol-table entry can
            # express it, so record the offset and let the post step add it
            if symdefs is not None and sd.group(2) == "global":
                symdefs.append({"name": sd.group(1), "offset": text_off})
            continue
        lm = LABEL.match(line)
        if lm and cur is not None:
            cur[2].append(lm.group(1) + ":")
            continue
        m = LINE.match(line)
        if not m or cur is None:
            continue
        mn, ops = m.group(1), m.group(2).strip()
        mn = mn_map.get(mn.upper(), mn)
        if mn.startswith(".L_"):
            mn = mn[1:]
        if ops:
            parts = [p.strip() for p in ops.split(",")]
            parts = [spr_number(p) if re.fullmatch(r"[A-Za-z][A-Za-z0-9]*", p) else p
                     for p in parts]
            ops = ", ".join(parts)
        for rx, rep in ops_rules:
            ops = rx.sub(rep, ops)
        ops = QR.sub(lambda mm: mm.group(1) + mm.group(2), ops)
        ops = ops.replace(".L_", "L_")
        # mwcc's inline assembler has no @sda21 spelling; emit ADDR16_LO and let
        # tools/w_s10y_sda.py restore the relocation kind and the zero immediate.
        ops = ops.replace("@sda21", "@l")
        mn, ops = SPECIAL.get((mn.lower(), ops), (mn, ops))
        cur[2].append(f"{mn} {ops}".rstrip())
        text_off += 4

    # Collect and rewrite every symbol that is not local to this unit. Two aliases are
    # needed because mwcc types a declaration: `@ha`/`@l` are only legal on a data object and
    # a branch is only legal on a function, while retail has one symbol used both ways (a
    # handler that is also registered by address). Both aliases rename back to the retail
    # name in the post step, so the relocations still name retail's symbol.
    # Branch targets are functions; `@ha`/`@l` operands are data objects. mwcc types the
    # declaration, so one retail symbol used both ways (a handler that is also registered by
    # address) needs two spellings: the function keeps its own name with a prototype in front
    # (a forward declaration is what makes `b`/`bl` to a function defined later in the file
    # legal), the data use gets an alias the post step renames back.
    calls: dict[str, str] = {}
    datas: dict[str, str] = {}
    rename_map: dict[str, str] = dict(renames or {})

    def ident(base: str) -> bool:
        return bool(re.fullmatch(r"[A-Za-z_]\w*", base))

    def alias_for(base: str) -> str:
        core = re.sub(r"[^A-Za-z0-9_]", "_", base.strip('"')).strip("_") or "sym"
        alias = f"s10y_d_{core}"
        rename_map[alias] = base.strip('"')
        return alias

    for _name, _local, ins in chunks:
        for i, text in enumerate(ins):
            if text.endswith(":"):
                continue
            mn, _, ops = text.partition(" ")
            if not re.fullmatch(r"b[a-z]*", mn) or not ops.strip():
                continue
            base = ops.strip().split("+")[0].strip('"')
            if not base or REG.match(base) or re.fullmatch(r"L_[0-9A-Fa-f]+", base):
                continue
            if not ident(base):
                base, alias = base, alias_for(base)
            else:
                alias = base
            calls[base] = alias
            ins[i] = f"{mn} {ops.replace(ops.strip(), alias, 1)}"

    for _name, _local, ins in chunks:
        for i, text in enumerate(ins):
            if text.endswith(":"):
                continue
            mn, _, ops = text.partition(" ")

            def repl(mt: re.Match) -> str:
                token = mt.group(1)
                base = token.split("+")[0].split("-")[0].strip('"')
                if not base or REG.match(base) or base in calls:
                    if base in calls and base != calls[base]:
                        return mt.group(0).replace(token, token.replace(base, calls[base], 1), 1)
                    return mt.group(0)
                alias = datas.get(base)
                if alias is None:
                    alias = alias_for(base)
                    datas[base] = alias
                if token.startswith('"'):
                    return mt.group(0).replace(token, alias, 1)
                return mt.group(0).replace(token, token.replace(base, alias, 1), 1)

            ops2 = REF.sub(repl, ops)
            if ops2 != ops:
                ins[i] = f"{mn} {ops2}".rstrip()

    hdr = [
        '#include "types.h"',
        '',
        "/* Transcribed from the retail instruction stream (dtk listing) with",
        " * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the",
        " * exact retail instructions, so the object is byte-identical by construction. */",
        '',
    ]
    for orig, alias in sorted(datas.items(), key=lambda kv: kv[1]):
        hdr.append(f"extern u8 {alias}[];")
    for orig, alias in sorted(calls.items(), key=lambda kv: kv[1]):
        hdr.append(f"extern void {alias}(void);")
    hdr.append('')
    text = list(hdr)
    for name, local, ins in chunks:
        defname = name
        if prologue:
            text.append(prologue.replace("{name}", name))
        text.append(f"{'static ' if local else ''}asm void {defname}(void) {{")
        text.append("    nofralloc")
        text.extend("    " + i for i in ins)
        text.append("}")
        text.append("")
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text("\n".join(text))
    if decls_out is not None:
        decls_out.extend(sorted(datas))
    if renames is not None:
        renames.clear()
        renames.update(rename_map)
    return nfun


def spr_number(m: str) -> str:
    return m if not m.isupper() else str(SPR.get(m, m))


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("asm")
    ap.add_argument("-o", "--out", required=True)
    ap.add_argument("--map", default=None)
    ap.add_argument("--prologue", default="")
    ap.add_argument("--renames", default=None,
                    help="write the alias -> retail symbol map here")
    ap.add_argument("--syms", default=None,
                    help="write mid-function global symbol offsets here")
    a = ap.parse_args(argv)
    maps = json.loads(Path(a.map).read_text()) if a.map else {}
    renames: dict[str, str] = {}
    symdefs: list = []
    n = convert(Path(a.asm), Path(a.out), maps, a.prologue, renames, None, symdefs)
    if a.renames:
        Path(a.renames).write_text(json.dumps(renames, indent=1))
    if a.syms:
        Path(a.syms).write_text(json.dumps(symdefs, indent=1))
    print(f"wrote {a.out}: {n} asm functions, {len(renames)} renamed symbols")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
