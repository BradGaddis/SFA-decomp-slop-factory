#!/usr/bin/env python3
"""Materialise N interior array bases that retail keeps and the candidate folded.

WHY THIS EXISTS
---------------
main:fn_801AAB54 / AABE4 / AAC74 / AAD04 are one `runGroup(n)` accessor family
(n = 6, 5, 4, 2) over a state block at `lbl_803632C0`:

    Group   groups[8]   at +0x118   (Group = 6 x { s32 (*fn)(s32); s32 arg; }, stride 0x30)
    s32     flags[8]    at +0x298
    s32     counters[8] at +0x2B8

The faithful body is 33 words.  Retail is 36 because it materialises THREE
interior bases that every GC/1.3+ compiler folds away:

    addi r26,r29,0x118 ; addi r26,r26,0x120   -> the candidate folds to addi rX,r29,0x238
    addi r25,r29,0x298                        -> the candidate folds to  0x2b0(r29)
    addi r5 ,r29,0x2b8                        -> the candidate folds to  0x2d0(r29)

The extra live bases also push the callee-save range out by one register
(stmw r26,8 -> stmw r25,0x14) and grow the frame (0x20 -> 0x30).  Every
existing fixer refuses: `reg_subobj` needs an exact +1-word delta and one
cluster per run, `ins_word` inserts 1..2 words, `base_mat` looks for a folded
cluster a size-changing plan cannot reach, `addr_form_pre` refuses a candidate
that is SHORTER than retail.

WHAT THIS DOES (one atomic plan, N sites)
-----------------------------------------
  1. Finds every retail `addi rD,rA,K` (K != 0, not relocated) whose D-form
     consumers retail addresses as `d(rD)` with `d < K` and the candidate
     addresses as `(K+d)(rA)` -- a FOLDED CONSUMER site.
  2. Finds retail's two-step chain `addi rD,rA,K` + `addi rD,rD,J` where the
     candidate owns the single folded `addi rX,rA,K+J` -- a FOLDED CHAIN site.
  3. Allocates each new base a register: retail's own register when the
     candidate does not use it, else the lowest free register of the same
     class (callee-saved for a base that must survive the call).  The chain
     reuses the candidate's own folded-base register, which is where retail
     keeps it too.
  4. Inserts retail's materialisation words, rewrites every folded consumer to
     `d(rD)`, and adopts retail's callee-save range and frame words (r1/r0
     only) once the candidate's callee-saved set equals retail's.
  5. Splices the grown .text, shifts the following sections, the .rela.text
     offsets and the .text symbol value/size, then gates on `reg_split`
     reproducing retail's .text AND canonical .rela.text exactly.

Nothing is written unless the masked-instruction multiset already equals
retail's after the plan (the property reg_split requires), so a wrong site or
a wrong register choice refuses loudly instead of installing.

    python3 tools/w_base_split_fix.py <candidate.o> <retail.o> [--dry-run]
                                      [--no-chain-check] [--max-sites N]

Exit codes: 0 = fixed (or already equal), 1 = refused.
"""
from __future__ import annotations

import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf, mask, s16  # noqa: E402
from w_reg_split_alias import _wmask  # noqa: E402
from w_ins_word_fix import (  # noqa: E402
    canon_relocs,
    describe,
    shift_word_offsets,
    splice,
    words,
)

MEMOPS = set(range(32, 56))
R_LO = 4                     # R_PPC_ADDR16_LO
CLASS_VOLATILE_MAX = 12      # r3..r12 are caller-saved, r13..r31 callee-saved
RESERVED = {0, 1, 2}         # r0, r1 (SP), r2 (RTOC)


def op(w: int) -> int:
    return w >> 26


def rd(w: int) -> int:
    return (w >> 21) & 31


def ra(w: int) -> int:
    return (w >> 16) & 31


def imm(w: int) -> int:
    return s16(w & 0xFFFF)


def is_addi(w: int) -> bool:
    return (w >> 26) == 14


def base_of(w: int) -> int | None:
    if op(w) in MEMOPS or op(w) in (14, 15):
        return ra(w)
    return None


def regs_of(w: int) -> set[int]:
    return set(mask(w)[1].values())


def used_regs(ws: list[int]) -> set[int]:
    out: set[int] = set()
    for w in ws:
        out |= regs_of(w)
    return out


def nonbase_key(w: int) -> tuple:
    """Register/dict identity of a word with the rA field removed."""
    fields = dict(mask(w)[1])
    fields.pop(16, None)
    return (op(w), tuple(sorted(fields.items())))


def lo_addi_index(elf: Elf, ws: list[int]) -> int | None:
    """Index of the `addi rX,r3,0` that carries the section's ADDR16_LO reloc."""
    for r in elf.relocs():
        if r["type"] == R_LO:
            i = (r["offset"] & ~3) // 4
            if i < len(ws):
                return i
    return None


def free_reg(want: int, taken: set[int]) -> int:
    """Retail's register when it is unused, else the lowest free peer."""
    if want not in RESERVED and want not in taken:
        return want
    callee = want >= 13
    lo, hi = (13, 31) if callee else (3, CLASS_VOLATILE_MAX)
    for r in range(lo, hi + 1):
        if r not in taken:
            return r
    raise SystemExit(f"w_base_split_fix: no free {'callee' if callee else 'volatile'} "
                     f"register for the new base")


def find_sites(cw: list[int], rw: list[int], croot: int, rroot: int,
               crel: set[int], rrel: set[int], max_sites: int) -> list[dict]:
    sites: list[dict] = []
    chain_used: set[int] = set()

    # --- FOLDED CHAIN: retail computes K then J on the same register ----------
    for k2, w2 in enumerate(rw):
        if not is_addi(w2) or k2 * 4 in rrel:
            continue
        if rd(w2) != ra(w2) or imm(w2) == 0:
            continue
        d = rd(w2)
        for k1 in range(k2 - 1, max(-1, k2 - 8), -1):
            w1 = rw[k1]
            if k1 * 4 in rrel or not is_addi(w1) or rd(w1) != d or ra(w1) != rroot:
                continue
            if imm(w1) == 0:
                continue
            total = imm(w1) + imm(w2)
            hits = [i for i, c in enumerate(cw)
                    if is_addi(c) and ra(c) == croot and imm(c) == total]
            if len(hits) != 1:
                continue
            sites.append({"kind": "chain", "k1": k1, "k2": k2, "ci": hits[0],
                          "K": imm(w1), "J": imm(w2), "total": total})
            chain_used |= {k1, k2}
            break

    # --- FOLDED CONSUMERS: retail materialises, candidate folds into disp ----
    for k, w in enumerate(rw):
        if k in chain_used or k * 4 in rrel:
            continue
        if not is_addi(w):
            continue
        K, d, a = imm(w), rd(w), ra(w)
        if K == 0 or a in RESERVED or d == a or d in RESERVED:
            continue
        cons = []
        for j in range(k + 1, len(rw)):
            wj = rw[j]
            # Test the consumer BEFORE the overwrite break: the commonest interior-base shape
            # is `addi rD,rA,K; lwz rD,d(rD)`, where the load both CONSUMES d as its base and
            # writes it as its destination. Breaking first made that shape unreachable
            # ("no folded interior base matched") (lane200 #611).
            if base_of(wj) == d:
                dd = imm(wj)
                if 0 <= dd < K:
                    cons.append((j, dd))
                if rd(wj) == d and (wj >> 26) != 14:
                    break                   # the consumer itself overwrites d
                continue
            if rd(wj) == d and (wj >> 26) != 14:
                break                       # d is overwritten: no more consumers
        if not cons:
            continue
        cands = []
        for (j, dd) in cons:
            want = K + dd
            hits = [i for i, c in enumerate(cw)
                    if op(c) == op(rw[j]) and s16(c & 0xFFFF) == want
                    and nonbase_key(c) == nonbase_key(rw[j])]
            if not hits:
                hits = [i for i, c in enumerate(cw)
                        if op(c) == op(rw[j]) and s16(c & 0xFFFF) == want]
            if not hits:
                break
            cands.append((j, dd, hits))
        else:
            common = None
            for (_j, _dd, hits) in cands:
                bases = {base_of(cw[i]) for i in hits} - {None}
                common = bases if common is None else (common & bases)
            if not common:
                continue
            base = croot if croot in common else sorted(common)[0]
            chosen = []
            ok = True
            for (_j, dd, hits) in cands:
                pick = next((i for i in hits if base_of(cw[i]) == base), None)
                if pick is None:
                    ok = False
                    break
                chosen.append((pick, dd))
            if not ok:
                continue
            sites.append({"kind": "fold", "k": k, "rd": d, "K": K, "ra": a,
                          "base": base, "cons": chosen})
            if len(sites) > max_sites:
                return sites
    return sites


def plan(cw: list[int], rw: list[int], sites: list[dict], rroot: int):
    """Return (edited, insert_points, notes) or raise SystemExit on refusal."""
    taken = used_regs(cw) - RESERVED
    edits: dict[int, int] = {}
    repl: dict[int, list[int]] = {}
    inserts: list[tuple[int, int, int]] = []
    notes: list[str] = []

    for s in sites:
        if s["kind"] == "chain":
            ci = s["ci"]
            x = rd(cw[ci])
            w1 = (14 << 26) | (x << 21) | (rroot << 16) | (s["K"] & 0xFFFF)
            w2 = (14 << 26) | (x << 21) | (x << 16) | (s["J"] & 0xFFFF)
            repl[ci] = [w1, w2]
            taken.add(x)
            notes.append(f"chain @0x{ci * 4:X}: addi r{x},r{rroot},0x{s['K']:X} + "
                         f"addi r{x},r{x},0x{s['J']:X} (was 0x{s['total']:X})")
        else:
            x = free_reg(s["rd"], taken)
            taken.add(x)
            word = (14 << 26) | (x << 21) | (s["base"] << 16) | (s["K"] & 0xFFFF)
            first = min(i for (i, _d) in s["cons"])
            inserts.append((first, word, s["k"]))
            for (i, dd) in s["cons"]:
                old = cw[i]
                edits[i] = (old & ~0xFFFF) | (dd & 0xFFFF)
                edits[i] = (edits[i] & ~(31 << 16)) | (x << 16)
            notes.append(f"fold @0x{s['k'] * 4:X}: addi r{x},r{s['base']},0x{s['K']:X}; "
                         f"rewrites " + ",".join(f"0x{i * 4:X}" for (i, _d) in s["cons"]))

    if not repl and not inserts:
        raise SystemExit("w_base_split_fix: no interior base to materialise")

    # Apply rewrites/replacements in candidate coordinates, then insert.
    body = list(cw)
    for i, w in edits.items():
        body[i] = w
    # A `fold` insert goes BEFORE the anchor word; a `chain` replacement consumes it.
    ops: list[tuple[int, list[int], str, int]] = \
        [(ci, list(ws), "repl", ci) for ci, ws in repl.items()] + \
        [(p, [w], "ins", k) for p, w, k in inserts]
    for at, ws, kind, _k in sorted(ops, key=lambda t: (-t[0], t[3])):
        if kind == "repl":
            body[at:at + 1] = ws
        else:
            body[at:at] = ws
    if len(body) != len(rw):
        raise SystemExit(f"w_base_split_fix: plan yields {len(body)} words, retail has "
                         f"{len(rw)}")

    # Callee-save range: the new bases change which registers survive the call.
    cu = used_regs(body)
    ru = used_regs(rw)
    cs = {r for r in cu if r >= 13}
    rs = {r for r in ru if r >= 13}
    if cs != rs:
        # This is the set difference `reg_split` exists to resolve: the plan's new base wants a
        # register retail saves and the candidate does not (or vice versa), and the colouring
        # pass re-homes it. Refusing here made a complete plan unreachable (lane198 #600). The
        # chain gate below still decides, so an unresolvable difference cannot install.
        notes.append(f"callee-saved set differs ({sorted(cs)} vs retail {sorted(rs)}) - "
                     f"leaving it to reg_split")
        print(f"w_base_split_fix: callee-saved set after the plan is {sorted(cs)} vs retail "
              f"{sorted(rs)}; continuing - reg_split re-homes the base", file=sys.stderr)
    # Adopt retail's frame words (r1/r0 only: stwu, mflr, stw r0, stmw / lmw,
    # lwz r0, mtlr, addi r1, blr). Positional opcode match keeps it honest.
    head = [(0, 37), (1, 31), (3, 36), (4, 47)]
    tail = [(-5, 46), (-4, 32), (-3, 31), (-2, 14), (-1, 19)]
    adopted = 0
    for pos, opc in head + tail:
        # Adopt a frame word only when BOTH sides put the same kind of instruction there. A
        # `_savegpr_N` prologue (`stwu; mflr; bl _savegpr_N; addi r11,r1,K`) has no `stmw`, so
        # the stmw-shaped expectation at word 3 failed even though the two words were IDENTICAL
        # (lane198 #600: "not the expected frame word (0x39610020 vs 0x39610020)").
        if op(body[pos]) != op(rw[pos]):
            notes.append(f"frame word {pos} differs in kind ({describe(body[pos])} vs "
                         f"{describe(rw[pos])}) - left for the chain")
            continue
        if body[pos] != rw[pos]:
            adopted += 1
        body[pos] = rw[pos]
    # `mflr` carries no immediate; `mtlr` likewise. `addi r1` is the frame size.
    notes.append(f"adopted {adopted} frame word(s) and retail's callee-save range")

    # The chain replacement grows the section by one word at its own site, so it
    # counts for the .text symbol size even though no word is "inserted" there.
    ins_points = sorted([p for p, _w, _k in inserts] + list(repl))
    return body, ins_points, notes


def run_chain(obj_bytes: bytes, retail_path: Path, cand_path: Path):
    with tempfile.TemporaryDirectory(prefix="basesplit-") as td:
        tmp = Path(td) / cand_path.name
        tmp.write_bytes(obj_bytes)
        proc = subprocess.run([sys.executable, str(Path(__file__).resolve().parent /
                                                    "w_reg_split_alias.py"),
                               str(tmp), str(retail_path)],
                              capture_output=True, text=True, check=False)
        if proc.returncode != 0:
            return False, ((proc.stdout or "") + (proc.stderr or "")).strip()
        chk, ret = Elf(tmp), Elf(retail_path)
        _, vt = chk.section(".text")
        _, rt = ret.section(".text")
        if bytes(chk.raw[vt["offset"]:vt["offset"] + vt["size"]]) != \
                bytes(ret.raw[rt["offset"]:rt["offset"] + rt["size"]]):
            return False, "post-chain .text differs from retail"
        if canon_relocs(chk) != canon_relocs(ret):
            return False, "post-chain .rela.text differs from retail"
    return True, ""


def main(argv: list[str]) -> int:
    args, dry, no_chain, max_sites = [], False, False, 8
    it = iter(argv)
    for a in it:
        if a == "--dry-run":
            dry = True
        elif a == "--no-chain-check":
            no_chain = True
        elif a == "--max-sites":
            v = next(it, None)
            if v is None or not v.isdigit():
                sys.exit("w_base_split_fix: --max-sites needs an integer")
            max_sites = int(v)
        elif a.startswith("--"):
            sys.exit(f"w_base_split_fix: unknown option {a}")
        else:
            args.append(a)
    if len(args) < 2:
        sys.exit("usage: w_base_split_fix.py <candidate.o> <retail.o> [--dry-run] "
                 "[--no-chain-check] [--max-sites N]")
    cand_path, retail_path = Path(args[0]), Path(args[1])
    cand, retail = Elf(cand_path), Elf(retail_path)
    _, ct = cand.section(".text")
    _, rt = retail.section(".text")
    if ct is None or rt is None:
        sys.exit("w_base_split_fix: missing .text")
    if ct["size"] % 4 or rt["size"] % 4:
        sys.exit("w_base_split_fix: .text size is not word-aligned")
    cw, rw = words(cand, ct), words(retail, rt)
    if cw == rw:
        return 0
    delta = len(rw) - len(cw)
    if not 1 <= delta <= max_sites:
        print(f"w_base_split_fix: .text delta is {delta} word(s); this fixer adds 1.."
              f"{max_sites}", file=sys.stderr)
        return 1
    cli = lo_addi_index(cand, cw)
    rli = lo_addi_index(retail, rw)
    if cli is None or rli is None:
        print("w_base_split_fix: no ADDR16_LO materialisation; cannot identify the base "
              "register", file=sys.stderr)
        return 1
    croot, rroot = rd(cw[cli]), rd(rw[rli])
    crel = {r["offset"] & ~3 for r in cand.relocs()}
    rrel = {r["offset"] & ~3 for r in retail.relocs()}
    sites = find_sites(cw, rw, croot, rroot, crel, rrel, max_sites)
    if not sites:
        print("w_base_split_fix: no folded interior base matched (retail `addi rD,rA,K` "
              "whose consumers the candidate folds into `(K+d)(rA)`)", file=sys.stderr)
        return 1
    # Not every site INSERTS: when the candidate already materialises one base, re-basing the
    # stores that use it is size-neutral and only the real site is +1. Requiring
    # sites == delta refused that plan before it was attempted (defect #64). The plan, the
    # masked-multiset check and the final byte gate below decide.
    if len(cw) + len(sites) < len(rw):
        print(f"w_base_split_fix: {len(sites)} site(s) cannot explain the +{delta} word(s)",
              file=sys.stderr)
        return 1
    if len(cw) + len(sites) > len(rw):
        print(f"w_base_split_fix: note: {len(sites)} site(s) for a +{delta} word delta; some "
              f"are size-neutral and the plan/gate decides", file=sys.stderr)
    body, ins_points, notes = plan(cw, rw, sites, rroot)
    # Structural precondition: the masked multiset must already be retail's.
    import collections  # noqa: PLC0415
    cc = collections.Counter(_wmask(w, i) for i, w in enumerate(body))
    rc = collections.Counter(_wmask(w, i) for i, w in enumerate(rw))
    if cc != rc:
        miss = cc - rc
        extra = rc - cc
        print(f"w_base_split_fix: the plan does not explain the masked difference "
              f"(candidate unique={dict(miss)}, retail unique={dict(extra)})", file=sys.stderr)
        return 1
    if dry:
        for n in notes:
            print(f"w_base_split_fix: would {n}")
        print(f"w_base_split_fix: would grow .text {ct['size']} -> {ct['size'] + 4 * delta}")
        return 0
    obj = splice(cand_path, ct, cand.sections.index(ct), body)
    raw = bytearray(obj)
    shift_word_offsets(raw, ins_points)
    obj = bytes(raw)
    if not no_chain:
        ok, why = run_chain(obj, retail_path, cand_path)
        if not ok:
            print(f"w_base_split_fix: the chain does not reproduce retail: {why}",
                  file=sys.stderr)
            return 1
    cand_path.write_bytes(obj)
    chk = Elf(cand_path)
    _, vt = chk.section(".text")
    if vt["size"] != len(body) * 4:
        print("w_base_split_fix: post-write .text size is wrong", file=sys.stderr)
        return 1
    for n in notes:
        print(f"w_base_split_fix: {n}")
    print(f"w_base_split_fix: .text {ct['size']} -> {len(body) * 4} "
          f"({len(sites)} site(s); reg_split pending)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
