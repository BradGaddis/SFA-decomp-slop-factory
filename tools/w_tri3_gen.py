#!/usr/bin/env python3
"""w_tri3_gen.py - generate and rank fn_19_1A0 body variants from a template.

    python3 tools/w_tri3_gen.py

Fills @L1@/@L2@/@L3@ (the three bit-field loops), @CRC@ and @TAIL@ of
/var/tmp/w_tri3/b/fn_19_1A0_tpl.c, compiles each combination and ranks by edits.
"""
from __future__ import annotations

import itertools
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from w_tri3_score import score  # noqa: E402

TPL = Path("/var/tmp/w_tri3/b/fn_19_1A0_tpl.c").read_text()
UNIT = "mbg0:fn_19_1A0"

IND = " " * 16


def loop(nb: int, form: str, ind: str) -> str:
    if form == "1bit":
        body = "GETBIT(v);"
        return (f"{ind}for (j = 0; j < {nb}; j++) {{\n"
                f"{ind}    {body}\n{ind}}}")
    pairs = nb // 2
    return (f"{ind}for (j = 0; j < {pairs}; j++) {{\n"
            f"{ind}    GETBIT(v);\n{ind}    GETBIT(v);\n{ind}}}")


CRC = {
    "ok":  "    for (i = 0; i < len; i++) {\n        crc ^= o[i];\n"
           "        for (j = 0; j < 8; j++) {\n"
           "            if (crc & 1) {\n                crc >>= 1;\n"
           "                crc ^= poly;\n            } else {\n"
           "                crc >>= 1;\n            }\n        }\n    }",
    "ok2": "    for (i = 0; i < len; i++) {\n        crc = crc ^ o[i];\n"
           "        for (j = 0; j < 8; j++) {\n"
           "            if (crc & 1)\n                crc = (crc >> 1) ^ poly;\n"
           "            else\n                crc = crc >> 1;\n        }\n    }",
    "ok3": "    for (i = 0; i < len; i++) {\n        crc ^= o[i];\n"
           "        for (j = 0; j < 8; j++)\n"
           "            crc = (crc & 1) ? ((crc >> 1) ^ poly) : (crc >> 1);\n    }",
}

TAIL = {
    "a": "    p[-1] = crc >> 8;\n    p[-2] = crc;",
    "b": "    p[-2] = crc;\n    p[-1] = crc >> 8;",
    "c": "    p[-1] = (u8) (crc >> 8);\n    p[-2] = (u8) crc;",
}


def main() -> int:
    forms = ["1bit", "2bit"]
    res = []
    for f1, f2, f3 in itertools.product(forms, repeat=3):
        for ck in ("ok",):
            for tk in ("a", "b"):
                t = (TPL.replace("@L1@", loop(8, f1, IND))
                        .replace("@L2@", loop(6, f2, IND))
                        .replace("@L3@", loop(6, f3, IND))
                        .replace("@CRC@", CRC[ck])
                        .replace("@TAIL@", TAIL[tk]))
                r = score(UNIT, t, tag=f"_{f1}_{f2}_{f3}_{ck}_{tk}")
                res.append((r["edits"], r["words"], f1, f2, f3, ck, tk, r.get("err", "")))
    for x in sorted(res):
        print(f"edits={x[0]:5d} words={x[1]:4d}  L1={x[2]:5s} L2={x[3]:5s} L3={x[4]:5s} crc={x[5]} tail={x[6]} {x[7]}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
