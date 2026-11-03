#!/usr/bin/env python3
"""w_rel5 findings: write this wave's measured rules into the project `finding` table."""
import sqlite3
import time
from pathlib import Path

PROJ = Path('/var/home/brad/Projects/starfox-decomp-v5/scratch/data/project.db')

ROWS = [
    ("rel-flag-noloop",
     "A REL unit whose body is a switch inside a loop needs `-opt noloop`. -O4,p's "
     "loop-invariant motion hoists every case's base+constant into a spare callee-saved "
     "register before the loop, which shifts the whole function: m2:fn_6_CF40 measures "
     "4.9% at -O4,p and 21.4% with `-opt noloop` on the same body, and the case blocks then "
     "compare identical except for the entry-pointer register home. The option exists as "
     "`-opt [no]loop[invariants]` in mwcc 2.4.2 (`-help option=opt`); `-opt noloopinvariants` "
     "is NOT a valid spelling and check_flags rejects it.",
     "measured: m2:fn_6_CF40 13 compilers x 5 flag sets, best 7.1% at -O4,p, 21.4% with "
     "-opt noloop; aligned instruction streams 98/182 equal with noloop vs 40/182 without",
     "high"),
    ("rel-flag-cpp-off-rescan",
     "Five m4 units were byte-exact for months and were recorded as failures because their "
     "object carried extab/extabindex; `-Cpp_exceptions off` removes both and each closes at "
     "100% text, equal relocations, no extra sections: fn_8_1630, fn_8_20C, fn_8_4EC98, "
     "fn_8_4ED14, fn_8_D20. Any wave that measured .cp sources at the default "
     "`-Cpp_exceptions on` has a hidden population of exact bodies, so every C++ candidate "
     "must be re-measured with exceptions off before it is called a failure.",
     "measured: the 5 units, all 100.0 / ok / reloc_equal / extra=[] at 'GC/1.3 -O4,p "
     "-Cpp_exceptions off' and all failing on extab at '-O4,p' alone",
     "high"),
    ("rel-mbg-twin-rename",
     "mbg0/mbg1/mbg2 are the same code with different symbol names, but the mbg2 layout is "
     "shifted, so a body copied between modules must be renamed symbol by symbol, callees "
     "included: mbg2:fn_21_3490 is byte-identical to mbg0:fn_19_349C except that its callee "
     "is fn_21_98C0 where mbg1's twin calls fn_21_98A0. A blind `s/fn_19_/fn_20_/` rename "
     "works for mbg1 (identical layout, 880 bytes of data) and fails reloc_equal for mbg2.",
     "measured: fn_19_349C / fn_20_349C / fn_21_34B4 exact from one body; fn_21_3490 exact "
     "only after retargeting the callee name",
     "high"),
    ("rel-wall-folded-base",
     "The mbg field-store walls are mwcc's address folding, not a source error: retail keeps "
     "a second base pointer (`addi r4, r5, 0x154`, then 4(r4)/0x10(r4)/0x1a(r4)) where every "
     "source form tried folds the whole body onto one base register. Reproduced at all 21 GC "
     "compiler versions x 11 flag sets, and with a section-base shim struct, a nested-struct "
     "member, a local u8* base, a static-inline helper taking `Blk*`, and a struct-typed "
     "extern object: m10:fn_13_8CAC (45.8%, base rematerialised instead of kept in r31), "
     "mbg0:fn_19_7E60 (0%, 15 words all folded), mbg0:fn_19_98A0 (45.9% at -O4, 64.9% at -O1 "
     "because -O1 refuses to CSE (base+0x20)+0xC80 into one addi, which retail also refuses).",
     "measured per unit; see w_rel5_lane rows with verdict='wall'", "high"),
    ("rel-wall-register-home",
     "m2:fn_6_CF40's body is right and only the entry pointer and loop counter are swapped "
     "(retail e=r28,i=r29; mwcc i/e=r28/r29) - one swap makes every case store differ, so the "
     "unit scores 21% while reading as identical. Declaration order, initialise-in-place vs "
     "split init, u32 vs s32, and `#define __FILE__` were all tried; none moves the home. "
     "This is the same class the wave notes list under DO NOT CHASE, and it is why the 14 "
     "untouched jump-table units (73.6 KB, no candidate at all) are not a shortcut.",
     "measured: 4 body variants x 5 flag sets, best 22.0%; aligned streams 98/182 equal",
     "high"),
]


def main():
    conn = sqlite3.connect(PROJ, timeout=240)
    for i in range(20):
        try:
            conn.executemany(
                "insert into finding (ts, topic, claim, evidence, confidence) values (?,?,?,?,?)",
                [(time.time(), t, c, e, k) for t, c, e, k in ROWS])
            conn.commit()
            print('wrote', len(ROWS))
            return
        except sqlite3.OperationalError as ex:
            time.sleep(20)
    print('could not write findings (database locked)')


if __name__ == '__main__':
    main()
