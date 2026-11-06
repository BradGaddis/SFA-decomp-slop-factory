#!/usr/bin/env python3
"""Generate source variants for the fold/ordering probes.

    python3 tools/w_foldwall_gen.py classA_94548 scratch/work/w_foldwall/v94548

A fold-vs-copy difference is cheap to settle by measurement and expensive to settle by
argument, so the variants are files: each one differs from its neighbours only in statement
order or in which variable a value is copied from.
"""
from __future__ import annotations

import itertools
import sys
from pathlib import Path

HEAD_94548 = """#include "types.h"

typedef struct {
    s32 field0;
    s32 pad4;
    u32 key;
    s32 padC;
    s32 rest[7];
} Entry;

typedef struct {
    Entry *entries;
    s32 count;
} Table;

extern Table *lbl_80386B48;

s32 fn_80194548(u32 *arg)
{
    Table *tbl;
    Entry *e;
    s32 i;
    s32 off;
    s32 v;

%s
}
"""

LOOP_94548 = """    for (; i < tbl->count; %(step)s) {
        e = (Entry *)((u8 *)tbl->entries + off);
        if (e->field0 != -1 && arg[2] == e->key) {
            e->field0 = %(store)s;
        }
    }
    return 0;"""


def gen_94548() -> list[tuple[str, str]]:
    pre = {
        "i": "    i = 0;",
        "tbl": "    tbl = lbl_80386B48;",
        "off": "    off = i;",
        "v": "    v = -1;",
    }
    out = []
    orders = [
        ("i tbl off v", "off += 40, i++", "v"),
        ("i tbl off v", "i++, off += 40", "v"),
        ("i tbl v off", "off += 40, i++", "v"),
        ("i tbl off v", "off += 40, i++", "-1"),
        ("i tbl off", "off += 40, i++", "v"),
    ]
    for n, (order_s, step, store) in enumerate(orders):
        order = order_s.split()
        # d0: `v = -1;` as a pre-loop statement (v initialised after `off`)
        body = "\n".join(pre[c] for c in order) + "\n\n" + LOOP_94548 % {
            "step": step, "store": store}
        out.append((f"v94548_o{n}a", body))
        # d1: `v` initialised in its declaration
        lines = [pre[c] for c in order if c != "v"]
        body = ("    s32 v = -1;\n\n" if "v" in order else "") + "\n".join(lines) + "\n\n" \
            + LOOP_94548 % {"step": step, "store": store}
        out.append((f"v94548_o{n}b", body))
        # d2: `off = i;` folded into the for-init clause
        lines = [pre[c] for c in order if c not in ("off",)]
        body = "\n".join(lines) + "\n\n" + (
            "    for (off = i; i < tbl->count; %s) {" % step
            + """
        e = (Entry *)((u8 *)tbl->entries + off);
        if (e->field0 != -1 && arg[2] == e->key) {
            e->field0 = %s;
        }
    }
    return 0;""" % store)
        out.append((f"v94548_o{n}c", body))
    return out


GENS = {"classA_94548": gen_94548}


def main(argv: list[str]) -> int:
    if len(argv) < 2 or argv[0] not in GENS:
        print(f"usage: {sys.argv[0]} {{{'|'.join(GENS)}}} OUTDIR", file=sys.stderr)
        return 1
    outdir = Path(argv[1])
    outdir.mkdir(parents=True, exist_ok=True)
    variants = GENS[argv[0]]()
    for tag, text in variants:
        (outdir / f"{tag}.c").write_text(HEAD_94548 % text if "fn_80194548" not in text
                                         else text)
    print(f"wrote {len(variants)} variants to {outdir}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
