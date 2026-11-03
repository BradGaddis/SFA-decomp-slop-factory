#!/usr/bin/env python3
"""w_rel5 ledger: record every unit this wave touched, in the project database.

`w_rel5_lane` already exists (created empty by an earlier attempt at this wave name).  The
rule for this project is that progress lives in the database, not in a file, so each touched
unit gets a row with its measured outcome and how it was found.

    python3 rel5_ledger.py            # write rows
    python3 rel5_ledger.py --print    # print the table
"""
import json
import sqlite3
import sys
import time
from pathlib import Path

PROJ = Path('/var/home/brad/Projects/starfox-decomp-v5/scratch/data/project.db')
ROWS = [
    # module, unit, how, src, pct, verdict, note
    ('m3', 'fn_7_6150', 'harvest', '/var/tmp/w_m2310/c2/r5.c', 100.0, 'exact', 'corpus'),
    ('m4', 'fn_8_16A4', 'harvest', '/var/tmp/w_m4/src/fn_8_16A4.cp', 100.0, 'exact',
     'm4-stream-read-template static inline rd32'),
    ('m4', 'fn_8_1630', 'harvest', '/var/tmp/w_m4/src/fn_8_1630.cp', 100.0, 'exact',
     'exact only with -Cpp_exceptions off (extab)'),
    ('m4', 'fn_8_20C', 'harvest', '/var/tmp/w_m4/src/fn_8_20C.cp', 100.0, 'exact',
     '-Cpp_exceptions off + pre-increment cursor'),
    ('m4', 'fn_8_4EC98', 'harvest', '/var/tmp/w_m4/src/fn_8_4EC98.cp', 100.0, 'exact',
     '-Cpp_exceptions off'),
    ('m4', 'fn_8_4ED14', 'harvest', '/var/tmp/w_m4/src/fn_8_4ED14.cp', 100.0, 'exact',
     '-Cpp_exceptions off'),
    ('m4', 'fn_8_D20', 'harvest', '/var/tmp/w_m4/src/fn_8_D20.cp', 100.0, 'exact',
     '-Cpp_exceptions off'),
    ('m4', 'fn_8_751C', 'harvest', '/var/tmp/w_m4sda/fix/fn_8_751C.c', 100.0, 'exact', 'corpus'),
    ('m4', 'fn_8_7FB8', 'harvest', '/var/tmp/w_ext6/f87fb8c.c', 100.0, 'exact', 'corpus'),
    ('mbg0', 'fn_19_349C', 'harvest', '/var/tmp/w_ext6/mbg/fn_19_349C.c', 100.0, 'exact',
     'call-forward stub'),
    ('mbg1', 'fn_20_3478', 'harvest', '/var/tmp/w_ext6/mbg/fn_20_3478.c', 100.0, 'exact', 'twin'),
    ('mbg1', 'fn_20_349C', 'harvest', '/var/tmp/w_ext6/mbg/fn_20_349C.c', 100.0, 'exact', 'twin'),
    ('mbg2', 'fn_21_3490', 'harvest', '/var/tmp/w_rel5/mbg/mbg2_3490.c', 100.0, 'exact',
     'twin; callee renamed fn_21_98C0'),
    ('mbg2', 'fn_21_34B4', 'harvest', '/var/tmp/w_ext6/mbg/fn_21_34B4.c', 100.0, 'exact', 'twin'),
    # walls, measured this wave
    ('mbg0', 'fn_19_7E60', 'authored', '/var/tmp/w_rel5/mbg/h1.c', 0.0, 'wall',
     'folded-base: retail keeps base+0x154 as a second pointer, mwcc folds all 15 words; '
     '0% at every one of 21 compilers x 11 flag sets'),
    ('mbg0', 'fn_19_98A0', 'authored', '/var/tmp/w_rel5/mbg/a1.c', 64.9, 'wall',
     'CSE of (base+0x20)+0xC80: retail emits two addi, mwcc always one; best at -O1 (-O4 45.9%)'),
    ('mbg0', 'fn_19_6FA0', 'authored', '/var/tmp/w_rel5/mbg/fn_19_6FA0.c', 71.3, 'wall',
     'stream reader: 104/143 instructions sequence-equal, same length; residual is the '
     'register homes (retail data base in r4 / bss base in r3, mwcc swaps) and the bit-test '
     'encoding (signed byte -> rlwinm rotate form, unsigned -> clrlwi)'),
    ('mbg0', 'fn_19_6600', 'survey', '', 0.0, 'wall',
     'stream-reader family member (see mbg0:fn_19_6FA0); 43 units / 52.6 KB in the slice '
     'share the 4-byte LE read pattern (>=2 rlwimi, >=3 lbz)'),
    ('m10', 'fn_13_8CAC', 'authored', '/var/tmp/w_rel5/m10/f6.c', 45.8, 'wall',
     'base rematerialised instead of kept in r31 + prologue lis placement'),
    ('m2', 'fn_6_CF40', 'authored', '/var/tmp/w_rel5/m2/fn_6_CF40.c', 21.4, 'wall',
     'jump-table unit; body is right (identical case blocks) but mwcc gives i/e swapped '
     'homes (r28/r29); -opt noloop required to stop case-constant hoisting'),
]


def main():
    conn = sqlite3.connect(PROJ, timeout=180)
    conn.executescript("""
    create table if not exists w_rel5_lane (
      ts real, module text, unit text, bytes int, how text, src text,
      pct real, verdict text, note text);
    """)
    db = sqlite3.connect(PROJ, timeout=180)
    sizes = {(m, n): t for m, n, t in db.execute("select module,name,text_size from unit")}
    for i in range(10):
        try:
            conn.execute("delete from w_rel5_lane")
            rows = [(time.time(), m, u, sizes.get((m, u), 0), how, s, pct, v, n)
                    for m, u, how, s, pct, v, n in ROWS]
            conn.executemany("insert into w_rel5_lane values (?,?,?,?,?,?,?,?,?)", rows)
            conn.commit()
            break
        except sqlite3.OperationalError:
            time.sleep(15)
    if '--print' in sys.argv:
        for r in conn.execute("select module,unit,bytes,pct,verdict,how from w_rel5_lane "
                              "order by verdict,module,unit"):
            print(r)
        print('exact bytes', conn.execute(
            "select sum(bytes) from w_rel5_lane where verdict='exact'").fetchone()[0])


if __name__ == '__main__':
    main()
