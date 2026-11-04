#!/usr/bin/env python3
"""Compact dump of one big auto_* body, with the repeated idioms folded.

Every case of the large switch bodies starts with the same inlined 18-insn
"search the global slot list for this kind" loop. Dumping it verbatim 40 times
buries the two instructions that actually differ. Folded, the whole switch reads
as `FIND 0x35b / lbz 0xd(r3) / ...`, which is what the reconstruction needs.

    python3 tools/w_auto_c_body.py auto_fn_800B8C50_text 800B8F94 800BB32C
"""
from __future__ import annotations

import argparse
import re

from w_auto_c_cfg import parse

FIND = ["lwz r7, lbl_80386118@sda21(r0)", "li r5, 0x0", "lbz r6, 0x68(r7)",
        "addi r4, r7, 0x40", "b @LOOP", "@ENTRY", "lwz r0, 0x58(r7)",
        "lwz r3, 0x0(r4)", "mtctr r0", "cmplwi r0, 0x0", "ble @END",
        "@INNER", "lhz r0, 0x4(r3)", "cmpwi r0, KIND", "bne @NEXT", "b @FOUND",
        "@NEXT", "addi r3, r3, 0x20", "bdnz @INNER", "@END", "addi r7, r7, 0x4",
        "addi r5, r5, 0x1", "addi r4, r4, 0x4", "@LOOP", "cmpw r5, r6",
        "blt @ENTRY", "li r3, 0x0", "@FOUND"]


def shape(text: str) -> str:
    return re.sub(r"0x[0-9a-f]+|r\d+", "#", text)


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("start")
    ap.add_argument("end")
    args = ap.parse_args()
    rows = parse(args.unit)
    lo, hi = int(args.start, 16), int(args.end, 16)
    rows = [r for r in rows if lo <= int(r[1], 16) < hi]
    fold = [re.sub(r"^\.L_", "", f) for f in FIND]
    i = 0
    while i < len(rows):
        if i + len(FIND) <= len(rows):
            cand = rows[i:i + len(FIND)]
            ok = True
            kind = None
            for k, (lab, addr, mn, op) in enumerate(cand):
                want = fold[k]
                if want == "KIND":
                    m = re.match(r"r0, 0x([0-9a-f]+)", op)
                    if not m:
                        ok = False
                        break
                    kind = m.group(1)
                    continue
                if want.startswith("@"):
                    continue
                if shape(f"{mn} {op}") != shape(want):
                    ok = False
                    break
            if ok:
                print(f"{cand[0][1]}  FIND 0x{kind}")
                i += len(FIND)
                continue
        lab, addr, mn, op = rows[i]
        print(f"{addr}  {mn} {op}".rstrip())
        i += 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
