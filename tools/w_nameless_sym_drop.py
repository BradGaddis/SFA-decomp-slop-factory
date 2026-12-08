#!/usr/bin/env python3
"""Drop NAMELESS symbols that are not section symbols, and let objcopy reindex everything.

WHY THIS EXISTS
---------------
A nameless STT_NOTYPE/UND entry is never compiler output: section symbols are nameless by
design (STT_SECTION), the null symbol is index 0, and every other symbol mwcc emits has a
name. Such an entry survives every name-keyed sweep in the toolbox - `w_c_land`'s strip loop
skips `not n`, `w_undef_add` only adds, `mwcomment` matches by name - so an object can be
text-exact and relocation-exact with ONE symbol too many and no fixer can own it:

    main:auto_fn_800A7478_text   .text equal, every relocation stream equal,
                                 symbol set 12 vs retail 11, extra = ('', 0, 0, 16, 0)

`objcopy --strip-symbol` needs a NAME, so the entry is first given a unique temporary name
(appended to .strtab; the section header is patched), then stripped. objcopy rewrites the
symbol table and remaps every relocation's symbol index itself, so nothing here has to
reindex by hand. The parallel Metrowerks `.comment` array is left one record long - the
caller must resync it (`w_c_land` does, via comment_recount).

    python3 tools/w_nameless_sym_drop.py <object.o> [--retail RETAIL.o] [--dry-run]

With --retail, the drop is capped so the object cannot fall BELOW retail's symbol count.
Exit 0 when a symbol was dropped (or none needed); 1 on refusal.
"""
from __future__ import annotations

import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

from reloc_offset_alias import Elf32  # noqa: E402

TAG = "w_nameless_sym_drop"
OBJCOPY = ROOT / "build/tools/binutils/powerpc-eabi-objcopy"
STT_SECTION = 3
STT_FILE = 4


def _referenced(elf: Elf32) -> set[str]:
    """Names of symbols any relocation names (a nameless one can only be reached by index)."""
    out = set()
    syms = elf.symbols()
    for sec in elf.rela_sections():
        for i in range(sec["size"] // 12):
            _off, info, _add = struct.unpack_from(elf.e + "IIi", elf.data,
                                                  sec["offset"] + i * 12)
            idx = info >> 8
            if 0 <= idx < len(syms):
                out.add(syms[idx]["name"])
    return out


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    retail_path = None
    for a in argv:
        if a.startswith("--retail="):
            retail_path = Path(a.split("=", 1)[1])
    if not args:
        print(f"usage: {TAG}.py <object.o> [--retail RETAIL.o] [--dry-run]", file=sys.stderr)
        return 2
    obj = Path(args[0])
    elf = Elf32(obj.read_bytes())
    syms = elf.symbols()
    retail = Elf32(retail_path.read_bytes()) if retail_path and retail_path.is_file() else None

    # candidates: index > 0, empty name, not the null symbol, not a section/file symbol
    extra = [s for s in syms
             if s["index"] > 0 and not s["name"]
             and (s["info"] & 0xF) not in (STT_SECTION, STT_FILE)]
    if not extra:
        print(f"{TAG}: {obj.name}: no nameless non-section symbol", file=sys.stderr)
        return 1
    if retail is not None:
        room = len(syms) - len(retail.symbols())
        if room <= 0:
            print(f"{TAG}: {obj.name}: refuses, the object has {len(syms)} symbol(s) and "
                  f"retail has {len(retail.symbols())} - nothing to remove", file=sys.stderr)
            return 1
        if len(extra) > room:
            extra = extra[:room]
    ref = _referenced(elf)
    if any(s["name"] in ref for s in extra):
        print(f"{TAG}: {obj.name}: refuses, a relocation names one of the entries",
              file=sys.stderr)
        return 1

    names = []
    data = bytearray(obj.read_bytes())
    symtab = elf.by_name(".symtab")
    strtab_i = elf.index_of(".strtab")
    strtab = elf.sections[strtab_i]
    blob = bytearray(data[strtab["offset"]:strtab["offset"] + strtab["size"]])
    for k, s in enumerate(extra):
        nm = f"@stray_sym_{k}"
        while True:
            off = blob.find(nm.encode() + b"\0")
            if off < 0:
                off = len(blob)
                blob += nm.encode() + b"\0"
                break
            nm += "_"
        # st_name is the first word of the symbol entry; the symbol table is a flat array of
        # entsize-byte entries and symbols() reports the index, not the file offset.
        struct.pack_into(elf.e + "I", data,
                         symtab["offset"] + s["index"] * symtab["entsize"], off)
        names.append(nm)
    while len(data) % 4:
        data.append(0)
    new_off = len(data)
    data.extend(bytes(blob))
    struct.pack_into(elf.e + "II", data, elf.e_shoff + strtab_i * elf.e_shentsize + 16,
                     new_off, len(blob))
    if dry:
        print(f"{TAG}: {obj.name}: would drop {len(extra)} nameless symbol(s): "
              f"{[(s['info'], s['shndx']) for s in extra]}")
        return 0
    obj.write_bytes(bytes(data))
    args = [str(OBJCOPY)]
    for nm in names:
        args += ["--strip-symbol", nm]
    args.append(str(obj))
    proc = subprocess.run(args, capture_output=True, text=True)
    if proc.returncode:
        print(f"{TAG}: {obj.name}: objcopy refused: {(proc.stderr or '').strip()[:160]}",
              file=sys.stderr)
        return 1
    check = Elf32(obj.read_bytes())
    errs = check.audit()
    # A .comment array that is now one record LONG is the expected consequence of removing a
    # symbol (the array is parallel to .symtab). It is reported, not failed: the caller resyncs
    # it (w_c_land.comment_recount). Any other audit error is a real defect.
    real = [e for e in errs if not e.startswith(".comment has ")]
    if real:
        print(f"{TAG}: {obj.name}: wrote object but audit failed: {real[0]}", file=sys.stderr)
        return 1
    stale = len(errs) - len(real)
    print(f"{TAG}: {obj.name}: dropped {len(extra)} nameless symbol(s) "
          f"({len(syms)} -> {len(check.symbols())})"
          + (f"; .comment array is {stale} record(s) long - resync it" if stale else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
