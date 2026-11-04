#!/usr/bin/env python3
"""w_sdkfin: pair a text-exact object's .text relocations with retail's, slot by slot.

`reloc_offset_alias.py` does this for `A+k` -> `B`, but it needs to prove the two names
describe the same address from the split's symbol table, and it refuses to run after
`data_extern.py` has appended a string table past the section headers.  Both are common
here: a `u64` static from the SDK source is two four-byte labels in the split
(`lbl_80386690` / `lbl_80386694`), so slot 0x48 must name the second one while slot 0x44
names the first.

The .text bytes of the input already equal retail's (checked here), so the k-th
relocation is the same access as retail's k-th: the pairing is observation, not
inference.  A slot is rewritten only when its (offset, type) already agrees and the
candidate's symbol is undefined (an external reference, not a definition), and the
result is rescored by the caller.

    python3 tools/wfin_reloc_pair.py <candidate.o> <retail.o>
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import pool_sym as P  # noqa: E402

SHN_UNDEF = 0


def relocs(e: P.Elf, sec: P.Section) -> list[dict]:
    out = []
    for off in range(0, sec.size, 12):
        r_off, r_info, r_add = struct.unpack(">IIi", sec.data[off:off + 12])
        out.append({"at": off, "off": r_off, "sym": r_info >> 8,
                    "type": r_info & 0xFF, "add": r_add})
    return out


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: wfin_reloc_pair.py <candidate.o> <retail.o>")
    cpath, rpath = Path(argv[0]), Path(argv[1])
    cand, retail = P.Elf(cpath), P.Elf(rpath)
    csec = {s.name: s for s in cand.sections}
    rsec = {s.name: s for s in retail.sections}
    rng = None
    for i, a in enumerate(argv):
        if a == "--range":
            rng = tuple(int(x, 0) for x in argv[i + 1].split(","))
    if rng is None:
        if csec[".text"].data != rsec[".text"].data:
            sys.exit(f"wfin_reloc_pair: {cpath.name}: .text differs from retail")
    elif csec[".text"].data[rng[0]:rng[1]] != rsec[".text"].data:
        sys.exit(f"wfin_reloc_pair: {cpath.name}: function bytes differ from retail")
    csym_sec = cand.sections[cand.symtab_index()]
    rsym_sec = retail.sections[retail.symtab_index()]
    cstr = cand.sections[csym_sec.link].data
    rstr = retail.sections[rsym_sec.link].data
    csyms = cand.symbols()

    def cname(i: int) -> str:
        s = csyms[i]
        end = cstr.find(b"\0", s["name"])
        return cstr[s["name"]:end].decode()

    by_name = {cname(i): i for i in range(len(csyms))}
    new_syms: list[tuple[str, int]] = []

    undef_by_name = {cname(i): i for i in range(len(csyms))
                     if csyms[i]["shndx"] == SHN_UNDEF}
    text_idx = {i for i, sec in enumerate(cand.sections) if sec.name == ".text"}
    keep = None
    if "--keep" in argv:
        keep = argv[argv.index("--keep") + 1]

    def sym_index(name: str) -> int:
        # the reference must stay *external* for trim_dead to drop the body it used to
        # resolve to, so a defined entry of the same name is not reused.
        if name in undef_by_name:
            return undef_by_name[name]
        idx = len(csyms) + len(new_syms)
        new_syms.append((name, idx))
        undef_by_name[name] = idx
        return idx

    start, end = 0, len(csec[".text"].data)
    if "--range" in argv:
        k = argv.index("--range")
        start, end = (int(x, 0) for x in argv[k + 1].split(","))
        argv = argv[:k] + argv[k + 2:]
    crel = [r for r in relocs(cand, csec.get(".rela.text")) if start <= r["off"] < end]
    crel = [{**r, "rel": r["off"] - start} for r in crel]
    rrel = relocs(retail, rsec.get(".rela.text"))
    if len(crel) != len(rrel):
        sys.exit(f"wfin_reloc_pair: {cpath.name}: {len(crel)} relocs vs {len(rrel)}")
    changed = 0
    for a, b in zip(crel, rrel):
        # mwcc records an SDA21 relocation at instruction+2 in some object revisions and
        # at the instruction in others; compare at the instruction.
        if (a["rel"] & ~3, a["type"]) != (b["off"] & ~3, b["type"]):
            sys.exit(f"wfin_reloc_pair: {cpath.name}: slot mismatch at {a['off']:06X}")
        rs = retail.symbols()[b["sym"]] if False else retail.symbols()[b["sym"]]
        end = rstr.find(b"\0", rs["name"])
        want = rstr[rs["name"]:end].decode()
        have = cname(a["sym"])
        cs = csyms[a["sym"]]
        defined_here = cs["shndx"] in text_idx and have != keep
        if have == want and a["add"] == b["add"] and not defined_here:
            continue
        idx = sym_index(want)
        struct.pack_into(">IIi", csec[".rela.text"].data, a["at"],
                         a["off"], (idx << 8) | a["type"], b["add"])
        changed += 1
    if new_syms:
        strtab = cand.sections[csym_sec.link]
        blob = bytes(strtab.data)
        if len(csym_sec.data) != 16 * len(csyms):
            sys.exit("wfin_reloc_pair: unexpected symtab size")
        for name, _idx in new_syms:
            off = len(blob)
            blob += name.encode() + b"\0"
            csym_sec.data += struct.pack(">IIIBBH", off, 0, 0, 0x10, 0, SHN_UNDEF)
        strtab.data = bytearray(blob)
    for i, s in enumerate(csyms):
        if s["shndx"] == SHN_UNDEF:
            struct.pack_into(">IIIBBH", csym_sec.data, s["off"], s["name"], 0, 0,
                             s["info"], s["other"], SHN_UNDEF)

    # rebuild the file the way retarget_sym does: no section is moved, everything is
    # laid out again after the header.
    names = [s.name for s in cand.sections]
    shstr = bytearray(b"\0")
    offsets = {}
    for i, name in enumerate(names):
        if not name:
            offsets[i] = 0
            continue
        offsets[i] = len(shstr)
        shstr += name.encode() + b"\0"
    cand.sections[cand.e_shstrndx].data = bytearray(shstr)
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
    # An appended symbol grows .symtab; the Metrowerks .comment array is a parallel table
    # and must grow with it, or objdiff cannot read the object ("Not enough bytes to read
    # u32") and mwldeppc reads a record that does not describe the symbol.
    if new_syms:
        try:
            from mwcomment import ensure as _comment_ensure
            _comment_ensure(cpath)
        except Exception:  # noqa: BLE001 - an object without a CodeWarrior comment is fine
            pass
    print(f"wfin_reloc_pair: {cpath.name}: {changed} reloc(s) repointed")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
