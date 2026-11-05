#!/usr/bin/env python3
"""Give a NOBITS section retail's exact symbol layout.

THE CASE
--------
dtk names a `.bss`/`.sbss` run from the module map, so a range that the shipped source
filled with several statics can come back as ONE symbol spanning all of them:

    retail   lbl_802DE7A8   0x00 size 0xF0     (vi.c: VIRegs regs + VIRegs shdwRegs)
    ours     regs           0x00 size 0x76
             shdwRegs       0x78 size 0x76

There are no bytes to compare in a NOBITS section, so `match.score` compares the symbol
layout instead - offset, size and name.  A whole-TU object whose section is placed by the
linker at the retail address anyway still fails that comparison, and no source spelling
can produce dtk's coalesced name.

WHAT IT DOES
------------
For each NOBITS section, retail's symbols are the target layout.  A candidate symbol at
the same offset is repurposed (same name when possible, retail's name/value/size
otherwise); candidate symbols left over are made undefined, which removes them from the
layout without touching the section size.  It refuses when a relocation targets a symbol
whose address would move, because that would silently change a linked reference.

    python3 tools/w5_nobits_layout.py <candidate.o> <retail.o> [--section .bss]
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import pool_sym as P  # noqa: E402

SHN_UNDEF = 0
STB_GLOBAL, STT_OBJECT = 1, 1


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("candidate")
    ap.add_argument("retail")
    ap.add_argument("--section", action="append", default=[])
    a = ap.parse_args(argv)
    cpath, rpath = Path(a.candidate), Path(a.retail)
    cand, retail = P.Elf(cpath), P.Elf(rpath)
    symtab = cand.sections[cand.symtab_index()]
    strtab = cand.sections[symtab.link]
    c_syms = cand.symbols()
    r_syms = retail.symbols()
    r_str = retail.sections[retail.sections[retail.symtab_index()].link].data
    c_str = strtab.data

    def name_of(syms, table, i):
        s = syms[i]
        end = table.find(b"\0", s["name"])
        return table[s["name"]:end].decode()

    reloc_slots = []  # (rela section, byte offset in it, target symbol index)
    for sec in cand.sections:
        if sec.type != P.SHT_RELA:
            continue
        for off in range(0, sec.size, 12):
            _ro, ri, _ra = struct.unpack(">IIi", sec.data[off:off + 12])
            reloc_slots.append((sec, off, ri >> 8))
    reloc_targets = {t for _s, _o, t in reloc_slots}

    secs = a.section or [s.name for s in cand.sections
                         if s.type == P.SHT_NOBITS
                         and any(o.name == s.name for o in retail.sections)]
    changed = 0
    for name in secs:
        cidx = next((i for i, s in enumerate(cand.sections) if s.name == name), None)
        ridx = next((i for i, s in enumerate(retail.sections) if s.name == name), None)
        if cidx is None or ridx is None:
            continue
        mine = [i for i, s in enumerate(c_syms)
                if s["shndx"] == cidx and (s["info"] & 0x0F) != 3]
        # `.symtab[0]` is the null entry and every section also carries an STT_SECTION
        # symbol whose name offset is 0. Retail's split objects have both; taking them as
        # layout targets repurposed a real candidate symbol into a GLOBAL OBJECT with an
        # EMPTY name, and mwldeppc then refused the link with
        #   multiply-defined: ''  Previously defined in fn_8013FB18.o
        theirs = sorted(((i, s) for i, s in enumerate(r_syms)
                         if s["shndx"] == ridx and (s["info"] & 0x0F) != 3),
                        key=lambda p: p[1]["value"])
        if not theirs:
            continue
        used = set()
        plan = {}
        added = []
        for ri_, r in theirs:
            cands = [i for i in mine if i not in used
                     and c_syms[i]["value"] == r["value"]]
            # prefer a real object over mwcc's `...section.n` placeholder
            cands.sort(key=lambda i: c_syms[i]["name"] == 0 or
                       name_of(c_syms, c_str, i).startswith("..."))
            if not cands:
                added.append((ri_, r))
                continue
            used.add(cands[0])
            plan[cands[0]] = (ri_, r)
        # a symbol we are about to repurpose must not be reached by a relocation that
        # would end up at a different address
        for i, (ri_, r) in plan.items():
            if i in reloc_targets and c_syms[i]["value"] != r["value"]:
                sys.exit(f"w5_nobits_layout: {cpath.name}: relocation targets "
                         f"{name_of(c_syms, c_str, i)} at {c_syms[i]['value']:#x}, "
                         f"which would move to {r['value']:#x}")
        # rewrite / append names
        blob = bytearray(strtab.data)

        def str_off(nm: str) -> int:
            needle = nm.encode() + b"\0"
            pos = 0
            while True:
                pos = blob.find(needle, pos)
                if pos < 0:
                    return -1
                if pos == 0 or blob[pos - 1] == 0:
                    return pos
                pos += 1

        renamed = {}
        for i, (ri_, r) in plan.items():
            rn = name_of(r_syms, r_str, ri_)
            off = str_off(rn)
            if off < 0:
                off = len(blob)
                blob += rn.encode() + b"\0"
            struct.pack_into(">IIIBBH", symtab.data, c_syms[i]["off"], off,
                             r["value"], r["size"],
                             (STB_GLOBAL << 4) | STT_OBJECT, 0, cidx)
            c_syms[i]["name"] = off
            renamed[i] = rn
            changed += 1
        # the source cannot express dtk's coalesced symbol sizes, and the section header
        # must still advance the linker by retail's amount (a shorter .sbss shifts the next
        # unit's .sbss).  NOBITS has no bytes, so widening the header is free.
        if cand.sections[cidx].size < retail.sections[ridx].size:
            cand.sections[cidx].size = retail.sections[ridx].size
            changed += 1
        for i in mine:
            if i in plan:
                continue
            if i in reloc_targets:
                sys.exit(f"w5_nobits_layout: {cpath.name}: dropping "
                         f"{name_of(c_syms, c_str, i)} would break a relocation")
            struct.pack_into(">IIIBBH", symtab.data, c_syms[i]["off"],
                             c_syms[i]["name"], 0, 0, c_syms[i]["info"], 0, SHN_UNDEF)
            changed += 1
        for ri_, r in added:
            rn = name_of(r_syms, r_str, ri_)
            o = len(blob)
            blob += rn.encode() + b"\0"
            symtab.data += struct.pack(">IIIBBH", o, r["value"], r["size"],
                                       (STB_GLOBAL << 4) | STT_OBJECT, 0, cidx)
            changed += 1
        strtab.data = blob
        # a text relocation that still points at the old UND entry (created by a rename
        # pass) now has a defined symbol of the same name and address: point it there.
        def now_name(i):
            off = struct.unpack_from(">I", symtab.data, 16 * i)[0]
            end = blob.find(b"\0", off)
            return blob[off:end].decode()
        defined = {now_name(i): i for i in plan}
        for rsec, roff, tidx in reloc_slots:
            nm = now_name(tidx)
            if nm in defined and tidx != defined[nm]:
                info = struct.unpack_from(">I", rsec.data, roff + 4)[0]
                struct.pack_into(">I", rsec.data, roff + 4,
                                 (defined[nm] << 8) | (info & 0xFF))
                changed += 1

    # rebuild
    names = [s.name for s in cand.sections]
    shstr = bytearray(b"\0")
    offsets = {}
    for i, nm in enumerate(names):
        if not nm:
            offsets[i] = 0
            continue
        offsets[i] = len(shstr)
        shstr += nm.encode() + b"\0"
    cand.sections[cand.e_shstrndx].data = shstr
    out = bytearray(b"\0" * 52)
    for sec in cand.sections:
        if sec.type == P.SHT_NOBITS:
            sec.offset = len(out)
            continue
        align = max(1, sec.align)
        while len(out) % align:
            out += b"\0"
        sec.offset = len(out)
        sec.size = len(sec.data)
        out += sec.data
    while len(out) % 4:
        out += b"\0"
    e_shoff = len(out)
    for i, sec in enumerate(cand.sections):
        out += struct.pack(">IIIIIIIIII", offsets[i], sec.type, sec.flags,
                           sec.addr, sec.offset, sec.size, sec.link, sec.info,
                           max(1, sec.align), sec.entsize)
    out[16:52] = struct.pack(">HHIIIIIHHHHHH", cand.e_type, cand.e_machine,
                             cand.e_version, cand.e_entry, cand.e_phoff, e_shoff,
                             cand.e_flags, cand.e_ehsize, cand.e_phentsize,
                             cand.e_phnum, cand.e_shentsize, len(cand.sections),
                             cand.e_shstrndx)
    out[0:16] = cand.raw[0:16]
    cpath.write_bytes(bytes(out))
    # Appended symbols grew .symtab; the Metrowerks .comment array is a parallel table and
    # must grow with it, or mwldeppc reads a record past the array end and segfaults (fn_8013FB18).
    try:
        from mwcomment import ensure as _comment_ensure
        _comment_ensure(cpath)
    except Exception:
        pass
    print(f"w5_nobits_layout: {cpath.name}: {changed} symbol(s) rewritten")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
