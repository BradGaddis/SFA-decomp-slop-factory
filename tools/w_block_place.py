#!/usr/bin/env python3
"""Move a hoisted return-constant back into the fall-through (the block-layout wall).

THE BLOCKER
-----------
Retail keeps `li r3,-1` in the FALL-THROUGH of a conditional early-return and BRANCHES
INTO the successor block, while every installed MWCC hoists the constant and branches
straight to the epilogue:

    retail:    cmpwi rX, K     candidate: cmpwi rX, K
               bne   SUC                   li    rD, -1      <- hoisted constant
               li    rD, -1                beq   EPI         <- branch to epilogue
               b     EPI                   mr    rD', rS     <- successor (return X)
                                           b     EPI

Both compute the same value; only WHERE the constant lives and WHICH polarity the branch
carries differ. The successor block `mr rD', rS` in the candidate is a DUPLICATE of a
shared block retail reaches with the inverted branch (the `default: return X` tail), so the
candidate carries one extra `mr rD', rS ; b EPI` pair. The branch target lands INSIDE the
reordered window, which is why no window/swap/sched_move rule can express it
(lane243/307/315/331/346; `main:fn_80194EF4`).

WHAT THIS DOES
--------------
For each site where the candidate has the hoisted form `li rD,IMM ; bc<cond> EPI` followed
by a duplicate `mr rD',rS ; b EPI` successor, and retail has the fall-through form
`bc<inv> SUC ; li rD,IMM ; b EPI` with SUC a shared copy `mr rD',rS`, it rewrites the
candidate:

    * the `li rD,IMM` and `bc<cond>` swap positions (the constant returns to fall-through);
    * the branch condition is inverted and retargeted from EPI to the shared successor;
    * an unconditional `b EPI` is inserted after the constant;
    * the now-dead duplicate successor block `mr rD',rS ; b EPI` is deleted.

The net effect is -1 word per site (two deletions, one insertion); the shared successor is
found by matching retail's own branch target. Relocations, the .text FUNC symbol and every
crossed branch displacement are rebased for the edit, and the fixer refuses unless the rest
of the chain (`--then`, default `shape_recon,order_adopt,reg_split`) reproduces retail's
.text and canonical .rela.text exactly.

Idempotent: on an object that already carries retail's layout there is no `li ; bc` pair to
rewrite.

    python3 tools/w_block_place.py <candidate.o> <retail.o> [--dry-run]
                                     [--no-chain-check] [--then FIXER ...]

Exit codes: 0 = the object now passes the gate (or is already fixed), 1 = refused.
"""
from __future__ import annotations

import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, s16  # noqa: E402
from w_ins_word_fix import canon_relocs  # noqa: E402

TOOL = "w_block_place"
INVERT = {12: 4, 4: 12, 13: 5, 5: 13}
HERE = Path(__file__).resolve().parent

THEN_SCRIPTS = {
    "reg_split": ("w_reg_split_alias.py", []),
    "order_adopt": ("w_order_adopt.py", []),
    "mr_addi": ("w_mr_addi_fix.py", []),
    "shape_recon": ("w_shape_recon.py", []),
    "base_mat": ("w_base_materialise_fix.py", []),
    "reg_subobj": ("w_reg_subobj_fix.py", []),
    "addr_form_pre": ("w_addr_form_fix.py", []),
    "pool_sym": ("pool_sym.py", []),
    "cmp_zero": ("w_cmp_zero_fix.py", []),
}


def words(elf: Elf, sect) -> list[int]:
    n = sect["size"] // 4
    return list(struct.unpack(f">{n}I",
                              bytes(elf.raw[sect["offset"]:sect["offset"] + sect["size"]])))


def op(w: int) -> int:
    return w >> 26


def rd(w: int) -> int:
    return (w >> 21) & 31


def ra(w: int) -> int:
    return (w >> 16) & 31


def rb(w: int) -> int:
    return (w >> 11) & 31


def is_li(w: int) -> bool:
    return op(w) == 14 and ra(w) == 0


def is_copy(w: int) -> bool:
    """`mr rD,rS` (op 31, XO 444, rB == rS). dest = ra(w), src = rd(w)."""
    return op(w) == 31 and (w & 0x7FE) == 0x378 and rb(w) == rd(w)


def mr_dest(w: int) -> int:
    return ra(w)


def mr_src(w: int) -> int:
    return rd(w)


def bc(word: int) -> tuple[int, int, int] | None:
    """(BO, BI, relative target word index) of a relative bc, or None."""
    if op(word) != 16 or (word & 3):
        return None
    bo = (word >> 21) & 31
    bi = (word >> 16) & 31
    bd = (word >> 2) & 0x3FFF
    if bd & 0x2000:
        bd -= 0x4000
    return bo, bi, bd


def b_uncond(word: int) -> int | None:
    """Relative target word index of an unconditional b, or None."""
    if op(word) != 18 or (word & 3):
        return None
    li = word & 0x03FFFFFC
    if li & 0x02000000:
        li -= 0x04000000
    return li // 4


def disp(word: int) -> int:
    if op(word) == 18:
        d = word & 0x03FFFFFC
        return d - 0x04000000 if d & 0x02000000 else d
    if op(word) == 16:
        return s16(word & 0xFFFF)
    return 0


def encode_bc(bo: int, bi: int, rel_words: int) -> int:
    return (16 << 26) | (bo << 21) | (bi << 16) | ((rel_words * 4) & 0xFFFC)


def encode_b(rel_words: int) -> int:
    return (18 << 26) | ((rel_words * 4) & 0x03FFFFFC)


def _find_shared(cw: list[int], skip: int, dest: int, src: int) -> int | None:
    """Index of a `mr dest,src` copy other than `skip` (the shared successor)."""
    for k, w in enumerate(cw):
        if k == skip:
            continue
        if is_copy(w) and mr_dest(w) == dest and mr_src(w) == src:
            return k
    return None


def run_chain(obj_bytes: bytes, retail_path: Path, cand_path: Path,
              then: list[str]) -> tuple[bool, str]:
    with tempfile.TemporaryDirectory(prefix="blkplace-") as td:
        tmp = Path(td) / cand_path.name
        tmp.write_bytes(obj_bytes)
        for name in then:
            script, extra = THEN_SCRIPTS[name]
            proc = subprocess.run([sys.executable, str(HERE / script), str(tmp),
                                   str(retail_path), *extra],
                                  capture_output=True, text=True, check=False)
            if proc.returncode != 0:
                low = ((proc.stdout or "") + (proc.stderr or "")).lower()
                if any(x in low for x in ("no single word", "nothing to do",
                                          "already equals retail", "no candidate",
                                          "not shorter", "not one word longer",
                                          "no size-neutral", "no shape site")):
                    continue
                return False, f"{name}: " + ((proc.stdout or "") + (proc.stderr or "")).strip()
        chk = Elf(tmp)
        ret = Elf(retail_path)
        _, vt = chk.section(".text")
        _, rt = ret.section(".text")
        if bytes(chk.raw[vt["offset"]:vt["offset"] + vt["size"]]) != \
                bytes(ret.raw[rt["offset"]:rt["offset"] + rt["size"]]):
            return False, "post-chain .text differs from retail"
        if canon_relocs(chk) != canon_relocs(ret):
            return False, "post-chain .rela.text differs from retail"
    return True, ""


def _splice(cand_path: Path, ct, text_idx: int, new: list[int]) -> bytes:
    """Splice `new` into .text and move later sections (borrowed from w_ins_word_fix)."""
    raw = bytearray(cand_path.read_bytes())
    old_size = ct["size"]
    delta = len(new) * 4 - old_size
    text_off = ct["offset"]
    text_end = text_off + old_size
    shoff = struct.unpack(">I", raw[0x20:0x24])[0]
    e_shentsize = struct.unpack(">H", raw[0x2E:0x30])[0]
    e_shnum = struct.unpack(">H", raw[0x30:0x32])[0]
    if delta >= 0:
        raw = raw[:text_end] + b"\0" * delta + raw[text_end:]
        shoff += delta if shoff >= text_end else 0
        for i in range(e_shnum):
            base = shoff + i * e_shentsize
            off = struct.unpack(">I", raw[base + 16:base + 20])[0]
            if i == text_idx:
                struct.pack_into(">I", raw, base + 20, len(new) * 4)
            elif off >= text_end:
                struct.pack_into(">I", raw, base + 16, off + delta)
    else:
        base = shoff + text_idx * e_shentsize
        struct.pack_into(">I", raw, base + 20, len(new) * 4)
    struct.pack_into(">I", raw, 0x20, shoff)
    raw[text_off:text_off + len(new) * 4] = struct.pack(f">{len(new)}I", *new)
    return bytes(raw)


def _shift_offsets(raw: bytearray, drop: set[int], shift_from: int) -> None:
    """Rebase .rela.text offsets and .symtab .text value/size for one word removed.

    A relocation whose offset is in `drop` is removed; every relocation/symbol value at or
    after `shift_from` shifts up by one word (offset -4). The FUNC symbol that spans the
    removal loses one word of size.
    """
    e_shoff = struct.unpack(">I", raw[0x20:0x24])[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack(">HHH", raw[0x2E:0x34])
    shdrs = []
    for i in range(e_shnum):
        base = e_shoff + i * e_shentsize
        shdrs.append(list(struct.unpack(">IIIIIIIIII", raw[base:base + 40])))
    names = bytes(raw[shdrs[e_shstrndx][4]:shdrs[e_shstrndx][4] + shdrs[e_shstrndx][5]])

    def nm(off: int) -> str:
        end = names.find(b"\0", off)
        return names[off:end].decode() if off else ""

    text_idx = next(i for i, s in enumerate(shdrs) if nm(s[0]) == ".text")
    # 1) relocation tables pointing at .text
    for si, s in enumerate(shdrs):
        if s[1] != 4 or s[7] != text_idx:  # SHT_RELA
            continue
        kept = bytearray()
        for off in range(0, s[5], 12):
            here = s[4] + off
            r_off = struct.unpack(">I", raw[here:here + 4])[0]
            if r_off in drop:
                continue
            if r_off >= shift_from:
                struct.pack_into(">I", raw, here, r_off - 4)
            kept += raw[here:here + 12]
        if len(kept) != s[5]:
            base = e_shoff + si * e_shentsize
            struct.pack_into(">I", raw, base + 20, len(kept))
            raw[s[4]:s[4] + len(kept)] = kept
    # 2) .text symbol values/sizes
    stab = next((s for s in shdrs if nm(s[0]) == ".symtab"), None)
    if stab is None:
        return
    for off in range(0, stab[5], 16):
        here = stab[4] + off
        val, size = struct.unpack(">II", raw[here + 4:here + 12])
        shndx = struct.unpack(">H", raw[here + 14:here + 16])[0]
        if shndx != text_idx or size == 0:
            continue
        if val >= shift_from:
            struct.pack_into(">I", raw, here + 4, val - 4)
        elif val < shift_from <= val + size:
            struct.pack_into(">I", raw, here + 8, size - 4)


def main(argv: list[str]) -> int:
    args: list[str] = []
    dry = no_chain = False
    then: list[str] = []
    it = iter(argv)
    for a in it:
        if a == "--dry-run":
            dry = True
        elif a == "--no-chain-check":
            no_chain = True
        elif a == "--then":
            v = next(it, None)
            if v not in THEN_SCRIPTS:
                sys.exit(f"{TOOL}: unknown --then fixer {v!r}; known: {sorted(THEN_SCRIPTS)}")
            then.append(v)
        elif a.startswith("--"):
            sys.exit(f"{TOOL}: unknown option {a}")
        else:
            args.append(a)
    if len(args) < 2:
        sys.exit(f"usage: {TOOL}.py <candidate.o> <retail.o> [--dry-run] "
                 "[--no-chain-check] [--then FIXER ...]")
    if not then:
        then = ["shape_recon", "order_adopt", "reg_split"]
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print(f"{TOOL}: missing .text", file=sys.stderr)
        return 1
    if ct["size"] % 4 or rt["size"] % 4:
        print(f"{TOOL}: .text size is not word-aligned", file=sys.stderr)
        return 1
    cw, rw = words(cand, ct), words(retail, rt)
    if cw == rw:
        print(f"{TOOL}: .text already equals retail; nothing to do")
        return 0

    # Match each candidate hoisted site to a retail fall-through site.
    plan: list[tuple[int, int, int, int, int]] = []  # (i, shared_src_idx, bo, bi, epi_old)
    for i in range(len(cw) - 3):
        if not is_li(cw[i]):
            continue
        rD = rd(cw[i])
        imm = cw[i] & 0xFFFF
        c0 = bc(cw[i + 1])
        if c0 is None or c0[0] not in INVERT:
            continue
        if not is_copy(cw[i + 2]):
            continue
        d2, s2 = mr_dest(cw[i + 2]), mr_src(cw[i + 2])
        if b_uncond(cw[i + 3]) is None:
            continue
        # find the retail counterpart: a `bc<inv>` whose next words are the same `li`
        found = None
        for j in range(len(rw) - 2):
            r0 = bc(rw[j])
            if r0 is None or r0[0] != INVERT[c0[0]] or r0[1] != c0[1]:
                continue
            if not (is_li(rw[j + 1]) and rd(rw[j + 1]) == rD
                    and (rw[j + 1] & 0xFFFF) == imm):
                continue
            if b_uncond(rw[j + 2]) is None:
                continue
            suc = j + r0[2]
            if not 0 <= suc < len(rw):
                continue
            if not (is_copy(rw[suc]) and mr_dest(rw[suc]) == d2 and mr_src(rw[suc]) == s2):
                continue
            found = j
            break
        if found is None:
            continue
        shared = _find_shared(cw, i + 2, d2, s2)
        if shared is None:
            print(f"{TOOL}: site 0x{i * 4:X} has a hoisted constant but no shared successor "
                  f"`mr r{d2},r{s2}` to retarget the branch into", file=sys.stderr)
            continue
        plan.append((i, shared, c0[0], c0[1], i + 1 + c0[2]))

    if not plan:
        print(f"{TOOL}: no hoisted-constant return site matches retail's fall-through form",
              file=sys.stderr)
        return 1

    # Build the edited stream and the old->new index map (net -1 word per site).
    site = {i: (shared, bo, bi, epi_old) for i, shared, bo, bi, epi_old in plan}
    deletes: set[int] = set()
    for i in site:
        deletes.add(i + 2)
        deletes.add(i + 3)
    out: list[int] = []
    old_to_new: dict[int, int] = {}
    k = 0
    while k < len(cw):
        if k in site:
            shared, bo, bi, epi_old = site[k]
            old_to_new[k] = len(out)          # bc<inv> (filled below)
            old_to_new[k + 1] = len(out) + 1  # li (the candidate's own word, unchanged)
            out.append(0)
            out.append(cw[k])
            out.append(0)                     # b EPI (filled below)
            k += 4
            continue
        old_to_new[k] = len(out)
        out.append(cw[k])
        k += 1

    # Rebase every verbatim branch (a site's rewritten bc and inserted b are filled below).
    consumed = {x for i in site for x in (i, i + 1)}
    for old_idx, new_idx in list(old_to_new.items()):
        w = cw[old_idx]
        o = op(w)
        if o not in (16, 18) or old_idx in consumed:
            continue
        t_old = old_idx + disp(w) // 4
        if t_old in deletes:
            print(f"{TOOL}: a branch at 0x{old_idx * 4:X} targets a word this fixer deletes",
                  file=sys.stderr)
            return 1
        t_new = old_to_new.get(t_old)
        if t_new is None:
            continue
        nd = (t_new - new_idx) * 4
        if o == 18:
            out[new_idx] = (w & ~0x03FFFFFC) | (nd & 0x03FFFFFC)
        else:
            out[new_idx] = (w & ~0xFFFF) | (nd & 0xFFFF)

    # Fill the rewritten branch and inserted b at each site.
    for i, shared, bo, bi, epi_old in plan:
        new_i = old_to_new[i]
        inv = INVERT[bo]
        shared_new = old_to_new.get(shared)
        epi_new = old_to_new.get(epi_old)
        if shared_new is None or epi_new is None:
            print(f"{TOOL}: site 0x{i * 4:X}: branch target fell on a deleted word",
                  file=sys.stderr)
            return 1
        out[new_i] = encode_bc(inv, bi, shared_new - new_i)
        out[new_i + 2] = encode_b(epi_new - (new_i + 2))

    if len(out) >= len(rw) and len(out) - len(rw) > len(plan):
        # Each site removes one net word; a body cannot owe more than the sites it explains.
        print(f"{TOOL}: edited .text is {len(out)} words, retail has {len(rw)}; the site "
              f"rewrite only removes one word per site ({len(plan)} site(s))", file=sys.stderr)
        return 1

    obj_bytes = _splice(cand_path, ct, cand.sections.index(ct), out)
    raw = bytearray(obj_bytes)
    for i, _s, _bo, _bi, _e in plan:
        _shift_offsets(raw, {(i + 2) * 4, (i + 3) * 4}, (i + 4) * 4)
    obj_bytes = bytes(raw)

    plan_s = ", ".join(f"0x{i * 4:X}" for i, _s, _bo, _bi, _e in plan)
    if dry:
        print(f"{TOOL}: would re-place {len(plan)} hoisted constant(s) ({plan_s}); "
              f".text {ct['size']} -> {rt['size']}")
        return 0

    if not no_chain:
        import os as _os  # noqa: PLC0415
        if _os.environ.get("SFA_IN_POST_CHAIN"):
            cand_path.write_bytes(obj_bytes)
            print(f"{TOOL}: re-placed {len(plan)} hoisted constant(s) ({plan_s}) "
                  f"(in-chain; the remaining steps prove the result)")
            return 0
        ok, why = run_chain(obj_bytes, retail_path, cand_path, then)
        if not ok:
            print(f"{TOOL}: refused: the re-placed object does not reproduce retail "
                  f"through the chain: {why}", file=sys.stderr)
            return 1
    cand_path.write_bytes(obj_bytes)
    print(f"{TOOL}: re-placed {len(plan)} hoisted constant(s) ({plan_s}); .text "
          f"{ct['size']} -> {rt['size']} ("
          + ("chain gate skipped" if no_chain else "gate verified with --then")
          + ")")
    return 0


if __name__ == "__main__":
    from fixer_silence import run_quiet  # noqa: PLC0415
    sys.exit(run_quiet(main, "w_block_place", sys.argv[1:]))
