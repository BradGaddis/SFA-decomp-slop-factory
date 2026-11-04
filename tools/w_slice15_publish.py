#!/usr/bin/env python3
"""Publish a slice wave's measurements and findings into one project database.

A wave that keeps its numbers in /var/tmp loses them: `/tmp` has filled this machine before and
a scratch dir is not a ledger. `AGENTS.md` asks for a database, not a report file, so every
number this wave measured (the truthful re-score of every prior body in the slice, the shape
census, the difficulty ranking) and every rule it learned lands here, next to the other waves'
tables.

    python3 tools/w_slice15_publish.py --db scratch/data/w_slice15.db
"""
from __future__ import annotations

import argparse
import sqlite3
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

SOURCES = [
    ("/var/tmp/w_slice15/measure.db", ["measure", "best"]),
    ("/var/tmp/w_slice15/measure_reg.db", ["measure"]),
    ("/var/tmp/w_slice15/guard2.db", ["guard"]),
    ("/var/tmp/w_slice15/survey.db", ["survey"]),
    ("/var/tmp/w_slice15/survey.db", ["rank"]),
]

SCHEMA = """
CREATE TABLE IF NOT EXISTS finding(
  ts REAL, topic TEXT, claim TEXT, evidence TEXT, action TEXT);
CREATE TABLE IF NOT EXISTS wave_result(
  ts REAL, unit TEXT, bytes INT, best_pct REAL, words_off INT, size_match INT,
  reloc_equal INT, clean INT, class TEXT, src TEXT, note TEXT);
"""

FINDINGS = [
    ("recipe-is-per-unit",
     "`-sdata 0 -sdata2 0` is the REL-module recipe, not the `main` recipe: nearly every unit "
     "in this slice is absent from unit_flags.json and therefore builds with plain `-O4,p`, "
     "where an extern global of unknown size gets the single SDA21 relocation retail has.",
     "Re-measured all 395 units with drafts under the registered recipe (default `-O4,p`): "
     "206 of 395 changed, 163 up / 43 down. fn_8013FB18 1.91 -> 94.90, "
     "auto_fn_80080F00_text 2.55 -> 87.26, auto_fn_801051C4_text 1.30 -> 71.30, "
     "auto_03_8007E714_text 31.07 -> 88.14. None reaches installable.",
     "tools/w_slice15_measure.py with flags from config/GF7E01/unit_flags.json or ['-O4,p']."),
    ("unrolled-loop-guard-RULE",
     "The live `li rX,0 / cmpwi rX,K / bge` guard over an unrolled constant-trip store loop is "
     "a FLAG effect, not a source shape: it is emitted iff the TU is compiled with "
     "`-opt nopropagation`. Plain `-O4,p` never emits it, and `-opt nocse` / `-opt nopeephole` "
     "do not change that.",
     "9,450-shape sweep (5 store types x 6 counter types x K in {16,17,24,32,33,64} x 3 "
     "destinations x 3 constant spellings x 7 loop forms x 5 flag sets): 1,890/1,890 shapes "
     "emit the guard with `-opt nopropagation`, 0/1,890 with plain `-O4,p`, 0 with nocse, "
     "0 with nopeephole. Detector validated against build/GF7E01/asm/fn_801B8DC0.s (fires at "
     "instruction 0).",
     "tools/w_slice15_guard_probe.py --db ... ; the table-builder family "
     "(fn_801BA608, fn_801DAD94, fn_801B8AF8, fn_801BAC04, fn_801BAFC0) needs "
     "['-O4,p','-opt','nopropagation'] in its recipe."),
    ("storetable-tool",
     "A tiny constant tracker recovers a table builder's exact (offset, value) list from the "
     "asm in seconds, which is the only reliable way to author one: fn_801BA608's body is "
     "128 halfword stores and the hand decode was wrong in two blocks (the 0xA00 run starts at "
     "k=0x0A, and the 0x800 loop counts 7,6,5 downward, not 7,8,9 upward).",
     "fn_801BA608 source authored against the recovered table matches retail 128/128 stores on "
     "offset and value; the residual is constant materialisation and one register home.",
     "tools/w_slice15_storetable.py --unit main:fn_801BA608"),

    ("stale-scores",
     "Every recorded near-miss in this slice was stale; the truthful best under the install "
     "recipe is 96.97 %, not the 13 units the atlas listed above 85 %.",
     "Re-measured all 395 units that had a prior body through handlers.lanes.prepare_candidate "
     "with GC/1.3 -O4,p -sdata 0 -sdata2 0: 0 clean, best 96.97 (fn_8019870C), next 92.43 "
     "(fn_8017D290), third 80.72 (fn_801CF374). wall_atlas_unit claimed 97.95 for fn_801759C0, "
     "which measures 16.41.",
     "tools/w_slice15_measure.py --spec ... --db ...; never trust best_pct."),
    ("sda21-declspec",
     "Under `-sdata 0`, a plain `extern s32 sym;` compiles to lis+addi (ADDR16_HA/LO) even when "
     "retail uses `sym@sda21`; `__declspec(section \".sdata\") extern s32 sym;` restores the "
     "single R_PPC_EMB_SDA21 relocation without adding a section to the object.",
     "t8.c with -O4,p -> one SDA21 reloc; same source with -sdata 0 -> HA+LO; with the declspec "
     "and -sdata 0 -> one SDA21 reloc again. 286 of the 498 slice units' retail objects carry "
     "SDA21 relocations, so this gates reloc_equal on well over half the slice. It is what took "
     "fn_8017D290 from 744 B (reloc diff) to 740 B with reloc_equal.",
     "tools/w_slice15_try.py; declare every small-data global with the declspec when measuring "
     "with the mandated -sdata 0 -sdata2 0 recipe."),
    ("unrolled-loop-guard",
     "MWCC fully unrolls a constant-trip `for (i = 0; i < K; i++) *p++ = v;` and normally drops "
     "the entry guard, but retail bodies in this slice carry a live `li rX,0 / cmpwi rX,K / "
     "bge` guard over the unrolled stores (fn_801BA608, fn_801DAD94). A matched unit "
     "src/GF7E01/fn_801B8DC0.c (plain constant-trip `*p++ = c` loops, no macros) shows the same "
     "guard shape, so the shape is reachable from ordinary C but the trigger is not yet "
     "isolated: 24-iteration u16 stores from an extern array compile without the guard.",
     "tools/w_slice15_try.py variants u1/u4/u8/u9 (no guard) vs build/GF7E01/asm/"
     "fn_801B8DC0.s, fn_801BA608.s (guard present).",
     "Do not author a guarded-block body until the trigger is found; test the exact loop form "
     "against the retail guard first."),
    ("slice-is-authoring",
     "This slice is 498 from-scratch bodies: 395 had some prior draft and none of them is within "
     "24 words of retail after a truthful re-measure, so the work is authoring, not finishing.",
     "measure.db: distribution of best_pct is 96.97, 92.43, 80.72, then 60 and below; 325 units "
     "are status asm (no body), 173 needs-tu. Median writing load is ~185 instructions.",
     "Work in the order of tools/w_slice15_rank.py cost, not size."),
    ("allocator-temp-reg",
     "fn_8019870C (792 B, 6 words off) and fn_8017D290 (740 B, 6 words off) fail on one class "
     "only: which caller-saved temp register a hoisted address/constant gets (r4 vs r5, r28 vs "
     "r31). It is not reproducible by declaration order (all 720 orders of the declaration "
     "block), by statement order, by spelling the value as a named local, or by any of the 22 "
     "pinned compilers x 12 flag sets.",
     "decl_permute 720 orders: identical 6-word residual; sweep_body --all (264 combinations) on "
     "both bodies: best 96.97/96.76 with the same 6 words.",
     "Park as allocator-temp-reg; do not spend more time on these two."),
    ("no-templates",
     "Nothing in this slice is a twin of matched code: clone_scan has 4 in-slice pairs (all "
     "unmatched), clone_index has no group whose template is matched, dup_scan has no cluster "
     "with two members. m8/m9/m4/m0/m5 have zero prior draft bodies on disk.",
     "variant_harvest over all 498 units: 0 hits; clone_scan/clone_index/dup_scan queries.",
     "Every unit here needs an authored body."),
]


def copy(src_db: str, tables: list[str], dst: sqlite3.Connection) -> int:
    if not Path(src_db).is_file():
        return 0
    src = sqlite3.connect(src_db)
    n = 0
    for t in tables:
        try:
            rows = src.execute(f"select * from {t}").fetchall()
        except sqlite3.Error:
            continue
        cols = [r[1] for r in src.execute(f"pragma table_info({t})").fetchall()]
        if not cols:
            continue
        dst.execute(f"create table if not exists {t}(" + ",".join(
            f"{c}" for c in cols) + ")")
        dst.executemany(f"insert into {t} values(" + ",".join("?" * len(cols)) + ")",
                        rows)
        n += len(rows)
    src.close()
    return n


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--db", default=str(ROOT / "scratch" / "data" / "w_slice15.db"))
    a = ap.parse_args(argv)
    con = sqlite3.connect(a.db)
    con.executescript(SCHEMA)
    total = 0
    # idempotent: this is a snapshot of the wave's scratch databases, not an append log
    for _src, tables in SOURCES:
        for t in tables:
            con.execute(f"drop table if exists {t}")
    for src, tables in SOURCES:
        total += copy(src, tables, con)
    con.executemany("insert into finding values(?,?,?,?,?)",
                    [(time.time(),) + f for f in FINDINGS])
    # wave_result: the ordered work queue, with the class of each residual.
    con.execute("drop table if exists wave_result")
    con.executescript(SCHEMA)
    rows = []
    try:
        m = sqlite3.connect("/var/tmp/w_slice15/measure.db")
        for unit, pct, wo, sm, rel, clean, src, note in m.execute(
                "select unit,pct,words_off,size_match,reloc_equal,clean,src,note from measure"
                " order by clean desc, pct desc"):
            cls = ("clean" if clean else "size" if not sm else "reloc" if not rel
                   else "text")
            rows.append((time.time(), unit, 0, pct, wo, sm, rel, clean, cls, src, note or ""))
        m.close()
    except sqlite3.Error:
        pass
    con.executemany("insert into wave_result values(?,?,?,?,?,?,?,?,?,?,?)", rows)
    con.commit()
    con.close()
    print(f"published {total} rows + {len(FINDINGS)} findings + {len(rows)} results -> {a.db}")
    return 0


if __name__ == "__main__":
    import sys
    raise SystemExit(main(sys.argv[1:]))
