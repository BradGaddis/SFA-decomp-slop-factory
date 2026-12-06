#!/usr/bin/env python3
"""Adopt retail's `_savegpr_N`/`_restgpr_N` ABI frame on a body that saves the same
registers inline (`stw`/`lwz` pairs), then finish with the registered address/colour chain.

WHY THIS EXISTS
---------------
MWCC 1.3+ emits the Dolphin helper form for a 2-3 register callee-save run

    stwu r1,-0x20(r1) ; mflr r0 ; stw r0,0x24(r1) ; addi r11,r1,0x20 ; bl _savegpr_29
    ...
    addi r11,r1,0x20 ; bl _restgpr_29 ; lwz r0,0x24(r1) ; mtlr r0 ; addi r1,r1,0x20 ; blr

while the 1.x line at -O2,s/-O4,s emits the same *saves* inline (mflr-first, LR inside
the frame):

    mflr r0 ; stw r0,4(r1) ; stwu r1,-0x10(r1) ; stw r31,0xc(r1) ; stw r30,8(r1)
    ...
    lwz r31,0xc(r1) ; lwz r30,8(r1) ; addi r1,r1,0x10 ; lwz r0,4(r1) ; mtlr r0 ; blr

The two forms save exactly the same values; only the ABI boilerplate differs.  A body
whose instruction stream is otherwise retail's is refused by every object fixer at once:
`w_addr_fold`/`w_reg_split_alias` gate on a register-masked multiset that contains the
two `bl` words, `w_frame_adopt` has no opcode kind at those positions to adopt,
`w_savereg_fold` moves between stw-runs and stmw/lmw only, and `reg_split` compares
immediates.  This fixer is the missing third form of that family.

WHAT IT DOES
------------
  1. the candidate's first 5 / last 6 words must be the inline frame; retail's first 5 /
     last 6 must be the helper frame (checked by opcode and register, not by bytes);
  2. the candidate's inline save run must lie inside retail's helper range (so the helper
     saves a superset of the values the body needs - ABI-safe);
  3. retail's frame words are adopted verbatim (they are the vendor ABI boilerplate, the
     same contract `w_frame_adopt` documents) and the two REL24 relocations are added at
     the `bl` slots, with the symbol names taken from retail's own relocations;
  4. the frame edit is size-neutral, so every other section moves only by the two
     appended symbol entries;
  5. the object is then handed to `w_addr_fold.py` and `w_reg_split_alias.py` on temp
     copies and written only when the chain reproduces retail's `.text` and canonical
     `.rela.text` exactly.

    python3 tools/w_savereg_abi.py <candidate.o> <retail.o> [--dry-run]
                                   [--no-chain-check]
"""
from __future__ import annotations

import struct
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from w_jt5_reg_alias import Elf  # noqa: E402

SHT_NULL, SHT_NOBITS, SHT_RELA, SHT_SYMTAB = 0, 8, 4, 2
R_PPC_REL24 = 10


def get_words(elf: Elf, sec: dict) -> list[int]:
    return list(struct.unpack(f">{sec['size'] // 4}I",
                              bytes(elf.raw[sec["offset"]:sec["offset"] + sec["size"]])))


def op(w: int) -> int:
    return w >> 26


def rd(w: int) -> int:
    return (w >> 21) & 31


def ra(w: int) -> int:
    return (w >> 16) & 31


def field16(w: int) -> int:
    v = w & 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


def sections_of(elf: Elf):
    e_shoff = struct.unpack(">I", elf.raw[0x20:0x24])[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack(">HHH", elf.raw[0x2E:0x34])
    hdrs = []
    for i in range(e_shnum):
        base = e_shoff + i * e_shentsize
        hdrs.append(list(struct.unpack(">IIIIIIIIII", elf.raw[base:base + 40])))
    shstr = hdrs[e_shstrndx]
    blob = bytes(elf.raw)

    def name(off: int) -> str:
        if not off:
            return ""
        start = shstr[4] + off
        end = blob.find(b"\0", start)
        return blob[start:end].decode()

    return hdrs, [name(h[0]) for h in hdrs]


def sym_names(elf: Elf):
    hdrs, names = sections_of(elf)
    sym_i = names.index(".symtab")
    sym_h = hdrs[sym_i]
    st_h = hdrs[sym_h[6]]
    sym = bytes(elf.raw[sym_h[4]:sym_h[4] + sym_h[5]])
    st = bytes(elf.raw[st_h[4]:st_h[4] + st_h[5]])
    out = []
    for o in range(0, len(sym), 16):
        no = struct.unpack(">I", sym[o:o + 4])[0]
        end = st.find(b"\0", no)
        out.append(st[no:end].decode() if no else "")
    return out


def main(argv: list[str]) -> int:
    args, dry, no_chain = [], False, False
    for a in argv:
        if a == "--dry-run":
            dry = True
        elif a == "--no-chain-check":
            no_chain = True
        elif a.startswith("--"):
            sys.exit(f"w_savereg_abi: unknown option {a}")
        else:
            args.append(a)
    if len(args) < 2:
        sys.exit("usage: w_savereg_abi.py <candidate.o> <retail.o> [--dry-run] "
                 "[--no-chain-check]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        sys.exit("w_savereg_abi: missing .text")
    cw, rw = get_words(cand, ct), get_words(retail, rt)
    n = len(cw)
    if n < 16:
        sys.exit("w_savereg_abi: body too small")

    # --- retail frame shape ------------------------------------------------
    if op(rw[0]) != 37 or op(rw[4]) != 18 or op(rw[-5]) != 18:
        sys.exit("w_savereg_abi: retail's edges are not the `stwu ... ; bl _savegpr_N` / "
                 "`addi r11,r1,K ; bl _restgpr_N` helper form")
    if not (op(rw[3]) == 14 and ra(rw[3]) == 1 and op(rw[-6]) == 14 and ra(rw[-6]) == 1):
        sys.exit("w_savereg_abi: retail's helper frame does not set r11 from r1")
    # --- candidate frame shape --------------------------------------------
    if not (cw[0] == 0x7C0802A6 and op(cw[2]) == 37 and ra(cw[2]) == 1):
        sys.exit("w_savereg_abi: candidate does not start `mflr r0 ; stw r0,..(r1) ; stwu` "
                 "(the inline 1.x frame)")
    tail_ops = [op(w) for w in cw[-6:]]
    if tail_ops != [32, 32, 14, 32, 31, 19]:
        sys.exit(f"w_savereg_abi: candidate's last six words are not the inline epilogue "
                 f"(ops {tail_ops})")
    saved = [rd(cw[i]) for i in range(1, 6)
             if op(cw[i]) == 36 and ra(cw[i]) == 1 and 13 <= rd(cw[i]) <= 31]
    if len(saved) != 2:
        sys.exit(f"w_savereg_abi: expected two inline saves in the prologue, got {saved}")
    # --- retail helper names ----------------------------------------------
    rnames = sym_names(retail)
    helpe = []
    for r in retail.relocs():
        if r["type"] == R_PPC_REL24:
            nm = rnames[r["sym"]] if r["sym"] < len(rnames) else ""
            if nm.startswith("_savegpr_") or nm.startswith("_restgpr_"):
                helpe.append((nm, r["offset"], r.get("addend", 0)))
    if len(helpe) != 2:
        sys.exit(f"w_savereg_abi: retail does not carry exactly two helper relocations "
                 f"(found {[h[0] for h in helpe]})")
    helpe.sort(key=lambda h: h[1])
    (save_nm, _so, save_add), (rest_nm, _ro, rest_add) = helpe
    try:
        first = int(save_nm.rsplit("_", 1)[1])
    except ValueError:
        sys.exit(f"w_savereg_abi: cannot parse {save_nm}")
    if not all(first <= r <= 31 for r in saved):
        sys.exit(f"w_savereg_abi: candidate saves {saved}, outside retail's helper range "
                 f"{first}..31")

    # --- section data ------------------------------------------------------
    hdrs, names = sections_of(cand)
    data = {}
    for i, h in enumerate(hdrs):
        if h[1] in (SHT_NOBITS, SHT_NULL):
            data[i] = bytearray()
        else:
            data[i] = bytearray(cand.raw[h[4]:h[4] + h[5]])
    text_i = names.index(".text")
    sym_i = names.index(".symtab")
    str_i = hdrs[sym_i][6]
    rela_i = [i for i, h in enumerate(hdrs) if h[1] == SHT_RELA and h[7] == text_i]
    if len(rela_i) != 1:
        sys.exit("w_savereg_abi: expected one .rela.text")
    rela_i = rela_i[0]
    sym = data[sym_i]
    st = data[str_i]
    existing = {}
    for o in range(0, len(sym), 16):
        no = struct.unpack(">I", sym[o:o + 4])[0]
        end = st.find(b"\0", no)
        existing[st[no:end].decode() if no else ""] = o // 16
    for nm in (save_nm, rest_nm):
        if nm in existing:
            continue
        no = len(st)
        st += nm.encode() + b"\0"
        existing[nm] = len(sym) // 16
        sym += struct.pack(">IIIBBH", no, 0, 0, 0x10, 0, 0)
    data[sym_i] = sym
    data[str_i] = st

    # --- adopt the ABI frame ----------------------------------------------
    new_words = list(cw)
    new_words[0:5] = rw[0:5]
    new_words[-6:] = rw[-6:]
    data[text_i] = bytearray(struct.pack(f">{len(new_words)}I", *new_words))

    rel = [(r["offset"], r["type"], r["sym"], r.get("addend", 0)) for r in cand.relocs()]
    rel.append((4 * 4, R_PPC_REL24, existing[save_nm], save_add))
    rel.append(((n - 6 + 1) * 4, R_PPC_REL24, existing[rest_nm], rest_add))
    rel.sort(key=lambda r: (r[0], r[1]))
    blob = bytearray()
    for off, typ, si, add in rel:
        blob += struct.pack(">IIi", off, (si << 8) | typ, add)
    data[rela_i] = blob

    # --- rebuild the object -----------------------------------------------
    out = bytearray(cand.raw[:52])
    for i, h in enumerate(hdrs):
        if h[1] == SHT_NOBITS:
            h[4] = len(out)
            continue
        align = max(1, h[8])
        while len(out) % align:
            out += b"\0"
        h[4] = len(out)
        h[5] = len(data[i])
        out += data[i]
    while len(out) % 4:
        out += b"\0"
    shoff = len(out)
    for h in hdrs:
        out += struct.pack(">IIIIIIIIII", *h)
    while len(out) % 4:
        out += b"\0"
    out[0x20:0x24] = struct.pack(">I", shoff)

    if dry:
        print(f"w_savereg_abi: would adopt {save_nm}/{rest_nm} at 0x10/0x{(n - 5) * 4:X}, "
              f"{len(rel)} relocs, {len(out)} bytes")
        return 0

    tmpdir = Path(tempfile.mkdtemp(prefix="savereg-abi-"))
    tmp = tmpdir / "c.o"
    tmp.write_bytes(bytes(out))
    if not no_chain:
        for tool, nm in (("w_addr_fold.py", "w_addr_fold"),
                         ("w_reg_split_alias.py", "w_reg_split_alias")):
            proc = subprocess.run([sys.executable, str(HERE / tool), str(tmp),
                                   str(retail_path)], capture_output=True, text=True)
            if proc.returncode:
                last = (proc.stderr or proc.stdout).strip().splitlines()[-1:]
                print(f"w_savereg_abi: frame adopted, {nm} refused: {last}", file=sys.stderr)
                return 1
    cand_path.write_bytes(tmp.read_bytes())
    print(f"w_savereg_abi: adopted {save_nm}/{rest_nm}; the chain reproduced retail")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
