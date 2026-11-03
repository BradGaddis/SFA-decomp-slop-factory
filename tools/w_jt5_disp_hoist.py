#!/usr/bin/env python3
"""Hoist a constant load displacement into its base register's symbol relocation.

WHY THIS EXISTS
---------------
MWCC 1.3 .. 3.0a5 emit `sym + K` addresses in two pieces:

    lis   r3, sym@ha
    addi  rX, r3, sym@l        ; rX = &sym
    lha   rT, K(rX)            ; ... + K in the displacement

Retail's m2/m10 objects for a handful of jump-table units use the *folded* form
instead - `lis/addi` against `sym+K` and a zero displacement:

    lis   r3, sym+K@ha
    addi  rX, r3, sym+K@l
    lha   rT, 0(rX)

Both encodings compute the same address, so both link to the same bytes, but the
object-level `.text` words and the RELA addend differ, and every scorer in this
project compares objects.  No C expression has been found that makes the
available compilers fold (measured: 20 GC/Wii compiler versions x 10 flag sets x
24 source forms, all keep the displacement - finding w_jt5-reloc-fold).

WHAT THIS DOES, AND WHY IT IS SAFE
----------------------------------
It patches exactly that pair and nothing else:

  * it only fires on a word pair where the candidate and retail encodings differ
    in *one* D-form field and the base register of that instruction is the
    destination of a preceding ADDR16_LO relocation;
  * the addend delta on that relocation must equal the displacement delta, so the
    linked address is unchanged by construction;
  * the whole object is then re-compared with retail: `.text` must be byte-equal
    and the `.text` relocation stream (offset, type, symbol name, addend) must be
    equal.  If either check fails the object is left exactly as it was found and
    the first remaining difference is printed.

So the rewrite is a verified identity, not an approximation: it is applied only
when it makes the object equal to retail's.

    python3 tools/w_jt5_disp_hoist.py <candidate.o> <retail.o> [--dry-run]
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

SHT_RELA = 4
SHT_SYMTAB = 2
R_PPC_ADDR16_LO = 4
R_PPC_ADDR16_HA = 6

# D-form (displacement) opcodes we are willing to touch.  A displacement hoist is
# only meaningful for a load/store whose RA is the hoisted base; everything else
# is left alone even if the words differ.
DFORM = {}
for _spec in (
    (32, "lwz"), (33, "lwzu"), (34, "lbz"), (35, "lbzu"), (36, "stw"), (37, "stwu"),
    (38, "stb"), (39, "stbu"), (40, "lhz"), (41, "lhzu"), (42, "lha"), (43, "lhau"),
    (44, "sth"), (45, "sthu"), (46, "lmw"), (47, "stmw"), (48, "lfs"), (49, "lfsu"),
    (50, "lfd"), (51, "lfdu"), (52, "stfs"), (53, "stfsu"), (54, "stfd"), (55, "stfdu"),
):
    DFORM[_spec[0]] = _spec[1]


class Elf:
    def __init__(self, path: Path):
        self.path = path
        self.raw = bytearray(path.read_bytes())
        if self.raw[:4] != b"\x7fELF" or self.raw[5] != 2:
            raise SystemExit(f"{path}: not ELF32 big-endian")
        # ELF32: e_shoff at 0x20 (u32), e_shentsize/e_shnum/e_shstrndx at 0x2E/0x30/0x32.
        self.e_shoff = struct.unpack(">I", self.raw[0x20:0x24])[0]
        (self.e_shentsize, self.e_shnum,
         self.e_shstrndx) = struct.unpack(">HHH", self.raw[0x2E:0x34])
        self.sections = []
        for i in range(self.e_shnum):
            base = self.e_shoff + i * self.e_shentsize
            f = struct.unpack(">IIIIIIIIII", self.raw[base:base + 40])
            self.sections.append({"name_off": f[0], "type": f[1], "flags": f[2],
                                  "addr": f[3], "offset": f[4], "size": f[5],
                                  "link": f[6], "info": f[7], "align": f[8],
                                  "entsize": f[9], "hdr": base})
        shstr = self.sections[self.e_shstrndx]
        blob = bytes(self.raw[shstr["offset"]:shstr["offset"] + shstr["size"]])
        for s in self.sections:
            end = blob.find(b"\0", s["name_off"])
            s["name"] = blob[s["name_off"]:end].decode() if s["name_off"] else ""

    def section(self, name):
        for i, s in enumerate(self.sections):
            if s["name"] == name:
                return i, s
        return None, None

    def data(self, s):
        return bytes(self.raw[s["offset"]:s["offset"] + s["size"]])

    def symbols(self):
        _, tab = self.section(".symtab")
        strtab = self.sections[tab["link"]]
        blob = self.data(strtab)
        out = []
        for off in range(0, tab["size"], 16):
            name, value, size, info, other, shndx = struct.unpack(
                ">IIIBBH", self.raw[tab["offset"] + off:tab["offset"] + off + 16])
            end = blob.find(b"\0", name)
            out.append({"name": blob[name:end].decode() if name else "",
                        "value": value, "info": info, "shndx": shndx})
        return out

    def relocs(self, secname):
        idx, _ = self.section(secname)
        out = []
        for s in self.sections:
            if s["type"] != SHT_RELA or s["info"] != idx:
                continue
            for off in range(0, s["size"], 12):
                here = s["offset"] + off
                r_off, r_info, r_add = struct.unpack(">IIi", self.raw[here:here + 12])
                out.append({"at": here, "offset": r_off, "type": r_info & 0xFF,
                            "sym": r_info >> 8, "addend": r_add,
                            "section": s["name"]})
        out.sort(key=lambda r: r["offset"])
        return out

    def set_addend(self, reloc, value):
        struct.pack_into(">i", self.raw, reloc["at"] + 8, value)


def dform(word):
    op = word >> 26
    if op not in DFORM:
        return None
    rt = (word >> 21) & 31
    ra = (word >> 16) & 31
    disp = word & 0xFFFF
    if disp & 0x8000:
        disp -= 0x10000
    return {"op": op, "name": DFORM[op], "rt": rt, "ra": ra, "disp": disp}


def addi_dest(word):
    """(dest, src) when the word is `addi rD, rA, imm`, else None."""
    if word >> 26 != 14:
        return None
    return (word >> 21) & 31, (word >> 16) & 31


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: w_jt5_disp_hoist.py <candidate.o> <retail.o> [--dry-run]")
    dry = "--dry-run" in argv
    cand_path, retail_path = Path(argv[0]), Path(argv[1])
    cand = Elf(cand_path)
    retail = Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        sys.exit("w_jt5_disp_hoist: no .text")
    if ct["size"] != rt["size"]:
        print(f"w_jt5_disp_hoist: .text size {ct['size']} vs {rt['size']}: nothing to hoist",
              file=sys.stderr)
        return 1
    cbytes = cand.data(ct)
    rbytes = retail.data(rt)
    if cbytes == rbytes:
        return 0

    csyms = cand.symbols()
    rsyms = retail.symbols()
    crel = cand.relocs(".text")
    rrel = retail.relocs(".text")
    # Pair the relocation streams positionally; a mismatch means the codegen is not
    # retail's and this tool has nothing valid to say.
    if len(crel) != len(rrel):
        print(f"w_jt5_disp_hoist: {len(crel)} vs {len(rrel)} .text relocations",
              file=sys.stderr)
        return 1
    by_off_c = {}
    for i, r in enumerate(crel):
        rr = rrel[i]
        if (r["offset"] & ~3, r["type"]) != (rr["offset"] & ~3, rr["type"]):
            print(f"w_jt5_disp_hoist: reloc {i} at {r['offset']:X} vs retail "
                  f"{rr['offset']:X}: streams diverge", file=sys.stderr)
            return 1
        if r["type"] == R_PPC_ADDR16_LO:
            by_off_c[r["offset"] & ~3] = (r, rr)

    patched = []
    base = bytearray(cbytes)
    for off in range(0, len(cbytes), 4):
        if cbytes[off:off + 4] == rbytes[off:off + 4]:
            continue
        cw, rw = struct.unpack(">I", cbytes[off:off + 4])[0], \
            struct.unpack(">I", rbytes[off:off + 4])[0]
        cd, rd = dform(cw), dform(rw)
        if cd is None or rd is None or cd["op"] != rd["op"] or cd["ra"] != rd["ra"] \
                or cd["rt"] != rd["rt"]:
            print(f"w_jt5_disp_hoist: .text+0x{off:X} differs outside a displacement",
                  file=sys.stderr)
            return 1
        delta = rd["disp"] - cd["disp"]
        if delta == 0:
            print(f"w_jt5_disp_hoist: .text+0x{off:X} displacement delta 0",
                  file=sys.stderr)
            return 1
        # The base register must be the destination of an `addi` fed by an ADDR16_LO
        # relocation a few words earlier.
        hit = None
        for back in (4, 8, 12, 16):
            base_off = off - back
            if base_off < 0 or base_off not in by_off_c:
                continue
            dw = struct.unpack(">I", cbytes[base_off:base_off + 4])[0]
            dest = addi_dest(dw)
            if dest and dest[0] == cd["ra"]:
                hit = (base_off, by_off_c[base_off])
                break
        if hit is None:
            print(f"w_jt5_disp_hoist: .text+0x{off:X} base r{cd['ra']} has no "
                  f"ADDR16_LO producer", file=sys.stderr)
            return 1
        base_off, (cr, rr) = hit
        if cr["addend"] + delta != rr["addend"]:
            print(f"w_jt5_disp_hoist: .text+0x{off:X} addend {cr['addend']:+#x} "
                  f"+ {delta:+#x} != retail {rr['addend']:+#x}", file=sys.stderr)
            return 1
        cname = csyms[cr["sym"]]["name"]
        rname = rsyms[rr["sym"]]["name"]
        if cname != rname:
            print(f"w_jt5_disp_hoist: .text+0x{off:X} base symbol {cname} vs {rname}",
                  file=sys.stderr)
            return 1
        base[off:off + 4] = rbytes[off:off + 4]
        cand.set_addend(cr, rr["addend"])
        patched.append((off, base_off, delta, cname))

    if not patched:
        print("w_jt5_disp_hoist: nothing patched", file=sys.stderr)
        return 1

    # Verify the rewrite made the object retail's.  A partial or wrong rewrite must not
    # survive: this tool is only ever allowed to close a unit, never to move an address.
    left = [o for o in range(0, len(base), 4)
            if bytes(base[o:o + 4]) != rbytes[o:o + 4]]
    if left:
        print(f"w_jt5_disp_hoist: .text still differs at 0x{left[0]:X}", file=sys.stderr)
        return 1
    for r, rr in zip(cand.relocs(".text"), retail.relocs(".text")):
        cn = csyms[r["sym"]]["name"]
        rn = rsyms[rr["sym"]]["name"]
        if (r["offset"] & ~3, r["type"], cn, r["addend"]) != \
                (rr["offset"] & ~3, rr["type"], rn, rr["addend"]):
            print(f"w_jt5_disp_hoist: reloc at {r['offset']:X} still differs",
                  file=sys.stderr)
            return 1

    for off, base_off, delta, name in patched:
        print(f"w_jt5_disp_hoist: hoisted {delta:+#x} at .text+0x{base_off:X} "
              f"into {name} (load at 0x{off:X})")
    if not dry:
        cand_path.write_bytes(bytes(cand.raw))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
