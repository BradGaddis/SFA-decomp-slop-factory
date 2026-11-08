#!/usr/bin/env python3
"""Address-insensitive alignment view of one candidate body against retail.

`wdiff.py` compares word k to word k, which is the installer's number but useless while a
body is still being written: an inserted or omitted instruction shifts every later word and
the whole tail reads as different.  This tool LCS-aligns the two streams first (registers
and branch targets folded), then prints a requested retail *address* window with the
candidate instruction it actually aligns to, so a region being transcribed can be checked
before the surrounding code exists.

    python3 tools/w_align.py m2:fn_6_6918 body.c --from 0x6C80 --to 0x6ED4
    python3 tools/w_align.py m2:fn_6_6918 body.c --from 0x6C80 --to 0x6ED4 --strict

--strict makes the exit code 1 when any word in the window is not an exact match, so it can
gate a transcription pass.  Measurement goes through `relift.measure` (the unit_sections
bar); this is a diagnostic and never decides installability.
"""
from __future__ import annotations

import argparse
import difflib
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import relift as R  # noqa: E402

INSN = re.compile(r"^\s*([0-9a-f]+):\s+(?:[0-9a-f]{2}\s+)*(\S+)\s*(.*)$")
REG = re.compile(r"\br(\d+)\b")
FREG = re.compile(r"\bf(\d+)\b")
BRTGT = re.compile(r"\b[0-9a-f]+ <")


def words(obj: Path) -> list[tuple[str, str]]:
    out = []
    for line in M._objdump_text(obj).splitlines():
        m = INSN.match(line)
        if m and not line.rstrip().endswith(":"):
            out.append((m.group(2), " ".join(m.group(3).split())))
    return out


BRANCH = re.compile(r"^(b|bl|ba|bla|bc|bcl|beq|bne|blt|bgt|ble|bge|bso|bns|bnl|bng|bdnz|bdz|bctrl|bctr|blr)$")


def norm(ins: tuple[str, str]) -> str:
    mn, op = ins
    op = REG.sub("rX", op)
    op = FREG.sub("fX", op)
    op = BRTGT.sub("T <", op)
    op = re.sub(r"(?<=[,\s])(-?0x[0-9a-f]+)(?=[,)\s]|$)", "N", op)
    if BRANCH.match(mn):
        return mn + " T"
    return mn + " " + op


def exact(r: tuple[str, str], c: tuple[str, str] | None) -> bool:
    if c is None:
        return False
    if r[0] != c[0]:
        return False
    if BRANCH.match(r[0]):
        return True
    return r[1] == c[1]


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p -sdata 0 -sdata2 0")
    ap.add_argument("--post", default="")
    ap.add_argument("--from", dest="start", type=lambda s: int(s, 0), default=0)
    ap.add_argument("--to", dest="end", type=lambda s: int(s, 0), default=1 << 30)
    ap.add_argument("--strict", action="store_true")
    a = ap.parse_args()

    src = Path(a.source)
    if not src.is_absolute():
        src = ROOT / src
    m = R.measure(a.unit, src, a.compiler, a.flags.split(), a.post, seq=True)
    if not m["built"]:
        print(f"NOT BUILT: {m['why']}")
        print(m["report"][-3000:])
        return 2
    module, _, stem = a.unit.rpartition(":")
    paths = M.unit_paths(module or "main", stem)
    retail = paths["retail"]
    # The dtk listing uses section-relative addresses that start at the function's own
    # address (e.g. 0x6918), while objdump on the split object starts at 0.  Learn the base
    # from the first instruction comment in the listing.
    base = 0
    asm = paths.get("asm")
    if asm:
        for line in Path(asm).read_text(errors="replace").splitlines():
            mm = re.match(r"/\*\s+([0-9A-Fa-f]{8})\s", line.strip())
            if mm:
                base = int(mm.group(1), 16)
                break
    rw, cw = words(retail), words(Path(m["obj"]))
    rn, cn = [norm(x) for x in rw], [norm(x) for x in cw]
    sm = difflib.SequenceMatcher(None, rn, cn, autojunk=False)
    ops = sm.get_opcodes()
    # retail index -> candidate index or None, from equal blocks
    r2c: dict[int, int] = {}
    for tag, i1, i2, j1, j2 in ops:
        if tag == "equal":
            for k in range(i2 - i1):
                r2c[i1 + k] = j1 + k
    lo = max(0, (a.start - base) // 4)
    hi = min((a.end - base) // 4, len(rw))
    bad = 0
    for i in range(lo, hi):
        r = rw[i]
        j = r2c.get(i)
        c = cw[j] if j is not None else None
        rtxt = f"{r[0]:10s} {r[1]}"
        ctxt = f"{c[0]:10s} {c[1]}" if c else "<not aligned>"
        ok = exact(r, c)
        if not ok:
            bad += 1
        print(("   " if ok else "!! ") + f"{i:5d}  {rtxt:46s} | {ctxt}")
    print(f"window [{lo}:{hi}) {hi - lo} words, {bad} not exact, "
          f"seq={m['score'].get('seq') if isinstance(m.get('score'), dict) else m.get('seq')}")
    return 1 if (a.strict and bad) else 0


if __name__ == "__main__":
    raise SystemExit(main())
