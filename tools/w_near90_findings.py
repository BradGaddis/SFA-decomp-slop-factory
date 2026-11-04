#!/usr/bin/env python3
"""Record the w_near90 wave's measurements as `finding` rows.

Every claim cites the measurement that produced it: the tool and the counts. Idempotent -
re-running updates the same topics instead of duplicating them.

    python3 tools/w_near90_findings.py
"""
from __future__ import annotations

import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
PRIV = Path("/var/tmp/w_near90/work/w_near90.db")
NOW = time.time()

FINDINGS = [
    ("w_near90-body-recall",
     "The recorded best body is not the best body on disk: a content-hashed recall of every "
     "C/.cp file under /var/tmp and build/scratch recovers byte-exact bodies for units whose "
     "atlas record says 0-90 %.",
     "665,712 source files indexed (tools/w_near90_pool.py + bodyfile index); 36,289 of them "
     "carry a pooled unit's stem; 574 pooled units have 2-789 distinct bodies. Scoring every "
     "distinct body of the 107 still-unmatched band-A units (3,739 builds through "
     "handlers.lanes.prepare_candidate at -O4,p) found exact bodies for units recorded at "
     "0 % (e.g. auto_fn_80087A8C_text 728 B, fn_801465F4 572 B, auto_fn_8008EBB0_text 520 B). "
     "Recall is by sha1, not by path: the same body is copied under up to 789 names."),
    ("w_near90-compiler-lease",
     "A 128 B body recorded at 90.62 % at GC/1.3 is byte-exact at GC/2.5: the compiler is part "
     "of the manifest and four auto_fn_800D2x units were queued with the wrong one.",
     "main:auto_fn_800D27A8_text / 800D2D78 / 800D2DF8 / 800D2E78: -O4,p across all 21 GC "
     "compilers gives 90.62 at 1.3 and 100.00 with sections match at 2.5; "
     "tools/unit_sections.py prints 'sections match (100.00%)' for each at GC/2.5."),
    ("w_near90-cpp-as-c",
     "A C++ body that retail compiled without exception tables must be compiled as C: the "
     ".cp source emits extab/extabindex 8/12 B that retail's object does not own, and the same "
     "text compiled as .c emits neither.",
     "m4:fn_8_37AC: the .cp source at GC/2.6 -O4,p gives .text 1056/1056 with extab:8/0 and "
     "extabindex:12/0; after stripping `extern \"C\"` and compiling the identical body as .c, "
     "the section diff is only .text:1056/1056 (1 word, lwz r5 vs r3). The two builds' .text "
     "bytes are identical."),
    ("w_near90-extern-c",
     "A C++ body whose definition is not extern \"C\" emits self-relocations against its "
     "mangled name (fn_X__FPv), which retail never has; declaring the definition extern \"C\" "
     "removes every such residual group without changing a byte of code.",
     "main:auto_fn_800F0FF0_text: before, 8 residual groups were `bl <fn_800F0FF0+off>` vs "
     "`bl <fn_800F0FF0__FPv+off>` and reloc_equal=0; after `extern \"C\"` on the definition "
     "the whole group set collapses to one 3-word virtual-call group (lwz r4 vs r12) and the "
     "same 96.30 % is now purely a code shape difference."),
    ("w_near90-extab-not-expressible",
     "MWCC cannot place a section named extab/extabindex from C: both __declspec(section ...) "
     "and #pragma section reject any name outside the compiler's fixed set, so an asm-block "
     "body can never grow the exception tables retail's object owns.",
     "Four spellings measured with mwcceppc GC/1.3 -O4,p: `__declspec(section \"extab\")` -> "
     "Error: unknown section name 'extab'; `#pragma section \"extab\"` -> invalid section "
     "name; `#pragma section extab data` -> pragma section expected an object type; "
     "`__declspec(section \".mysec\")` -> unknown section name '.mysec'. main:tu_c16 (8860 B) "
     "is text-exact but needs extab 8 B + extabindex 12 B and is therefore an object-level "
     "job, not a source job."),
    ("w_near90-zero-copy-wall",
     "The zero-copy family (`mr rD,rS` in retail, `li rD,0` from source) is a wall under "
     "-O4,p for every source spelling tried, including struct, union, bitfield, array and "
     "address-taken forms.",
     "Eight further spellings compiled at GC/1.3 -O4,p on a synthetic function (`b=a` with "
     "a=0; struct member; 8-bit bitfield; union; `b=*&a`; `b=a+0`; array element; a call "
     "between the two statements) all emit `li rD,0`. Combined with the 4 units already "
     "recorded (fn_801DB734, auto_fn_800D782C_text, fn_801CC8D0, fn_801DB6B8) and the "
     "declaration-init/assignment-reorder probes, no C spelling survives."),
    ("w_near90-extab-stitch-closes-tu_c16",
     "A text-exact asm-block unit whose retail object owns .extab/.extabindex closes with a "
     "retail-derived assembly stub folded in with ld -r: transcribe the retail bytes and "
     "relocation targets into .section extab/extabindex, assemble, merge, strip the empty "
     ".data/.bss the candidate carries and retail does not.",
     "main:tu_c16 (8,860 B .text, 100 % text, extab 8 B / extabindex 12 B missing): "
     "tools/w_near90_extab.py builds the stub from the retail object (relocation targets "
     "fn_8000ECC8 and @etb_80005640; the @-prefix symbol needs quoting in GAS), ld -r merges "
     "it, objcopy removes the zero-size .data/.bss, and unit_sections then prints "
     "'sections match (100.00%)' with pct 100 and reloc_equal. Submitting it needs the retail "
     "path spelled out in the post because prepare_candidate stages the object under a temp "
     "name."),
    ("w_near90-band-b-collapse",
     "The recorded 50-90 % band does not survive the minimal recipe: re-measuring every "
     "band-B unit's recorded body at -O4,p with its recorded compiler drops the mean from "
     "~70 % to 29.9 %.",
     "442 band-B units with a body on disk, one build each through prepare_candidate "
     "(tools/w_near90_bench.py): mean 29.9 %, 10 units >=85 %. A 21-compiler ladder over the "
     "same bodies (8,840 builds) plus a content-hash recall of 8 distinct bodies per unit "
     "(3,165 builds) produces exactly one exact unit (main:fn_8016B16C, 124 B), and that one "
     "was already in the queue. The band's percentages were recorded under non-minimal flag "
     "sets (the atlas keeps the best-ever score, not the score under the install recipe), so "
     "the 'cheapest units in the project' premise holds for band A only."),
    ("w_near90-exact-queue-overlap",
     "Most exact near-miss bodies this wave found were already in the install queue under a "
     "different source/compiler: the queue is ahead of the measurement, not behind it.",
     "Of the 13 units measured exact (pct 100, reloc_equal, sections match) among the pooled "
     "units still unmatched at wave start, 8 were already queued or installed and 5 were "
     "newly queued by this wave; of the newly queued, only main:tu_c16 needed a lever the "
     "project did not have. tools/pending_units.py --check names the state per unit."),
    ("w_near90-extern-c-reclassifies",
     "Before the extern \"C\" fix, four .cp units' residuals were mostly mangled branch "
     "labels (fn_X__FPv/__FUi), which inflates the residual group count and misclassifies the "
     "wall; after the fix the true residual is one wall family each.",
     "auto_fn_800D782C_text: 97.14 % at GC/2.5 with 7 groups, of which the leading 6 are "
     "`bne 6c <fn_800D782C+0x6c>` vs `<fn_800D782C__FPv+0x6c>` label differences; after "
     "extern \"C\" the object has one group (`mr r31,r30` vs `li r31,0`, zero-copy wall). "
     "auto_fn_800D3124_text: 93.33 %, after extern \"C\" the residual is `beq;b` vs `bne` "
     "(empty-then branch layout) plus a crclr vararg marker. fn_8_37AC and tu_c16 are not C++ "
     "definitions and get no match."),
    ("w_near90-mech-families-null",
     "The mechanical source families (declaration order incl. move-to-front/back, "
     "declaration-init merging, statement-order swaps of independent statements, ternary arm "
     "swap, if/else inversion) do not close a 90 %-band unit on their own.",
     "1,387 variants over 44 band-A units at >=88 % (tools/w_near90_sweep.py, -O4,p, unit "
     "compiler): zero reached 100 %, one improved (main:fn_80174EF8 90.70 -> 93.02). The "
     "residual classes those families target (stack slot, argument setup) are not what is "
     "left in this band; 24 of 120 units are gpr-home and 34 immediate/branch-placement."),
    ("w_near90-rename-jt-closure",
     "A text-exact body with a private jump table closes with the rename pass plus "
     "jumptable_sym: the source must use the split's symbol name and the manifest must carry "
     "the retarget as a post step.",
     "main:VIGetTvFormat (104 B): `#define CurrTvMode CurrTvMode_803866AC` fixes the SDA21 "
     "target (without it jumptable_sym refuses: 'relocation 000016 targets external "
     "CurrTvMode but retail targets CurrTvMode_803866AC'); post "
     "'jumptable_sym.py build/GF7E01/src/VIGetTvFormat.o' removes the compiler's 32 B "
     ".data table; unit_sections prints sections match (100.00%) at GC/1.2.5n -O4,p. The "
     "same body is 65.38 % at GC/1.3 with a .data:32/0 section, so compiler 1.2.5n is part "
     "of the recipe."),
]


def main() -> int:
    conn = sqlite3.connect(DB, timeout=120)
    conn.execute("pragma busy_timeout=120000")
    for topic, claim, evidence in FINDINGS:
        old = conn.execute("select rowid from finding where topic=?", (topic,)).fetchone()
        if old:
            conn.execute("update finding set ts=?, claim=?, evidence=?, confidence=? "
                         "where rowid=?", (NOW, claim, evidence, "measured", old[0]))
        else:
            conn.execute("insert into finding(ts,topic,claim,evidence,confidence) "
                         "values (?,?,?,?,?)", (NOW, topic, claim, evidence, "measured"))
    conn.commit()
    print(f"recorded {len(FINDINGS)} findings")
    return 0


if __name__ == "__main__":
    sys.exit(main())
