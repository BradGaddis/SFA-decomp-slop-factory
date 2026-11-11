#!/usr/bin/env python3
"""Turn the words that differ into fixer-class proposals.

WHY THIS EXISTS
---------------
Every late close in this project needed a NEW fixer - `mul2`, `sched_swap`,
`zero_copy --any-zero`, three `del_word` extensions - and each was hand-derived by a lane
that first had to notice the pattern in a word diff, then write the tool. That is the same
analysis done four times with different nouns.

This tool does the noticing. For every differing word it computes the minimal
transformation and names the class the project already has a fixer for, or prints
"new class" with the exact transformation, which is the spec a toolsmith needs.

    python3 tools/word_repair_propose.py <unit> --src body.c [--compiler GC/1.3]
    python3 tools/word_repair_propose.py --cand x.o --retail y.o
"""
from __future__ import annotations

import argparse
import collections
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

try:
    import wall_atlas as W  # noqa: E402
except Exception:  # noqa: BLE001
    W = None

REG = re.compile(r"\b(?:r|f|cr)\d+\b")


def _words(obj: Path) -> list[int]:
    data = (M.section_bytes(obj) or {}).get(".text", b"")
    n = len(data) // 4
    return [int.from_bytes(data[i * 4:i * 4 + 4], "big") for i in range(n)]


def _dis(w: int) -> tuple[str, str]:
    if W is None:
        return (f"0x{w:08X}", "")
    return W.dis(w.to_bytes(4, "big"))


def _fold(s: str) -> str:
    return REG.sub("#", s)


def _li_zero(w: int) -> int | None:
    return ((w >> 21) & 31) if (w >> 26) == 14 and ((w >> 16) & 31) == 0 and not (w & 0xFFFF) else None


def _is_mr(w: int) -> tuple[int, int] | None:
    if (w >> 26) != 31 or (w & 1) or ((w & 0x7FE) != 0x378):
        return None
    rd, rs = (w >> 16) & 31, (w >> 21) & 31
    return (rd, rs) if ((w >> 11) & 31) == rs else None


def _is_addi0(w: int) -> tuple[int, int] | None:
    if (w >> 26) != 14 or (w & 0xFFFF):
        return None
    rd, ra = (w >> 21) & 31, (w >> 16) & 31
    return (rd, ra) if ra else None


def _is_rlwinm1(w: int) -> int | None:
    """rlwinm rD,rS,1,0,30 (value = rS<<1)."""
    if (w >> 26) != 21 or (w & 1):
        return None
    if ((w >> 11) & 31) != 1 or ((w >> 6) & 31) != 0 or ((w >> 1) & 31) != 30:
        return None
    return (w >> 21) & 31


def _is_add_same(w: int) -> int | None:
    """add rD,rS,rS."""
    if (w >> 26) != 31 or (w & 1) or ((w & 0x7FE) != 266 << 1):
        return None
    rd, ra, rb = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
    return rd if ra == rb and ra else None


def _const_load(w: int) -> tuple[int, int] | None:
    """`li rD,K` / `lis rD,K`: (rD, sign-extended constant), else None."""
    op = w >> 26
    rd, ra = (w >> 21) & 31, (w >> 16) & 31
    if ra != 0 or rd == 0:
        return None
    if op == 14:
        v = w & 0xFFFF
        return rd, (v - 0x10000 if v & 0x8000 else v)
    if op == 15:
        v = w & 0xFFFF
        v = v - 0x10000 if v & 0x8000 else v
        return rd, v << 16
    return None


def _dup_const(cw: list[int], k: int) -> int | None:
    """Register already holding the constant loaded at cw[k], if any (before k)."""
    c = _const_load(cw[k])
    if c is None:
        return None
    rd, K = c
    for j in range(k - 1, -1, -1):
        c2 = _const_load(cw[j])
        if c2 is not None and c2[1] == K and c2[0] != rd:
            return c2[0]
    return None


def _classify(i: int, cw: list[int], rw: list[int], ci: int | None = None,
              ri: int | None = None, only: str | None = None) -> dict:
    """Classify the difference at word `i`.

    `only='cand'` / `only='retail'` marks a ONE-SIDED row: the other side is absent, not
    "whatever word happens to sit at that index". Filling it in fabricated a pairing of two
    words one position apart and read as a real repair site (lane184 #550).
    """
    ci = i if ci is None else ci
    ri = i if ri is None else ri
    if only == "cand":
        ci, ri = i, len(rw)
    elif only == "retail":
        ci, ri = len(cw), i
    c = cw[ci] if ci < len(cw) else None
    r = rw[ri] if ri < len(rw) else None
    cm, co = _dis(c) if c is not None else ("", "")
    rm, ro = _dis(r) if r is not None else ("", "")
    row = {"off": hex(i * 4), "retail": f"{rm} {ro}".strip(),
           "cand": f"{cm} {co}".strip()}

    if c is None:
        return {**row, "class": "del_word", "fixer": "del_word",
                "why": "retail-only word: the candidate is one instruction short here"}
    if r is None:
        return {**row, "class": "del_word", "fixer": "del_word",
                "why": "candidate-only word: delete it if text+relocs then match"}

    if cm == rm and _fold(co) == _fold(ro):
        return {**row, "class": "register-home", "fixer": "reg_split",
                "why": "same mnemonic and operands; only register names differ"}

    # adjacent transposition -> sched_swap
    if (ci + 1 < len(cw) and ri + 1 < len(rw)
            and cw[ci] == rw[ri + 1] and cw[ci + 1] == rw[ri]):
        return {**row, "class": "schedule-swap", "fixer": "sched_swap",
                "why": "two adjacent words are transposed"}

    if _is_mr(r) and _li_zero(c) == _is_mr(r)[0]:
        return {**row, "class": "li-zero-vs-mr", "fixer": "zero_copy",
                "why": "retail copies a proven-zero register; the candidate materialises 0"}
    a0, m = _is_addi0(c), _is_mr(r)
    if a0 and m and a0[1] == 0 and m[0] == a0[0]:
        return {**row, "class": "mr-vs-addi0", "fixer": "mr_addi",
                "why": "retail uses addi rD,rS,0 where the candidate uses mr"}
    m2, a1 = _is_mr(c), _is_addi0(r)
    if m2 and a1 and a1[1] == 0 and m2[0] == a1[0]:
        return {**row, "class": "mr-vs-addi0", "fixer": "mr_addi",
                "why": "the candidate uses addi rD,rS,0 where retail uses mr"}
    if _is_add_same(c) is not None and _is_rlwinm1(r) is not None:
        return {**row, "class": "mul2-vs-rlwinm", "fixer": "mul2",
                "why": "add rD,rS,rS and rlwinm rD,rS,1,0,30 are the same value"}
    if _is_rlwinm1(c) is not None and _is_add_same(r) is not None:
        return {**row, "class": "mul2-vs-rlwinm", "fixer": "mul2",
                "why": "rlwinm rD,rS,1,0,30 and add rD,rS,rS are the same value"}

    # folded base: candidate `lwz rD,K(rY)` where retail has `addi rX,rY,K; lwz rD,0(rX)`
    if rm == "addi" and ri + 1 < len(rw):
        nm, no = _dis(rw[ri + 1])
        nm2, no2 = _dis(cw[ci])
        if nm == nm2 and no2.endswith("(r%d)" % ((r >> 16) & 31)) and no.endswith("(0)"):
            return {**row, "class": "folded-base", "fixer": "lwz_addr",
                    "why": "retail materialises the base with addi then loads 0(base)"}

    if cm == rm and co != ro:
        return {**row, "class": "operand", "fixer": None,
                "why": "same mnemonic, different operand: source-level offset/type/signedness"}
    if cm != rm:
        return {**row, "class": "new-class", "fixer": None,
                "why": f"transformation not covered by an existing fixer: "
                       f"{cm} {co} -> {rm} {ro}"}
    return {**row, "class": "other", "fixer": None, "why": "unclassified"}


def propose(unit: str | None = None, src: str | None = None, compiler: str | None = None,
            flags: list[str] | None = None, post: str | None = None,
            cand: str | None = None, retail: str | None = None, limit: int = 60,
            diagnose: int = 0) -> dict:
    if cand and retail:
        cpath, rpath = Path(cand), Path(retail)
    else:
        if not unit or not src:
            raise ValueError("need unit+src, or --cand + --retail")
        import handlers.lanes as L  # noqa: PLC0415
        out = L.prepare_candidate(unit, src, compiler, flags, post or "")
        if not out.get("built"):
            return {"built": False, "error": (out.get("error") or "")[-600:]}
        cpath, rpath = Path(out["obj"]), Path(out["retail"])
    cw, rw = _words(cpath), _words(rpath)
    # ALIGN first. A positional compare calls every word after a relocated block a
    # "new class" (1848 of them on m8:13240); sequence alignment pairs the words that
    # actually correspond, which is what a lane does by eye.
    import difflib  # noqa: PLC0415
    # Align on the FOLDED stream (register names normalised): a colour difference must not
    # break the alignment, or every register home reads as an insert/delete pair.
    ce = [f"{_dis(w)[0]} {_fold(_dis(w)[1])}" for w in cw]
    re_ = [f"{_dis(w)[0]} {_fold(_dis(w)[1])}" for w in rw]
    sm = difflib.SequenceMatcher(None, ce, re_, autojunk=False)
    bad: list[dict] = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        paired = min(i2 - i1, j2 - j1)
        for k in range(paired):
            row = _classify(i1 + k, cw, rw, i1 + k, j1 + k)
            if row.get("class") != "register-home":
                bad.append(row)
        for k in range(i1 + paired, i2):
            # ONE-SIDED: do not fill the missing side from rw[j2], which is the word at the
            # END of the retail block - that fabricated a pairing ("retail li r3,0 vs
            # candidate mtctr r0") whose two words are one position apart and sent a lane
            # hunting the wrong site (lane184 #550).
            row = _classify(k, cw, rw, only="cand")
            dup = _dup_const(cw, k)
            if dup is not None:
                row["class"] = "dup-const"
                row["fixer"] = "del_dup_const"
                row["why"] = (f"candidate-only constant load; the same constant is already "
                              f"live in r{dup}")
            else:
                row["class"] = "del_word"
                row["fixer"] = "del_word"
                row["cascade"] = True
                row["why"] = ("candidate-only word inside a relocated block: a cascade "
                              "artefact unless the residual really deletes a word")
            bad.append(row)
        for k in range(j1 + paired, j2):
            row = _classify(i2, cw, rw, only="retail")
            row["class"] = "del_word"
            row["fixer"] = "del_word"
            row["cascade"] = True
            row["why"] = ("retail-only word inside a relocated block: a cascade artefact "
                          "unless the residual really inserts a word")
            bad.append(row)
    # One offset can be classified more than once (a one-sided block and a paired row can name
    # the same word), and three identical `del_word` rows for one offset read as three separate
    # repair sites (lane194 #593). Collapse on (off, class), keeping the first.
    _seen: set[tuple[str, str]] = set()
    _uniq: list[dict] = []
    for _r in bad:
        _k = (str(_r.get("off")), str(_r.get("class")))
        if _k in _seen:
            continue
        _seen.add(_k)
        _uniq.append(_r)
    _dupes = len(bad) - len(_uniq)
    bad = _uniq
    counts = collections.Counter(r["class"] for r in bad)
    # Split the fixer census. `del_word: 449` on a rotated body looked like 449 deletable
    # words; they were unpaired leftovers of sequence alignment, and the actual close was
    # reg_split. A fixer is "direct" only when the class names it; a cascade row is a
    # consequence of a relocated block and must not read as a repair budget.
    fixable = collections.Counter(r["fixer"] for r in bad
                                  if r.get("fixer") and not r.get("cascade"))
    cascade = collections.Counter(r["fixer"] for r in bad
                                  if r.get("fixer") and r.get("cascade"))
    if diagnose > 0 and unit:
        # The same per-word DB recalls probe_body can attach: wall-atlas note, phantom
        # arguments, saved-register pops, past attempts, findings, live claims.
        try:
            import handlers.prototyping as PT  # noqa: PAC0415
            import paths as _paths  # noqa: PLC0415
            res = _paths.resolve_unit(unit)
            for row in bad[:diagnose]:
                row["guesses"] = PT._diagnose(res["module"], res["unit"],
                                              row.get("class") or "", int(row["off"], 16),
                                              row.get("retail") or "",
                                              row.get("cand") or "", limit=2)
        except Exception:  # noqa: BLE001 - diagnostics must never break the proposal
            pass
    return {"built": True, "unit": unit, "size": {"cand": len(cw), "retail": len(rw)},
            "diff_words": len(bad), **({"duplicates_collapsed": _dupes} if _dupes else {}),
            "classes": dict(counts), "fixers": dict(fixable),
            "fixers_cascade": dict(cascade),
            "note": ("fixers are direct repairs (the class names the fixer); "
                     "fixers_cascade counts words unpaired by a relocated block - an "
                     "alignment artefact unless the residual truly inserts/deletes"),
            "proposals": bad[:limit]}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit", nargs="?")
    ap.add_argument("--src")
    ap.add_argument("--compiler")
    ap.add_argument("--flags", default="")
    ap.add_argument("--post", default="")
    ap.add_argument("--cand")
    ap.add_argument("--retail")
    ap.add_argument("--limit", type=int, default=60)
    ap.add_argument("--diagnose", type=int, default=0)
    a = ap.parse_args(argv)
    r = propose(a.unit, a.src, a.compiler, a.flags.split() if a.flags else None,
                a.post, a.cand, a.retail, a.limit, a.diagnose)
    print(json.dumps(r, indent=1))
    return 0 if r.get("built") else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
