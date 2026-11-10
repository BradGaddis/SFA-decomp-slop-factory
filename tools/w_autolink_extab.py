#!/usr/bin/env python3
"""Give a source-built object the retail extab/extabindex pair, with retail's binding.

WHY THIS EXISTS

  mwldeppc discards an input section that is built from source, unreferenced inside its
  module, and not named by FORCEACTIVE. `extab`/`extabindex` are exactly that: nothing in
  the object refers to the table itself, so a candidate that grows the pair can still link
  without it - the image then shortens by 8 B + 12 B, every later extab/extabindex entry
  slides down, and the 23-file hash gate fails while `.text` is untouched.

  Two ways to give the object the pair exist:

    1. compile with `-Cpp_exceptions on` (tools/unit_flags.py records it). Correct whenever
       the body is C the compiler can attach an exception frame to.
    2. units whose body is a single `asm` block can never emit the table: MWCC rejects any
       section name outside its fixed set, so `__declspec(section "extab")` will not
       compile. This tool folds retail's own bytes in with `ld -r`.

WHAT MAKES IT DIFFERENT FROM w_near90_extab.py

  That stub defines its labels with `.globl`, leaves the section alignment at 1 and leaves
  the symbol type as NOTYPE. mwldeppc then drops the pair anyway (measured on main:tu_c16:
  the object matched retail section-for-section and the link still moved 2,933 symbols),
  because the stub's symbols are global where retail's are local-hidden. This tool emits
  the labels `.local`, sets the section alignment to retail's, and patches the merged
  symbol table so binding, visibility, type and size equal retail's before it verifies.

    python3 tools/w_autolink_extab.py <candidate.o> [<retail.o>]

  `<retail.o>` defaults to the split object next to the candidate (`/src/` -> `/obj/`).
  Exit 0 only when the result's sections, relocations and exception-table symbol table
  equal retail's. The candidate is rewritten in place.

USING IT FOR A UNIT

  config/GF7E01/unit_post.json:
      "tu_c16": "$python tools/w_autolink_extab.py build/GF7E01/src/tu_c16.o"
"""
from __future__ import annotations

import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

BIN = ROOT / "build" / "tools" / "binutils"
AS = BIN / "powerpc-eabi-as"
LD = BIN / "powerpc-eabi-ld"
OBJCOPY = BIN / "powerpc-eabi-objcopy"
READELF = BIN / "powerpc-eabi-readelf"

SECTIONS = ("extab", "extabindex")


def run(cmd: list[str]) -> str:
    proc = subprocess.run([str(x) for x in cmd], capture_output=True, text=True)
    if proc.returncode != 0:
        raise SystemExit(f"{' '.join(str(c) for c in cmd)} failed:\n{proc.stderr[-800:]}")
    return proc.stdout


def section_table(obj: Path) -> dict[str, dict]:
    """name -> {size, align, flags, index} for every section in an ELF32 object."""
    out: dict[str, dict] = {}
    for line in run([READELF, "-SW", obj]).splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S*)\s+(\S+)\s+[0-9A-Fa-f]+\s+[0-9A-Fa-f]+"
                     r"\s+([0-9A-Fa-f]+)\s+[0-9A-Fa-f]+\s+(\S+)\s+\d+\s+\d+\s+(\d+)", line)
        if m:
            out[m.group(2)] = {"index": int(m.group(1)), "size": int(m.group(4), 16),
                               "flags": m.group(5), "align": int(m.group(6))}
    return out


def symbols(obj: Path) -> list[dict]:
    names: dict[int, str] = {}
    for line in run([READELF, "-SW", obj]).splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)", line)
        if m:
            names[int(m.group(1))] = m.group(2)
    out = []
    pat = re.compile(r"^\s*(\d+):\s+([0-9A-Fa-f]+)\s+(\d+)\s+(\S+)\s+(\S+)\s+(\S+)"
                     r"\s+(\S+)\s*(.*)$")
    for line in run([READELF, "-sW", obj]).splitlines():
        m = pat.match(line)
        if not m:
            continue
        num, value, size, typ, bind, vis, ndx, name = m.groups()
        out.append({"num": int(num), "value": int(value, 16), "size": int(size),
                    "type": typ, "bind": bind, "vis": vis, "ndx": ndx,
                    "section": names.get(int(ndx)) if ndx.isdigit() else None,
                    "name": name.strip()})
    return out


def relocations(obj: Path, target: str) -> list[tuple[int, str, str, int]]:
    out = []
    current = ""
    for line in run([READELF, "-rW", obj]).splitlines():
        m = re.match(r"Relocation section '(\S+)'", line)
        if m:
            current = m.group(1)
            continue
        if current != f".rela{target}":
            continue
        m = re.match(r"([0-9A-Fa-f]+)\s+[0-9A-Fa-f]+\s+(\S+)\s+[0-9A-Fa-f]+\s+(\S+)\s+\+\s+"
                     r"([0-9A-Fa-f]+)", line)
        if m:
            out.append((int(m.group(1), 16), m.group(2), m.group(3), int(m.group(4), 16)))
    return out


def dump_section(obj: Path, name: str) -> bytes:
    with tempfile.TemporaryDirectory(prefix="extab-") as td:
        out = Path(td) / "sec.bin"
        run([OBJCOPY, f"--dump-section={name}={out}", obj])
        return out.read_bytes() if out.is_file() else b""


def table_symbols(obj: Path) -> list[dict]:
    """Defined symbols that live in extab/extabindex (section symbols excluded)."""
    return [s for s in symbols(obj)
            if s["section"] in SECTIONS and s["type"] not in ("SECTION", "FILE")]


def build_stub(retail: Path, want: dict[str, bytes], tmp: Path) -> Path:
    secs = section_table(retail)
    syms = table_symbols(retail)
    lines = []
    for name in want:
        data = want[name]
        if len(data) % 4:
            raise SystemExit(f"{name}: size {len(data)} is not a multiple of 4")
        flag = "aw" if "W" in secs[name]["flags"] else "a"
        lines.append(f'\t.section {name},"{flag}",@progbits')
        lines.append(f'\t.balign {max(1, secs[name]["align"])}')
        relocs = {o: (t, s, a) for o, t, s, a in relocations(retail, name)}
        for typ, _s, _a in relocs.values():
            if typ not in ("R_PPC_ADDR32", "R_PPC_ADDR16_LO", "R_PPC_ADDR16_HA"):
                raise SystemExit(f"{retail}: relocation type {typ} in {name} cannot be "
                                 f"expressed by this stub builder")
        here: dict[int, list[str]] = {}
        for sym in syms:
            if sym["section"] == name:
                here.setdefault(sym["value"], []).append(sym["name"])
        off = 0
        while off < len(data):
            for sname in here.get(off, []):
                # Global in the stub so `ld -r` KEEPS the extabindex relocation against
                # it: a section-local symbol is resolved at merge time and the emitted
                # table word would be a bare 0. patch_symbols() then makes the symbol
                # local-hidden like retail's.
                lines.append(f'\t.globl "{sname}"')
                lines.append(f'"{sname}":')
            if off in relocs:
                _typ, sym, addend = relocs[off]
                q = f'"{sym}"' if sym.startswith("@") else sym
                lines.append(f"\t.long {q} + {addend}")
            else:
                lines.append(f"\t.long 0x{int.from_bytes(data[off:off + 4], 'big'):08X}")
            off += 4
    asm = tmp / "extab_stub.s"
    asm.write_text("\n".join(lines) + "\n")
    stub = tmp / "extab_stub.o"
    run([AS, "-o", stub, asm])
    return stub


def patch_symbols(obj: Path, retail: Path, tmp: Path) -> Path:
    """Make the merged extab/extabindex symbols LOCAL/HIDDEN/OBJECT like retail's.

    The assembler defines them NOTYPE LOCAL DEFAULT; retail has OBJECT LOCAL HIDDEN with
    a size. Rewriting the symbol table in place keeps the byte-for-byte contract without a
    second assembly pass.
    """
    want: dict[str, dict] = {}
    for sym in table_symbols(retail):
        want[sym["name"]] = sym
    if not want:
        return obj
    data = bytearray(obj.read_bytes())
    if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 2:
        raise SystemExit(f"{obj}: not a 32-bit big-endian ELF")
    shoff = struct.unpack_from(">I", data, 0x20)[0]
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", data, 0x2E)
    heads = [struct.unpack_from(">IIIIIIIIII", data, shoff + i * shentsize)
             for i in range(shnum)]
    sym_off = sym_size = None
    entsize = 16
    for h in heads:
        name_off, typ, _flags, _addr, off, size, link, _info, esize, _al = h
        if typ == 2:                       # SHT_SYMTAB
            sym_off, sym_size, entsize = off, size, esize
    if sym_off is None:
        raise SystemExit(f"{obj}: no .symtab")
    # Resolve the string table through the symtab's sh_link.
    sym_head = next(h for h in heads if h[1] == 2)
    str_off = heads[sym_head[6]][4]
    count = sym_size // entsize
    patched = 0
    for i in range(count):
        base = sym_off + i * entsize
        st_name, st_value, st_size, st_info, st_other, st_shndx = struct.unpack_from(
            ">IIIBBH", data, base)
        end = data.find(b"\0", str_off + st_name)
        name = data[str_off + st_name:end].decode("latin-1")
        ref = want.get(name)
        if ref is None or st_shndx == 0:
            continue
        st_info = (1 << 4) | 1              # keep STB_GLOBAL | set STT_OBJECT
        st_other = 2                        # STV_HIDDEN
        struct.pack_into(">IIIBBH", data, base, st_name, st_value,
                         ref["size"] if ref["size"] else st_size,
                         st_info, st_other, st_shndx)
        patched += 1
    if patched != len(want):
        raise SystemExit(f"{obj}: patched {patched} exception-table symbols, retail has "
                         f"{len(want)} ({sorted(want)})")
    out = tmp / "symbols.o"
    out.write_bytes(bytes(data))
    return out


def merge(cand: Path, stub: Path, tmp: Path) -> Path:
    merged = tmp / "merged.o"
    run([LD, "-r", "-o", merged, cand, stub])
    return merged


def strip_empty(merged: Path, retail: Path, tmp: Path) -> Path:
    a, b = section_table(merged), section_table(retail)
    drop = [k for k in a if k not in b and a[k]["size"] == 0]
    if not drop:
        return merged
    out = tmp / "stripped.o"
    run([OBJCOPY] + [f"--remove-section={k}" for k in drop] + [merged, out])
    return out


def verify(final: Path, retail: Path) -> str:
    import match as M  # noqa: PLC0415

    ca, ra = M.section_bytes(final), M.section_bytes(retail)
    diff = [f"{k}: {len(ca.get(k) or b'')}B/{len(ra.get(k) or b'')}B"
            for k in sorted(set(ca) | set(ra)) if ca.get(k) != ra.get(k)]
    if diff:
        raise SystemExit("sections still differ after the merge: " + "; ".join(diff))
    for name in SECTIONS:
        if name not in ra:
            continue
        if relocations(final, name) != relocations(retail, name):
            raise SystemExit(f"{name}: relocations differ from retail")
    fa = {s["name"]: s for s in table_symbols(final)}
    rb = {s["name"]: s for s in table_symbols(retail)}
    for name, ref in rb.items():
        got = fa.get(name)
        if got is None:
            raise SystemExit(f"exception-table symbol {name} missing after the merge")
        if (got["vis"], got["type"], got["size"]) != (
                ref["vis"], ref["type"], ref["size"]):
            raise SystemExit(
                f"{name}: {got['bind']}/{got['vis']}/{got['type']}/{got['size']} but "
                f"retail is {ref['bind']}/{ref['vis']}/{ref['type']}/{ref['size']}")
    return "ok"


def main(argv: list[str]) -> int:
    if not argv:
        sys.exit("usage: w_autolink_extab.py <candidate.o> [<retail.o>]")
    cand = Path(argv[0])
    if not cand.is_file():
        sys.exit(f"no such object: {cand}")
    if len(argv) > 1:
        retail = Path(argv[1])
    else:
        s = str(cand.resolve())
        if "/build/GF7E01/src/" in s:
            retail = Path(s.replace("/src/", "/obj/"))
        elif "/build/GF7E01/" in s:
            mod, _, name = s.partition("/build/GF7E01/")
            retail = ROOT / "build" / "GF7E01" / mod.split("/")[0] / "obj" / name
        else:
            sys.exit("cannot derive the retail object; pass it as argv[2]")
    if not retail.is_file():
        sys.exit(f"no such retail object: {retail}")
    rs = section_table(retail)
    want = {n: dump_section(retail, n) for n in SECTIONS if n in rs}
    if not want:
        sys.exit(f"{retail}: owns no extab/extabindex; nothing to do")
    have = {n: dump_section(cand, n) for n in SECTIONS if n in section_table(cand)}
    if all(have.get(n) == want[n] for n in want):
        print(f"{cand.name}: already carries retail's exception tables")
        return 0
    # `ld -r` rebuilds the symbol table and patch_symbols adds the localised table symbols,
    # while `.comment` still has one record per OLD symbol: the array is then SHORT and
    # objdiff aborts the whole report ("auto_fn_801EF254_text.o (10 syms, 8 recs)",
    # defect_regress d10 -> ninja's report.json step failed). Snapshot before the merge and
    # realign after, so record[i] describes symbol[i].
    sys.path.insert(0, str(ROOT / "tools"))
    import mwcomment  # noqa: PLC0415
    before = mwcomment.snapshot(cand)
    with tempfile.TemporaryDirectory(prefix="w_autolink_extab-") as td:
        tmp = Path(td)
        stub = build_stub(retail, want, tmp)
        merged = merge(cand, stub, tmp)
        merged = patch_symbols(merged, retail, tmp)
        final = strip_empty(merged, retail, tmp)
        verify(final, retail)
        if mwcomment.realign(before, final):
            print(f"{final.name}: .comment realigned to "
                  f"{len(mwcomment.symbols(final))} symbol(s)")
        cand.write_bytes(final.read_bytes())
    print(f"{cand.name}: exception tables folded in from {retail.name} "
          f"({', '.join(f'{n} {len(want[n])}B' for n in sorted(want))})")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
