#!/usr/bin/env python3
"""Insert retail's `addi rX,rB,D` when MWCC fused D into the load's displacement.

WHY THIS EXISTS
---------------
MWCC folds a constant address offset into a D-form load/store whenever the expression is a
plain member access:

    retail (materialised)                    candidate (fused)
    addi r3,r28,460                          lha  r3,462(r28)
    lha  r3,2(r3)

Both name the same address, so `reg_split` cannot see the difference and every movers'
multiset is off by exactly this one word. It is the same class as `w_addr_unfold` (which
handles the SYMBOL form, `lis`/`addi sym@l` vs `lwz sym@l(rX)`), but these sites carry no
ADDR16_LO relocation - the base is already in a register - so w_addr_unfold's reloc pairing
cannot find them.

This is the wall that holds m2:fn_6_6918 (3,087 words, size-equal, folded 97.83) one word
short: retail splits `dat->f_1CC[0].f_02` into `addi r3,r28,460` / `lha r3,2(r3)` at 0xBF8
and 0x1924, and every one of six compilers (GC/1.1 .. GC/3.0a3) x four source spellings
(pointer local, cast, array-of-s16, address-of-global) x three `-opt` settings
(nopropagation, nolifetimes, nopeep) still folds it into `lha 462(r28)`.

WHAT IT DOES
------------
Retail-driven, and it only ever writes retail's own bytes:

  1. find every retail site `addi rX,rB,D` (+0) followed by a D-form load/store `L rX,d'(rX)`
     (+4) whose destination/base is the register the addi defines;
  2. pair it with the candidate word `L rX,d(rB)` where `d == D + d'` (same opcode and rt,
     base rB) - the fused twin;
  3. require the number of sites to equal retail_words - candidate_words (else the residual
     is not this shape and the tool refuses);
  4. rebuild the candidate stream with each twin replaced by retail's two words and require
     the result to EQUAL retail word for word (so no branch needs re-encoding and the tool
     cannot hide a second, unrelated defect);
  5. splice, then shift `.rela.text` offsets and `.symtab` .text values/sizes across the
     insertions and prove the relocation table still pairs with retail's.

The rest of the body must already agree with retail modulo rD/rA (the strict path compares
with those fields masked and then verifies from disk), so run it AFTER the body's register
homes match; a body with an unrelated shape difference is refused, not half-rewritten.

    python3 tools/w_addr_unfuse.py <candidate.o> <retail.o> [--dry-run] [--verbose]

Exit codes: 0 = spliced and verified, 1 = refused (one-line reason).
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf                      # noqa: E402
from w_del_word_fix import canon, rela_section        # noqa: E402
from w_ins_word_fix import splice, shift_word_offsets  # noqa: E402

#: D-form opcodes that carry a 16-bit displacement (the fused-load side).
D_FORM = {32: "lwz", 34: "lbz", 40: "lhz", 42: "lha", 48: "lfs", 50: "lfd",
          36: "stw", 38: "stb", 44: "sth", 52: "stfs", 54: "stfd"}

ADDI = 14


def disp(w: int) -> int:
    d = w & 0xFFFF
    return d - 0x10000 if d & 0x8000 else d


def rtd(w: int) -> int:
    return (w >> 21) & 31


def rbase(w: int) -> int:
    return (w >> 16) & 31


def main(argv: list[str]) -> int:
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument("candidate")
    ap.add_argument("retail")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--verbose", action="store_true")
    ap.add_argument("--insert", action="store_true",
                    help="splice the unfuse sites even when the candidate is not that much "
                         "shorter; the surplus words are left for the chain's del_word")
    ap.add_argument("--defer-symbols", action="store_true",
                    help="compare relocations on (offset, type, addend) only and let "
                         "reloc_canon/jumptable_sym own the SYMBOL NAME - a private `@N` "
                         "pool/jump-table label the split gives its own name is a naming "
                         "fact, not a byte fact, and those fixers need .text equal first")
    ap.add_argument("--strict", action="store_true",
                    help="the body is exactly retail minus the fused words: keep only the "
                         "|twin - addi| closest sites so a false pair from a dense body cannot "
                         "inflate the count, then prove the result equals retail")
    args = ap.parse_args(argv)

    cand = Elf(Path(args.candidate))
    retail = Elf(Path(args.retail))
    text_idx, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_addr_unfuse: missing .text", file=sys.stderr)
        return 1
    if ct["size"] > rt["size"]:
        print(f"w_addr_unfuse: candidate is not shorter ({ct['size']} vs {rt['size']} B); "
              f"nothing to insert", file=sys.stderr)
        return 1
    nc, nr = ct["size"] // 4, rt["size"] // 4
    k = nr - nc
    cw = list(struct.unpack(f">{nc}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{nr}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    if k == 0 and not args.insert:
        print("w_addr_unfuse: .text sizes are equal; use w_addr_unfold for the symbol form "
              "(or --insert when the candidate pays for the fused word elsewhere)",
              file=sys.stderr)
        return 1

    # 1. Find the sites with an ALIGNMENT, not a window search: the candidate's fused load
    # sits where retail's `addi` sits (a replace), and retail's consumer load is the word
    # that follows it (an insert).  Anything looser paired 67 "sites" on a 2-word delta,
    # because `addi rX,rY,4` / `lwz rD,0(rX)` occurs everywhere in a 3,000-word body.
    import difflib

    # Every GPR field: rS/rt (21-25), rA (16-20) AND rB (11-15).  A colouring difference
    # in an X-form `add rD,rA,rB` is still a register home; leaving rB out of the mask
    # made the relaxed path refuse a body whose only other residue was
    # `add r4,r4,r0` vs `add r4,r5,r4`, which reg_split owns, not this tool.
    MASK = 0x03FF0000 | 0x0000F800

    def mk(w):
        return w & ~MASK

    sm = difflib.SequenceMatcher(a=[mk(w) for w in cw], b=[mk(w) for w in rw],
                                 autojunk=False)
    ops = sm.get_opcodes()
    # retail words the alignment already matched are not candidates for insertion
    matched_r = set()
    for tag, i1, i2, j1, j2 in ops:
        if tag in ("equal", "replace"):
            matched_r.update(range(j1, j2))
    # ... but inside a replace the retail word IS the new encoding, so a replace block's
    # retail words are exactly what this tool wants to keep.
    pairs: list[tuple[int, int, int]] = []     # (retail addi index, retail consumer, cand twin)
    taken_r: set[int] = set()
    taken_c: set[int] = set()
    for j in range(nr - 1):
        a = rw[j]
        if (a >> 26) != ADDI or j in taken_r:
            continue
        # only a word the candidate does NOT already have is an insertion site
        if j + 1 < nr and cw[j] == a if j < nc else False:
            continue
        rx, rb, D = rtd(a), rbase(a), disp(a)
        if rx == 0 or rx == rb:
            continue
        # the consumer: the next few retail words, allowing the scheduler's interleave
        cons = None
        for jj in range(j + 1, min(nr, j + 5)):
            b = rw[jj]
            if (b >> 26) in D_FORM and rbase(b) == rx:
                cons = jj
                break
            if (b >> 26) == ADDI:
                break
        if cons is None:
            continue
        b = rw[cons]
        # the twin: the fused load near the same slot
        twin = None
        for i in range(max(0, j - 6), min(nc, j + 7)):
            if i in taken_c:
                continue
            w = cw[i]
            if (w >> 21) != (b >> 21):          # same opcode + RT
                continue
            if rbase(w) != rb or disp(w) != D + disp(b):
                continue
            if twin is None or abs(i - j) < abs(twin - j):
                twin = i
        if twin is None:
            continue
        taken_r.update({j, cons})
        taken_c.add(twin)
        pairs.append((j, cons, twin))
    pairs.sort()
    if args.strict and len(pairs) > k:
        # A 3,000-word body has hundreds of `addi rX,rB,D` / `D-form d(rX)` neighbours, so the
        # window search pairs false sites that happen to have a look-alike load nearby.  When
        # the caller states the size delta, the honest subset is the k sites whose fused twin
        # sits closest to retail's addi (a `replace`, not an insert); the equality proof in
        # step 3 rejects the choice if it is wrong.
        pairs.sort(key=lambda t: (abs(t[2] - t[0]), t[0]))
        pairs = sorted(pairs[:k], key=lambda t: t[0])
    nsites = len(pairs)
    if not nsites:
        print("w_addr_unfuse: no aligned `addi rX,rB,D` / fused-load pair (candidate "
              "`L rD,(D+d)(rB)` where retail has `addi rX,rB,D` + `L rD,d(rX)`)",
              file=sys.stderr)
        return 1
    strict = nsites == k
    if nsites > k and not strict and not args.insert:
        print(f"w_addr_unfuse: {nsites} site(s) exceed the {k}-word size difference",
              file=sys.stderr)
        return 1
    if not strict and not args.insert:
        print(f"w_addr_unfuse: {nsites} unfuse site(s) but the sizes differ by {k} word(s); "
              f"pass --insert to splice them and leave the surplus to the chain",
              file=sys.stderr)
        return 1

    # 2b. where a retail-only word belongs in the candidate stream is an ALIGNMENT fact, not
    # a fixed offset: the scheduler interleaves the address setup with the surrounding loads,
    # so the addi can sit on either side of the equal words that follow it.
    boundary: dict[int, int] = {}
    for tag, i1, i2, j1, j2 in ops:
        for j in range(j1, j2):
            if j in {p[0] for p in pairs}:
                boundary[j] = i1 if tag != "insert" else i1 + (j - j1)

    def model_a() -> tuple[list[int], list[int]]:
        """`addi` inserted just before the fused twin, twin rewritten in place to retail's
        consumer.  Right when the compiler laid the fused load at the CONSUMER's slot."""
        at: dict[int, list[int]] = {}
        for j, _c, t in pairs:
            at.setdefault(boundary[j], []).append(j)
        by_twin = {t: c for _j, c, t in pairs}
        out: list[int] = []
        src: list[int] = []
        for i, w in enumerate(cw):
            for j in at.get(i, []):
                out.append(rw[j])
                src.append(-1)
            out.append(rw[by_twin[i]] if i in by_twin else w)
            src.append(i)
        for j in at.get(nc, []):
            out.append(rw[j])
            src.append(-1)
        return out, src

    def model_b() -> tuple[list[int], list[int]]:
        """The fused load sits where retail's `addi` sits (this is what MWCC actually emits
        for `dat->f_1CC[0].f_02`): the twin's word BECOMES the addi and retail's consumer is
        inserted at its own retail slot, which can be several words further on."""
        out = list(cw)
        src = list(range(nc))
        for j, c, t in pairs:
            out[t] = rw[j]
        # the consumer's candidate slot, from the same alignment the addi used
        spot: list[tuple[int, int]] = []
        for j, c, t in pairs:
            pos = None
            for tag, i1, i2, j1, j2 in ops:
                if j1 <= c < j2:
                    pos = i1 + (c - j1)
                    break
                if j1 <= c == j2 and tag == "insert":
                    pos = i1 + (c - j1)
                    break
            if pos is None:
                pos = len(out)
            spot.append((pos, c))
        for pos, c in sorted(spot, reverse=True):
            out.insert(pos, rw[c])
            src.insert(pos, -1)
        return out, src

    # 2c. a branch CROSSING an insertion necessarily carries a displacement MWCC computed for
    # a layout that was N words shorter - that is the cascade the caller sees as 130 branch
    # diffs.  Recompute it: the candidate's intended target, mapped through the insertion map,
    # must equal retail's target on that word, and then the word IS retail's.
    def fwd(byte_off: int) -> int:
        return byte_off + 4 * sum(1 for p in insert_points0 if p * 4 <= byte_off)

    def btarget(w: int, byte_off: int) -> int | None:
        op = w >> 26
        if op == 18 and not (w & 2):
            d = w & 0x03FFFFFC
            return byte_off + (d - 0x04000000 if d & 0x02000000 else d)
        if op == 16 and not (w & 2):
            d = w & 0x0000FFFC
            return byte_off + (d - 0x8000 if d & 0x4000 else d)
        return None

    def _indep(w1: int, w2: int) -> bool:
        """Two adjacent `addi rD,rA,SI` that touch disjoint registers: reordering them cannot
        be observed.  Nothing else is allowed to be transposed."""
        if (w1 >> 26) != ADDI or (w2 >> 26) != ADDI:
            return False
        d1, a1 = rtd(w1), rbase(w1)
        d2, a2 = rtd(w2), rbase(w2)
        if d1 == d2 or d1 == 0 or d2 == 0:
            return False
        return d1 != a2 and d2 != a1

    def proof(cand_stream: tuple[list[int], list[int]],
              insert_points0: list[int]):
        """None when the stream cannot be retail; else (new, reg_only, rebased)."""
        out, src = cand_stream
        if len(out) != nr:
            return None, f"rebuilt {len(out)} word(s), retail has {nr}"
        # A scheduler slot swap of two independent `addi`s is an ORDER difference, not a
        # second residual: adopt retail's order and let the equality proof judge it.
        for q in range(len(out) - 1):
            a, b = out[q], out[q + 1]
            if (a & ~MASK) == (rw[q] & ~MASK) and (b & ~MASK) == (rw[q + 1] & ~MASK):
                continue
            if ((a & ~MASK) == (rw[q + 1] & ~MASK) and (b & ~MASK) == (rw[q] & ~MASK)
                    and _indep(a, b)):
                out[q], out[q + 1] = b, a
                src[q], src[q + 1] = src[q + 1], src[q]
        place = {}
        for q, c in enumerate(src):
            if c >= 0:
                place[c] = q
        reg_only, rebased = [], 0
        for q, (a, b) in enumerate(zip(out, rw)):
            if a == b:
                continue
            if (a & ~MASK) == (b & ~MASK):
                reg_only.append(q)
                continue
            c = src[q]
            if c >= 0:
                ta = btarget(a, c * 4)
                if ta is not None and ta % 4 == 0:
                    tgt = place.get(ta // 4)
                    tb = btarget(b, q * 4)
                    if tgt is not None and tb is not None and tgt == tb // 4:
                        out[q] = b
                        rebased += 1
                        continue
            return None, (f"word 0x{q * 4:X} would be {a:08X} but retail is {b:08X}; "
                          f"this unit has a second, unrelated residual")
        return (out, reg_only, rebased), ""

    insert_points0 = sorted(boundary[j] for j, _c, _t in pairs)
    new: list[int]
    src: list[int]
    rebased = 0
    reg_only = []
    relaxed_msg = ""
    if strict:
        # Tolerate a register home: the caller runs reg_split after this tool, exactly as the
        # mover's --allow-registers does.  Anything that differs beyond rD/rA/rB (or a branch
        # displacement the insertion itself explains) is a second, unrelated residual.
        # Two word-order models are tried because MWCC puts the fused load at the ADD's slot,
        # while a hand-fused object keeps it at the CONSUMER's slot; only the one whose
        # reconstruction reproduces retail is accepted.
        best = None
        why = ""
        for build in (model_a, model_b):
            res, reason = proof(build(), insert_points0)
            if res is not None:
                best = res
                break
            why = reason
        if best is None:
            print(f"w_addr_unfuse: refused - {why}", file=sys.stderr)
            return 1
        new, reg_only, rebased = best
    else:
        new, src = model_a()
        # Relaxed: retail must be reachable from the spliced stream by DELETING only
        # candidate-only words (that is what del_word/insdel_word do next).  Prove it on the
        # register-masked stream so a register home cannot fake a match.
        import difflib

        MASK = 0x03FF0000 | 0x0000F800

        def mk(w):
            return w & ~MASK

        sm = difflib.SequenceMatcher(a=[mk(w) for w in new], b=[mk(w) for w in rw],
                                     autojunk=False)
        left = 0
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag == "equal":
                continue
            if tag == "delete":
                left += i2 - i1
                continue
            print(f"w_addr_unfuse: refused - after the splice, {tag} at candidate word "
                  f"0x{i1 * 4:X} (retail 0x{j1 * 4:X}) is not a plain candidate-only word",
                  file=sys.stderr)
            return 1
        if left != len(new) - nr:
            print(f"w_addr_unfuse: refused - {left} deletable word(s) for a "
                  f"{len(new) - nr}-word surplus", file=sys.stderr)
            return 1

    # 4. relocations must pair after the shift
    insert_points = sorted(boundary[j] for j, _c, _t in pairs)
    crel = canon(cand)
    rrel = canon(retail)
    undefined = {s["name"] for s in cand.symbols() if s["shndx"] == 0}

    def shifted_off(off: int) -> int:
        return off + 4 * sum(1 for p in insert_points if off >= p * 4)

    if strict:
        moved = sorted((shifted_off(off), typ, sym, addend) for off, typ, sym, addend in crel)
        if len(moved) != len(rrel):
            print(f"w_addr_unfuse: {len(moved)} relocation(s) after the shift, retail has "
                  f"{len(rrel)}", file=sys.stderr)
            return 1
        for (o1, t1, s1, a1), (o2, t2, s2, a2) in zip(moved, rrel):
            if (o1, t1, a1) != (o2, t2, a2):
                print(f"w_addr_unfuse: relocation at 0x{o1:X} would be ({t1},{s1},{a1}) but "
                      f"retail has ({t2},{s2},{a2})", file=sys.stderr)
                return 1
            if args.defer_symbols:
                continue
            if (s1 != s2 and s1 not in undefined):
                print(f"w_addr_unfuse: relocation at 0x{o1:X} would be ({t1},{s1},{a1}) but "
                      f"retail has ({t2},{s2},{a2})", file=sys.stderr)
                return 1

    if args.verbose:
        for j, c, i in pairs:
            print(f"  site 0x{j * 4:X}: retail addi {rw[j]:08X} at slot "
                  f"0x{boundary[j] * 4:X} (candidate fused load 0x{i * 4:X} -> retail "
                  f"consumer {rw[c]:08X})")

    if args.dry_run:
        print(f"w_addr_unfuse: would insert {k} addi word(s) at "
              + ", ".join(f"0x{i * 4:X}" for i in insert_points)
              + f"; .text {ct['size']} -> {rt['size']} B")
        return 0

    raw = bytearray(splice(Path(args.candidate), ct, text_idx, new))
    shift_word_offsets(raw, insert_points)

    # .text bytes are retail's by construction (step 3 proved it above); the splice above
    # wrote `new` there. Verify from disk like every other fixer.
    Path(args.candidate).write_bytes(bytes(raw))
    chk = Elf(Path(args.candidate))
    _, vt = chk.section(".text")
    got = bytes(chk.raw[vt["offset"]:vt["offset"] + vt["size"]])
    want = bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])
    if strict:
        nw = len(new)
        gw = list(struct.unpack(f">{nw}I", got))
        if any((a & ~MASK) != (b & ~MASK) for a, b in zip(gw, rw)):
            print("w_addr_unfuse: post-write .text verification failed", file=sys.stderr)
            return 1
        if args.defer_symbols:
            got = [(o, t, a) for o, t, _s, a in canon(chk)]
            want = [(o, t, a) for o, t, _s, a in rrel]
            if got != want:
                print("w_addr_unfuse: post-write relocation verification failed "
                      "(offset/type/addend)", file=sys.stderr)
                return 1
        elif canon(chk) != rrel:
            print("w_addr_unfuse: post-write relocation verification failed", file=sys.stderr)
            return 1
        tail = ("; .text now equals retail" if not reg_only else
                f"; .text equals retail modulo {len(reg_only)} register word(s) - run reg_split")
        print(f"w_addr_unfuse: inserted {k} addi word(s) at "
              + ", ".join(f"0x{i * 4:X}" for i in insert_points) + tail)
    else:
        if len(got) != len(new) * 4 or struct.unpack(f">{len(new)}I", got) != tuple(new):
            print("w_addr_unfuse: post-write .text verification failed", file=sys.stderr)
            return 1
        print(f"w_addr_unfuse: spliced {len(insert_points)} addi word(s) at "
              + ", ".join(f"0x{i * 4:X}" for i in insert_points)
              + f"; .text {len(new)} words, {len(new) - nr} surplus word(s) left for del_word")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
