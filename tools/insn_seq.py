#!/usr/bin/env python3
"""Address-insensitive instruction comparison: name a near miss instead of scoring it 0.

WHY
---
`match.score`'s percentage is *position-matched words*: candidate word k against retail word
k.  One inserted instruction therefore makes a 16-instruction body score 0/16 and its
identical twin score 0/16 too, and a body whose only defect is that two independent loads
were scheduled the other way round looks exactly like a body that does not compile.  Every
wave since `w_small3` recorded "hidden near misses" for that reason.

This tool aligns the two instruction streams (LCS / difflib on normalised tokens) and reports

    pos_pct     position-matched words - the installer's number, unchanged
    seq_ratio   2*LCS/(n+m) over tokens with registers folded
    shape_ratio 2*LCS/(n+m) over mnemonics only (operand-blind order)
    bag_ratio   multiset overlap / max(n,m) (order-blind content)
    residual    one line naming what is actually left: an insertion, a deletion, a swap, a
                register-allocation-only difference, or a substitution

It is a *diagnostic*.  It never decides anything: the install bar stays the four facts
(`unit_sections`), which this tool does not touch.  `unit_sections --seq` prints one line from
here and keeps its exit code.

    python3 tools/insn_seq.py --unit mbg0:fn_19_8580 --source scratch/work/w_hand_mbg/w8580.c
    python3 tools/insn_seq.py --unit mbg0:fn_19_98A0 --source <body> --json
    python3 tools/insn_seq.py --candidate build/scratch/x.o --retail build/GF7E01/mbg0/obj/fn_19_8580.o

The retail object path is `build/GF7E01/<module>/obj/<unit>.o` for every module: `match.
unit_paths` is the only place that knows the layout (`build/GF7E01/obj/` is main's).
"""
from __future__ import annotations

import argparse
import difflib
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

OBJDUMP = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objdump"

_REG = re.compile(r"^(?:r\d+|f\d+|cr\d*|gqr\d+|sr\d+)$")
_MEM = re.compile(r"^(?P<disp>-?(?:0x[0-9a-fA-F]+|\d+))\((?P<base>r\d+)\)$")
_BRANCH = re.compile(r"^(?:0x)?[0-9a-fA-F]+\s*(?:<[^>]*>)?$")


def instructions(obj: Path) -> list[dict]:
    """(`.text` instructions in order) with the raw and normalised token of each."""
    out = subprocess.run([str(OBJDUMP), "-d", "--section=.text", str(obj)],
                         capture_output=True, text=True).stdout
    rows: list[dict] = []
    for line in out.splitlines():
        if not re.match(r"^\s*[0-9a-fA-F]+:\t", line):
            continue
        addr, rest = line.split("\t", 1)
        text = rest.split("\t")[-1].strip()
        if not text:
            continue
        mnemonic, _, operands = text.partition(" ")
        rows.append({"addr": int(addr.strip().rstrip(":"), 16),
                     "text": text, "mnemonic": mnemonic,
                     "norm": _norm(mnemonic, operands)})
    return rows


def _norm(mnemonic: str, operands: str) -> str:
    """Token with register *names* folded, values kept.

    Register allocation is a residual class of its own (`w_finish` measured 23 units stuck on
    it), and it is invisible to a byte comparison while being invisible-to-useless in an
    alignment: folding `r4`/`r6` to `R` is what makes "same instructions, different
    allocation" a distinct, nameable answer instead of 40 substitutions.  Displacements and
    immediates keep their value, so a swapped `lfs 0x1c` / `lfs 0x0` is still visible.
    """
    if not operands.strip():
        return mnemonic
    parts: list[str] = []
    for operand in operands.split(","):
        operand = operand.strip()
        if _REG.match(operand):
            parts.append("F" if operand[0] == "f" else
                         "CR" if operand.startswith("cr") else "R")
            continue
        mem = _MEM.match(operand)
        if mem:
            disp = int(mem.group("disp"), 0)
            parts.append(f"{disp}(R)")
            continue
        if _BRANCH.match(operand):
            parts.append("T")
            continue
        parts.append(operand)
    return f"{mnemonic} {','.join(parts)}"


def _lcs(a: list[str], b: list[str]) -> int:
    sm = difflib.SequenceMatcher(a=a, b=b, autojunk=False)
    return sum(block.size for block in sm.get_matching_blocks())


def _bag(a: list[str], b: list[str]) -> int:
    from collections import Counter
    ca, cb = Counter(a), Counter(b)
    return sum((ca & cb).values())


def _split_raw(text: str) -> tuple[str, str]:
    mnemonic, _, operands = text.partition(" ")
    return mnemonic, _norm(mnemonic, operands)


def analyse(c_raw: list[str], r_raw: list[str], limit: int = 6) -> dict:
    """Metrics and a named residual from two instruction-text streams.

    Pure, so a reproducer can pin the classification without compiling anything.
    """
    parsed_c = [_split_raw(t) for t in c_raw]
    parsed_r = [_split_raw(t) for t in r_raw]
    c_mne = [p[0] for p in parsed_c]
    r_mne = [p[0] for p in parsed_r]
    c_norm = [p[1] for p in parsed_c]
    r_norm = [p[1] for p in parsed_r]
    n, m = len(c_norm), len(r_norm)
    lcs = _lcs(c_norm, r_norm)
    seq = 2.0 * lcs / (n + m) if n + m else 1.0
    shape_lcs = _lcs(c_mne, r_mne)
    shape = 2.0 * shape_lcs / (n + m) if n + m else 1.0
    bag = _bag(c_norm, r_norm)
    bag_ratio = bag / max(n, m) if max(n, m) else 1.0
    mnemonic_bag = _bag(c_mne, r_mne) / max(n, m) if max(n, m) else 1.0
    unswapped, swaps = _unswap(c_norm, r_norm)
    ops = _ops(unswapped, r_norm, c_raw, r_raw, limit, swaps)
    register_only = (n == m and c_norm == r_norm and c_raw != r_raw)
    if n == 0 and m == 0:
        residual = "no .text instructions in either object (a data-only unit)"
    elif n == m and c_raw == r_raw:
        residual = "exact: identical instruction stream"
    elif register_only:
        residual = (f"register allocation only: the {n} instructions are the retail sequence "
                    f"with registers renamed")
    elif not ops:
        residual = "identical normalised streams"
    else:
        residual = "; ".join(op["describe"] for op in ops)
    return {
        "retail_instructions": m,
        "candidate_instructions": n,
        "seq_ratio": round(100.0 * seq, 2),
        "shape_ratio": round(100.0 * shape, 2),
        "bag_ratio": round(100.0 * bag_ratio, 2),
        "mnemonic_bag_ratio": round(100.0 * mnemonic_bag, 2),
        "lcs": lcs,
        "register_only": register_only,
        "ops": ops,
        "residual": residual,
    }


def compare(candidate: Path, retail: Path, limit: int = 6) -> dict:
    """Sequence metrics plus a named residual.  Diagnostic only - see the module docstring."""
    ci = instructions(candidate)
    ri = instructions(retail)
    out = analyse([i["text"] for i in ci], [i["text"] for i in ri], limit)
    out.update({"candidate": str(candidate), "retail": str(retail)})
    return out


def _unswap(c_norm: list[str], r_norm: list[str]) -> tuple[list[str], list[tuple[int, int]]]:
    """Undo adjacent transpositions, returning the corrected stream and the swap positions.

    difflib aligns a swapped pair as "one token inserted + a later one deleted" (neither
    token is in place any more), which reads as two different defects.  A greedy adjacent
    transposition pass recovers the swap itself, so the residual line can say "these two
    independent instructions were scheduled the other way round" - the exact residual the
    `w_hand_mbg` wave found in `fn_19_8580`.
    """
    stream = list(c_norm)
    swaps: list[tuple[int, int]] = []
    i = 0
    while i + 1 < len(stream) and i + 1 < len(r_norm):
        # Context matters: without it, any two equal tokens that happen to be neighbours
        # (two `stw`/`bl` pairs) read as a "swap" when the real defect is an insertion that
        # shifted the stream.  A genuine scheduling swap keeps its neighbours in place and
        # its two tokens are unique in the neighbourhood; a dense run of `li R,1` / `li R,11`
        # is ambiguous and must not be reported as a swap lattice.
        left_ok = i == 0 or stream[i - 1] == r_norm[i - 1]
        right_ok = i + 2 >= len(stream) or i + 2 >= len(r_norm) or \
            stream[i + 2] == r_norm[i + 2]
        window = r_norm[max(0, i - 2):i + 4]
        unique = window.count(r_norm[i]) == 1 and window.count(r_norm[i + 1]) == 1
        if (left_ok and right_ok and unique and stream[i] != r_norm[i]
                and stream[i] == r_norm[i + 1] and stream[i + 1] == r_norm[i]):
            stream[i], stream[i + 1] = stream[i + 1], stream[i]
            swaps.append((i, i + 1))
            i += 2
        else:
            i += 1
    return stream, swaps


def _ops(c_norm: list[str], r_norm: list[str], c_raw: list[str],
         r_raw: list[str], limit: int, swaps: list[tuple[int, int]] | None = None) -> list[dict]:
    """Classify each alignment *hunk*.  `a` is the candidate, `b` is retail.

    Adjacent non-equal opcodes are merged into one hunk so that a block whose two sides are
    the same multiset is reported as a reorder (a swap when it is two instructions) instead of
    "one missing and one extra".
    """
    out: list[dict] = []
    for i, j in (swaps or []):
        out.append({"kind": "swap", "count": 2, "candidate_index": i, "retail_index": j,
                    "retail": r_raw[j:j + 2], "candidate": c_raw[i:i + 2],
                    "describe": f"swap of 2 independent instruction(s) at retail[{j}]: "
                                f"{_short(r_raw[j:j + 2])} <-> {_short(c_raw[i:i + 2])}"})
    sm = difflib.SequenceMatcher(a=c_norm, b=r_norm, autojunk=False)
    hunks: list[dict] = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            hunks.append({"equal": True})
            continue
        if (hunks and not hunks[-1].get("equal") and hunks[-1]["i2"] == i1
                and hunks[-1]["j2"] == j1):
            hunks[-1]["i2"], hunks[-1]["j2"] = i2, j2
        else:
            hunks.append({"equal": False, "i1": i1, "i2": i2, "j1": j1, "j2": j2})
    for hunk in hunks:
        if hunk.get("equal"):
            continue
        i1, i2, j1, j2 = hunk["i1"], hunk["i2"], hunk["j1"], hunk["j2"]
        if i1 == i2 and j1 == j2:
            continue
        ct, rt = c_norm[i1:i2], r_norm[j1:j2]
        raw_c, raw_r = c_raw[i1:i2], r_raw[j1:j2]
        op = {"candidate_index": i1, "retail_index": j1,
              "retail": raw_r[:3], "candidate": raw_c[:3]}
        if sorted(ct) == sorted(rt) and ct != rt:
            kind = "swap" if len(rt) == 2 else "reorder"
            op.update(kind=kind, count=len(rt),
                      describe=f"{kind} of {len(rt)} independent instruction(s) at "
                               f"retail[{j1}]: {_short(raw_r)} <-> {_short(raw_c)}")
        elif not rt:
            # candidate-only: the candidate emits instructions retail does not have
            op.update(kind="insert", count=i2 - i1,
                      describe=f"candidate inserts {i2 - i1} instruction(s) "
                               f"{_short(raw_c)} at candidate[{i1}]")
        elif not ct:
            # retail-only: the candidate omits instructions retail has
            op.update(kind="delete", count=j2 - j1,
                      describe=f"candidate omits {j2 - j1} instruction(s) "
                               f"{_short(raw_r)} that retail has at retail[{j1}]")
        else:
            op.update(kind="substitute", count=max(len(rt), len(ct)),
                      describe=f"substitute {len(rt)}->{len(ct)} instruction(s) at "
                               f"retail[{j1}]: {_short(raw_r)} -> {_short(raw_c)}")
        out.append(op)
        if len(out) >= limit:
            break
    return out


def _short(rows: list[str]) -> str:
    text = " | ".join(rows[:2])
    return f"`{text}`" if text else "`-`"


def report(unit: str, candidate: Path, retail: Path, pct: float | None = None,
           limit: int = 6) -> dict:
    """`compare` plus the installer's positional number, so one call answers both."""
    out = compare(candidate, retail, limit)
    out["unit"] = unit
    # `seq_ratio` folds register names. A body at seq 100 can still have different .text
    # bytes (f1 vs f31, r4 vs r30); `register_only:false` reads as the opposite. Say which
    # equality this is.
    try:
        cw = M.section_bytes(candidate).get(".text", b"")
        rw = M.section_bytes(retail).get(".text", b"")
        out["raw_identical"] = cw == rw
        if cw != rw and (out.get("seq_ratio") or 0) >= 99.999:
            out["folded_identical"] = True
            out["note"] = ("seq_ratio folds register names: the raw .text differs (see "
                           "unit_sections / insn_diff for the words)")
    except Exception:  # noqa: BLE001
        pass
    if pct is not None:
        out["pos_pct"] = round(pct, 2)
    words = len(M.section_bytes(retail).get(".text", b"")) // 4
    cand_words = len(M.section_bytes(candidate).get(".text", b"")) // 4
    out["metric_note"] = ("seq_ratio here is the LCS-based aligned ratio, a DIFFERENT metric "
                          "from body_report.seq_exact; compare deltas within one tool, grade "
                          "with body_report/unit_sections")
    out["retail_words"] = words
    out["candidate_words"] = cand_words
    if pct is not None:
        matched = int(round(pct * words / 100.0)) if words else 0
        out["pos_words"] = f"{matched}/{words}"
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", help="module:unit; the retail object comes from match.unit_paths")
    ap.add_argument("--source", help="a C body to compile first (with the unit's recipe)")
    ap.add_argument("--candidate", help="an already-built candidate object")
    ap.add_argument("--retail", help="retail object (defaults to the unit's split object)")
    ap.add_argument("--compiler")
    ap.add_argument("--flags", default="",
                    help="flag list as one string; `-O4,p` keeps its comma "
                         "(tools/unit_sections.parse_flags owns the rule)")
    ap.add_argument("--post", default="")
    ap.add_argument("--limit", type=int, default=6)
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)

    retail = Path(a.retail) if a.retail else None
    if a.unit:
        module, _, stem = a.unit.rpartition(":")
        if not stem:
            module, stem = "main", a.unit
        retail = retail or M.unit_paths(module, stem)["retail"]
    if retail is None:
        raise SystemExit("need --retail or --unit")
    candidate = Path(a.candidate) if a.candidate else None
    pct = None
    if a.source:
        if not a.unit:
            raise SystemExit("--source needs --unit: the install recipe is per unit")
        from handlers.lanes import prepare_candidate  # noqa: PLC0415
        from unit_sections import parse_flags  # noqa: PLC0415 - one flag parser
        out = prepare_candidate(a.unit, a.source, a.compiler,
                                parse_flags(a.flags) or None, a.post)
        if not out.get("built"):
            print((out.get("error") or "candidate did not compile")[-1000:], file=sys.stderr)
            return 1
        candidate = Path(out["obj"])
        pct = (out.get("score") or {}).get("pct")
    if candidate is None:
        raise SystemExit("need --source or --candidate")
    result = report(a.unit or candidate.name, candidate, retail, pct, a.limit)
    if a.json:
        print(json.dumps(result, indent=1))
    else:
        pos = (f"pos {result['pos_words']} ({result['pos_pct']:.2f}%)"
               if "pos_pct" in result else f"words {result['candidate_words']}/"
                                           f"{result['retail_words']}")
        print(f"{result['unit']}: {pos}  seq {result['seq_ratio']:.2f}%  "
              f"shape {result['shape_ratio']:.2f}%  bag {result['bag_ratio']:.2f}%  "
              f"mnem-bag {result['mnemonic_bag_ratio']:.2f}%  "
              f"({result['candidate_instructions']} vs {result['retail_instructions']} insn)")
        print(f"  residual: {result['residual']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
