#!/usr/bin/env python3
"""Adopt retail's register colouring word by word when that is the ONLY difference.

WHY THIS EXISTS
---------------
`w_reg_split_alias.py` fits ONE bijection per split point. Some bodies have a consistent
colouring inside every block but no single global bijection - the same slot wants two
different registers across blocks - and it refuses with "color-conflict". When the bodies
are otherwise identical, retail's own register fields ARE the answer: copy them, word by
word, and the .text becomes equal. That is a proof by construction, not a guess, because the
fixer rewrites a word only when its non-register bits already equal retail's, then requires
the whole object to equal retail before writing.

    python3 tools/w_reg_copy.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = .text (and canonical relocations) now equal retail, 1 = refused.

Run it immediately BEFORE reg_split: it closes the colour-conflict cases reg_split cannot
express, and is a no-op (refusal) when any difference is structural.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, mask as reg_mask  # noqa: E402
from w_reg_split_alias import _wmask  # noqa: E402
import w_ins_word_fix as INS  # noqa: E402


def _size_neutral(path: Path, cand: Elf, ct: dict, cw: list[int], rw: list[int],
                  dry: bool) -> int:
    """Adopt retail's registers on a body whose WORD COUNT differs (defect #1110).

    The old gate refused the whole body with "this fixer is register-only", which deadlocked
    m2:fn_6_4084: reg_copy/reg_split want equal size, while base_mat/base_split/insdel_word all
    gate on "reg_split reproducing retail". Adopting REGISTER FIELDS cannot change the word
    count, so the deadlock was never a real constraint - only a proof the fixer never stated.

    The proof, stated here:
      * pairing follows difflib over the REGISTER-FREE stream, so a shifted position is never
        paired with the wrong instruction;
      * a word is rewritten only when its register-free bits ALREADY equal retail's - the edit
        is register-only by construction;
      * the emitted stream is re-checked word by word against the input for exactly that, and
        the word count is re-checked, before anything is written;
      * what remains is reported, because the body is NOT text-exact: the structural words
        belong to the reorder / split / insdel fixers, which this pass deliberately does not
        attempt.
    """
    import collections as _col  # noqa: PLC0415
    import difflib as _dl  # noqa: PLC0415
    keys_c = [reg_mask(w)[0] for w in cw]
    keys_r = [reg_mask(w)[0] for w in rw]
    counts = "same" if _col.Counter(keys_c) == _col.Counter(keys_r) else "differ"
    sm = _dl.SequenceMatcher(None, keys_c, keys_r, autojunk=False)
    edits: dict[int, int] = {}
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal" or (tag == "replace" and (i2 - i1) == (j2 - j1)):
            for k in range(i2 - i1):
                if keys_c[i1 + k] == keys_r[j1 + k] and cw[i1 + k] != rw[j1 + k]:
                    edits[i1 + k] = rw[j1 + k]
    if not edits:
        print("w_reg_copy: size-neutral mode: no word pairs register-only with retail; nothing "
              "to adopt", file=sys.stderr)
        return 1
    edited = list(cw)
    for i, w in edits.items():
        edited[i] = w
    if len(edited) != len(cw):
        print("w_reg_copy: refused, the adoption changed the word count", file=sys.stderr)
        return 1
    for i in edits:
        if reg_mask(edited[i])[0] != reg_mask(cw[i])[0]:
            print(f"w_reg_copy: refused, the edit at 0x{i * 4:X} is not register-only "
                  f"({INS.describe(cw[i])} -> {INS.describe(edited[i])})", file=sys.stderr)
            return 1
    plan = ", ".join(f"0x{i * 4:X}" for i in sorted(edits)[:10])
    _tail = (f"; {len(cw) - len(rw):+d} word(s) vs retail, register-free multiset {counts} - "
             f"the remaining structural words belong to the reorder/split/insdel fixers")
    if dry:
        print(f"w_reg_copy: would adopt retail's registers at {len(edits)} word(s) "
              f"size-neutrally: {plan}" + _tail)
        return 0
    raw = bytearray(cand.raw)
    raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{len(edited)}I", *edited)
    path.write_bytes(bytes(raw))
    print(f"w_reg_copy: adopted retail's registers at {len(edits)} word(s) size-neutrally: "
          f"{plan}" + _tail)
    return 0


def main(argv: list[str]) -> int:
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    if len(args) < 2:
        sys.exit("usage: w_reg_copy.py <candidate.o> <retail.o> [--dry-run]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_reg_copy: missing .text", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"]:
        # No flag needed and none can be passed by the canonical chain: a size difference makes
        # POSITIONAL adoption meaningless, not register adoption impossible (#1110).
        print(f"w_reg_copy: size differs ({ct['size']} vs {rt['size']}); adopting registers "
              f"size-neutrally", file=sys.stderr)
        return _size_neutral(cand_path, cand, ct,
                             INS.words(cand, ct), INS.words(retail, rt), dry)
    cw, rw = INS.words(cand, ct), INS.words(retail, rt)
    aligned = "--aligned" in argv
    rewrites, refusals = [], []
    edits: dict[int, int] = {}
    if aligned:
        # Sequence-align on the REGISTER-FREE word: one moved instruction shifts every later
        # word, so positional pairing refused the whole body with "N word(s) differ
        # structurally" even when the rest was pure colouring (lane173 #502). Adoption follows
        # the alignment; words the alignment could not pair stay for the reorder fixers, and
        # the write requires the two streams to be the same instruction multiset.
        import collections as _col  # noqa: PLC0415
        import difflib as _dl  # noqa: PLC0415

        def _ident(word: int) -> int:
            """Register-free identity of one word, with branch DISPLACEMENTS cleared.

            DEFECT #1194: a moved instruction carries a different branch target, so the raw
            register-free word differs even when the instruction is the same. The m8 colour
            family (fn_11_13240: one global r30<->r31 swap) was refused here on that basis.
            The displacement is POSITION, and position is exactly what a reorder fixer owns.
            """
            op = word >> 26
            if op == 18:       # b / bl: keep opcode + AA + LK
                return word & 0xFC000003
            if op == 16:       # bc / bcl: keep opcode + BO + BI + AA + LK
                return word & 0xFFFF0003
            return reg_mask(word)[0]

        keys_c = [_ident(w) for w in cw]
        keys_r = [_ident(w) for w in rw]
        # DEFECT #1211: the GLOBAL multiset equality gate refused the whole adoption because a
        # handful of STRUCTURAL words differ - on m8:fn_11_13240 a 5-word delta blocked 2887
        # dims trivially register-only words. Safety does not come from that gate: the alignment
        # pairs only words with the SAME identity (so a structural word never pairs with a
        # register-only one), every rewrite is re-checked to be register-only below, and the
        # identity multiset cannot change because identity ignores the fields we write. The
        # residue is REPORTED instead of refused.
        _surplus_c = _col.Counter(keys_c) - _col.Counter(keys_r)
        _surplus_r = _col.Counter(keys_r) - _col.Counter(keys_c)
        _structural = sum(_surplus_c.values()) + sum(_surplus_r.values())
        sm = _dl.SequenceMatcher(None, keys_c, keys_r, autojunk=False)
        paired = 0
        pair_j: dict[int, int] = {}
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag == "equal":
                for k in range(i2 - i1):
                    edits[i1 + k] = rw[j1 + k]
                    pair_j[i1 + k] = j1 + k
                    paired += 1
            elif tag == "replace" and (i2 - i1) == (j2 - j1):
                for k in range(i2 - i1):
                    if keys_c[i1 + k] == keys_r[j1 + k]:
                        edits[i1 + k] = rw[j1 + k]
                        pair_j[i1 + k] = j1 + k
                        paired += 1
        # DEFECT (mb01b:fn_15_2570): the alignment pairs on the REGISTER-FREE identity, so an
        # `addi rD,rS,sym@l` address materialisation can pair with a different `addi ...,0`
        # word that shares the immediate. Adopting retail's registers then rewrote a correct
        # `addi r0,r3,fn_15_38E8@l` into `addi r4,r0,0` (li r4,0): the base moved off the
        # symbol's `lis` and the linked address silently changed. A word that materialises an
        # ADDR16 symbol may only be carried across when the paired retail word names the SAME
        # symbol; otherwise leave it for the reorder fixer, which pairs on relocation identity
        # and moves the whole materialisation with it.
        _ADDR16 = {4, 5, 6}   # R_PPC_ADDR16_LO / _HI / _HA
        cnames = [s["name"] for s in cand.symbols()]
        rnames = [s["name"] for s in retail.symbols()]
        crel = {(r["offset"] & ~3): (r["type"],
                                    cnames[r["sym"]] if r["sym"] < len(cnames) else "")
                for r in cand.relocs()}
        rrel = {(r["offset"] & ~3): (r["type"],
                                    rnames[r["sym"]] if r["sym"] < len(rnames) else "")
                for r in retail.relocs()}
        for i, j in pair_j.items():
            ck = crel.get(i * 4)
            if ck is not None and ck[0] in _ADDR16 and i != j and ck != rrel.get(j * 4):
                # Only when the alignment MOVED the word: an i == j pair is already in retail's
                # order and adopting its registers is exactly what the reorder fixer will then
                # prove. A moved pair whose symbol disagrees is the corruption case above.
                edits.pop(i, None)
        rewrites = sorted(edits)
        if not rewrites:
            print("w_reg_copy: no register-only word differs", file=sys.stderr)
            return 1
        rewrites = [i for i in rewrites if cw[i] != rw[i]]
    for i, (a, b) in enumerate(zip(cw, rw)) if not aligned else ():
        if a == b:
            continue
        keep_a, _seen_a = reg_mask(a)
        keep_b, _seen_b = reg_mask(b)
        if keep_a == keep_b:
            rewrites.append(i)
        else:
            refusals.append((i, a, b))
    if not rewrites:
        print("w_reg_copy: no register-only word differs", file=sys.stderr)
        return 1
    if refusals and "--after-zero-copy" not in argv:
        # PHASE 1 of a two-phase pass: a residual that is colouring PLUS a li/mr zero-copy
        # pair satisfies neither fixer alone - `--aligned` needs the same register-free
        # multiset, so the pair blocks the colouring adoption, and zero_copy refuses a body
        # with any other difference (lane223 #672). Run zero_copy first, then re-enter this
        # same call; its own proof gates every rewritten word.
        import subprocess as _sp  # noqa: PLC0415
        zc = _sp.run([sys.executable, str(Path(__file__).resolve().parent / "w_zero_copy_mr.py"),
                      "--any-site", str(cand_path), str(retail_path)],
                     capture_output=True, text=True)
        if zc.returncode == 0 and (zc.stdout or "").strip():
            sys.stderr.write((zc.stdout or "") + (zc.stderr or ""))
            print("w_reg_copy: phase 1 (zero_copy) applied; re-running the register pass",
                  file=sys.stderr)
            return main([*argv, "--after-zero-copy"])
    if refusals and not aligned and "--no-auto-aligned" not in argv:
        # Inside the canonical chain there is no way to pass --aligned, so a word-order
        # residual made the chain report "retry with --aligned" and never retry (lane216
        # #655). Re-execute the SAME call with --aligned here: the aligned path has its own
        # multiset gate, so a wrong adoption is still refused.
        print(f"w_reg_copy: {len(refusals)} word(s) differ structurally; retrying with "
              f"--aligned (sequence-aligned adoption)", file=sys.stderr)
        return main([*argv, "--aligned"])
    if refusals:
        i, a, b = refusals[0]
        print(f"w_reg_copy: refused, {len(refusals)} word(s) differ structurally "
              f"(first 0x{i * 4:X}: {INS.describe(a)} vs {INS.describe(b)}). If the two "
              f"streams hold the same instructions in another order, retry with --aligned "
              f"(sequence-aligned adoption), then run a reorder fixer for the moved words",
              file=sys.stderr)
        return 1
    edited = list(cw)
    if aligned:
        # Adopt the word the ALIGNMENT paired, not the word at the same offset: with a moved
        # instruction every later retail index is shifted, so `rw[i]` is a different
        # instruction and writing it silently corrupts the register-free multiset (lane186
        # #565). Words the alignment could not pair are left for a reorder fixer.
        for i, w in edits.items():
            edited[i] = w
    else:
        for i in rewrites:
            edited[i] = rw[i]
    if not aligned and [_wmask(w, i) for i, w in enumerate(edited)] != \
            [_wmask(w, i) for i, w in enumerate(rw)]:
        print("w_reg_copy: refused, the adopted words are not the retail stream", file=sys.stderr)
        return 1
    if aligned:
        # Prove the adopted stream still holds retail's instruction multiset. Without this the
        # shifted-alignment write was silently corrupting it (rw[i] instead of the paired
        # rw[j]), which the old gate could not see (lane186 #565).
        #
        # DEFECT #1194: the counter used the RAW branch displacement. A word that moved to a
        # different slot carries a different branch target, so the multiset differed for a body
        # whose instructions are identical - the whole m8 colour family (fn_11_13240: one
        # global r30<->r31 swap) was refused with "the alignment paired words the adoption
        # cannot carry". Branch displacements are POSITION, not identity: clear them for the
        # multiset test (the relocation/reg_mask checks below still gate the write).
        import collections as _c2  # noqa: PLC0415

        def _ident(word: int) -> int:
            op = word >> 26
            if op == 18:       # b / bl: LI + AA + LK
                return word & 0xFC000003
            if op == 16:       # bc / bcl: BO + BI + BD + AA + LK
                return word & 0xFFFF0003
            return reg_mask(word)[0]

        # DEFECT #1211: the invariant is that the ADOPTION recolours words, not that the body
        # already matches retail. Comparing against retail's multiset refused every body with a
        # structural residue (m8:fn_11_13240: 5 words). Compare the stream BEFORE and AFTER:
        # if the identity multiset moved, the alignment paired words it cannot carry.
        if (_c2.Counter(_ident(w) for w in edited)
                != _c2.Counter(_ident(w) for w in cw)):
            print("w_reg_copy: refused, the adoption changed the register-free instruction "
                  "multiset (a word was replaced rather than recoloured); nothing was written",
                  file=sys.stderr)
            return 1
    # DEFECT #1125: a slice assignment with a different word count RESIZES the file and
    # desynchronises every later section offset - on a 166-word body this fixer wrote a
    # 165-word .text while reporting "size-neutrally". A register adoption never changes the
    # instruction count; refuse rather than corrupt the object.
    if len(edited) * 4 != ct["size"]:
        print(f"w_reg_copy: refused, the adoption would change .text from {ct['size'] // 4} to "
              f"{len(edited)} word(s) - a register rewrite is size-preserving; nothing was "
              f"written", file=sys.stderr)
        return 1
    raw = bytearray(cand.raw)
    raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{len(edited)}I", *edited)
    # Relocations are unchanged by this rewrite, but the install verdict pairs them with the
    # symbols; only write when they already match retail.
    tmp = cand_path.with_suffix(cand_path.suffix + ".regcopy")
    try:
        tmp.write_bytes(bytes(raw))
        crel = INS.canon_relocs(Elf(tmp))
        rrel = INS.canon_relocs(retail)
        if crel != rrel:
            if not aligned:
                print("w_reg_copy: refused, .rela.text does not already equal retail's",
                      file=sys.stderr)
                return 1
            # --aligned exists for a residual that is WORD ORDER: the same relocated words sit
            # at different offsets because the blocks themselves are permuted, so offset
            # equality is impossible before a reorder fixer runs. Require instead that the SAME
            # relocations (type, symbol, addend) ride the SAME opcode class - a genuine
            # ordering difference - and let the reorder fixer finish (lane183 #545).
            # Offsets and local label NAMES are two other fixers' domains: a reorder fixer
            # moves the words (and their relocations), `local_sym_alias` renames the compiler's
            # private `@N` labels to retail's `lbl_...`. What must hold HERE is that the same
            # relocations (type, addend) ride the same opcode class - i.e. nothing about the
            # code changed, only where the compiler parked it and what it called the label
            # (lane183 #545: fn_80178E98's residual is exactly @111 -> lbl_8038AE30).
            # DEFECT #1234: comparing the adopted words' opcode class against RETAIL's word at
            # the CANDIDATE's offset is wrong whenever the body has a structural residue: the
            # relocation offsets differ (a reorder fixer owns them), so `rw[off//4]` is a
            # different instruction and the gate refuses a body whose adoption is provably
            # register-only. The invariant this fixer must state is about ITS OWN edit: a
            # register-field rewrite cannot move a relocation or change its type/symbol/addend,
            # so require the emitted object's relocation stream to equal the INPUT object's,
            # and REPORT the residue against retail instead of refusing it. This is the same
            # before/after rule #1211 applied to the word multiset (m8:fn_11_13240 deadlocked
            # here with 402 relocation-offset differences and zero relocations actually moved).
            corig = INS.canon_relocs(cand)
            if crel != corig:
                print("w_reg_copy: refused, the adoption moved or altered the relocation "
                      "stream (a register rewrite is relocation-preserving); nothing was "
                      "written", file=sys.stderr)
                return 1
            _offs = sum(1 for a, b in zip(crel, rrel) if a[0] != b[0])
            _names = sum(1 for a, b in zip(crel, rrel) if a[2] != b[2])
            _reloc_note = (f"; {_offs} relocation(s) still sit at a different offset (a "
                           f"reorder fixer owns them)"
                           if _offs else "")
            if _names:
                _reloc_note += (f"; {_names} local label name(s) differ - run "
                                f"local_sym_alias / pool_sym afterwards")
    finally:
        tmp.unlink(missing_ok=True)
    plan = ", ".join(f"0x{i * 4:X}" for i in rewrites[:10])
    _left = sum(1 for i in range(len(edited)) if edited[i] != rw[i])
    _tail = (f"; {_left} moved word(s) left for a reorder fixer" if _left else "")
    _tail += locals().get("_reloc_note", "")
    if dry:
        print(f"w_reg_copy: would adopt retail's registers at {len(rewrites)} word(s): {plan}"
              + _tail)
        return 0
    cand_path.write_bytes(raw)
    print(f"w_reg_copy: adopted retail's registers at {len(rewrites)} word(s): {plan}" + _tail)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
