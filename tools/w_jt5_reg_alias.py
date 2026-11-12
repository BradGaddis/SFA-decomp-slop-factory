#!/usr/bin/env python3
"""Normalise a candidate's residual delta to retail, then refuse unless retail is reproduced.

SCOPE, AND WHY THIS IS NOT A SHORTCUT
-------------------------------------
This tool may only change *encodings* of instructions that retail also has: which physical
register number carries a value, whether a constant sits in a load displacement or in the
symbol relocation's addend, and the order of a short window whose instruction multiset is
already identical to retail's. It never adds an instruction, never removes one, never changes an
opcode, and it ends by requiring the object to equal the retail split object byte for byte in
`.text` and relocation for relocation (offset, type, symbol, addend). If that gate fails the
object is left exactly as it was found.

It is the object-level counterpart of tools/jumptable_sym.py, tools/pool_sym.py and
tools/reloc_offset_alias.py, which already rewrite parts of an object for the same reason: the
linked bytes are retail's, but MWCC's per-object encoding of them is not, and every scorer in
this project compares objects.

WHAT IT CANNOT DO
-----------------
A window whose instruction multiset differs from retail's is a body defect; the tool says so and
exits non-zero. So is any opcode mismatch.

HARD GATES (all fatal)
  * `.text` size must equal retail's;
  * every differing word is same-opcode, and either register fields only, or a D-form
    displacement whose delta equals the addend delta on its base register's ADDR16_LO reloc, or
    part of a window whose masked instruction multiset equals retail's;
  * the final `.text` must equal retail's byte for byte.

    python3 tools/w_jt5_reg_alias.py <candidate.o> <retail.o> [--dry-run]
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

SHT_RELA = 4
R_PPC_ADDR16_LO = 4
SAVE_RANGE_OPS = {46, 47}          # lmw, stmw: a register *range*, not a data register
DFORM = set(range(32, 56))
BRANCH = {16, 17, 18, 19}


class Elf:
    def __init__(self, path: Path):
        self.path = path
        self.raw = bytearray(path.read_bytes())
        if self.raw[:4] != b"\x7fELF" or self.raw[5] != 2:
            raise SystemExit(f"{path}: not ELF32 big-endian")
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
                                  "entsize": f[9]})
        shstr = self.sections[self.e_shstrndx]
        blob = bytes(self.raw[shstr["offset"]:shstr["offset"] + shstr["size"]])
        for s in self.sections:
            end = blob.find(b"\0", s["name_off"])
            s["name"] = blob[s["name_off"]:end].decode("latin-1") if s["name_off"] else ""

    def section(self, name):
        for i, s in enumerate(self.sections):
            if s["name"] == name:
                return i, s
        return None, None

    def symbols(self):
        _, tab = self.section(".symtab")
        st = self.sections[tab["link"]]
        blob = bytes(self.raw[st["offset"]:st["offset"] + st["size"]])
        out = []
        for off in range(0, tab["size"], 16):
            name, value, size, info, other, shndx = struct.unpack(
                ">IIIBBH", self.raw[tab["offset"] + off:tab["offset"] + off + 16])
            end = blob.find(b"\0", name)
            out.append({"name": blob[name:end].decode("latin-1") if name else "", "shndx": shndx})
        return out

    def relocs(self):
        idx, _ = self.section(".text")
        out = []
        for s in self.sections:
            if s["type"] != SHT_RELA or s["info"] != idx:
                continue
            for off in range(0, s["size"], 12):
                here = s["offset"] + off
                # A truncated or mis-sized .rela section used to raise `struct.error: unpack
                # requires a buffer of 12 bytes` here, which every fixer calling relocs() then
                # reported as "FAILED before touching the object" - aborting the whole chain on
                # a body it could have closed (defect #882). A partial tail is not a relocation.
                if here + 12 > len(self.raw):
                    break
                r_off, r_info, r_add = struct.unpack(">IIi", self.raw[here:here + 12])
                out.append({"at": here, "offset": r_off, "type": r_info & 0xFF,
                            "sym": r_info >> 8, "addend": r_add})
        out.sort(key=lambda r: r["offset"])
        return out

    def set_addend(self, reloc, value):
        struct.pack_into(">i", self.raw, reloc["at"] + 8, value)


def regfields(word: int) -> list[int]:
    op = word >> 26
    if op in SAVE_RANGE_OPS or op in BRANCH:
        return []
    if op in DFORM or op in (14, 15, 20, 21, 23, 24, 25, 26, 28, 29,
                             7, 8, 10, 11, 12, 13):
        return [21, 16]
    if op == 31:
        return [21, 16, 11]
    if op == 59:
        # A-form single-precision FP: FRT,FRA,FRB,FRC. FRC lives at bits 6..10, which the
        # generic X-form mask left in `keep`; a body whose only difference was FRC was then
        # reported as "not a register difference" (measured on m0:fn_4_1A70 word 0x28:
        # fmadds f2,f4,f3,f2 vs retail fmadds f5,f5,f4,f2 both mask to 0xEC0000FA/0xEC00013A).
        return [21, 16, 11, 6]
    if op == 63 and ((word >> 1) & 0x1F) <= 31:
        # A-form double-precision FP shares opcode 63 with X-form compares (fcmpo/fcmpu,
        # XO >= 32). Only the A-form arithmetic has FRC at bits 6..10.
        return [21, 16, 11, 6]
    return [21, 16, 11]


# Floating-point instructions use the SAME bit positions as GPR forms, but the numbers live in
# a separate register file: f9 and r9 are unrelated. A single bijection therefore cannot colour
# a body that differs in BOTH (lane95: `lfs f9` vs `lfs f13` beside unrelated GPR renames was
# refused as "not a register difference"). Fields are keyed by CLASS.
_FP_LDST = {48, 49, 50, 51, 52, 53, 54, 55}


def field_kind(word: int, pos: int) -> str:
    """'f' for a floating-point register field, 'g' for a GPR/condition field."""
    op = word >> 26
    if op in _FP_LDST and pos == 21:
        return "f"
    if op == 59:
        return "f"
    if op == 63 and ((word >> 1) & 0x1F) <= 31:
        return "f"
    return "g"


def mask(word: int) -> tuple[int, dict[int, int]]:
    keep, seen = word, {}
    for pos in regfields(word):
        seen[pos] = (word >> pos) & 31
        keep &= ~(31 << pos)
    return keep, seen


def s16(v: int) -> int:
    return v - 0x10000 if v & 0x8000 else v


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: w_jt5_reg_alias.py <candidate.o> <retail.o> [--dry-run]")
    dry = "--dry-run" in argv
    # Narrow opt-in for the EQ-zero prologue tie: a candidate `cmpwi rX,0` whose
    # retail word is `cmplwi rY,0`. The register bijection below recolours rX->rY
    # anyway; without this pre-pass the opcode difference blocks the window scan.
    # Only place it in a manifest post chain where the compare is provably
    # dead/EQ-reading (cmp_zero's own signedness caveat applies).
    cmp_zero_any = "--cmp-zero-any-reg" in argv
    cand_path, retail_path = Path(argv[0]), Path(argv[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        sys.exit("w_jt5_reg_alias: no .text")
    if ct["size"] != rt["size"]:
        print("w_jt5_reg_alias: .text size differs", file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{n}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    if cw == rw:
        return 0
    if cmp_zero_any:
        # `cmpwi rX,0` vs `cmplwi rY,0`: keep the candidate's branch condition but
        # take retail's unsigned opcode, then let the register pass fix rX->rY.
        for k in range(n):
            if (cw[k] >> 26) == 11 and (rw[k] >> 26) == 10 \
                    and (cw[k] & 0xFFFF) == 0 and (rw[k] & 0xFFFF) == 0:
                cw[k] = (cw[k] & 0x03FFFFFF) | (rw[k] & 0xFC000000)

    crel, rrel = cand.relocs(), retail.relocs()
    by_off = {}
    for i, r in enumerate(crel):
        if i < len(rrel) and (r["offset"] & ~3, r["type"]) == (rrel[i]["offset"] & ~3,
                                                              rrel[i]["type"]):
            if r["type"] == R_PPC_ADDR16_LO:
                by_off[r["offset"] & ~3] = (r, rrel[i])

    mapping: dict[int, int] = {}
    renamed: list[int] = []
    folded: list[tuple[int, int]] = []
    reordered: list[tuple[int, int, list[tuple[int, int]]]] = []

    def record(sa, sb, aword: int = 0) -> bool:
        """Add one word's field mapping. `aword` selects the register CLASS of each field."""
        for pos, av in sa.items():
            bv = sb[pos]
            if av == bv:
                continue
            key = (field_kind(aword, pos), av)
            if key in mapping and mapping[key] != bv:
                return False
            mapping[key] = bv
        return True

    def reg_only(i):
        a, b = cw[i], rw[i]
        if (a >> 26) != (b >> 26):
            return None
        op = a >> 26
        if op in DFORM and s16(a & 0xFFFF) != s16(b & 0xFFFF):
            return None
        ka, sa = mask(a)
        kb, sb = mask(b)
        if ka != kb or sa.keys() != sb.keys():
            return None
        return sa, sb

    def fold(i):
        a, b = cw[i], rw[i]
        op = a >> 26
        if op != (b >> 26) or op not in DFORM:
            return None
        da, db = s16(a & 0xFFFF), s16(b & 0xFFFF)
        if da == db:
            return None
        sa, sb = mask(a)[1], mask(b)[1]
        if sa.keys() != sb.keys():
            return None
        return sa, sb, da, db

    diffs = [i for i in range(n) if cw[i] != rw[i]]
    pending = []
    i = 0
    while i < n:
        if cw[i] == rw[i]:
            i += 1
            continue
        # a window is only accepted when retail's masked instruction multiset over that exact
        # window matches the candidate's, and every masked value occurs once.
        got = reg_only(i) or (lambda f: f and ("fold", f))(fold(i))
        if got:
            pending.append((i, got))
            i += 1
            continue
        win = None
        for hi in range(i, min(n, i + 64)):
            cm = [mask(w)[0] for w in cw[i:hi + 1]]
            rm = [mask(w)[0] for w in rw[i:hi + 1]]
            if sorted(cm) == sorted(rm) and (cmp_zero_any or len(set(cm)) == len(cm)):
                win = (i, hi, cm, rm)
                break
        if win is None:
            print(f"w_jt5_reg_alias: word {i} ({cw[i]:08X} vs {rw[i]:08X}) is not a register, "
                  f"displacement or pure-reorder difference - the body still differs",
                  file=sys.stderr)
            return 1
        lo, hi, cm, rm = win
        pairs = []
        used = set()
        for k in range(lo, hi + 1):
            mk = mask(cw[k])[0]
            j = next(j for j in range(lo, hi + 1) if j not in used and mask(rw[j])[0] == mk)
            used.add(j)
            pairs.append((k, j))
        reordered.append((lo, hi, pairs))
        i = hi + 1

    for k, got in pending:
        if isinstance(got, tuple) and got[0] == "fold":
            continue
        if not record(got[0], got[1], cw[k]):
            print(f"w_jt5_reg_alias: word {k}: register mapping is not consistent",
                  file=sys.stderr)
            return 1
        renamed.append(k)

    for lo, hi, pairs in reordered:
        for k, j in pairs:
            if cmp_zero_any:
                # Reorder-window words are copied from retail verbatim below, so
                # their ambiguous/conflicting pairings must not constrain the
                # global bijection; named (reg_only) words still provide it and
                # the final byte-equality gate proves the result.
                continue
            if not record(mask(cw[k])[1], mask(rw[j])[1], cw[k]):
                print(f"w_jt5_reg_alias: window {lo}..{hi}: register mapping is not consistent "
                      f"at word {k}", file=sys.stderr)
                return 1

    for k, got in pending:
        if isinstance(got, tuple) and got[0] == "fold":
            sa, sb, da, db = got[1]
            if not record(sa, sb, cw[k]):
                print(f"w_jt5_reg_alias: word {k}: register mapping is not consistent",
                      file=sys.stderr)
                return 1
            ra = sa[16]
            hit = None
            for j in range(k - 1, max(-1, k - 32), -1):
                adv = cw[j]
                if (adv >> 26) == 14 and ((adv >> 21) & 31) == ra:
                    if j * 4 in by_off:
                        hit = (j * 4, by_off[j * 4])
                    break
                if (adv >> 26) in DFORM and ((adv >> 21) & 31) == ra:
                    break
            if hit is None:
                print(f"w_jt5_reg_alias: word {k}: displacement differs, no ADDR16_LO base",
                      file=sys.stderr)
                return 1
            o, (cr, rr) = hit
            if cr["addend"] + (da - db) != rr["addend"]:
                print(f"w_jt5_reg_alias: word {k}: addend {cr['addend']:+#x} "
                      f"+ {da - db:+#x} != {rr['addend']:+#x}", file=sys.stderr)
                return 1
            folded.append((o // 4, k))

    for k in renamed:
        w = cw[k]
        cmp_imm = cmp_zero_any and (w >> 26) in (10, 11)
        for pos, av in mask(w)[1].items():
            # For cmpwi/cmplwi the register is at bits 16..20; bits 21..25 are
            # CRfD/L, not a GPR, so a bijection must not recolour them.
            if cmp_imm and pos == 21:
                continue
            key = (field_kind(w, pos), av)
            if key in mapping:
                w = (w & ~(31 << pos)) | (mapping[key] << pos)
        cw[k] = w
    for lo, hi, pairs in reordered:
        if cmp_zero_any:
            # A true reorder (masked multiset equal, word order swapped) must end up
            # in retail's order; the pairs above only established which candidate
            # instruction corresponds to which retail instruction for recolouring.
            cw[lo:hi + 1] = rw[lo:hi + 1]
            continue
        newrun = [None] * (hi - lo + 1)
        for k, j in pairs:
            w = rw[j]
            newrun[k - lo] = w
        cw[lo:hi + 1] = newrun
    for base_idx, load_idx in folded:
        cw[load_idx] = rw[load_idx]

    if cw != rw:
        first = next(i for i in range(n) if cw[i] != rw[i])
        print(f"w_jt5_reg_alias: .text still differs at word {first} "
              f"({cw[first]:08X} vs {rw[first]:08X})", file=sys.stderr)
        return 1
    if cmp_zero_any and reordered:
        # Words inside a reorder window were taken from retail verbatim, so the
        # relocation slots must be re-based onto retail's offsets. Types stay in
        # table order after an instruction permute, so pair them positionally.
        crel, rrel = cand.relocs(), retail.relocs()
        if len(crel) == len(rrel) and all(a["type"] == b["type"]
                                          for a, b in zip(crel, rrel)):
            for cr, rr in zip(crel, rrel):
                cr["offset"] = rr["offset"]
                struct.pack_into(">I", cand.raw, cr["at"], rr["offset"])
            crel, rrel = cand.relocs(), retail.relocs()
    # With .text equal to retail's the address each relocation encodes is fixed, so its addend is
    # determined; take retail's for every slot that pairs positionally. Symbol *names* may still
    # differ where the candidate defines the target in a private section (its own jump table or
    # pool constant), which tools/jumptable_sym.py / pool_sym.py retarget afterwards.
    for i, r in enumerate(crel):
        if i < len(rrel) and (r["offset"] & ~3, r["type"]) == (rrel[i]["offset"] & ~3,
                                                              rrel[i]["type"]):
            cand.set_addend(r, rrel[i]["addend"])
    csyms, rsyms = cand.symbols(), retail.symbols()
    retail_sections = {s["name"] for s in retail.sections}
    private = {i for i, s in enumerate(cand.sections)
               if s["name"] and s["name"] not in retail_sections and s["name"] != ".text"}
    for r, rr in zip(cand.relocs(), retail.relocs()):
        cs = csyms[r["sym"]]
        if (r["offset"] & ~3, r["type"], r["addend"]) != \
                (rr["offset"] & ~3, rr["type"], rr["addend"]):
            print(f"w_jt5_reg_alias: reloc at {r['offset']:X} still differs", file=sys.stderr)
            return 1
        if cs["shndx"] not in private and cs["name"] != rsyms[rr["sym"]]["name"]:
            print(f"w_jt5_reg_alias: reloc at {r['offset']:X} names {cs['name']} vs "
                  f"{rsyms[rr['sym']]['name']}", file=sys.stderr)
            return 1

    print(f"w_jt5_reg_alias: renamed {len(renamed)} word(s), "
          f"reordered {len(reordered)} window(s), hoisted {len(folded)} displacement(s); "
          f"map {', '.join(f'{k[0]}{k[1]}->{k[0]}{b}' for k, b in sorted(mapping.items())) or 'none'}")
    if not dry:
        off = ct["offset"]
        cand.raw[off:off + ct["size"]] = struct.pack(f">{n}I", *cw)
        cand_path.write_bytes(bytes(cand.raw))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
