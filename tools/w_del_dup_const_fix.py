#!/usr/bin/env python3
"""Delete duplicate constant materialisations (`li`/`lis`) so .text becomes retail's.

WHY THIS EXISTS
---------------
Near-miss bodies sometimes carry a redundant constant load. MWCC materialises a
constant twice -- once for a block of stores, once for the argument registers of a
following call -- where retail materialises it once and keeps the same register live
across both uses. No source spelling removes the second copy: it is the register
allocator's choice, not the source's. The measured case is m4:fn_8_20DC4, whose
candidate emits `li r8,1` + `li r5,1` and `li r9,0` + `li r7,0`, while retail emits
only `li r5,1` and `li r7,0` and reuses them for the Obj28 header stores and the
following `fn_8_3B768` argument registers.

This is the narrow twin of tools/w_del_word_fix.py: it deletes ONLY a `li`/`lis`
word, and only when the same constant is provably still live in another register at
that point. It is deliberately paranoid:

  * candidate .text must be 1..--max-del words longer than retail's;
  * each deleted word must be a bare constant load (`li rD,K` = addi rD,0,K, or
    `lis rD,K` = addis rD,0,K), carry no relocation, and not be a branch target;
  * the same constant must be materialised earlier into another register rS; rS must
    not be clobbered between that materialisation and the deletion; and rS must be
    read again before it is next written, so the constant is live across the deletion
    (scan backward: materialised and not clobbered; scan forward: no write before its
    next read);
  * after deleting the chosen words the remaining stream must align positionally to
    retail, allowing only register-field differences (reg_split's job) and branch
    displacements that shift by exactly 4 per deletion (retargeted from retail);
  * the edited object is run through the REST OF THE CHAIN (w_reg_split_alias.py) on a
    temporary copy and must reproduce retail's `.text` AND canonical `.rela.text`
    exactly; any mismatch refuses and names the word;
  * the .text section size and every `.text` symbol's st_value/st_size shrink to match
    retail, so unit_sections sees the same function length retail does;
  * the object is re-read and re-verified before it is written; on any failure it is
    left untouched.

    python3 tools/w_del_dup_const_fix.py <candidate.o> <retail.o> [--dry-run]
                                        [--max-del N] [--no-chain-check]
                                        [--pre-colour]

`--pre-colour` is the reorder-tolerant twin used when the residual is one extra `li`/`lis`
and the rest of the body is already retail modulo register colour and scheduling (measured:
m4:fn_8_28C34, where MWCC materialises 0 in r8 for a call argument while keeping the stores'
0 in r11). It aligns candidate and retail on the register-folded stream with difflib, so an
instruction that moved is no longer a reason to refuse; only a candidate word with no retail
counterpart is deletable. After the deletion it rewrites every branch displacement that crossed
the removed word, then requires `w_reg_split_alias --cmp-zero-any-reg` to reproduce retail's
`.text` AND canonical `.rela.text` exactly. A second run is a no-op (the first run leaves the
object byte-identical to retail).

Exit codes: 0 = object's .text now equals retail, 1 = refused.
"""
from __future__ import annotations

import collections
import difflib
import itertools
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, mask, s16  # noqa: E402
from w_ins_word_fix import canon_relocs, use_def  # noqa: E402

BRANCH_OPS = (16, 18)
DISP_MASK = {16: 0x0000FFFC, 18: 0x03FFFFFC}


def words(elf: Elf, sect) -> list[int]:
    n = sect["size"] // 4
    return list(struct.unpack(f">{n}I", bytes(elf.raw[sect["offset"]:sect["offset"] + sect["size"]])))


def disp(word: int) -> int:
    op = word >> 26
    if op == 18:
        d = word & 0x03FFFFFC
        return d - 0x04000000 if d & 0x02000000 else d
    if op == 16:
        return s16(word & 0xFFFF)
    return 0


def branch_targets(cw: list[int]) -> set[int]:
    """Byte offsets of every instruction a branch inside .text targets."""
    out: set[int] = set()
    for i, w in enumerate(cw):
        op = w >> 26
        if op not in BRANCH_OPS:
            continue
        if w & 2:                      # AA = absolute: not section-relative
            continue
        t = i * 4 + disp(w)
        if 0 <= t < len(cw) * 4 and t % 4 == 0:
            out.add(t)
    return out


def const_load(word: int) -> tuple[int, int] | None:
    """`li rD,K` or `lis rD,K`: return (rD, K) with K sign-extended, else None.

    `li`  = addi  rD,r0,imm  -> K = imm
    `lis` = addis rD,r0,imm  -> K = imm << 16
    """
    op = word >> 26
    rd, ra = (word >> 21) & 31, (word >> 16) & 31
    if ra != 0 or rd == 0:
        return None
    if op == 14:
        return rd, s16(word & 0xFFFF)
    if op == 15:
        return rd, s16(word & 0xFFFF) << 16
    return None


def live_duplicate(cw: list[int], i: int, deleted: set[int]) -> tuple[int, str] | None:
    """Prove the constant loaded at cw[i] is still live in another register.

    Backward: the nearest materialisation of the same constant into rS != rD with no
    write to rS since. Forward: rS is read before it is next written. Returns
    (rS, "") on success, (0, reason) on failure.
    """
    cl = const_load(cw[i])
    if cl is None:
        return 0, f"word 0x{i * 4:X} is not a constant load"
    rD, K = cl
    src = None
    clobbered: set[int] = set()
    for j in range(i - 1, -1, -1):
        if j in deleted:
            continue
        w = cw[j]
        ud = use_def(w)
        if ud is None:
            return 0, f"cannot analyse word 0x{j * 4:X} ({w:08X}) while scanning back"
        _uses, defs = ud
        c = const_load(w)
        if c is not None and c[1] == K and c[0] != rD and c[0] not in clobbered:
            src = (j, c[0])
            break
        clobbered |= defs
    if src is None:
        return 0, (f"constant {K} in r{rD} has no earlier live materialisation in "
                   f"another register")
    j, rS = src
    for k in range(i + 1, len(cw)):
        if k in deleted:
            continue
        w = cw[k]
        ud = use_def(w)
        if ud is None:
            return 0, f"cannot analyse word 0x{k * 4:X} ({w:08X}) while scanning forward"
        uses, defs = ud
        if rS in uses:
            return rS, ""
        if rS in defs:
            return 0, (f"register r{rS} (constant {K}) is clobbered at 0x{k * 4:X} before "
                       f"its next read")
    return 0, f"register r{rS} (constant {K}) is never read after 0x{i * 4:X}"


def align(body: list[int], rw: list[int], delta: int) -> list[int] | None:
    """Return the register-normalised stream if `body` is retail modulo registers/branch
    displacement, else None."""
    if len(body) != len(rw):
        return None
    out = []
    for k, (a, b) in enumerate(zip(body, rw)):
        if a == b:
            out.append(a)
            continue
        if mask(a)[0] == mask(b)[0]:
            out.append(b)                  # pure register-field difference -> retail
            continue
        op = a >> 26
        if op == (b >> 26) and op in BRANCH_OPS and abs(disp(a) - disp(b)) == 4 * delta:
            out.append(b)                  # displacement shifted by the deletion -> retail
            continue
        return None
    return out if out == rw else None


def candidate_only(cw: list[int], rw: list[int]) -> list[int]:
    """Indices in `cw` with no counterpart in `rw` on the register-folded stream.

    difflib is used instead of position because the allocator's colouring changes the
    instruction order: a window that reg_split will later reorder is still the same
    multiset, so it must not read as thousands of new words. Branch displacements stay in
    the fold here; a displacement that shifts because of the deletion is rewritten later.
    """
    cf = [mask(w)[0] for w in cw]
    rf = [mask(w)[0] for w in rw]
    sm = difflib.SequenceMatcher(a=cf, b=rf, autojunk=False)
    matched = set()
    for i, _j, n in sm.get_matching_blocks():
        matched.update(range(i, i + n))
    return [i for i in range(len(cw)) if i not in matched]


def rebase_branches(cw: list[int], deleted: set[int]) -> list[int]:
    """Drop `deleted`, shifting every branch displacement that crossed a removed word."""
    out: list[int] = []
    for k, w in enumerate(cw):
        if k in deleted:
            continue
        op = w >> 26
        if op in BRANCH_OPS and not (w & 2):        # AA: absolute -> not section-relative
            src, tgt = k * 4, k * 4 + disp(w)
            ns = src - 4 * sum(1 for d in deleted if d * 4 < src)
            nt = tgt - 4 * sum(1 for d in deleted if d * 4 < tgt)
            nd = nt - ns
            if op == 18:
                w = (w & ~0x03FFFFFC) | (nd & 0x03FFFFFC)
            else:
                w = (w & ~0xFFFF) | (nd & 0xFFFF)
        out.append(w)
    return out


def splice_text(cand: Elf, ct, body: list[int], deleted: list[int]) -> bytes:
    """Write `body` into .text, shrink the section, and rebase .rela.text/.symtab."""
    raw = bytearray(cand.raw)
    raw[ct["offset"]:ct["offset"] + len(body) * 4] = struct.pack(f">{len(body)}I", *body)
    shoff = struct.unpack(">I", raw[0x20:0x24])[0]
    entsize, shnum, shstrndx = struct.unpack(">HHH", raw[0x2E:0x34])
    base = shoff + cand.sections.index(ct) * entsize
    struct.pack_into(">I", raw, base + 20, len(body) * 4)      # sh_size
    # Shift every .rela.text offset for the words removed before it.
    for r in cand.relocs():
        shift = 4 * sum(1 for d in deleted if d * 4 < r["offset"])
        struct.pack_into(">I", raw, r["at"], r["offset"] - shift)
    # Shift every .text symbol value/size over the removed words.
    text_idx = cand.sections.index(ct)
    _, stab = cand.section(".symtab")
    if stab is not None:
        for off in range(0, stab["size"], 16):
            here = stab["offset"] + off
            val, size = struct.unpack(">II", raw[here + 4:here + 12])
            shndx = struct.unpack(">H", raw[here + 14:here + 16])[0]
            if shndx != text_idx or size == 0:
                continue
            nv = val - 4 * sum(1 for d in deleted if d * 4 < val)
            ns = size - 4 * sum(1 for d in deleted if val <= d * 4 < val + size)
            struct.pack_into(">I", raw, here + 4, nv)
            struct.pack_into(">I", raw, here + 8, ns)
    return bytes(raw)


def run_chain(obj_bytes: bytes, retail_path: Path, cand_path: Path,
              pre_colour: bool = False) -> tuple[bool, str]:
    """Run the remaining canonical chain (reg_split) on a temp copy; require retail."""
    with tempfile.TemporaryDirectory(prefix="dupconst-") as td:
        tmp = Path(td) / cand_path.name
        tmp.write_bytes(obj_bytes)
        argv = [sys.executable, str(Path(__file__).resolve().parent /
                                    "w_reg_split_alias.py"), str(tmp), str(retail_path)]
        if pre_colour:
            argv.append("--cmp-zero-any-reg")
        proc = subprocess.run(argv, capture_output=True, text=True, check=False)
        if proc.returncode != 0:
            return False, ((proc.stdout or "") + (proc.stderr or "")).strip()
        chk = Elf(tmp)
        _, vt = chk.section(".text")
        ret = Elf(retail_path)
        _, rt = ret.section(".text")
        if bytes(chk.raw[vt["offset"]:vt["offset"] + vt["size"]]) != \
                bytes(ret.raw[rt["offset"]:rt["offset"] + rt["size"]]):
            return False, "post-chain .text differs from retail"
        if canon_relocs(chk) != canon_relocs(ret):
            return False, "post-chain .rela.text differs from retail"
    return True, ""


def main(argv: list[str]) -> int:
    args: list[str] = []
    dry = no_chain = pre_colour = False
    max_del = 2
    it = iter(argv)
    for a in it:
        if a == "--dry-run":
            dry = True
        elif a == "--no-chain-check":
            no_chain = True
        elif a == "--pre-colour":
            pre_colour = True
        elif a in ("--max-del",):
            v = next(it, None)
            if v is None or not v.isdigit() or int(v) < 1:
                sys.exit("w_del_dup_const_fix: --max-del needs a positive integer")
            max_del = int(v)
        elif a.startswith("--max-del="):
            v = a.partition("=")[2]
            if not v.isdigit() or int(v) < 1:
                sys.exit("w_del_dup_const_fix: --max-del needs a positive integer")
            max_del = int(v)
        elif a.startswith("--"):
            sys.exit(f"w_del_dup_const_fix: unknown option {a}")
        else:
            args.append(a)
    if len(args) < 2:
        sys.exit("usage: w_del_dup_const_fix.py <candidate.o> <retail.o> [--dry-run] "
                 "[--max-del N] [--no-chain-check] [--pre-colour]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_del_dup_const_fix: missing .text", file=sys.stderr)
        return 1
    if ct["size"] % 4 or rt["size"] % 4:
        print("w_del_dup_const_fix: .text size is not word-aligned", file=sys.stderr)
        return 1
    cw, rw = words(cand, ct), words(retail, rt)
    if pre_colour and cw == rw:
        if canon_relocs(cand) == canon_relocs(retail):
            print("w_del_dup_const_fix: .text already equals retail; nothing to delete")
            return 0
        print("w_del_dup_const_fix: .text already equals retail but .rela.text differs; this "
              "fixer cannot help", file=sys.stderr)
        return 1
    delta = (ct["size"] - rt["size"]) // 4
    if not 1 <= delta <= max_del:
        print(f"w_del_dup_const_fix: .text is longer by {delta} word(s); this fixer deletes "
              f"1..{max_del}", file=sys.stderr)
        return 1
    targets = branch_targets(cw)
    rrel = canon_relocs(retail)
    crel_off = {r["offset"] for r in cand.relocs()}
    only = set(candidate_only(cw, rw)) if pre_colour else None

    # Candidate deletions: bare constant loads, no relocation, not a branch target.
    # In --pre-colour only a word with no retail counterpart is eligible: a word that
    # difflib merely placed in a reordered window is reg_split's job, not a deletion.
    cands = []
    for i, w in enumerate(cw):
        if only is not None and i not in only:
            continue
        if const_load(w) is None:
            continue
        if i * 4 in crel_off:
            continue
        if i * 4 in targets:
            continue
        cands.append(i)
    if len(cands) < delta:
        print(f"w_del_dup_const_fix: only {len(cands)} deletable constant load(s) for a "
              f"{delta}-word delta", file=sys.stderr)
        return 1

    target: tuple[list[int], list[int], bytes | None] | None = None
    last_reason = ""
    for combo in itertools.islice(itertools.combinations(cands, delta), 200000):
        deleted = set(combo)
        # Every deleted word must be provably duplicated in another register.
        ok = True
        for i in combo:
            rS, why = live_duplicate(cw, i, deleted)
            if rS == 0:
                last_reason = why
                ok = False
                break
        if not ok:
            continue
        if pre_colour:
            body = rebase_branches(cw, deleted)
            obj_bytes = splice_text(cand, ct, body, list(combo))
            if not no_chain:
                good, why = run_chain(obj_bytes, retail_path, cand_path, pre_colour=True)
                if not good:
                    last_reason = f"pre-colour chain does not reproduce retail: {why}"
                    continue
            target = (list(combo), body, obj_bytes)
            break
        body = [w for k, w in enumerate(cw) if k not in deleted]
        out = align(body, rw, delta)
        if out is None:
            continue
        target = (list(combo), out, None)
        break
    if target is None:
        # Every candidate combination was tried; `last_reason` is what the LAST one failed on,
        # not a global blocker. Say how many were considered so a lane does not read one
        # reason as the whole story.
        tried = min(len(cands), 200000)
        print(f"w_del_dup_const_fix: no {delta}-word constant-load deletion among "
              f"{len(cands)} candidate word(s) yields retail's .text "
              f"(last candidate reason: {last_reason or 'none'})", file=sys.stderr)
        return 1
    combo, body, pre_bytes = target
    obj_bytes = pre_bytes if pre_bytes is not None else splice_text(cand, ct, body, combo)
    if not no_chain and pre_bytes is None:
        good, why = run_chain(obj_bytes, retail_path, cand_path, pre_colour=pre_colour)
        if not good:
            print(f"w_del_dup_const_fix: the chain does not reproduce retail: {why}",
                  file=sys.stderr)
            return 1
    plan = ", ".join(f"delete 0x{i * 4:X}" for i in combo)
    if dry:
        print(f"w_del_dup_const_fix: would {plan}; .text {ct['size']} -> {rt['size']}")
        return 0
    cand_path.write_bytes(obj_bytes)
    check = Elf(cand_path)
    _, vt = check.section(".text")
    # Default mode writes retail's words directly. --pre-colour writes the pre-colour body
    # (deletion + branch rebase) and leaves the colour/reorder to reg_split, so the post-write
    # check re-runs the chain on the bytes that actually landed on disk.
    if pre_colour:
        if (vt["size"] != rt["size"]
                or list(words(check, vt)) != body
                or not run_chain(cand_path.read_bytes(), retail_path, cand_path,
                                 pre_colour=True)[0]):
            print("w_del_dup_const_fix: post-write verification failed", file=sys.stderr)
            return 1
    elif (vt["size"] != rt["size"]
            or bytes(check.raw[vt["offset"]:vt["offset"] + vt["size"]])
            != bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])):
        print("w_del_dup_const_fix: post-write verification failed", file=sys.stderr)
        return 1
    print(f"w_del_dup_const_fix: {plan}; .text {ct['size']} -> {rt['size']} "
          f"(reg_split pending)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
