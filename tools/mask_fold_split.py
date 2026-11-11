#!/usr/bin/env python3
"""Un-fuse MWCC's "index = x & ~1" rotate mask into retail's two-word form.

WHY THIS EXISTS
---------------
MWCC often folds a right shift and the `& ~1` that follows it into ONE `rlwinm`:

    retail                              candidate
    srwi  r0,r0,19          ; x         rlwinm r0,r12,13,19,30 ; (x & ~1) fused
    clrrwi r11,r0,1         ; x & ~1    srwi   r12,r12,19      ; x kept separately

Both forms are TWO words, so the body is size-equal and every other word is right;
`reg_split` still refuses because the register-masked instruction multiset differs
(`(21,13,19,30)` against retail's `(21,0,0,30)`), and `w_insdel_word_fix` can only
trade one word per pass, so a four-site body needs seven hand-run passes.

The rewrite is derived from the two instructions, never by copying a word:

  * the fused word keeps its source, destination and Rc and takes retail's SH/MB
    with ME=31, so it becomes the plain shift that materialises `x`;
  * the candidate's separate `x` word becomes `clrrwi rD,rX,1` (rotl 0, mask 0..30),
    i.e. the index computed from `x`.

That leaves the register-masked multiset equal to retail's, and the actual
colouring/reordering is handed to tools/w_reg_split_alias.py, exactly as
tools/w_fuse_split_fix.py does.

WHAT IT MAY CHANGE
------------------
Only the two words of a detected site.  A site is accepted only when ALL of the
following hold, at the SAME word indices in candidate and retail:

  * candidate[i]  = rlwinm rA,rS,SH,MB,ME   with ME != 31
  * candidate[j]  = rlwinm rB,rS,SH,MB,31   (same SH/MB/source, ME=31, same Rc)
  * retail[i]     = rlwinm ...,SH',MB,31    (same MB and Rc)
  * retail[j]     = clrrwi  (rlwinm ...,0,0,30) whose source is retail[i]'s dest
  * no relocation sits on either word.

If no site matches the tool refuses and leaves the object untouched.

GATE
    * .text size is unchanged (the rewrite is size-neutral);
    * after the rewrite, w_reg_split_alias must close the remaining colouring;
    * the final object's `.text` must equal retail byte for byte and its relocation
      stream must equal retail's (offset, type, symbol name, addend).  On any
      failure the candidate is left exactly as it was found.

    python3 tools/mask_fold_split.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = .text and .rela.text equal retail, 1 = refused.
"""
from __future__ import annotations

import shutil
import struct
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402
import w_reg_split_alias as W  # noqa: E402
import w_fuse_split_fix as FS  # noqa: E402


# ---- rlwinm field helpers ------------------------------------------------------
# encoding: op(6) | RS(5) | RA(5) | SH(5) | MB(5) | ME(5) | Rc(1)

def is_rlwinm(w: int) -> dict | None:
    if (w >> 26) != 21:
        return None
    return {"rs": (w >> 21) & 31, "ra": (w >> 16) & 31,
            "sh": (w >> 11) & 31, "mb": (w >> 6) & 31,
            "me": (w >> 1) & 31, "rc": w & 1}


def enc_rlwinm(rs: int, ra: int, sh: int, mb: int, me: int, rc: int) -> int:
    return (21 << 26) | (rs << 21) | (ra << 16) | (sh << 11) | (mb << 6) | (me << 1) | rc


def is_clrrwi(w: int) -> dict | None:
    f = is_rlwinm(w)
    if f is None or f["sh"] != 0 or f["mb"] != 0 or f["me"] != 30:
        return None
    return f


# ---- detection ----------------------------------------------------------------

def find_sites(cw: list[int], rw: list[int], crel_words: set[int]) -> list[tuple[int, int]]:
    """Return [(fused_index, x_index)] proven against retail at the same indices."""
    sites: list[tuple[int, int]] = []
    used: set[int] = set()
    n = min(len(cw), len(rw))
    for i in range(n):
        ci = is_rlwinm(cw[i])
        if ci is None or ci["me"] == 31 or i in used:
            continue
        if i in crel_words:
            continue                      # a relocated mask is not this construct
        ri = is_rlwinm(rw[i])
        if ri is None or ri["me"] != 31 or ri["mb"] != ci["mb"] or ri["rc"] != ci["rc"]:
            continue
        for j in range(i + 1, min(n, i + 4)):
            cj = is_rlwinm(cw[j])
            if cj is None or j in used or j in crel_words:
                continue
            if not (cj["me"] == 31 and cj["sh"] == ci["sh"] and cj["mb"] == ci["mb"]
                    and cj["rs"] == ci["rs"] and cj["rc"] == ci["rc"]):
                continue
            rj = is_clrrwi(rw[j])
            if rj is None or rj["rs"] != ri["ra"] or rj["rc"] != cj["rc"]:
                continue
            sites.append((i, j))
            used.update((i, j))
            break
    return sites


def apply_transform(cand: Elf, retail: Elf, cand_path: Path, dry: bool) -> int:
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("mask_fold_split: missing .text", file=sys.stderr)
        return 1
    n, m = ct["size"] // 4, rt["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{m}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    if n != m:
        print(f"mask_fold_split: .text sizes differ ({n} vs {m} words); this fixer is "
              "size-neutral", file=sys.stderr)
        return 1
    crel_words = {r["offset"] // 4 for r in cand.relocs()}

    sites = find_sites(cw, rw, crel_words)
    if not sites:
        print("mask_fold_split: no fused rlwinm/clrrwi pair to split", file=sys.stderr)
        return 1

    new_words = list(cw)
    for i, j in sites:
        ci, cj, ri = is_rlwinm(cw[i]), is_rlwinm(cw[j]), is_rlwinm(rw[i])
        # The shift that materialises x: retail's SH/MB with ME=31, candidate's registers.
        new_words[i] = enc_rlwinm(ci["rs"], ci["ra"], ri["sh"], ri["mb"], 31, ci["rc"])
        # The index: clrrwi rD, (the register word i just filled), 1.
        new_words[j] = enc_rlwinm(ci["ra"], cj["ra"], 0, 0, 30, cj["rc"])

    report = ", ".join(f"0x{i * 4:X}/0x{j * 4:X}" for i, j in sites)
    if dry:
        tmpdir = Path(tempfile.mkdtemp(prefix="mask_fold_split_"))
        target = tmpdir / cand_path.name
    else:
        target = cand_path
    try:
        raw = bytearray(cand.raw)
        off = ct["offset"]
        raw[off:off + len(new_words) * 4] = struct.pack(f">{len(new_words)}I", *new_words)
        target.write_bytes(raw)

        # The residual after the split is pure colouring/order; reg_split owns it.
        rc = W.main([str(target), str(retail.path)])
        if rc != 0:
            if not dry:
                target.write_bytes(cand.raw)
            print("mask_fold_split: refused, w_reg_split_alias could not close the "
                  "remaining colouring", file=sys.stderr)
            return 1

        check = Elf(target)
        _, vt = check.section(".text")
        wok = (vt["size"] == rt["size"]
               and bytes(check.raw[vt["offset"]:vt["offset"] + vt["size"]])
               == bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]]))
        wok = wok and FS.canon(check) == FS.canon(retail)
        if not wok:
            if not dry:
                target.write_bytes(cand.raw)
            print("mask_fold_split: post-transform verification failed "
                  "(.text or relocations differ from retail)", file=sys.stderr)
            return 1
    finally:
        if dry:
            shutil.rmtree(tmpdir, ignore_errors=True)

    verb = "would rewrite" if dry else "rewrote"
    print(f"mask_fold_split: {verb} {len(sites)} site(s) [{report}]; "
          ".text and .rela.text equal retail")
    return 0


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: mask_fold_split.py <candidate.o> <retail.o> [--dry-run]")
    dry = "--dry-run" in argv
    cand_path, retail_path = Path(argv[0]), Path(argv[1])
    return apply_transform(Elf(cand_path), Elf(retail_path), cand_path, dry)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
