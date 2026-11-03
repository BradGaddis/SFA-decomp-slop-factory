#!/usr/bin/env python3
"""w_jt5: classify a candidate's residual delta against retail as allocation or structure.

A wave that sees "85% and 40 differing words" cannot tell whether the body is wrong or whether
MWCC simply coloured registers and scheduled differently - and the answer decides whether more
source work is worth anything. This pairs the two `.text` streams word by word and, for every
differing word, asks whether candidate and retail encode the *same instruction* (same opcode and
same immediate/displacement/CR fields) with only the register numbers changed.

Output:
  * differing words, split into
      - same instruction, register fields only  -> allocator / scheduler, DO NOT CHASE
      - same instruction *multiset* in a window  -> pure scheduling reorder
      - anything else                            -> structural: the body is still wrong
  * the induced candidate-register -> retail-register map, and whether it is a consistent
    one-to-one mapping across the whole function (a pure alpha-rename) or varies by position.

    python3 tools/w_jt5_reg_home.py <module>:<unit> <candidate.c> [--flags ...] [--compiler C]
"""
from __future__ import annotations

import argparse
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
from handlers.lanes import prepare_candidate  # noqa: E402

# Opcodes whose operand has no register field, or whose register fields are not data registers
# (branch targets, immediates, CR fields). Their words are compared verbatim.
BRANCH_OPS = {16, 18, 19, 17}


def disasm(obj: Path) -> list[int]:
    p = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text", str(obj)])
    out = []
    for line in p.stdout.splitlines():
        m = re.match(r"\s+[0-9a-f]+:\s+((?:[0-9a-f]{2} ){4})\s*", line)
        if m:
            out.append(int(m.group(1).replace(" ", ""), 16))
    return out


def regs(word: int, idx: int) -> list[int]:
    """Data-register operand positions for the instruction at stream index <idx>."""
    op = word >> 26
    if op in BRANCH_OPS or op == 19:            # b / bc / bclr / bctr: no GPR data fields
        return []
    if op in (20, 21, 23, 24, 25, 26, 27, 28, 29, 30, 31) and op not in (20, 21):
        pass
    if op in (32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
              48, 49, 50, 51, 52, 53, 54, 55):   # D-form
        return [21, 16]
    if op in (14, 15):                            # addi / addis
        return [21, 16]
    if op in (24, 25, 26, 28, 29):                # ori / oris / xori / andi. / andis.
        return [21, 16]
    if op in (20, 21, 23):                        # rlwimi / rlwinm / rlwnm
        return [21, 16]
    if op in (7, 8, 12, 13, 10, 11):              # mulli / subfic / addic / addic. / cmpli / cmpi
        return [21, 16]
    if op in (31, 19):                            # X-form / XL-form
        xo = (word >> 1) & 0x3FF
        if xo in (0, 4, 32, 40, 104, 235, 266, 339, 444, 467, 491, 556, 824, 854, 954, 982,
                  24, 146, 210, 242, 306, 316, 339, 467, 491, 725, 915, 983, 1003, 1014):
            return [21, 16, 11]
        if xo in (28, 60, 124, 284, 316, 412, 476, 536, 792, 918):   # and/or/nor/xor families
            return [21, 16, 11]
        if xo in (19, 55, 87, 119, 151, 183, 215, 247, 279, 311, 343, 375, 439, 470, 535,
                  567, 661, 725, 759):           # index/compare forms taking 2 GPRs
            return [21, 16]
        if xo in (210, 242, 306):                 # mtspr / mfspr style (reg field is SPR)
            return []
        return [21, 16, 11]
    if 4 <= (word >> 26) <= 7:                    # PSQ / paired-single: FPRs only
        return [21, 16, 11]
    return [21, 16, 11]


def mask_regs(word: int, idx: int) -> tuple[int, dict[int, int]]:
    keep = word
    seen = {}
    for pos in regs(word, idx):
        seen[pos] = (word >> pos) & 31
        keep &= ~(31 << pos)
    return keep, seen


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("src")
    ap.add_argument("--flags", default="-O4,p -opt noloop")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--post", default="")
    ap.add_argument("--show", type=int, default=12)
    a = ap.parse_args(argv)
    module, _, unit = a.unit.partition(":")
    if not unit:
        module, unit = "main", module
    res = prepare_candidate(a.unit, a.src, a.compiler,
                            a.flags.split() if a.flags else None, a.post)
    if not res.get("built"):
        print("BUILD FAIL\n" + (res.get("error") or "")[:800], file=sys.stderr)
        return 2
    retail = disasm(M.unit_paths(module, unit)["retail"])
    cand = disasm(Path(res["obj"]))
    score = res.get("score") or {}
    print(f"# {module}:{unit} pct={score.get('pct')} words={len(cand)}/{len(retail)}")
    n = max(len(cand), len(retail))
    alloc, struct, sched = [], [], []
    mapping: dict[int, Counter] = defaultdict(Counter)
    for i in range(n):
        cw = cand[i] if i < len(cand) else None
        rw = retail[i] if i < len(retail) else None
        if cw == rw:
            continue
        if cw is None or rw is None:
            struct.append(i)
            continue
        if (cw >> 26) != (rw >> 26):
            struct.append(i)
            continue
        ck, cseen = mask_regs(cw, i)
        rk, rseen = mask_regs(rw, i)
        if ck != rk or cseen.keys() != rseen.keys():
            struct.append(i)
            continue
        for pos, cv in cseen.items():
            mapping[cv][rseen[pos]] += 1
        # a word that only differs in register numbers is an allocator artefact
        alloc.append(i)
    # Scheduling: a run of differing words whose instruction multiset equals retail's run.
    # Expressed only as a hint: the caller uses it to know a reorder is at play.
    txt = []
    for i in range(n):
        cw = cand[i] if i < len(cand) else None
        rw = retail[i] if i < len(retail) else None
        if cw is None or rw is None:
            continue
        ck = mask_regs(cw, i)[0]
        rk = mask_regs(rw, i)[0]
        txt.append((i, ck, rk))
    print(f"# differing words: {len(alloc) + len(struct)} of {n}")
    print(f"#   same instruction, register-only: {len(alloc)}")
    print(f"#   structural at that index (opcode/field differs): {len(struct)}")
    # Distinguish a *reorder* from a wrong body: the longest common subsequence of the two
    # streams with register fields masked. LCS == n with unequal streams means every
    # instruction retail has is present in the candidate and only their order differs.
    cm = [mask_regs(w, i)[0] for i, w in enumerate(cand)]
    rm = [mask_regs(w, i)[0] for i, w in enumerate(retail)]
    m, k = len(cm), len(rm)
    prev = [0] * (k + 1)
    for i in range(m):
        cur = [0] * (k + 1)
        ci = cm[i]
        for j in range(k):
            cur[j + 1] = prev[j] + 1 if ci == rm[j] else max(prev[j + 1], cur[j])
        prev = cur
    lcs = prev[k]
    print(f"#   opcode-with-registers-masked LCS: {lcs}/{n} "
          f"({'pure reorder' if lcs == n and cm != rm else 'body still differs'})")
    if struct:
        print("#   first structural:", ", ".join(f"0x{i:X}" for i in struct[:a.show]))
    if alloc:
        print("#   register-only:", ", ".join(str(i) for i in alloc[:a.show]),
              "..." if len(alloc) > a.show else "")
        bad = {c: m for c, m in mapping.items() if len(m) > 1}
        print(f"#   candidate->retail register map ({len(mapping)} registers):")
        for c in sorted(mapping):
            arrow = mapping[c]
            print(f"#     r{c:<2} -> " + ", ".join(f"r{k}({v})" for k, v in arrow.most_common()))
        if bad:
            print(f"#   NOT a single bijection: {sorted(bad)}")
        else:
            print("#   map is consistent (a pure alpha-rename over the differing words)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
