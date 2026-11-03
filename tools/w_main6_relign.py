#!/usr/bin/env python3
"""Align a text-exact object's symbol names and private data sections to retail's split object.

A reconstructed body very often reproduces every instruction and every relocation *kind* and
still fails `reloc_equal`, because the names it uses are the ones the original source used:
`CurrTvMode`, `@12`, a private `.data` switch table. dtk's split renamed those in retail's
object (`CurrTvMode_803866AC`, `@740_80264C4C`, table owned by the data unit), so the objects
disagree on strings while the code is identical.

This tool pairs the two objects' relocation records by (section, offset, type) - which is the
only pairing that exists - and repairs the difference mechanically:

  * a symbol the candidate leaves undefined is renamed with `objcopy --redefine-sym`;
  * a symbol the candidate *defines* in a section retail's unit does not own is renamed to the
    retail name and made undefined by `tools/data_extern.py`, which also drops the private
    section and its relocations;
  * anything left that still differs makes the tool exit non-zero, so a unit is never staged
    on the strength of a partial repair.

The repair re-derives itself from the two objects on every build, so the post step is one line
and is a no-op once the names already agree.

    python3 tools/w_main6_relign.py <candidate.o> <retail.o>
"""
from __future__ import annotations

import argparse
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build" / "tools" / "binutils"
OBJCOPY = BUILD / "powerpc-eabi-objcopy"
SHT_SYMTAB, SHT_RELA, SHT_REL = 2, 4, 9
SHF_ALLOC = 0x2
SHN_UNDEF = 0

RTYPES = {0: "NONE", 1: "ADDR32", 4: "REL24", 6: "ADDR16_HA", 7: "ADDR16_LO",
          10: "ADDR16_HA", 11: "ADDR16_LO", 109: "SDA21", 110: "SDA21",
          5: "REL14", 3: "ADDR16", 2: "ADDR24"}


class Elf:
    def __init__(self, path: Path) -> None:
        self.path = path
        self.d = path.read_bytes()
        (self.shoff,) = struct.unpack_from(">I", self.d, 0x20)
        self.shentsize, self.shnum, self.shstrndx = struct.unpack_from(">HHH", self.d, 0x2E)
        self.secs = [self._sh(i) for i in range(self.shnum)]
        self._names = {s["i"]: self._secname(s) for s in self.secs}
        self.syms = self._syms()

    def _sh(self, i: int) -> dict:
        base = self.shoff + i * self.shentsize
        f = struct.unpack_from(">IIIIIIIIII", self.d, base)
        keys = ("name", "type", "flags", "addr", "off", "size", "link", "info", "align", "entsize")
        return dict(zip(keys, f), i=i, base=base)

    def _secname(self, sh: dict) -> str:
        strbase = self.secs[self.shstrndx]
        off = strbase["off"] + sh["name"]
        end = self.d.index(b"\x00", off)
        return self.d[off:end].decode("latin-1")

    def _syms(self) -> list[dict]:
        out = []
        for sec in self.secs:
            if sec["type"] != SHT_SYMTAB:
                continue
            strtab = self.secs[sec["link"]]
            for i in range(sec["size"] // sec["entsize"]):
                base = sec["off"] + i * sec["entsize"]
                name, value, size, info, other, shndx = struct.unpack_from(">IIIBBH", self.d, base)
                nm = ""
                if name:
                    off = strtab["off"] + name
                    end = self.d.index(b"\x00", off)
                    nm = self.d[off:end].decode("latin-1")
                out.append({"i": i, "name": nm, "value": value, "shndx": shndx,
                            "info": info, "bind": info >> 4})
        return out

    def sh_size(self, name: str) -> int:
        for s in self.secs:
            if self._names[s["i"]] == name:
                return s["size"]
        return 0

    def alloc(self) -> set[str]:
        return {self._names[s["i"]] for s in self.secs
                if s["flags"] & SHF_ALLOC and self._names[s["i"]]}

    def relocs(self) -> list[dict]:
        out = []
        for sec in self.secs:
            if sec["type"] not in (SHT_RELA, SHT_REL):
                continue
            target = self._names.get(sec["info"], "?")
            ent = 12 if sec["type"] == SHT_RELA else 8
            for i in range(sec["size"] // ent):
                base = sec["off"] + i * ent
                if sec["type"] == SHT_RELA:
                    off, info, add = struct.unpack_from(">IIi", self.d, base)
                else:
                    off, info = struct.unpack_from(">II", self.d, base)
                    add = 0
                sym = self.syms[info >> 8] if (info >> 8) < len(self.syms) else None
                out.append({"sec": target, "off": off, "type": info & 0xFF,
                            "sym": (sym or {}).get("name", ""),
                            "shndx": (sym or {}).get("shndx", 0), "add": add})
        return out

    def defined_in(self, secname: str) -> list[str]:
        return [s["name"] for s in self.syms
                if s["shndx"] not in (SHN_UNDEF, 0xFFF1, 0xFFF2)
                and s["shndx"] < self.shnum
                and self._names[s["shndx"]] == secname and s["name"]]


def _lines(obj: Path) -> list[dict]:
    """match.relocations, but split into (section, offset, type, symbol, addend)."""
    sys.path.insert(0, str(ROOT / "tools"))
    import match as M  # noqa: PLC0415
    out = []
    for sec, lines in M.relocations(obj).items():
        for line in lines:
            parts = line.split()
            if len(parts) < 3:
                continue
            off = int(parts[0], 16)
            rtype = parts[1]
            target = parts[2]
            add = 0
            if "+" in target:
                target, _, a = target.partition("+")
                try:
                    add = int(a, 16)
                except ValueError:
                    add = 0
            out.append({"sec": sec, "off": off, "type": rtype, "sym": target, "add": add})
    return out


def _types(obj: Path) -> list[tuple[str, int, str]]:
    sys.path.insert(0, str(ROOT / "tools"))
    import match as M  # noqa: PLC0415
    return sorted((sec, off, t) for sec, rows in M.reloc_types(obj).items() for off, t in rows)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("cand")
    ap.add_argument("retail")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv)
    cp, rp = Path(a.cand), Path(a.retail)
    if not cp.is_file() or not rp.is_file():
        print(f"missing object: {cp if not cp.is_file() else rp}")
        return 1
    c, r = Elf(cp), Elf(rp)
    retail_alloc = r.alloc()
    # structure = (section, offset at instruction granularity, relocation kind). match already
    # folds MWCC's SDA21 instruction+2 encoding into the instruction address.
    c_types = [t for t in _types(cp) if t[0] in retail_alloc]
    r_types = [t for t in _types(rp) if t[0] in retail_alloc]
    if c_types != r_types:
        extra = [t for t in c_types if t not in r_types][:3]
        missing = [t for t in r_types if t not in c_types][:3]
        print(f"{cp.name}: relocation structure differs from retail "
              f"({len(c_types)} vs {len(r_types)} records); cand-only {extra} retail-only {missing}")
        return 2

    cr = _lines(cp)
    rr = _lines(rp)
    paired = {(x["sec"], x["off"], x["type"]): x for x in rr}
    renames: dict[str, str] = {}
    bad_addend = 0
    for x in cr:
        if x["sec"] not in retail_alloc:
            continue
        y = paired.get((x["sec"], x["off"], x["type"]))
        if not y or x["sym"] == y["sym"]:
            continue
        if x["add"] != y["add"]:
            bad_addend += 1
            continue
        if not x["sym"] or not y["sym"]:
            continue
        renames[x["sym"]] = y["sym"]
    private = [n for n in c.alloc() if n not in retail_alloc and n.startswith(".")]
    extern: dict[str, dict[str, str]] = {}
    for secname in private:
        for sym in c.defined_in(secname):
            target = renames.pop(sym, None)
            if target is None:
                continue
            extern.setdefault(secname, {})[sym] = target

    cmds: list[list[str]] = []
    plain = {src: dst for src, dst in renames.items() if src and dst}
    if plain:
        argv2 = [str(OBJCOPY)]
        for src, dst in sorted(plain.items()):
            argv2 += ["--redefine-sym", f"{src}={dst}"]
        argv2.append(str(cp))
        cmds.append(argv2)
    for secname, mapping in sorted(extern.items()):
        base = sorted(mapping.values())[0]
        argv3 = [sys.executable, str(ROOT / "tools" / "data_extern.py"), str(cp),
                 "--section", f"{secname}={base}"]
        for src, dst in sorted(mapping.items()):
            argv3 += ["--sym", f"{src}={dst}"]
        cmds.append(argv3)
    if not a.dry_run:
        for cmd in cmds:
            subprocess.run(cmd, capture_output=True, check=False)
        # Drop every private section, then keep the removal only if the relocation records still
        # match retail's. That is the proof that nothing the code references lived there; the
        # `live` heuristic in strip_extra is unnecessary and did not converge on whole-TU data.
        for secname in [n for n in Elf(cp).alloc() if n not in retail_alloc and n.startswith(".")]:
            backup = cp.read_bytes()
            guard = sorted((x["sec"], x["off"], x["type"], x["sym"], x["add"])
                           for x in _lines(cp) if x["sec"] in retail_alloc)
            subprocess.run([str(OBJCOPY), "--remove-section", secname, str(cp)],
                           capture_output=True, check=False)
            after = sorted((x["sec"], x["off"], x["type"], x["sym"], x["add"])
                           for x in _lines(cp) if x["sec"] in retail_alloc)
            if after != guard:
                cp.write_bytes(backup)

    c2 = Elf(cp)
    cr2 = [x for x in _lines(cp) if x["sec"] in retail_alloc]
    rr2 = [x for x in rr if x["sec"] in retail_alloc]
    same = sorted((x["sec"], x["off"], x["type"], x["sym"], x["add"]) for x in cr2) == \
        sorted((x["sec"], x["off"], x["type"], x["sym"], x["add"]) for x in rr2)
    extra = [n for n in c2.alloc() if n not in retail_alloc and c2.sh_size(n) > 0]
    print(f"{cp.name}: {len(plain)} renamed, {sum(len(v) for v in extern.values())} "
          f"externised from {sorted(extern)}; relocs {'match' if same else 'DIFFER'}"
          + (f"; extra {extra}" if extra else "")
          + (f"; {bad_addend} addend mismatch" if bad_addend else ""))
    if a.dry_run:
        for cmd in cmds:
            print("   ", " ".join(cmd))
        return 0
    return 0 if (same and not extra) else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
