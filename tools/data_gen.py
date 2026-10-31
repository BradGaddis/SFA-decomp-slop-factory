#!/usr/bin/env python3
"""Generate a C reconstruction for a data unit straight from dtk's split asm.

A data unit is fully specified: the split asm carries every value, every symbol and every
addend, so reproducing it is transcription with no judgement. Each `.obj` becomes one
definition in the right section; word cells become `u8*` array elements (which is how MWCC
emits an ADDR32 relocation with an addend), and anything else becomes a packed byte array.

    python3 tools/data_gen.py --unit main:auto_07_8026A360_data --write
    python3 tools/data_gen.py --unit main:auto_07_8026A360_data --check
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
VERSION = "GF7E01"
OUT = ROOT / "build" / "scratch" / "datagen"

OBJ_RE = re.compile(r"^\s*\.obj\s+(\S+),\s*(\w+)")
OBJ_OFF_RE = re.compile(r"^#\s*\.\w+:0x([0-9A-Fa-f]+)")
END_RE = re.compile(r"^\s*\.endobj")
DIR_RE = re.compile(r"^\s*(\.4byte|\.2byte|\.byte|\.float|\.double|\.string|\.skip|\.balign)\s*(.*)$")
SECTION_RE = re.compile(r"^\.section\s+(\S+)")
BARE_SECTION_RE = re.compile(r"^\.(text|data|rodata|sdata|sdata2|bss|sbss|sbss2)$")


def asm_path(module: str, unit: str) -> Path:
    base = ROOT / "build" / VERSION / ("asm" if module == "main" else f"{module}/asm")
    return base / f"{unit}.s"


def parse(path: Path) -> tuple[str | None, list[dict]]:
    section = None
    objs: list[dict] = []
    cur: dict | None = None
    pending_offset = 0
    for line in path.read_text(errors="replace").splitlines():
        m = OBJ_OFF_RE.match(line)
        if m:
            pending_offset = int(m.group(1), 16)
            continue
        m = SECTION_RE.match(line)
        if m:
            section = m.group(1).rstrip(",")
            continue
        m = BARE_SECTION_RE.match(line)
        if m:
            section = "." + m.group(1)
            continue
        m = OBJ_RE.match(line)
        if m:
            cur = {"name": m.group(1), "scope": m.group(2), "section": section,
                   "offset": pending_offset, "dirs": []}
            continue
        if END_RE.match(line) and cur:
            objs.append(cur)
            cur = None
            continue
        if cur is not None:
            m = DIR_RE.match(line)
            if m:
                cur["dirs"].append((m.group(1), m.group(2).strip()))
    return section, objs


def parse_int(text: str) -> int | None:
    text = text.strip()
    if re.fullmatch(r"-?0x[0-9A-Fa-f]+", text):
        return int(text, 16)
    if re.fullmatch(r"-?\d+", text):
        return int(text)
    return None


def split_symbol(text: str) -> tuple[str, int] | None:
    """'fn_8015C1AC+0x13C' -> (symbol, offset); None when the cell is not symbolic."""
    m = re.fullmatch(r"([A-Za-z_]\w*)(?:\s*\+\s*(0x[0-9A-Fa-f]+|\d+))?", text.strip())
    if not m:
        return None
    return m.group(1), int(m.group(2), 0) if m.group(2) else 0


def word_object(obj: dict) -> str | None:
    """Render an object whose cells are all 4-byte words, or None if it is not that shape."""
    dirs = obj["dirs"]
    if dirs and all(d == ".4byte" for d, _ in dirs):
        cells = []
        externs = set()
        for _, value in dirs:
          for part in value.split(","):
            value = part
            sym = split_symbol(value)
            n = parse_int(value)
            if sym:
                externs.add(sym[0])
                cells.append(f"(u8*) {sym[0]} + 0x{sym[1]:X}")
            elif n is not None:
                cells.append(f"(u8*) 0x{n & 0xFFFFFFFF:08X}")
            else:
                return None
        n = len(cells)
        head = f"u8* {c_name(obj['name'])}[{n}] = {{" + ", ".join(cells) + "};"
        return (sorted(externs), head)
    return None


def expand(obj: dict) -> list[tuple[str, str]]:
    """Directive stream with comma-separated value lists split into one entry each."""
    out: list[tuple[str, str]] = []
    for directive, value in obj["dirs"]:
        if directive == ".string":
            out.append((directive, value))
        elif directive == ".balign":
            out.append((directive, value))
        else:
            for part in value.split(","):
                out.append((directive, part.strip()))
    return out


def c_name(name: str) -> str:
    """A legal C identifier for a dtk symbol table name."""
    return re.sub(r"[^A-Za-z0-9_]", "_", name)


def packed_object(obj: dict) -> tuple[list[str], str] | None:
    """Render a mixed object as a packed struct: byte runs plus pointer cells.

    Retail data is packed at arbitrary offsets, but mwcc aligns every scalar, so a struct
    under `#pragma pack(1)` is the only spelling that keeps a pointer cell at an odd offset.
    Each symbolic 4-byte cell becomes a `u8*` member, which is what makes mwcc emit an
    ADDR32 relocation with the right addend.
    """
    members: list[str] = []
    inits: list[str] = []
    externs: set[str] = set()
    run: list[int] = []

    def flush() -> None:
        if run:
            members.append(f"u8 b{len(members)}[{len(run)}]")
            inits.append("{ " + ", ".join(f"0x{b:02X}" for b in run) + " }")
            run.clear()

    for directive, value in expand(obj):
        if directive == ".4byte":
            sym = split_symbol(value)
            n = parse_int(value)
            if sym:
                flush()
                members.append(f"u8* p{len(members)}")
                inits.append(f"(u8*) {sym[0]} + 0x{sym[1]:X}")
                externs.add(sym[0])
                continue
            if n is None:
                return None
            run += list((n & 0xFFFFFFFF).to_bytes(4, "big"))
        elif directive == ".2byte":
            n = parse_int(value)
            if n is None:
                return None
            run += list((n & 0xFFFF).to_bytes(2, "big"))
        elif directive == ".byte":
            n = parse_int(value)
            if n is None:
                return None
            run.append(n & 0xFF)
        elif directive in (".float", ".double"):
            import struct
            run += list(struct.pack(">f" if directive == ".float" else ">d", float(value)))
        elif directive == ".string":
            text = value.strip('"').encode("latin-1").decode("unicode_escape").encode("latin-1")
            run += list(text) + [0]
        elif directive == ".skip":
            n = parse_int(value)
            if n is None:
                return None
            run += [0] * n
        elif directive == ".balign":
            n = parse_int(value) or 4
            while (obj.get("offset", 0) + len(run)) % n:
                run.append(0)
        else:
            return None
    flush()
    if not members:
        return None
    name = c_name(obj["name"])
    typedef = f"typedef struct {{ {'; '.join(members)}; }} T_{name}"
    decl = f"T_{name} {name} = {{ {', '.join(inits)} }};"
    return (sorted(externs), "__PACKED__" + typedef + "\n" + decl)


def byte_object(obj: dict) -> tuple[list[str], str] | None:
    """Render an object as a packed byte array; symbolic cells are not representable."""
    data: list[int] = []
    for directive, value in expand(obj):
        if directive == ".4byte":
            n = parse_int(value)
            if n is None:
                return None
            data += list((n & 0xFFFFFFFF).to_bytes(4, "big"))
        elif directive == ".2byte":
            n = parse_int(value)
            if n is None:
                return None
            data += list((n & 0xFFFF).to_bytes(2, "big"))
        elif directive == ".byte":
            n = parse_int(value)
            if n is None:
                return None
            data.append(n & 0xFF)
        elif directive == ".float":
            import struct
            data += list(struct.pack(">f", float(value)))
        elif directive == ".double":
            import struct
            data += list(struct.pack(">d", float(value)))
        elif directive == ".string":
            text = value.strip('"').encode("latin-1").decode("unicode_escape").encode("latin-1")
            data += list(text) + [0]
        elif directive == ".skip":
            n = parse_int(value)
            if n is None:
                return None
            data += [0] * n
        elif directive == ".balign":
            n = parse_int(value) or 4
            while len(data) % n:
                data.append(0)
        else:
            return None
    body = ", ".join(f"0x{b:02X}" for b in data)
    if not data:
        return None
    decl = f"u8 {c_name(obj['name'])}[{len(data)}] = {{ {body} }};"
    return ([], decl)


SECTION_DECL = {
    ".rodata": '__declspec(section ".rodata") ',
    ".sdata": '__declspec(section ".sdata") ',
    ".sdata2": '__declspec(section ".sdata2") ',
    ".data": "",
    ".bss": "",
}


def generate(module: str, unit: str) -> tuple[str | None, list[str]]:
    path = asm_path(module, unit)
    if not path.is_file():
        return None, [f"no asm for {module}:{unit}"]
    section, objs = parse(path)
    if not objs:
        return None, ["no objects"]
    externs: set[str] = set()
    bodies: list[str] = []
    # .bss/.sbss hold no initialisers, and mwcc emits uninitialised globals in reverse
    # declaration order, so the objects are declared backwards to get retail's layout.
    is_bss = bool(section and section.startswith(".sbss")) or section == ".bss"
    if is_bss:
        out: list[str] = []
        for obj in reversed(objs):
            size = 0
            for directive, value in expand(obj):
                if directive == ".skip":
                    size += parse_int(value) or 0
                elif directive == ".balign":
                    n = parse_int(value) or 4
                    while size % n:
                        size += 1
                else:
                    return None, [f"{obj['name']}: initialised data in a bss unit"]
            prefix = "static " if obj["scope"] == "local" else ""
            if not size:
                continue
            out.append(f"{prefix}u8 {c_name(obj['name'])}[{size}];")
        return '\n'.join(['#include "types.h"', ""] + out) + "\n", []
    for obj in objs:
        rendered = word_object(obj)
        if rendered is None:
            rendered = byte_object(obj)
        if rendered is None:
            rendered = packed_object(obj)
        if rendered is None:
            return None, [f"{obj['name']}: cannot render"]
        ex, decl = rendered
        externs |= set(ex)
        prefix = "" if obj["scope"] != "local" else "static "
        section = obj.get("section") or ""
        if section in SECTION_DECL and section != ".data":
            prefix = SECTION_DECL[section] + prefix
        if decl.startswith("__PACKED__"):
            typedef, _, decl = decl[len("__PACKED__"):].partition("\n")
            bodies.append('#pragma pack(1)\n' + typedef + '\n' + prefix + decl + '\n#pragma pack()')
        else:
            bodies.append(prefix + decl)
    lines = ['#include "types.h"', ""]
    for name in sorted(externs):
        lines.append(f'extern u8 {name}[];')
    if externs:
        lines.append("")
    lines += bodies
    return "\n".join(lines) + "\n", []


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--check", action="store_true")
    args = ap.parse_args(argv)
    module, _, stem = args.unit.rpartition(":")
    if not stem:
        module, stem = "main", args.unit
    text, problems = generate(module, stem)
    if text is None:
        print(f"{args.unit}: not generatable: {'; '.join(problems)}")
        return 1
    if args.write:
        OUT.mkdir(parents=True, exist_ok=True)
        path = OUT / f"{(module if module != 'main' else 'main')}_{stem}.c"
        path.write_text(text)
        print(path)
    else:
        print(text)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
