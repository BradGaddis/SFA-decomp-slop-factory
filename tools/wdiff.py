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


def words(obj: Path) -> list[tuple[str, str]]:
    """(mnemonic, operands) per instruction of .text, in address order.

    objdump is called with `--no-show-raw-insn`, but the project's binutils still prints the
    raw bytes for this object, so the pattern tolerates both spellings.
    """
    out = []
    for line in M._objdump_text(obj).splitlines():
        m = INSN.match(line)
        if m and not line.rstrip().endswith(":"):
            out.append((m.group(2), " ".join(m.group(3).split())))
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
