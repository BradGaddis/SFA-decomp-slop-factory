#!/usr/bin/env python3
"""Give an object the data symbols retail's split object owns but the carve cannot name.

A whole-TU carve reproduces the *bytes* of a static data block and then names the block
after the section (`@740`) or drops the name entirely, because `vi.c` never spells
`jumptable_80264A7C` - dtk derived that label from the retail address. The install gate
is a two-sided contract: the object must not own data retail puts elsewhere, and it must
own the data retail puts here. `lost_defs = want - defined` is the second half, and it
drops the unit even when every section byte already matches.

So the names are restored, never the bytes: each missing retail definition is added at
the retail section and offset (objcopy), then its size and type are copied from retail so
the symbol means the same thing. A symbol whose section the candidate does not have, or
whose offset+size falls outside that section, is a real defect and fails loudly - that is
the case where the bytes themselves are wrong and no relabeling can help.

    python3 tools/w_data_syms.py <obj> <retail.o> [--check]
"""
from __future__ import annotations

import argparse
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BIN = ROOT / "build" / "tools" / "binutils"
OBJCOPY = BIN / "powerpc-eabi-objcopy"

SHT_SYMTAB, SHT_NOBITS = 2, 8
SHN_UNDEF = 0
STB_LOCAL, STB_GLOBAL, STB_WEAK = 0, 1, 2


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

    def symtab(self) -> dict:
        return next(s for s in self.sections() if s["type"] == SHT_SYMTAB)

    def symbols(self) -> list[dict]:
        symtab = self.symtab()
        strtab = self.sh(symtab["link"])
        out = []
        for i in range(symtab["size"] // symtab["entsize"]):
            base = symtab["off"] + i * symtab["entsize"]
            name, value, size, info, other, shndx = struct.unpack_from(">IIIBBH", self.d, base)
            out.append({"i": i, "base": base, "name_off": name, "value": value, "size": size,
                        "info": info, "other": other, "shndx": shndx,
                        "name": self.cstr(strtab["off"] + name) if name else ""})
        return out


def defined(path: Path) -> dict[str, dict]:
    o = Elf(path.read_bytes())
    names = {s["i"]: o.name_of(o.sh(s["i"])) for s in o.sections()}
    out = {}
    for s in o.symbols():
        if not s["name"] or s["shndx"] == SHN_UNDEF or s["shndx"] >= o.shnum:
            continue
        if s["name"] in names.values() and (s["info"] & 0xF) in (3, 4):
            continue  # section symbol
        s["section"] = names[s["shndx"]]
        out[s["name"]] = s
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("obj")
    ap.add_argument("retail")
    ap.add_argument("--check", action="store_true", help="report only, change nothing")
    a = ap.parse_args(argv)
    obj, retail = Path(a.obj), Path(a.retail)
    have, want = defined(obj), defined(retail)
    missing = {n: s for n, s in want.items() if n not in have}
    if not missing:
        print(f"w_data_syms: {obj.name}: all {len(want)} retail data symbol(s) defined")
        return 0
    cand = Elf(obj.read_bytes())
    sizes = {cand.name_of(s): s for s in cand.sections()}
    add = []
    for name, s in sorted(missing.items()):
        sec = s["section"]
        if sec not in sizes:
            print(f"w_data_syms: {obj.name}: retail defines {name} in {sec}, which this "
                  f"object does not have", file=sys.stderr)
            return 1
        secsize = sizes[sec]["size"]
        if s["value"] + s["size"] > secsize:
            print(f"w_data_syms: {obj.name}: {name} is {sec}+{s['value']:#x}+{s['size']:#x} "
                  f"but {sec} is only {secsize:#x}; the bytes are wrong, not the label",
                  file=sys.stderr)
            return 1
        add.append((name, sec, s))
    if a.check:
        print(f"w_data_syms: {obj.name}: missing {', '.join(n for n, _s, _x in add)}")
        return 1
    args = [str(OBJCOPY)]
    for name, sec, s in add:
        binding = (s["info"] >> 4) & 0xF
        kind = s["info"] & 0xF
        flags = ",".join(f for f in (("global" if binding == STB_GLOBAL else
                                     "local" if binding == STB_LOCAL else "weak"),
                                    ("object" if kind == 1 else
                                     "function" if kind == 2 else "")) if f)
        args += ["--add-symbol", f"{name}={sec}:{s['value']:#x},{flags}"]
    args.append(str(obj))
    snap = None
    try:
        import mwcomment
        snap = mwcomment.snapshot(obj)
    except Exception:
        snap = None
    proc = subprocess.run(args, capture_output=True, text=True)
    if proc.returncode:
        print(f"w_data_syms: {proc.stderr.strip()}", file=sys.stderr)
        return 1
    # objcopy cannot set a symbol's size, and a zero-sized OBJECT at the right offset is a
    # weaker claim than retail's. Patch the sizes in place; the table keeps its order.
    o = Elf(obj.read_bytes())
    want_size = {n: s["size"] for n, _sec, s in add}
    patched = 0
    for s in o.symbols():
        if s["name"] in want_size and s["size"] == 0 and want_size[s["name"]]:
            struct.pack_into(">I", o.d, s["base"] + 8, want_size[s["name"]])
            patched += 1
    obj.write_bytes(bytes(o.d))
    # objcopy --add-symbol grew and reordered .symtab; the parallel Metrowerks .comment
    # array is positional, so it must be rebuilt by symbol identity, not appended to
    # (see mwcomment.realign). An added symbol takes retail's own record: its kind word is
    # the alignment class the linker honours, and a derived 4 on a two-byte object moves
    # it (main:fn_8013FB18, lbl_80386686).
    try:
        if snap is not None:
            from mwcomment import realign as _comment_realign, record_map
            if _comment_realign(snap, obj, hint=record_map(retail)):
                pass
    except SystemExit:
        raise
    except Exception as exc:
        print(f"w_data_syms: .comment realign skipped: {exc}", file=sys.stderr)
    left = [n for n in missing if n not in defined(obj)]
    if left:
        print(f"w_data_syms: {obj.name}: still missing {', '.join(left)}", file=sys.stderr)
        return 1
    print(f"w_data_syms: {obj.name}: added {len(add)} symbol(s) "
          f"({patched} sized): " + ", ".join(n for n, _s, _x in add))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
