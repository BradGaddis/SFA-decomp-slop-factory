#!/usr/bin/env python3
"""Find retail functions that share an instruction shape, and say whether the unit is installed.

A construct question ("what C emits `b L; blr` before the body?") is answered for free when
some *already decompiled* unit shows the same shape: its source is the witness. This scans every
retail split object for a shape expressed as a short list of instruction predicates and prints
the owning unit, the installed source (if any) and the surrounding instructions.

    python3 tools/w_foldwall_scan.py --shape lead_b_blr
    python3 tools/w_foldwall_scan.py --shape b_b --installed-only
"""
from __future__ import annotations

import argparse
import sqlite3
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

B = ROOT / "build" / "GF7E01"


def words(b: bytes) -> list[int]:
    return list(struct.unpack(f">{len(b) // 4}I", b[: len(b) // 4 * 4]))


def op(w: int) -> int:
    return w >> 26


def is_b(w: int) -> bool:
    return op(w) == 18 and (w & 1) == 0          # b (not bl)


def is_blr(w: int) -> bool:
    return w == 0x4E800020


def is_li(w: int, rd: int | None = None, imm: int | None = None) -> bool:
    if op(w) != 14 or (w >> 16) & 31 != 0:       # addi with RA=0
        return False
    if rd is not None and (w >> 21) & 31 != rd:
        return False
    v = w & 0xFFFF
    v -= 0x10000 if v & 0x8000 else 0
    return imm is None or v == imm


SHAPES = {
    # a leading unconditional branch straight over a `blr`
    "lead_b_blr": lambda w, i: i == 0 and is_b(w[0]) and len(w) > 1 and is_blr(w[1]),
    # two unconditional branches in a row, the second dead
    "b_b": lambda w, i: is_b(w[i]) and i + 1 < len(w) and is_b(w[i + 1]),
    # a leading branch over a return, followed by li r0,0
    "lead_b_blr_li0": lambda w, i: (i == 0 and len(w) > 3 and is_b(w[0])
                                    and is_blr(w[1]) and is_li(w[2], 0, 0)),
}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--shape", required=True, choices=sorted(SHAPES))
    ap.add_argument("--installed-only", action="store_true")
    ap.add_argument("--limit", type=int, default=40)
    a = ap.parse_args(argv)
    sys.path.insert(0, str(ROOT / "tools"))
    import match as M  # noqa: PLC0415
    import insn_diff  # noqa: PLC0415
    conn = sqlite3.connect(str(ROOT / "scratch/data/project.db"))
    cp = {r[0]: r[1] for r in conn.execute(
        "select name, c_path from unit where c_path is not null")}
    pred = SHAPES[a.shape]
    hits = 0
    for obj in sorted(B.rglob("obj/*.o")):
        mod = obj.parent.parent.name if obj.parent.parent.name != "GF7E01" else "main"
        unit = obj.stem
        text = M.section_bytes(obj).get(".text", b"")
        if not text:
            continue
        w = words(text)
        idx = [i for i in range(len(w)) if pred(w, i)]
        if not idx:
            continue
        src = cp.get(unit)
        if a.installed_only and not src:
            continue
        hits += 1
        dis = insn_diff.instructions(obj)
        lo = max(0, idx[0] - 2)
        window = " | ".join(dis[lo:idx[0] + 5])
        print(f"{mod}:{unit} {'SRC ' + src if src else 'uninstalled'}  @0x{idx[0] * 4:X}"
              f"\n    {window}")
        if hits >= a.limit:
            break
    print(f"-- {hits} units")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
