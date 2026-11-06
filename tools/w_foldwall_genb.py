#!/usr/bin/env python3
"""Enumerate dead-block candidate bodies for the class-B units.

    python3 tools/w_foldwall_gen.py classB_bbb OUTDIR

The four class-B units all contain a basic block that nothing branches to and that ends in a
branch: `b L1; blr;` or `b A; b B;`. A dead block is codegen, so some construct has to survive
into the emitter; the search space is small enough to enumerate instead of guess. Every body
here returns `r < 0` where `r` is zero, because that is the only tail that produces retail's
`li r0,0; srwi r3,r0,31; blr` at -O1 (measured), so the unknown is only what precedes it.
"""
from __future__ import annotations

import sys
from pathlib import Path

HEAD = '#include "types.h"\n\n'

# conditions the compiler can prove from `r = 0`, plus a few it cannot (controls/negatives)
CONDS = ["r", "r<0", "r>0", "r==0", "r!=0", "!r", "r<=0", "r>=0", "r&1", "r|0", "0<r",
         "r+1", "r==1", "-r", "(u32)r>>31", "r,0", "0", "1", "r*2"]

TEMPLATES = [
    "    s32 r = 0;\n    while (%(c)s) { return 0; }\n    return r < 0;\n",
    "    s32 r = 0;\n    while (%(c)s) ;\n    return r < 0;\n",
    "    s32 r = 0;\n    while (%(c)s) { }\n    return r < 0;\n",
    "    s32 r = 0;\n    while (%(c)s) { break; }\n    return r < 0;\n",
    "    s32 r = 0;\n    for (; %(c)s; ) { return 0; }\n    return r < 0;\n",
    "    s32 r = 0;\n    do { return 0; } while (%(c)s);\n    return r < 0;\n",
    "    s32 r = 0;\n    do { } while (%(c)s);\n    return r < 0;\n",
    "    s32 r = 0;\n    if (%(c)s) { return 0; }\n    return r < 0;\n",
    "    s32 r = 0;\n    do { if (%(c)s) return 0; } while (0);\n    return r < 0;\n",
    "    s32 r;\n    while (%(c)s) { r = 0; return 0; }\n    r = 0;\n    return r < 0;\n",
    "    s32 r;\n    for (r = 0; %(c)s; ) { return 0; }\n    return r < 0;\n",
    "    s32 r;\n    do { return 0; } while (%(c)s);\n    r = 0;\n    return r < 0;\n",
    "    s32 r;\n    while (%(c)s) { return 0; }\n    r = 0;\n    return r < 0;\n",
    "    s32 r = 0;\n    switch (%(c)s) { case 0: break; default: return 0; }\n"
    "    return r < 0;\n",
    "    s32 r = 0;\n    switch (%(c)s) { default: return 0; case 1: break; }\n"
    "    return r < 0;\n",
    "    s32 r = 0;\n    goto L;\n    return 0;\nL:\n    return r < 0;\n",
]


def gen_bbb() -> list[tuple[str, str]]:
    out = []
    for ti, tpl in enumerate(TEMPLATES):
        for ci, c in enumerate(CONDS):
            tag = f"b_t{ti:02d}_c{ci:02d}"
            out.append((tag, HEAD + "s32 f(void)\n{\n" + (tpl % {"c": c}) + "}\n"))
    return out


GENS = {"classB_bbb": gen_bbb}


def main(argv: list[str]) -> int:
    if len(argv) < 2 or argv[0] not in GENS:
        print(f"usage: {sys.argv[0]} {{{'|'.join(GENS)}}} OUTDIR", file=sys.stderr)
        return 1
    outdir = Path(argv[1])
    outdir.mkdir(parents=True, exist_ok=True)
    variants = GENS[argv[0]]()
    for tag, text in variants:
        (outdir / f"{tag}.c").write_text(text)
    print(f"wrote {len(variants)} variants to {outdir}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
