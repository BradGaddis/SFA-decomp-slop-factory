#!/usr/bin/env python3
"""Full source-grammar search for the inlined `lwalloc` free blob.

The blob gates far more than its five standalone units in the m4 512-2048 B band:
six destructor units of 520 B, four of 636 B and two of 912 B inline the same body,
so a single 7-word residual in its size block holds ~9.7 kB of the band shut. That
residual is entirely register naming, and Metrowerks derives register homes from
the *statement* shape, so the productive search is over source spellings, not over
instruction edits.

This enumerates the complete cross product of the choices that have ever moved a
home in this family -- where `idx` is bound, whether `lbl_8_bss_34` is read once
into a local or twice inline, whether the size is an if/else or an unconditional
compute with a conditional overwrite, which pointer the alignment message passes,
and how the arena range is loaded -- compiles every variant and ranks them.

    python3 tools/lwalloc_free_grammar.py --unit m4:fn_8_42A3C --jobs 16
    python3 tools/lwalloc_free_grammar.py --unit m4:fn_8_42A3C --limit 500

Exit 0 if any variant is byte-exact. Variants are written under
build/scratch/lwalloc_grammar/<unit>/ and the winner to <unit>.best.c.
"""
from __future__ import annotations

import argparse
import hashlib
import itertools
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as D  # noqa: E402

OUT = ROOT / "build" / "scratch" / "lwalloc_grammar"

HEAD = '''#include "types.h"

extern char lbl_8_rodata_304[];
extern char lbl_8_rodata_330[];
extern char lbl_8_rodata_364[];
extern u32 lbl_8_bss_10[];
extern u32 lbl_8_bss_14[];
extern u32 lbl_8_bss_18[];
extern u32 lbl_8_bss_1C[];
extern u32 lbl_8_bss_24[];
extern u32 lbl_8_bss_28[];
extern u32 lbl_8_bss_2C[];
extern u32 lbl_8_bss_30[];
extern u32 lbl_8_bss_34[];

void fn_801F75F0(const char *fmt, ...);

typedef struct Blk {
    struct Blk *prev;
    struct Blk *next;
    u32 idx;
    s32 pool;
} Blk;

'''

TAIL = '''    if ((Blk *) lbl_8_bss_18[0] == (Blk *) ((u8 *) b + size)) {
        lbl_8_bss_18[0] = (u32) b;
        lbl_8_bss_1C[0] += size;
        return;
    }
    if (TAILIDX >= TAILLIMIT) {
        if ((Blk *) lbl_8_bss_28[0] != NULL) {
            ((Blk *) lbl_8_bss_28[0])->next = b;
        }
        b->next = NULL;
        b->prev = (Blk *) lbl_8_bss_28[0];
        lbl_8_bss_28[0] = (u32) b;
    } else {
        b->prev = ((Blk **) lbl_8_bss_24[0])[SMALLIDX];
        ((Blk **) lbl_8_bss_24[0])[SMALLIDX] = b;
    }
}
'''

ARENA = {
    "endfirst": ("    end = lbl_8_bss_10[0] + lbl_8_bss_14[0];\n"
                 "    base = lbl_8_bss_10[0];\n"),
    "basefirst": ("    base = lbl_8_bss_10[0];\n"
                  "    end = base + lbl_8_bss_14[0];\n"),
    "inline": "",
}

RANGE = {
    "endfirst": ("    if ((u32) ptr < base || (u32) ptr >= end) {\n"
                 "        fn_801F75F0(lbl_8_rodata_364, base, ptr, end);\n"
                 "        return;\n    }\n"),
    "basefirst": ("    if ((u32) ptr < base || (u32) ptr >= end) {\n"
                  "        fn_801F75F0(lbl_8_rodata_364, base, ptr, end);\n"
                  "        return;\n    }\n"),
    "inline": ("    if ((u32) ptr < lbl_8_bss_10[0] ||\n"
               "        (u32) ptr >= lbl_8_bss_10[0] + lbl_8_bss_14[0]) {\n"
               "        fn_801F75F0(lbl_8_rodata_364, lbl_8_bss_10[0], ptr,\n"
               "                    lbl_8_bss_10[0] + lbl_8_bss_14[0]);\n"
               "        return;\n    }\n"),
}


def size_block(idx_expr, shift, limit, form) -> str:
    small = f"(1u << ({idx_expr} + {shift} + 1)) + 16"
    large = f"(({idx_expr} + 0xf) & ~0xfu) + 16"
    if form == "override":
        return (f"    size = {small};\n"
                f"    if ({idx_expr} >= {limit}) {{\n"
                f"        size = {large};\n    }}\n")
    if form == "override_lt":
        return (f"    size = {small};\n"
                f"    if ({limit} <= {idx_expr}) {{\n"
                f"        size = {large};\n    }}\n")
    if form == "ifelse":
        return (f"    if ({idx_expr} < {limit}) {{\n"
                f"        size = {small};\n    }} else {{\n"
                f"        size = {large};\n    }}\n")
    if form == "ifelse_lf":
        return (f"    if ({idx_expr} >= {limit}) {{\n"
                f"        size = {large};\n    }} else {{\n"
                f"        size = {small};\n    }}\n")
    return (f"    size = ({idx_expr} < {limit}) ? {small} : {large};\n")


def variant(idxm: str, shiftm: str, limitm: str, form: str, tailidx: str,
            taillimit: str, arena: str, align: str) -> str:
    decls = ["    Blk *b;", "    u32 idx;", "    u32 size;"]
    if arena != "inline":
        decls += ["    u32 base;", "    u32 end;"]
    if shiftm == "var":
        decls.append("    u32 shift;")
    if limitm in ("var", "var_after"):
        decls.append("    u32 limit;")

    head = HEAD + "void fn_8_42A3C(void *heap, void *ptr) {\n" + "\n".join(decls) + "\n"
    body = ["    if (ptr == NULL) {\n        return;\n    }\n",
            "    b = (Blk *) ((u8 *) ptr - 16);\n",
            "    if (((u32) b & 0xf) != 0) {\n"
            f"        fn_801F75F0(lbl_8_rodata_304, {'ptr' if align == 'ptr' else 'b'});\n"
            "        return;\n    }\n",
            "    if (b->pool != 0) {\n"
            "        fn_801F75F0(lbl_8_rodata_330, b->pool, 0);\n"
            "        return;\n    }\n",
            ARENA[arena], RANGE[arena],
            "    if (b->next != NULL) {\n        b->next->prev = b->prev;\n    }\n",
            "    if (b->prev != NULL) {\n        b->prev->next = b->next;\n    }\n",
            "    if ((Blk *) lbl_8_bss_2C[0] == b) {\n"
            "        lbl_8_bss_2C[0] = (u32) b->prev;\n    }\n"]
    if idxm == "var_early":
        body.append("    idx = b->idx;\n")
    idx_expr = "b->idx" if idxm == "inline" else "idx"
    if shiftm == "var":
        body.append("    shift = lbl_8_bss_30[0];\n")
    shift = "shift" if shiftm == "var" else "lbl_8_bss_30[0]"
    if limitm == "var":
        body.append("    limit = lbl_8_bss_34[0];\n")
    if idxm == "var_late":
        body.append("    idx = b->idx;\n")
    limit = "limit" if limitm in ("var", "var_after") else "lbl_8_bss_34[0]"
    block = size_block(idx_expr, shift, limit, form)
    if limitm == "var_after":
        # the limit local is bound after the size value, before the test
        block = block.replace("    if (", "    limit = lbl_8_bss_34[0];\n    if (", 1)
    body.append(block)
    text = head + "".join(body) + TAIL
    text = text.replace("TAILIDX", "b->idx" if tailidx == "inline" else idx_expr)
    text = text.replace("TAILLIMIT", "lbl_8_bss_34[0]" if taillimit == "inline" else limit)
    text = text.replace("SMALLIDX", "b->idx")
    return text


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flag", action="append", default=[])
    ap.add_argument("--jobs", type=int, default=16)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--show-best", action="store_true")
    args = ap.parse_args(argv)

    module, _, stem = args.unit.rpartition(":")
    retail = M.unit_paths(module, stem)["retail"]
    flags = args.flag or ["-O4,p"]
    work = OUT / stem
    work.mkdir(parents=True, exist_ok=True)

    combos = list(itertools.product(
        ["var_early", "var_late", "inline"],          # idx
        ["inline", "var"],                            # shift
        ["var", "var_after", "inline"],               # limit
        ["override", "override_lt", "ifelse", "ifelse_lf", "tern"],
        ["var", "inline"],                            # tail idx
        ["var", "inline"],                            # tail limit
        ["endfirst", "basefirst", "inline"],          # arena
        ["ptr", "b"],                                 # alignment message arg
    ))
    if args.limit:
        combos = combos[: args.limit]
    print(f"{len(combos)} variants")

    def score(combo):
        # the tag must be unique per combo: truncating each dimension to a few
        # characters made distinct variants share a file, and two threads then
        # raced on the same source and object, so the scores were not the ones
        # the combos produced. A hash of the full combo cannot collide.
        tag = hashlib.sha1("|".join(map(str, combo)).encode()).hexdigest()[:12]
        src = work / f"{tag}.c"
        src.write_text(variant(*combo))
        obj = work / f"{tag}.o"
        ok, _log = M.build(src, obj, args.compiler, flags)
        if not ok:
            return None
        d = D.diff(obj, retail, 4)
        return {"tag": tag, "src": str(src), "pct": d["text_pct"],
                "diff": d["difference_count"], "size": d["candidate_bytes"],
                "exact": d["difference_count"] == 0 and d["relocations_equal"],
                "combo": combo, "blame": d["first_differences"]}

    with ThreadPoolExecutor(max_workers=args.jobs) as ex:
        rows = [r for r in ex.map(score, combos) if r]
    rows.sort(key=lambda r: (-r["pct"], r["diff"]))
    for r in rows[:6]:
        print(f'{r["pct"]:6.2f} diff={r["diff"]:3d} size={r["size"]}  {r["combo"]}')
    (work / f"{stem}.best.c").write_text(Path(rows[0]["src"]).read_text())
    best = rows[0]
    print(json.dumps({"compiled": len(rows), "of": len(combos), "best_pct": best["pct"],
                      "best_diff": best["diff"], "exact": best["exact"]}))
    if args.show_best:
        for row in best["blame"]:
            print(f'   {row["offset"]}  R {row["retail"]:<26} C {row["candidate"]}')
    return 0 if best["exact"] else 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
