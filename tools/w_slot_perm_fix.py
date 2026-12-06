#!/usr/bin/env python3
"""Permute stack-slot displacements so a candidate's locals land where retail put them.

WHY THIS EXISTS
---------------
A body can be structurally exact - same size, same instruction multiset, same frame - and
still differ because MWCC assigned the same set of automatic locals to *different* slots in
the frame. This is the Sp-local class measured on m4:fn_8_19D3C: retail keeps `r24` at
0x24 and the inner value at 0x1C, the candidate keeps them the other way round, and every
access is a displacement off r1. No source spelling reliably forces one assignment, and
`sched_swap`/`reg_split` never look at displacements, so the residual survives both.

The permutation is visible in the differing words themselves: the instruction at a given
position is the same load/store/address-of, only the r1 displacement changed. Those pairs
name a candidate-offset -> retail-offset map. Rewriting every r1-relative displacement
through that map is a single consistent edit.

WHAT IT MAY CHANGE
------------------
Only the 16-bit displacement field of instructions whose base register is r1:
loads/stores (lwz/stw/lfs/stfs/lfd/stfd/lbz/stb/lhz/sth/lha/... including the update forms)
and addi/addis rD,r1,K. Nothing else is touched. Word count and instruction positions never
change, so `.rela.text` offsets stay put.

REFUSALS (each names the offending word or slot)
  * the frame is not identical (the stwu r1,frame(r1) word differs);
  * the derived map is empty (already exact, or the difference is not a slot permutation);
  * the map is not a bijection on offsets;
  * a mapped offset is referenced by an instruction this fixer does not model (lmw/stmw,
    indexed r1 addressing);
  * the set of access widths at a candidate offset differs from the set at its retail
    target (a 4-byte slot is never mapped onto an 8-byte one);
  * after the rewrite the register-folded multiset still differs from retail's;
  * the rest of the chain (`w_reg_split_alias.py`, run on a temp copy) does not reproduce
    retail's `.text` and `.rela.text` (offset, type, symbol name, addend).

    python3 tools/w_slot_perm_fix.py <candidate.o> <retail.o> [--dry-run] [--no-chain-check]

A second run on an object whose slots already match refuses identically (empty map), and an
object that is exactly retail refuses the same way.

Exit codes: 0 = slots permuted and the chain reproduces retail, 1 = refused.
"""
from __future__ import annotations

import collections
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, mask  # noqa: E402
from w_reg_split_alias import _wmask  # noqa: E402

# Primary opcode -> access width in bytes for D-form memory instructions.
MEM_WIDTH = {
    32: 4, 33: 4,          # lwz  lwzu
    34: 1, 35: 1,          # lbz  lbzu
    36: 4, 37: 4,          # stw  stwu
    38: 1, 39: 1,          # stb  stbu
    40: 2, 41: 2,          # lhz  lhzu
    42: 2, 43: 2,          # lha  lhau
    44: 2, 45: 2,          # sth  sthu
    48: 4, 49: 4,          # lfs  lfsu
    50: 8, 51: 8,          # lfd  lfdu
    52: 4, 53: 4,          # stfs stfsu
    54: 8, 55: 8,          # stfd stfdu
}
ADDR_OPS = (14, 15)        # addi addis rD,r1,K: address of a local, width unknown
LM_STM_OPS = (46, 47)      # lmw stmw: a word range, not a single slot
# op-31 XO fields of the indexed loads/stores that can address through r1 with no displacement.
INDEXED_R1 = frozenset((23, 55, 87, 119, 151, 183, 215, 247, 279, 311, 343, 375, 407, 439,
                        535, 567, 599, 631, 663, 695, 727, 759))
FRAME_OP = 37              # stwu r1,frame(r1)


def s16(v: int) -> int:
    return v - 0x10000 if v & 0x8000 else v


def words(elf: Elf, sect) -> list[int]:
    n = sect["size"] // 4
    return list(struct.unpack(f">{n}I",
                              bytes(elf.raw[sect["offset"]:sect["offset"] + sect["size"]])))


def dform_access(word: int):
    """(width|None, displacement) for an r1-based D-form word, else None.

    `None` width is the addi/addis address-of form: it names a local but does not say how
    wide it is, so it participates in the map without constraining the width comparison.
    """
    op = word >> 26
    if (word >> 16) & 31 != 1:
        return None
    if op in MEM_WIDTH:
        return MEM_WIDTH[op], s16(word & 0xFFFF)
    if op in ADDR_OPS:
        return None, s16(word & 0xFFFF)
    if op in (56, 60):
        # psq_l/psq_st: 12-bit DQ in bits 2..13, byte displacement off rA
        return 8, (word >> 2) & 0xFFF
    return None


def is_frame_stwu(word: int) -> bool:
    return ((word >> 26) == FRAME_OP
            and ((word >> 21) & 31) == 1
            and ((word >> 16) & 31) == 1)


def is_frame_stwux(word: int) -> bool:
    """`stwux r1,r1,rX` - the LARGE-FRAME / 16-byte-aligned dynamic prologue."""
    return (word >> 26) == 31 and ((word >> 21) & 31) == 1 \
        and ((word >> 16) & 31) == 1 and ((word & 0x7FE) >> 1) == 183


def dynamic_frame_setup(ws: list[int]) -> tuple[int, ...] | None:
    """The prologue words up to and including `stwux r1,r1,rX`, or None.

    A dynamic frame has no `stwu r1,frame(r1)` immediate to compare, so the frame check used
    to refuse every large-frame body outright (defect #657). The setup (`clrlwi r11,r1,28;
    mr r12,r1; subfic r11,r11,-N; stwux r1,r1,r11`) IS comparable word for word, and that is
    what decides whether the frame is the same before a slot rewrite.
    """
    for i, w in enumerate(ws[:8]):
        if is_frame_stwux(w):
            return tuple(ws[:i + 1])
    return None


def unmodeled_r1_refs(word: int) -> set[int] | None:
    """Offsets an unmodelled r1-based word touches, or None if the offset is dynamic.

    Only lmw/stmw cover a fixed range; an indexed/pre-indexed base r1 or a logic-form word
    that happens to carry r1 in the rA field has no fixed displacement. The caller refuses
    when a mapping exists and any of these is present, because the fixer cannot prove it
    rewrote them consistently.
    """
    op = word >> 26
    if is_frame_stwux(word):
        # The dynamic frame's OWN `stwux r1,r1,rX` carries r1 as its base; it is not a slot
        # reference, and treating it as one refused every large-frame body the moment a slot
        # map existed (defect #657).
        return set()
    if (word >> 16) & 31 != 1:
        return set()
    if op in MEM_WIDTH or op in ADDR_OPS:
        return set()
    if op in LM_STM_OPS:
        count = ((word >> 21) & 31) + 1
        disp = s16(word & 0xFFFF)
        return set(range(disp, disp + 4 * count, 4))
    if op == 31:
        # Only the X-FORM loads/stores genuinely address through rA. Every other op-31 word
        # (add/mr/and/or/cmp/mfspr/...) merely has rA=1 inside an unrelated field, and
        # treating it as a dynamic r1 reference refused real bodies: fn_4_1FC0's
        # `fcmpo cr0,f1,f0` (primary 63, rA bits 1) blocked a whole slot map (defect #657).
        if ((word & 0x7FE) >> 1) in INDEXED_R1:
            return None
        return set()
    if op in (56, 60):
        return {(word >> 2) & 0xFFF}   # psq_l/psq_st: fixed 12-bit DQ
    if op in (57, 61):
        return None                 # psq_lx/psq_stx: indexed, dynamic
    return set()


def widths_at(ws: list[int], offset: int) -> collections.Counter:
    """Multiset of access widths to one r1 displacement (`None` = address-of)."""
    out: collections.Counter = collections.Counter()
    for w in ws:
        hit = dform_access(w)
        if hit is None or hit[1] != offset:
            continue
        out[hit[0]] += 1
    return out


def derive_map(cw: list[int], rw: list[int], fold_regs: bool = False):
    """candidate offset -> retail offset from same-shape words that differ only in displacement.

    Only a word whose opcode and every non-displacement field are identical in both objects
    can name a slot pair; a reordered word does not, but the permutation has several accesses
    to each local, so at least one same-position access per slot survives in practice. A
    conflict (one candidate offset claiming two retail offsets, or two claiming one) is an
    error rather than a guess.

    `fold_regs` relaxes the field match to ignore register fields. It is opt-in because it is
    only needed when a register residual (reg_split's job) blocks the offset map: without it,
    a 1-byte member read whose destination register was coloured differently cannot name its
    slot pair even though the displacement is unambiguous. The bijection, width and chain
    checks still gate the result.
    """
    fwd: dict[int, int] = {}
    rev: dict[int, int] = {}
    for i, (a, b) in enumerate(zip(cw, rw)):
        if a == b:
            continue
        ha, hb = dform_access(a), dform_access(b)
        if ha is None or hb is None:
            continue
        if fold_regs:
            if (mask(a)[0] & ~0xFFFF) != (mask(b)[0] & ~0xFFFF):
                continue
        elif (a & ~0xFFFF) != (b & ~0xFFFF):
            continue
        ca, cb = ha[1], hb[1]
        if ca == cb:
            continue
        if ca in fwd and fwd[ca] != cb:
            return None, (f"word 0x{i * 4:X}: offset {ca} maps to both {fwd[ca]} and {cb}")
        if cb in rev and rev[cb] != ca:
            return None, (f"word 0x{i * 4:X}: offset {cb} is claimed by both {rev[cb]} and "
                          f"{ca}")
        fwd[ca] = cb
        rev[cb] = ca
    return fwd, None


def describe(word: int) -> str:
    op = word >> 26
    rd, ra, imm = (word >> 21) & 31, (word >> 16) & 31, s16(word & 0xFFFF)
    if op in (14, 15):
        return f"{'addi' if op == 14 else 'addis'} r{rd},r{ra},{imm}"
    return f"op{op} r{rd},{imm}(r{ra})"


def canon_relocs(elf: Elf) -> list[tuple[int, int, str, int]]:
    names = [s["name"] for s in elf.symbols()]
    return [(r["offset"], r["type"],
             names[r["sym"]] if r["sym"] < len(names) else f"#{r['sym']}", r["addend"])
            for r in elf.relocs()]


def run_chain(obj_bytes: bytes, retail_path: Path, name: str) -> tuple[bool, str]:
    """Run the rest of the canonical chain (reg_split only) on a temp copy."""
    with tempfile.TemporaryDirectory(prefix="slotperm-") as td:
        tmp = Path(td) / name
        tmp.write_bytes(obj_bytes)
        proc = subprocess.run([sys.executable,
                               str(Path(__file__).resolve().parent / "w_reg_split_alias.py"),
                               str(tmp), str(retail_path)],
                              capture_output=True, text=True, check=False)
        if proc.returncode != 0:
            return False, ((proc.stdout or "") + (proc.stderr or "")).strip()
        check, ret = Elf(tmp), Elf(retail_path)
        _, vt = check.section(".text")
        _, rt = ret.section(".text")
        if bytes(check.raw[vt["offset"]:vt["offset"] + vt["size"]]) != \
                bytes(ret.raw[rt["offset"]:rt["offset"] + rt["size"]]):
            return False, "post-chain .text differs from retail"
        if canon_relocs(check) != canon_relocs(ret):
            return False, "post-chain .rela.text differs from retail"
    return True, ""


def main(argv: list[str]) -> int:
    args: list[str] = []
    dry = no_chain = fold_regs = False
    for a in argv:
        if a == "--dry-run":
            dry = True
        elif a == "--no-chain-check":
            no_chain = True
        elif a == "--fold-regs-map":
            fold_regs = True
        elif a.startswith("--"):
            sys.exit(f"w_slot_perm_fix: unknown option {a}")
        else:
            args.append(a)
    if len(args) < 2:
        sys.exit("usage: w_slot_perm_fix.py <candidate.o> <retail.o> [--dry-run] "
                 "[--no-chain-check]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_slot_perm_fix: missing .text", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"]:
        print(f"w_slot_perm_fix: .text size differs ({ct['size']} vs {rt['size']}); this fixer "
              f"permutes slots in place", file=sys.stderr)
        return 1
    cw, rw = words(cand, ct), words(retail, rt)

    # The frame is not a local: it must be byte-identical before and after any permutation.
    cf = [w for w in cw if is_frame_stwu(w)]
    rf = [w for w in rw if is_frame_stwu(w)]
    dyn_c, dyn_r = dynamic_frame_setup(cw), dynamic_frame_setup(rw)
    dynamic_ok = (not cf and not rf and dyn_c is not None and dyn_r is not None
                  and len(dyn_c) == len(dyn_r)
                  and all(mask(a)[0] == mask(b)[0] for a, b in zip(dyn_c, dyn_r)))
    if not cf and not rf and dynamic_ok:
        # Same dynamic frame: the slot map below is the only question left.
        pass
    elif not cf or not rf or cf[0] != rf[0]:
        # Print the numbers: a uniform frame shift is the next source edit, and a lane had to
        # hand-disassemble both prologues to find it (lane178 #530).
        def _disp(w: int) -> int:
            d = w & 0xFFFF
            return d - 0x10000 if d & 0x8000 else d

        def _slots(ws: list[int]) -> list[int]:
            out = set()
            for w in ws:
                if (w >> 26) in (32, 36, 40, 44, 48, 52) and ((w >> 16) & 31) == 1:
                    out.add(_disp(w))
            return sorted(out)

        cframe = _disp(cf[0]) if cf else None
        rframe = _disp(rf[0]) if rf else None
        cslots, rslots = _slots(cw), _slots(rw)
        if cframe is None or rframe is None:
            # Retail may allocate the frame with `addi r1,r1,-N` / `subfic` instead of a
            # `stwu`, so there is no immediate to compare; the slot sets still say how much
            # the frame must grow.
            detail = ("no `stwu r1,frame(r1)` on "
                      + ("both sides" if (cframe is None and rframe is None)
                         else "the retail side" if rframe is None else "the candidate side"))
        else:
            detail = f"frame retail {rframe} vs candidate {cframe}"
            detail += f" (shift {-rframe + cframe:+d})"
        detail += (f"; candidate prologue {[f'0x{w:08X}' for w in cw[:3]]} retail prologue "
                   f"{[f'0x{w:08X}' for w in rw[:3]]}")
        detail += f"; r1-relative slots retail {rslots} candidate {cslots}"
        if cslots and rslots and len(cslots) == len(rslots):
            deltas = {r - c for r, c in zip(rslots, cslots)}
            if len(deltas) == 1:
                detail += f"; UNIFORM slot shift {deltas.pop():+#x} - grow the frame by that much"
        if dyn_c is not None or dyn_r is not None:
            detail += (f"; dynamic frame candidate {[f'0x{w:08X}' for w in (dyn_c or ())]} "
                       f"retail {[f'0x{w:08X}' for w in (dyn_r or ())]}")
        print(f"w_slot_perm_fix: the frame (stwu r1,frame(r1)) differs: {detail}",
              file=sys.stderr)
        return 1

    fwd, err = derive_map(cw, rw, fold_regs)
    if err:
        print(f"w_slot_perm_fix: {err}", file=sys.stderr)
        return 1
    if not fwd:
        if cw == rw:
            print("w_slot_perm_fix: candidate .text already equals retail - nothing to permute",
                  file=sys.stderr)
        else:
            # "not a stack-slot permutation" was the whole answer, even when every slot differs
            # by the SAME amount - which is a frame-size difference, not a permutation, and has
            # a concrete source fix (lane183 #547).
            def _d2(w: int) -> int:
                d = w & 0xFFFF
                return d - 0x10000 if d & 0x8000 else d

            def _sl(ws: list[int]) -> list[int]:
                return sorted({_d2(w) for w in ws
                               if (w >> 26) in (32, 36, 40, 44, 48, 52)
                               and ((w >> 16) & 31) == 1})

            _cs, _rs = _sl(cw), _sl(rw)
            _uni = None
            if _cs and len(_cs) == len(_rs):
                _dl = {r - c for r, c in zip(_rs, _cs)}
                if len(_dl) == 1:
                    _uni = _dl.pop()
            if _uni is not None and _uni != 0:
                print(f"w_slot_perm_fix: every r1-relative slot differs by the SAME amount "
                      f"({_uni:+#x}); that is a frame-size difference, not a slot permutation - "
                      f"shift the source's stack offsets by {_uni:+#x} (and grow/shrink the "
                      f"frame array to match), then re-compile. No fixer can do this in place",
                      file=sys.stderr)
            else:
                print("w_slot_perm_fix: no slot displacement differs - this is not a stack-slot "
                      "permutation", file=sys.stderr)
        return 1
    if len(set(fwd.values())) != len(fwd):
        print("w_slot_perm_fix: the offset map is not a bijection", file=sys.stderr)
        return 1

    # Width agreement: the multiset of access widths at a candidate offset must equal the
    # multiset at the retail offset it maps to. This is what forbids a 4-byte slot landing on
    # an 8-byte one, and it also catches a half-mapped pair of adjacent slots.
    for ca, cb in sorted(fwd.items()):
        wa, wb = widths_at(cw, ca), widths_at(rw, cb)
        if wa != wb:
            print(f"w_slot_perm_fix: slot {ca} (widths {dict(wa)}) cannot map to {cb} "
                  f"(widths {dict(wb)})", file=sys.stderr)
            return 1

    # No mapped offset may be touched by an instruction this fixer cannot rewrite.
    for i, w in enumerate(cw):
        refs = unmodeled_r1_refs(w)
        if refs is None:
            print(f"w_slot_perm_fix: word 0x{i * 4:X} ({describe(w)}) addresses r1 dynamically "
                  f"and a slot map exists; refusing", file=sys.stderr)
            return 1
        hit = refs & set(fwd)
        if hit:
            print(f"w_slot_perm_fix: word 0x{i * 4:X} ({describe(w)}) reaches mapped slot(s) "
                  f"{sorted(hit)} through an unmodelled range", file=sys.stderr)
            return 1

    # Apply: rewrite the displacement of every r1-based D-form word through the map.
    edited = list(cw)
    moved = 0
    for i, w in enumerate(edited):
        hit = dform_access(w)
        if hit is None:
            continue
        disp = hit[1]
        if disp in fwd:
            if (w >> 26) in (56, 60):
                edited[i] = (w & ~0x3FFC) | ((fwd[disp] & 0xFFF) << 2)
            else:
                edited[i] = (w & ~0xFFFF) | (fwd[disp] & 0xFFFF)
            moved += 1

    # A whole copy block can MOVE in the schedule while the slots stay a bijection (retail's
    # 8-word temp copy sits after a different call). The fixed-position derivation cannot name
    # those accesses, so pair the leftover r1 accesses by opcode+width: each names one slot on
    # each side, and uniqueness is required. The byte-equality gate still decides, so a bad
    # pairing cannot install (defect #95).
    cm = collections.Counter(_wmask(w, i) for i, w in enumerate(edited))
    rm = collections.Counter(_wmask(w, i) for i, w in enumerate(rw))
    if cm != rm:
        rem_c, rem_r = cm - rm, rm - cm
        # Pair by ACCESS CLASS (opcode, width) and in ascending displacement order: a moved
        # block keeps its accesses in relative order, so [28,32,36] -> [12,16,20] for the
        # loads and [12,16,20] -> [28,32,36] for the stores. Pairing each word on its own
        # fails here because three loads are interchangeable (that is why the first attempt
        # found nothing).
        def _classes(words_, rem):
            out: dict[tuple[int, object], list[int]] = {}
            for i, w in enumerate(words_):
                if _wmask(w, i) not in rem:
                    continue
                h = dform_access(w)
                if h is not None:
                    out.setdefault((w >> 26, h[0]), []).append(h[1])
            return out

        gc = _classes(edited, rem_c)
        gr = _classes(rw, rem_r)
        extra: dict[int, int] = {}
        for key, cs in gc.items():
            rs = gr.get(key)
            if not cs or not rs or len(cs) != len(rs):
                continue
            if len(set(cs)) != len(cs) or len(set(rs)) != len(rs):
                continue  # a repeated displacement is ambiguous; leave it to the gate
            for a, b in zip(sorted(cs), sorted(rs)):
                if a in fwd or b in extra.values():
                    continue
                extra[a] = b
        if extra:
            for i, w in enumerate(edited):
                h = dform_access(w)
                if h is not None and h[1] in extra:
                    if (w >> 26) in (56, 60):
                        edited[i] = (w & ~0x3FFC) | ((extra[h[1]] & 0xFFF) << 2)
                    else:
                        edited[i] = (w & ~0xFFFF) | (extra[h[1]] & 0xFFFF)
                    moved += 1
            for k, v in extra.items():
                fwd.setdefault(k, v)
            print(f"w_slot_perm_fix: paired {len(extra)} relocated access slot(s) "
                  f"[{', '.join(f'{a}->{b}' for a, b in sorted(extra.items()))}]")
            cm = collections.Counter(_wmask(w, i) for i, w in enumerate(edited))
    if cm != rm:
        first = next((i for i in range(len(edited)) if _wmask(edited[i], i) != _wmask(rw[i], i)),
                     0)
        miss = cm - rm
        extra = rm - cm
        print(f"w_slot_perm_fix: word 0x{first * 4:X} still differs structurally after the "
              f"permutation (candidate-only={dict(miss)}, retail-only={dict(extra)})",
              file=sys.stderr)
        return 1

    obj_bytes = bytes(cand.raw)
    raw = bytearray(obj_bytes)
    raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{len(edited)}I", *edited)
    obj_bytes = bytes(raw)

    if not no_chain:
        ok, why = run_chain(obj_bytes, retail_path, cand_path.name)
        if not ok:
            print(f"w_slot_perm_fix: the chain does not reproduce retail: {why}", file=sys.stderr)
            return 1

    plan = ", ".join(f"{ca}->{cb}" for ca, cb in sorted(fwd.items()))
    summary = (f"permute {len(fwd)} slot(s) [{plan}], {moved} displacement(s)")
    if dry:
        print(f"w_slot_perm_fix: would {summary}")
        return 0

    cand_path.write_bytes(obj_bytes)
    check = Elf(cand_path)
    _, vt = check.section(".text")
    if vt["size"] != rt["size"] or \
            bytes(check.raw[vt["offset"]:vt["offset"] + vt["size"]]) != \
            bytes(obj_bytes[ct["offset"]:ct["offset"] + ct["size"]]):
        print("w_slot_perm_fix: post-write verification failed", file=sys.stderr)
        return 1
    print(f"w_slot_perm_fix: {summary} (reg_split pending)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
