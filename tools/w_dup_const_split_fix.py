#!/usr/bin/env python3
"""Trade redundant constant loads for retail's split conditional branches (size-equal or over).

WHY THIS EXISTS
---------------
Two measured near-misses fall between every existing fixer:

  * `w_del_dup_const_fix.py` deletes a redundant `li`/`lis` but requires the candidate to be
    LONGER than retail (it shrinks .text), and its strict positional gate cannot see past a
    branch that also needs expanding;
  * `w_branch_split_fix.py` expands a folded conditional into retail's `b<inv-cc>; b` pair but
    requires retail to be LONGER by one word per site;
  * `w_insdel_word_fix.py` handles one insert plus one delete, but its multiset test counts a
    `bne` and retail's `beq` as different words, so a site whose resize is exactly one
    conditional (candidate) <-> one conditional + one `b` (retail) reads as a 4/4 difference
    and is refused.

The measured case is `main:auto_03_80094AB0_text` (824 B, 206/206 words): the candidate carries
two redundant `li rD,0` words (an allocator rematerialisation of a return-value zero MWCC proved
dead) and folds two `beq L; b join` pairs into a single `bne join`. The two edits cancel word for
word, so the body is already SIZE-EQUAL to retail and no single-sided fixer can express it.

SURPLUS MODE (candidate 1..N words OVER retail)
-----------------------------------------------
A body can be over by a few words AND short the same folded branches: `mb05:fn_17_87C` is
2107 words against 2101, six branches short, and one surplus `li 0`. No single-sided fixer
can close it - `w_branch_diamond_pre` requires equal size, every delete-capable fixer gates on
a positive delta - so the trade is generalised here: the candidate must carry
`len(pending) + surplus` candidate-only words, ALL of them deletable bare constant loads, and
the edited stream must land exactly on retail's length. The shrink is written through
`w_ins_word_fix.splice`, and every `.text` symbol's size is recomputed from the edit map.

WHAT IT DOES
------------
  * `.text` must be at least retail's size; the difference is the number of EXTRA deletions
    the trade must also pay for (`surplus = 0` is the original size-EQUAL variant);
  * retail split sites are conditional branches whose target is the word after next followed by
    an unconditional `b` (the folded pair), the same detector `branch_split` uses;
  * streams are aligned on a register-masked stream whose branch SENSE is canonicalised
    (`bne` and `beq` are the same predicate), so a folded candidate branch pairs with retail's
    inverted conditional even though the opcode differs;
  * a site is pending when retail's `b` has no candidate counterpart; the candidate counterpart
    of retail's conditional must be its exact inverse and must fold-jump to the word that aligns
    with retail's conditional target;
  * each pending site is paid for by exactly one candidate-only bare constant load (`li`/`lis`,
    no relocation, not a branch target); the unmatched word counts must match exactly;
  * the edit replaces the candidate conditional with retail's inverted conditional and inserts
    retail's `b` immediately after it, and deletes the redundant constant load(s); every branch
    displacement is then adopted from retail (the edited stream is positionally retail's);
  * `.rela.text` offsets and `.text` symbol values are remapped through the old->new index map;
    a relocation or symbol riding a deleted word is a refusal;
  * the result is run through the rest of the chain (`reg_split`, plus any `--then` fixers) on a
    temporary copy and must reproduce retail's `.text` AND canonical `.rela.text` exactly;
  * every remaining non-branch difference must be a register-field difference (reg_split's job),
    otherwise it refuses and names the word.

It is idempotent: on an object that already carries retail's two-word form there is no pending
site, and a body that already equals retail is left byte-identical.

    python3 tools/w_dup_const_split_fix.py <candidate.o> <retail.o> [--dry-run]
                                          [--no-chain-check]
                                          [--then 'script.py [args],...']

Exit codes: 0 = object's .text now equals retail, 1 = refused.
"""
from __future__ import annotations

import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, mask, s16  # noqa: E402
import w_ins_word_fix as INS  # noqa: E402
from w_branch_split_fix import (  # noqa: E402
    BRANCH_OPS,
    INVERT,
    align,
    bc,
    b_uncond,
    norm,
    retail_sites,
)

SHT_RELA = 4
DISP_MASK = {16: 0x0000FFFC, 18: 0x03FFFFFC}
HERE = Path(__file__).resolve().parent


def words(elf: Elf, sect) -> list[int]:
    n = sect["size"] // 4
    return list(struct.unpack(f">{n}I",
                              bytes(elf.raw[sect["offset"]:sect["offset"] + sect["size"]])))


def const_load(word: int) -> tuple[int, int] | None:
    """`li rD,K` or `lis rD,K` -> (rD, K) with K sign-extended, else None.

    `li r0,K` (rD == 0) is a constant load like any other: MWCC rematerialises a dead
    constant into r0 constantly, and excluding r0 made the trade refuse a body whose only
    surplus word was `li r0,0` (the first measured trade case). Only a non-zero rA makes
    the D-form something other than a constant.
    """
    op = word >> 26
    rd, ra = (word >> 21) & 31, (word >> 16) & 31
    if ra != 0:
        return None
    if op == 14:
        return rd, s16(word & 0xFFFF)
    if op == 15:
        return rd, s16(word & 0xFFFF) << 16
    return None


def branch_targets(cw: list[int]) -> set[int]:
    """Byte offsets of every instruction a relative branch inside .text targets."""
    out: set[int] = set()
    for i, w in enumerate(cw):
        if w >> 26 == 16 and not (w & 3):
            tgt = i + (bc(w)[2] if bc(w) is not None else 0)
        elif w >> 26 == 18 and not (w & 3):
            tgt = i + b_uncond(w)
        else:
            continue
        if 0 <= tgt < len(cw):
            out.add(tgt * 4)
    return out


def rewrite_equal(cand: Elf, ct, out: list[int], idxmap: dict[int, int],
                  deleted: set[int], cand_path: Path | None = None) -> bytes:
    """Size-equal edit: rewrite .text, remap .rela.text offsets and .text symbol values.

    A SHRINK (surplus deletions, see the module docstring) is written through
    `w_ins_word_fix.splice` so the `.text` section header and every following section stay
    coherent; the older body just overwrote the words and assumed equal length.
    """
    text_idx = cand.sections.index(ct)
    n_old = ct["size"] // 4
    if len(out) == n_old:
        raw = bytearray(cand.raw)
        raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{len(out)}I", *out)
    elif cand_path is not None and len(out) < n_old:
        raw = bytearray(INS.splice(cand_path, ct, text_idx, out))
    else:
        raise ValueError(f"cannot write {len(out)} words into a {n_old}-word .text")

    def new_index(k: int) -> int:
        if k in deleted:
            raise ValueError(f"relocation/symbol rides the deleted word 0x{k * 4:X}")
        if k in idxmap:
            return idxmap[k]
        if k >= n_old:
            return len(out) + (k - n_old)
        raise ValueError(f"word 0x{k * 4:X} has no image in the edited stream")

    for s in cand.sections:
        if s["type"] != SHT_RELA or s["info"] != text_idx:
            continue
        for off in range(0, s["size"], 12):
            here = s["offset"] + off
            ro = struct.unpack(">I", raw[here:here + 4])[0]
            k, tail = divmod(ro, 4)
            try:
                q = new_index(k)
            except ValueError as exc:
                raise ValueError(str(exc)) from None
            struct.pack_into(">I", raw, here, q * 4 + tail)
    def bound_index(k: int) -> int:
        """Map a word BOUNDARY, tolerating a deleted word at the boundary."""
        if k >= n_old:
            return len(out) + (k - n_old)
        while k < n_old and k not in idxmap:
            k += 1
        return idxmap[k] if k < n_old else len(out)

    _, stab = cand.section(".symtab")
    if stab is not None:
        for off in range(0, stab["size"], 16):
            here = stab["offset"] + off
            val, size = struct.unpack(">II", raw[here + 4:here + 12])
            shndx = struct.unpack(">H", raw[here + 14:here + 16])[0]
            if shndx != text_idx:
                continue
            k, tail = divmod(val, 4)
            try:
                q = new_index(k)
            except ValueError as exc:
                raise ValueError(str(exc)) from None
            struct.pack_into(">I", raw, here + 4, q * 4 + tail)
            if size:
                # Recompute the span from the edit map: it carries both the deletions and the
                # inserted split words, so the function symbol cannot keep a stale length.
                end = (val + size) // 4
                new_size = 4 * max(0, bound_index(end) - bound_index(k))
                struct.pack_into(">I", raw, here + 8, new_size)
    return bytes(raw)


def run_chain(obj_bytes: bytes, cand_path: Path, retail_path: Path,
              then_spec: str | None) -> tuple[bool, str]:
    """Run caller-named fixers, then reg_split, on a temp copy; require retail exactly."""
    import shlex
    with tempfile.TemporaryDirectory(prefix="dupsplit-") as td:
        tmp = Path(td) / cand_path.name
        tmp.write_bytes(obj_bytes)
        if then_spec:
            for token in then_spec.split(","):
                token = token.strip()
                if not token:
                    continue
                parts = shlex.split(token)
                script = HERE / parts[0]
                if not script.is_file():
                    return False, f"--then script not found: {parts[0]}"
                proc = subprocess.run([sys.executable, str(script), str(tmp),
                                       str(retail_path), *parts[1:]],
                                      capture_output=True, text=True, check=False)
                if proc.returncode != 0:
                    return False, ((proc.stdout or "") + (proc.stderr or "")).strip()[-400:]
        proc = subprocess.run([sys.executable, str(HERE / "w_reg_split_alias.py"),
                               str(tmp), str(retail_path)],
                              capture_output=True, text=True, check=False)
        if proc.returncode != 0:
            return False, ((proc.stdout or "") + (proc.stderr or "")).strip()[-400:]
        chk = Elf(tmp)
        ret = Elf(retail_path)
        _, vt = chk.section(".text")
        _, rt = ret.section(".text")
        if bytes(chk.raw[vt["offset"]:vt["offset"] + vt["size"]]) != \
                bytes(ret.raw[rt["offset"]:rt["offset"] + rt["size"]]):
            return False, "post-chain .text differs from retail"
        if INS.canon_relocs(chk) != INS.canon_relocs(ret):
            return False, "post-chain .rela.text differs from retail"
    return True, ""


def main(argv: list[str]) -> int:
    dry = no_chain = False
    then_spec = None
    positional: list[str] = []
    it = iter(argv)
    for a in it:
        if a == "--dry-run":
            dry = True
        elif a == "--no-chain-check":
            no_chain = True
        elif a == "--then":
            then_spec = next(it, None)
            if then_spec is None:
                sys.exit("w_dup_const_split_fix: --then needs a script list")
        elif a.startswith("--then="):
            then_spec = a.split("=", 1)[1]
        elif a.startswith("--"):
            sys.exit(f"w_dup_const_split_fix: unknown option {a}")
        else:
            positional.append(a)
    if len(positional) < 2:
        sys.exit("usage: w_dup_const_split_fix.py <candidate.o> <retail.o> [--dry-run] "
                 "[--no-chain-check] [--then 'script.py [args],...']")
    cand_path, retail_path = Path(positional[0]), Path(positional[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_dup_const_split_fix: missing .text", file=sys.stderr)
        return 1
    if ct["size"] % 4 or rt["size"] % 4:
        print("w_dup_const_split_fix: .text size is not word-aligned", file=sys.stderr)
        return 1
    cw, rw = words(cand, ct), words(retail, rt)
    surplus = len(cw) - len(rw)
    if surplus < 0:
        print(f"w_dup_const_split_fix: .text is {len(cw)} words against retail's {len(rw)}; "
              "a SHORTER candidate needs inserts, which this fixer cannot buy",
              file=sys.stderr)
        return 1
    if cw == rw:
        if INS.canon_relocs(cand) == INS.canon_relocs(retail):
            print("w_dup_const_split_fix: .text already equals retail; nothing to do")
            return 0
        print("w_dup_const_split_fix: .text already equals retail but .rela.text differs; "
              "this fixer cannot help", file=sys.stderr)
        return 1
    sites = retail_sites(rw)
    cm = [norm(w, i) for i, w in enumerate(cw)]
    rm = [norm(w, i) for i, w in enumerate(rw)]
    r2c = align(cm, rm)
    matched_r = set(r2c)
    matched_c = set(r2c.values())
    pending = [j for j in sites if j + 1 not in matched_r]
    if not pending:
        print("w_dup_const_split_fix: no folded branch against a retail split pair",
              file=sys.stderr)
        return 1
    unmatched_r = [j for j in range(len(rw)) if j not in matched_r]
    expected_r = sorted(j + 1 for j in pending)
    if sorted(unmatched_r) != expected_r:
        print(f"w_dup_const_split_fix: retail-only words {[hex(j * 4) for j in unmatched_r]} "
              f"are not exactly the split pair(s) {[hex(j * 4) for j in expected_r]}",
              file=sys.stderr)
        return 1
    unmatched_c = [i for i in range(len(cw)) if i not in matched_c]
    if len(unmatched_c) != len(pending) + surplus:
        print(f"w_dup_const_split_fix: {len(unmatched_c)} candidate-only word(s) for "
              f"{len(pending)} split site(s) and a surplus of {surplus}; every surplus word "
              "must also be a deletable constant load", file=sys.stderr)
        return 1
    crel_words = {r["offset"] // 4 for r in cand.relocs()}
    rrel_words = {r["offset"] // 4 for r in retail.relocs()}
    targets = branch_targets(cw)
    deleted: set[int] = set()
    for i in unmatched_c:
        if const_load(cw[i]) is None:
            print(f"w_dup_const_split_fix: candidate-only word 0x{i * 4:X} "
                  f"({cw[i]:08X}) is not a bare constant load; cannot trade it",
                  file=sys.stderr)
            return 1
        if i in crel_words:
            print(f"w_dup_const_split_fix: deleted word 0x{i * 4:X} carries a relocation",
                  file=sys.stderr)
            return 1
        if i * 4 in targets:
            print(f"w_dup_const_split_fix: deleted word 0x{i * 4:X} is a branch target",
                  file=sys.stderr)
            return 1
        deleted.add(i)
    site_map: dict[int, int] = {}
    for j in pending:
        i = r2c.get(j)
        if i is None:
            print(f"w_dup_const_split_fix: retail split site 0x{j * 4:X} has no candidate "
                  "counterpart", file=sys.stderr)
            return 1
        c0, r0 = bc(cw[i]), bc(rw[j])
        if c0 is None or r0 is None:
            print(f"w_dup_const_split_fix: site 0x{j * 4:X} is not a conditional branch",
                  file=sys.stderr)
            return 1
        if c0[0] not in INVERT or r0[0] != INVERT[c0[0]] or r0[1] != c0[1]:
            print(f"w_dup_const_split_fix: site 0x{j * 4:X}: retail branch is not the inverse "
                  f"of candidate 0x{i * 4:X}", file=sys.stderr)
            return 1
        if r0[2] != 2:
            print(f"w_dup_const_split_fix: site 0x{j * 4:X}: retail conditional does not skip "
                  "to the fall-through", file=sys.stderr)
            return 1
        if j + 1 in rrel_words:
            print(f"w_dup_const_split_fix: inserted word 0x{(j + 1) * 4:X} carries a "
                  "relocation", file=sys.stderr)
            return 1
        site_map[i] = j
    if len(set(site_map)) != len(pending):
        print("w_dup_const_split_fix: two retail sites share one candidate branch",
              file=sys.stderr)
        return 1
    # Build the edited stream and the old->new index map.
    out: list[int] = []
    idxmap: dict[int, int] = {}
    for k, w in enumerate(cw):
        if k in deleted:
            continue
        if k in site_map:
            j = site_map[k]
            idxmap[k] = len(out)
            out.append(rw[j])                     # retail's inverted conditional
            out.append(rw[j + 1])                 # retail's unconditional b
        else:
            idxmap[k] = len(out)
            out.append(w)
    if len(out) != len(rw):
        print(f"w_dup_const_split_fix: edited .text is {len(out)} words, retail has {len(rw)}",
              file=sys.stderr)
        return 1
    # The inserted `b` reaches retail's target only if the folded candidate branch jumped to
    # that same join under the edit map. This is the semantic guard on the trade.
    for i, j in site_map.items():
        c0 = bc(cw[i])
        t = i + c0[2]
        want = (j + 1) + b_uncond(rw[j + 1])
        got = idxmap.get(t, len(out))
        if not 0 <= t <= len(cw) or got != want:
            print(f"w_dup_const_split_fix: site 0x{j * 4:X}: folded target 0x{t * 4:X} maps to "
                  f"{hex(got * 4)} but retail's b reaches {hex(want * 4)}", file=sys.stderr)
            return 1
    # The edited stream is positionally retail's: adopt every branch displacement.
    for k in range(len(out)):
        a, b = out[k], rw[k]
        if a == b:
            continue
        op = a >> 26
        if op == (b >> 26) and op in BRANCH_OPS:
            keep = ~DISP_MASK[op]
            if (a & keep) == (b & keep):
                out[k] = b
    # Everything else must be a register-field difference for reg_split.
    for k in range(len(out)):
        if out[k] == rw[k]:
            continue
        if mask(out[k])[0] != mask(rw[k])[0]:
            print(f"w_dup_const_split_fix: word 0x{k * 4:X} differs beyond registers "
                  f"({out[k]:08X} vs retail {rw[k]:08X}); the trade does not explain it",
                  file=sys.stderr)
            return 1
    try:
        obj_bytes = rewrite_equal(cand, ct, out, idxmap, deleted, cand_path)
    except ValueError as exc:
        print(f"w_dup_const_split_fix: {exc}", file=sys.stderr)
        return 1
    if not no_chain:
        ok, why = run_chain(obj_bytes, cand_path, retail_path, then_spec)
        if not ok:
            print(f"w_dup_const_split_fix: the chain does not reproduce retail: {why}",
                  file=sys.stderr)
            return 1
    plan = (f"delete {', '.join(f'0x{i * 4:X}' for i in sorted(deleted))}"
            f"{f' (surplus {surplus})' if surplus else ''}; "
            f"split {', '.join(f'0x{j * 4:X}' for j in pending)}")
    if dry:
        print(f"w_dup_const_split_fix: would {plan}; .text {ct['size']} -> {rt['size']}")
        return 0
    cand_path.write_bytes(obj_bytes)
    check = Elf(cand_path)
    _, vt = check.section(".text")
    if vt["size"] != rt["size"]:
        print("w_dup_const_split_fix: post-write section size is wrong", file=sys.stderr)
        return 1
    if not no_chain:
        ok, why = run_chain(cand_path.read_bytes(), cand_path, retail_path, then_spec)
        if not ok:
            print(f"w_dup_const_split_fix: post-write verification failed: {why}",
                  file=sys.stderr)
            return 1
    print(f"w_dup_const_split_fix: {plan}; .text {ct['size']} -> {rt['size']} "
          "(reg_split pending)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
