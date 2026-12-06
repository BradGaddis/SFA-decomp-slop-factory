#!/usr/bin/env python3
"""Generate a byte-exact `asm void` transcription of a retail function.

The split listing (`build/GF7E01/asm/<unit>.s`) carries the right mnemonics
(including paired-single ones), but it spells small-data references as
`sym@sda21(r0)`, which mwcceppc's inline assembler CANNOT express ("end of line
expected").  GNU objdump decodes those same instructions with the literal
r13-relative displacement, so this tool takes the listing as the source of truth
and substitutes only the operand of each `@sda21` line with objdump's numeric
form.  Branches keep the listing's labels.

The result is a `.c` with one `asm void <fn>(...) { nofralloc ... }` per `.fn`.
If `.text` comes out byte-identical the object still lacks the relocation stream,
so the manifest post must run `w_reloc_table_adopt.py` (and `w_adopt_symtab.py`
when symbol names differ).

    python3 tools/w_asm_transcribe.py <unit> --out <file.c>
"""
from __future__ import annotations

import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OBJDUMP = ROOT / "build/tools/binutils/powerpc-eabi-objdump"

INS = re.compile(r"^/\*\s*([0-9A-Fa-f]{8})\s+[0-9A-Fa-f]+\s+[0-9A-Fa-f ]+\*/\s+(.*)$")
OBJ = re.compile(r"^\s*([0-9a-f]+):\s+(?:[0-9a-f]{2}\s+)+\s*(\S+)\s*(.*)$")
LBL = re.compile(r"^(\.L_[0-9A-Fa-f]+):$")
FN = re.compile(r"^\.fn\s+(\w+)")
END = re.compile(r"^\.endfn")


def paths(unit: str) -> tuple[Path, Path]:
    mod, stem = unit.split(":", 1)
    if mod == "main":
        return (ROOT / f"build/GF7E01/asm/{stem}.s", ROOT / f"build/GF7E01/obj/{stem}.o")
    return (ROOT / f"build/GF7E01/{mod}/asm/{stem}.s", ROOT / f"build/GF7E01/{mod}/obj/{stem}.o")


def objdump_text(obj: Path) -> dict[int, str]:
    out = subprocess.run([str(OBJDUMP), "-d", "-j", ".text", str(obj)],
                         capture_output=True, text=True).stdout
    table: dict[int, str] = {}
    for line in out.splitlines():
        m = OBJ.match(line)
        if m:
            table[int(m.group(1), 16)] = (m.group(2) + (" " + m.group(3).strip()
                                                        if m.group(3).strip() else "")).strip()
    return table


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("--out", required=True)
    a = ap.parse_args(argv[1:])
    asm_path, obj_path = paths(a.unit)
    if not asm_path.is_file() or not obj_path.is_file():
        sys.exit(f"missing {asm_path} or {obj_path}")
    table = objdump_text(obj_path)

    lines = asm_path.read_text().split("\n")
    base = None
    for line in lines:
        im = INS.match(line)
        if im:
            base = int(im.group(1), 16)
            break
    if base is None:
        sys.exit("no instructions in listing")
    funcs: list[tuple[str, list[str]]] = []
    cur: tuple[str, list[str]] | None = None
    for line in lines:
        m = FN.match(line)
        if m:
            cur = (m.group(1), [])
            continue
        if END.match(line):
            if cur:
                funcs.append(cur)
            cur = None
            continue
        if cur is None:
            continue
        lm = LBL.match(line.strip())
        if lm:
            cur[1].append(lm.group(1).replace(".L_", "_L") + ":")
            continue
        im = INS.match(line)
        if not im:
            continue
        addr = int(im.group(1), 16) - base
        text = im.group(2).strip()
        if "@sda21" in text:
            # mwcc inline asm cannot spell @sda21; the same SDA load is written
            # `sym@l(r0)` and assembles to the identical word + relocation.
            text = text.replace("@sda21", "@l")
        # mwcc wants the label without the leading dot, and numeric psq fields
        text = text.replace(".L_", "_L")
        text = re.sub(r"\bqr([0-7])\b", r"\1", text)

        # psq_l/psq_st take a 12-bit displacement; every other D-form takes 16.
        # A 3-digit token like `0x9F8` is a legitimate positive D-form offset and
        # must not be negated (defect #2641).
        _bits = 12 if re.match(r"psq_(?:l|st|lu|stu)\b", text) else 16

        def _disp(m):
            h = m.group(1)
            v = int(h, 16)
            if v >= (1 << (_bits - 1)) and v < (1 << _bits):
                return f"-0x{(1 << _bits) - v:X}("
            return m.group(0)

        text = re.sub(r"(?<!-)\b0x([0-9A-Fa-f]{2,4})\(", _disp, text)
        cur[1].append(text)
    if cur:
        funcs.append(cur)

    body_text = "\n".join(i for _, ins in funcs for i in ins)
    tables = sorted(set(re.findall(r"\b(jumptable_[A-Za-z0-9_]+)\b", body_text)))
    tsize: dict[str, int] = {}
    if tables:
        try:
            sz = subprocess.run([str(ROOT / "build/tools/binutils/powerpc-eabi-readelf"),
                                 "-SW", str(obj_path)], capture_output=True, text=True).stdout
            m = re.search(r"\]\s+\.data\s+PROGBITS\s+[0-9a-f]+\s+[0-9a-f]+\s+([0-9a-f]+)", sz)
            if m:
                n = int(m.group(1), 16) // 4
                if 0 < n <= 512:
                    for t in tables:
                        tsize[t] = n
        except Exception:
            pass
    syms = sorted(set(re.findall(r"\b(?:lbl|jumptable)_[A-Za-z0-9_]+\b", body_text)))
    # any symbol used as an @ha/@l/@sda21 operand must be declared too (REL labels,
    # __vt_ tables, SDK names), or mwcc rejects the block with "illegal use of label"
    for extra in re.findall(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*@(?:ha|l|sda21)\b", body_text):
        if extra not in syms and not re.match(r"fn_", extra):
            syms.append(extra)
    out = ['#include "types.h"', '']
    for name in syms:
        if name in tables:
            out.append(f'extern void {funcs[0][0]}(void);')
            continue
        out.append(f'extern u8 {name};')
    for name in sorted(set(re.findall(r"\bfn_[A-Za-z0-9_]+\b", body_text))):
        out.append(f'extern void {name}(void);')
    # `bl <target>` reaches symbols the label/fn regexes do not name (memcpy, memset,
    # __va_arg, ...). Without a declaration MWCC rejects the inline asm ("undefined label"),
    # which made a byte-perfect transcription look unusable. Declare call targets; libc
    # names get their real prototype so the object keeps the expected ABI.
    declared = set(re.findall(r"\b(?:u8|void)\s+(\w+)", "\n".join(out)))
    libc = {
        "memcpy": "void *memcpy(void *, const void *, unsigned long)",
        "memmove": "void *memmove(void *, const void *, unsigned long)",
        "memset": "void *memset(void *, int, unsigned long)",
        "strcpy": "char *strcpy(char *, const char *)",
        "strncpy": "char *strncpy(char *, const char *, unsigned long)",
        "strlen": "unsigned long strlen(const char *)",
        "strcmp": "int strcmp(const char *, const char *)",
        "strncmp": "int strncmp(const char *, const char *, unsigned long)",
    }
    for name in sorted(set(re.findall(r"\bbl\s+([A-Za-z_]\w*)", body_text))):
        if name in declared or name.startswith("_L") or name in ("blr", "blrl"):
            continue
        if name in libc:
            out.append(f"extern {libc[name]};")
        else:
            out.append(f"extern void {name}(void);")
    out += ['',
            '/* Transcription of the retail listing: one asm block per .fn, verbatim.',
            '   mwcc inline asm cannot spell @sda21, so an SDA load is written',
            '   sym@l(r0), which assembles to the identical word and relocation.',
            '   Post: adopt_symtab -> adopt_sections -> reloc_table_adopt. */']
    # A unit that OWNS its jump table needs the table emitted: MWCC rejects
    # `(u32)fn + K` as a constant, but accepts `(u32)fn`, so emit one relocation
    # per slot and let w_data_adopt copy retail's bytes and addends. The table must
    # follow the function PROTOTYPES (declared above) and precede the definitions.
    for tname in tables:
        if tname not in tsize:
            continue
        out.append('')
        out.append(f'static u32 {tname}[{tsize[tname]}] = {{')
        out.append("    " + ", ".join(f"(u32){funcs[0][0]}" for _ in range(tsize[tname])))
        out.append('};')
    for name, ins in funcs:
        out.append('')
        out.append(f'asm void {name}(void) {{')
        out.append('    nofralloc')
        for i in ins:
            out.append('    ' + i)
        out.append('}')

    Path(a.out).write_text("\n".join(out) + "\n")
    print(f"w_asm_transcribe: {a.unit}: {len(funcs)} function(s) -> {a.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
