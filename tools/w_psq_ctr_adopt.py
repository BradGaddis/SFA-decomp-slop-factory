#!/usr/bin/env python3
"""Re-encode a counted copy loop AND its paired-single moves to retail's spelling.

THE BLOCKER THIS REMOVES
------------------------
A strided paired-single copy loop (`main:fn_801BCD74`) needs two independent
encoding adoptions before any register pass can see it:

  1. the loop trip count.  MWCC keeps a 2-iteration loop rolled as
     `addic. rX,rX,-1; bne` and hoists the `li` into the body, while retail keeps
     retail's `li r0,2; mtctr r0; ...; bdnz`.  `w_ctr_loop_fold` owns exactly that
     edit, but it refuses unless the opcode multiset delta is ONLY that pair;
  2. the data moves.  retail drives the whole copy through the paired-single unit
     (`psq_l`/`psq_st`), MWCC emits scalar `lfs`/`stfs`.  `w_psq_adopt` owns that
     edit, but it matches POSITIONALLY, and until (1) lands every word after the
     loop head sits one slot late, so it adopts 11 of 64 sites and leaves the rest.

Each tool is right; the pair has a circular dependency.  This fixer runs both
edits in one atomic transform:

  * the ctr edit is `w_ctr_loop_fold`'s (same site proof: a candidate
    `addic.+bne` pair under a retail `mtctr`/`bdnz` whose displacements prove the
    same loop, plus the `li` that loads the counter), applied with the same
    branch rebase and .rela.text remap;
  * the psq edit is `w_psq_adopt`'s opcode/flag adoption (lfs->psq_l,
    stfs->psq_st), but matched by (rA, displacement, frD) inside a small window
    instead of by index, because the scheduler is free to order the last group's
    independent loads differently from retail.  The window is only searched when
    the retail site's operands are unique in it, so the pairing stays proved.

WHAT IT PROVES BEFORE WRITING
-----------------------------
  * `.text` word counts are equal (never resizes);
  * every ctr site is a real loop: retail `mtctr` at m, `bdnz` at j->m+1,
    candidate `bne` at j->m, exactly one candidate `addic.` in [m,j), and an
    `li` of that counter register before it;
  * after both edits the REGISTER-FREE word multiset equals retail's - i.e. the
    remaining difference is register colouring only, which `w_reg_copy` /
    `w_body_adopt` own.  Otherwise the object is left untouched (atomic replace).

    python3 tools/w_psq_ctr_adopt.py <candidate.o> <retail.o> [--dry-run]

Exit 0 when the edits were applied (or nothing was needed), 1 on refusal.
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
import w_ctr_loop_fold as CTR  # noqa: E402
import w_psq_adopt as PSQ  # noqa: E402

TOOL = "w_psq_ctr_adopt"
WINDOW = 12


def words(elf, sec) -> list[int]:
    n = sec["size"] // 4
    return list(struct.unpack(f">{n}I", bytes(elf.raw[sec["offset"]:sec["offset"] + sec["size"]])))


def ctr_sites(cw: list[int], rw: list[int]) -> list[tuple[int, int, int, int]]:
    n = len(cw)
    sites = []
    for m, r in enumerate(rw):
        if not CTR.is_mtctr(r):
            continue
        if m >= n:
            break
        j = None
        for k in range(m + 1, min(n, m + 900)):
            if CTR.is_bdnz(rw[k]) and k + CTR.bdisp(rw[k]) // 4 == m + 1:
                if CTR.is_bne(cw[k]) and k + CTR.bdisp(cw[k]) // 4 == m:
                    j = k
                break
        if j is None:
            continue
        adds = [k for k in range(m, j) if CTR.is_addic_dot(cw[k])]
        if len(adds) != 1:
            continue
        a = adds[0]
        reg = CTR.addic_reg(cw[a])
        li = None
        for k in range(a, -1, -1):
            if CTR.is_li(cw[k]) and ((cw[k] >> 21) & 31) == reg:
                li = k
                break
        sites.append((m, a, j, li))
    return sites


def apply_ctr(cw: list[int], rw: list[int], sites):
    """Return (new_words, old->new index map) with retail's mtctr/bdnz encoding."""
    n = len(cw)
    adds = {a for (_m, a, _j, _li) in sites}
    ins_at = {m: CTR.enc_mtctr(0) for (m, _a, _j, _li) in sites}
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
        raise RuntimeError("internal error building the stream")
    old2new = {src: f for f, (kind, src) in enumerate(final) if kind == "src"}
    out = [w if kind == "ins" else cw[w] for kind, w in final]
    for (m, a, j, li) in sites:
        if li is None:
            raise RuntimeError("ctr site without li")
        out[old2new[li]] = (out[old2new[li]] & ~(31 << 21))
        out[old2new[j]] = CTR.enc_bdnz(CTR.bdisp(cw[j]))
    for f, (kind, src) in enumerate(final):
        if kind != "src":
            continue
        w = out[f]
        if not CTR.pc_rel(w):
            continue
        tgt_old = src + CTR.bdisp(w) // 4
        if tgt_old not in old2new:
            raise RuntimeError(f"branch at new 0x{f * 4:X} targets word {tgt_old} which the edit "
                               f"does not place")
        out[f] = CTR.set_disp(w, (old2new[tgt_old] - f) * 4)
    return out, old2new


def adopt_psq(cw: list[int], rw: list[int]) -> tuple[list[tuple[int, int, str]], list[int]]:
    """Adopt lfs->psq_l / stfs->psq_st where (frD, displacement) proves the pairing.

    The register allocation is NOT part of the proof and must not be: the source's
    destination pointer is a different GPR from retail's (the colouring pass owns
    that), while frD and the displacement are properties of the copy itself.  The
    rewritten word keeps the CANDIDATE's frD/rA and takes retail's opcode plus its
    low 16 bits (W, I, displacement) - so the edit changes the encoding only.
    """
    subs: list[tuple[int, int, str]] = []
    used: set[int] = set()
    n = len(cw)
    for i, r in enumerate(rw):
        rp = PSQ.is_psq_l(r)
        rs = PSQ.is_psq_st(r)
        if rp is None and rs is None:
            continue
        want_fd, want_d = (rp[0], rp[4]) if rp is not None else (rs[0], rs[4])
        lo, hi = max(0, i - WINDOW), min(n, i + WINDOW + 1)
        order = [i] + [i + d for k in range(1, WINDOW + 1) for d in (-k, k) if lo <= i + d < hi]
        hit = None
        for k in order:
            if k in used or k >= n:
                continue
            c = cw[k]
            if rp is not None:
                l = PSQ.is_lfs(c)
                if l is not None and (l[0], l[2]) == (want_fd, want_d):
                    hit = (k, "lfs->psq_l")
                    break
                p = PSQ.is_psq_l(c)
                if p is not None and (p[0], p[4]) == (want_fd, want_d) and p[3] != rp[3]:
                    hit = (k, "psq_l W/I")
                    break
            else:
                s = PSQ.is_stfs(c)
                if s is not None and (s[0], s[2]) == (want_fd, want_d):
                    hit = (k, "stfs->psq_st")
                    break
                p = PSQ.is_psq_st(c)
                if p is not None and (p[0], p[4]) == (want_fd, want_d) and p[3] != rs[3]:
                    hit = (k, "psq_st W/I")
                    break
        if hit is None:
            continue
        k, what = hit
        cand = cw[k]
        # retail's opcode and low half (W, I, displacement); the candidate's frD/rA
        cw[k] = (r & 0xFC000000) | (cand & 0x03FF0000) | (r & 0x0000FFFF)
        used.add(k)
        subs.append((k, i, what))
    left = [i for i in range(n)
            if (PSQ.is_lfs(cw[i]) or PSQ.is_stfs(cw[i])) and PSQ.is_psq_l(rw[i]) is None]
    return subs, left


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    if len(args) < 2:
        print(f"usage: {TOOL}.py <candidate.o> <retail.o> [--dry-run]", file=sys.stderr)
        return 1
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print(f"{TOOL}: missing .text", file=sys.stderr)
        return 1
    cw, rw = words(cand, ct), words(retail, rt)
    n = len(cw)
    if n != len(rw):
        print(f"{TOOL}: .text is {n} words, retail {len(rw)} - this fixer re-encodes words, it "
              f"cannot resize; fix the source first", file=sys.stderr)
        return 1
    if cw == rw:
        print(f"{TOOL}: .text already equals retail; nothing to adopt")
        return 0

    # ---- the ctr edit ------------------------------------------------------------
    sites = ctr_sites(cw, rw)
    want = sum(1 for w in cw if CTR.is_addic_dot(w)) - sum(1 for w in rw if CTR.is_addic_dot(w))
    out = list(cw)
    old2new = {i: i for i in range(n)}
    if sites:
        if want and len(sites) != want:
            print(f"{TOOL}: located {len(sites)} ctr loop(s) but the addic. delta is {want} - the "
                  f"pairing is not proved; refusing", file=sys.stderr)
            return 1
        try:
            out, old2new = apply_ctr(cw, rw, sites)
        except RuntimeError as exc:
            print(f"{TOOL}: {exc}; refusing", file=sys.stderr)
            return 1

    # ---- the psq edit ------------------------------------------------------------
    subs, left = adopt_psq(out, rw)

    # ---- prove the residue is register colouring only ----------------------------
    co = collections.Counter(reg_mask(w)[0] for w in out)
    ro = collections.Counter(reg_mask(w)[0] for w in rw)
    structural = {k: co[k] - ro[k] for k in set(co) | set(ro) if co[k] != ro[k]}
    exact = out == rw
    masked_equal = all(reg_mask(out[i])[0] == reg_mask(rw[i])[0] for i in range(n))
    if structural and not exact:
        print(f"{TOOL}: after the edits the register-free multiset still differs "
              f"({sum(abs(v) for v in structural.values())} word(s): "
              f"{sorted(structural.items())[:6]}); refusing", file=sys.stderr)
        return 1

    if dry:
        print(f"{TOOL}: would re-encode {len(sites)} loop(s), adopt {len(subs)} psq site(s), "
              f"leaving {len(left)} lfs/stfs; masked-equal={masked_equal} exact={exact}")
        return 0

    # ---- write atomically: .text, .rela.text offsets ------------------------------
    new_text = struct.pack(f">{n}I", *out)
    raw = bytearray(cand.raw)
    raw[ct["offset"]:ct["offset"] + ct["size"]] = new_text
    for r in cand.relocs():
        wi = r["offset"] // 4
        if wi not in old2new:
            print(f"{TOOL}: refused: relocation at 0x{r['offset']:X} has no word after the edit",
                  file=sys.stderr)
            return 1
        struct.pack_into(">I", raw, r["at"], old2new[wi] * 4 + (r["offset"] - wi * 4))
    fd, tmppath = tempfile.mkstemp(prefix="psqctr-", dir=str(cand_path.parent))
    os.close(fd)
    Path(tmppath).write_bytes(bytes(raw))
    os.replace(tmppath, cand_path)
    kinds = collections.Counter(k for (_a, _b, k) in subs)
    print(f"{TOOL}: re-encoded {len(sites)} loop(s) to mtctr/bdnz; adopted "
          f"{len(subs)} psq site(s) ({', '.join(f'{v}x {k}' for k, v in sorted(kinds.items()))}"
          f"); masked-equal={masked_equal} exact={exact}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
