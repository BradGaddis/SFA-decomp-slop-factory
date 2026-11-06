#!/usr/bin/env python3
"""Emit and verify the MWCC float-pool ladder a split unit's `.text` was compiled against.

THE DEFECT THIS REMOVES
-----------------------
An mbg split unit's `.text` addresses a TU-wide `.rodata` block at fixed displacements
(`lfs f1,0x1c(r5)`), but a candidate C body only owns the literals *it* mentions.  MWCC then
lays the pool out from 0x00 in that body's own first-use order, so every displacement after
the first entry is wrong.  That is the whole `pool` blocker: 643 units, 740,808 B.  The
`w_hand_mbg` wave reproduced one such block by hand (`scratch/work/w_hand_mbg/ladder.c`) and
proved it byte-exact, then re-authored the already-installed `mbg0:fn_19_6260` on it with an
identical `.text`.  A hand-authored artefact cannot be reused by the next wave, so the ladder
is generated here from retail's own bytes.

WHAT IT DOES
------------
1. Reads the unit's retail split object, simulates each instruction's register values, and
   reports every `(pool symbol, displacement)` its `.text` loads from (`.rodata` bases only).
2. Decodes that block from the module's rodata split object: one f32 per 4-byte slot, the
   f64 int->float bias `0x4330000080000000` where retail put it, and the zero pad that
   8-aligns it.
3. Emits a ladder: one `__declspec(section ".data")` helper per run of slots, one statement
   per slot in first-use order, with the converting statement last in its function (MWCC
   appends the bias at the end of the function that first converts).  Pinned to `.data` so
   the helpers contribute no `.text`; `tools/pool_sym.py` drops the private section and
   points the `.text` relocations at the module symbol.
4. Verifies the ladder by compiling it alone and comparing its `.rodata` to retail's block,
   slot by slot.  A ladder that does not reproduce the block exits non-zero and says which
   slot, so a wave never measures a body against a wrong pool.

    python3 tools/mbg_pool_ladder.py refs   mbg0:fn_19_8580
    python3 tools/mbg_pool_ladder.py emit   mbg0:fn_19_8580
    python3 tools/mbg_pool_ladder.py verify mbg0:fn_19_8580
    python3 tools/mbg_pool_ladder.py seed   mbg0:fn_19_8580 scratch/work/w_hand_mbg/g8580.c -o x.c
    python3 tools/mbg_pool_ladder.py check  mbg0:fn_19_8580 scratch/work/w_hand_mbg/g8580.c
    python3 tools/mbg_pool_ladder.py census --module mbg0 [--seq]

`check` writes the seeded body to a lane directory, then runs `tools/unit_sections.py` on it,
so the verdict is the installer's four facts and not a second opinion.  `census` runs the
same measurement over every pool-blocked unit of a module and prints a counts summary.

WHY THE LADDER MUST BE FIRST IN THE TRANSLATION UNIT
----------------------------------------------------
MWCC gives the pool symbol to the *section* (`.rodata.0`, value 0) when several entries are
live at once, and then the reference is `lis/addi` of the section base plus the displacement
retail has.  A body with two distant literals and no ladder gets one `@N` symbol per entry
(value = the entry offset, displacement 0), which cannot be retargeted at the block base at
all.  `seed` therefore always prepends the ladder, and `pool_sym --report` names that symbol
shape when a body was compiled without it.

A unit whose `.text` relocates to more than one `.rodata` symbol cannot be retargeted by
`pool_sym` (one candidate pool symbol would have to become two names); `refs`/`emit` say so
in one line instead of emitting a ladder that cannot be used.
"""
from __future__ import annotations

import argparse
import functools
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
from pool_sym import Elf, ElfError  # noqa: E402

OBJDUMP = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objdump"

# `-sdata 0 -sdata2 0` is what pushes the pool out of `.sdata2` into `.rodata` with the
# `lis`+`lfs` shape retail has; it is the recipe the w_hand_mbg lane measured with.
POOL_FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0"]
DEFAULT_COMPILER = "GC/1.3"

BIAS = bytes.fromhex("4330000080000000")     # (f64)(s32) -> f32 conversion magic
F32_ZERO = bytes.fromhex("00000000")

# dtk carves the module's read-only pool into `lbl_<mod>_rodata_<hex>` symbols; a `.sdata2`
# entry (the default `-sdata2` home of the int->float bias) is the same block by another name.
_SECTION = re.compile(r"(?:^|_)(?:rodata|sdata2)_[0-9A-Fa-f]+$")

# Instructions whose first operand is a destination, not a read.  Only used to avoid counting
# a stale register value as a pool reference; a miss here only shortens a ladder, and
# `verify` then fails loudly instead of measuring against a wrong pool.
_WRITES_FIRST = frozenset({"lis", "addi", "addis", "li", "mr", "lis", "lwz", "lfs", "lfd"})


# --------------------------------------------------------------------------- units
def split_unit(unit: str) -> tuple[str, str]:
    """`mbg0:fn_19_8580` -> ('mbg0','fn_19_8580'); a bare stem is main."""
    module, _, stem = unit.rpartition(":")
    if not stem:
        return "main", unit
    return (module or "main"), stem


def retail_object(module: str, stem: str) -> Path:
    """The retail split object, at `build/GF7E01/<module>/obj/<unit>.o`.

    `build/GF7E01/obj/<unit>.o` is main's layout only - the path most tools quote, and the
    reason a REL lane's first dtk call used to fail.
    """
    path = M.unit_paths(module, stem)["retail"]
    if not path.is_file():
        raise SystemExit(f"mbg_pool_ladder: no retail object at {path}")
    return path


# --------------------------------------------------------------------------- disassembly
def _parse_operands(text: str) -> tuple[str, list[str]]:
    mnemonic, _, rest = text.partition(" ")
    rest = rest.strip()
    return mnemonic, [a.strip() for a in rest.split(",")] if rest else []


def _mem(operand: str) -> tuple[int, str] | None:
    """`0x1c(r5)` / `-4(r11)` -> (disp, base register)."""
    m = re.match(r"^(-?(?:0x[0-9a-fA-F]+|\d+))?\((r\d+)\)$", operand)
    if not m:
        return None
    disp = int(m.group(1), 0) if m.group(1) else 0
    return disp, m.group(2)


def disassemble(obj: Path) -> list[dict]:
    """Instructions in order, each with the relocations objdump printed under it.

    `objdump -d -r` puts relocations on tab-indented continuation lines, which is exactly the
    line shape the `w_hand_mbg` journal records as having been silently skipped: keep them
    attached to the instruction above.
    """
    out = subprocess.run([str(OBJDUMP), "-d", "-r", str(obj)],
                         capture_output=True, text=True).stdout
    ins: list[dict] = []
    for line in out.splitlines():
        if "\t" in line and re.match(r"^\s*[0-9a-fA-F]+:\t", line):
            addr, rest = line.split("\t", 1)
            # `addr:\t<8 hex bytes>\t<assembled text>` - the text is the last field, the byte
            # column in between is not an operand.
            text = rest.split("\t")[-1].strip()
            if not text:
                continue
            mnemonic, operands = _parse_operands(text)
            ins.append({"addr": int(addr.strip().rstrip(":"), 16),
                        "text": text, "mnemonic": mnemonic,
                        "operands": operands, "relocs": []})
            continue
        m = re.match(r"^\s*([0-9a-fA-F]+):\s+(R_PPC_\S+)\s+(\S+)", line)
        if m and ins:
            ins[-1]["relocs"].append((m.group(2), m.group(3)))
    return ins


def pool_refs(obj: Path) -> dict[str, dict[int, int]]:
    """`{rodata symbol: {displacement: width}}` for the pool bases this `.text` uses.

    The register file is simulated as `reg -> (symbol, addend)` so a `lis/addi` pair and an
    `addi r4,r5,0x8` alias both resolve to the same block offset.  Only `.rodata`/`.sdata2`
    symbols are reported: `.data`/`.bss` operands are other units' objects, not the pool.
    """
    regs: dict[str, tuple[str, int]] = {}
    out: dict[str, dict[int, int]] = {}
    for item in disassemble(obj):
        mnemonic, operands, relocs = item["mnemonic"], item["operands"], item["relocs"]
        # 1. operands that read through a register already holding a pool address.
        for index, op in enumerate(operands):
            mem = _mem(op)
            if mem is None:
                # A pool address also travels as a plain argument (`memcpy(dst, block, n)`),
                # where there is no memory operand at all: record the base register's own
                # addend so a block used only as an address still gets a ladder.  The
                # destination of a register-writing instruction is not a read.
                if (re.fullmatch(r"r\d+", op) and op in regs
                        and not (index == 0 and mnemonic in _WRITES_FIRST)):
                    sym, addend = regs[op]
                    # An address-only use proves the block is referenced, not that it holds a
                    # float: width 0 marks it, so a unit that only passes `block` to a
                    # `memcpy` is not mistaken for one that loads a literal out of it.
                    out.setdefault(sym, {}).setdefault(addend, 0)
                continue
            disp, base = mem
            if base in regs:
                sym, addend = regs[base]
                width = 8 if mnemonic == "lfd" else 4
                # A real load upgrades an address-only use of the same entry.
                out.setdefault(sym, {})[addend + disp] = width
        # 2. assignment of a new address.
        target = None
        if relocs:
            sym = next((s for _t, s in relocs if _SECTION.search(s)), None)
            if sym is not None:
                target = (sym, 0)
                if mnemonic == "addi" and len(operands) == 3:
                    base = operands[1]
                    if base in regs and regs[base][0] == sym:
                        target = (sym, regs[base][1])
        elif mnemonic == "addi" and len(operands) == 3:
            base = operands[1]
            if base in regs:
                target = (regs[base][0], regs[base][1] + int(operands[2], 0))
        # 3. any write to a register invalidates its old value.
        if operands and mnemonic not in ("cmp", "cmpw", "cmpl", "fcmpo", "fcmpu",
                                         "stb", "sth", "stw", "stfs", "stfd",
                                         "stwu", "stmw", "blr", "b", "bl", "beq",
                                         "bne", "ble", "bge", "fadds", "fsubs",
                                         "fmuls", "fdivs", "fmadds", "fmsubs",
                                         "fcfid", "fctiwz", "frsp", "fneg", "fabs"):
            regs.pop(operands[0], None)
        if target is not None:
            regs[operands[0]] = target
    return out


# --------------------------------------------------------------------------- retail bytes
@functools.lru_cache(maxsize=64)
def module_symbol_bytes(module: str, symbol: str) -> tuple[bytes, int, int]:
    """(section bytes, symbol value, symbol size) for `symbol` in the module's split objects."""
    obj_dir = M.unit_paths(module, "")["retail"].parent
    if not obj_dir.is_dir():
        raise SystemExit(f"mbg_pool_ladder: no split objects in {obj_dir}")
    for obj in sorted(obj_dir.glob("*.o")):
        try:
            elf = Elf(obj)
            syms = elf.symbols()
            strtab = elf.sections[elf.sections[elf.symtab_index()].link].data
        except (ElfError, OSError):
            continue
        for sym in syms:
            if sym["shndx"] in (0, 0xFFF1, 0xFFF2):
                continue
            if elf.sym_name(sym, strtab) != symbol:
                continue
            sec = elf.sections[sym["shndx"]]
            return bytes(sec.data), sym["value"], sym["size"]
    raise SystemExit(f"mbg_pool_ladder: {module}: no split object defines {symbol}")


def block(module: str, symbol: str, extent: int) -> bytes:
    data, value, _size = module_symbol_bytes(module, symbol)
    if value + extent > len(data):
        raise SystemExit(f"mbg_pool_ladder: {symbol} + {extent:#x} runs past the end of "
                         f"the module rodata ({len(data):#x} B)")
    return data[value:value + extent]


# --------------------------------------------------------------------------- emission
def _fmt(value: float) -> str:
    """A C `float` literal that rounds back to exactly this f32."""
    text = repr(value).replace("e+", "e")
    return f"{text}f"


def _fmt64(value: float) -> str:
    """A C `double` literal that rounds back to exactly these 8 bytes."""
    return repr(value).replace("e+", "e")


def _is_denormal_f32(raw: bytes) -> bool:
    bits = int.from_bytes(raw, "big")
    exp = (bits >> 23) & 0xFF
    return exp == 0 and (bits & 0x7FFFFF) != 0


@functools.lru_cache(maxsize=64)
def f64_starts(module: str, symbol: str) -> frozenset[int]:
    """Offsets where the pool holds an 8-byte entry.

    The unit's own `.text` is the authority for the entries it loads (`lfd` = 8 bytes), and
    the int->float bias is 8 bytes by construction.  The whole module is scanned because a
    split unit reads entries its siblings' functions introduced: decoding one of those as two
    f32 entries would put a duplicate value in the ladder and MWCC would collapse it.

    Cached per (module, symbol): the scan is 105 objects and the census asks 30 times.  The
    cache is per process, so a long-lived caller must not keep this module alive across a
    re-split (the CLI does not).
    """
    starts = set()
    obj_dir = M.unit_paths(module, "")["retail"].parent
    for obj in sorted(obj_dir.glob("*.o")):
        try:
            refs = pool_refs(obj)
        except Exception:  # noqa: BLE001 - an unreadable object cannot name an entry
            continue
        for off, width in (refs.get(symbol) or {}).items():
            if width == 8:
                starts.add(off)
    return frozenset(starts)


def decode(blob: bytes, starts=None) -> list[tuple[str, bytes]]:
    """Split a block into slots: ('bias'|'pad'|'f32'|'f64', raw bytes).

    A pad is the zero word MWCC inserts so an 8-byte entry starts 8-aligned; it is not an
    entry, so it must not be emitted as a `0.0f` statement.  `starts` are the offsets the
    module's `lfd` loads prove are 8-byte entries.
    """
    starts = set(starts or ())
    slots: list[tuple[str, bytes]] = []
    i = 0
    while i < len(blob):
        if blob[i:i + 8] == BIAS and i % 8 == 0:
            slots.append(("bias", blob[i:i + 8]))
            i += 8
            continue
        if i in starts:
            slots.append(("f64", blob[i:i + 8]))
            i += 8
            continue
        if i % 8 == 4 and blob[i:i + 4] == F32_ZERO and (
                (i + 4) in starts or blob[i + 4:i + 12] == BIAS):
            slots.append(("pad", blob[i:i + 4]))
            i += 4
            continue
        slots.append(("f32", blob[i:i + 4]))
        i += 4
    return slots


def reproduce_problem(slots: list[tuple[str, bytes]]) -> str | None:
    """Why this slot list cannot be one ladder, or None.

    MWCC stores one pool entry per distinct literal per translation unit (measured: two
    `0.0f` in one function and in two functions both collapse to one entry), so a block that
    holds the same value at two offsets is the concatenation of two TUs' pools - it cannot be
    reproduced from one source file.  Saying that is the difference between a ladder that
    fails here and a body measured against a wrong pool.
    """
    seen: dict[bytes, int] = {}
    offset = 0
    for kind, raw in slots:
        if kind == "pad":
            offset += 4
            continue
        if kind in ("f32", "f64"):
            first = seen.get(raw)
            if first is not None:
                value = struct.unpack(">f", raw[:4])[0] if kind == "f32" \
                    else struct.unpack(">d", raw)[0]
                return (f"the same constant {value!r} appears at {first:#04x} and "
                        f"{offset:#04x}; MWCC keeps one pool entry per distinct literal, so "
                        f"this block is two translation units' pools concatenated and no "
                        f"single ladder can place both")
            seen[raw] = offset
            if kind == "f32" and _is_denormal_f32(raw):
                return (f"word at {offset:#04x} ({raw.hex()}) is a denormal, not an FP "
                        f"literal - this block is a byte/word table, not a function's float "
                        f"pool")
        offset += 8 if kind in ("f64", "bias") else 4
    return None



def _stmt(index: int, kind: str, raw: bytes) -> str:
    """One ladder statement whose single FP literal is the slot's value.

    0.0f and 1.0f fold away through a multiply (they are the multiply's annihilator and
    identity), so they are forced through a compare instead - the idiom the hand-built
    ladder used for the same two slots.
    """
    if kind == "bias":
        return "    v = (f32) n;"
    if kind == "f64":
        return f"    d = d * {_fmt64(struct.unpack('>d', raw)[0])};"
    value = struct.unpack(">f", raw)[0]
    if value == 0.0 and raw != bytes.fromhex("80000000"):
        return "    if (v < 0.0f) {\n        v = -v;\n    }"
    if value == 1.0:
        return "    if (v > 1.0f) {\n        v = v - 1.0f;\n    }"
    if raw == bytes.fromhex("80000000"):
        return "    if (v > -0.0f) {\n        v = -v;\n    }"
    return f"    v = v * {_fmt(value)};"


def emit(module: str, symbol: str, extent: int, starts=None) -> str:
    """The ladder source for `symbol`'s block, released so it reproduces retail's bytes."""
    starts = f64_starts(module, symbol) if starts is None else starts
    slots = decode(block(module, symbol, extent), starts)
    problem = reproduce_problem(slots)
    if problem:
        raise SystemExit(f"mbg_pool_ladder: {module}:{symbol}: cannot build one ladder: "
                         f"{problem}")
    lines = [
        f'/* Pool ladder for the {module} translation unit whose FP constants live in retail\'s',
        f" * `{symbol}` block. Reproduces {extent:#x} bytes of that block, one entry per",
        " * distinct literal in first-use order, with the int->float bias appended to the end",
        " * of the function that first converts (MWCC's allocation order).  Pinned to .data:",
        " * contributes no .text, never called, deleted with the pool by tools/pool_sym.py. */",
    ]
    groups: list[list[tuple[str, bytes]]] = []
    current: list[tuple[str, bytes]] = []
    klass = None

    def close() -> None:
        nonlocal current, klass
        if current:
            groups.append(current)
        current, klass = [], None

    for kind, raw in slots:
        if kind == "pad":
            continue                      # the compiler inserts it for the alignment
        if kind == "bias":
            # MWCC appends the conversion's f64 entry after its function's other constants,
            # so the bias is always the last entry of its function.
            current.append((kind, raw))
            close()
            continue
        mine = "f64" if kind == "f64" else "f32"
        if klass is not None and mine != klass:
            # Measured: an f64 literal in a function that also has f32 literals is allocated
            # before them, whatever the source order (`ord_one_func_f64_live`).  One entry
            # kind per helper keeps the order equal to the slot order.
            close()
        current.append((kind, raw))
        klass = mine
    close()
    for gi, group in enumerate(groups, 1):
        converts = any(kind == "bias" for kind, _ in group)
        doubles = any(kind == "f64" for kind, _ in group)
        param = "s32 n" if converts else ("f64 n" if doubles else "f32 n")
        lines.append(f'__declspec(section ".data") static f32 poolLadder{gi}({param}) {{')
        # The conversion *is* the bias statement: MWCC appends its f64 entry after the
        # function's other constants whatever the program order, so the declaration carries
        # it and the slot order below stays the entry order.
        if converts:
            lines.append("    f32 v = (f32) n;")
        elif doubles:
            lines.append("    f64 d = n;")
        else:
            lines.append("    f32 v = n;")
        for kind, raw in group:
            if kind == "bias":
                continue
            lines.append(_stmt(0, kind, raw))
        lines.append("    return (f32) d;" if doubles else "    return v;")
        lines.append("}")
    return "\n".join(lines) + "\n"


# --------------------------------------------------------------------------- verification
def verify(module: str, symbol: str, extent: int, compiler: str = DEFAULT_COMPILER,
           work: Path | None = None) -> tuple[bool, str]:
    """Compile the ladder alone and compare its `.rodata` with retail's block."""
    work = Path(work or ROOT / "scratch" / "work" / "w_tool4" / "ladder")
    work.mkdir(parents=True, exist_ok=True)
    try:
        source = emit(module, symbol, extent)
    except SystemExit as exc:
        return False, str(exc).replace("mbg_pool_ladder: ", "")
    src = work / f"{module}__{symbol}.c"
    src.write_text('#include "types.h"\n\n' + source)
    obj = work / f"{module}__{symbol}.o"
    ok, log = M.build(src, obj, compiler, POOL_FLAGS)
    if not ok:
        return False, f"ladder does not compile:\n{log[-800:]}"
    got = M.section_bytes(obj).get(".rodata")
    if got is None:
        return False, "ladder compiled but owns no .rodata (the pool was folded away)"
    want = block(module, symbol, extent)
    if got[:extent] == want:
        return True, f"{extent:#04x} bytes: {len(decode(want))} slot(s) reproduce retail exactly"
    bad = [i for i in range(0, extent, 4) if got[i:i + 4] != want[i:i + 4]]
    detail = ", ".join(
        f"{i:#04x}: want {want[i:i + 4].hex()} got {got[i:i + 4].hex()}" for i in bad[:6])
    return False, (f"ladder differs at {len(bad)} slot(s) of {extent // 4}: {detail}"
                   + ("" if got else " (empty .rodata)"))


def extent_for(refs: dict[int, int]) -> int:
    """Bytes the ladder must reproduce: past the last referenced slot, 4-byte aligned."""
    return (max(off + (width or 4) for off, width in refs.items()) + 3) & ~3


def _is_address_only(refs: dict[int, int]) -> bool:
    return all(width == 0 for width in refs.values())


# --------------------------------------------------------------------------- driver
def plan(unit: str) -> dict:
    """Everything a caller needs: retail object, pool symbol, displacement map, extent."""
    module, stem = split_unit(unit)
    obj = retail_object(module, stem)
    refs = pool_refs(obj)
    if not refs:
        raise SystemExit(f"mbg_pool_ladder: {unit}: .text loads nothing from a .rodata pool")
    float_bases = {sym: offs for sym, offs in refs.items()
                   if not _is_address_only(offs)}
    if not float_bases:
        raise SystemExit(
            f"mbg_pool_ladder: {unit}: .text only takes the address of "
            f"{', '.join(sorted(refs))} - the block is a byte/word data table, not a float "
            f"pool. Declare the symbol as an extern array (tools/data_extern.py); no ladder "
            f"can help and MWCC would fold the values away")
    if len(float_bases) > 1:
        raise SystemExit(
            f"mbg_pool_ladder: {unit}: .text relocates to {len(float_bases)} .rodata pools "
            f"({', '.join(sorted(float_bases))}); pool_sym can only retarget one candidate "
            f"pool symbol, so this unit needs its own anchor handling")
    symbol = next(iter(float_bases))
    offsets = float_bases[symbol]
    return {"module": module, "stem": stem, "retail": obj, "symbol": symbol,
            "offsets": offsets, "extent": extent_for(offsets)}


def seed(unit: str, body: str, out: Path | None = None) -> Path:
    """Write `body` with the ladder prepended, so the pool offsets are retail's."""
    info = plan(unit)
    text = Path(body).read_text()
    for marker in ("poolLadder", '__declspec(section ".data") static f32 seed'):
        if marker in text:
            raise SystemExit(
                f"mbg_pool_ladder: {unit}: {body} already carries a pool helper (`{marker}`); "
                f"seeding it again would emit two ladders and shift every offset")
    header = (f"/* mbg_pool_ladder: pool base `{info['symbol']}` ({info['extent']:#x} B) for "
              f"{unit}.\n"
              f" * Generated by tools/mbg_pool_ladder.py from retail's split object; the "
              f"ladder is\n"
              f" * pinned to .data and deleted with the private .rodata by tools/pool_sym.py. */\n")
    ladder = emit(info["module"], info["symbol"], info["extent"])
    # The ladder needs `types.h`; a body that already includes it keeps one include.
    if '#include "types.h"' in text:
        body_text = text
        seeded = body_text.replace('#include "types.h"',
                                   '#include "types.h"\n\n' + ladder, 1)
    else:
        seeded = '#include "types.h"\n\n' + ladder + "\n" + text
    out = Path(out or (ROOT / "scratch" / "work" / "w_tool4" / "seed"
                       / f"{info['module']}__{info['stem']}.c"))
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(header + seeded)
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    for name in ("refs", "emit", "verify"):
        p = sub.add_parser(name)
        p.add_argument("unit")
        p.add_argument("--compiler", default=DEFAULT_COMPILER)
    s = sub.add_parser("seed")
    s.add_argument("unit")
    s.add_argument("body")
    s.add_argument("-o", "--out")
    c = sub.add_parser("check")
    c.add_argument("unit")
    c.add_argument("body")
    c.add_argument("--compiler", default=None)
    c.add_argument("--flags", default="")
    c.add_argument("--post", default="")
    c.add_argument("--seq", action="store_true")
    ce = sub.add_parser("census")
    ce.add_argument("--module", default=None,
                    help="module to census (default: the mbg clones, mbg0/mbg1/mbg2)")
    ce.add_argument("--seq", action="store_true")
    ce.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)

    if a.cmd == "refs":
        info = plan(a.unit)
        print(f"{a.unit}: pool base {info['symbol']} ({info['module']})")
        for off, width in sorted(info["offsets"].items()):
            value = struct.unpack(">f", block(info["module"], info["symbol"],
                                              off + 4)[off:off + 4])[0]
            print(f"  {off:#04x} {'f64' if width == 8 else 'f32'} {value!r}")
        print(f"  extent {info['extent']:#04x}")
        return 0
    if a.cmd == "emit":
        info = plan(a.unit)
        print(emit(info["module"], info["symbol"], info["extent"]), end="")
        return 0
    if a.cmd == "verify":
        info = plan(a.unit)
        ok, why = verify(info["module"], info["symbol"], info["extent"], a.compiler)
        print(f"{a.unit}: {'ladder matches retail' if ok else 'LADDER WRONG'}: {why}")
        return 0 if ok else 1
    if a.cmd == "seed":
        print(seed(a.unit, a.body, Path(a.out) if a.out else None))
        return 0
    if a.cmd == "check":
        import unit_sections  # noqa: PLC0415 - shared bar, one implementation
        seeded = seed(a.unit, a.body)
        flags = unit_sections.parse_flags(a.flags) or None
        module, stem = split_unit(a.unit)
        # The ladder is private `.rodata`; the unit is only installable once pool_sym has
        # pointed the .text relocations at the module symbol and dropped the section.  That
        # is the registered post the install would run, so measure with it rather than with a
        # tool-side guess.
        post = a.post or (f"$python tools/pool_sym.py "
                          f"build/GF7E01/{'' if module == 'main' else module + '/'}src/{stem}.o")
        return unit_sections.one(a.unit, str(seeded), a.compiler, flags, post, seq=a.seq)
    if a.cmd == "census":
        return census(a.module, seq=a.seq, as_json=a.json)
    return 2


def census(module: str | None = None, seq: bool = False, as_json: bool = False) -> int:
    """Measure every pool-blocked unit of a module against the shared ladder.

    The point is the *count*, not a body: a wave needs to know how many of the blocker's
    units the ladder converts and which residuals are left afterwards.
    """
    import json  # noqa: PLC0415
    import sqlite3  # noqa: PLC0415

    db = ROOT / "scratch" / "data" / "project.db"
    conn = sqlite3.connect(f"file:{db}?mode=ro", uri=True)
    if module:
        rows = conn.execute(
            "SELECT module, unit, bytes FROM queue WHERE blocker='pool' AND module=?"
            " ORDER BY module, bytes DESC", (module,)).fetchall()
    else:
        rows = conn.execute(
            "SELECT module, unit, bytes FROM queue WHERE blocker='pool'"
            " AND module IN ('mbg0','mbg1','mbg2') ORDER BY module, bytes DESC").fetchall()
    conn.close()
    out = []
    for mod, stem, size in rows:
        unit = f"{mod}:{stem}"
        row = {"unit": unit, "bytes": size}
        try:
            info = plan(unit)
            row.update(symbol=info["symbol"], extent=info["extent"],
                       offsets=len(info["offsets"]))
        except SystemExit as exc:
            row.update(error=str(exc).replace("mbg_pool_ladder: ", ""))
            out.append(row)
            continue
        ok, why = verify(info["module"], info["symbol"], info["extent"])
        row.update(ladder_ok=ok, ladder=why)
        out.append(row)
    if as_json:
        print(json.dumps(out, indent=1))
    else:
        good = sum(1 for r in out if r.get("ladder_ok"))
        for r in out:
            if r.get("ladder_ok"):
                print(f"  {r['unit']:<20} {r['bytes']:>5} B pool {r['symbol']} "
                      f"{r['extent']:#05x} ladder exact")
            else:
                print(f"  {r['unit']:<20} {r['bytes']:>5} B "
                      f"{r.get('ladder') or r.get('error')}")
        # Three outcomes, three different next tools; a single "not exact" count hid that.
        data = [r for r in out if not r.get("ladder_ok")
                and any(k in (r.get("ladder") or r.get("error") or "")
                        for k in ("only takes the address", "denormal", "not an FP literal"))]
        multi = [r for r in out if not r.get("ladder_ok")
                 and "relocates to" in (r.get("ladder") or r.get("error") or "")]
        print(f"census: {good} of {len(out)} pool-blocked unit(s) get a retail-exact ladder "
              f"({sum(r['bytes'] for r in out if r.get('ladder_ok')):,} B)")
        if data:
            print(f"        {len(data)} reference a byte/word table "
                  f"({sum(r['bytes'] for r in data):,} B): the block holds words that are not "
                  f"FP literals, so declare it extern (tools/data_extern.py) instead")
        if multi:
            print(f"        {len(multi)} load from more than one pool base "
                  f"({sum(r['bytes'] for r in multi):,} B): pool_sym renames one candidate "
                  f"pool symbol, so two retail anchors need a section split")
    return 0 if all(r.get("ladder_ok") for r in out) else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
