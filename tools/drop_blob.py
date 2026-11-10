#!/usr/bin/env python3
"""Remove one data symbol's storage from an object section, rebasing what follows.

`tools/trim_dead.py` does this for `.text`: a whole-TU carve keeps the bodies of functions
retail put in other units, so the bodies are cut out and the following bytes re-based.  A
whole-TU carve has the same problem one section over: mwcc emits a jump table or a pool
constant for a function that was just trimmed out, and that table sits *between* tables the
retail unit really owns (`fn_80159928` carries three jump tables of 0xf4/0xf4/0x3c; the
object had four, the extra 0xf4 wedged in the middle).  Extern'ing a whole section is not
an answer there - the unit is supposed to own the rest - and no existing tool drops a named
blob out of the middle of an allocated section while keeping the section.

The rewrite keeps the file layout valid the same way trim_dead does: new section bytes are
appended at the end of the file and the section header is re-pointed, symbols after the drop
are shifted, relocations inside the drop are removed and the rest are shifted.

    python3 .../drop_sym.py <obj> <section> <symbol>
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

SHT_SYMTAB = 2
SHT_RELA = 4
STB_LOCAL = 0
STT_NOTYPE = 0
SHN_UNDEF = 0
STB_GLOBAL = 1


class Elf:
    def __init__(self, data: bytes) -> None:
        self.d = bytearray(data)
        if self.d[:4] != b"\x7fELF" or self.d[4] != 1 or self.d[5] != 2:
            raise SystemExit("not a big-endian 32-bit ELF object")
        (self.shoff,) = struct.unpack_from(">I", self.d, 0x20)
        self.shentsize, self.shnum, self.shstrndx = struct.unpack_from(">HHH", self.d, 0x2E)

    def sh(self, i: int) -> dict:
        base = self.shoff + i * self.shentsize
        f = struct.unpack_from(">IIIIIIIIII", self.d, base)
        keys = ("name", "type", "flags", "addr", "off", "size", "link", "info",
                "align", "entsize")
        out = dict(zip(keys, f))
        out.update({"i": i, "base": base})
        return out

    def sections(self) -> list[dict]:
        return [self.sh(i) for i in range(self.shnum)]

    def cstr(self, off: int) -> str:
        end = self.d.index(b"\x00", off)
        return self.d[off:end].decode("latin-1")

    def name_of(self, sh: dict) -> str:
        return self.cstr(self.sh(self.shstrndx)["off"] + sh["name"])

    def symbols(self) -> list[dict]:
        symtab = next(s for s in self.sections() if s["type"] == SHT_SYMTAB)
        strtab = self.sh(symtab["link"])
        out = []
        for i in range(symtab["size"] // symtab["entsize"]):
            base = symtab["off"] + i * symtab["entsize"]
            name, value, size, info, other, shndx = struct.unpack_from(">IIIBBH", self.d, base)
            out.append({"i": i, "base": base, "name_off": name, "value": value,
                        "size": size, "info": info, "other": other, "shndx": shndx,
                        "name": self.cstr(strtab["off"] + name) if name else ""})
        return out


def drop(data: bytes, sec: dict, start: int, size: int) -> bytes:
    """The section's bytes with [start, start+size) removed."""
    return data[:start] + data[start + size:]


def _fresh_strtab(elf: "Elf", newnames: list[str]) -> dict[str, int]:
    """Append the given names to the object's string table, returning name -> offset."""
    symtab = next(s for s in elf.sections() if s["type"] == SHT_SYMTAB)
    strtab = elf.sh(symtab["link"])
    blob = bytes(elf.d[strtab["off"]:strtab["off"] + strtab["size"]])
    offsets = {}
    for name in newnames:
        offsets[name] = len(blob)
        blob += name.encode() + b"\x00"
    off = len(elf.d)
    elf.d += blob
    struct.pack_into(">I", elf.d, strtab["base"] + 16, off)
    struct.pack_into(">I", elf.d, strtab["base"] + 20, len(blob))
    return offsets


def drop_range(path: Path, sname: str, start: int, end: int) -> int:
    """Remove [start, end) from one section and re-base everything after it."""
    elf = Elf(path.read_bytes())
    secs = {elf.name_of(s): s for s in elf.sections()}
    sec = secs.get(sname)
    if sec is None or not (0 <= start < end <= sec["size"]):
        print(f"{path.name}: bad range {start}..{end} for {sname}", file=sys.stderr)
        return 2
    n = end - start
    # A dropped symbol that something still references must stay a GLOBAL undefined reference:
    # turning it into LOCAL/UND makes it unresolvable from the unit that defines it, and the link
    # then fails with `undefined: 'jumptable_802959D4'` after the object passed every
    # section/reloc/symtab gate (defect #395: the post renamed a private blob onto a name another
    # unit owns and then dropped it).
    referenced: set[int] = set()
    for s in elf.sections():
        if s["type"] != SHT_RELA:
            continue
        for k in range(s["size"] // (s["entsize"] or 12)):
            info = struct.unpack_from(">I", elf.d, s["off"] + k * (s["entsize"] or 12) + 4)[0]
            referenced.add(info >> 8)
    for idx, s in enumerate(elf.symbols()):
        if s["shndx"] != sec["i"]:
            continue
        if start <= s["value"] < end:
            bind = STB_GLOBAL if idx in referenced else STB_LOCAL
            struct.pack_into(">IIIBBH", elf.d, s["base"], s["name_off"], start, 0,
                             (bind << 4) | STT_NOTYPE, 0, SHN_UNDEF)
        elif s["value"] >= end:
            struct.pack_into(">I", elf.d, s["base"] + 4, s["value"] - n)
    rela = next((s for s in elf.sections()
                 if s["type"] == SHT_RELA and s["info"] == sec["i"]), None)
    if rela is not None:
        buf = bytearray()
        for k in range(rela["size"] // rela["entsize"]):
            base = rela["off"] + k * rela["entsize"]
            off, info, addend = struct.unpack_from(">III", elf.d, base)
            if start <= off < end:
                continue
            if off >= end:
                off -= n
            buf += struct.pack(">III", off, info, addend)
        ro = len(elf.d)
        elf.d += bytes(buf)
        struct.pack_into(">I", elf.d, rela["base"] + 16, ro)
        struct.pack_into(">I", elf.d, rela["base"] + 20, len(buf))
    body = bytes(elf.d[sec["off"]:sec["off"] + start]) + \
        bytes(elf.d[sec["off"] + end:sec["off"] + sec["size"]])
    no = len(elf.d)
    elf.d += body
    struct.pack_into(">I", elf.d, sec["base"] + 16, no)
    struct.pack_into(">I", elf.d, sec["base"] + 20, len(body))
    path.write_bytes(bytes(elf.d))
    print(f"{path.name}: dropped {n}B from {sname}[{start}:{end}]")
    return 0


def main(argv: list[str]) -> int:
    if len(argv) >= 5 and argv[1] == "--range":
        return drop_range(Path(argv[0]), argv[2], int(argv[3], 0), int(argv[4], 0))
    if len(argv) >= 4 and argv[1] == "--pair":
        # `drop_blob.py <obj> --pair <retail.o> <section>`: take retail's symbol name and
        # addend for every relocation in one section, but only after proving the target
        # *addresses* already agree slot by slot. The name is not the content: mwcc writes
        # `_GXGetTexTileShift + 0x20` where the split writes `fn_80159928 + 0x28`, both
        # naming the same byte. Adopting retail's spelling is observation; without it the
        # jump table resolves against a helper that trim_dead removed, so the link would
        # carry a table of dangling pointers even though the object scores 100 %.
        path, rpath, sname = Path(argv[0]), Path(argv[2]), argv[3]
        cand, retail = Elf(path.read_bytes()), Elf(rpath.read_bytes())
        csecs = {cand.name_of(s): s for s in cand.sections()}
        rsecs = {retail.name_of(s): s for s in retail.sections()}
        csec = csecs.get(f".rela{sname}")
        rsec = rsecs.get(f".rela{sname}")
        if csec is None or rsec is None:
            print(f"{path.name}: no .rela{sname} on one side", file=sys.stderr)
            return 2
        csyms, rsyms = cand.symbols(), retail.symbols()
        cstr_tab = cand.sh(next(s for s in cand.sections() if s["type"] == SHT_SYMTAB)["link"])
        rstr_tab = retail.sh(next(s for s in retail.sections() if s["type"] == SHT_SYMTAB)["link"])

        def cname(i):
            return cand.cstr(cstr_tab["off"] + csyms[i]["name_off"]) if csyms[i]["name_off"] else ""

        def rname(i):
            return retail.cstr(rstr_tab["off"] + rsyms[i]["name_off"]) if rsyms[i]["name_off"] else ""

        by_name = {cname(i): i for i in range(len(csyms)) if cname(i)}
        n = csec["size"] // csec["entsize"]
        if n != rsec["size"] // rsec["entsize"]:
            print(f"{path.name}: {n} relocs vs retail {rsec['size'] // rsec['entsize']}",
                  file=sys.stderr)
            return 2
        plans = []
        new: list[str] = []
        for k in range(n):
            co, r_off, c_add = struct.unpack_from(">III", cand.d, csec["off"] + k * 12)
            ro, r_info, r_add = struct.unpack_from(">III", retail.d, rsec["off"] + k * 12)
            ctype, rtype = struct.unpack_from(">III", cand.d, csec["off"] + k * 12)[1] & 0xFF, r_info & 0xFF
            want = rname(r_info >> 8)
            have = cname(struct.unpack_from(">III", cand.d, csec["off"] + k * 12)[1] >> 8)
            if (co & ~3) != (ro & ~3) or ctype != rtype:
                print(f"{path.name}: slot {k} differs at offset {co:06X}", file=sys.stderr)
                return 2
            if (csyms[struct.unpack_from(">III", cand.d, csec["off"] + k * 12)[1] >> 8]["value"] + c_add
                    != rsyms[r_info >> 8]["value"] + r_add):
                print(f"{path.name}: slot {k} names a different address", file=sys.stderr)
                return 2
            if want not in by_name:
                # The target is a symbol this object does not define (a function retail split
                # into its own unit): add it as an undefined global, which is exactly what the
                # linker needs to resolve the reference from whichever unit owns it.
                new.append(want)
                by_name[want] = len(csyms) + len(new) - 1
            plans.append((csec["off"] + k * 12, co, (by_name[want] << 8) | ctype, r_add,
                          have, want))
        changed = sum(1 for p in plans if p[4] != p[5])
        if new:
            symtab = next(s for s in cand.sections() if s["type"] == SHT_SYMTAB)
            strtab = cand.sh(symtab["link"])
            blob = bytes(cand.d[strtab["off"]:strtab["off"] + strtab["size"]])
            for name in new:
                off = len(blob)
                blob += name.encode() + b"\x00"
                cand.d += struct.pack(">IIIBBH", off, 0, 0, 0x10, 0, SHN_UNDEF)
            so = len(cand.d)
            cand.d += blob
            struct.pack_into(">I", cand.d, strtab["base"] + 16, so)
            struct.pack_into(">I", cand.d, strtab["base"] + 20, len(blob))
            struct.pack_into(">I", cand.d, symtab["base"] + 20,
                             symtab["size"] + 16 * len(new))
        for off, co, info, add, _h, _w in plans:
            struct.pack_into(">III", cand.d, off, co, info, add)
        path.write_bytes(bytes(cand.d))
        print(f"{path.name}: {changed} name(s) adopted from retail in {sname}")
        return 0
    if len(argv) >= 2 and argv[1] in ("--rename", "--hide"):
        # In-place symbol table edits. objcopy rewrites the whole object and drops the
        # `.bss` SECTION symbol, which is exactly the entry retail's NOBITS layout carries;
        # these only touch the symbol record.
        path = Path(argv[0])
        ops = argv[1:]
        elf = Elf(path.read_bytes())
        syms = elf.symbols()
        by = {s["name"]: s for s in syms if s["name"]}
        renames = []
        i = 0
        plain = []
        while i < len(ops):
            if ops[i] == "--rename":
                old, _, new = ops[i + 1].partition("=")
                renames.append((old, new))
                i += 2
            elif ops[i] == "--hide":
                plain.append(ops[i + 1])
                i += 2
            else:
                i += 1
        offsets = _fresh_strtab(elf, [n for _o, n in renames])
        done = []
        for old, new in renames:
            s = by.get(old)
            if s is None:
                continue
            struct.pack_into(">I", elf.d, s["base"], offsets[new])
            done.append(f"{old}->{new}")
        for name in plain:
            s = by.get(name)
            if s is None:
                continue
            struct.pack_into(">IIIBBH", elf.d, s["base"], 0, 0, 0,
                             (STB_LOCAL << 4) | STT_NOTYPE, 0, SHN_UNDEF)
            done.append(f"hide {name}")
        path.write_bytes(bytes(elf.d))
        print(f"{path.name}: {', '.join(done) or 'nothing to do'}")
        return 0
    if len(argv) >= 4 and argv[1] == "--tail":
        # `drop_sym.py <obj> --tail <section> <bytes>`: the section is retail's plus a run of
        # pool constants/alignment at its end that belong to a function that was trimmed.
        # Nothing else references them, so cutting the tail is exact.
        path, sname, nbytes = Path(argv[0]), argv[2], int(argv[3], 0)
        elf = Elf(path.read_bytes())
        secs = {elf.name_of(s): s for s in elf.sections()}
        sec = secs.get(sname)
        if sec is None:
            print(f"{path.name}: no section {sname}", file=sys.stderr)
            return 2
        keep = sec["size"] - nbytes
        if keep < 0:
            print(f"{path.name}: {sname} is only {sec['size']}B", file=sys.stderr)
            return 2
        rela = next((s for s in elf.sections()
                     if s["type"] == SHT_RELA and s["info"] == sec["i"]), None)
        if rela is not None:
            buf = bytearray()
            for k in range(rela["size"] // rela["entsize"]):
                base = rela["off"] + k * rela["entsize"]
                off, info, addend = struct.unpack_from(">III", elf.d, base)
                if off >= keep:
                    continue
                buf += struct.pack(">III", off, info, addend)
            rel_off = len(elf.d)
            elf.d += bytes(buf)
            struct.pack_into(">I", elf.d, rela["base"] + 16, rel_off)
            struct.pack_into(">I", elf.d, rela["base"] + 20, len(buf))
        for s in elf.symbols():
            if s["shndx"] == sec["i"] and s["value"] >= keep:
                struct.pack_into(">IIIBBH", elf.d, s["base"], s["name_off"], keep, 0,
                                 (STB_LOCAL << 4) | STT_NOTYPE, 0, SHN_UNDEF)
        body = bytes(elf.d[sec["off"]:sec["off"] + keep])
        new_off = len(elf.d)
        elf.d += body
        struct.pack_into(">I", elf.d, sec["base"] + 16, new_off)
        struct.pack_into(">I", elf.d, sec["base"] + 20, len(body))
        path.write_bytes(bytes(elf.d))
        print(f"{path.name}: {sname} truncated to {keep}B")
        return 0
    if len(argv) < 3:
        print(__doc__)
        return 2
    path, sname, symname = Path(argv[0]), argv[1], argv[2]
    elf = Elf(path.read_bytes())
    secs = {elf.name_of(s): s for s in elf.sections()}
    sec = secs.get(sname)
    if sec is None:
        print(f"{path.name}: no section {sname}", file=sys.stderr)
        return 2
    syms = elf.symbols()
    target = next((s for s in syms if s["name"] == symname and s["shndx"] == sec["i"]), None)
    if target is None:
        print(f"{path.name}: {symname} is not defined in {sname}", file=sys.stderr)
        return 2
    start, size = target["value"], target["size"]
    if not size:
        print(f"{path.name}: {symname} has no size", file=sys.stderr)
        return 2
    # Shift every symbol after the drop, blank the dropped one.
    for s in syms:
        if s["shndx"] != sec["i"] or s is target:
            continue
        if s["value"] >= start + size:
            struct.pack_into(">I", elf.d, s["base"] + 4, s["value"] - size)
    # Keep the dropped symbol's reference resolvable: if anything still refers to it, it must be
    # a GLOBAL undefined reference, not LOCAL/UND. A LOCAL/UND symbol cannot be resolved from the
    # unit that defines it, and the link fails with `undefined: '<name>'` even though every
    # section/reloc/symtab gate passed (defect #395).
    _refs: set[int] = set()
    for _s in elf.sections():
        if _s["type"] != SHT_RELA:
            continue
        for _k in range(_s["size"] // (_s["entsize"] or 12)):
            _info = struct.unpack_from(">I", elf.d, _s["off"] + _k * (_s["entsize"] or 12)
                                       + 4)[0]
            _refs.add(_info >> 8)
    _bind = STB_GLOBAL if target["i"] in _refs else STB_LOCAL
    struct.pack_into(">IIIBBH", elf.d, target["base"], target["name_off"], start, 0,
                     (_bind << 4) | STT_NOTYPE, 0, SHN_UNDEF)
    # Relocations: drop the ones inside the blob, shift the ones after it.
    rela = next((s for s in elf.sections() if s["type"] == SHT_RELA and s["info"] == sec["i"]),
                None)
    if rela is not None:
        buf = bytearray()
        dropped = 0
        entries = rela["size"] // rela["entsize"]
        for k in range(entries):
            base = rela["off"] + k * rela["entsize"]
            off, info, addend = struct.unpack_from(">III", elf.d, base)
            if start <= off < start + size:
                dropped += 1
                continue
            if off >= start + size:
                off -= size
            buf += struct.pack(">III", off, info, addend)
        rel_off = len(elf.d)
        elf.d += bytes(buf)
        struct.pack_into(">I", elf.d, rela["base"] + 16, rel_off)
        struct.pack_into(">I", elf.d, rela["base"] + 20, len(buf))
    body = elf.d[sec["off"]:sec["off"] + sec["size"]]
    new = drop(bytes(body), sec, start, size)
    new_off = len(elf.d)
    elf.d += new
    struct.pack_into(">I", elf.d, sec["base"] + 16, new_off)
    struct.pack_into(">I", elf.d, sec["base"] + 20, len(new))
    path.write_bytes(bytes(elf.d))
    print(f"{path.name}: dropped {symname} {size}B from {sname} at 0x{start:X}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
