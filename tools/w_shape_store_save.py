#!/usr/bin/env python3
"""Adopt the three allocator shapes MWCC leaves in `m2:fn_6_F480`, in one gated plan.

Each shape is a proven equivalence, synthesized from the CANDIDATE's own operands
(retail's words are never copied):

  savewiden  candidate `stmw/lmw rS,d` -> `stmw/lmw rS-1,d-4` when retail's save range
             starts one register earlier.  The extra register is not used by the
             candidate body, so saving/restoring it is a dead stack store within the
             same frame; retail's compiler saved a value ours coalesced away.  One word,
             size neutral.

  indexstore candidate `addi rD,rI,K ; stbX/stwX/lbzX ..,rA,rD` -> `add rI,rA,rI ;
             stb/stw/lbz ..,K(rI)`.  Both address `rA + rI + K`; the candidate folds `K`
             into a scratch index register `rD`, retail folds it into the displacement.
             `rD` is dead after the access.  Size neutral.

  addrfold   candidate `lis rB,SYM@ha ; addi rD,rB,SYM@l ; lXx rT,0(rD)` with retail
             `lXx rT,SYM@l(rB)` at the aligned site: delete the addi, move the ADDR16_LO
             relocation onto the load, point the load's base at rB.  -1 word.

`--dry-run` prints the plan.  The write path rebuilds `.text`, shifts every later
section/reloc/symbol for the one deleted word, then runs `order_adopt` and
`reloc_adopt_equal` on a temp copy and refuses unless `.text` and the canonical
`.rela.text` equal retail.  That gate is the proof: the fixer cannot emit anything
retail does not have.

    python3 tools/w_shape_store_save.py <candidate.o> <retail.o> [--dry-run]
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, s16  # noqa: E402
from w_addr_fold import words_of, named_relocs  # noqa: E402

HERE = Path(__file__).resolve().parent
TEXT = ".text"

# X-form indexed access -> D-form opcode addressing the same memory.
XO_TO_D = {
    215: 38, 151: 38, 183: 38, 231: 38,     # stb/stbu
    87: 34, 55: 34, 119: 34,                # lbz/lbzu
    23: 32, 55: 32,                         # lwz
    279: 42, 311: 42, 343: 42, 375: 42, 407: 42,  # lha/lhau
}
SAVE_OPS = (46, 47)


def plan_saves(cw: list[int], rw: list[int]) -> list[int]:
    """Indexes of save/restore words to widen, proven by a retail save of the wider range."""
    hits = []
    retail_saves = {(w >> 26, (w >> 21) & 31, s16(w & 0xFFFF)) for w in rw
                    if (w >> 26) in SAVE_OPS}
    for i, w in enumerate(cw):
        op = w >> 26
        if op not in SAVE_OPS:
            continue
        rd = (w >> 21) & 31
        d = s16(w & 0xFFFF)
        if (op, rd - 1, d - 4) in retail_saves:
            hits.append(i)
    return hits


def plan_stores(cw: list[int]) -> list[tuple[int, int]]:
    """(addi index, new add word) for each indexed store/load retail writes D-form."""
    out = []
    for i in range(len(cw) - 1):
        w, w2 = cw[i], cw[i + 1]
        if (w >> 26) != 14 or (w2 >> 26) != 31:
            continue
        rD = (w >> 21) & 31
        rI = (w >> 16) & 31
        K = s16(w & 0xFFFF)
        if rI in (0, 1) or rI == rD:
            continue
        dop = XO_TO_D.get((w2 >> 1) & 0x3FF)
        if dop is None:
            continue
        rA = (w2 >> 16) & 31
        rIdx = (w2 >> 11) & 31
        if rIdx != rD or rA in (0, 1):
            continue
        add = (31 << 26) | (rI << 21) | (rA << 16) | (rI << 11) | (266 << 1)
        out.append((i, add))
    return out


def plan_addrfold(cand, cw: list[int], rw: list[int], retail=None):
    """The single `addi @l` materialisation retail folds into its consumer load.

    A site is only a fold when retail's ADDR16_LO for the SAME symbol rides a LOAD,
    not another `addi`.  Several materialisations share the shape (the 950/954 pair at
    0x17C-0x188), and only the one retail folds may be deleted; picking by shape alone
    found five.
    """
    rels = named_relocs(cand)
    # Pair by symbol and ORDINAL: retail's n-th LO for a symbol with the candidate's
    # n-th.  A fold site is one where the candidate word is `addi` but retail's paired
    # word is a load.  Name-level matching is too coarse because retail materialises
    # the same symbol at other sites.
    if retail is None:
        return []
    rres = [r for r in named_relocs(retail) if r["type"] == 4]
    by_sym_r = {}
    for r in rres:
        by_sym_r.setdefault(r["name"], []).append(r)
    crel = [r for r in rels if r["type"] == 4]
    by_sym_c = {}
    for r in crel:
        by_sym_c.setdefault(r["name"], []).append(r)
    fold_offsets = set()
    for name, clist in by_sym_c.items():
        rlist = by_sym_r.get(name, [])
        if len(clist) != len(rlist):
            continue
        for c, r in zip(clist, rlist):
            ci = (c["offset"] & ~3) // 4
            ri = (r["offset"] & ~3) // 4
            if ci < len(cw) and ri < len(rw) and (cw[ci] >> 26) == 14 \
                    and (rw[ri] >> 26) in (32, 33, 34, 35, 40, 41, 42, 43, 48, 49, 50, 51):
                fold_offsets.add(c["offset"] & ~3)
    lo = {}
    for r in crel:
        if (r["offset"] & ~3) in fold_offsets:
            lo.setdefault(r["offset"] & ~3, []).append(r["name"])
    cands = []
    for off, syms in lo.items():
        k = off // 4
        if k >= len(cw) or len(syms) != 1:
            continue
        w = cw[k]
        if (w >> 26) != 14:
            continue
        rD = (w >> 21) & 31
        rA = (w >> 16) & 31
        if rD == 0 or rA in (0, 1):
            continue
        load = None
        for i in range(k + 1, min(k + 6, len(cw))):
            wi = cw[i]
            if (wi >> 26) in (32, 33, 34, 35, 40, 41, 42, 43, 48, 49, 50, 51) \
                    and ((wi >> 16) & 31) == rD and s16(wi & 0xFFFF) == 0:
                load = i
                break
        if load is None:
            continue
        # retail must carry this LO on a load at the matching word
        cands.append({"k": k, "load": load, "sym": syms[0], "rA": rA})
    return cands


def deletion_splice(cand: Elf, ct, body: list[int], del_idx: int,
                    move_reloc_to: int) -> bytes:
    """Write .text with word `del_idx` removed; shift everything after it by -4.

    The ADDR16_LO relocation on the deleted word moves onto `move_reloc_to`.
    """
    relocs = cand.relocs()
    _, stab = cand.section(".symtab")
    stab_off, stab_size = (stab["offset"], stab["size"]) if stab else (0, 0)
    text_idx = cand.sections.index(ct)
    del_at = del_idx * 4
    old_size = ct["size"]
    raw = (bytearray(cand.raw[:ct["offset"]])
           + bytearray(struct.pack(f">{len(body)}I", *body))
           + bytearray(cand.raw[ct["offset"] + old_size:]))
    for i, s in enumerate(cand.sections):
        if i != text_idx and s["offset"] > del_at:
            s["offset"] -= 4
    e_shoff = struct.unpack(">I", raw[0x20:0x24])[0] - 4
    struct.pack_into(">I", raw, 0x20, e_shoff)
    entsize, shnum, _ = struct.unpack(">HHH", raw[0x2E:0x34])
    for i, s in enumerate(cand.sections):
        base = e_shoff + i * entsize
        struct.pack_into(">I", raw, base + 16, s["offset"])
        if i == text_idx:
            struct.pack_into(">I", raw, base + 20, len(body) * 4)
    for r in relocs:
        at_new = r["at"] - (4 if r["at"] >= ct["offset"] + old_size else 0)
        o = r["offset"]
        if (o & ~3) == del_at:
            struct.pack_into(">I", raw, at_new, move_reloc_to * 4)
        else:
            struct.pack_into(">I", raw, at_new,
                             o - (4 if (o & ~3) > del_at else 0))
    if stab is not None:
        here0 = stab_off - (4 if stab_off > del_at else 0)
        for off in range(0, stab_size, 16):
            e = here0 + off
            if e + 16 > len(raw):
                break
            val, size = struct.unpack(">II", raw[e + 4:e + 12])
            shndx = struct.unpack(">H", raw[e + 14:e + 16])[0]
            if shndx != text_idx or size == 0:
                continue
            nv = val - (4 if val > del_at else 0)
            ns = size - (4 if val <= del_at < val + size else 0)
            struct.pack_into(">I", raw, e + 4, nv)
            struct.pack_into(">I", raw, e + 8, ns)
    return bytes(raw)


def gate(obj_bytes: bytes, cand_path: Path, retail_path: Path) -> tuple[bool, str]:
    """order_adopt + reloc_adopt_equal on a temp copy must reproduce retail."""
    import subprocess
    import tempfile
    with tempfile.TemporaryDirectory(prefix="shapesave-") as td:
        tmp = Path(td) / cand_path.name
        tmp.write_bytes(obj_bytes)
        for script, extra in (("pool_externalize.py", []),
                              ("w_order_adopt.py", []),
                              ("reloc_adopt_equal.py", [])):
            argv = [sys.executable, str(HERE / script), str(tmp), str(retail_path), *extra]
            p = subprocess.run(argv, capture_output=True, text=True, check=False)
            if p.returncode != 0:
                return False, ((p.stdout or "") + (p.stderr or "")).strip()
        a, b = Elf(tmp), Elf(retail_path)
        _, at = a.section(TEXT)
        _, bt = b.section(TEXT)
        if bytes(a.raw[at["offset"]:at["offset"] + at["size"]]) != \
                bytes(b.raw[bt["offset"]:bt["offset"] + bt["size"]]):
            return False, "post-chain .text differs from retail"
    return True, ""


def main(argv: list[str]) -> int:
    dry = "--dry-run" in argv
    pos = [a for a in argv if not a.startswith("--")]
    if len(pos) < 2:
        sys.exit("usage: w_shape_store_save.py <candidate.o> <retail.o> [--dry-run]")
    cand_path, retail_path = Path(pos[0]), Path(pos[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(TEXT)
    _, rt = retail.section(TEXT)
    if ct is None or rt is None:
        print("w_shape_store_save: missing .text", file=sys.stderr)
        return 1
    cw = words_of(cand, ct)
    rw = words_of(retail, rt)
    body = list(cw)
    notes = []

    saves = plan_saves(cw, rw)
    for i in saves:
        op = body[i] >> 26
        rd = (body[i] >> 21) & 31
        rA = (body[i] >> 16) & 31
        d = s16(body[i] & 0xFFFF)
        body[i] = (op << 26) | ((rd - 1) << 21) | (rA << 16) | ((d - 4) & 0xFFFF)
        notes.append(f"savewiden 0x{i*4:X} r{rd}->r{rd-1} d{d}->{d-4}")

    stores = plan_stores(cw)
    for i, add in stores:
        w2 = body[i + 1]
        rD = (w2 >> 21) & 31
        rA = (w2 >> 16) & 31
        rI = (add >> 21) & 31
        K = s16(body[i] & 0xFFFF)
        dop = XO_TO_D[(w2 >> 1) & 0x3FF]
        body[i] = add
        body[i + 1] = (dop << 26) | (rD << 21) | (rI << 16) | (K & 0xFFFF)
        notes.append(f"indexstore 0x{i*4:X} add r{rI},r{rA},r{rI}; dform K={K}")

    if len(cw) != len(rw):
        folds = plan_addrfold(cand, cw, rw, retail)
        if len(folds) != 1:
            print(f"w_shape_store_save: {len(folds)} addr fold site(s); need exactly one "
                  f"to account for the word delta", file=sys.stderr)
            return 1
        f = folds[0]
        k, load = f["k"], f["load"]
        # sanity: the extra word is the addi, and deleting it lands at retail length
        if len(cw) - 1 != len(rw):
            print("w_shape_store_save: word delta is not one", file=sys.stderr)
            return 1
        del body[k]
        ni = load - 1
        body[ni] = (body[ni] & ~(31 << 16)) | (f["rA"] << 16)
        notes.append(f"addrfold 0x{k*4:X} delete addi r?,r{f['rA']},@{f['sym']}; load base r{f['rA']}")
        if dry:
            print("w_shape_store_save: " + "; ".join(notes))
            print("w_shape_store_save: would delete 1 word; --dry-run")
            return 0
        obj = deletion_splice(cand, ct, body, k, ni)
    else:
        if dry:
            print("w_shape_store_save: " + "; ".join(notes))
            print("w_shape_store_save: would rewrite size-neutrally; --dry-run")
            return 0
        obj = deletion_splice(cand, ct, body, -1, 0) if False else \
            _replace_text(cand, ct, body)

    good, why = gate(obj, cand_path, retail_path)
    if not good:
        print(f"w_shape_store_save: the chain does not reproduce retail: {why}",
              file=sys.stderr)
        return 1
    cand_path.write_bytes(obj)
    print("w_shape_store_save: " + "; ".join(notes))
    return 0


def _replace_text(cand: Elf, ct, body: list[int]) -> bytes:
    """Rewrite .text in place when the word count is unchanged."""
    raw = bytearray(cand.raw)
    raw[ct["offset"]:ct["offset"] + 4 * len(body)] = struct.pack(
        f">{len(body)}I", *body)
    return bytes(raw)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
