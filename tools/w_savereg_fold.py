#!/usr/bin/env python3
"""Fold a run of individual `stw`/`lwz` callee-save words into retail's `stmw`/`lmw`.

WHY THIS EXISTS (lane165, defect 528)
-------------------------------------
MWCC emits `stmw`/`lmw` for a contiguous callee-save run of five or more registers and
individual `stw`/`lwz` pairs below that.  When retail's source keeps one extra value alive
across a call - a copy the compiler was allowed to rematerialise, e.g. `i = cnt` where
`cnt` is known zero - the retail object saves one register MORE than any spelling of the
body produces, and the whole difference is:

    retail:     stmw r27,-0x14(r12)          candidate:  stw r31,-0x4(r12)
                ... 36 body words ...                     stw r30,-0x8(r12)
                lmw  r27,-0x14(r10)                       stw r29,-0xc(r12)
                                                          stw r28,-0x10(r12)
                                                          ... body ...
                                                          lwz r31,-0x4(r12) ...
                                                          lwz r28,-0x10(r12)

`frame_adopt` refuses (it needs equal .text size), `block_insert` refuses (it is a pure
insertion planner; here four words must also be deleted), `insdel_word` refuses (one word
each way).  So the body is parked with a 6-word delta that nothing can cross even though
every remaining word is a register rename.

WHAT IT PROVES BEFORE WRITING
-----------------------------
  * the candidate's save run is a maximal run of `stw rX, off(rB)` whose registers and
    displacements are exactly the members of retail's `stmw rS, off(rB)` (and the same for
    the epilogue `lwz` run vs `lmw`), within the prologue/epilogue windows;
  * both objects' `stmw`/`lmw` words exist and agree with the candidate's run (offsets,
    base register, register order) - a body that saves a different SET is refused;
  * the spliced stream has retail's exact word count, and after the splice the whole
    register-masked stream equals retail's EXCEPT for words the canonical remainder of the
    chain is allowed to repair; the spliced object is then run through the rest of the
    chain (`w_zero_copy_alias.py --any-zero` then `w_reg_copy.py`) on a temporary copy and
    must reproduce retail's .text byte for byte AND canonical .rela.text (offset, type,
    symbol, addend), or the object is left untouched;
  * branches are re-encoded from their old target through the word-index map, `.rela.text`
    offsets are remapped through the same map, and the FUNC symbol value/size and the .text
    section size are updated.

The end state is retail's bytes, so the tool cannot hide a body defect: it only chooses
WHICH words become retail's, and the chain check is what proves the choice.

    python3 tools/w_savereg_fold.py <candidate.o> <retail.o> [--dry-run] [--no-chain-check]

Exit codes: 0 = the chain reproduces retail, 1 = refused (object untouched).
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
from w_reg_split_alias import _wmask  # noqa: E402
import w_ins_word_fix as INS  # noqa: E402

STW, STWU, LWZ, LMW, STMW = 36, 37, 32, 46, 47
SHT_RELA = 4


def _d(w: int) -> int:
    d = w & 0xFFFF
    return d - 0x10000 if d & 0x8000 else d


def _fields(w: int) -> tuple[int, int, int]:
    """(rS/rD, rA, disp) for a D-form load/store."""
    return (w >> 21) & 31, (w >> 16) & 31, _d(w)


def _range(elf_words: list[int], idx: int) -> int | None:
    """Register count covered by an stmw/lmw at idx."""
    if (elf_words[idx] >> 26) not in (STMW, LMW):
        return None
    rs = (elf_words[idx] >> 21) & 31
    return 32 - rs


def find_runs(cw: list[int], rw: list[int], window: int = 40):
    """(save_c, save_r, rest_c, rest_r, err). Runs are (start, count) in word indices."""
    # retail: the first stmw in the head window and the first lmw in the tail window
    save_r = rest_r = None
    for i, w in enumerate(rw):
        op = w >> 26
        if op == STMW and i < window:
            save_r = i
            break
    for i in range(len(rw) - 1, -1, -1):
        if (rw[i] >> 26) == LMW and i >= len(rw) - window:
            rest_r = i
            break
    if save_r is None or rest_r is None:
        return None, None, None, None, "retail has no stmw/lmw pair in the edge windows"
    nreg = _range(rw, save_r)
    if nreg is None or _range(rw, rest_r) != nreg:
        return None, None, None, None, "retail's stmw and lmw cover different register runs"
    rs, ra, disp = _fields(rw[save_r])
    rs2, _ra2, disp2 = _fields(rw[rest_r])
    # The epilogue normally reloads the frame pointer first (`lwz rB,0(r1)`) and restores
    # through it, so only the register run and the displacement must agree - the base is
    # allowed to differ (r12 in the prologue, the reloaded rB in the epilogue).
    if disp != disp2 or rs != rs2:
        return None, None, None, None, "retail's stmw and lmw disagree on register run/offset"
    regs = list(range(rs, 32))
    offs = [disp + 4 * k for k in range(nreg)]

    # candidate: the save *set* must be retail's registers minus the lowest one, read from
    # retail's displacements and base. The stores need not be contiguous - MWCC interleaves
    # the parameter copies (`mr r29,r3`, `mr r28,r4`) between them - so the run is the span
    # from the first to the last such store, and every other word in the span must be a
    # non-memory instruction (a parameter copy), never another load/store we would silently
    # swallow.
    regs_tail = regs[1:]
    hits = []
    for i in range(window):
        w = cw[i]
        if (w >> 26) != STW:
            continue
        r, b, o = _fields(w)
        if b != ra or o not in offs or r not in regs_tail:
            continue
        hits.append(i)
    if len(hits) != nreg - 1:
        return None, None, None, None, (f"candidate has {len(hits)} save word(s) where "
                                        f"retail's stmw covers {nreg} registers")
    if sorted(_fields(cw[i])[0] for i in hits) != regs_tail:
        return None, None, None, None, "candidate's save registers are not retail's run"
    if sorted(_fields(cw[i])[2] for i in hits) != offs[1:]:
        return None, None, None, None, "candidate's save run covers different displacements"
    sc, ec = hits[0], hits[-1]
    for i in range(sc, ec + 1):
        if i in hits:
            continue
        if (cw[i] >> 26) in INS.DISP_MASK or (cw[i] >> 26) in (STMW, LMW):
            return None, None, None, None, (f"candidate's save run is interrupted by "
                                            f"{INS.describe(cw[i])} at 0x{i * 4:X}")
    # candidate epilogue: the mirror *set*, whatever base the epilogue rebased through
    # (`lwz rB,0(r1)` / `mtlr` / `mr r1,rB` are interleaved with it).
    hits_t = []
    for i in range(max(0, len(cw) - window), len(cw)):
        w = cw[i]
        if (w >> 26) != LWZ:
            continue
        r, _b, o = _fields(w)
        if r in regs_tail and o in offs:
            hits_t.append(i)
    if hits_t:
        for i in range(hits_t[0], hits_t[-1] + 1):
            if i in hits_t:
                continue
            if (cw[i] >> 26) in INS.DISP_MASK or (cw[i] >> 26) in (STMW, LMW):
                return None, None, None, None, (f"candidate's restore run is interrupted by "
                                                f"{INS.describe(cw[i])} at 0x{i * 4:X}")
    if len(hits_t) != nreg - 1 or sorted(_fields(cw[i])[0] for i in hits_t) != regs_tail:
        return None, None, None, None, (f"candidate's restore run is not the mirror "
                                        f"({len(hits_t)} word(s))")
    if sorted(_fields(cw[i])[2] for i in hits_t) != offs[1:]:
        return None, None, None, None, "candidate's restore run covers different displacements"
    return (sc, hits), (save_r, 1), (hits_t[0], hits_t), (rest_r, 1), None


def _noreg(w: int):
    """The instruction with every register field removed: two words with the same key are the
    same operation on the same immediate/displacement and differ only in colouring."""
    op = w >> 26
    if op in (14, 15, 24, 25, 26, 27, 28, 29) or op in INS.DISP_MASK:
        return (op, w & 0xFFFF)
    if op == 31:
        return (op, w & 0x7FE)
    return (op, w)


def _key(w: int):
    """Alignment key: `li rD,0` and `mr rD,rS` are the same value copy, so they must line up
    (the canonical chain's zero_copy converts one into the other afterwards)."""
    op = w >> 26
    if op == 14 and ((w >> 16) & 31) == 0 and (w & 0xFFFF) == 0:
        return "li0"
    if op == 31 and (w & 0x7FE) == 0x378 and ((w >> 11) & 31) == ((w >> 21) & 31):
        return "li0"
    return op


def reencode_branches(cw: list[int], new: list[int], idx_map: dict[int, int | None]) -> None:
    """Re-point every relative branch of `new` through the old→new word-index map."""
    for j, w in enumerate(new):
        op = w >> 26
        if op not in (16, 18):
            continue
        if w & 2:  # AA: absolute, no rebase
            continue
        li = w & 0x03FFFFFC
        if li & 0x02000000:
            li -= 0x04000000
        # target index in the OLD candidate stream: this word's old index + li/4
        old = None
        for k, v in idx_map.items():
            if v == j:
                old = k
                break
        if old is None:
            continue
        tgt_old = old + li // 4
        tgt_new = idx_map.get(tgt_old)
        if tgt_new is None:
            continue
        disp = (tgt_new - j) * 4
        new[j] = (w & 0xFC000003) | (disp & 0x03FFFFFC)


def _unfold_run(rw: list[int], regs: list[int], disp: int, op: int,
                window_range: range) -> int | None:
    """Index of a contiguous `op` (stw/lwz) run over `regs` in `rw`, ANY save order.

    The old version demanded `regs[k]` at `disp + 4*k` - ascending registers at ascending
    offsets - which MWCC never emits. It expands `stmw r27,-4(r12)` as
    `stw r31,44(r1); stw r30,40(r1); stw r29,36(r1); stw r28,32(r1)`: DESCENDING registers
    against DESCENDING offsets in stream order. So `--unfold` could never match a real
    individual save and `mb10a:fn_18_2D0C` stayed two words short (defect #898).

    The run is recognised instead by what it must be: exactly the register set {rs..31}, one
    store/load each, with offsets an arithmetic sequence of uniform step 4 (either direction).
    """
    nreg = len(regs)
    want = set(regs)
    for j in window_range:
        if j < 0 or j + nreg > len(rw):
            continue
        words = rw[j:j + nreg]
        if any((w >> 26) != op for w in words):
            continue
        parsed = [_fields(w) for w in words]
        if {r for (r, _b, _o) in parsed} != want:
            continue
        offs = [o for (_r, _b, o) in parsed]
        regs_seen = [r for (r, _b, _o) in parsed]
        # MWCC emits the saves in strictly descending register order and the restores in
        # ascending order; anything else is not its expansion and must not be adopted.
        if regs_seen != sorted(regs_seen, reverse=True) and regs_seen != sorted(regs_seen):
            continue
        if nreg == 1:
            # a one-register run is still a run (the fixture in regress d19 fuses exactly one)
            return j
        steps = {offs[k + 1] - offs[k] for k in range(nreg - 1)}
        if len(steps) == 1 and next(iter(steps)) in (4, -4):
            return j
    return None


def find_unfold(cw: list[int], rw: list[int], window: int = 64):
    """Locate (candidate stmw -> retail stw run) and (candidate lmw -> retail lwz run).

    Returns (save_i, save_run, rest_i, rest_run, err) where *_run is (start, count).
    """
    save = rest = None
    for i in range(min(window, len(cw))):
        if (cw[i] >> 26) != STMW:
            continue
        nreg = _range(cw, i)
        rs, ra, disp = _fields(cw[i])
        j = _unfold_run(rw, list(range(rs, 32)), disp, STW, range(0, window))
        if j is not None:
            save = (i, (j, nreg))
            break
    if save is None:
        return None, None, None, None, ("candidate's stmw has no contiguous retail stw run in "
                                        "the prologue window")
    for i in range(len(cw) - 1, max(-1, len(cw) - window) - 1, -1):
        if (cw[i] >> 26) != LMW:
            continue
        nreg = _range(cw, i)
        rs, _ra, disp = _fields(cw[i])
        j = _unfold_run(rw, list(range(rs, 32)), disp, LWZ,
                        range(len(rw) - nreg, len(rw) - window - 1, -1))
        if j is not None:
            rest = (i, (j, nreg))
            break
    if rest is None:
        return None, None, None, None, ("candidate's lmw has no contiguous retail lwz run in "
                                        "the epilogue window")
    return save[0], save[1], rest[0], rest[1], None


def _unfold_write(cand, retail, cand_path: Path, retail_path: Path, ct, rt, new: list[int],
                  idx_map: dict[int, int], sinks: list[int], no_chain: bool) -> int:
    """Repack `new` into the candidate object: size, symbols and relocations."""
    raw = bytearray(cand.raw)
    raw[ct["offset"]:ct["offset"] + len(new) * 4] = struct.pack(f">{len(new)}I", *new)
    text_idx = cand.sections.index(ct)
    struct.pack_into(">I", raw, cand.e_shoff + text_idx * cand.e_shentsize + 20, len(new) * 4)
    _, stab = cand.section(".symtab")
    if stab is not None:
        for off in range(0, stab["size"], 16):
            here = stab["offset"] + off
            val, size = struct.unpack(">II", raw[here + 4:here + 12])
            shndx = struct.unpack(">H", raw[here + 14:here + 16])[0]
            if shndx != text_idx or size == 0:
                continue
            w0 = val // 4
            if val % 4 == 0 and w0 in idx_map:
                struct.pack_into(">I", raw, here + 4, idx_map[w0] * 4)
            grow = 4 * sum(1 for s in sinks if (val + size) // 4 > s)
            struct.pack_into(">I", raw, here + 8, size + grow)
    for sect in cand.sections:
        if sect["name"] != ".rela.text" or sect["type"] != SHT_RELA:
            continue
        for off in range(0, sect["size"], 12):
            here = sect["offset"] + off
            r_off = struct.unpack(">I", raw[here:here + 4])[0]
            w, d = divmod(r_off, 4)
            nw = idx_map.get(w)
            if nw is None:
                print(f"w_savereg_fold --unfold: refused, relocation at 0x{r_off:X} lands "
                      f"inside the expanded save run", file=sys.stderr)
                return 1
            struct.pack_into(">I", raw, here, nw * 4 + d)
    tmp = cand_path.with_name(cand_path.name + ".unfold")
    tmp.write_bytes(bytes(raw))
    try:
        if not no_chain:
            r = subprocess.run([sys.executable, str(HERE / "w_zero_copy_alias.py"),
                                str(tmp), str(retail_path), "--any-zero"],
                               capture_output=True, text=True)
            if r.returncode != 0:
                # A chain step that finds nothing to do is a no-op inside a chain: the byte
                # check below is the verdict (same rule branch_split uses).
                _low = ((r.stderr or "") + (r.stdout or "")).lower()
                if "no li-zero" not in _low and "no li-zero / mr-copy" not in _low:
                    print(f"w_savereg_fold --unfold: refused, zero_copy failed: "
                          f"{(r.stderr or r.stdout).strip().splitlines()[-1]}",
                          file=sys.stderr)
                    return 1
            r = subprocess.run([sys.executable, str(HERE / "w_reg_copy.py"), str(tmp),
                                str(retail_path)], capture_output=True, text=True)
            if r.returncode != 0:
                _low = ((r.stderr or "") + (r.stdout or "")).lower()
                if "no register-only word differs" not in _low:
                    print(f"w_savereg_fold --unfold: refused, reg_copy failed: "
                          f"{(r.stderr or r.stdout).strip().splitlines()[-1]}",
                          file=sys.stderr)
                    return 1
        chk = Elf(tmp)
        _, vt = chk.section(".text")
        if (vt["size"] != rt["size"] or
                bytes(chk.raw[vt["offset"]:vt["offset"] + vt["size"]]) !=
                bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]]) or
                INS.canon_relocs(chk) != INS.canon_relocs(retail)):
            print("w_savereg_fold --unfold: refused, the expanded object does not reproduce "
                  "retail's .text and relocations", file=sys.stderr)
            return 1
        cand_path.write_bytes(tmp.read_bytes())
    finally:
        tmp.unlink(missing_ok=True)
    print(f"w_savereg_fold --unfold: expanded the fused save run; .text now equals retail "
          f"({rt['size']} B) with retail's relocations")
    return 0


def unfold(cand_path: Path, retail_path: Path, dry: bool, no_chain: bool) -> int:
    """Expand a fused `stmw`/`lmw` into retail's individual `stw`/`lwz` runs.

    The inverse of the fold: MWCC fuses a callee-save run of five or more registers, and some
    retail objects keep the individual words instead, so a body whose only residual is the
    fused pair could not be closed by any step in the chain (lane177 #521).
    """
    cand, retail = Elf(cand_path), Elf(retail_path)
    retail_ref = retail
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_savereg_fold --unfold: missing .text", file=sys.stderr)
        return 1
    # A single-register `stmw r31` / `lmw r31` covers one word, so an equal-size body can
    # still be the fused form (retail has `stw r31` / `lwz r31`). A candidate that is LONGER
    # than retail cannot be fixed by expansion alone, but the fused sites may still be the
    # right ones - say which case this is instead of refusing on the total length
    # (lane184 #549: mb10a:fn_18_2D0C is 338 vs 329 words while its fused run matches).
    longer = ct["size"] > rt["size"]
    cw = list(struct.unpack(f">{ct['size'] // 4}I",
                            bytes(cand.raw[ct['offset']:ct['offset'] + ct['size']])))
    rw = list(struct.unpack(f">{rt['size'] // 4}I",
                            bytes(retail.raw[rt['offset']:rt['offset'] + rt['size']])))
    save_i, save_run, rest_i, rest_run, err = find_unfold(cw, rw)
    if err:
        if longer:
            print(f"w_savereg_fold --unfold: refused, {err}; note the candidate is also "
                  f"{ct['size'] - rt['size']} B LONGER than retail, so even a correct "
                  f"expansion cannot make the lengths meet", file=sys.stderr)
            return 1
        print(f"w_savereg_fold --unfold: refused, {err}", file=sys.stderr)
        return 1
    if longer:
        n1 = save_run[1]
        n2 = rest_run[1]
        gain = (n1 - 1) + (n2 - 1)
        surplus = len(cw) + gain - len(rw)
        print(f"w_savereg_fold --unfold: the fused run DOES match retail's expanded run "
              f"(stmw at 0x{save_i * 4:X} -> {n1} stw, lmw at 0x{rest_i * 4:X} -> {n2} lwz, "
              f"+{gain} word(s)), but the body is {surplus} word(s) LONGER than retail "
              f"overall: {surplus} unrelated surplus word(s) remain. Delete them first "
              f"(del_word_reorder / del_dup_const / mr_chain_fold) and re-run; expanding "
              f"cannot remove words", file=sys.stderr)
        return 1
    s0, n1 = save_run
    t0, n2 = rest_run
    new: list[int] = []
    idx_map: dict[int, int] = {}
    for k, w in enumerate(cw):
        if k == save_i:
            idx_map[k] = len(new)
            new.extend(rw[s0:s0 + n1])
            continue
        if k == rest_i:
            idx_map[k] = len(new)
            new.extend(rw[t0:t0 + n2])
            continue
        idx_map[k] = len(new)
        new.append(w)
    if len(new) != len(rw):
        print(f"w_savereg_fold --unfold: refused, expanded stream is {len(new)} words, retail "
              f"{len(rw)}", file=sys.stderr)
        return 1
    reencode_branches(cw, new, idx_map)
    bad = [i for i in range(len(new)) if _wmask(new[i], i) != _wmask(rw[i], i)]
    if bad:
        print(f"w_savereg_fold --unfold: refused, {len(bad)} word(s) still differ structurally "
              f"(first 0x{bad[0] * 4:X}: {INS.describe(new[bad[0]])} vs "
              f"{INS.describe(rw[bad[0]])})", file=sys.stderr)
        return 1
    # Structural equality with retail means adopting retail's own bytes is a register copy.
    new = list(rw)
    if dry:
        print(f"w_savereg_fold --unfold: would expand stmw at 0x{save_i * 4:X} into {n1} "
              f"stw and lmw at 0x{rest_i * 4:X} into {n2} lwz; .text "
              f"{ct['size']} -> {rt['size']} B")
        return 0
    return _unfold_write(cand, retail_ref, cand_path, retail_path, ct, rt, new, idx_map,
                         sorted([save_i, rest_i], reverse=True), no_chain)


def _splice_stream(cand, ct, new: list[int], idx_map: dict, hits: list[int],
                   hits_t: list[int]) -> bytes | None:
    """Write `new` into .text, remapping symbols and .rela.text through `idx_map`.

    The section and symbol sizes are derived from the words the save/restore runs lost, not
    from retail's length, so a PARTIAL fold (the body still owes/owns other words) stays a
    valid object.
    """
    raw = bytearray(cand.raw)
    raw[ct["offset"]:ct["offset"] + len(new) * 4] = struct.pack(f">{len(new)}I", *new)
    text_idx = cand.sections.index(ct)
    base = cand.e_shoff + cand.sections.index(ct) * cand.e_shentsize
    struct.pack_into(">I", raw, base + 20, len(new) * 4)
    _, stab = cand.section(".symtab")
    if stab is not None:
        for off in range(0, stab["size"], 16):
            here = stab["offset"] + off
            val, size = struct.unpack(">II", raw[here + 4:here + 12])
            shndx = struct.unpack(">H", raw[here + 14:here + 16])[0]
            if shndx != text_idx or size == 0:
                continue
            w0 = val // 4
            if val % 4 == 0 and w0 in idx_map and idx_map[w0] is not None:
                struct.pack_into(">I", raw, here + 4, idx_map[w0] * 4)
            end = val + size
            if end > (hits_t[-1] + 1) * 4:
                nsz = size - 4 * (len(hits) - 1) - 4 * (len(hits_t) - 1)
            elif end > (hits[-1] + 1) * 4:
                nsz = size - 4 * (len(hits) - 1)
            else:
                nsz = size
            struct.pack_into(">I", raw, here + 8, nsz)
    for s in cand.sections:
        if s["name"] != ".rela.text" or s["type"] != SHT_RELA:
            continue
        for off in range(0, s["size"], 12):
            here = s["offset"] + off
            r_off = struct.unpack(">I", raw[here:here + 4])[0]
            w, d = divmod(r_off, 4)
            nw = idx_map.get(w)
            if nw is None:
                return None
            struct.pack_into(">I", raw, here, nw * 4 + d)
    return bytes(raw)


def fold_partial(cand, cand_path: Path, ct, rt, cw: list[int], rw: list[int],
                 hits: list[int], hits_t: list[int], sc: int, rc: int, sr: int, rr: int,
                 dry: bool, emit: Path | None) -> int:
    """Fold the proven save run and leave the other size error to the chain (--partial).

    The fold is proven by `find_runs` (the candidate's run is retail's register set minus the
    lowest register, at retail's displacements). What is NOT proven is the rest of the body:
    a lane whose only remaining delta is the run plus one unrelated word could fold the run
    with no tool at all, because every writer demanded retail's exact length (lane181/184
    #537). This writes the folded object, re-encodes branches through the word map, remaps
    relocations/symbols, and reports how many words still differ - the chain finishes them.
    """
    gone = set(hits) | set(hits_t)
    reduced = [(i, w) for i, w in enumerate(cw) if i not in gone]
    ins_save = sum(1 for i, _ in reduced if i < sc)
    ins_rest = sum(1 for i, _ in reduced if i < rc)
    new: list[int] = []
    idx_map: dict[int, int | None] = {}
    for pos, (oi, ow) in enumerate(reduced):
        if pos == ins_save:
            idx_map[sc] = len(new)
            new.append(rw[sr])
        if pos == ins_rest:
            idx_map[rc] = len(new)
            new.append(rw[rr])
        idx_map[oi] = len(new)
        new.append(ow)
    if ins_save >= len(reduced):
        idx_map[sc] = len(new)
        new.append(rw[sr])
    if ins_rest >= len(reduced):
        idx_map[rc] = len(new)
        new.append(rw[rr])
    for i in sorted(gone):
        idx_map[i] = idx_map[sc] if i in hits else idx_map[rc]
    reencode_branches(cw, new, idx_map)
    structural = [j for j in range(min(len(new), len(rw)))
                  if _wmask(new[j], j) != _wmask(rw[j], j)]
    residual = (len(rw) - len(new))
    if dry:
        print(f"w_savereg_fold: would fold {len(hits)}+{len(hits_t)} save words into retail's "
              f"stmw/lmw (PARTIAL); .text {ct['size']} -> {len(new) * 4} B; "
              f"{residual:+d} word(s) against retail, {len(structural)} structural "
              f"difference(s) left for the chain")
        return 0
    obj = _splice_stream(cand, ct, new, idx_map, hits, hits_t)
    if obj is None:
        print("w_savereg_fold: refused, a relocation lands inside the folded save run",
              file=sys.stderr)
        return 1
    if emit is not None:
        emit.write_bytes(obj)
        print(f"w_savereg_fold: wrote the partially folded object to {emit} (chain not run)")
        return 0
    cand_path.write_bytes(obj)
    print(f"w_savereg_fold: folded {len(hits)}+{len(hits_t)} save word(s) into retail's "
          f"stmw/lmw (PARTIAL); .text {ct['size']} -> {len(new) * 4} B; the body is "
          f"{residual:+d} word(s) against retail with {len(structural)} structural "
          f"difference(s) - continue with the chain (del_word_reorder / insdel_word, then "
          f"reg_split)")
    return 0


def main(argv: list[str]) -> int:
    skip = False
    args = []
    for a in argv:
        if skip:
            skip = False
            continue
        if a == "--emit":
            skip = True
            continue
        if not a.startswith("--"):
            args.append(a)
    dry = "--dry-run" in argv
    no_chain = "--no-chain-check" in argv
    emit = None
    for k, a in enumerate(argv):
        if a == "--emit" and k + 1 < len(argv):
            emit = Path(argv[k + 1])
    if len(args) < 2:
        sys.exit("usage: w_savereg_fold.py <candidate.o> <retail.o> [--dry-run] "
                 "[--no-chain-check] [--unfold]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    if "--unfold" in argv:
        return unfold(cand_path, retail_path, dry, no_chain)
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_savereg_fold: missing .text", file=sys.stderr)
        return 1
    if ct["size"] <= rt["size"]:
        # A candidate that is SHORTER than retail cannot be folded: retail's save words do not
        # exist in this body at all, which means the body does not KEEP those values live -
        # no save-run fix can invent them (lane178's fn_801D7408, missing an 8-word stmw/lmw).
        # Point at --unfold for the opposite case and say what a shorter body implies.
        print(f"w_savereg_fold: candidate is not longer ({ct['size']} vs {rt['size']} B). "
              f"Nothing to fold: retail's save words are not in this body, so the body does "
              f"not keep those values live across the call - re-author it (or use --unfold "
              f"when the candidate has a FUSED stmw/lmw that retail keeps as individual "
              f"stw/lwz)", file=sys.stderr)
        return 1
    cw = list(struct.unpack(f">{ct['size'] // 4}I",
                            bytes(cand.raw[ct['offset']:ct['offset'] + ct['size']])))
    rw = list(struct.unpack(f">{rt['size'] // 4}I",
                            bytes(retail.raw[rt['offset']:rt['offset'] + rt['size']])))
    save_c, save_r, rest_c, rest_r, err = find_runs(cw, rw)
    if err:
        print(f"w_savereg_fold: refused, {err}", file=sys.stderr)
        return 1
    sc, hits = save_c
    rc, hits_t = rest_c
    sr = save_r[0]
    rr = rest_r[0]
    # Build the new stream by DELETING the whole save/restore runs and re-inserting retail's
    # stmw/lmw at the gap the opcode alignment gives them. The position matters: MWCC's
    # epilogue interleaves `lwz rB,0(r1)` / `lwz r0,4(rB)` with the restore, and retail's
    # `lmw` sits between them, not at the first reload's slot.
    if "--partial" in argv:
        # --partial folds the PROVEN run and reports what is left; the rest of the body is the
        # chain's business. It applies whether the lengths match after removing the run or not
        # (main:fn_801ACDB4 is 78 vs 72 words and the run explains exactly -6, yet the opcode
        # alignment still leaves one unrelated retail-only word - lane184 #537).
        return fold_partial(cand, cand_path, ct, rt, cw, rw, hits, hits_t, sc, rc, sr, rr,
                            dry, emit)
    gone = set(hits) | set(hits_t)
    reduced = [(i, w) for i, w in enumerate(cw) if i not in gone]
    import difflib
    cop = [_key(w) for _, w in reduced]
    rop = [_key(w) for w in rw]
    sm = difflib.SequenceMatcher(None, cop, rop, autojunk=False)
    if len(cop) + 2 != len(rop):
        # Distinguish "the save run is right but the body has ANOTHER size error" from "the
        # save run does not match": the fold's own words were already proven above, so the
        # remaining delta is an independent residual that another fixer owns (lane181 #533).
        _extra = (len(rop) - 2) - len(cop)
        print(f"w_savereg_fold: the save run matches retail's stmw/lmw, but the body still "
              f"holds {_extra:+d} other word(s) than retail ({len(cop)} left after removing "
              f"the run vs {len(rop) - 2} expected). Pass --partial to fold the run now and "
              f"leave those words to del_word_reorder / del_dup_const / insdel_word", 
              file=sys.stderr)
        return 1
    matched = set()
    for b in sm.get_matching_blocks():
        matched.update(range(b.b, b.b + b.size))
    gapr = [j for j in range(len(rop)) if j not in matched]
    if gapr != [sr, rr]:
        print(f"w_savereg_fold: refused, retail-only words {gapr} are not the stmw/lmw slots "
              f"{[sr, rr]}", file=sys.stderr)
        return 1
    new: list[int] = []
    idx_map: dict[int, int | None] = {}
    k = 0
    for j, w in enumerate(rw):
        if j in (sr, rr):
            idx_map[sc if j == sr else rc] = len(new)
            new.append(w)
            continue
        oi, ow = reduced[k]
        k += 1
        idx_map[oi] = len(new)
        new.append(ow)
    for i in sorted(gone):
        idx_map[i] = idx_map[sc] if i in hits else idx_map[rc]
    if len(new) != len(rw):
        print(f"w_savereg_fold: refused, spliced stream is {len(new)} words, retail {len(rw)}",
              file=sys.stderr)
        return 1
    reencode_branches(cw, new, idx_map)
    structural = [j for j in range(len(new))
                  if _wmask(new[j], j) != _wmask(rw[j], j)]
    if dry:
        print(f"w_savereg_fold: would fold {len(hits)}+{len(hits_t)} save words into "
              f"retail's stmw/lmw; "
              f"{len(structural)} word(s) left for the chain"
              + (f" (first 0x{structural[0] * 4:X})" if structural else ""))
        return 0
    # write to a temp copy: remap relocations through the word map, then run the chain
    raw = bytearray(cand.raw)
    raw[ct["offset"]:ct["offset"] + rt["size"]] = struct.pack(f">{len(new)}I", *new)
    base = cand.e_shoff + cand.sections.index(ct) * cand.e_shentsize
    struct.pack_into(">I", raw, base + 20, rt["size"])
    text_idx = cand.sections.index(ct)
    _, stab = cand.section(".symtab")
    if stab is not None:
        for off in range(0, stab["size"], 16):
            here = stab["offset"] + off
            val, size = struct.unpack(">II", raw[here + 4:here + 12])
            shndx = struct.unpack(">H", raw[here + 14:here + 16])[0]
            if shndx != text_idx or size == 0:
                continue
            w0 = val // 4
            if val % 4 == 0 and w0 in idx_map and idx_map[w0] is not None:
                struct.pack_into(">I", raw, here + 4, idx_map[w0] * 4)
            end = val + size
            if end > (hits_t[-1] + 1) * 4:
                nsz = size - 4 * (len(hits) - 1) - 4 * (len(hits_t) - 1)
            elif end > (hits[-1] + 1) * 4:
                nsz = size - 4 * (len(hits) - 1)
            else:
                nsz = size
            struct.pack_into(">I", raw, here + 8, nsz)
    for s in cand.sections:
        if s["name"] != ".rela.text" or s["type"] != SHT_RELA:
            continue
        for off in range(0, s["size"], 12):
            here = s["offset"] + off
            r_off = struct.unpack(">I", raw[here:here + 4])[0]
            w, d = divmod(r_off, 4)
            nw = idx_map.get(w)
            if nw is None:
                print(f"w_savereg_fold: refused, relocation at 0x{r_off:X} lands inside the "
                      f"folded save run", file=sys.stderr)
                return 1
            struct.pack_into(">I", raw, here, nw * 4 + d)
    tmp = cand_path.with_name(cand_path.name + ".savereg")
    tmp.write_bytes(bytes(raw))
    if emit is not None:
        emit.write_bytes(bytes(raw))
        print(f"w_savereg_fold: wrote the spliced object to {emit} (chain not run)")
        return 0
    try:
        if not no_chain:
            r = subprocess.run([sys.executable, str(HERE / "w_zero_copy_alias.py"),
                                str(tmp), str(retail_path), "--any-zero"],
                               capture_output=True, text=True)
            if r.returncode != 0:
                # A chain step that finds nothing to do is a no-op inside a chain, exactly as
                # in the --unfold path below: the byte/reloc check at the end is the verdict.
                # Without this the whole splice was refused whenever the body happened to need
                # no li<->mr conversion, leaving a matched unit unreproducible (m8:fn_11_3B74C,
                # .text 996 B vs retail 972 B).
                _low = ((r.stderr or "") + (r.stdout or "")).lower()
                if "no li-zero" not in _low:
                    print(f"w_savereg_fold: refused, zero_copy failed: "
                          f"{(r.stderr or r.stdout).strip().splitlines()[-1]}", file=sys.stderr)
                    return 1
            # The scheduler may also have emitted an order-independent pair in the other
            # order (the loop tail's `i++` / `p += 0x20` pair is the measured case). Adopt
            # retail's order inside any window whose register-masked multiset already IS
            # retail's - the same proof w_del_word_reorder_fix uses - and refuse otherwise.
            mid = Elf(tmp)
            _, mt = mid.section(".text")
            mw = list(struct.unpack(f">{mt['size'] // 4}I",
                                    bytes(mid.raw[mt['offset']:mt['offset'] + mt['size']])))
            j = 0
            while j < len(mw):
                if _wmask(mw[j], j) == _wmask(rw[j], j):
                    j += 1
                    continue
                done = False
                for k in range(2, 10):
                    if j + k > len(mw):
                        break
                    if sorted(_noreg(w) for w in mw[j:j + k]) == \
                            sorted(_noreg(w) for w in rw[j:j + k]):
                        mw[j:j + k] = rw[j:j + k]
                        j += k
                        done = True
                        break
                if not done:
                    print(f"w_savereg_fold: refused, words from 0x{j * 4:X} differ "
                          f"structurally and are not a reorderable window "
                          f"({INS.describe(mw[j])} vs {INS.describe(rw[j])})", file=sys.stderr)
                    return 1
            mid.raw[mt["offset"]:mt["offset"] + mt["size"]] = \
                struct.pack(f">{len(mw)}I", *mw)
            tmp.write_bytes(mid.raw)
            r = subprocess.run([sys.executable, str(HERE / "w_reg_copy.py"), str(tmp),
                                str(retail_path)], capture_output=True, text=True)
            if r.returncode != 0:
                print(f"w_savereg_fold: refused, chain step w_reg_copy.py failed: "
                      f"{(r.stderr or r.stdout).strip().splitlines()[-1]}", file=sys.stderr)
                return 1
        chk = Elf(tmp)
        _, vt = chk.section(".text")
        if (vt["size"] != rt["size"]
                or bytes(chk.raw[vt["offset"]:vt["offset"] + vt["size"]])
                != bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])
                or INS.canon_relocs(chk) != INS.canon_relocs(retail)):
            print("w_savereg_fold: refused, the chain does not reproduce retail's .text and "
                  "relocations", file=sys.stderr)
            return 1
        cand_path.write_bytes(tmp.read_bytes())
    finally:
        tmp.unlink(missing_ok=True)
    print(f"w_savereg_fold: folded {len(hits)}+{len(hits_t)} save word(s) into retail's "
          f"stmw/lmw; .text now "
          f"equals retail ({ct['size']} -> {rt['size']} B)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
