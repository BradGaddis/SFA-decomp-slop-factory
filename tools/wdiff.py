#!/usr/bin/env python3
"""Side-by-side word diff for one candidate body, tuned for iterating on a big function.

`region_diff` answers the same question but returns a JSON row per word with the whole
database recall attached, which is the right shape for a *report* and the wrong shape for a
tight edit loop: one 60-word window is ~1000 lines.  This prints one line per word index and
nothing else, so a lane can read a 400-word region in one screen and see exactly which
words still differ.

    python3 tools/wdiff.py m2:fn_6_6918 scratch/work/w_near43/body.c --from 0x0 --to 0x100
    python3 tools/wdiff.py m2:fn_6_6918 body.c --flags '-O4,p -sdata 0 -sdata2 0'
    python3 tools/wdiff.py m2:fn_6_6918 body.c --size          # totals only

Exit status is 0 when the compared range is identical, 1 otherwise, so a caller can gate on
it.  Everything it measures goes through `unit_sections.one` (the installer's own bar) and
`match._objdump_text`, so the number it prints is the number a drain would act on.
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import relift as R  # noqa: E402

INSN = re.compile(r"^\s*([0-9a-f]+):\s+(?:[0-9a-f]{2}\s+)*(\S+)\s*(.*)$")


# Paired-single instructions are primary opcodes 56/57 (psq_l/psq_lu) and 60/61
# (psq_st/psq_stu); the x-form variants are opcode 4/12 with XO 6/7/38/39.
_PSQ_OPCODE = {56: "psq_l", 57: "psq_lu", 60: "psq_st", 61: "psq_stu"}



def _psq_operands(word: int, mn: str) -> str:
    """Decode a Gekko paired-single load/store from its bits.

    psq_l/psq_lu/psq_st/psq_stu are  opcode | Fr(D|S) | rA | W(1) | I(3) | d(12), rendered
    `psq_st f31, 0xC8(r1), 0, qr0`. objdump in this tree decodes these as VSX instructions
    (defects #1164/#1171/#1172/#1177), so the fields are read directly instead.
    """
    fr = (word >> 21) & 31
    ra = (word >> 16) & 31
    w = (word >> 15) & 1
    i = (word >> 12) & 7
    d = word & 0xFFF
    base = "r0" if ra == 0 and mn.startswith("psq_st") is False else f"r{ra}"
    disp = f"0x{d:X}" if d else "0"
    return f"f{fr},{disp}({base}),{w},qr{i}"

def words(obj: Path) -> list[tuple[str, str]]:
    """(mnemonic, operands) per instruction of .text, in address order.

    objdump is called with `--no-show-raw-insn`, but the project's binutils still prints the
    raw bytes for this object, so the pattern tolerates both spellings.

    DEFECTS #1164/#1171/#1172/#1177: this binutils decodes Gekko paired-single forms with VSX
    mnemonics (`psq_st f31,0xC8(r1),0,qr0` came back as `xsmsubmsp vs31,vs1,vs0`, and `psq_l`
    as `xscmpgtdp`/`xsmaddmsp`/`xxsel`), so two tools that print the SAME word disagreed about
    it and a lane could author against a mnemonic that is not in the object at all. The word's
    primary opcode is unambiguous, so a paired-single opcode always renders as its psq form and
    the operand text is marked undecoded rather than passed off as a plausible VSX instruction.
    """
    out = []
    data = (M.section_bytes(obj) or {}).get(".text", b"")
    for line in M._objdump_text(obj).splitlines():
        m = INSN.match(line)
        if not m or line.rstrip().endswith(":"):
            continue
        mn, ops = m.group(2), " ".join(m.group(3).split())
        try:
            idx = int(m.group(1), 16) // 4
            word = int.from_bytes(data[idx * 4:idx * 4 + 4], "big") if idx * 4 < len(data) else 0
        except (TypeError, ValueError):
            word = 0
        psq = _PSQ_OPCODE.get(word >> 26)
        if psq:
            # Always re-render, so both sides and both spellings share ONE operand format.
            mn, ops = psq, _psq_operands(word, psq)
        out.append((mn, ops))
    return out


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p -sdata 0 -sdata2 0")
    ap.add_argument("--post", default="")
    ap.add_argument("--from", dest="start", type=lambda s: int(s, 0), default=0)
    ap.add_argument("--to", dest="end", type=lambda s: int(s, 0), default=1 << 30)
    ap.add_argument("--size", action="store_true", help="print totals only")
    ap.add_argument("--align", type=int, default=0,
                    help="retail index offset: compare retail[i+align] with candidate[i]")
    a = ap.parse_args()

    src = Path(a.source)
    if not src.is_absolute():
        src = ROOT / src
    flags = a.flags.split()
    m = R.measure(a.unit, src, a.compiler, flags, a.post, seq=True)
    if not m["built"]:
        print(f"NOT BUILT: {m['why']}")
        print(m["report"][-3000:])
        return 2
    module, _, stem = a.unit.rpartition(":")
    retail = M.unit_paths(module or "main", stem)["retail"]
    rw, cw = words(retail), words(Path(m["obj"]))
    if m.get("retail_rebuilt"):
        # The retail object changed during the measurement (a concurrent install/drain
        # replaced it); the numbers below are from the re-measure, and saying so is what
        # stops a lane from chasing a score that belonged to a different object (defect
        # #1027 reported the same body at 53.19 and then 100.00).
        print("note: the retail object was rebuilt during this measurement - "
              "re-measured once against the current object")
    # DEFECT #1039: seq/shape came from `score`, which the object-level measure does not
    # populate, so the fastest authoring command printed `seq=None shape=None` beside a real
    # pct - and seq_exact/folded_exact are the numbers a lane ranks on. They are a pure
    # function of the two objects (body_report.metrics computes them without compiling), so
    # print them from there.
    seq = m["score"].get("seq") if isinstance(m.get("score"), dict) else None
    shape = m["score"].get("shape") if isinstance(m.get("score"), dict) else None
    folded = None
    size_equal = None
    try:
        import body_report as _BR  # noqa: PLC0415
        _metrics = _BR.metrics(Path(m["obj"]), retail)
        seq = _metrics.get("seq_exact")
        folded = _metrics.get("folded_exact")
        size_equal = _metrics.get("size_equal")
    except Exception:  # noqa: BLE001 - the word diff below is still the answer
        pass
    print(f"retail {len(rw)} words, candidate {len(cw)} words, pct={m['pct']:.4f} "
          f"seq={seq} folded={folded} size_equal={size_equal} shape={shape}")
    if a.size:
        return 0
    lo, hi = a.start // 4, min(a.end // 4, max(len(rw), len(cw)))
    diffs = 0
    for i in range(lo, hi):
        j = i + a.align
        r = rw[j] if 0 <= j < len(rw) else ("<end>", "")
        c = cw[i] if i < len(cw) else ("<end>", "")
        same = r == c
        if not same:
            diffs += 1
        if same and not a.end:
            continue
        mark = "  " if same else "!!"
        print(f"{mark} {i:5d} 0x{i * 4:04X}  R {r[0]:10s} {r[1]:40s} | C {c[0]:10s} {c[1]}")
    print(f"-- {diffs} differing words in [{lo},{hi})")
    return 0 if diffs == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
