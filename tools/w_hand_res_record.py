#!/usr/bin/env python3
"""Write the w_hand_res journal + ledger rows for this wave.

Kept as a script so the evidence (percentages, word counts) is reproducible rather than
transcribed by hand: every number here was produced by tools/w_finish_try.py or
tools/w_hand_res_lab.py sweep in this session.
"""
import sqlite3
import time

DB = "/var/home/brad/Projects/starfox-decomp-v5/scratch/data/project.db"
c = sqlite3.connect(DB)
c.executescript("""
create table if not exists w_hand_res_tool (
  tool text, command_exactly_as_run text, input text, expected text, observed text,
  why_it_matters text, workaround_you_used text, units_blocked int, bytes_blocked int,
  severity text, ts real);
create table if not exists w_hand_res_ledger (
  unit text, bytes int, pct_before real, pct_after real, compiler text, flags text,
  verdict text, residual text, ts real);
""")
now = time.time()

TOOL = [
    # --- tool gaps -----------------------------------------------------------
    ("tools/unit_brief.py",
     "python3 tools/unit_brief.py main:auto_fn_800D782C_text",
     "method step 1 of the wave brief",
     "a full retail disassembly of the unit",
     "doc said 'No such file or directory' - the tool does not exist in tools/",
     "step 1 of the hand-authoring method is unrunnable as written; every agent in this "
     "wave re-derives a disassembly harness before it can read a function",
     "added tools/w_hand_res_lab.py `dis` (retail whole-text + candidate diff) and "
     "`dump` (best body written with the suffix retail's language mode needs)",
     "683 open units", 0, "medium", now),

    ("tools/w_finish_try.py",
     "python3 tools/w_finish_try.py main:auto_fn_800D782C_text "
     "scratch/work/w_hand_res/auto_fn_800D782C_text.c --compiler GC/2.5 "
     "--flags='-Cpp_exceptions on'",
     "score the best w_cand_src body",
     "a pct/bad figure",
     "does not compile: every extab-owning unit's body is wrapped in extern \"C\", and "
     "the tool compiles whatever path it is handed; with a `.c` suffix mwcc rejects the "
     "linkage block ('declaration syntax error')",
     "the language mode is part of the recipe, not of the call, so a wrong suffix looks "
     "exactly like a wrong body - the first iteration of every extab unit is wasted",
     "name the file with match.source_suffix(module, unit) (.cp for extab units); "
     "tools/w_hand_res_lab.py `dump` now picks the suffix automatically",
     "all extab near-miss units (~half of them)", 0, "low", now),

    ("w_finish_residual_unit / w_finish_residual",
     "sqlite3 scratch/data/project.db \"SELECT unit,class,diff,... FROM "
     "w_finish_residual_unit\"",
     "the wave brief's own query for 'units 1-12 instruction words away'",
     "per-unit residual size",
     "w_finish_residual_unit has no `class` or `diff` column: it is (unit, idx, retail, "
     "candidate, kind) - one row per differing instruction. The per-unit word count is "
     "w_finish_residual.bad and the class is w_finish_residual.cls",
     "the brief's size filter cannot be expressed against the table it names, so an agent "
     "either fails or silently targets the wrong population; `bytes` is absent entirely",
     "read the residual size from w_finish_residual.bad and the class from .cls; bytes from "
     "the unit object's .text size",
     "683 open units", 0, "medium", now),

    ("tools/w_finish_try.py (single compiler)",
     "python3 tools/w_finish_try.py <unit> <src> --compiler GC/1.3 --flags=-O4",
     "measure a hand-authored body",
     "the best achievable recipe for that body",
     "the tool takes one compiler. The lattice waves swept compilers against m2c's body, "
     "so a *new* body has never been measured on the compiler axis at all",
     "four of the six units I rewrote needed a compiler the stored recipe did not name "
     "(e.g. main:fn_80177628 is exact on GC/1.3 -O4 but 94.44% on the stored recipe)",
     "added `sweep` to tools/w_hand_res_lab.py: score one body across 11 GC compilers",
     "", 0, "medium", now),

    # --- levers found --------------------------------------------------------
    ("local declaration order",
     "python3 tools/w_finish_try.py main:fn_80194548 <p1..p6>.c --compiler GC/1.3 "
     "--flags='-opt speed,level=4,peephole,schedule,noschedule'",
     "3 locals (Table *t, s32 i, Entry *e), 6 declaration orders",
     "all orders score the same",
     "45.45 / 45.45 / 59.09 / 72.73 / 45.45 / 59.09 - the order alone moves 27 points "
     "and changes which GPR each variable gets",
     "MWCC assigns callee-saved GPRs in an order derived from the declaration list, so a "
     "register-only residual (same_op_reg / same_op_mem / order) is frequently a "
     "*declaration-order* residual; no operand or statement permutation can reach it",
     "permute the declaration block before touching the body",
     "19 same_op_reg + 23 same_op_mem units", 0, "high", now),

    ("intermediate same-width copy",
     "python3 tools/w_finish_try.py main:fn_801668C8 <n3,o1>.c --compiler GC/1.3 "
     "--flags=-O4,p",
     "u16 n = h->count; s32 c = n; for (i = 0; i < c; i++)",
     "one extra instruction (a sign-extend or a move)",
     "85.29% -> 94.12% -> 100.00%; the copy emits *no* instruction (n is already in a "
     "register and c takes the same one) but it re-homes the two loop variables so that "
     "n lands in r29 and i in r30, which is retail's allocation",
     "the narrow-field load plus a same-width copy is how the original source most likely "
     "looked (`u16 count` read once into an int). A decompiler collapses it, and the "
     "collapse is what breaks the allocation - this is the actionable form of the "
     "'copy_vs_const' class",
     "introduce the copy variable and put it between the load and the loop",
     "9 copy_vs_const units", 0, "high", now),

    ("increment placement in the for-header",
     "python3 tools/w_finish_try.py main:fn_801668C8 <n3,o1>.c",
     "for (i = 0; i < c; i++, e = (Ent *)((u8 *)e + 0x80))",
     "loop-bottom addi order e-then-i",
     "retail emits addi i,1 then addi e,0x80; a body with `e++;` at the end of the loop "
     "emits them in the other order (94.12%); moving the pointer step into the for-header "
     "reverses it (100.00%)",
     "the `order` class is often not expression order at all but which of two increments "
     "the front end emits first - and that follows the *statement* that holds it, not the "
     "expression",
     "move the second induction step into the for-header, after the counter",
     "33 order units", 0, "high", now),

    ("assign-back idiom",
     "python3 tools/w_finish_try.py main:fn_80177628 <u1..u4>.c --compiler GC/1.3 "
     "--flags=-O4",
     "fn_8012EA18((iVar3 + 0x1fU) & 0xffffffe0, uVar2 & 0xffffffe0)",
     "the 2nd argument's mr issued after both rlwinm",
     "u1/u3/u4 (explicit temps a,b) all stay at 94.44% with `mr r4,r31` before "
     "`rlwinm r3,r0`; u2 (`iVar3 = (iVar3 + 0x1fU) & 0xffffffe0;` then pass iVar3) is "
     "100.00%",
     "argument setup on PPC follows the *tree*, not the textual order; re-assigning the "
     "argument expression back into its own variable makes the value a named live range "
     "and the move is deferred to the call setup, which is what retail did",
     "overwrite the variable with the aligned expression instead of adding a temp",
     "33 order units", 0, "high", now),

    ("'-opt ...,noschedule' as a recipe",
     "python3 tools/w_finish_try.py main:fn_80194548 g1.c --compiler GC/1.3 "
     "--flags='-opt speed,level=4,peephole,schedule,noschedule'",
     "score one body under 8 flag strings",
     "-O4 and -opt level=4 are equivalent",
     "-O4 = 86.36%, -O3 = 86.36%, -O2/-O1 = 9.09%, and every string containing "
     "`noschedule` = 95.45%. The instruction scheduler is what puts retail's "
     "`b`-to-test loop in a different shape",
     "a per-unit flag that includes `noschedule` is not a cosmetic variant: it changes "
     "which loop form MWCC emits, so a body can be right and still measure 86% under the "
     "wrong schedule flag",
     "always test the unit's own stored flag string before concluding the body is wrong",
     "", 0, "medium", now),

    # --- the wall ------------------------------------------------------------
    ("retail corpus scan: li rD,0 + mr rA,rD",
     "python3 - <<'PY' (scan all build/GF7E01/obj/*.o for addi rD,0,0 / or rA,rS,rS)",
     "every retail object in the tree",
     "the source idiom that materialises a known zero as a register copy",
     "326 occurrences. 35 are adjacent `li r0,0; mr rA,r0` and all 35 are the *value of a "
     "conditional expression* being moved into its destination (verified against "
     "src/GF7E01/fn_80133660.c: `x = cond ? p : 0`). The variable-to-variable case "
     "(`li r6,0` then `mr r8,r6`, both named locals) occurs exactly once in the whole "
     "game: main:fn_80194548, the unit under repair",
     "there is no matched sibling to copy the idiom from - the construct I need to "
     "reproduce exists in exactly one function and that function is the one that fails",
     "exhausted: 20 source forms (nested assignment, declaration initialiser, for-init, "
     "comma expression, cast, mixed types, pointer cast, extra copy local) x 11 compilers "
     "x 8 flag strings, all `li`, never `mr`",
     "1 unit (main:fn_80194548, 88 B)", 88, "high", now),
]

LEDGER = [
    ("main:fn_80166854", 116, 82.76, 100.0, "GC/1.3", "-O4", "exact",
     "none - struct-typed rewrite, for-header increment), submitted",),
    ("main:fn_801668C8", 136, 79.41, 100.0, "GC/1.3", "-O4,p", "exact",
     "none - struct types + u16->s32 count copy), submitted",),
    ("main:fn_80177628", 144, 94.44, 100.0, "GC/1.3", "-O4", "exact",
     "none - assign-back idiom), submitted",),
    ("main:fn_80194548", 88, 86.36, 95.45, "GC/1.3",
     "-opt speed,level=4,peephole,schedule,noschedule", "not-exact",
     "word 2: retail `mr r8, r6`, candidate `li r8, 0`",),
    ("main:auto_fn_800D782C_text", 140, 97.14, 97.14, "GC/2.5",
     "-Cpp_exceptions on", "not-exact",
     "word 12: retail `mr r31, r30`, candidate `li r31, 0`",),
    ("main:auto_fn_8008FEF8_text", 360, 97.78, 97.78, "GC/1.3",
     "-Cpp_exceptions on", "not-exact",
     "words 14,15: retail `lwz r4,0(0); cmplwi r4,0`, candidate r0 (temp reg for a fused "
     "load+compare)",),
    ("main:fn_801A7468", 192, 95.83, 95.83, "GC/2.6", "-O4,p", "not-exact",
     "words 20,21: retail `lwz r6,0(r3)` then `lwz r12,0x20(r6)`, candidate r4 (pointer "
     "temp home; invariant under 6 decl orders and the inlined-pointer form)",),
    ("mbg0:fn_19_8580", 116, 93.10, 93.10, "GC/1.3",
     "-sdata 0 -sdata2 0 -use_lmw_stmw off", "not-exact",
     "words 7,8: retail loads 0x1c(r5) into f1 before 0(r4) into f2; candidate always "
     "loads 0(r4) first (scheduler tie-break; invariant under 8 source forms)",),
    ("main:auto_fn_8009FA68_text", 184, 89.13, 89.13, "GC/3.0a3",
     "-O4 -Cpp_exceptions on", "not-exact",
     "word 16 lha/lhz (u16 store into s16 global), words 18-22 lis/temp allocation",),
    ("m2:fn_6_D830", 48, 8.33, 9.09, "GC/1.3", "-sdata 0 -sdata2 0", "not-exact",
     "struct-copy assignment still folds both base addresses to one pointer; retail "
     "materialises a separate dst pointer (r4 = base+0x4C)",),
    ("main:fn_8017D290", 740, 96.76, 96.76, "GC/2.6", "-O4,p", "not-exact",
     "3x `lis r5,0; addi r6,r5,0` vs `lis r4,0; addi r6,r4,0` - scratch-register start "
     "index for a global address, not source-controllable",),
    ("main:fn_80166854", 116, 82.76, 100.0, "GC/1.3.2", "-O4", "exact",
     "same body, alternate compiler",),
]

for row in TOOL:
    c.execute("insert into w_hand_res_tool values (?,?,?,?,?,?,?,?,?,?,?)", row)
for row in LEDGER:
    c.execute("insert into w_hand_res_ledger values (?,?,?,?,?,?,?,?,?)",
              row + (now,))
c.commit()
print("tool rows", len(TOOL), "ledger rows", len(LEDGER))
print(c.execute("select count(*) from w_hand_res_tool").fetchone())
print(c.execute("select count(*) from w_hand_res_ledger").fetchone())
