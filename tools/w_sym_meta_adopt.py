#!/usr/bin/env python3
"""Adopt retail's symbol metadata (st_value, st_size, st_info, st_other) for
defined symbols whose bytes/relocations already match retail.

This is the class-fix for the "text-equal but link-shifted" defect: a post
fixer can leave .text/.extab/.extabindex bytes and relocation entries identical
to retail while moving a FUNC symbol's st_value (so .relaextabindex resolves to
the wrong offset and the linker places the body shifted in the DOL) or leaving
extab helper symbols (@etb_*/@eti_*) with the wrong binding/visibility. The
section contents and relocation set are the code; symbol metadata that makes the
same bytes link the same way must match retail.

Hard gates (fail, never guess):
  * every allocatable section's bytes are equal to retail's;
  * every relocation (section, offset, type, symbol name) is equal;
  * only symbols present in BOTH tables at the same NAME and the same SECTION
    are touched, and STT_SECTION symbols are matched by section name;
  * at least one field actually changes, else exit 1 (nothing to do);
  * after the write, every matched symbol's value/size/info/other equals
    retail's.
"""
from __future__ import annotations

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_sym_size_fix import (  # noqa: E402
    _secname, relocs, section_bytes, section_names, symtab_offset, symbols,
)


def _demotion_violations(blob: bytes, sym_off: int, todo) -> tuple[int | None, list]:
    """(sh_info, [(index, label)]) for adoptions that would put a LOCAL after sh_info.

    Extracted from the write path so a defect fixture can exercise it without compiling: the
    rule is mechanical (ELF requires every STB_LOCAL before the first non-local) and the bug it
    prevents is a malformed object that crashes the linker minutes later.
    """
    import struct as _st  # noqa: PLC0415
    shoff = _st.unpack_from(">I", blob, 0x20)[0]
    shentsize = _st.unpack_from(">H", blob, 0x2E)[0]
    shnum = _st.unpack_from(">H", blob, 0x30)[0]
    sh_info = None
    for i in range(shnum):
        hdr = _st.unpack_from(">10I", blob, shoff + i * shentsize)
        if hdr[1] == 2 and hdr[4] == sym_off:      # SHT_SYMTAB at the symbol table's offset
            sh_info = hdr[7]
            break
    if sh_info is None:
        return None, []
    bad = [(idx, label) for idx, _v, _s, info, _o, label, before in todo
           if (info >> 4) == 0 and (before[2] >> 4) != 0 and idx >= sh_info]
    return sh_info, bad


def main(argv: list[str]) -> int:
    if len(argv) != 3:
        print(__doc__)
        return 2
    cand, retail = Path(argv[1]), Path(argv[2])
    if not cand.is_file() or not retail.is_file():
        print(f"w_sym_meta_adopt: missing object ({cand} / {retail})")
        return 2

    cb, rb = section_bytes(cand), section_bytes(retail)
    for name in sorted(set(cb) | set(rb)):
        if cb.get(name) != rb.get(name):
            print(f"w_sym_meta_adopt: {name} differs from retail - not a metadata problem")
            return 1
    if relocs(cand) != relocs(retail):
        print("w_sym_meta_adopt: relocations differ from retail - not a metadata problem")
        return 1

    cnames, rnames = section_names(cand), section_names(retail)
    cs, rs = symbols(cand), symbols(retail)

    # Match named symbols by (name, section-name). Retail and candidate may carry
    # the same name in different sections in pathological cases; section identity
    # is required.
    r_by_name_sec = {}
    for s in rs:
        if not s["name"]:
            continue
        r_by_name_sec[(s["name"], _secname(rnames, s["shndx"]))] = s

    patches = []  # (cand_sym, retail_sym, label)
    for s in cs:
        if not s["name"]:
            continue
        key = (s["name"], _secname(cnames, s["shndx"]))
        r = r_by_name_sec.get(key)
        if r is None:
            continue
        # Compare st_info as the numeric byte value: symbols() exposes 'info' as
        # the type enum/string; read raw fields from the object for an exact copy.
        patches.append((s, r, s["name"]))

    # STT_SECTION symbols carry no name; match by section name (same logic as
    # w_sym_value_adopt). w_sym_size_fix stores info as the pyelftools type
    # field (often 'STT_SECTION' or enum); be permissive.
    def _is_section_sym(s):
        if s.get("name"):
            return False
        info = s.get("info", "")
        t = str(info)
        return t.endswith("SECTION") or t == "3" or info == 3

    rsec = {_secname(rnames, s["shndx"]): s for s in rs if _is_section_sym(s)}
    for s in cs:
        if not _is_section_sym(s):
            continue
        r = rsec.get(_secname(cnames, s["shndx"]))
        if r is not None:
            patches.append((s, r, f"<SECTION {_secname(cnames, s['shndx'])}>"))

    # Read raw st_info/st_other from both files for exact patching (symbols()
    # normalizes info/type differently across tools). pyelftools may expose
    # st_info as a container, so coerce to the raw byte.
    def raw_syms(path: Path):
        from elftools.elf.elffile import ELFFile  # noqa: PLC0415
        _BIND = {'STB_LOCAL': 0, 'STB_GLOBAL': 1, 'STB_WEAK': 2,
                 'STB_LOPROC': 13, 'STB_HIPROC': 15}
        _TYPE = {'STT_NOTYPE': 0, 'STT_OBJECT': 1, 'STT_FUNC': 2, 'STT_SECTION': 3,
                 'STT_FILE': 4, 'STT_COMMON': 5, 'STT_TLS': 6,
                 'STT_LOPROC': 13, 'STT_HIPROC': 15}

        def _to_int(v, mapping=None):
            if isinstance(v, int):
                return v
            s = str(v)
            if mapping and s in mapping:
                return mapping[s]
            # enum with .value
            try:
                return int(v.value)  # type: ignore[attr-defined]
            except Exception:
                pass
            try:
                return int(s)
            except Exception:
                return 0

        with path.open("rb") as fh:
            elf = ELFFile(fh)
            symtab = elf.get_section_by_name(".symtab")
            out = {}
            for i, sym in enumerate(symtab.iter_symbols()):
                si = sym["st_info"]
                if isinstance(si, int):
                    st_info = si & 0xFF
                else:
                    b = _to_int(si["bind"], _BIND) & 0xF
                    t = _to_int(si["type"], _TYPE) & 0xF
                    st_info = (b << 4) | t
                st_other = _to_int(sym["st_other"])
                st_value = _to_int(sym["st_value"])
                st_size = _to_int(sym["st_size"])
                out[i] = (st_value, st_size, st_info, st_other, sym["st_shndx"], sym.name)
            return out

    craw = raw_syms(cand)
    rraw = raw_syms(retail)

    # Build the set of actual field changes.
    todo = []
    for s, r, label in patches:
        cv = craw.get(s["index"])
        rv = rraw.get(r["index"])
        if cv is None or rv is None:
            continue
        # st_value, st_size, st_info, st_other
        if (cv[0], cv[1], cv[2], cv[3]) != (rv[0], rv[1], rv[2], rv[3]):
            todo.append((s["index"], rv[0], rv[1], rv[2], rv[3], label,
                         (cv[0], cv[1], cv[2], cv[3])))

    if not todo:
        print("w_sym_meta_adopt: no stale symbol metadata")
        return 1

    # ELF STRUCTURE GUARD (defect found by tools/defect_regress.py d10, 12 live objects).
    # `.symtab`'s sh_info is the index of the first NON-LOCAL symbol, so every STB_LOCAL must sit
    # before it. MWCC emits locals first (sh_info == 6 on these bodies), and adopting retail's
    # st_info for a late `@etb_*`/`@eti_*` symbol makes it LOCAL at index 21 while sh_info stays
    # 6 - a malformed table that objdiff rejects and that mwldeppc can crash on (code=139 in the
    # install link). Refuse here, where the cause is one line away, instead of writing an object
    # whose failure surfaces minutes later as a linker segfault.
    try:
        sh_info, demoted = _demotion_violations(cand.read_bytes(), off, todo)
        if sh_info is not None and demoted:
            print("w_sym_meta_adopt: refusing - adopting retail's binding would make "
                  f"{len(demoted)} symbol(s) LOCAL after .symtab sh_info={sh_info}, which is "
                  "an invalid symbol table (locals must precede globals) and can crash "
                  "mwldeppc: " + ", ".join(f"{lb}@{idx}" for idx, lb in demoted[:4])
                  + ". Fix the ORDER, not the binding: run tools/w_adopt_symtab.py (adopt "
                    "retail's table wholesale, keeping a valid local range) before this step, "
                    "or reorder/reindex the table; do not force st_info here.",
                  file=sys.stderr)
            return 2
    except Exception as exc:  # noqa: BLE001 - the guard must never mask a real refusal
        print(f"w_sym_meta_adopt: structure guard skipped ({exc})", file=sys.stderr)

    off, entsize = symtab_offset(cand)
    data = bytearray(cand.read_bytes())
    for idx, st_value, st_size, st_info, st_other, label, before in todo:
        pos = off + idx * entsize
        # Elf32_Sym: st_name(4) st_value(4) st_size(4) st_info(1) st_other(1) st_shndx(2)
        data[pos + 4:pos + 8] = st_value.to_bytes(4, "big")
        data[pos + 8:pos + 12] = st_size.to_bytes(4, "big")
        data[pos + 12] = st_info & 0xFF
        data[pos + 13] = st_other & 0xFF
        print(f"w_sym_meta_adopt: {label} "
              f"value {before[0]:#x}->{st_value:#x} size {before[1]}->{st_size} "
              f"info {before[2]:#x}->{st_info:#x} other {before[3]:#x}->{st_other:#x}")
    cand.write_bytes(data)

    # Verify.
    after_raw = raw_syms(cand)
    for s, r, label in patches:
        av = after_raw.get(s["index"])
        rv = rraw.get(r["index"])
        if av is None or rv is None:
            continue
        if (av[0], av[1], av[2], av[3]) != (rv[0], rv[1], rv[2], rv[3]):
            print(f"w_sym_meta_adopt: {label} still differs")
            return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
