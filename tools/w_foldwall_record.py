#!/usr/bin/env python3
"""Record the w_foldwall measurements and findings in the project database.

    python3 tools/w_foldwall_record.py

Measurements live in `scratch/work/w_foldwall/probe.db` (one row per source x compiler x
flagset, keyed by unit). This tool rolls the class-A and class-B conclusions into the project
database so the next wave reads them instead of re-running the sweeps.
"""
from __future__ import annotations

import sqlite3
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
PROBE = ROOT / "scratch" / "work" / "w_foldwall" / "probe.db"

SCHEMA = """
create table if not exists w_foldwall_try (
  ts real, klass text, unit text, construct text, compiler text, flags text,
  src text, pct real, bytes int, retail_bytes int, exact int, note text);
create table if not exists w_foldwall_finding (
  klass text, claim text, evidence text, exact_units text, open_residual text, ts real);
"""

ROWS = [
    # klass, unit, construct, compiler, flags, src, pct, bytes, retail, exact, note
    ("B", "main:fn_801BBB6C",
     "dead store of a constant feeding a folded `if`: a=0; if(a){return 0;} r=0; return r<0;",
     "GC/1.3", "-O1,p", "scratch/work/w_foldwall/auth/fn_801BBB6C.c", 100.0, 20, 20, 1,
     "unit_sections: sections match, relocations equal, symbols equal - submitted"),
    ("B", "main:fn_801BBB6C",
     "same construct, literal `while(0)` / `for(;0;)` instead of the folded local",
     "GC/1.3", "-O1,p", "scratch/work/w_foldwall/src/u_u01.c", 20.0, 12, 20, 0,
     "loop is deleted outright: no dead block survives"),
    ("B", "main:fn_801BBB6C",
     "-O4 of the same body", "GC/1.3", "-O4,p",
     "scratch/work/w_foldwall/vN/n01.c", 20.0, 8, 20, 0,
     "constant folding removes the whole construct above -O1"),
    ("B", "main:auto_fn_800EB480_text",
     "if(a){v=-1;} a=1; then store v", "GC/1.3", "-O1,p",
     "scratch/work/w_foldwall/vC3/f05.c", 50.0, 32, 32, 0,
     "size exact; retail has no li/cmpwi for `a` at all, candidate keeps li r3,1 + cmpwi"),
    ("B", "main:auto_fn_800EB480_text",
     "if(!a){v=-1;} with a=0", "GC/1.3", "-O1,p",
     "scratch/work/w_foldwall/vC5/h01.c", 12.5, 24, 32, 0,
     "!a keeps the compare; only the false direction folds to a bare b"),
    ("B", "main:auto_fn_800EB480_text",
     "if(a){goto L;} v=-1; L: store v", "GC/1.3", "-O1,p",
     "scratch/work/w_foldwall/vC6/k01.c", 11.1, 36, 32, 0,
     "goto keeps the dead-block branch but adds the init block"),
    ("B", "main:auto_fn_800EB480_text",
     "while(a){v=-1;} a=0; store v", "GC/1.3", "-O1,p",
     "scratch/work/w_foldwall/vC4/g05.c", 30.0, 40, 32, 0,
     "loop keeps a test+back edge retail does not have"),
    ("A", "main:fn_80194548",
     "off = i (copy) at -O1", "GC/1.3", "-O1,p",
     "scratch/work/w_foldwall/src/a_94548_v5.c", 36.4, 88, 88, 0,
     "retail's `mr r8,r6` reproduced; residual is register home (r6/r7/r8/r9 vs r7/r5/r8/r6)"),
    ("A", "main:fn_80194548",
     "off = 0 at -O1", "GC/1.3", "-O1,p",
     "scratch/work/w_foldwall/src/a_94548_off0.c", 0.0, 88, 88, 0,
     "`li r8,0` - proves the mr needs the source copy, not just the lower opt level"),
    ("A", "main:fn_80194548",
     "off = i at -O4", "GC/1.3", "-O4,p",
     "scratch/work/w_foldwall/src/a_94548_v1.c", 0.0, 88, 88, 0,
     "`li r8,0` - -O4 folds the copy away"),
    ("A", "main:fn_801DB8F8",
     "i = z (copy) + do/while loop at -O1", "GC/1.3", "-O1,p",
     "scratch/work/w_foldwall/vDB8F8/d_do.c", 53.3, 120, 120, 0,
     "retail `mr r30,r31` and retail's pre-test-free loop; residual is r29/r31 swapped"),
    ("A", "main:fn_801DB8F8",
     "literal 0 for the stores, i = 0", "GC/1.3", "-O1,p",
     "scratch/work/w_foldwall/vDB8F8/d_do0.c", 0.0, 160, 120, 0,
     "no constant CSE: MWCC rematerialises li per store, so z must be a real local"),
    ("A", "main:fn_801DB8F8",
     "for (i = z; ...) loop instead of do/while", "GC/1.3", "-O1,p",
     "scratch/work/w_foldwall/vDB8F8/d_for.c", 25.8, 124, 120, 0,
     "for emits a pre-test `b` retail does not have"),
]

FINDINGS = [
    ("w_foldwall-classA",
     "The `li`-vs-`mr` wall on the constant-copy units is two independent facts, not a "
     "declarator spelling: (1) the unit is built at -O1, not the unregistered -O4 default, and "
     "(2) retail's copy is a real source copy between two locals. At -O1 `off = i` emits "
     "`mr r8,r6` and `i = z` emits `mr r30,r31`; at -O1 with `off = 0` MWCC emits `li r8,0`, and "
     "at -O4 even the copy folds to `li`. Both units now match retail's byte count exactly and "
     "differ only in register homes.",
     "probe.db: unit=main:fn_80194548 (/a_94548_v5.c -O1 = mr r8,r6), "
     "(/a_94548_off0.c -O1 = li r8,0), (v1 -O4 = li r8,0); unit=main:fn_801DB8F8 "
     "(vDB8F8/d_do.c -O1 = 120/120 B, mr r30,r31), (d_do0.c -O1 = 160 B, li per store), "
     "(d_for.c -O1 = 124 B, extra pre-test branch). 17 units in config/GF7E01/unit_flags.json "
     "already carry -O1,p and 54 carry -O2,p, so the recipe is a measured value, not a guess.",
     "",
     "main:fn_80194548 residual: retail li r6,0 / lwz r7,0(0) / mr r8,r6 / li r4,-1 vs "
     "candidate li r7,0 / lwz r5,0(0) / li r9,-1 / mr r8,r7 (i, tbl, off, v, e = "
     "r6,r7,r8,r4,r9 vs r7,r5,r8,r9,r6). main:fn_801DB8F8 residual: n and z swap r29/r31, "
     "everything else identical. main:auto_fn_800D782C_text additionally owns .extab/.extabindex, "
     "so it needs a C++ source with a cleanup handler before it can be measured."),
    ("w_foldwall-classB",
     "The dead block `b L1; b L2; L1:` / `b L; blr; L:` is emitted when a local is assigned a "
     "constant and then used only as an `if` condition: the store and the compare are "
     "constant-propagated away, leaving the branch with no condition, but MWCC keeps the "
     "then-block as an unreachable block. `fn_801BBB6C` installs byte-exactly (GC/1.3 -O1) as "
     "`a = 0; if (a) { return 0; } r = 0; return r < 0;` - 20/20 bytes, sections, relocations "
     "and symbols all equal. A literal `if (0)` / `while (0)` does NOT work: the whole construct "
     "is deleted. Above -O1 the construct folds away entirely.",
     "unit_sections.py main:fn_801BBB6C ... -O1,p -> sections match (100.00%); relocations "
     "equal; defined symbols equal. 304 enumerated shapes (tools/w_foldwall_genb.py vB) + 25 "
     "loop shapes (vL) + 18 goto/switch shapes (u_) produce no other exact match; only the "
     "dead-store-plus-folded-test form does. In-tree witnesses for the redundant-branch family: "
     "src/GF7E01/__init_cpp.c (`for (destructor = _dtors; *destructor; destructor++)`) emits "
     "`b 20; b 24; b 34`, and __OSMaskInterrupts.c (`while (mask)`) emits `b 48; b 4c; b 58` - "
     "MWCC keeps block-boundary branches at loop headers.",
     "main:fn_801BBB6C",
     "auto_fn_800EB480_text / auto_fn_800D3814_text / auto_fn_800E86E4_text are not closed. "
     "Retail needs `b X; b Y` where Y = X+4: block X is taken and sets a value, block Y is dead "
     "and skips it. Best measured is vC3/f05.c at -O1 (32/32 bytes, 50%): "
     "`A = 0; a = 1; if (a) { v = -1; } A.f4 = v;` - residual `li r3,1` + `cmpwi r3,0` where "
     "retail has a bare `b`. Every spelling that removes the compare (`a = 0`, `if (!a)`, "
     "`goto`) either deletes the dead block or reverses which branch is dead. 34 shapes tried "
     "(vC, vC2..vC6). Also untested: the units own .ctors, so the faithful source may be a C++ "
     "global constructor rather than a C function."),
]


def main() -> int:
    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)
    ts = time.time()
    conn.executemany(
        "insert into w_foldwall_try values (?,?,?,?,?,?,?,?,?,?,?,?)",
        [(ts, *r) for r in ROWS])
    conn.executemany(
        "insert into w_foldwall_finding values (?,?,?,?,?,?)",
        [(k, c, e, x, o, ts) for k, c, e, x, o in FINDINGS])
    # the project-wide findings table is the deliverable surface
    for k, c, e, x, o in FINDINGS:
        conn.execute(
            "insert into finding (ts, topic, claim, evidence, confidence) values (?,?,?,?,?)",
            (ts, k, c, e + (f" | exact: {x}" if x else "") + (f" | open: {o}" if o else ""),
             "high" if "installs" in c or "install" in c else "medium"))
    conn.commit()
    n = conn.execute("select count(*) from w_foldwall_try").fetchone()[0]
    print(f"recorded {len(ROWS)} rows, {n} total w_foldwall_try, {len(FINDINGS)} findings")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
