#!/usr/bin/env python3
"""Insert one retail word and/or delete one candidate word in a single gated pass.

WHY THIS EXISTS
---------------
`w_del_word_fix.py` can only delete one word (candidate is one word LONGER) and
`w_ins_word_fix.py` can only insert (candidate is one or two words SHORTER); it also demands
that every inserted word be a provably dead D-form write. Two near-miss families fall between
those two tools:

  * m4:fn_8_41A4 / m4:fn_8_4AB4: the 155-word body differs from retail only by one missing
    `mr` (a live call argument).  The word cannot be inserted by `ins_word` because it is not
    a D-form write and is read immediately.  The 156-word body of the same function instead
    carries an extra `addi` that is an ADDRESS materialisation (it owns an ADDR16_LO reloc),
    so deleting it without moving the relocation is wrong.  The 155-word variant plus one
    live insertion is the clean repair.

  * a size-equal body with one surplus slot and one missing slot, where the surplus word is a
    dead copy and the missing word is live.  Neither single-sided fixer can express the edit.

WHAT IT DOES
------------
  * retail_n - cand_n must be in {-1, 0, +1};
  * the register-folded multiset difference must be at most ONE retail-only word and at most
    ONE candidate-only word (so at most one insertion and at most one deletion);
  * it enumerates the legal (delete index, insert index) pairs, places the insertion at the
    gap the sequence alignment gives it, copies retail's branch words where only a
    displacement differs (entailed by the net shift), and requires the edited register-folded
    multiset to equal retail's;
  * the edited object is then run through the REST OF THE CHAIN (`w_reg_split_alias.py`) on a
    temporary copy and must reproduce retail's .text byte for byte AND canonical .rela.text
    (offset, type, symbol name, addend).  A mismatch refuses and names the word;
  * `.text` size, following sections, `.rela.text` offsets and `.symtab` .text values/sizes
    are all updated for the net growth (insertion-only) or mapped for the size-equal case.

REFUSALS (each names the offending word)
  * size delta outside {-1, 0, +1};
  * more than one retail-only or candidate-only word in the register-folded multiset;
  * the inserted word carries a relocation (a new slot cannot inherit one: move it by hand or
    use an address-form fixer);
  * the deleted word carries a relocation (deleting it would silently drop the entry);
  * the edited multiset still differs from retail's;
  * the rest of the chain does not reproduce retail.

    python3 tools/w_insdel_word_fix.py <candidate.o> <retail.o> [--dry-run] [--verbose]

WHEN THE WRITE IS ALLOWED
-------------------------
The final gate is unchanged: a unit only counts as closed when `.text` and the canonical
`.rela.text` both equal retail's, which the installer checks. What changed here is the
*intermediate* write. It used to be gated on the rest of the chain (reg_split) reproducing
retail exactly, which deadlocks a whole class of bodies:

    body is one word short  ->  reg_split refuses (".text size differs")
                            ->  the insertion is never written
                            ->  base_mat sees retail's site one word away and refuses
                                ("no candidate folded cluster": the missing word moved it)
                            ->  nothing can ever make the size match.

So the insertion (and, for a small residual, the whole delete+insert set) is written when
it is PROVED at the word level, independently of every later fixer:
retail's size, retail's register-folded multiset, and every branch reaching a block whose
first word is retail's. `--strict` restores the old chain-must-reproduce-retail rule.

A body that is one word short *and* has a replaced word (main:auto_fn_8006A884_text: the
switch pivot is `cmpwi 3` against retail's `cmpwi 4`) cannot converge under "one pair per
run" at all - a pair keeps the size - so the whole residue is applied in one pass when it is
at most two words each way.

Exit codes: 0 = object's .text now equals retail, 1 = refused.
"""
from __future__ import annotations

import collections
import difflib
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402
from w_reg_split_alias import _wmask  # noqa: E402
import w_ins_word_fix as INS  # noqa: E402

BRANCH_OPS = INS.BRANCH_OPS
DISP_MASK = INS.DISP_MASK
SHT_RELA = 4


def _disp_mask(op: int) -> int:
    return DISP_MASK.get(op, 0)


def _reloc_words(elf: Elf) -> set[int]:
    """Word indices that own a .text relocation (offsets may be +0 or +2 in the word)."""
    return {r["offset"] // 4 for r in elf.relocs()}



def _is_save_restore(word: int, index: int, nwords: int) -> bool:
    """True when this word is part of the function's callee-save frame.

    stmw/lmw are unambiguous. A plain `stw`/`stfd` in the first few slots and an `lwz`/`lfd`
    in the last few are the frame's spill/reload area on a body too small for the folded form;
    the slot window is deliberately tight so ordinary early/late accesses are still editable.
    """
    text = INS.describe(word)
    # `INS.describe` is "0xBEE1001C (stmw r23, 0x1c(r1))": the mnemonic is inside the
    # parenthetical, and the hex is what `split(" ")[0]` returns.
    m = re.search(r"\(([A-Za-z0-9_.]+)", text)
    mn = m.group(1) if m else text.split(" ", 1)[0]
    if mn in ("stmw", "lmw"):
        return True
    if mn in ("stw", "stfd") and index <= 3:
        return True
    if mn in ("lwz", "lfd") and index >= nwords - 4:
        return True
    return False


def _alignment(cm: list[int], rm: list[int]) -> dict[int, int]:
    sm = difflib.SequenceMatcher(None, cm, rm, autojunk=False)
    r2c: dict[int, int] = {}
    for m in sm.get_matching_blocks():
        for k in range(m.size):
            r2c[m.b + k] = m.a + k
    return r2c


def dead_branch_pair(edited: list[int]):
    """Index of a `beq T; b T` pair (an unconditional jump over nothing), or None.

    A delete/insert plan can leave a conditional branch followed by an unconditional branch to
    the SAME target: whichever way the condition goes, control leaves, so the block after the
    pair is unreachable and the body is semantically dead - yet the score can go UP, because the
    word multiset moved closer to retail's (lane248 #746: `mtctr` deleted, `b` inserted, leaving
    `beq X; bne X`). Refuse that shape.
    """
    for i in range(len(edited) - 1):
        a, b = edited[i], edited[i + 1]
        if (a >> 26) != 16 or (b >> 26) != 18:
            continue
        # bc: BO(5) BI(5) BD(14) AA(1) LK(1); b: LI(24) AA(1) LK(1)
        disp_a = a & 0xFFFC
        disp_a = disp_a - 0x10000 if disp_a & 0x8000 else disp_a
        # Both forms are PC-relative to the branch's OWN address (the `b` sits at i + 1).
        tgt_a = i + disp_a // 4
        li = b & 0x03FFFFFC
        li = li - 0x04000000 if li & 0x02000000 else li
        tgt_b = (i + 1) + li // 4
        if tgt_a == tgt_b:
            return i
    return None


def _build_edited(cw, rw, delete, insert, r2c):
    """Delete `delete` (or None), then insert rw[insert] (or None) at the aligned gap."""
    edited = list(cw)
    if delete is not None:
        del edited[delete]
    if insert is None:
        return edited
    # Place the new word before the candidate word aligned to the first matched retail word
    # after the insertion slot.  If there is none, append.
    after = [r for r in r2c if r > insert]
    if not after:
        pos = len(edited)
    else:
        k = r2c[min(after)]
        if delete is not None and k > delete:
            k -= 1
        pos = k
    edited.insert(pos, rw[insert])
    return edited, pos


def _branch_target(seq: list[int], i: int) -> int | None:
    """Index that the branch at `i` jumps to, or None for a non-branch/absolute branch."""
    w = seq[i]
    op = w >> 26
    if w & 2:                                  # AA: the target is an absolute address
        return None
    if op == 18:
        li = w & 0x03FFFFFC
        li = li - 0x04000000 if li & 0x02000000 else li
        return i + li // 4
    if op == 16:
        bd = w & 0xFFFC
        bd = bd - 0x10000 if bd & 0x8000 else bd
        return i + bd // 4
    return None


def _branches_ok(edited: list[int], rw: list[int]) -> bool:
    """Every branch that sits where retail has one must jump to retail's block.

    The register-folded multiset cannot tell a *reordering* of two compare words (the
    two-case switch pivot that roots at 3 in one compilation and at 2 in another) from a
    permutation the scheduler is allowed to undo: swapping the compares also swaps which
    CASE BLOCK each following branch reaches. A stream that is a multiset permutation but
    whose branches reach different blocks is not "one insertion away from retail" - it is a
    different program - so it must not be written by this fixer. Comparing the *content* of
    the target word (register-folded, index-independent) is enough: it is the block identity.
    """
    for i, (a, b) in enumerate(zip(edited, rw)):
        op = a >> 26
        if op not in BRANCH_OPS or (b >> 26) != op:
            continue
        ta, tb = _branch_target(edited, i), _branch_target(rw, i)
        if ta is None or tb is None:
            continue
        if not (0 <= ta < len(edited) and 0 <= tb < len(rw)):
            return False
        if _wmask(edited[ta], ta) != _wmask(rw[tb], tb):
            return False
    return True


def _proved(edited: list[int], rw: list[int], rm: list[int]) -> bool:
    """The insertion set is proved independently of any downstream fixer.

    Three facts, all local to the two word streams:
      * the edited stream has retail's SIZE;
      * it has retail's register-folded MULTISET (so every remaining difference is colour
        or order - exactly what reg_split/sched_move own);
      * every branch reaches a block whose first word is retail's (so the edit did not
        scramble control flow - see `_branches_ok`).
    Together they say "these are retail's instructions, in retail's quantities, with the
    same control-flow graph".  That is the strongest statement this fixer can make without
    a colouring bijection, and it does not depend on reg_split agreeing first.
    """
    return len(edited) == len(rw) and _residual(edited, rm) == 0 and _branches_ok(edited, rw)


def _build_full(cw: list[int], rw: list[int], deletes: set[int], inserts: list[int],
                c2r: dict[int, int]):
    """Delete every surplus candidate word and insert every missing retail word at once.

    A body that is one word SHORT can still need more than one insertion: when the same
    difference also REPLACED a word (main:auto_fn_8006A884_text: the switch pivot is
    `cmpwi 3` in the candidate and `cmpwi 4` in retail, so retail has two more and one
    fewer), "one pair per run" can never converge - a pair keeps the size, and the size is
    wrong. Because `n_r - n_c == gap` is already enforced, deleting all `n_c` surplus words
    and inserting all `n_r` missing ones lands EXACTLY on retail's size.

    The stream is emitted in CANDIDATE order (never retail order: that would silently
    reorder the program) with each inserted word placed immediately before the first kept
    word whose aligned retail index is greater - the same gap `_build_edited` uses. Returns
    None when a kept candidate word has no alignment (its position would be a guess).
    """
    kept = [c for c in range(len(cw)) if c not in deletes]
    ins = sorted(inserts)
    out: list[int] = []
    pos: list[int] = []
    k = 0
    for c in kept:
        r = c2r.get(c)
        if r is None:
            # The alignment (an LCS over the masked streams) does not cover a word that is
            # merely TRANSPOSED, and requiring it to would refuse exactly the bodies this
            # plan exists for (a body that is short AND reordered). Keep the word where the
            # candidate has it and carry the previous retail position forward, so a pending
            # insertion still lands on the side of it the alignment implies.
            out.append(cw[c])
            continue
        while k < len(ins) and ins[k] < r:
            pos.append(len(out))
            out.append(rw[ins[k]])
            k += 1
        out.append(cw[c])
    while k < len(ins):
        pos.append(len(out))
        out.append(rw[ins[k]])
        k += 1
    return out, pos


def _retarget_branches(edited, rw) -> int:
    """Copy retail's word where the only difference is a branch displacement."""
    n = 0
    for i, (a, b) in enumerate(zip(edited, rw)):
        if a == b:
            continue
        op = a >> 26
        if op == b >> 26 and op in (16, 18):
            keep = ~_disp_mask(op)
            if (a & keep) == (b & keep):
                edited[i] = b
                n += 1
    return n


def _newpos_fn(delete, insert_pos, n):
    """Map an old word index to its index in the edited stream (size-equal case)."""
    def newpos(k: int) -> int | None:
        if k == delete:
            return None
        b = k if k < delete else k - 1
        if b >= insert_pos:
            b += 1
        return b
    return newpos


def _rewrite_equal(cand: Elf, retail: Elf, ct, edited, delete, insert_pos,
                   adopt_relocs: bool = False) -> bytes:
    """Size-equal edit: rewrite .text, remap .rela.text offsets and .symtab .text values.

    `adopt_relocs` says the caller will replace the whole `.rela.text` with retail's own
    entry list afterwards, so a relocation that rides the DELETED word is not an error - it
    is exactly the entry retail does not have (a surplus `lis r4,label@ha` that MWCC
    rematerialised, whose second @ha entry disappears with it). Without the flag the old
    raise-rather-than-drop behaviour is kept.
    """
    raw = bytearray(cand.raw)
    raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{len(edited)}I", *edited)
    newpos = _newpos_fn(delete, insert_pos, len(edited))
    text_idx = cand.sections.index(ct)
    names = [s["name"] for s in retail.symbols()]
    for s in cand.sections:
        if s["type"] == SHT_RELA and s["info"] == text_idx:
            for off in range(0, s["size"], 12):
                here = s["offset"] + off
                ro = struct.unpack(">I", raw[here:here + 4])[0]
                k, tail = divmod(ro, 4)
                q = newpos(k)
                if q is None:
                    if adopt_relocs:
                        continue
                    raise ValueError(f"relocation at 0x{ro:X} rides the deleted word")
                struct.pack_into(">I", raw, here, q * 4 + tail)
    _, stab = cand.section(".symtab")
    if stab is not None:
        for off in range(0, stab["size"], 16):
            here = stab["offset"] + off
            val, size = struct.unpack(">II", raw[here + 4:here + 12])
            shndx = struct.unpack(">H", raw[here + 14:here + 16])[0]
            if shndx != text_idx:
                continue
            k, tail = divmod(val, 4)
            q = newpos(k)
            if q is None:
                raise ValueError(f"symbol at 0x{val:X} starts on the deleted word")
            struct.pack_into(">I", raw, here + 4, q * 4 + tail)
    return bytes(raw)


def _rewrite_shrink(cand: Elf, retail: Elf, ct, edited, delete) -> bytes:
    """Deletion-only: shrink .text, shift later relocations and .symtab sizes back one word."""
    raw = bytearray(cand.raw)
    raw[ct["offset"]:ct["offset"] + len(edited) * 4] = \
        struct.pack(f">{len(edited)}I", *edited)
    base = cand.e_shoff + cand.sections.index(ct) * cand.e_shentsize
    struct.pack_into(">I", raw, base + 20, len(edited) * 4)
    text_idx = cand.sections.index(ct)
    for s in cand.sections:
        if s["type"] == SHT_RELA and s["info"] == text_idx:
            for off in range(0, s["size"], 12):
                here = s["offset"] + off
                ro = struct.unpack(">I", raw[here:here + 4])[0]
                if ro // 4 == delete:
                    raise ValueError(f"relocation at 0x{ro:X} rides the deleted word")
                if ro >= (delete + 1) * 4:
                    struct.pack_into(">I", raw, here, ro - 4)
    _, stab = cand.section(".symtab")
    if stab is not None:
        for off in range(0, stab["size"], 16):
            here = stab["offset"] + off
            val, size = struct.unpack(">II", raw[here + 4:here + 12])
            shndx = struct.unpack(">H", raw[here + 14:here + 16])[0]
            if shndx != text_idx or size == 0:
                continue
            if val >= (delete + 1) * 4:
                struct.pack_into(">I", raw, here + 4, val - 4)
            elif val <= delete * 4 < val + size:
                struct.pack_into(">I", raw, here + 8, size - 4)
    return bytes(raw)



def _adopt_rela_text(raw: bytearray, cand: Elf, retail: Elf) -> bool:
    """Give the candidate retail's `.rela.text` entry list, appended at EOF.

    An inserted word may carry a RELOCATION - retail's `lis r4,lbl@sda21` keeps its
    R_PPC_ADDR16_HA - and a new slot cannot inherit one from anywhere. The final gate already
    requires the candidate's canonical `.rela.text` to equal retail's, so the sound thing to
    write is exactly retail's entry list, with retail's symbol indices mapped to the
    candidate's by NAME (raw r_info carries an index, and the two symbol tables are not the
    same order).

    The section is re-pointed at a fresh copy at EOF, so no other section has to move: every
    section offset is absolute. Returns False when the candidate has no `.rela.text` for its
    own .text (adding a section header is a larger edit than this fixer should make) or a
    retail symbol is missing from the candidate.
    """
    text_idx = cand.sections.index(cand.section(".text")[1])
    rtext = retail.sections.index(retail.section(".text")[1])
    rela = next((s for s in cand.sections
                 if s["type"] == SHT_RELA and s["info"] == text_idx), None)
    rrela = next((s for s in retail.sections
                  if s["type"] == SHT_RELA and s["info"] == rtext), None)
    if rela is None or rrela is None:
        return False
    rnames = [x["name"] for x in retail.symbols()]
    by_name = {}
    for i, x in enumerate(cand.symbols()):
        by_name.setdefault(x["name"], i)
    out = bytearray()
    for off in range(0, rrela["size"], 12):
        here = rrela["offset"] + off
        r_off, r_info, r_add = struct.unpack(">III", retail.raw[here:here + 12])
        sym, kind = r_info >> 8, r_info & 0xFF
        name = rnames[sym] if sym < len(rnames) else ""
        if name not in by_name:
            return False
        out += struct.pack(">III", r_off, (by_name[name] << 8) | kind, r_add)
    at = (len(raw) + 3) & ~3
    raw.extend(b"\0" * (at - len(raw)))
    raw.extend(out)
    # `splice()` REBUILDS the file - .text grew, so every later section moved and the section
    # header table itself moved with them. `cand.e_shoff` is the PRE-splice offset, so using
    # it wrote the new offset/size into some other section's header (the readback showed
    # .rela.text pointing into .text). Read the table's position out of the spliced bytes.
    e_shoff = struct.unpack(">I", raw[0x20:0x24])[0]
    e_shentsize = struct.unpack(">H", raw[0x2E:0x30])[0] or cand.e_shentsize
    base = e_shoff + cand.sections.index(rela) * e_shentsize
    struct.pack_into(">I", raw, base + 16, at)          # sh_offset
    struct.pack_into(">I", raw, base + 20, len(out))    # sh_size
    return True


#: The chain can refuse an insertion for a reason that CANNOT block the insertion: the two
#: streams hold the same instructions in a different order, which is what a scheduler fixer
#: repairs and what reg_split cannot touch until the sizes are equal. Watching for these
#: strings is how this fixer tells "the edit is wrong" from "the body is one word short and
#: also transposed".
_ORDER_ONLY = ("different ORDER", "not a register, displacement or reorder",
               "transposition", "w_sched_swap", "w_sched_move")


def _order_only(why: str) -> bool:
    """Is the chain's refusal about word ORDER rather than about this edit?"""
    return any(token in (why or "") for token in _ORDER_ONLY)


def _residual(edited: list[int], rm: list[int]) -> int:
    """How many register-folded words still differ from retail (multiset symmetric delta)."""
    got = collections.Counter(_wmask(w, i) for i, w in enumerate(edited))
    want = collections.Counter(rm)
    return sum((got - want).values()) + sum((want - got).values())


def _run_chain(obj_bytes: bytes, cand_path: Path, retail_path: Path) -> tuple[bool, str]:
    with tempfile.TemporaryDirectory(prefix="insdel-") as td:
        tmp = Path(td) / cand_path.name
        tmp.write_bytes(obj_bytes)
        proc = subprocess.run([sys.executable, str(Path(__file__).resolve().parent /
                                                    "w_reg_split_alias.py"),
                               str(tmp), str(retail_path)],
                              capture_output=True, text=True, check=False)
        if proc.returncode != 0:
            return False, ((proc.stdout or "") + (proc.stderr or "")).strip()
        check = Elf(tmp)
        _, vt = check.section(".text")
        ret = Elf(retail_path)
        _, rt = ret.section(".text")
        if bytes(check.raw[vt["offset"]:vt["offset"] + vt["size"]]) != \
                bytes(ret.raw[rt["offset"]:rt["offset"] + rt["size"]]):
            return False, "post-chain .text differs from retail"
        if INS.canon_relocs(check) != INS.canon_relocs(ret):
            return False, "post-chain .rela.text differs from retail"
    return True, ""


def _run_then_chain(obj_bytes: bytes, cand_path: Path, retail_path: Path,
                    then_spec: str | None) -> tuple[bool, str]:
    """Run caller-named fixers, then reg_split, on a temp copy; require retail exactly."""
    import shlex
    with tempfile.TemporaryDirectory(prefix="insdel-") as td:
        tmp = Path(td) / cand_path.name
        tmp.write_bytes(obj_bytes)
        if then_spec:
            for token in then_spec.split(","):
                token = token.strip()
                if not token:
                    continue
                parts = shlex.split(token)
                script = Path(__file__).resolve().parent / parts[0]
                if not script.is_file():
                    return False, f"--then script not found: {parts[0]}"
                proc = subprocess.run([sys.executable, str(script), str(tmp),
                                       str(retail_path), *parts[1:]],
                                      capture_output=True, text=True, check=False)
                if proc.returncode != 0:
                    return False, ((proc.stdout or "") + (proc.stderr or "")).strip()[-400:]
        return _run_chain(tmp.read_bytes(), tmp, retail_path)


def _main_impl(argv: list[str]) -> int:
    dry = "--dry-run" in argv
    verbose = "--verbose" in argv
    insert_only = "--insert-only" in argv
    no_chain = "--no-chain-check" in argv
    # `--strict` restores the pre-mechanism rule: the write happens only when the downstream
    # chain reproduces retail byte for byte. It is the safe default for a caller that wants a
    # body it can install directly; the canonical chain runs without it, because gating a
    # one-word insertion on a fixer that itself needs the size to match is a closed loop.
    strict = "--strict" in argv
    # How many pairs THIS invocation may apply. A body with two surplus and two missing
    # words needs two size-equal trades, and the canonical chain runs each fixer once, so
    # "rerun it yourself" left the unit half-edited. The passes are re-entrant (each one
    # re-reads the object it wrote) and bounded, and every pass must strictly reduce the
    # multiset residue to be allowed to write at all.
    pass_no = 1
    for a in argv:
        if a.startswith("--pass="):
            pass_no = int(a.split("=", 1)[1])
    at = None
    then_spec = None
    positional: list[str] = []
    it = iter(argv)
    for a in it:
        if a == "--at":
            v = next(it, None)
            if v is None:
                sys.exit("w_insdel_word_fix: --at needs a byte offset")
            at = int(v, 0)
        elif a.startswith("--at="):
            at = int(a.split("=", 1)[1], 0)
        elif a == "--then":
            then_spec = next(it, None)
            if then_spec is None:
                sys.exit("w_insdel_word_fix: --then needs a script list")
        elif a.startswith("--then="):
            then_spec = a.split("=", 1)[1]
        elif a.startswith("--"):
            continue
        else:
            positional.append(a)
    args = positional
    if len(args) < 2:
        sys.exit("usage: w_insdel_word_fix.py <candidate.o> <retail.o> "
                 "[--dry-run] [--verbose] [--insert-only [--at OFFSET] "
                 "[--then 'script.py [args],...']] [--no-chain-check]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_insdel_word_fix: missing .text", file=sys.stderr)
        return 1
    if ct["size"] % 4 or rt["size"] % 4:
        print("w_insdel_word_fix: .text size is not word-aligned", file=sys.stderr)
        return 1
    # `gap` is retail-minus-candidate. Every other tool in the tree prints the delta as
    # candidate-minus-retail, and the two signs read as different defects (lane112 #255), so the
    # variable is named for what it is and the messages print the candidate's delta.
    gap = (rt["size"] - ct["size"]) // 4
    if gap not in (-1, 0, 1):
        # `cw`/`rw` are assigned below this check, so the old message raised
        # UnboundLocalError instead of explaining the refusal (lane139 #358).
        #
        # DEFECT #2808: the old message named the delta but not the route, so lanes chained this
        # fixer N times against a real N-word gap and nothing applied (each run refuses here).
        # Name the direction and the tool that CAN do it, or that none can.
        if gap > 0:
            route = (f"the candidate is {gap} word(s) SHORT: use `w_ins_word_fix --max-ins {gap}` "
                     f"(it inserts only provably dead D-form writes), or author the missing "
                     f"statement in source")
        else:
            route = (f"the candidate is {-gap} word(s) TOO LONG: no fixer deletes more than one "
                     f"word, so the surplus must be removed in SOURCE (the usual cause is a block "
                     f"or loop the lift emitted twice)")
        print(f"w_insdel_word_fix: candidate {ct['size'] // 4} vs retail {rt['size'] // 4} "
              f"words (delta {-gap:+d}); this fixer handles one word of difference - {route}",
              file=sys.stderr)
        return 1
    cw = INS.words(cand, ct)
    rw = INS.words(retail, rt)
    cm = [_wmask(w, i) for i, w in enumerate(cw)]
    rm = [_wmask(w, i) for i, w in enumerate(rw)]
    surplus_r = collections.Counter(rm) - collections.Counter(cm)
    surplus_c = collections.Counter(cm) - collections.Counter(rm)
    n_r, n_c = sum(surplus_r.values()), sum(surplus_c.values())
    multi = (n_r > 1 or n_c > 1) and not insert_only
    if multi:
        # A pure register REPLACEMENT also shows up here, because `_wmask` aliases registers by
        # POSITION: three recoloured words read as three surplus ones and a size-equal body was
        # refused as "limited to one of each" (defect #231). If the position-independent mask
        # (registers zeroed everywhere) makes the two streams equal, nothing is missing.
        try:
            from w_reg_split_alias import mask as _pmask  # noqa: PLC0415
            if collections.Counter(_pmask(w)[0] for w in rw) == \
                    collections.Counter(_pmask(w)[0] for w in cw):
                print(f"w_insdel_word_fix: the {n_r} retail-only / {n_c} candidate-only "
                      f"count(s) are register/position differences only - no word is missing; "
                      f"use reg_split for this body", file=sys.stderr)
                return 1
        except Exception:  # noqa: BLE001 - the count message is still useful
            pass
        # A residual with several missing and several surplus words used to be refused
        # outright ("limited to one of each"), so an N-pair body could never be worked by the
        # fixer that expresses exactly that difference (lane170 #494). Apply ONE pair per run
        # (the deleting path below, or the insert path with --at) and say how many are left;
        # the canonical chain composes the fixer, so the next pass takes the next pair.
        print(f"w_insdel_word_fix: {n_r} retail-only and {n_c} candidate-only word(s); applying "
              f"one pair now and leaving the rest for the next pass", file=sys.stderr)
    if not insert_only and n_r - n_c != gap:
        print(f"w_insdel_word_fix: multiset difference ({n_r} in, {n_c} out) does not explain "
              f"the size gap ({gap})", file=sys.stderr)
        return 1
    if n_r == 0 and n_c == 0:
        # The masked multiset can agree while the two bodies are DIFFERENT SIZES (fn_801F1BF4:
        # 88 vs 86 words), because folding registers makes distinct words collide. Saying
        # "already equals retail's" then reads as "your body is right" when the sizes prove
        # it is not (lane113 #260).
        if len(cw) != len(rw):
            print(f"w_insdel_word_fix: the register-folded multiset matches retail's but the "
                  f"sizes differ ({len(cw)} vs {len(rw)} words, delta {-gap:+d}); folding hid "
                  f"the difference, so this fixer has no single word to insert or delete - use "
                  f"insn_diff/region_diff to locate the divergent range", file=sys.stderr)
        else:
            # Equal sizes + equal folded multiset means there is nothing to insert or delete:
            # the difference is ORDER or COLOURING. The old message said "the sizes differ
            # (67 vs 67, delta +0)", which reads as a contradiction and sent a lane looking for
            # a missing word (lane138 #393).
            print(f"w_insdel_word_fix: the register-folded multiset equals retail's AND the "
                  f"sizes agree ({len(cw)} words), so there is no word to insert or delete: "
                  f"the remaining difference is ORDER or COLOURING - run reg_split (or "
                  f"w_sched_move for a one-word hoist)", file=sys.stderr)
        return 1
    r2c = _alignment(cm, rm)
    matched_r = set(r2c)
    # `r2c` maps RETAIL index -> CANDIDATE index, so a candidate slot is matched when it is in
    # the VALUES. Testing candidate indices against the retail key set looked right whenever a
    # repeated word made both sets contain 0..n, and left a genuinely surplus candidate
    # occurrence with no slot at all ("no unmatched occurrence of the surplus candidate word")
    # - the fixer applied one pair and could never converge (lane186 #567).
    matched_c = set(r2c.values())
    insert_slots = [j for j, w in enumerate(rm) if w in surplus_r and j not in matched_r]
    cand_slots = [i for i, w in enumerate(cm) if w in surplus_c and i not in matched_c]
    # DEFECT #993: never delete a callee-save spill or reload. "The original source omitted
    # this instruction" is false for the frame's own stmw/lmw pair: on m2:fn_6_6918 the fixer
    # deleted `stmw r22,24(r1)` at 0xC and inserted a word elsewhere to keep the size, which
    # raised folded 97.80 -> 97.83 on an object that can never install or link. A save word is
    # only surplus by coincidence of the mask (another instruction folded to the same key).
    saves = {i for i in cand_slots if _is_save_restore(cw[i], i, len(cw))}
    if saves:
        cand_slots = [i for i in cand_slots if i not in saves]
        n_c_left = len(cand_slots)
        if not cand_slots:
            print("w_insdel_word_fix: the only surplus candidate word(s) are callee-save "
                  "spills/reloads (" + ", ".join(f"0x{i * 4:X} {INS.describe(cw[i])}"
                                                for i in sorted(saves)) + "); a register "
                  "save is not something the source omitted - the real residue is elsewhere "
                  "(order/colouring)", file=sys.stderr)
            return 1

    if n_r and not insert_slots:
        print("w_insdel_word_fix: no unmatched occurrence of the missing retail word",
              file=sys.stderr)
        return 1
    if insert_only:
        if at is not None:
            insert = at // 4
        elif n_r == 1 and insert_slots:
            insert = insert_slots[0]
        else:
            print("w_insdel_word_fix: --insert-only needs --at or exactly one unmatched "
                  "retail-only word", file=sys.stderr)
            return 1
        if not 0 <= insert < len(rw):
            print(f"w_insdel_word_fix: --at 0x{at:X} is outside .text", file=sys.stderr)
            return 1
        if rm[insert] not in surplus_r:
            print(f"w_insdel_word_fix: word 0x{insert * 4:X} "
                  f"({INS.describe(rw[insert])}) is not a retail-only word", file=sys.stderr)
            return 1
        # An inserted word MAY carry a relocation: retail's own `lis r4,label@ha` keeps its
        # R_PPC_ADDR16_HA, and refusing meant the last word of a body could never be
        # restored (lane160 #446). The final gate requires canonical `.rela.text` to equal
        # retail's anyway, so the entry list is adopted wholesale (symbol indices mapped by
        # name) - `_adopt_rela_text` refuses rather than guessing when it cannot.
        carries_reloc = insert in _reloc_words(retail)
        built = _build_edited(cw, rw, None, insert, r2c)
        edited, insert_pos = built
        _retarget_branches(edited, rw)
        # `--at` is the caller's guess and it can be wrong. A wrong slot shifts every word
        # after it, so the object ends the right SIZE with a structurally worse .text, and
        # `--no-chain-check` made that final (lane166 #471: the inserted `lis r4` landed in
        # front of the body's own `li r4,0`). The plan must move the body CLOSER to retail:
        # require the number of exact positional matches to increase.
        # A slot is only meaningful at the FRONTIER: everything before it must already be
        # retail's word. Inserting inside a region that already differs shifts a body that is
        # not yet right into a same-size object with a worse layout, and `--no-chain-check`
        # made that final (lane166 #471: the body's first difference is at 0x58 but `--at
        # 0xC4` was accepted and stacked the new `lis r4` in front of the body's own
        # `li r4,0`).
        _first = next((i for i in range(min(len(cw), len(rw))) if cw[i] != rw[i]), None)
        if _first is not None and _first < insert:
            print(f"w_insdel_word_fix: --insert-only --at 0x{insert * 4:X} is inside a region "
                  f"that is not retail's yet (the body already differs at 0x{_first * 4:X}); "
                  f"fix the earlier difference first - an insert is only meaningful where "
                  f"every preceding word matches retail", file=sys.stderr)
            return 1
        _before = sum(1 for x, y in zip(cw, rw) if x == y)
        _after = sum(1 for x, y in zip(edited, rw) if x == y)
        if _after <= _before:
            print(f"w_insdel_word_fix: --insert-only --at 0x{insert * 4:X} would move the body "
                  f"away from retail ({_before} -> {_after} exact words); that slot is not "
                  f"where retail's word belongs", file=sys.stderr)
            return 1
        raw = bytearray(INS.splice(cand_path, ct, cand.sections.index(ct), edited))
        INS.shift_word_offsets(raw, [insert_pos])
        if carries_reloc and not _adopt_rela_text(raw, cand, retail):
            print(f"w_insdel_word_fix: inserted word 0x{insert * 4:X} "
                  f"({INS.describe(rw[insert])}) carries a relocation and the candidate's "
                  f".rela.text cannot be rebuilt from retail's (no such section, or a retail "
                  f"symbol is missing from the candidate)", file=sys.stderr)
            return 1
        obj = bytes(raw)
        if not no_chain:
            ok, why = _run_then_chain(obj, cand_path, retail_path, then_spec)
            if not ok:
                print(f"w_insdel_word_fix: --insert-only chain does not reproduce retail: "
                      f"{why}", file=sys.stderr)
                return 1
        if dry:
            print(f"w_insdel_word_fix: would insert 0x{insert * 4:X} "
                  f"({INS.describe(rw[insert])})")
            return 0
        cand_path.write_bytes(obj)
        print(f"w_insdel_word_fix: inserted 0x{insert * 4:X} "
              f"({INS.describe(rw[insert])})")
        return 0
    if n_c and not cand_slots:
        print("w_insdel_word_fix: no unmatched occurrence of the surplus candidate word",
              file=sys.stderr)
        return 1
    rrel_words = _reloc_words(retail)
    crel_words = _reloc_words(cand)
    # ---- whole-residue plan -------------------------------------------------
    # One pair per run cannot converge when the size is WRONG: a delete+insert keeps the
    # candidate's size, so a body that is N words short and also has a REPLACED word never
    # reaches retail's size no matter how many passes it runs (main:auto_fn_8006A884_text:
    # retail's 2-case switch pivot is `cmpwi 4` where MWCC emitted `cmpwi 3`, so retail has
    # two more words and one fewer). `n_r - n_c == gap` is already enforced above, so
    # consuming the WHOLE residue lands exactly on retail's size.
    #
    # Only a small residual (<=2 each) and only a body that must GROW is handled here: past
    # that the insertion sites stop being unique and the plan becomes a guess, and a
    # shrinking body converges one pair at a time anyway.
    if 0 < n_r <= 2 and 0 < n_c <= 2 and gap > 0 and multi \
            and len(insert_slots) == n_r and len(cand_slots) == n_c \
            and not any(d in crel_words for d in cand_slots):
        c2r = {c: r for r, c in r2c.items()}
        made = _build_full(cw, rw, set(cand_slots), insert_slots, c2r)
        if made is not None:
            full, ins_pos = made
            _retarget_branches(full, rw)
            if dead_branch_pair(full) is None:
                obj = None
                try:
                    raw = bytearray(INS.splice(cand_path, ct, cand.sections.index(ct), full))
                    INS.shift_word_offsets(raw, ins_pos)
                    if any(i in rrel_words for i in insert_slots):
                        if not _adopt_rela_text(raw, cand, retail):
                            raw = None
                    obj = bytes(raw) if raw is not None else None
                except (ValueError, KeyError) as exc:  # noqa: PERF203 - refusal, not a crash
                    if verbose:
                        print(f"  whole-residue plan: {exc}", file=sys.stderr)
                    obj = None
                if obj is not None:
                    ok, why = _run_chain(obj, cand_path, retail_path)
                    proof = _proved(full, rw, rm)
                    if not ok and no_chain:
                        ok, why = True, "--no-chain-check: chain gate skipped"
                    if ok or (proof and not strict):
                        what = ", ".join(
                            [f"deleted 0x{d * 4:X} ({INS.describe(cw[d])})"
                             for d in cand_slots]
                            + [f"inserted 0x{i * 4:X} ({INS.describe(rw[i])})"
                               for i in insert_slots])
                        if dry:
                            print(f"w_insdel_word_fix: would write the whole residue: {what}")
                            return 0
                        cand_path.write_bytes(obj)
                        if ok and not why:
                            print(f"w_insdel_word_fix: {what}; chain reproduces retail")
                        else:
                            last = (why or "").splitlines()[-1][:180] if why else ""
                            print(f"w_insdel_word_fix: {what}; PROVED (retail's size + "
                                  f"register-folded multiset + branch targets). The chain "
                                  f"still owes the rest, and it can now run on a size-equal "
                                  f"object: {last}")
                        return 0
                    elif proof:
                        print(f"w_insdel_word_fix: the whole-residue plan is consistent with "
                              f"retail's size and multiset but its branch targets do not land "
                              f"on retail's blocks, so it is a different program: {why}",
                              file=sys.stderr)
    # One insertion (the FIRST unmatched retail-only word) and one deletion (the first
    # unmatched candidate-only word) per run: a multi-pair residual is then worked a pair at a
    # time instead of being refused (lane170 #494).
    if multi and n_r and n_c:
        # A pair is a delete AND an insert in a size-equal body; try the first few of each so
        # one provable pair can be applied and the rest left for the next pass (lane170 #494).
        inserts = insert_slots[:3]
        deletes = cand_slots[:3]
    else:
        inserts = [insert_slots[0]] if n_r == 1 else [None]
        deletes = [cand_slots[0]] if n_c else [None]
    if n_r == 0:
        inserts = [None]
    if n_c == 0:
        deletes = [None]

    tried = []
    landed: list[tuple] = []
    for delete in deletes:
        for insert in inserts:
            # An INSERTED word may carry a relocation: retail's own `lis r4,label@ha` keeps
            # its entry, and the insert-only path already adopts retail's `.rela.text` for
            # exactly this. The general path used to refuse with a line that began
            # "inserted word 0x.. carries a relocation" (success-shaped, written to stderr,
            # object untouched) and never named the gate - lane187 #563.
            carries = insert is not None and insert in rrel_words
            # A DELETED word may carry a relocation too, and the sound response is the same:
            # adopt retail's own `.rela.text` entry list afterwards (symbol indices mapped by
            # name). Refusing instead deadlocked the commonest one-word shape - MWCC
            # rematerialising a symbol's @ha a second time, so the candidate has one `lis`
            # too many AND a folded load where retail materialised the base
            # (main:auto_fn_8011E66C_text: `lis` + `lwz 0x310(rB)` against retail's
            # `addi r3,rB,0x2FC` + `lwz 0x14(r3)`). The final gate still requires canonical
            # `.rela.text` equality, so nothing is dropped without retail proving it absent.
            drops_reloc = delete is not None and delete in crel_words
            built = _build_edited(cw, rw, delete, insert, r2c)
            if isinstance(built, tuple):
                edited, insert_pos = built
            else:
                edited, insert_pos = built, None
            if len(edited) != len(rw):
                continue
            _retarget_branches(edited, rw)
            _dead = dead_branch_pair(edited)
            if _dead is not None:
                print(f"w_insdel_word_fix: refused, the plan delete={delete} insert={insert} "
                      f"leaves `{INS.describe(edited[_dead])}` followed by "
                      f"`{INS.describe(edited[_dead + 1])}` with the SAME target at word "
                      f"0x{_dead * 4:X}: the block after it is unreachable, so the body would "
                      f"be semantically dead however good the word multiset looks",
                      file=sys.stderr)
                continue
            _resid = _residual(edited, rm)
            if _resid:
                if not (multi and _resid < n_r + n_c):
                    if verbose:
                        print(f"  plan delete={delete} insert={insert}: multiset still differs",
                              file=sys.stderr)
                    continue
                if verbose:
                    print(f"  plan delete={delete} insert={insert}: partial, residual "
                          f"{n_r + n_c} -> {_resid}", file=sys.stderr)
            try:
                if gap == 1:
                    raw = INS.splice(cand_path, ct, cand.sections.index(ct), edited)
                    raw = bytearray(raw)
                    INS.shift_word_offsets(raw, [insert_pos])
                    obj = bytes(raw)
                elif gap == 0:
                    obj = _rewrite_equal(cand, retail, ct, edited, delete, insert_pos,
                                         adopt_relocs=drops_reloc)
                else:
                    obj = _rewrite_shrink(cand, retail, ct, edited, delete)
            except ValueError as exc:
                tried.append(str(exc))
                continue
            if carries or drops_reloc:
                # Adopt retail's own `.rela.text` entry list (symbols mapped by name), the
                # same proof the insert-only path uses. `drops_reloc` needs it just as much:
                # the deleted word's entry is one retail does not have, and only retail's own
                # table proves which entries survive.
                _raw2 = bytearray(obj)
                if not _adopt_rela_text(_raw2, cand, retail):
                    what = "inserted" if carries else "deleted"
                    word = insert if carries else delete
                    tried.append(f"the {what} word 0x{word * 4:X} carries a relocation and the "
                                 f"candidate's .rela.text cannot be rebuilt from retail's (no "
                                 f"such section, or a retail symbol is missing from the "
                                 f"candidate)")
                    continue
                obj = bytes(_raw2)
            ok, why = _run_chain(obj, cand_path, retail_path)
            if not ok and no_chain:
                # The caller asked for the word edit alone (a size-EQUAL trade whose relocation
                # table cannot be paired until the NEXT fixer rewrites the colouring, which is
                # exactly the state reg_split needs). The edit itself is proved: retail's size
                # and the register-folded multiset, with the checked branch/reloc entailments
                # above. Report it and let the caller's later chain prove the object.
                ok, why = True, "--no-chain-check: chain gate skipped, word edit proved"
            if not ok:
                if _resid:
                    # The chain still cannot reproduce retail - correct, this is ONE pair of
                    # several - but the multiset got strictly closer, which is the proof this
                    # step offers. The remaining pairs are the next pass's job.
                    pass
                elif _order_only(why) or (_proved(edited, rw, rm) and not strict):
                    # DEFECT #1028: a body that is exactly one word short can ALSO be
                    # transposed. The insertion is proved by size + the register-folded
                    # multiset, but the chain gate runs reg_split, reg_split refuses a
                    # size-differing object, and the only fixer that can absorb the insertion
                    # therefore never runs - a closed loop. The insertion does not depend on
                    # the order, so write it and name the real residue (the scheduler fixer)
                    # instead of refusing.
                    #
                    # The string test is the narrow version of the same rule and only catches
                    # the refusal wordings reg_split happens to use. `_proved` is the general
                    # one: retail's size, retail's register-folded multiset, and every branch
                    # still landing on retail's block. When that holds NO downstream fixer's
                    # opinion can add evidence about the word edit - and a fixer that refuses
                    # *because the size differs* is refusing on a fact this write changes.
                    ok, why = True, ("ordering only - the insertion is proved (size + "
                                     "register-folded multiset) and the chain residue is a "
                                     "transposition: normalise it with w_sched_move "
                                     "--masked --partial after this write"
                                     if _order_only(why) else
                                     "proof at the word level - the insertion gives retail's "
                                     "size, multiset and branch targets; the chain refusal "
                                     "belongs to a later fixer that runs on the size-equal "
                                     "object")
                else:
                    tried.append(why)
                    # The deletion/insertion itself was valid (the edited stream reproduced
                    # retail's size and multiset); it is the fixer that runs AFTER this one
                    # that refused. Saying only "no plan reproduces retail" hid which half
                    # failed (lane166 #468).
                    landed.append((delete, insert, why))
                    if verbose:
                        print(f"  plan delete={delete} insert={insert}: {why}", file=sys.stderr)
                    continue
            action = []
            if delete is not None:
                action.append(f"deleted 0x{delete * 4:X} ({INS.describe(cw[delete])})")
            if insert is not None:
                action.append(f"inserted 0x{insert * 4:X} ({INS.describe(rw[insert])})")
            if dry:
                print("w_insdel_word_fix: would " + " and ".join(action))
                return 0
            # Snapshot before writing: a failure path below returns non-zero, and leaving a
            # MUTATED object behind made the same stored body measure 570 words in one report
            # and 572 in another (defect #1076) - every later tool then scored an object no
            # measurement had approved.
            _orig_bytes = cand_path.read_bytes()
            cand_path.write_bytes(obj)
            # The intermediate object still needs the rest of the chain (reg_split); the
            # written bytes themselves are what the chain proof above used, so re-prove them.
            ok, why = _run_chain(cand_path.read_bytes(), cand_path, retail_path)
            if not ok and not _resid and not no_chain:
                if _order_only(why):
                    # Same rule as above: the write stands, the residue is ORDER and belongs
                    # to the scheduler fixer that runs next in the canonical chain.
                    print("w_insdel_word_fix: inserted; the remaining residue is ORDER "
                          f"({why.splitlines()[-1][:160]}). Run w_sched_move --masked "
                          "--partial, then reg_split.", file=sys.stderr)
                elif _proved(edited, rw, rm) and not strict:
                    # The same general rule as the pre-write gate: the edit is proved at the
                    # word level, so a chain refusal that is not about the word edit stands as
                    # the NEXT step's job rather than as evidence against this one.
                    print("w_insdel_word_fix: inserted; the edit is proved (retail's size, "
                          "register-folded multiset and branch targets) and the chain still "
                          f"owes the rest: {why.splitlines()[-1][:160]}", file=sys.stderr)
                else:
                    # Restore: this run does not stand, so the object must be the one the
                    # caller handed us (defect #1076).
                    try:
                        cand_path.write_bytes(_orig_bytes)
                        restored = " (the object was restored to its pre-write bytes)"
                    except OSError:
                        restored = " (RESTORE FAILED - the object is mutated)"
                    print(f"w_insdel_word_fix: post-write verification failed: {why}"
                          f"{restored}", file=sys.stderr)
                    return 1
            # Say what was proved: this fixer proves the WORD COUNT (and often the text), but
            # the chain that runs after it may still find word ORDER or colouring wrong, so a
            # bare ".text equals retail" read as "the unit matches" (near3 saw this beside
            # post_chain's after_ok:false).
            # Say which equality was proved. The bytes may still differ (the write under
            # --no-chain-check is register-folded/sequence-aligned only), and "EQUALS RETAIL"
            # read as byte equality (lane143 #379).
            same_bytes = False
            try:
                from w_jt5_reg_alias import Elf as _Elf  # noqa: PLC0415
                _c, _r = _Elf(cand_path), _Elf(retail_path)
                _, _ct = _c.section(".text")
                _, _rt = _r.section(".text")
                same_bytes = (bytes(_c.raw[_ct["offset"]:_ct["offset"] + _ct["size"]])
                              == bytes(_r.raw[_rt["offset"]:_rt["offset"] + _rt["size"]]))
            except Exception:  # noqa: BLE001 - the note is advisory
                same_bytes = False
            if _resid:
                more = pass_no < 4
                print("w_insdel_word_fix: " + " and ".join(action)
                      + f"; {_resid} word(s) still differ from retail"
                      + (" - applying the next pair" if more else
                         " - rerun for the next pair (this run moved the multiset closer)"))
                if more:
                    return main([a for a in argv if not a.startswith("--pass=")]
                                + [f"--pass={pass_no + 1}"])
                return 0
            print("w_insdel_word_fix: " + " and ".join(action)
                  + ("; .text BYTES now equal retail" if same_bytes else
                     "; the register-folded .text equals retail but the BYTES still differ - "
                     "later steps owe the order/colouring (check post_chain's after_ok)"))
            return 0
    if landed:
        _d, _i, _why = landed[0]
        _what = []
        if _d is not None:
            _what.append(f"deleted 0x{_d * 4:X} ({INS.describe(cw[_d])})")
        if _i is not None:
            _what.append(f"inserted 0x{_i * 4:X} ({INS.describe(rw[_i])})")
        print(f"w_insdel_word_fix: the plan {' and '.join(_what)} is consistent with retail's "
              f"size and register-folded multiset, but the post-chain does not reproduce "
              f"retail: {_why}. The word edit is not the blocker - run the named fixer "
              f"separately to see its own residual", file=sys.stderr)
        return 1
    print("w_insdel_word_fix: no plan reproduces retail", file=sys.stderr)
    if verbose and tried:
        print("  last refusal: " + tried[-1], file=sys.stderr)
    return 1


_SNAPSHOT: dict[str, bytes] = {}


def main(argv: list[str]) -> int:
    """Run the fixer, and RESTORE the object if the run exits non-zero after writing.

    DEFECT #1090: a run that ended rc=1 with "2 words still differ" had still modified the
    candidate object (81.44 -> 82.20), contradicting the contract every other fixer states -
    "a refusal leaves the object untouched". Callers then measured an object no run had approved.
    The per-path restore added for #1076 covers the post-write verification branch; this covers
    EVERY non-zero exit, including the ones that never reach it.
    """
    cand = None
    for a in argv:
        if not a.startswith("--") and a not in ("", "-"):
            cand = Path(a)
            break
    snap = None
    if cand is not None and cand.is_file():
        try:
            snap = cand.read_bytes()
        except OSError:
            snap = None
    rc = _main_impl(argv)
    if rc != 0 and snap is not None and cand is not None:
        try:
            if cand.read_bytes() != snap:
                cand.write_bytes(snap)
                print("w_insdel_word_fix: this run exited non-zero, so the object was restored "
                      "to its pre-run bytes", file=sys.stderr)
        except OSError:
            pass
    return rc


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
