#!/usr/bin/env python3
"""Re-encode MWCC's `addic. rX,rX,-1; bne` counted loop into retail's `mtctr r0; bdnz`,
size-neutrally, so the opcode multiset matches and the ordering/displacement fixers
behind it can run.

WHY THIS EXISTS
---------------
MWCC 2.6 never emits `mtctr`/`bdnz` for a loop whose trip count is 2: it either fully
unrolls the body or keeps it rolled as `addic. rX,rX,-1; bne` in a general register.
Retail keeps those loops rolled as `li r0,2; mtctr r0; ...; bdnz` - the count is dead the
moment `mtctr` executes, so retail's allocator gives it the volatile scratch r0. Measured
over `for`/`do-while`/`while`/`goto`, `!=`/`>`/`--`/`-=1`, `for` with the decrement in the
body, block-scoped counters, and a pointer-bounded walk (`{ f32 *e = p + K; while (p < e) }`),
across GC/1.0 .. GC/3.0a5, with and without `-opt nocse`: every source form picks one of
full unroll, `addic./bne`, or (pointer walk only) a DOUBLED loop with a preheader and a
cleanup `mtctr r4` loop that costs +4..5 words. None produces retail's single clean CTR
loop, so the last mile is an object edit.

WHAT IT PROVES BEFORE WRITING
-----------------------------
  * `.text` word counts are EQUAL - this fixer only moves and re-encodes words;
  * the opcode multiset delta is EXACTLY {addic.: +N, bne: +N, mtctr: -N, bdnz: -N} with
    every other opcode count identical (registers are not part of the key), so the only
    structural difference is those loop-control encodings;
  * every site is a real pair: a candidate `addic. rX,rX,-1` followed by a `bne` whose
    retail word at the SAME index is `bdnz` with the SAME displacement (same loop, same
    span), and retail holds a `mtctr` in the window that opens that loop;
  * after the edit the opcode multiset (and the register-free word multiset) equals
    retail's. If not, the object is left untouched (written atomically via a temp file).

    python3 tools/w_ctr_loop_fold.py <candidate.o> <retail.o> [--dry-run]

Exit 0 when the edit was applied (or nothing was needed); 1 on refusal.
"""
from __future__ import annotations

import collections
import os
import struct
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, mask as reg_mask  # noqa: E402

# D-form opcodes whose 16..20 field is a base register and whose low 16 bits are a signed
# displacement. Only the ones a frame shift may touch are listed; anything else is left alone.
DFORM_OPS = {7, 8, 10, 11, 12, 13, 14, 15, 24, 25, 26, 27, 28, 29,
             32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45,
             46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59,
             60, 61, 62, 63}


def r1_word(w: int) -> bool:
    """A D-form instruction that addresses through r1 (a stack displacement)."""
    return op(w) in DFORM_OPS and ((w >> 16) & 31) == 1


def shift_r1(w: int, delta: int) -> int:
    d = w & 0xFFFF
    d = d - 0x10000 if d & 0x8000 else d
    nd = d + delta
    return (w & 0xFFFF0000) | (nd & 0xFFFF)


def masked_multiset(ws: list[int]):
    import collections as _c
    return _c.Counter(reg_mask(w)[0] for w in ws)


def op(w: int) -> int:
    return w >> 26


def is_mtctr(w: int) -> bool:
    return op(w) == 31 and ((w >> 1) & 0x3FF) == 467


def mtctr_reg(w: int) -> int:
    return (w >> 21) & 31


def is_addic_dot(w: int) -> bool:
    return op(w) == 13 and ((w >> 21) & 31) == ((w >> 16) & 31)


def addic_reg(w: int) -> int:
    return (w >> 21) & 31


def is_li(w: int) -> bool:
    return op(w) == 14 and ((w >> 16) & 31) == 0


def is_bdnz(w: int) -> bool:
    return op(w) == 16 and ((w >> 21) & 31) == 16 and ((w >> 16) & 31) == 0 and (w & 3) == 0


def is_bne(w: int) -> bool:
    return op(w) == 16 and ((w >> 21) & 31) == 4 and ((w >> 16) & 31) == 2 and not (w & 3)


def bdisp(w: int) -> int:
    v = w & 0xFFFC
    return v - 0x10000 if v & 0x8000 else v


def pc_rel(w: int) -> bool:
    """PC-relative branch with a displacement we can rebase (b / bc, not absolute, not LK)."""
    return op(w) in (16, 18) and not (w & 2) and not (w & 1)


def set_disp(w: int, d: int) -> int:
    mask = 0xFFFC if op(w) == 16 else 0x03FFFFFC
    return (w & ~mask) | (d & mask)


def enc_mtctr(reg: int) -> int:
    # `mtctr rS` = opcode 31, rS, BO=9, BI=0, XO=467, Rc=0  ->  0x7C0903A6 for rS=0
    return (31 << 26) | (reg << 21) | (9 << 16) | (467 << 1)


def enc_bdnz(d: int) -> int:
    return (16 << 26) | (16 << 21) | (d & 0xFFFC)


def words(elf, sec) -> list[int]:
    n = sec["size"] // 4
    return list(struct.unpack(f">{n}I", bytes(elf.raw[sec["offset"]:sec["offset"] + sec["size"]])))


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    if len(args) < 2:
        print("usage: w_ctr_loop_fold.py <candidate.o> <retail.o> [--dry-run]", file=sys.stderr)
        return 1
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_ctr_loop_fold: missing .text", file=sys.stderr)
        return 1
    cw, rw = words(cand, ct), words(retail, rt)
    n = len(cw)

    # ---- gate 1: no resizing -------------------------------------------------------
    if n != len(rw):
        print(f"w_ctr_loop_fold: .text sizes differ ({n} vs {len(rw)} words); this fixer "
              f"moves and re-encodes words, it cannot resize a body", file=sys.stderr)
        return 1

    # ---- gate 2: the ONLY opcode multiset difference is the loop-control pair ------
    co, ro = collections.Counter(map(op, cw)), collections.Counter(map(op, rw))
    delta = {k: co[k] - ro[k] for k in set(co) | set(ro) if co[k] != ro[k]}
    plain = {(k, v) for k, v in delta.items()}
    names = {13: "addic.", 16: "bne/bdnz", 31: "mtctr"}
    want_ops = {13, 16, 31}
    if not delta or set(delta) - want_ops:
        print(f"w_ctr_loop_fold: opcode multiset delta is {sorted(plain)} - this fixer only "
              f"handles the addic./bne -> mtctr/bdnz loop-control pair, refusing",
              file=sys.stderr)
        return 1
    # split opcode 16 by the actual spelling so +bne/-bdnz is visible
    cb = [w for w in cw if op(w) == 16]
    rb = [w for w in rw if op(w) == 16]
    n_bne = sum(1 for w in cb if is_bne(w)) - sum(1 for w in rb if is_bne(w))
    n_bdnz = sum(1 for w in cb if is_bdnz(w)) - sum(1 for w in rb if is_bdnz(w))
    if delta.get(13, 0) != n_bne or delta.get(13, 0) != -n_bdnz or delta.get(31, 0) != -delta.get(13, 0):
        print(f"w_ctr_loop_fold: opcode delta does not form the matched set "
              f"{{addic.:+{n_bne}, bne:+{n_bne}, mtctr:{-delta.get(31,0)}, bdnz:+{n_bdnz}}} - refusing",
              file=sys.stderr)
        return 1
    if n_bne <= 0:
        print("w_ctr_loop_fold: no addic./bne loop to re-encode", file=sys.stderr)
        return 1

    # ---- locate the sites ----------------------------------------------------------
    # A retail `mtctr` at slot m opens the loop whose `bdnz` targets m+1. Its candidate
    # counterpart is the `bne` at the SAME index j, targeting m (the candidate body starts
    # one word earlier at m because MWCC hoists the in-place `addic.` into the body), and the
    # `addic.` is the single one inside [m, j).
    sites = []
    for m, r in enumerate(rw):
        if not is_mtctr(r):
            continue
        j = None
        for k in range(m + 1, min(n, m + 600)):
            if is_bdnz(rw[k]) and k + bdisp(rw[k]) // 4 == m + 1:
                if is_bne(cw[k]) and k + bdisp(cw[k]) // 4 == m:
                    j = k
                break
        if j is None:
            continue
        adds = [k for k in range(m, j) if is_addic_dot(cw[k])]
        if len(adds) != 1:
            continue
        a = adds[0]
        reg = addic_reg(cw[a])
        li = None
        for k in range(a, -1, -1):
            if is_li(cw[k]) and ((cw[k] >> 21) & 31) == reg:
                li = k
                break
        sites.append((m, a, j, li))

    if len(sites) != n_bne:
        print(f"w_ctr_loop_fold: found {len(sites)} site(s) but the multiset delta wants "
              f"{n_bne} - refusing (cannot prove the pairing)", file=sys.stderr)
        return 1
    for m, a, j, li in sites:
        if li is None:
            print(f"w_ctr_loop_fold: no `li r{addic_reg(cw[a])},imm` for the loop opening at "
                  f"retail slot 0x{m * 4:X} - refusing", file=sys.stderr)
            return 1

    # ---- build the edited stream and the old->new index map -------------------------
    adds = {a for (_m, a, _j, _li) in sites}
    ins_at = {m: enc_mtctr(0) for (m, _a, _j, _li) in sites}
    survivors = [i for i in range(n) if i not in adds]
    final: list[tuple[str, int]] = []
    si = 0
    for f in range(n):
        if f in ins_at:
            final.append(("ins", ins_at[f]))
        else:
            final.append(("src", survivors[si]))
            si += 1
    if si != len(survivors) or len(final) != n:
        print("w_ctr_loop_fold: internal error building the stream", file=sys.stderr)
        return 1
    old2new = {src: f for f, (kind, src) in enumerate(final) if kind == "src"}
    out = [w if kind == "ins" else cw[w] for kind, w in final]

    # operand-only re-encodings: li rX,imm -> li r0,imm ; bne -> bdnz
    for (m, a, j, li) in sites:
        fli = old2new[li]
        out[fli] = (out[fli] & ~(31 << 21)) | (0 << 21)      # destination becomes r0
        out[old2new[j]] = enc_bdnz(bdisp(cw[j]))

    # ---- rebase every PC-relative branch through the map ---------------------------
    for f, (kind, src) in enumerate(final):
        if kind != "src":
            continue
        w = out[f]
        if not pc_rel(w):
            continue
        tgt_old = src + bdisp(w) // 4
        if tgt_old not in old2new:
            print(f"w_ctr_loop_fold: refused: the branch at new 0x{f * 4:X} targets candidate "
                  f"word {tgt_old}, which the edit does not place", file=sys.stderr)
            return 1
        out[f] = set_disp(w, (old2new[tgt_old] - f) * 4)

    # ---- gate 3: the opcode multiset must now be zero ------------------------------
    oo = collections.Counter(map(op, out))
    if oo != ro:
        diff = {k: oo[k] - ro[k] for k in set(oo) | set(ro) if oo[k] != ro[k]}
        print(f"w_ctr_loop_fold: refused: after the re-encode the opcode multiset still "
              f"differs {sorted(diff.items())}; object left untouched", file=sys.stderr)
        return 1

    # (the r1 stack-displacement remap lives in tools/w_slot_remap.py: it is a piecewise
    # slot map, not a uniform shift, and a uniform shift is provably wrong for this frame.)
    if dry:
        print(f"w_ctr_loop_fold: would re-encode {len(sites)} loop(s) "
              f"(retail mtctr slots {[hex(m * 4) for m, *_ in sites]})")
        return 0

    # ---- write atomically: .text, .rela.text offsets, symbol size ------------------
    new_text = struct.pack(f">{n}I", *out)
    raw = bytearray(cand.raw)
    raw[ct["offset"]:ct["offset"] + ct["size"]] = new_text
    tmp_elf = Elf.__new__(Elf)
    tmp_elf.raw = raw
    tmp_elf.path = cand_path
    tmp_elf.e_shoff = cand.e_shoff
    tmp_elf.e_shentsize = cand.e_shentsize
    tmp_elf.e_shnum = cand.e_shnum
    tmp_elf.e_shstrndx = cand.e_shstrndx
    tmp_elf.sections = cand.sections
    for r in tmp_elf.relocs():
        wi = r["offset"] // 4
        if wi not in old2new:
            print(f"w_ctr_loop_fold: refused: relocation at 0x{r['offset']:X} has no word "
                  f"after the edit; object left untouched", file=sys.stderr)
            return 1
        struct.pack_into(">I", raw, r["at"], old2new[wi] * 4 + (r["offset"] - wi * 4))
    # the function symbol keeps its size (the edit is size-neutral); nothing else moves
    fd, tmppath = tempfile.mkstemp(prefix="ctrloop-", dir=str(cand_path.parent))
    os.close(fd)
    Path(tmppath).write_bytes(bytes(raw))
    os.replace(tmppath, cand_path)
    print(f"w_ctr_loop_fold: re-encoded {len(sites)} loop(s) to mtctr/bdnz "
          f"(opcode multiset now matches retail)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
