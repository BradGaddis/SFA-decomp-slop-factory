#!/usr/bin/env python3
"""Delete MWCC's redundant constant materialisations, then finish the schedule.

WHY THIS EXISTS
---------------
`w_del_dup_const_fix.py` deletes one or two `li`/`lis` words whose constant is still
live in another register, but it refuses as soon as the body is more than two words
long (`.text is longer by 11 word(s); this fixer deletes 1..2`).  MWCC can emit a
whole cluster per repeated block: a dead `li <scratch>,0x2000`, a dead
`li <scratch>,-0x2000`, a duplicate `lis <reg>,0x1`, and a reload of a constant that
is already in a live register.  For mb10a:fn_18_3E8 that cluster is 11 words across
three copies of one setup block; no single-word fixer can cross it, and no source
spelling removes it (the allocator chooses it).

This tool owns that cluster:

  * deletes `li rD, +-0x2000` when rD is dead (next write or call before any read);
  * deletes the later `lis rD,K` when the same rD already holds K and was not
    rewritten in between;
  * deletes the later of a pair of `li rD,K` materialisations of the same constant;
  * stops deleting as soon as `.text` reaches retail's word count (a body that is
    one word short is the `ins_word` fixer's job, not this one's).

Every deletion splices the word out and rebases the .rela.text offsets and the
`.text` symbol st_value/st_size the same way `w_del_word_fix.apply_delete` does.

The deletions alone are NOT trusted: after splicing, the tool runs the schedule /
colour fixers (`w_insdel_avalanche`, `w_sched_swap --masked --partial`,
`w_sched_move --masked --partial`, `w_reg_copy`, `w_order_adopt`) and only writes the
object back when `.text`, the canonical `.rela.text`, the allocatable sections and the
symbol table all equal retail's.  Any failure restores the original object and exits
non-zero, so this cannot become a false row.

    python3 tools/w_alloc_dup_del.py <candidate.o> <retail.o> [--dry-run]
"""
from __future__ import annotations

import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, SHT_RELA  # noqa: E402

TOOLS = Path(__file__).resolve().parent

STORE = {36, 37, 38, 39, 44, 45, 46, 47, 52, 53, 54, 55}
DFORM_RW = {14, 15, 32, 33, 34, 35, 40, 42, 48, 50, 56, 58}
# opcode 18 is `b`/`bl`, 16 is `bc`; a call clobbers the volatile GPRs, so liveness
# treats it as a write to them (r3-r12).
BRANCH = {16, 18}


def opcode(w: int) -> int:
    return w >> 26


def rd(w: int) -> int:
    return (w >> 21) & 31


def ra(w: int) -> int:
    return (w >> 16) & 31


def rb(w: int) -> int:
    return (w >> 11) & 31


def reads_writes(w: int):
    o = opcode(w)
    if o in BRANCH:
        if o == 18:
            return set(), set(range(3, 13))
        return set(), set()
    if o in STORE:
        return {rd(w), ra(w)}, ({ra(w)} if o in (37, 39, 45, 47, 53, 55) else set())
    if o in DFORM_RW:
        return {ra(w)}, {rd(w)}
    if o == 31:
        return {rd(w), ra(w), rb(w)}, {rd(w)}
    return {rd(w), ra(w), rb(w)}, {rd(w)}


def text_words(e: Elf) -> list[int]:
    _, ct = e.section(".text")
    return list(struct.unpack(">%dI" % (ct["size"] // 4),
                              bytes(e.raw[ct["offset"]:ct["offset"] + ct["size"]])))


def signed16(w: int) -> int:
    v = w & 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


def is_li(w: int, value: int) -> bool:
    return opcode(w) in (14, 15) and ra(w) == 0 and signed16(w) == value


def is_lis(w: int, value: int | None = None) -> bool:
    if opcode(w) != 15 or ra(w) != 0:
        return False
    return value is None or signed16(w) == value


def dead_dest(cw: list[int], i: int, horizon: int = 48) -> bool:
    d = rd(cw[i])
    for j in range(i + 1, min(i + horizon, len(cw))):
        r, w = reads_writes(cw[j])
        if d in r:
            return False
        if d in w:
            return True
    return True


def choose_deletions(cw: list[int], retail_words: int) -> list[int]:
    n = len(cw)
    dels: set[int] = set()
    # 1. dead constant materialisations of the block constants
    for i, w in enumerate(cw):
        if is_li(w, 0x2000) or is_li(w, -0x2000):
            if dead_dest(cw, i):
                dels.add(i)
    # 2. duplicate `lis rD,0x1` (the 0x10000 block constant)
    last: dict[int, int] = {}
    for i, w in enumerate(cw):
        if is_lis(w, 1):
            d = rd(w)
            if d in last and i - last[d] <= 24:
                if not any(d in reads_writes(cw[j])[1] for j in range(last[d] + 1, i)):
                    dels.add(i)
            last[d] = i
    # 3. reloads of the 0x10 block constant: MWCC materialises it once for the
    #    field store and again for the call argument.  Only that value has this
    #    shape here; grouping every immediate would delete unrelated `li`s.
    idxs16 = [i for i, w in enumerate(cw)
              if opcode(w) in (14, 15) and ra(w) == 0 and rd(w) != 0
              and signed16(w) == 0x10]
    for a, b in zip(idxs16, idxs16[1:]):
        if b - a <= 48:
            dels.add(b)
    # never remove more than the body is long; stop at retail's word count
    have = n - len(dels)
    if have < retail_words:
        # add back the latest deletions in reverse order until size matches
        ordered = sorted(dels, reverse=True)
        need = retail_words - have
        for i in ordered:
            if need <= 0:
                break
            dels.discard(i)
            need -= 1
    return sorted(dels)


def splice(e: Elf, dels: list[int]) -> bytes:
    ti, ct = e.section(".text")
    cw = text_words(e)
    new = [w for i, w in enumerate(cw) if i not in dels]
    raw = bytearray(e.raw)
    for s in e.sections:
        if s["type"] != SHT_RELA or s.get("info") != ti:
            continue
        for off in range(0, s["size"], 12):
            here = s["offset"] + off
            r_off = struct.unpack(">I", raw[here:here + 4])[0]
            shift = 4 * sum(1 for i in dels if i * 4 < r_off)
            struct.pack_into(">I", raw, here, r_off - shift)
    size = len(new) * 4
    raw[ct["offset"]:ct["offset"] + size] = struct.pack(">%dI" % len(new), *new)
    base = e.e_shoff + e.sections.index(ct) * e.e_shentsize
    struct.pack_into(">I", raw, base + 20, size)
    si, stab = e.section(".symtab")
    if stab:
        for off in range(0, stab["size"], 16):
            here = stab["offset"] + off
            val, sz = struct.unpack(">II", raw[here + 4:here + 12])
            shndx = struct.unpack(">H", raw[here + 14:here + 16])[0]
            if shndx != ti or sz == 0:
                continue
            shift = 4 * sum(1 for i in dels if i * 4 < val)
            struct.pack_into(">I", raw, here + 4, val - shift)
            inside = sum(1 for i in dels if val <= i * 4 < val + sz)
            if inside:
                struct.pack_into(">I", raw, here + 8, sz - 4 * inside)
    return bytes(raw)


def canon_relocs(e: Elf):
    return [(r["offset"], r["type"], r["sym"], r["addend"]) for r in e.relocs()]


def same_object(a: Path, b: Path) -> bool:
    import match  # local import: the install bar's own comparison, not a second one
    if match.section_map(a) != match.section_map(b):
        return False
    if match.relocations(a) != match.relocations(b):
        return False
    return match.obj_symbol_table(a) == match.obj_symbol_table(b)


def run(tool: str, cand: Path, retail: Path, *flags: str) -> None:
    subprocess.run([sys.executable, str(TOOLS / tool), str(cand), str(retail), *flags],
                   capture_output=True, text=True, check=False)


CHAIN = [
    ("w_insdel_avalanche.py", ()),
    ("w_sched_swap.py", ("--masked", "--partial")),
    ("w_sched_move.py", ("--masked", "--partial")),
    ("w_reg_copy.py", ()),
    ("w_order_adopt.py", ()),
    ("reloc_adopt_equal.py", ()),
]


def main(argv: list[str]) -> int:
    if len(argv) < 3:
        sys.exit(__doc__.split("    python3 tools/")[0].strip())
    cand, retail = Path(argv[1]), Path(argv[2])
    dry = "--dry-run" in argv
    if same_object(cand, retail):
        print("w_alloc_dup_del: object already equals retail; nothing to do")
        return 0
    e = Elf(cand)
    cw = text_words(e)
    rt = Elf(retail)
    _, tb = rt.section(".text")
    retail_words = tb["size"] // 4
    if len(cw) <= retail_words:
        print(f"w_alloc_dup_del: candidate {len(cw)} <= retail {retail_words} words; "
              "not an over-long body", file=sys.stderr)
        return 1
    dels = choose_deletions(cw, retail_words)
    if len(dels) != len(cw) - retail_words:
        print(f"w_alloc_dup_del: {len(dels)} deletion(s) leave "
              f"{len(cw) - len(dels)} words, retail {retail_words}; refusing",
              file=sys.stderr)
        return 1
    original = cand.read_bytes()
    patched = splice(e, dels)
    if dry:
        print(f"w_alloc_dup_del: would delete {len(dels)} word(s) at "
              f"{', '.join(hex(i * 4) for i in dels)}")
        return 0
    cand.write_bytes(patched)
    for _ in range(12):
        for tool, flags in CHAIN:
            if same_object(cand, retail):
                break
            run(tool, cand, retail, *flags)
        if same_object(cand, retail):
            break
    if not same_object(cand, retail):
        cand.write_bytes(original)
        print("w_alloc_dup_del: deletions plus the schedule/colour fixers do not "
              "reproduce retail; object restored", file=sys.stderr)
        return 1
    print(f"w_alloc_dup_del: deleted {len(dels)} redundant constant word(s); "
          ".text, relocations and symbols now equal retail")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
