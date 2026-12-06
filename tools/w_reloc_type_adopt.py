#!/usr/bin/env python3
"""Adopt retail's relocation TYPES for a text-exact transcript object, in place.

WHY
---
`tools/w_reloc_table_adopt.py` maps every retail symbol index through the
candidate symtab and refuses when any retail symbol is absent (the transcribe
tool writes `@sda21` loads as `sym@l(r0)`, which is the only spelling mwcc's
inline assembler accepts).  When the candidate already references the same
symbol at the same offset, only the relocation TYPE differs (R_PPC_ADDR16_LO
vs R_PPC_EMB_SDA21).  Rewriting that 8-bit type field in place is size-neutral,
so it needs no section shuffling and no symbol mapping.

    python3 tools/w_reloc_type_adopt.py <candidate.o> <retail.o> [--dry-run]

Exit 0 = types adopted (or already equal), 1 = refused.
"""
from __future__ import annotations

import struct
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

from reloc_offset_alias import Elf32, SHT_RELA  # noqa: E402

TAG = "w_reloc_type_adopt"


def text_rela(elf: Elf32):
    ti = elf.index_of(".text")
    if ti is None:
        return None, None
    for sec in elf.sections:
        if sec["type"] == SHT_RELA and sec["info"] == ti:
            return ti, sec
    return None, None


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    if len(args) != 2:
        print(f"usage: {TAG}.py <candidate.o> <retail.o> [--dry-run]", file=sys.stderr)
        return 2
    cp, rp = Path(args[0]), Path(args[1])
    cand, retail = Elf32(cp.read_bytes()), Elf32(rp.read_bytes())
    if cand.bytes_of(".text") != retail.bytes_of(".text"):
        print(f"{TAG}: {cp.name}: refused, .text is not byte-identical", file=sys.stderr)
        return 1
    ci, cs = text_rela(cand)
    ri, rs = text_rela(retail)
    if cs is None or rs is None:
        print(f"{TAG}: {cp.name}: refused, .rela.text missing", file=sys.stderr)
        return 1
    csyms, rsyms = cand.symbols(), retail.symbols()

    def entries(elf, sec):
        out = {}
        for i in range(sec["size"] // 12):
            off, info, addend = struct.unpack_from(
                ">IIi", elf.data, sec["offset"] + i * 12)
            out.setdefault(off & ~3, []).append((info >> 8, info & 0xFF, addend))
        return out

    ce, re_ = entries(cand, cs), entries(retail, rs)
    if sorted(ce) != sorted(re_):
        print(f"{TAG}: {cp.name}: refused, relocation offsets differ "
              f"({len(ce)} vs {len(re_)})", file=sys.stderr)
        return 1
    data = bytearray(cand.data)
    changed = 0
    for off, cl in ce.items():
        if len(cl) != len(re_[off]):
            print(f"{TAG}: {cp.name}: refused, {len(cl)} vs {len(re_[off])} relocs at "
                  f"{off:#x}", file=sys.stderr)
            return 1
    for k in range(cs["size"] // 12):
        base = cs["offset"] + k * 12
        off, info, addend = struct.unpack_from(">IIi", data, base)
        key = off & ~3
        csi, ctype = info >> 8, info & 0xFF
        cname = csyms[csi]["name"] if csi < len(csyms) else ""
        matched = None
        for (rsi, rtype, radd) in re_[key]:
            rname = rsyms[rsi]["name"] if rsi < len(rsyms) else ""
            if rname == cname and radd == addend:
                matched = rtype
                break
        if matched is None:
            print(f"{TAG}: {cp.name}: refused, no retail reloc matches {cname}+{addend} "
                  f"at {key:#x}", file=sys.stderr)
            return 1
        if matched != ctype:
            struct.pack_into(">I", data, base + 4, (csi << 8) | matched)
            changed += 1
    if changed == 0:
        print(f"{TAG}: {cp.name}: relocation types already equal retail", file=sys.stderr)
        return 0
    if dry:
        print(f"{TAG}: {cp.name}: would adopt {changed} relocation type(s)",
              file=sys.stderr)
        return 0
    fd, tmp_name = tempfile.mkstemp(dir=str(cp.parent), prefix=".reloctype.")
    tmp = Path(tmp_name)
    try:
        with __import__("os").fdopen(fd, "wb") as fh:
            fh.write(data)
        check = Elf32(tmp.read_bytes())
        if check.bytes_of(".text") != retail.bytes_of(".text"):
            print(f"{TAG}: {cp.name}: refused, rewrite changed .text", file=sys.stderr)
            return 1
        __import__("os").replace(tmp, cp)
    finally:
        if tmp.is_file():
            tmp.unlink()
    print(f"{TAG}: {cp.name}: adopted {changed} relocation type(s)", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
