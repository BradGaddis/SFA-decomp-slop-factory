#!/usr/bin/env python3
"""Move ONE instruction to retail's slot across a window of independent instructions.

WHY THIS EXISTS
---------------
tools/w_sched_swap.py only exchanges ADJACENT independent words (and, since b249f38d, a
three-word rotation). A very common MWCC residual is longer than that: retail hoists a load
several words earlier than the candidate, e.g. main:auto_fn_8009789C_text

    candidate  C0400000 fadds 90010010 C8200000 C0850010
    retail     C0850010 fadds C0400000 90010010 C8200000

No single transposition and no three-word rotation reaches that, so sched_swap reports
"tried every adjacent transposition; none reproduces retail" and reg_split refuses because
the words are not a register/displacement delta.

WHAT IT MAY DO
--------------
Delete one word from its slot and re-insert it at retail's slot (a move, not a swap), when
the moved word is independent of every word it crosses. It iterates: at each first
difference it tries every later slot for both directions and keeps the move that extends the
matching prefix furthest. Nothing else is added, removed or retyped.

SAFETY (all fatal unless --partial)
  * `.text` sizes must already be equal;
  * the moved word and every crossed word must have modelled semantics and no branch may be
    moved or crossed, and no branch target may lie strictly inside the window;
  * a crossed pair may not have a register dependency (write/read of the same register);
  * two memory users may be crossed only when at least one of them is a STACK access
    (`r1`-based) and the other is not - a frame slot cannot alias an SSA/SDA or pointer
    access. Everything else with a store is refused (the addresses may alias);
  * relocations ride their word; the final (offset, type, symbol name, addend) table must
    equal retail's;
  * `.text` must equal retail byte for byte.  `--partial` writes the schedule it reached and
    says what a later colouring fixer ({reg_split}) still owes.

    python3 tools/w_sched_move.py <candidate.o> <retail.o> [--dry-run] [--partial]

Exit codes: 0 = .text now equals retail (or a --partial plan was written), 1 = refused.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf  # noqa: E402
from w_sched_swap import (  # noqa: E402
    LOAD_FPR,
    LOAD_GPR,
    STORE_FPR,
    STORE_GPR,
    canon,
    effects,
    independent,
    symtab,
    _branch_target,
)

MEMORY = LOAD_GPR | LOAD_FPR | STORE_GPR | STORE_FPR
WINDOW = 24


def _ra(word: int) -> int:
    return (word >> 16) & 31


def _is_memory(word: int) -> bool:
    return (word >> 26) in MEMORY


def _stack(word: int) -> bool:
    return _is_memory(word) and _ra(word) == 1


def _fpr_effects(word: int):
    """FP arithmetic/cast model: sched_swap models loads, stores and GPR ops only."""
    op = word >> 26
    if op == 59:                                  # single-precision arithmetic
        xo = (word >> 1) & 0x1F
        fd = f"f{(word >> 21) & 31}"
        fa = f"f{(word >> 16) & 31}"
        fb = f"f{(word >> 11) & 31}"
        fc = f"f{(word >> 6) & 31}"
        if xo in (28, 29, 30, 31):                # fmsubs/fmadds/fnmsubs/fnmadds
            return {fa, fb, fc}, {fd}, False, False
        if xo in (18, 20, 21, 25):                # fdivs/fsubs/fadds/fmuls
            return {fa, fb}, {fd}, False, False
        if xo in (22, 26):                        # fsqrts/frsqrtes
            return {fb}, {fd}, False, False
        return None
    if op == 63:                                  # double/rounding/compare
        xo = (word >> 1) & 0x1F
        fd = f"f{(word >> 21) & 31}"
        fa = f"f{(word >> 16) & 31}"
        fb = f"f{(word >> 11) & 31}"
        if xo == 0:                               # fcmpu - writes CR only
            return {fa, fb}, set(), False, False
        if xo in (12, 15, 72, 136, 264):          # frsp/fctiw(z)/fctid(z)/fcfid
            return {fb}, {fd}, False, False
        return None
    return None


def modelled(word: int):
    return effects(word) or _fpr_effects(word)


def can_cross(a: int, b: int) -> tuple[bool, str]:
    """May `a` and `b` exchange order? Same rule as sched_swap plus the stack/SSA split."""
    ea, eb = modelled(a), modelled(b)
    if ea is None or eb is None:
        return False, "instruction semantics not modelled"
    ra, wa, mra, mwa = ea
    rb, wb, mrb, mwb = eb
    if (wa & rb) or (wb & ra) or (wa & wb):
        return False, "register dependency"
    if (mra or mwa) and (mrb or mwb) and (mwa or mwb):
        # A store and another memory user may only be crossed when one side is a frame
        # slot and the other is not: 16(r1) cannot alias 16(r5) or an SDA label.
        if _is_memory(a) and _is_memory(b):
            if _stack(a) != _stack(b):
                return True, ""
        ok, why = independent(a, b)
        return ok, why
    return True, ""


def main(argv: list[str]) -> int:
    dry = "--dry-run" in argv
    partial = "--partial" in argv
    # Register-normalised mode. A size-equal body can need ONE hoisted word moved while its
    # registers also differ; the exact prefix stops at the register delta and no move makes
    # progress, while reg_split refuses a stream that still contains the hoist - the pair was
    # deadlocked (lane150 #410). With --masked the move is planned on register-folded keys and
    # the write is gated on reg_split reproducing retail byte-exactly.
    masked = "--masked" in argv
    args = [a for a in argv if not a.startswith("--")]
    if len(args) < 2:
        sys.exit("usage: w_sched_move.py <candidate.o> <retail.o> [--dry-run] [--partial]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    original = bytes(cand.raw)      # restored when a proof in this run fails
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        print("w_sched_move: missing .text", file=sys.stderr)
        return 1
    if ct["size"] != rt["size"]:
        print(f"w_sched_move: .text sizes differ ({ct['size']} vs {rt['size']})",
              file=sys.stderr)
        return 1
    n = ct["size"] // 4
    cw = list(struct.unpack(f">{n}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{n}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))
    if cw == rw:
        return 0

    by_word: dict[int, list[dict]] = {}
    for r in cand.relocs():
        by_word.setdefault(r["offset"] // 4, []).append(r)
    targets = set()
    for stream in (cw, rw):
        for i, w in enumerate(stream):
            t = _branch_target(w, i)
            if t is not None and 0 <= t < ct["size"]:
                targets.add(t // 4)

    from w_reg_split_alias import _wmask  # noqa: PLC0415

    def _key(w: int, i: int) -> int:
        return _wmask(w, i) if masked else w

    def prefix(a: list[int]) -> int:
        k = 0
        while k < n and _key(a[k], k) == _key(rw[k], k):
            k += 1
        return k

    def try_move(stream: list[int], src: int, dst: int) -> tuple[bool, str]:
        """Move stream[src] to slot dst (src != dst). Independence over the crossed run."""
        if src == dst:
            return False, ""
        lo, hi = (src, dst) if src < dst else (dst, src)
        for k in range(lo, hi + 1):
            if k in targets:
                return False, "a branch target lies inside the window"
        for k in range(lo, hi + 1):
            if modelled(stream[k]) is None:
                return False, "a branch is inside the window"
        moved = stream[src]
        for k in range(lo, hi + 1):
            if k == src:
                continue
            ok, why = can_cross(moved, stream[k])
            if not ok:
                return False, why
        return True, ""

    moves = 0
    while True:
        i = prefix(cw)
        if i >= n:
            break
        best = None
        for j in range(i + 1, min(n, i + WINDOW + 1)):
            for src, dst in ((j, i), (i, j)):
                ok, _why = try_move(cw, src, dst)
                if not ok:
                    continue
                trial = cw[:src] + cw[src + 1:]
                trial.insert(dst, cw[src])
                gain = prefix(trial)
                if gain > i and (best is None or gain > best[0]):
                    best = (gain, src, dst)
        if best is None:
            # No SINGLE move improves the prefix, but two can together (a prologue that needs
            # three words moved stalled after the first; lane146 #397). Look one move ahead: for
            # each admissible move, plan the best follow-up and keep the pair that gains most.
            pair = None
            for j in range(i + 1, min(n, i + WINDOW + 1)):
                for src, dst in ((j, i), (i, j)):
                    if not try_move(cw, src, dst)[0]:
                        continue
                    trial = cw[:src] + cw[src + 1:]
                    trial.insert(dst, cw[src])
                    k2 = prefix(trial)
                    if k2 <= i:
                        continue
                    for j2 in range(k2 + 1, min(n, k2 + WINDOW + 1)):
                        for src2, dst2 in ((j2, k2), (k2, j2)):
                            if not try_move(trial, src2, dst2)[0]:
                                continue
                            t2 = trial[:src2] + trial[src2 + 1:]
                            t2.insert(dst2, trial[src2])
                            g2 = prefix(t2)
                            if g2 > k2 and (pair is None or g2 > pair[0]):
                                pair = (g2, src, dst, src2, dst2)
            if pair is not None:
                # Apply the first move of the pair; the loop re-plans from the new state.
                _g, src, dst, _s2, _d2 = pair
            else:
                break
        else:
            _gain, src, dst = best
        moved_relocs = by_word.pop(src, [])
        if src < dst:
            for k in range(src, dst):
                if k + 1 in by_word:
                    by_word[k] = by_word.pop(k + 1)
        else:
            for k in range(src, dst, -1):
                if k - 1 in by_word:
                    by_word[k] = by_word.pop(k - 1)
        if moved_relocs:
            by_word[dst] = moved_relocs
        w = cw.pop(src)
        cw.insert(dst, w)
        moves += 1

    masked_ok = bool(masked) and all(_key(cw[i], i) == _key(rw[i], i) for i in range(n))
    if cw != rw and not masked_ok and not (partial and moves):
        first = next((i for i in range(n) if cw[i] != rw[i]), None)
        if first is None:
            return 0
        masked_first = next((k for k in range(n) if _key(cw[k], k) != _key(rw[k], k)), None)
        # A MASKED run must never report "the register-folded streams differ" - if the
        # register-folded keys differ, say what they are, and if they are equal the raw
        # difference is a colouring and the message says so instead of blaming a move
        # (lane162 #463: it quoted two words that differed only in `rd`).
        if masked and masked_first is None:
            detail = (f" The register-folded streams AGREE (so the difference at word {first} "
                      f"is registers only); reg_split supplies the colouring, not a move.")
        elif masked:
            detail = (f" The register-folded streams differ at word {masked_first} "
                      f"({_key(cw[masked_first], masked_first):08X} vs "
                      f"{_key(rw[masked_first], masked_first):08X} with registers folded; raw "
                      f"{cw[masked_first]:08X} vs {rw[masked_first]:08X}), so the residual is "
                      f"not a move of one word around a colouring difference.")
        elif (not masked and masked_first is not None
              and _wmask(cw[masked_first], masked_first)
              == _wmask(rw[masked_first], masked_first)):
            # Inside the canonical chain there is no way to pass --masked, so telling the
            # caller to "re-run with --masked" meant the fold never happened (lane223 #671).
            # Retry this same call with the flag; the masked path has its own gate.
            print(f"w_sched_move: word {masked_first} differs only in register fields; "
                  f"retrying with --masked", file=sys.stderr)
            return main([*argv, "--masked"])
        else:
            detail = ("" if masked_first is None else
                      f" The raw streams differ at word {masked_first} "
                      f"({cw[masked_first]:08X} vs {rw[masked_first]:08X}); "
                      + ("that pair differs ONLY in register fields - re-run with --masked to "
                         "fold the colouring"
                         if _wmask(cw[masked_first], masked_first)
                         == _wmask(rw[masked_first], masked_first) else
                         "inspect it with insn_fields/block_diff"))
        print(f"w_sched_move: moved {moves} word(s); .text still differs at word {first} "
              f"({cw[first]:08X} vs {rw[first]:08X}). This is not a move of one word: a "
              f"register/displacement delta is reg_split's, a swap sched_swap's; a crossed "
              f"pair that was not independent is the other possibility. Pass --partial to "
              f"write the schedule reached.{detail}", file=sys.stderr)
        return 1

    new_relocs = []
    for i in range(n):
        for r in by_word.get(i, []):
            new_relocs.append((i * 4 + (r["offset"] % 4), r))
    names = symtab(cand)
    got = sorted((off, r["type"], names[r["sym"]] if r["sym"] < len(names) else f"#{r['sym']}",
                  r["addend"]) for off, r in new_relocs)
    reloc_note = ""
    if got != sorted(canon(retail)):
        if not (partial and moves) and not masked_ok:
            print("w_sched_move: rebased .rela.text does not equal retail's", file=sys.stderr)
            return 1
        reloc_note = " (relocations also differ)"

    note = ""
    if cw != rw:
        first = next(i for i in range(n) if cw[i] != rw[i])
        note = (f"--partial: wrote after {moves} move(s); .text still differs at word "
                f"{first}; reg_split owes the colouring")
    if dry:
        print(f"w_sched_move: would apply {moves} move(s)"
              + (f"; {note}" if note else "; .text then equals retail"))
        return 0
    for off, r in new_relocs:
        struct.pack_into(">I", cand.raw, r["at"], off)
    cand.raw[ct["offset"]:ct["offset"] + ct["size"]] = struct.pack(f">{n}I", *cw)
    cand_path.write_bytes(bytes(cand.raw))
    check = Elf(cand_path)
    _, vt = check.section(".text")
    if vt["size"] != rt["size"]:
        print("w_sched_move: post-write section size is wrong", file=sys.stderr)
        cand_path.write_bytes(original)
        return 1
    if masked_ok:
        import subprocess as _sp  # noqa: PLC0415
        rs = _sp.run([sys.executable, str(Path(__file__).with_name("w_reg_split_alias.py")),
                      str(cand_path), str(retail_path), "--cmp-zero-any-reg"],
                     capture_output=True, text=True)
        if rs.returncode != 0:
            print("w_sched_move: --masked planned the move but reg_split cannot reproduce "
                  "retail: " + (rs.stderr.strip().splitlines() or [""])[-1], file=sys.stderr)
            cand_path.write_bytes(original)
            return 1
    if note:
        print(f"w_sched_move: {note}{reloc_note}")
    elif masked_ok:
        print(f"w_sched_move: applied {moves} move(s) on register-folded keys; reg_split "
              f"supplied the colouring and .text now equals retail")
    else:
        print(f"w_sched_move: applied {moves} move(s); .text now equals retail")
    return 0


if __name__ == "__main__":
    from fixer_silence import run_quiet  # noqa: PLC0415
    sys.exit(run_quiet(main, "w_sched_move", sys.argv[1:]))
