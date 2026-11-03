#!/usr/bin/env python3
"""w_m4_5: record this wave's measurements in the project database.

Two things are written, both idempotent:

* `finding` rows (topic prefix `w_m4_5-`) for every claim the wave measured, each with
  the command or the variant count that produced it, so the next wave can re-run the
  measurement instead of trusting a summary;
* `tool` rows for the helpers this wave added (the scoring harness and the survey), so
  they are discoverable instead of languishing in tools/ as anonymous scripts.

    python3 tools/w_m4_5_findings.py          # write
    python3 tools/w_m4_5_findings.py --check  # print what is already there
"""
from __future__ import annotations

import argparse
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import db  # noqa: E402

NOW = time.time()

FINDINGS = [
    (
        "w_m4_5-blob-wall",
        "The inlined lwalloc free blob is an allocator tie-break, not a source-shape "
        "problem: 360+ source variants across every GC compiler 1.3-2.7 and ProDG, six "
        "flag sets and four structural forms all land on the identical 7-word residual.",
        "m4:fn_8_42A3C (444 B, 111 words): best 93.69% / 93.69% at GC/1.3,1.3.2,1.3.2r,"
        "2.0,2.0p1,2.5,2.6,2.7 (identical output) and 1.80-9.91% at 1.0-1.2.5n and "
        "3.0a3-3.0a5.2; ProDG 3.5-3.9.3 do not compile the unit. Differing words are "
        "56,62,64,68,70,79,82 of 111 and are only the homes of {limit, size} then {idx, limit}. "
        "Measured home triples (idx,limit,size): flat body (7,6,8); body wrapped in a "
        "one-level `static inline` callee (8,7,6); retail (7,8,6). Statement order, "
        "declaration order, declaration-with-initializer, comparison polarity "
        "(>=, <=, !(<), >), u32/s32/int types, b->idx spelled as *(u32*)((u8*)b+8), "
        "inline nesting depth 0-3, and 1-3 inline parameters all leave the triple "
        "unchanged or worse. Variant bodies kept in /var/tmp/w_m4_5/{v,v2,...,v13}.",
        "high",
    ),
    (
        "w_m4_5-blob-budget",
        "The blob gates 165 of the 297 unmatched m4 units (246,296 B, 80.4% of m4's "
        "remaining bytes); the blob-free remainder is 132 units / 60,096 B.",
        "relocation scan of every unmatched m4 retail object for lbl_8_rodata_364 "
        "(tools/match.py reloc_list over build/GF7E01/m4/obj/*.o), joined to unit.text_size: "
        "165 units 246296 B with the blob; 132 units 60096 B without. 182 units reference "
        "the blob's globals (lbl_8_bss_34/30/24/... ) - the extra 17 inline a different "
        "lwalloc function. Consequence: without the blob the module cannot contribute more "
        "than 60,096 B, so the blob is the only lever that reaches a 5% slice of the project.",
        "high",
    ),
    (
        "w_m4_5-lift-yield",
        "Mechanical lifting does not work on m4: m2c lifts of all 297 unmatched units "
        "compile in only 52 cases and none is exact; the best lift is 88.24%.",
        "python3 tools/w_m4_5_sweep.py --module m4 --jobs 6: 297 units lifted "
        "(/var/tmp/w_m4_5/lift), scored across GC/1.3,1.2.5n,2.6,3.0a3 x 4 flag sets "
        "through handlers.lanes.prepare_candidate; results in /var/tmp/w_m4_5/w.db (sweep). "
        "built 52/297, exact 0, best m4:fn_8_44608 88.24% at GC/3.0a3. This repeats the "
        "earlier band finding for 512-2048 B and extends it to the whole module, so the "
        "remaining work is authoring, not lifting.",
        "high",
    ),
    (
        "w_m4_5-dead-r31-wrappers",
        "m4:fn_8_4711C / fn_8_473A0 / fn_8_473D0 (48 B each) save r31 = arg0 across the "
        "call to fn_8_4714C and never read it; the `return arg0` spelling reproduces words "
        "0-7 (66.67%) but adds an `mr r3,r31` the retail body does not have.",
        "m4:fn_8_4714C.cp shows the callee is extern \"C\" void fn_8_4714C(s32 a0, A1*, s32, s32) "
        "with a0 a result sink. Variants measured: plain void wrapper 33.33%, "
        "`s32 f(){ g(...); return a0; }` 66.67% (stw r31/mr r31,r3/bl match, then an extra "
        "mr r3,r31), (void)a0 / a0; / if(0) second call / varargs decl / s32 return with "
        "cast all 33.33%. So the retail source has a post-call use of a0 that the optimizer "
        "removed after allocation; no source spelling tried keeps the save without the move.",
        "medium",
    ),
    (
        "w_m4_5-near-miss-44608",
        "m4:fn_8_44608 stops 4 words short at its best compiler: retail loads the "
        "comparison field into r5, every spelling gets r0, and the rodata fallback is "
        "materialised into the caller's join register.",
        "88.24% at GC/3.0a3 -O4,p -sdata 0 -sdata2 0 (34 words retail, 35 candidate): "
        "retail lwz r5,0x10(r3) vs candidate lwz r0,0x10(r3), and retail "
        "lis r3/addi r3,lbl_8_rodata_AB1 vs candidate addi r0 + mr r3,r0 (one extra word). "
        "The `s32 v = ...; if (v == -1)` and __declspec(section \".data\") spellings were "
        "tried; -opt noloop/nocommonsubs/nopeephole do not move it.",
        "medium",
    ),
    (
        "w_m4_5-near-miss-271E0",
        "m4:fn_8_271E0 (96 B) reaches 79.17% with the correct 2-argument call to "
        "fn_8_3B768; the last 5 words are prologue placement and the r5 home of the "
        "comparison load - both in the do-not-chase class.",
        "Correct shape: if (*(s32*)(a1+4) == -1) fn_8_3B768(a0, *(void**)(a1+0xc)); else "
        "fn_8_3B644(a0, fn_8_2B64(*(s32*)(*(u8**)a1+4), 7), &sp8); - the m2c lift called "
        "fn_8_3B768 with one argument (75%). Retail interleaves lwz r5,4(r4) before "
        "stw r0,36(r1) and keeps the field in r5; every variant stores first and uses r0.",
        "medium",
    ),
]

TOOLS = [
    ("w_m4_5_v", "tool", "tools/w_m4_5_v.py", "1",
     "Score a batch of source variants for one unit in parallel through the installer's "
     "preflight and print them sorted with the best one's aligned diff.",
     "ready",
     "The wave loop needs one round trip per hypothesis, not one per file. "
     "--all-compilers / --flagmatrix run the matrices; --diff prints the word-by-word "
     "retail-vs-candidate listing."),
    ("w_m4_5_sweep", "tool", "tools/w_m4_5_sweep.py", "1",
     "Lift every unmatched unit of a module with m2c and score it across a compiler x flag "
     "matrix into a sqlite table, so a repair pass reads measurements instead of "
     "recompiling them.",
     "ready",
     "Writes /var/tmp/w_m4_5/w.db (sweep) and lifts under /var/tmp/w_m4_5/lift. Measured "
     "on m4: 52/297 compile, 0 exact."),
]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true")
    a = ap.parse_args(argv)
    conn = db.connect()
    have = {r[0] for r in conn.execute(
        "select topic from finding where topic like 'w_m4_5-%'")}
    for topic, claim, evidence, conf in FINDINGS:
        if a.check:
            print(f"{'PRESENT' if topic in have else 'missing':8s} {topic}")
            continue
        if topic in have:
            conn.execute("update finding set claim=?, evidence=?, confidence=? where topic=?",
                         (claim, evidence, conf, topic))
        else:
            conn.execute("insert into finding (ts, topic, claim, evidence, confidence) "
                         "values (?,?,?,?,?)", (NOW, topic, claim, evidence, conf))
    if not a.check:
        for row in TOOLS:
            conn.execute("insert or replace into tool (name, kind, path, version, purpose, "
                         "status, notes) values (?,?,?,?,?,?,?)", row)
        conn.commit()
        print(f"{len(FINDINGS)} findings and {len(TOOLS)} tools recorded")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
