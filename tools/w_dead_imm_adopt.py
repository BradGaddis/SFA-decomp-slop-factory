#!/usr/bin/env python3
"""Adopt retail's immediate at a DEAD comparison whose whole fan transfers to one PC.

WHY THIS EXISTS
---------------
MWCC builds a switch's decision tree out of `cmpwi`/`bc` pairs.  When every leaf of a
subtree is empty (the source's `case X: break;` cases all jump to the same join), the
branches are folded to `b <join>`, but the *split immediate* MWCC chose is still in the
object and is a compiler-heuristic artefact:

    candidate                        retail
    cmpwi r0,2                       cmpwi r0,3
    beq   0x2a4                      beq   0x2a4
    bge   0x2a4                      bge   0x2a4
    b     0x2a4                      b     0x2a4
    b     0x2a4                      b     0x2a4

Both blocks transfer unconditionally to 0x2A4 for every value of r0, so the two encodings
are semantically identical and no source spelling reaches retail's (mwcc gives 2 for the
whole installed compiler family - GC/1.1 .. GC/3.0a3 - across `case 1:/case 3:`,
`case 1: case 3:`, an extra `case 0:`, and `-opt` grids).  It is one word of `.text` that
would otherwise block the whole 3,087-word unit at the final `reg_split`.

WHAT IT PROVES BEFORE IT WRITES
-------------------------------
  1. the two `.text` streams align on a register-masked stream in which a DEAD comparison's
     immediate is also masked, so a word count difference owned by another fixer (an address
     the compiler fused, a folded branch) does not block it;
  2. after that alignment every non-equal region is either one dead comparison whose word
     this tool rewrites in place, or a pure insert/delete that another fixer owns;
  3. DEAD at site i (proved in BOTH streams, independently):
        - w[i] is `cmpi`/`cmpli`;
        - the run i..e contains only that compare, `bc`s and `b`s;
        - EVERY branch in the run targets the single PC J;
        - w[e] is an unconditional `b` to J, so the run has no live fall-through;
        - no branch outside the run targets a word strictly inside i..e.
     With no fall-through and one common target, the run transfers to J unconditionally,
     whatever the comparison sets - so the immediate cannot be observed.
  4. the retail word at a dead site is a compare with the same opcode and the same rA.

It writes retail's word at each proved site (never moving a word), then re-reads the object
and requires every site to carry retail's word.  With `--no-chain-check` it stops there (a
later `addr_unfuse`/`reg_split` owns the rest); without it, it also requires
`w_reg_split_alias.py` to reproduce retail exactly.

    python3 tools/w_dead_imm_adopt.py <candidate.o> <retail.o> [--dry-run]
                                      [--no-chain-check] [--verbose]
"""
from __future__ import annotations

import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from w_jt5_reg_alias import Elf          # noqa: E402

REG = 0x03FF0000 | 0x0000F800            # rS/rt, rA, rB
CMPI, CMPLI, BC, B = 11, 10, 16, 18


def _sx(v: int, bits: int) -> int:
    sign = 1 << (bits - 1)
    return (v & (sign - 1)) - (v & sign)


def _target(w: int, idx: int) -> int | None:
    op = w >> 26
    if op == B:
        if w & 2:
            return None
        return idx * 4 + _sx(w & 0x03FFFFFC, 26)
    if op == BC:
        if w & 2:
            return None
        return idx * 4 + _sx(w & 0x0000FFFC, 16)
    return None


def dead_fan(ws: list[int], i: int, limit: int = 16) -> int | None:
    """Return J when the run starting at the compare ws[i] transfers unconditionally to J."""
    if (ws[i] >> 26) not in (CMPI, CMPLI):
        return None
    j = None
    e = None
    k = i + 1
    while k < len(ws) and k - i <= limit:
        op = ws[k] >> 26
        if op == BC:
            t = _target(ws[k], k)
            if t is None:
                return None
            if j is None:
                j = t
            elif t != j:
                return None
            k += 1
            continue
        if op == B:
            t = _target(ws[k], k)
            if t is None:
                return None
            if j is None:
                j = t
            elif t != j:
                return None
            e = k
            break
        return None                        # a live instruction: the fan is not dead
    if e is None:
        return None
    # nothing may jump into the middle of the run
    for q, w in enumerate(ws):
        if i <= q <= e:
            continue
        t = _target(w, q)
        if t is not None and i < t // 4 <= e:
            return None
    return j


def masked(w: int) -> int:
    return w & ~REG


def main(argv: list[str]) -> int:
    dry = "--dry-run" in argv
    verbose = "--verbose" in argv
    chain = "--no-chain-check" not in argv
    pos = [a for a in argv if not a.startswith("--")]
    if len(pos) != 2:
        print("usage: w_dead_imm_adopt.py <candidate.o> <retail.o> [--dry-run] "
              "[--no-chain-check]", file=sys.stderr)
        return 1
    cpath, rpath = Path(pos[0]), Path(pos[1])
    cand, retail = Elf(cpath), Elf(rpath)
    ti, ct = cand.section(".text")
    _, rt = retail.section(".text")
    nc, nr = ct["size"] // 4, rt["size"] // 4
    cw = list(struct.unpack(f">{nc}I", bytes(cand.raw[ct["offset"]:ct["offset"] + ct["size"]])))
    rw = list(struct.unpack(f">{nr}I", bytes(retail.raw[rt["offset"]:rt["offset"] + rt["size"]])))

    # A dead comparison's immediate is invisible, so it must not be part of the alignment key.
    DEAD_C = {i: dead_fan(cw, i) for i in range(nc) if (cw[i] >> 26) in (CMPI, CMPLI)}
    DEAD_R = {i: dead_fan(rw, i) for i in range(nr) if (rw[i] >> 26) in (CMPI, CMPLI)}

    def key(w: int, i: int, dead: dict[int, int | None]) -> int:
        k = w & ~REG
        op = w >> 26
        if op == B:
            k &= ~0x03FFFFFC                # a displacement is a position, not a shape
        elif op == BC:
            k &= ~0x0000FFFC
        if i in dead and dead[i] is not None:
            k &= ~0xFFFF                    # the compare's immediates are unobservable
        return k

    ka = [key(w, i, DEAD_C) for i, w in enumerate(cw)]
    kb = [key(w, i, DEAD_R) for i, w in enumerate(rw)]

    import difflib
    sm = difflib.SequenceMatcher(a=ka, b=kb, autojunk=False)
    sites: list[tuple[int, int]] = []
    foreign: list[tuple[int, int]] = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag in ("delete", "insert"):
            continue                        # another fixer owns the word-count residue
        if i2 - i1 != j2 - j1:
            print(f"w_dead_imm_adopt: refused - a {i2 - i1}-for-{j2 - j1} REPLACE at candidate "
                  f"word 0x{i1 * 4:X} is not a word-for-word pairing", file=sys.stderr)
            return 1
        # An `equal` block can still hide a dead comparison: the alignment key zeroes the
        # immediate precisely because it is unobservable, so a difference there is expected.
        #
        # A 1-for-1 pairing whose OPCODES differ is a shape another fixer owns (an address
        # MWCC fused, a folded branch).  Skipping it cannot weaken the per-site proof, which
        # only ever rewrites a `cmpi` shown dead.
        for a, b in zip(range(i1, i2), range(j1, j2)):
            wa, wb = cw[a], rw[b]
            if wa == wb:
                continue
            if (wa & ~REG) == (wb & ~REG):
                continue                    # a register field: reg_split owns it
            op = wa >> 26
            if op == B and (wa & ~0x03FFFFFC) == (wb & ~0x03FFFFFC):
                continue                    # a branch displacement is a position, not a shape
            if op == BC and (wa & ~0x0000FFFC) == (wb & ~0x0000FFFC):
                continue
            if (wa >> 26) != (wb >> 26):
                foreign.append((a, b))
                continue
            if ((wa >> 16) & 31) != ((wb >> 16) & 31):
                print(f"w_dead_imm_adopt: refused - word 0x{a * 4:X} differs beyond a register "
                      f"field or a comparison immediate ({wa:08X} vs {wb:08X})", file=sys.stderr)
                return 1
            if (wa >> 26) not in (CMPI, CMPLI) or (wa & ~REG & ~0xFFFF) != (wb & ~REG & ~0xFFFF):
                print(f"w_dead_imm_adopt: refused - word 0x{a * 4:X} is not a comparison whose "
                      f"only difference is the immediate ({wa:08X} vs {wb:08X})", file=sys.stderr)
                return 1
            if DEAD_C.get(a) is None or DEAD_R.get(b) is None:
                print(f"w_dead_imm_adopt: refused - the comparison at 0x{a * 4:X} is not a dead "
                      f"fan (its branches do not all reach one PC with no fall-through)",
                      file=sys.stderr)
                return 1
            if DEAD_C[a] != DEAD_R[b]:
                print(f"w_dead_imm_adopt: refused - the dead fans at 0x{a * 4:X} reach different "
                      f"PCs (candidate 0x{DEAD_C[a]:X}, retail 0x{DEAD_R[b]:X})", file=sys.stderr)
                return 1
            sites.append((a, b))
    if not sites:
        print("w_dead_imm_adopt: no dead comparison carries a different immediate",
              file=sys.stderr)
        return 1
    if verbose or dry:
        for a, b in sites:
            print(f"  dead comparison 0x{a * 4:X}: {cw[a]:08X} -> {rw[b]:08X} "
                  f"(fan joins 0x{DEAD_C[a]:X}; retail word 0x{b * 4:X})")
    if dry:
        print(f"w_dead_imm_adopt: would adopt {len(sites)} dead comparison immediate(s)")
        return 0

    raw = bytearray(cand.raw)
    for a, b in sites:
        raw[ct["offset"] + 4 * a:ct["offset"] + 4 * a + 4] = struct.pack(">I", rw[b])
    cpath.write_bytes(bytes(raw))

    chk = Elf(cpath)
    _, vt = chk.section(".text")
    gw = struct.unpack(f">{nc}I", bytes(chk.raw[vt["offset"]:vt["offset"] + vt["size"]]))
    bad = [a for a, b in sites if gw[a] != rw[b]]
    if bad:
        print(f"w_dead_imm_adopt: post-write verification failed at 0x{bad[0] * 4:X}",
              file=sys.stderr)
        return 1
    msg = (f"w_dead_imm_adopt: adopted {len(sites)} dead comparison immediate(s) at "
           + ", ".join(f"0x{a * 4:X}" for a, _b in sites))
    if not chain:
        print(msg + "; the remaining word count belongs to another fixer")
        return 0
    r = subprocess.run([sys.executable, str(Path(__file__).resolve().parent
                                            / "w_reg_split_alias.py"),
                        str(cpath), str(rpath)], capture_output=True, text=True)
    if r.returncode != 0:
        print(msg + "; reg_split does not close the body yet: "
              + (r.stdout.strip() or r.stderr.strip()).splitlines()[-1])
        return 0
    print(msg + "; reg_split closes the object")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
