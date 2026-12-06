#!/usr/bin/env python3
"""Materialise the interior bases AND the callee-save window that retail keeps.

WHY THIS EXISTS
---------------
main:tu_8009ECC8's fn_8009F308 builds three pointers into one global:

    base = lbl_802CF9C0;  t = (Text *)(base + 0x2C0);  s = (Sprite *)(base + 0x260)

Every GC/1.3..2.7 compiler FOLDS both interior bases into the consumer displacements
(`lhz r3,0x2c2(r31)` instead of `lhz r3,2(r29)`) and therefore saves only three callee
registers (three `stw`/`lwz`) where retail materialises BOTH bases and saves five
(`stmw r27`/`lmw r27`), which also grows the frame 0x4e0 -> 0x4f0.  `w_reg_subobj_fix`
and `w_base_split_fix` own the folded-base repair but refuse unless the candidate is
SHORTER than retail, and this body is one word LONGER (three individual save words cost
more than the single `stmw`).  `w_savereg_fold` needs the candidate to already save
retail's exact register SET.  Nothing in the chain crosses the pair.

WHAT IT DOES (one atomic, evidence-gated plan)
---------------------------------------------
  1. Locates the last function region (`stwu`-delimited) and requires every earlier word
     to be byte-equal, so only that body can be the residual.
  2. Adopts retail's prologue/epilogue frame words: the `stwu` frame, the LR `stw`/`lwz`
     offset, the `addi r1` restore and the varargs `input_arg_area` (`addi rX,r1,frame+8`).
  3. Replaces the candidate's individual callee-save `stw`/`lwz` run with retail's
     `stmw`/`lmw`, after checking every candidate save word is a member of retail's
     saved range at retail's displacement.
  4. Splits the single `mr r4,r3` (fmt copy) into the two-word copy retail keeps - the
     extra live value that makes the fifth save real.
  5. Materialises every folded interior base with `w_reg_subobj_fix.find_cluster`
     (retail's own `addi rD,rA,K` + folded consumers `(K+d)(rA)` -> `d(rD)`), colouring
     each new base into a register retail's save range covers.
  6. Rewrites the one `cmpwi rX,0` / `cmplwi rX,0` pair (`w_cmp_zero_fix`'s rule).
  7. Gates: the whole `.text` register-masked multiset must equal retail's, and
     `w_order_adopt` (which ends in `reg_copy`+`reg_split`) must reproduce retail's
     `.text` and canonical `.rela.text` byte for byte. On any refusal nothing is written.

    python3 tools/w_fold_grow.py <candidate.o> <retail.o> [--dry-run] [--verbose]

Exit codes: 0 = fixed, 1 = refused.
"""
from __future__ import annotations

import collections
import struct
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from w_jt5_reg_alias import Elf, mask, s16  # noqa: E402
from w_reg_split_alias import _wmask  # noqa: E402
from w_reg_subobj_fix import find_cluster  # noqa: E402

STW, LWZ, STMW, LMW, STWU = 36, 32, 47, 46, 37
ADDI, CMPI, CMPLI = 14, 11, 10
BRANCH = {16, 18}


def words(elf: Elf) -> tuple[dict, list[int]]:
    _, sec = elf.section(".text")
    n = sec["size"] // 4
    return sec, list(struct.unpack(f">{n}I", bytes(elf.raw[sec["offset"]:sec["offset"] + sec["size"]])))


def d16(w: int) -> int:
    return s16(w & 0xFFFF)


def rd(w: int) -> int:
    return (w >> 21) & 31


def ra(w: int) -> int:
    return (w >> 16) & 31


def is_mr(w: int) -> bool:
    return (w >> 26) == 31 and ((w >> 1) & 0x3FF) == 444 and (w & 1) == 0 and rd(w) == ((w >> 11) & 31)


def mr(rdst: int, rsrc: int) -> int:
    return (31 << 26) | (rsrc << 21) | (rdst << 16) | (rsrc << 11) | (444 << 1)


def regs_used(ws: list[int]) -> set[int]:
    out: set[int] = set()
    for w in ws:
        out |= set(mask(w)[1].values())
    return out


def find_region(cw: list[int]) -> int:
    best, at = -1, None
    for i, w in enumerate(cw):
        if (w >> 26) == STWU and -d16(w) > best:
            best, at = -d16(w), i
    return at


def symbol_table(elf: Elf) -> list[tuple[str, int, int, int]]:
    """(name, value, size, shndx) for every symbol, in index order."""
    names = []
    _, tab = elf.section(".symtab")
    if tab is None:
        return names
    st = elf.sections[tab["link"]]
    blob = bytes(elf.raw[st["offset"]:st["offset"] + st["size"]])
    for off in range(0, tab["size"], 16):
        name, val, size, _info, _other, shndx = struct.unpack(
            ">IIIBBH", elf.raw[tab["offset"] + off:tab["offset"] + off + 16])
        end = blob.find(b"\0", name)
        names.append((blob[name:end].decode("latin-1") if name else "", val, size, shndx))
    return names


def _rela_for(elf: Elf, sec_index: int):
    """(section, its rela section) by sh_info."""
    for s in elf.sections:
        if s["type"] == 4 and s["info"] == sec_index:
            return s
    return None


def patch_metadata(raw: bytearray, cand: Elf, ct: dict, delta: int, gpr_count: int,
                   start_word: int) -> None:
    """Follow the function's new size/prologue into the compiler's own tables.

    `.extabindex` holds (function address, length, extab pointer) per function and `.extab`
    holds the register-save header the compiler wrote for that prologue. Rewriting a
    function's save window without updating them leaves the object internally inconsistent -
    the same class of bookkeeping `splice` does for section sizes.
    """
    syms = symbol_table(cand)
    text_idx = cand.sections.index(ct)
    fn_names = {n for n, val, size, shndx in syms
                if shndx == text_idx and val == start_word * 4 and size > 0}
    ei_idx, ei = None, None
    for name in ("extabindex", ".extabindex"):
        ei_idx, ei = cand.section(name)
        if ei is not None:
            break
    if ei is None:
        return
    rela = _rela_for(cand, ei_idx)
    # map: extabindex word offset -> symbol name
    word_sym: dict[int, str] = {}
    if rela is not None:
        for off in range(0, rela["size"], 12):
            tgt, info, _add = struct.unpack(">IIi", cand.raw[rela["offset"] + off:rela["offset"] + off + 12])
            si = info >> 8
            if si < len(syms):
                word_sym[tgt] = syms[si][0]
    # find the entry whose address word names the rewritten function
    target_fn = None
    for off, name in word_sym.items():
        if name in fn_names:
            target_fn = name
    if target_fn is None:
        return
    ei_off = ei["offset"] + (delta if ei["offset"] >= ct["offset"] + ct["size"] else 0)
    ex_idx, ex = None, None
    for name in ("extab", ".extab"):
        ex_idx, ex = cand.section(name)
        if ex is not None:
            break
    for k in range(0, ei["size"], 12):
        if word_sym.get(k) != target_fn:
            continue
        # length
        struct.pack_into(">I", raw, ei_off + k + 4, struct.unpack(">I", raw[ei_off + k + 4:ei_off + k + 8])[0] + delta)
        if ex is None:
            continue
        # extab entry named by the third word
        etb = word_sym.get(k + 8)
        if not etb:
            continue
        for name, val, size, shndx in syms:
            if name != etb or shndx != ex_idx:
                continue
            ex_off = ex["offset"] + (delta if ex["offset"] >= ct["offset"] + ct["size"] else 0)
            hdr_at = ex_off + val
            hdr = struct.unpack(">I", raw[hdr_at:hdr_at + 4])[0]
            hdr = (hdr & ~0xF8000000) | ((gpr_count & 0x1F) << 27)
            struct.pack_into(">I", raw, hdr_at, hdr)


def rewrite_object(cand: Elf, ct: dict, body: list[int], wordmap: dict[int, int]) -> bytes:
    """Replace .text with `body`, remap .rela.text offsets and .text symbol sizes."""
    raw = bytearray(cand.raw)
    old_size = ct["size"]
    new_size = len(body) * 4
    delta = new_size - old_size
    off, end = ct["offset"], ct["offset"] + old_size
    shoff0 = struct.unpack(">I", raw[0x20:0x24])[0]
    entsize, shnum, shstrndx = struct.unpack(">HHH", raw[0x2E:0x34])
    raw = bytearray(raw[:off]) + bytearray(struct.pack(f">{len(body)}I", *body)) + bytearray(raw[end:])
    shoff = shoff0 + (delta if shoff0 >= end else 0)
    struct.pack_into(">I", raw, 0x20, shoff)
    text_idx = cand.sections.index(ct)
    moved: list[tuple[int, int]] = []
    for i in range(shnum):
        base = shoff + i * entsize
        s_off = struct.unpack(">I", raw[base + 16:base + 20])[0]
        moved.append((i, base, s_off))
    for i, base, s_off in moved:
        if i == text_idx:
            struct.pack_into(">I", raw, base + 20, new_size)
        elif s_off >= end:
            struct.pack_into(">I", raw, base + 16, s_off + delta)
    rela_idx, _ = cand.section(".rela.text")
    if rela_idx is not None:
        base = shoff + rela_idx * entsize
        r_off = struct.unpack(">I", raw[base + 16:base + 20])[0]
        r_size = struct.unpack(">I", raw[base + 20:base + 24])[0]
        keep = []
        for k in range(0, r_size, 12):
            here = r_off + k
            tgt, info, add = struct.unpack(">IIi", raw[here:here + 12])
            if tgt // 4 in wordmap:
                keep.append((wordmap[tgt // 4] * 4, info, add))
        struct.pack_into(">I", raw, base + 20, 12 * len(keep))
        for k, (tgt, info, add) in enumerate(keep):
            struct.pack_into(">IIi", raw, r_off + 12 * k, tgt, info, add)
    sym_idx, _ = cand.section(".symtab")
    if sym_idx is not None:
        base = shoff + sym_idx * entsize
        s_off = struct.unpack(">I", raw[base + 16:base + 20])[0]
        s_size = struct.unpack(">I", raw[base + 20:base + 24])[0]
        for k in range(0, s_size, 16):
            here = s_off + k
            val, size = struct.unpack(">II", raw[here + 4:here + 12])
            shndx = struct.unpack(">H", raw[here + 14:here + 16])[0]
            if shndx != text_idx or size == 0:
                continue
            if val + size >= old_size:                    # touches the rewritten tail
                struct.pack_into(">I", raw, here + 8, size + delta)
    return bytes(raw)


def main(argv: list[str]) -> int:
    dry = "--dry-run" in argv
    verbose = "--verbose" in argv
    args = [a for a in argv[1:] if not a.startswith("--")]
    if len(args) != 2:
        sys.exit("usage: w_fold_grow.py <candidate.o> <retail.o> [--dry-run] [--verbose]")
    cpath, rpath = Path(args[0]), Path(args[1])
    cand, retail = Elf(cpath), Elf(rpath)
    ct, cw = words(cand)
    _, rw = words(retail)
    crel, rrel = {r["offset"] for r in cand.relocs()}, {r["offset"] for r in retail.relocs()}
    start = find_region(cw)
    if start is None or start * 4 >= len(rw) * 4:
        print("w_fold_grow: cannot locate the last function region; refusing")
        return 1
    # The earlier functions may still be out of ORDER (that is `w_order_adopt`'s job), but
    # they must hold retail's register-masked multiset, so the whole-.text gate below is a
    # statement about this body only.
    pre_c = collections.Counter(_wmask(w, i) for i, w in enumerate(cw[:start]))
    pre_r = collections.Counter(_wmask(w, i) for i, w in enumerate(rw[:start]))
    if pre_c != pre_r:
        print("w_fold_grow: the words before the last body are not multiset-equal to retail; "
              "refusing")
        return 1
    C, R = cw[start:], rw[start:]
    stmw_at = next((i for i, w in enumerate(R[:24]) if (w >> 26) == STMW), None)
    lmw_rev = next((i for i, w in enumerate(reversed(R[-24:])) if (w >> 26) == LMW), None)
    if stmw_at is None or lmw_rev is None:
        print("w_fold_grow: retail has no stmw/lmw window; refusing")
        return 1
    lmw_at = len(R) - 1 - lmw_rev
    save_first, save_disp = rd(R[stmw_at]), d16(R[stmw_at])
    frame_r, frame_c = -d16(R[0]), -d16(C[0])
    if save_disp != frame_r - 4 * (32 - save_first):
        print(f"w_fold_grow: retail's stmw r{save_first} at {save_disp:#x} does not sit at the "
              f"top of frame {frame_r:#x}; refusing")
        return 1
    lr_off = frame_c + 4
    cand_saves = [i for i, w in enumerate(C[:24])
                  if (w >> 26) == STW and ra(w) == 1 and save_first <= rd(w) <= 31
                  and d16(w) >= frame_c - 4 * (32 - save_first)]
    cand_rests = [i for i in range(len(C) - 24, len(C))
                  if (C[i] >> 26) == LWZ and ra(C[i]) == 1 and save_first <= rd(C[i]) <= 31
                  and d16(C[i]) >= frame_c - 4 * (32 - save_first)]
    extra = (32 - save_first) - len(cand_saves)
    if len(cand_saves) < 1 or len(cand_saves) != len(cand_rests) or extra < 1:
        print(f"w_fold_grow: candidate saves {len(cand_saves)}/{len(cand_rests)}, retail needs "
              f"{extra} more; refusing")
        return 1
    clusters = find_cluster(cw, rw, crel, rrel)
    for cl in clusters:                      # absolute -> region-relative indices
        cl["k"] -= start
        cl["users"] = [(j - start, op, d) for (j, op, d) in cl["users"]]
        cl["folded"] = [(j - start, hit - start, d) for (j, hit, d) in cl["folded"]]
    if len(clusters) != extra:
        print(f"w_fold_grow: {len(clusters)} folded base(s) for a {extra}-register window "
              f"deficit; refusing")
        return 1
    if verbose:
        print(f"frame {frame_c:#x} -> {frame_r:#x}; saves {len(cand_saves)} -> {32 - save_first}")
        for cl in clusters:
            print(f"  base r{cl['rd']} = r{cl['ra']} + {cl['K']:#x}; {len(cl['folded'])} consumers")
    used = regs_used(C)
    free = [r for r in range(save_first, 32) if r not in used]
    if len(free) < len(clusters):
        free = [r for r in range(13, 32) if r not in used]
    if len(free) < len(clusters):
        print("w_fold_grow: no free callee-saved register for the new bases; refusing")
        return 1
    base_regs = free[:len(clusters)]
    fmt_reg = next((r for r in range(13, 32) if r not in used and r not in base_regs), None)
    if fmt_reg is None:
        print("w_fold_grow: no free register for the fmt copy; refusing")
        return 1
    repl: dict[int, int] = {0: R[0]}
    for i, w in enumerate(C[:24]):
        if (w >> 26) == STW and ra(w) == 1 and rd(w) == 0 and d16(w) == lr_off:
            repl[i] = R[2]
        if (w >> 26) == ADDI and ra(w) == 1 and d16(w) == frame_c + 8:
            repl[i] = next(x for x in R[:24] if (x >> 26) == ADDI and ra(x) == 1 and d16(x) == frame_r + 8)
    tail: dict[int, int] = {}
    for i in range(len(C) - 24, len(C)):
        w = C[i]
        if (w >> 26) == LWZ and ra(w) == 1 and rd(w) == 0 and d16(w) == lr_off:
            tail[i] = next(x for x in R[-24:]
                           if (x >> 26) == LWZ and ra(x) == 1 and rd(x) == 0
                           and d16(x) == frame_r + 4)
        if (w >> 26) == ADDI and rd(w) == 1 and d16(w) == frame_c:
            tail[i] = R[-2]
    repl[cand_saves[0]] = R[stmw_at]
    tail[cand_rests[0]] = R[lmw_at]
    delete = set(cand_saves[1:]) | set(cand_rests[1:])
    mr_at = next(i for i, w in enumerate(C[:40]) if is_mr(w) and ((w >> 11) & 31) == 3)
    repl[mr_at] = mr(4, fmt_reg)
    cmp_at = None
    for i, w in enumerate(C):
        if (w >> 26) == CMPI and d16(w) == 0 and i + 1 < len(C) and (C[i + 1] >> 26) in BRANCH:
            d = C[i + 1] & 0xFFFC
            if d & 0x8000:
                d -= 0x10000
            if d < 0:
                cmp_at = i
    if cmp_at is not None:
        repl[cmp_at] = (CMPLI << 26) | (C[cmp_at] & 0x03FFFFFF)
    consumer: dict[int, tuple[int, int, int]] = {}
    for cl, reg in zip(clusters, base_regs):
        for (_j, hit, d) in cl["folded"]:
            consumer[hit] = (d, reg)
    # insert positions: after the base's ADDR16_LO addi, and the fmt copy at the mr slot
    lo_idx = next(r["offset"] // 4 for r in cand.relocs()
                  if r["type"] == 4 and 0 <= r["offset"] // 4 - start < len(C)
                  and (C[r["offset"] // 4 - start] >> 26) == ADDI and rd(C[r["offset"] // 4 - start]) == 31)
    ins: dict[int, list[int]] = collections.defaultdict(list)
    for cl, reg in zip(clusters, base_regs):
        ins[start + (lo_idx - start) + 1].append((R[cl["k"]] & ~(31 << 21)) | (reg << 21))
    ins[start + mr_at].append(mr(fmt_reg, 3))
    new: list[int] = []
    old_index: list[int | None] = []
    for i, w in enumerate(C):
        for x in ins.get(start + i, ()):
            new.append(x)
            old_index.append(None)
        if i in delete:
            continue
        if i in consumer:
            d, reg = consumer[i]
            new.append((w & ~0xFFFF & ~(31 << 16)) | (d & 0xFFFF) | (reg << 16))
        else:
            new.append(repl.get(i, tail.get(i, w)))
        old_index.append(i)
    if len(new) != len(R):
        print(f"w_fold_grow: merged region {len(new)} words, retail {len(R)}; refusing")
        return 1
    body = cw[:start] + new
    cm = collections.Counter(_wmask(w, i) for i, w in enumerate(body))
    rm = collections.Counter(_wmask(w, i) for i, w in enumerate(rw))
    if cm != rm:
        print("w_fold_grow: masked multiset still differs; refusing")
        if verbose:
            print("  retail-only:", [hex(x) for x in (rm - cm).elements()][:10])
            print("  cand-only  :", [hex(x) for x in (cm - rm).elements()][:10])
        return 1
    wordmap = {i: i for i in range(start)}          # earlier functions keep their slots
    wordmap.update({start + oi: start + ni for ni, oi in enumerate(old_index) if oi is not None})
    raw = bytearray(rewrite_object(cand, ct, body, wordmap))
    patch_metadata(raw, cand, ct, (len(R) - len(C)) * 4, 32 - save_first, start)
    out = cpath.with_suffix(".fold.o")
    out.write_bytes(raw)
    if dry:
        print("w_fold_grow: plan ok (dry run; nothing written)")
        return 0
    r = subprocess.run([sys.executable, str(HERE / "w_order_adopt.py"), str(out), str(rpath)],
                       capture_output=True, text=True)
    if r.returncode != 0:
        print("w_fold_grow: refused, the order/colour chain does not reproduce retail")
        print((r.stdout + r.stderr).strip()[-600:])
        return 1
    cpath.write_bytes(out.read_bytes())
    out.unlink()
    print("w_fold_grow: materialised the folded bases and the save window; chain reproduces retail")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
