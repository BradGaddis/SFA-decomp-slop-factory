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
DIR_RE = re.compile(r"^\s*(\.4byte|\.2byte|\.byte|\.float|\.double|\.string16|\.string|\.ascii|\.skip|\.balign|\.rel)\s*(.*)$")
SECTION_RE = re.compile(r"^\.section\s+(\S+)")
BARE_SECTION_RE = re.compile(r"^\.(text|data|rodata|sdata|sdata2|bss|sbss|sbss2)$")


def asm_path(module: str, unit: str) -> Path:
    base = ROOT / "build" / VERSION / ("asm" if module == "main" else f"{module}/asm")
    return base / f"{unit}.s"


LABEL_RE = re.compile(r"^(\S+):\s*$")


def unescape(value: str) -> bytes:
    """The bytes an asm string literal denotes (dtk writes latin-1 with C escapes)."""
    return value.strip('"').encode("latin-1").decode("unicode_escape").encode("latin-1")


def directive_size(directive: str, value: str) -> int:
    """Bytes one directive contributes (comma lists count each element)."""
    if directive == ".4byte":
        return 4 * len(value.split(","))
    if directive == ".2byte":
        return 2 * len(value.split(","))
    if directive == ".byte":
        return len(value.split(","))
    if directive == ".float":
        return 4 * len(value.split(","))
    if directive == ".double":
        return 8 * len(value.split(","))
    if directive == ".string":
        return len(unescape(value)) + 1
    if directive == ".ascii":
        # `.ascii` is the same bytes as `.string` without the terminator (retail uses it for
        # "sim:", a prefix that is immediately followed by the rest of a name in the next
        # object).
        return len(unescape(value))
    if directive == ".string16":
        return len(string16(value))
    if directive == ".skip":
        return parse_int(value) or 0
    return 0


def parse(path: Path) -> tuple[str | None, list[dict]]:
    section = None
    objs: list[dict] = []
    cur: dict | None = None
    pending_offset = 0
    pending_rel: str | None = None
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
                   "offset": pending_offset, "dirs": [], "size": 0}
            pending_rel = None
            continue
        if END_RE.match(line) and cur:
            objs.append(cur)
            cur = None
            pending_rel = None
            continue
        if cur is not None:
            m = LABEL_RE.match(line)
            if m and pending_rel:
                # `.rel sym, .Label` is a word that points back into the same object: the
                # value is sym + (Label's offset inside the object). dtk splits it because the
                # assembler cannot express a self-reference otherwise; it is one ADDR32
                # relocation with the byte offset as its addend (measured:
                # main:auto_07_80298594_data, `.rel __files, .L_80298600` ->
                # `__files + 0x50` at 0x68).
                target = pending_rel.split(",")[0].strip()
                cur["dirs"].append((".4byte", f"{target}+0x{cur['size'] + 4:X}"))
                cur["size"] += 4
                pending_rel = None
                continue
            m = DIR_RE.match(line)
            if m:
                directive, value = m.group(1), m.group(2).strip()
                # dtk appends a human comment to some numeric cells (`0x7FFFFFFF # NaN`); it is
                # not part of the value and must not reach the parser (14 cells in the project).
                # A string literal is never commented: `"cvFsGetStat #1:handle error"` is data.
                if not value.startswith('"'):
                    value = re.sub(r"\s+#.*$", "", value)
                if directive == ".rel":
                    pending_rel = value
                    continue
                cur["dirs"].append((directive, value))
                cur["size"] += directive_size(directive, value)
    return section, objs


def parse_int(text: str) -> int | None:
    text = text.strip()
    if re.fullmatch(r"-?0x[0-9A-Fa-f]+", text):
        return int(text, 16)
    if re.fullmatch(r"-?\d+", text):
        return int(text)
    return None


def split_symbol(text: str) -> tuple[str, int] | None:
    """'fn_8015C1AC+0x13C' -> (symbol, offset); None when the cell is not symbolic.

    dtk quotes a symbol whose name is not a legal asm identifier (`@1_802624C0`,
    `@etb_80008000`); the quoted text is the symbol, exactly as the assembler means it.
    """
    text = text.strip()
    m = re.fullmatch(r'"([^"]+)"(?:\s*\+\s*(0x[0-9A-Fa-f]+|\d+))?', text)
    if m:
        return m.group(1), int(m.group(2), 0) if m.group(2) else 0
    m = re.fullmatch(r"([A-Za-z_]\w*)(?:\s*\+\s*(0x[0-9A-Fa-f]+|\d+))?", text)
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
                cells.append(f"(u8*) {c_name(sym[0])} + 0x{sym[1]:X}")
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
        if directive in (".string", ".string16", ".ascii"):
            out.append((directive, value))
        elif directive == ".rel":
            # dtk's `.rel sym, .Label` marks a slot inside an object that carries a relocation
            # to sym; in the section it is one zero word (measured: main:auto_07_80298594_data
            # __files is 0x140 bytes as dtk says, and its three .rel slots account for the
            # 12 bytes between the cell count and the object size).
            out.append((".4byte", "0x00000000"))
        elif directive == ".balign":
            out.append((directive, value))
        else:
            for part in value.split(","):
                out.append((directive, part.strip()))
    return out


def string16(value: str) -> bytes:
    """.string16 "C" -> UTF-16BE code units plus a 2-byte terminator (GC wide strings)."""
    text = value.strip().strip('"')
    text = text.encode("latin-1").decode("unicode_escape")
    out = bytearray()
    for ch in text:
        out += ord(ch).to_bytes(2, "big")
    return bytes(out) + b"\x00\x00"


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
                inits.append(f"(u8*) {c_name(sym[0])} + 0x{sym[1]:X}")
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
            run += list(unescape(value)) + [0]
        elif directive == ".ascii":
            run += list(unescape(value))
        elif directive == ".string16":
            run += list(string16(value))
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
    typedef = f"typedef struct {{ {'; '.join(members)}; }} T_{name};"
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
            data += list(unescape(value)) + [0]
        elif directive == ".ascii":
            data += list(unescape(value))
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


def align_up(value: int, alignment: int) -> int:
    return (value + alignment - 1) // alignment * alignment


def bss_layout(items: list[dict]) -> list[tuple[dict, int]] | None:
    """Choose which objects to declare and at what alignment so retail's offsets come out.

    mwcc gives every uninitialised global in a section one of two placements: 4-aligned
    (any scalar/array, which is its floor) or 8-aligned (a `double`, or a struct holding
    one). It cannot place a global at an arbitrary offset - 1-byte globals are still 4-aligned
    - so a retail layout is reproducible only when each object's offset equals the next
    4- or 8-boundary after the previous object's end.

    dtk's gap_*/pad_* objects are the bytes between real objects. Some of them are exactly
    the padding that placement rule produces by itself (declare one and mwcc aligns it too,
    pushing everything 4 bytes on - measured: mbg0:auto_05_00000000_bss diverges at 0x19);
    others carry padding the rule would not produce (main:auto_08_80298F40_bss has 0x30 bytes
    before a 16-aligned object). So the gaps are optional declarations and this picks, per
    gap, the choice that reproduces retail - declaring when needed, skipping when mwcc would
    already pad the same way.

    A gap may also be declared *in part*: when the previous object ends at 0x71 and retail's
    next object starts at 0x78, 4-alignment would put it at 0x74, and mwcc cannot express an
    8-aligned 4-byte object (`__declspec(align(8))` is an "illegal type qualifier" and a
    `union { f64; u8[4]; }` is 8 bytes, which would move every later object). A zero filler
    from 0x74 to 0x78 places it exactly, with 4-alignment (measured: main:auto_10_80385AE0_sbss,
    `IDSerialPort1_80386558` at 0xA78 after a 7-byte gap at 0xA71).
    """
    memo: dict[tuple[int, int], list[tuple[dict, int]] | None] = {}
    # The search is depth-first over the object list, and the largest units carry thousands of
    # objects; four frames per object plus headroom keeps it off the default 1000-frame limit.
    sys.setrecursionlimit(max(sys.getrecursionlimit(), 4 * len(items) + 1000))

    def walk(i: int, end: int) -> list[tuple[dict, int]] | None:
        if i == len(items):
            return []
        key = (i, end)
        if key in memo:
            return memo[key]
        o = items[i]
        memo[key] = None
        for alignment in (4, 8):
            # An 8-aligned declaration is a `f64` array or a union holding one, so its size has
            # to be a multiple of 8 or the object would occupy more than retail gives it.
            if alignment == 8 and o["size"] % 8:
                continue
            if align_up(end, alignment) == o["offset"]:
                rest = walk(i + 1, o["offset"] + o["size"])
                if rest is not None:
                    memo[key] = [(o, alignment)] + rest
                    return memo[key]
        if o["gap"]:
            skip = walk(i + 1, end)
            if skip is not None:
                memo[key] = skip
                return memo[key]
            # Declare only the part of the gap that ends where the gap ends and starts on a
            # 4-boundary mwcc can actually place it at.
            start = align_up(end, 4)
            stop = o["offset"] + o["size"]
            if stop > start >= o["offset"]:
                trimmed = dict(o, offset=start, size=stop - start, trimmed=True)
                rest = walk(i + 1, stop)
                if rest is not None:
                    memo[key] = [(trimmed, 4)] + rest
                    return memo[key]
        elif o["offset"] % 4 == 0 and align_up(end, 4) < o["offset"]:
            # No gap object to trim: a 4-aligned zero filler reaches the same place. In a NOBITS
            # section it occupies no space and its `gap_` name keeps it out of the layout
            # comparison, so it is padding, exactly like dtk's own gap objects.
            start = align_up(end, 4)
            filler = {"name": f"gap_synth_{start:X}", "scope": "local", "offset": start,
                      "size": o["offset"] - start, "gap": True}
            rest = walk(i, o["offset"])
            if rest is not None:
                memo[key] = [(filler, 4)] + rest
                return memo[key]
        return memo[key]

    return walk(0, 0)


def bss_blocker(items: list[dict]) -> int | None:
    """Index of the first uninitialised object no placement choice can reach, or None.

    Forward reachability over the placement choices, exactly like `data_blocker`. With the
    zero-filler option any 4-aligned offset is reachable from any earlier end, so what makes an
    object unreachable is only a sub-4 offset (retail's `lbl_8_bss_24D` at 0x24D) or an overlap
    with what the previous object already covers. That is the one that has to be merged.
    """
    states = {0}
    for i, o in enumerate(items):
        nxt: set[int] = set()
        for end in states:
            for alignment in (4, 8):
                if alignment == 8 and o["size"] % 8:
                    continue
                if align_up(end, alignment) == o["offset"]:
                    nxt.add(o["offset"] + o["size"])
            if o["gap"]:
                nxt.add(end)
            if o["offset"] % 4 == 0 and align_up(end, 4) <= o["offset"]:
                nxt.add(o["offset"] + o["size"])
        if not nxt:
            return i
        states = nxt
    return None


def bss_blame(items: list[dict]) -> str:
    """First object whose retail offset no 4/8-aligned global can reach."""
    end = 0
    for o in items:
        if o["offset"] < end:
            return f"{o['name']} at 0x{o['offset']:X} overlaps the previous object (ends 0x{end:X})"
        if not any(align_up(end, a) == o["offset"] for a in (4, 8)) and not o["gap"]:
            return (f"{o['name']} at 0x{o['offset']:X} follows 0x{end:X}; "
                    f"4-align gives 0x{align_up(end, 4):X}, 8-align 0x{align_up(end, 8):X}")
        if not o["gap"]:
            end = o["offset"] + o["size"]
    return "layout unreachable"


def bss_decl(o: dict, alignment: int, section: str) -> str:
    name = c_name(o["name"])
    prefix = "static " if o["gap"] or o["scope"] == "local" else ""
    # mwcc will not take an uninitialised section name in __declspec(section ...), but the
    # matching initialised name declares the same storage and mwcc puts an uninitialised
    # object in the NOBITS twin (.sdata -> .sbss, .sdata2 -> .sbss2). An uninitialised
    # `const` is what reaches .sbss2: it is the const pool without contents.
    if section == ".sbss":
        prefix = '__declspec(section ".sdata") ' + prefix
    elif section == ".sbss2":
        prefix = '__declspec(section ".sdata2") const ' + prefix
    if alignment == 8:
        if o["size"] % 8 == 0:
            return f"{prefix}f64 {name}[{o['size'] // 8}];"
        return f"{prefix}struct {{ f64 d; u8 tail[{o['size'] - 8}]; }} {name};"
    return f"{prefix}u8 {name}[{o['size']}];"


def object_bytes(obj: dict) -> bytes | None:
    """The object's initialising bytes, or None when a cell is symbolic (never all-zero)."""
    data = bytearray()
    for directive, value in expand(obj):
        if directive == ".4byte":
            n = parse_int(value)
            if n is None:
                if split_symbol(value):
                    return None
                return None
            data += (n & 0xFFFFFFFF).to_bytes(4, "big")
        elif directive == ".2byte":
            n = parse_int(value)
            if n is None:
                return None
            data += (n & 0xFFFF).to_bytes(2, "big")
        elif directive == ".byte":
            n = parse_int(value)
            if n is None:
                return None
            data.append(n & 0xFF)
        elif directive == ".float":
            import struct
            data += struct.pack(">f", float(value))
        elif directive == ".double":
            import struct
            data += struct.pack(">d", float(value))
        elif directive == ".string":
            data += unescape(value) + b"\0"
        elif directive == ".ascii":
            data += unescape(value)
        elif directive == ".string16":
            data += string16(value)
        elif directive == ".skip":
            data += bytes(parse_int(value) or 0)
        elif directive == ".balign":
            n = parse_int(value) or 4
            while len(data) % n:
                data.append(0)
        else:
            return None
    return bytes(data)


def object_size(obj: dict) -> int:
    """The object's size in bytes, whether or not its cells are symbolic."""
    n = 0
    for directive, value in expand(obj):
        if directive == ".4byte":
            n += 4
        elif directive == ".2byte":
            n += 2
        elif directive == ".byte":
            n += 1
        elif directive == ".float":
            n += 4
        elif directive == ".double":
            n += 8
        elif directive == ".string":
            n += len(unescape(value)) + 1
        elif directive == ".ascii":
            n += len(unescape(value))
        elif directive == ".string16":
            n += len(string16(value))
        elif directive == ".skip":
            n += parse_int(value) or 0
        elif directive == ".balign":
            a = parse_int(value) or 4
            n = align_up(n, a)
    return n


def section_size(path: Path) -> int | None:
    """The `# 0xADDR..0xADDR | size: 0xNN` span dtk writes at the top of a split unit."""
    for line in path.read_text(errors="replace").splitlines()[:8]:
        m = re.match(r"#\s*0x[0-9A-Fa-f]+\.\.0x[0-9A-Fa-f]+\s*\|\s*size:\s*0x([0-9A-Fa-f]+)", line)
        if m:
            return int(m.group(1), 16)
    return None


def flatten_dirs(obj: dict) -> list[tuple[str, str]]:
    """The object's directive stream with .balign resolved against its own start offset.

    A merged object concatenates several original directive streams, so a position-dependent
    .balign can no longer be evaluated from the merged object's offset alone; rewriting it as the
    .skip it computes keeps the bytes identical after the merge.
    """
    out: list[tuple[str, str]] = []
    offset = obj.get("offset") or 0
    for directive, value in obj["dirs"]:
        if directive == ".balign":
            n = parse_int(value) or 4
            pad = (-offset) % n
            if pad:
                out.append((".skip", str(pad)))
                offset += pad
            continue
        for part in (value.split(",")
                     if directive not in (".string", ".string16", ".ascii", ".balign", ".rel")
                     else [value]):
            part = part.strip()
            if directive == ".string":
                offset += len(unescape(part)) + 1
            elif directive == ".ascii":
                offset += len(unescape(part))
            elif directive == ".string16":
                offset += len(string16(part))
            elif directive == ".4byte":
                offset += 4
            elif directive == ".2byte":
                offset += 2
            elif directive == ".byte":
                offset += 1
            elif directive == ".float":
                offset += 4
            elif directive == ".double":
                offset += 8
            elif directive == ".rel":
                offset += 4
            elif directive == ".skip":
                offset += parse_int(part) or 0
            out.append((directive, part))
    return out


def copy_object(obj: dict) -> dict:
    return {"name": obj["name"], "scope": obj["scope"], "offset": obj.get("offset") or 0,
            "dirs": list(obj["dirs"]), "section": obj.get("section") or ""}


def data_blocker(items: list[dict]) -> int | None:
    """Index of the first object no alignment choice can place, or None when the layout works.

    Forward reachability over the placement choices: the set of possible end offsets after each
    object. The first object that leaves the set empty is the one that has to be merged.
    """
    states = {0}
    for i, o in enumerate(items):
        nxt: set[int] = set()
        for end in states:
            for alignment in (4, 8):
                if alignment == 8 and o["size"] % 8:
                    continue
                if align_up(end, alignment) == o["offset"]:
                    nxt.add(o["offset"] + o["size"])
            if o["gap"] and o["zero"]:
                nxt.add(end)
                start = align_up(end, 4)
                stop = o["offset"] + o["size"]
                if stop > start >= o["offset"]:
                    nxt.add(stop)
        if not nxt:
            return i
        states = nxt
    return None


def merge_groups(a: dict, b: dict) -> dict:
    """Absorb b into a: one global spanning both, restored to a's name and start offset."""
    pad = b["offset"] - (a["offset"] + a["size"])
    fill = [(".skip", str(pad))] if pad > 0 else []
    merged = {"name": a["name"], "scope": a["scope"], "offset": a["offset"],
              "section": a["section"], "gap": a["gap"],
              "dirs": a["dirs"] + fill + b["dirs"]}
    merged["size"] = object_size(merged)
    data = object_bytes(merged)
    merged["zero"] = data is not None and not any(data)
    return merged


def data_layout(items: list[dict], total: int) -> list[tuple[dict, int]] | None:
    """Same placement search as bss_layout, for initialised sections.

    Every object has bytes, so only a gap that is all zero may be dropped: mwcc's own padding
    between globals is zero too, and whether it lands on retail's offset depends on the next
    object's alignment.
    """
    memo: dict[tuple[int, int], list[tuple[dict, int]] | None] = {}
    # The search is depth-first over the object list, and the largest units carry thousands of
    # objects; four frames per object plus headroom keeps it off the default 1000-frame limit.
    sys.setrecursionlimit(max(sys.getrecursionlimit(), 4 * len(items) + 1000))

    def walk(i: int, end: int) -> list[tuple[dict, int]] | None:
        if i == len(items):
            # Trailing bytes past the last object are the unit's own tail padding; they are
            # appended after the layout, so a short end here is not a failure.
            return []
        key = (i, end)
        if key in memo:
            return memo[key]
        o = items[i]
        memo[key] = None
        for alignment in (4, 8):
            # An 8-aligned object is declared as a union with a double member, so its size has
            # to already be a multiple of 8 or mwcc would round the symbol up.
            if alignment == 8 and o["size"] % 8:
                continue
            if align_up(end, alignment) == o["offset"]:
                rest = walk(i + 1, o["offset"] + o["size"])
                if rest is not None:
                    memo[key] = [(o, alignment)] + rest
                    return memo[key]
        if o["gap"] and o["zero"]:
            rest = walk(i + 1, end)
            if rest is not None:
                memo[key] = rest
                return memo[key]
            # A zero gap can also be declared in part: mwcc cannot place an object at the gap's
            # own offset when that is not 4-aligned, but a zero pad running from the next
            # 4-boundary to the gap's end lands the next object exactly where retail has it
            # (measured: main:auto_07_80263DA8_data, 5-byte gap at 0x4EB, next object 0x4F0).
            start = align_up(end, 4)
            stop = o["offset"] + o["size"]
            if stop > start >= o["offset"]:
                trimmed = dict(o, offset=start, size=stop - start, trimmed=True)
                rest = walk(i + 1, stop)
                if rest is not None:
                    memo[key] = [(trimmed, 4)] + rest
                    return memo[key]
        return memo[key]

    return walk(0, 0)


def align8_decl(decl: str, alignment: int) -> str:
    """Force 8-byte alignment on an initialised global by making it a union with a double.

    `__declspec(align(8))` is rejected by mwcc ("illegal type qualifier"), but a union whose
    members include an f64 has that member's alignment, and a union initialiser writes the
    first member - so the bytes stay byte-for-byte the ones the array declares.
    """
    if alignment != 8:
        return decl
    head, _, init = decl.partition(" = ")
    member = head
    start = member.find(" ")
    mtype, rest = member[:start], member[start + 1:]
    name = rest.split("[")[0].strip()
    a = "a" if not name.endswith("a") else "aa"
    inner = init.strip().rstrip(";").strip()
    return f"union {{ {mtype} {rest}; f64 {a}; }} {name} = {{ {inner} }};"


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
        items: list[dict] = []
        for obj in objs:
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
            if size:
                items.append({"name": obj["name"], "scope": obj["scope"], "size": size,
                              "offset": obj.get("offset") or 0,
                              "gap": obj["name"].startswith(("gap_", "pad_"))})
        items.sort(key=lambda o: o["offset"])
        # Same obstruction as the initialised sections, and the same smallest edit: an object
        # whose offset is not the next 4- or 8-boundary after its predecessor (retail has
        # `lbl_8_bss_24D` one byte after `lbl_8_bss_24C`) cannot be its own global. Extend the
        # nearest earlier real object over it; `.bss` has no bytes, so only the symbol table
        # changes and `data_label.py` restores the swallowed label at retail's offset.
        while True:
            layout = bss_layout(items)
            if layout is not None:
                break
            i = bss_blocker(items)
            if i is None or i == 0:
                return None, ["bss layout needs an alignment mwcc cannot give a global "
                              "(only 4 and 8 are reachable): " + bss_blame(items)]
            j = i - 1
            while j > 0 and items[j]["gap"]:
                j -= 1
            if items[i]["offset"] < items[j]["offset"] + items[j]["size"]:
                return None, [f"{items[i]['name']} overlaps {items[j]['name']}"]
            items[j]["size"] = items[i]["offset"] + items[i]["size"] - items[j]["offset"]
            del items[j + 1:i + 1]
        out = [bss_decl(o, a, section) for o, a in reversed(layout)]
        return '\n'.join(['#include "types.h"', ""] + out) + "\n", []
    # .data/.rodata are emitted in declaration order and mwcc aligns every global to 4, or to 8
    # for a type that contains a double. Retail's layout is not restricted that way: an object
    # can start 2 bytes past a 4-boundary (measured: main:auto_07_80227BE8_data has one at
    # 0x43A) because the shipped source did not make it a separate global - the symbol came out
    # of a larger object. Bytes and relocations are what the split object compares, so when an
    # object cannot be placed at its own offset it is merged into the object before it: the
    # bytes and every relocation stay at their retail offset, and only the container's name and
    # size grow. That is the smallest possible edit and it keeps every other retail name.
    total_size = 0
    groups: list[dict] = []
    for obj in sorted(objs, key=lambda o: o.get("offset") or 0):
        part = {"name": obj["name"], "scope": obj["scope"],
                "offset": obj.get("offset") or 0, "dirs": flatten_dirs(obj),
                "gap": obj["name"].startswith(("gap_", "pad_")),
                "section": obj.get("section") or ""}
        part["size"] = object_size(part)
        total_size = max(total_size, part["offset"] + part["size"])
        part["zero"] = (lambda b: b is not None and not any(b))(object_bytes(part))
        groups.append(part)

    while True:
        layout = data_layout(groups, total_size)
        if layout is not None:
            break
        i = data_blocker(groups)
        if i is None:
            return None, ["data layout is unreachable"]
        if i == 0:
            if len(groups) < 2:
                return None, [f"{groups[0]['name']} cannot be placed at its retail offset"]
            merged = merge_groups(groups[0], groups[1])
            groups[0:2] = [merged]
        else:
            merged = merge_groups(groups[i - 1], groups[i])
            groups[i - 1:i + 1] = [merged]

    # dtk's section size can exceed the last object (the unit's own tail alignment). Those
    # bytes belong to the object, so they are emitted as a trailing zero pad.
    header = section_size(asm_path(module, unit)) or 0
    end = (layout[-1][0]["offset"] + layout[-1][0]["size"]) if layout else 0
    if header > end:
        pad = header - end
        if end % 4 == 0:
            layout.append(({"name": "pad_tail", "scope": "global", "offset": end, "size": pad,
                            "gap": True, "zero": True, "section": section, "dirs": [],
                            "trimmed": True}, 4))
        else:
            last, alignment = layout[-1]
            last["dirs"] = last["dirs"] + [(".skip", str(pad))]
            last["size"] += pad

    for o, alignment in layout:
        if o.get("trimmed"):
            o["decl"] = f'u8 {c_name(o["name"])}[{o["size"]}] = {{ 0x00 }};'
        else:
            rendered = word_object(o) or byte_object(o) or packed_object(o)
            if rendered is None:
                return None, [f"{o['name']}: cannot render"]
            ex, decl = rendered
            externs |= set(ex)
            o["decl"] = decl
        prefix = "" if o["scope"] != "local" else "static "
        if o["section"] in SECTION_DECL and o["section"] != ".data":
            prefix = SECTION_DECL[o["section"]] + prefix
        if o["decl"].startswith("__PACKED__"):
            typedef, _, decl = o["decl"][len("__PACKED__"):].partition("\n")
            bodies.append('#pragma pack(1)\n' + typedef + '\n' + prefix + decl + '\n#pragma pack()')
        else:
            bodies.append(prefix + align8_decl(o["decl"], alignment))
    defined = {c_name(o["name"]) for o in groups}
    lines = ['#include "types.h"', ""]
    for name in sorted(externs - defined):
        lines.append(f'extern u8 {c_name(name)}[];')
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
