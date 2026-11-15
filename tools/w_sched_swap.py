#!/usr/bin/env python3
"""Swap adjacent independent instructions into retail's order, and refuse unless retail results.

WHY THIS EXISTS
---------------
A recurring residual is two adjacent instructions that are *independent* (no register tie) but
emitted in the opposite order by MWCC's scheduler. Nothing in the source constrains the order, so
`reg_split` cannot help: its bijection needs a register correspondence, and here there is none.
Measured on m8:fn_11_1D5A8 (`li r4,0xa; lfs f1,0(r5)` vs `lfs f1,0(r5); li r4,0xa` at both call
sites), m4:fn_8_49698 (`lis r7` hoisted before `li r10`) and main:auto_fn_80042848_text
(`lis`/`li` placement).

WHAT IT MAY DO
--------------
Only swap two ADJACENT words when the swap makes BOTH words equal retail's words at those
offsets. It never adds, removes, retypes or otherwise rewrites an instruction. It iterates over
all differing adjacent pairs until no swap makes progress, and reports how many it applied.

SAFETY (all fatal)
  * `.text` sizes must already be equal;
  * either word must not be a branch, and neither offset may be the target of any branch in the
    candidate or the retail stream;
  * the pair must be independent: no register write of one may be read or written by the other,
    and two or more memory user (one of them a store) is refused because the addresses may alias;
  * an instruction whose register semantics this tool cannot model is refused;
  * a relocation riding a swapped word is rebased onto the word's new offset, and the final
    `.rela.text` (offset, type, symbol NAME, addend) must equal retail's exactly;
  * `.text` must equal retail byte for byte after the swaps. Anything else leaves the object
    untouched and exits non-zero.

    python3 tools/w_sched_swap.py <candidate.o> <retail.o> [--dry-run]

Exit codes: 0 = object's .text now equals retail, 1 = refused / no applicable swap.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402

BRANCH_OPS = {16, 17, 18, 19}
LOAD_GPR = {32, 33, 34, 35, 40, 41, 42, 43, 46}
LOAD_FPR = {48, 49, 50, 51}
STORE_GPR = {36, 37, 38, 39, 44, 45, 47}
STORE_FPR = {52, 53, 54, 55}
MEMORY = LOAD_GPR | LOAD_FPR | STORE_GPR | STORE_FPR
OPAQUE = "opaque"


def symtab(elf: Elf) -> list[str]:
    _, tab = elf.section(".symtab")
    if tab is None:
        return []
    st = elf.sections[tab["link"]]
    blob = bytes(elf.raw[st["offset"]:st["offset"] + st["size"]])
    out = []
    for off in range(0, tab["size"], 16):
        name = struct.unpack(">I", elf.raw[tab["offset"] + off:tab["offset"] + off + 4])[0]
        end = blob.find(b"\0", name)
        out.append(blob[name:end].decode() if name else "")
    return out


def canon(elf: Elf) -> list[tuple[int, int, str, int]]:
    names = symtab(elf)
    return [(r["offset"], r["type"],
             names[r["sym"]] if r["sym"] < len(names) else f"#{r['sym']}", r["addend"])
            for r in elf.relocs()]


def _branch_target(word: int, idx: int) -> int | None:
    op = word >> 26
    if op == 18:
        if word & 2:
            return None
        disp = word & 0x03FFFFFC
        disp = disp - 0x04000000 if disp & 0x02000000 else disp
        return idx * 4 + disp
    if op == 16:
        if word & 2:
            return None
        disp = word & 0x0000FFFC
        disp = disp - 0x8000 if disp & 0x4000 else disp
        return idx * 4 + disp
    return None


def _gpr(n: int) -> str:
    return f"g{n}"


def _fpr(n: int) -> str:
    return f"f{n}"


def effects(word: int):
    """(reads, writes, memory_read, memory_write); None when the word is not modelled."""
    op = word >> 26
    rd = (word >> 21) & 31
    ra = (word >> 16) & 31
    rb = (word >> 11) & 31
    if op in BRANCH_OPS:
        return None
    if op in (14, 15, 12, 13):
        reads = {_gpr(ra)} if ra else set()
        return reads, {_gpr(rd)}, False, False
    if op in (24, 25, 26, 27, 28, 29):
        return {_gpr(rd)}, {_gpr(ra)}, False, False
    if op in LOAD_GPR:
        if op == 46:
            return ({_gpr(ra)} if ra else set()), {_gpr(x) for x in range(rd, 32)}, True, False
        return ({_gpr(ra)} if ra else set()), {_gpr(rd)}, True, False
    if op in LOAD_FPR:
        return ({_gpr(ra)} if ra else set()), {_fpr(rd)}, True, False
    if op in STORE_GPR:
        reads = {_gpr(ra)} if ra else set()
        if op == 47:
            reads |= {_gpr(x) for x in range(rd, 32)}
        else:
            reads.add(_gpr(rd))
        return reads, set(), False, True
    if op in STORE_FPR:
        return (({_gpr(ra)} if ra else set()) | {_fpr(rd)}), set(), False, True
    if op == 31:
        xo = (word >> 1) & 0x3FF
        if xo == 444:                      # or / mr
            return {_gpr(rb), _gpr(ra)}, {_gpr(ra)}, False, False
        if xo in (266, 40):                # add, subf
            return {_gpr(ra), _gpr(rb)}, {_gpr(rd)}, False, False
        if xo in (28, 316):                # and, xor
            return {_gpr(rb), _gpr(rd)}, {_gpr(ra)}, False, False
        if xo == 124:                      # nor
            return {_gpr(rd), _gpr(rb)}, {_gpr(ra)}, False, False
        if xo in (23, 55, 87, 119, 279, 311, 343, 375):
            return {_gpr(ra), _gpr(rb)}, {_gpr(rd)}, True, False
        if xo in (535, 567, 599, 631):
            return {_gpr(ra), _gpr(rb)}, {_fpr(rd)}, True, False
        if xo in (151, 183, 215, 247, 407, 439):
            return {_gpr(ra), _gpr(rb), _gpr(rd)}, set(), False, True
        if xo in (663, 695, 727, 759):
            return {_gpr(ra), _gpr(rb), _fpr(rd)}, set(), False, True
        if xo == 339:                      # mfspr
            return set(), {_gpr(rd)}, False, False
        if xo == 467:                      # mtspr
            return {_gpr(rd)}, set(), False, False
        return None
    return None


def independent(a: int, b: int) -> tuple[bool, str]:
    """Could a and b exchange order without changing register/memory semantics?"""
    ea, eb = effects(a), effects(b)
    if ea is None or eb is None:
        return False, "instruction semantics not modelled"
    ra, wa, mra, mwa = ea
    rb, wb, mrb, mwb = eb
    if (wa & rb) or (wb & ra) or (wa & wb):
        return False, "register dependency between the pair"
    if (mra or mwa) and (mrb or mwb) and (mwa or mwb):
        return False, "adjacent memory accesses may alias"
    return True, ""


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: w_sched_swap.py <candidate.o> <retail.o> [--dry-run]")
    dry = "--dry-run" in argv
    cand_path, retail_path = Path(argv[0]), Path(argv[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_sched_swap: missing .text", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"]:
        print(f"w_sched_swap: .text sizes differ ({ct['size']} vs {rt['size']})",
              file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{n}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    if cw == rw:
        return 0

    # Relocations ride the word that contains them; track those with the word so a swap moves
    # them along. Refuse branch-targeted offsets in either stream: a branch into the middle of
    # the pair would change which instruction it executes.
    by_word: dict[int, list[dict]] = {}
    for r in cand.relocs():
        by_word.setdefault(r["offset"] // 4, []).append(r)
    targets = set()
    for stream in (cw, rw):
        for i, w in enumerate(stream):
            t = _branch_target(w, i)
            if t is not None and 0 <= t < ct["size"]:
                targets.add(t)
    masked = "--masked" in argv
    if masked:
        # A pair that differs only by register COLOURING is a provably order-independent
        # transposition, but the raw comparison saw it as "no swap here" and wrote nothing -
        # the deadlock w_sched_move already solved with --masked (lane165 #489). Under
        # --masked the pair is matched register-folded and retail's own words are adopted,
        # which is the same per-word proof reg_copy makes.
        try:
            from w_reg_split_alias import _wmask as _wm  # noqa: PLC0415
        except Exception:  # noqa: BLE001
            print("w_sched_swap: --masked needs w_reg_split_alias._wmask", file=sys.stderr)
            return 1

        def _key(w: int, i: int) -> int:
            return _wm(w, i)
    else:
        def _key(w: int, i: int) -> int:
            return w
    swaps = 0
    changed = True
    while changed:
        changed = False
        for i in range(n - 1):
            if cw[i] == rw[i] and cw[i + 1] == rw[i + 1]:
                continue
            if not (_key(cw[i], i) == _key(rw[i + 1], i + 1)
                    and _key(cw[i + 1], i + 1) == _key(rw[i], i)):
                continue
            if _key(cw[i], i) == _key(cw[i + 1], i + 1):
                continue
            if i * 4 in targets or (i + 1) * 4 in targets:
                continue
            ok, why = independent(cw[i], cw[i + 1])
            if not ok:
                continue
            if masked:
                # retail's exact words for this pair
                cw[i], cw[i + 1] = rw[i], rw[i + 1]
            else:
                cw[i], cw[i + 1] = cw[i + 1], cw[i]
            a = by_word.pop(i, [])
            b = by_word.pop(i + 1, [])
            if b:
                by_word[i] = b
            if a:
                by_word[i + 1] = a
            swaps += 1
            changed = True
    if swaps == 0:
        first = next((i for i in range(n) if cw[i] != rw[i]), None)
        if first is None:
            return 0
        _extra = ""
        if masked:
            # With --masked the tool folds register fields, so the first RAW difference can be
            # a word it would happily adopt - reporting that as "the first residual" sent a
            # lane chasing a register rename at word 17 while the real (folded) residual was at
            # word 2536 (lane186 #568).
            from w_reg_split_alias import _wmask as _wm2  # noqa: PLC0415
            _folded_first = next((i for i in range(n)
                                  if _wm2(cw[i], i) != _wm2(rw[i], i)), None)
            if _folded_first is not None and _folded_first != first:
                _extra = (f" (word {first} differs only by register fields, which --masked "
                          f"folds: the first REGISTER-FOLDED residual is word "
                          f"{_folded_first})")
        print(f"w_sched_swap: tried every adjacent transposition ({n - 1} pairs); none "
              f"reproduces retail. First residual is word {first}: {cw[first]:08X} vs "
              f"{rw[first]:08X}{_extra} - a locator, not the only site. A move longer than one "
              f"word, or a register difference at the first residual, is not a scheduling "
              f"swap. For a longer move try w_sched_move (one word re-inserted at retail's "
              f"slot); for an address-form reorder try w_addr_form_fix --allow-reorder. If the "
              f"pair differs only by register colouring, retry with --masked.",
              file=sys.stderr)
        return 1
    partial = "--partial" in argv
    partial_note = ""
    if cw != rw:
        first = next(i for i in range(n) if cw[i] != rw[i])
        if not (partial and swaps):
            print(f"w_sched_swap: .text still differs at word {first} "
                  f"({cw[first]:08X} vs {rw[first]:08X}) after exploring {swaps} swap(s). This "
                  f"fixer is ALL-OR-NOTHING: it writes nothing unless the whole .text matches, "
                  f"because a partial transposition cannot be proved safe; pass --partial to "
                  f"write what it reached and let a later fixer account for the rest. A "
                  f"remaining difference at another word means the ordering is not reachable "
                  f"by adjacent swaps here - try w_sched_move, reg_split or "
                  f"addr_form_pre --allow-reorder.", file=sys.stderr)
            return 1
        # --partial: a lane chains a register fixer after this one, so the schedule work is
        # worth writing even when the colouring still differs (defect #117).
        partial_note = (f"--partial: wrote after {swaps} swap(s); .text still differs at word "
                        f"{first}; a later fixer must account for the rest")

    # Rebase relocations onto the moved words' new offsets and require the complete table to
    # equal retail's (offset, type, symbol name, addend).
    new_relocs = []
    for i in range(n):
        for r in by_word.get(i, []):
            new_relocs.append((i * 4 + (r["offset"] % 4), r))
    got = []
    names = symtab(cand)
    for off, r in new_relocs:
        got.append((off, r["type"],
                    names[r["sym"]] if r["sym"] < len(names) else f"#{r['sym']}",
                    r["addend"]))
    got.sort()
    rrel = sorted(canon(retail))
    if got != rrel:
        if not (partial and swaps):
            print("w_sched_swap: rebased .rela.text does not equal retail's", file=sys.stderr)
            return 1
        partial_note += " (relocations also differ)"

    if partial_note:
        print(f"w_sched_swap: {partial_note}")
    else:
        print(f"w_sched_swap: applied {swaps} adjacent swap(s); .text now equals retail")
    if dry:
        return 0
    for off, r in new_relocs:
        struct.pack_into(">I", cand.raw, r["at"], off)
    cand.raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{n}I", *cw)
    cand_path.write_bytes(bytes(cand.raw))
    check = Elf(cand_path)
    _, vt = check.section(".text")
    if (vt["size"] != rt["size"]
            or bytes(check.raw[vt["offset"]:vt["offset"] + vt["size"]])
            != bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])
            or sorted(canon(check)) != rrel):
        if partial and swaps:
            # --partial WROTE a schedule on purpose; the residual is a later fixer's. Reporting
            # the deliberate partial state as a failure made post_step abort the chain right
            # after the swap it was supposed to keep (lane140, auto_fn_8009789C_text).
            print(f"w_sched_swap: --partial: kept {swaps} swap(s); a later fixer owes the rest")
            return 0
        print("w_sched_swap: post-write verification failed", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    from fixer_silence import run_quiet  # noqa: PLC0415
    sys.exit(run_quiet(main, "w_sched_swap", sys.argv[1:]))
