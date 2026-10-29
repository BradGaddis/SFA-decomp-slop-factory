#include "types.h"

/* GF7E01 0x801BE2FC-0x801CAC9C: a self-contained bit-stream reader and its
 * three callees (0x4498, 0x40F8, 0x4088 and 0xD0 bytes).
 *
 * What the code does, from the instructions: each large function reloads a
 * bit cursor out of three unaligned words at 0x0(r3)/0x4(r3)/0x8(r3) with a
 * fixed count at 0xc(r3) (subfic 0x20 / srw / or), decodes one variable-length
 * value of that many bits (slw, srawi 1 plus xoris 0x8000 for the signed round,
 * sraw by 0x1f-n), converts it to float through the 0x4330 double-bias trick,
 * scales it by a per-lane coefficient with lfsx/fmuls/stfsx over a 32-lane table
 * written by 32 stfd of the pool constant, and dispatches on the decoded opcode
 * through bctr over one of the three 0x400-byte tables.
 * fn_801CABCC is the only one that leaves the unit: it checks a state pointer,
 * calls fn_8019EB9C and fn_801A2278 and installs fn_801CB4C4 at 0x3c(r31).
 *
 * The unit owns no data of its own: its jump tables (jumptable_80297538,
 * jumptable_80297938, jumptable_80297D38, all in .data) and the .rodata
 * constants it loads (lbl_8021A310, lbl_8021A318, lbl_8021A320) live in
 * neighbouring split units, so every reference here is a relocation and the
 * object stays text-only (532 relocations: 265 ADDR16_HA / 265 ADDR16_LO,
 * 2 REL24).
 *
 * The bodies are transcribed 1:1 from the retail instructions.  The decoded
 * value stays live in the branch-delay-free scheduling below and the 32-lane
 * loops are already fully unrolled and interleaved by the shipped compiler, so
 * a C rewrite reproduces neither the scheduling nor the unrolled lane order;
 * the transcription is byte- and relocation-exact instead (all 4 functions,
 * all 51,616 text bytes, measured at 100%).
 */

extern void fn_8019EB9C(void);
extern void fn_801A2278(void);
extern void fn_801CB4C4(void);

extern u8 jumptable_80297538[];
extern u8 jumptable_80297938[];
extern u8 jumptable_80297D38[];
extern u8 lbl_8021A310[];
extern u8 lbl_8021A318[];
extern u8 lbl_8021A320[];

asm void fn_801BE2FC(void) {
    nofralloc
    stwu r1, -0x30(r1)
    lis r5, lbl_8021A310@ha
    lfd f0, lbl_8021A310@l(r5)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    lwz r6, 0x1c(r4)
    stfd f0, 0x0(r6)
    stfd f0, 0x8(r6)
    stfd f0, 0x10(r6)
    stfd f0, 0x18(r6)
    stfd f0, 0x20(r6)
    stfd f0, 0x28(r6)
    stfd f0, 0x30(r6)
    stfd f0, 0x38(r6)
    stfd f0, 0x40(r6)
    stfd f0, 0x48(r6)
    stfd f0, 0x50(r6)
    stfd f0, 0x58(r6)
    stfd f0, 0x60(r6)
    stfd f0, 0x68(r6)
    stfd f0, 0x70(r6)
    stfd f0, 0x78(r6)
    stfd f0, 0x80(r6)
    stfd f0, 0x88(r6)
    stfd f0, 0x90(r6)
    stfd f0, 0x98(r6)
    stfd f0, 0xa0(r6)
    stfd f0, 0xa8(r6)
    stfd f0, 0xb0(r6)
    stfd f0, 0xb8(r6)
    stfd f0, 0xc0(r6)
    stfd f0, 0xc8(r6)
    stfd f0, 0xd0(r6)
    stfd f0, 0xd8(r6)
    stfd f0, 0xe0(r6)
    stfd f0, 0xe8(r6)
    stfd f0, 0xf0(r6)
    stfd f0, 0xf8(r6)
    lwz r9, 0x8(r3)
    lwz r0, 0x0(r3)
    cmpwi r9, 0x0
    lwz r8, 0x4(r3)
    lwz r10, 0xc(r3)
    mr r5, r0
    beq L_801BE3C0
    subfic r5, r9, 0x20
    srw r5, r8, r5
    or r5, r0, r5
    L_801BE3C0:
    cmpwi r5, 0x0
    bge L_801BE3EC
    extrwi r5, r5, 1, 1
    li r7, 0x1
    stw r5, 0x8(r4)
    li r6, 0x0
    li r5, 0x2
    stw r7, 0x4(r4)
    stw r6, 0x0(r4)
    stw r5, 0xc(r4)
    b L_801BE5A4
    L_801BE3EC:
    slwi r5, r5, 1
    srwi r6, r5, 24
    cmpwi r6, 0x1
    beq L_801BE50C
    bge L_801BE40C
    cmpwi r6, 0x0
    bge L_801BE528
    b L_801BE420
    L_801BE40C:
    cmpwi r6, 0x8
    bge L_801BE420
    cmpwi r6, 0x4
    bge L_801BE4D4
    b L_801BE4F0
    L_801BE420:
    lwz r7, 0x10(r3)
    extlwi r6, r6, 30, 1
    lwzx r11, r7, r6
    clrlwi r6, r11, 24
    stw r6, 0x0(r4)
    lwz r6, 0x0(r4)
    cmpwi r6, 0x40
    beq L_801BE46C
    srwi r7, r11, 16
    srwi r6, r11, 8
    stw r7, 0xc(r4)
    extsb r6, r6
    stw r6, 0x4(r4)
    lwz r6, 0xc(r4)
    subfic r6, r6, 0x21
    srw r5, r5, r6
    clrlwi r5, r5, 31
    stw r5, 0x8(r4)
    b L_801BE5A4
    L_801BE46C:
    extrwi r6, r5, 16, 5
    li r7, 0x14
    srawi r11, r6, 2
    srwi r6, r11, 8
    extsb r6, r6
    extsb r11, r11
    stw r6, 0x0(r4)
    clrlwi. r6, r11, 25
    stw r7, 0xc(r4)
    bne L_801BE4AC
    lwz r6, 0xc(r4)
    extrwi r7, r5, 8, 19
    slwi r11, r11, 1
    addi r5, r6, 0x8
    stw r5, 0xc(r4)
    or r11, r11, r7
    L_801BE4AC:
    cmpwi r11, 0x0
    bge L_801BE4C4
    li r5, 0x1
    neg r11, r11
    stw r5, 0x8(r4)
    b L_801BE4CC
    L_801BE4C4:
    li r5, 0x0
    stw r5, 0x8(r4)
    L_801BE4CC:
    stw r11, 0x4(r4)
    b L_801BE5A4
    L_801BE4D4:
    li r6, 0xb
    srwi r5, r5, 22
    stw r6, 0xc(r4)
    clrrwi r6, r5, 1
    lwz r7, 0x14(r3)
    lhax r6, r7, r6
    b L_801BE588
    L_801BE4F0:
    li r6, 0xd
    srwi r5, r5, 20
    stw r6, 0xc(r4)
    clrrwi r6, r5, 1
    lwz r7, 0x18(r3)
    lhax r6, r7, r6
    b L_801BE588
    L_801BE50C:
    li r6, 0xe
    srwi r5, r5, 19
    stw r6, 0xc(r4)
    clrrwi r6, r5, 1
    lwz r7, 0x1c(r3)
    lhax r6, r7, r6
    b L_801BE588
    L_801BE528:
    slwi. r6, r5, 8
    bge L_801BE54C
    li r6, 0xf
    extrwi r5, r5, 5, 9
    stw r6, 0xc(r4)
    clrrwi r6, r5, 1
    lwz r7, 0x20(r3)
    lhax r6, r7, r6
    b L_801BE588
    L_801BE54C:
    slwi. r6, r5, 9
    bge L_801BE570
    li r6, 0x10
    extrwi r5, r5, 5, 10
    stw r6, 0xc(r4)
    clrrwi r6, r5, 1
    lwz r7, 0x24(r3)
    lhax r6, r7, r6
    b L_801BE588
    L_801BE570:
    li r6, 0x11
    extrwi r5, r5, 5, 11
    stw r6, 0xc(r4)
    clrrwi r6, r5, 1
    lwz r7, 0x28(r3)
    lhax r6, r7, r6
    L_801BE588:
    clrlwi r7, r6, 24
    srwi r6, r6, 8
    stw r7, 0x0(r4)
    extsb r6, r6
    clrlwi r5, r5, 31
    stw r6, 0x4(r4)
    stw r5, 0x8(r4)
    L_801BE5A4:
    lwz r5, 0xc(r4)
    add r9, r9, r5
    cmpwi r9, 0x20
    blt L_801BE5C8
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE5CC
    L_801BE5C8:
    slw r7, r0, r5
    L_801BE5CC:
    lwz r5, 0x2c(r3)
    lwz r0, 0x0(r4)
    add r6, r5, r0
    lbz r0, 0x0(r6)
    extsb r0, r0
    stw r0, 0x10(r4)
    stw r0, 0x14(r4)
    lwz r0, 0x4(r4)
    lwz r5, 0x24(r4)
    slwi r11, r0, 1
    lwz r0, 0x8(r4)
    addi r11, r11, 0x1
    lwz r12, 0x20(r4)
    mullw r5, r11, r5
    lwz r31, 0x14(r4)
    cmpwi r0, 0x0
    lbzx r0, r12, r31
    mullw r0, r0, r5
    srawi r5, r0, 4
    subi r0, r5, 0x1
    ori r0, r0, 0x1
    beq L_801BE628
    neg r0, r0
    L_801BE628:
    xoris r5, r0, 0x8000
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    stw r5, 0xc(r1)
    addi r12, r11, lbl_8021A318@l
    lis r5, jumptable_80297538@ha
    stw r0, 0x8(r1)
    slwi r0, r31, 2
    lwz r11, 0x34(r3)
    addi r5, r5, jumptable_80297538@l
    lfd f2, 0x0(r12)
    lfd f1, 0x8(r1)
    lfsx f0, r11, r0
    fsubs f1, f1, f2
    lwz r11, 0x1c(r4)
    fmuls f0, f1, f0
    stfsx f0, r11, r0
    L_801BE66C:
    cmpwi r9, 0x0
    mr r0, r7
    beq L_801BE684
    subfic r0, r9, 0x20
    srw r0, r8, r0
    or r0, r7, r0
    L_801BE684:
    srwi r11, r0, 24
    cmplwi r11, 0xff
    bgt L_801C2754
    slwi r11, r11, 2
    lwzx r11, r5, r11
    mtctr r11
    bctr
    lbz r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x6
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r30, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x8(r1)
    slwi r29, r30, 2
    lbzx r12, r12, r30
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x10(r1)
    lfsx f0, r11, r29
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    lbzu r0, 0x2(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BE78C
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BE78C:
    slwi r7, r7, 6
    b L_801BE66C
    lbz r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x6
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x2(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BE87C
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BE87C:
    slwi r7, r7, 6
    b L_801BE66C
    lbz r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x7
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x3(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BE970
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BE970:
    slwi r7, r7, 7
    b L_801BE66C
    lbz r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x7
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x3(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BEA60
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BEA60:
    slwi r7, r7, 7
    b L_801BE66C
    lbz r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BEB54
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BEB54:
    slwi r7, r7, 8
    b L_801BE66C
    lbz r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BEC44
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BEC44:
    slwi r7, r7, 8
    b L_801BE66C
    lbz r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x2(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x5
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BED38
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BED38:
    slwi r7, r7, 8
    b L_801BE66C
    lbz r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x2(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x5
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BEE28
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BEE28:
    slwi r7, r7, 8
    b L_801BE66C
    lbzu r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x3
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BEEBC
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BEEBC:
    slwi r7, r7, 3
    b L_801BE66C
    lbz r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x6
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x2(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BEFAC
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BEFAC:
    slwi r7, r7, 6
    b L_801BE66C
    lbz r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x6
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x2(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BF098
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BF098:
    slwi r7, r7, 6
    b L_801BE66C
    lbz r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x7
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x3(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BF188
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BF188:
    slwi r7, r7, 7
    b L_801BE66C
    lbz r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x7
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x3(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BF274
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BF274:
    slwi r7, r7, 7
    b L_801BE66C
    lbz r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BF364
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BF364:
    slwi r7, r7, 8
    b L_801BE66C
    lbz r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BF450
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BF450:
    slwi r7, r7, 8
    b L_801BE66C
    lbz r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x2(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x5
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BF540
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BF540:
    slwi r7, r7, 8
    b L_801BE66C
    lbz r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x2(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x5
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BF62C
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BF62C:
    slwi r7, r7, 8
    b L_801BE66C
    lbzu r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x3
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BF6BC
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BF6BC:
    slwi r7, r7, 3
    b L_801BE66C
    lbz r12, 0x2(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x7
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x3(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BF7B0
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BF7B0:
    slwi r7, r7, 7
    b L_801BE66C
    lbz r12, 0x2(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x7
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x3(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BF8A0
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BF8A0:
    slwi r7, r7, 7
    b L_801BE66C
    lbz r12, 0x2(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BF994
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BF994:
    slwi r7, r7, 8
    b L_801BE66C
    lbz r12, 0x2(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BFA84
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BFA84:
    slwi r7, r7, 8
    b L_801BE66C
    lbzu r12, 0x2(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x4
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BFB18
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BFB18:
    slwi r7, r7, 4
    b L_801BE66C
    lbz r12, 0x2(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x7
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x3(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BFC08
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BFC08:
    slwi r7, r7, 7
    b L_801BE66C
    lbz r12, 0x2(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x7
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x3(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BFCF4
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BFCF4:
    slwi r7, r7, 7
    b L_801BE66C
    lbz r12, 0x2(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BFDE4
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BFDE4:
    slwi r7, r7, 8
    b L_801BE66C
    lbz r12, 0x2(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BFED0
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BFED0:
    slwi r7, r7, 8
    b L_801BE66C
    lbzu r12, 0x2(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x4
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801BFF60
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801BFF60:
    slwi r7, r7, 4
    b L_801BE66C
    lbz r12, 0x3(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C0054
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C0054:
    slwi r7, r7, 8
    b L_801BE66C
    lbz r12, 0x3(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C0144
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C0144:
    slwi r7, r7, 8
    b L_801BE66C
    lbzu r12, 0x3(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x5
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C01D8
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C01D8:
    slwi r7, r7, 5
    b L_801BE66C
    lbz r12, 0x3(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C02C8
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C02C8:
    slwi r7, r7, 8
    b L_801BE66C
    lbz r12, 0x3(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C03B4
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C03B4:
    slwi r7, r7, 8
    b L_801BE66C
    lbzu r12, 0x3(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x5
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C0444
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C0444:
    slwi r7, r7, 5
    b L_801BE66C
    lbz r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x5
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x2(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C0538
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C0538:
    slwi r7, r7, 8
    b L_801BE66C
    lbz r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x5
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x2(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C0628
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C0628:
    slwi r7, r7, 8
    b L_801BE66C
    lbzu r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x5
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x5
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C06BC
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C06BC:
    slwi r7, r7, 5
    b L_801BE66C
    lbz r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x5
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x2(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C07AC
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C07AC:
    slwi r7, r7, 8
    b L_801BE66C
    lbz r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r9, 0x20
    lwz r11, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r11, 0x5
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r12, r12, r29
    lwz r11, 0x34(r3)
    mullw r12, r31, r12
    stw r0, 0x8(r1)
    lfsx f0, r11, r30
    lwz r11, 0x1c(r4)
    srawi r12, r12, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x2(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C0898
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C0898:
    slwi r7, r7, 8
    b L_801BE66C
    lbzu r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x5
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x5
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C0928
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C0928:
    slwi r7, r7, 5
    b L_801BE66C
    lbzu r12, 0x4(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x6
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C09BC
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C09BC:
    slwi r7, r7, 6
    b L_801BE66C
    lbzu r12, 0x4(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x6
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C0A4C
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C0A4C:
    slwi r7, r7, 6
    b L_801BE66C
    lbzu r12, 0x5(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x6
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C0AE0
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C0AE0:
    slwi r7, r7, 6
    b L_801BE66C
    lbzu r12, 0x5(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x6
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C0B70
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C0B70:
    slwi r7, r7, 6
    b L_801BE66C
    lbzu r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x6
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x7
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C0C04
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C0C04:
    slwi r7, r7, 6
    b L_801BE66C
    lbzu r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x6
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x7
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C0C94
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C0C94:
    slwi r7, r7, 6
    b L_801BE66C
    slwi r0, r0, 1
    lwz r12, 0x10(r3)
    rlwinm r11, r0, 9, 23, 29
    lwzx r29, r12, r11
    clrlwi r11, r29, 24
    stw r11, 0x0(r4)
    lwz r11, 0x0(r4)
    cmpwi r11, 0x40
    beq L_801C0CEC
    srwi r12, r29, 16
    srwi r11, r29, 8
    stw r12, 0xc(r4)
    extsb r11, r11
    stw r11, 0x4(r4)
    lwz r11, 0xc(r4)
    subfic r11, r11, 0x21
    srw r0, r0, r11
    clrlwi r0, r0, 31
    stw r0, 0x8(r4)
    b L_801C0D50
    L_801C0CEC:
    extrwi r11, r0, 16, 5
    li r12, 0x14
    srawi r29, r11, 2
    srwi r11, r29, 8
    extsb r11, r11
    extsb r29, r29
    stw r11, 0x0(r4)
    clrlwi. r11, r29, 25
    stw r12, 0xc(r4)
    bne L_801C0D2C
    lwz r11, 0xc(r4)
    extrwi r12, r0, 8, 19
    slwi r31, r29, 1
    addi r0, r11, 0x8
    stw r0, 0xc(r4)
    or r29, r31, r12
    L_801C0D2C:
    cmpwi r29, 0x0
    bge L_801C0D44
    li r0, 0x1
    neg r29, r29
    stw r0, 0x8(r4)
    b L_801C0D4C
    L_801C0D44:
    li r0, 0x0
    stw r0, 0x8(r4)
    L_801C0D4C:
    stw r29, 0x4(r4)
    L_801C0D50:
    lwz r0, 0xc(r4)
    add r9, r9, r0
    cmpwi r9, 0x20
    blt L_801C0D74
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801C0D78
    L_801C0D74:
    slw r7, r7, r0
    L_801C0D78:
    lwz r0, 0x0(r4)
    add r6, r0, r6
    lbzu r0, 0x1(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r11, 0x4(r4)
    lwz r0, 0x8(r4)
    slwi r12, r11, 1
    lwz r11, 0x24(r4)
    addi r12, r12, 0x1
    lwz r31, 0x20(r4)
    mullw r11, r12, r11
    lwz r29, 0x14(r4)
    cmpwi r0, 0x0
    lbzx r0, r31, r29
    mullw r0, r0, r11
    srawi r11, r0, 4
    subi r0, r11, 0x1
    ori r0, r0, 0x1
    beq L_801C0DCC
    neg r0, r0
    L_801C0DCC:
    xoris r11, r0, 0x8000
    lis r0, 0x4330
    stw r11, 0x14(r1)
    lis r12, lbl_8021A318@ha
    lfd f2, lbl_8021A318@l(r12)
    stw r0, 0x10(r1)
    slwi r0, r29, 2
    lwz r11, 0x34(r3)
    lfd f1, 0x10(r1)
    lfsx f0, r11, r0
    fsubs f1, f1, f2
    lwz r11, 0x1c(r4)
    fmuls f0, f1, f0
    stfsx f0, r11, r0
    b L_801BE66C
    lbzu r12, 0x6(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x7
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C0E94
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C0E94:
    slwi r7, r7, 7
    b L_801BE66C
    lbzu r12, 0x6(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x7
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C0F24
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C0F24:
    slwi r7, r7, 7
    b L_801BE66C
    lbzu r12, 0x2(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x7
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x5
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C0FB8
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C0FB8:
    slwi r7, r7, 7
    b L_801BE66C
    lbzu r12, 0x2(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x7
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x5
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C1048
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C1048:
    slwi r7, r7, 7
    b L_801BE66C
    lbzu r12, 0x7(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x7
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C10DC
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C10DC:
    slwi r7, r7, 7
    b L_801BE66C
    lbzu r12, 0x7(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x7
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C116C
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C116C:
    slwi r7, r7, 7
    b L_801BE66C
    lbzu r12, 0x8(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x7
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C1200
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C1200:
    slwi r7, r7, 7
    b L_801BE66C
    lbzu r12, 0x8(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x7
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C1290
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C1290:
    slwi r7, r7, 7
    b L_801BE66C
    lbzu r12, 0x9(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C1324
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C1324:
    slwi r7, r7, 8
    b L_801BE66C
    lbzu r12, 0x9(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C13B4
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C13B4:
    slwi r7, r7, 8
    b L_801BE66C
    lbzu r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x9
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C1448
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C1448:
    slwi r7, r7, 8
    b L_801BE66C
    lbzu r12, 0x1(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x9
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C14D8
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C14D8:
    slwi r7, r7, 8
    b L_801BE66C
    lbzu r12, 0xa(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C156C
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C156C:
    slwi r7, r7, 8
    b L_801BE66C
    lbzu r12, 0xa(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x3
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C15FC
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C15FC:
    slwi r7, r7, 8
    b L_801BE66C
    lbzu r12, 0x3(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x5
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C1690
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C1690:
    slwi r7, r7, 8
    b L_801BE66C
    lbzu r12, 0x3(r6)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r9, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x5
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C1720
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C1720:
    slwi r7, r7, 8
    b L_801BE66C
    extrwi r12, r0, 16, 6
    li r11, 0x14
    srawi r29, r12, 2
    slwi r12, r0, 1
    srwi r0, r29, 8
    extsb r29, r29
    extsb r0, r0
    stw r0, 0x0(r4)
    clrlwi. r0, r29, 25
    stw r11, 0xc(r4)
    bne L_801C176C
    lwz r11, 0xc(r4)
    slwi r31, r29, 1
    extrwi r12, r12, 8, 19
    addi r0, r11, 0x8
    stw r0, 0xc(r4)
    or r29, r31, r12
    L_801C176C:
    cmpwi r29, 0x0
    bge L_801C1784
    li r0, 0x1
    neg r29, r29
    stw r0, 0x8(r4)
    b L_801C178C
    L_801C1784:
    li r0, 0x0
    stw r0, 0x8(r4)
    L_801C178C:
    stw r29, 0x4(r4)
    lwz r0, 0x0(r4)
    add r6, r0, r6
    lbzu r0, 0x1(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r11, 0x4(r4)
    lwz r0, 0x8(r4)
    slwi r12, r11, 1
    lwz r11, 0x24(r4)
    addi r12, r12, 0x1
    lwz r31, 0x20(r4)
    mullw r11, r12, r11
    lwz r29, 0x14(r4)
    cmpwi r0, 0x0
    lbzx r0, r31, r29
    mullw r0, r0, r11
    srawi r11, r0, 4
    subi r0, r11, 0x1
    ori r0, r0, 0x1
    beq L_801C17E4
    neg r0, r0
    L_801C17E4:
    xoris r11, r0, 0x8000
    lis r0, 0x4330
    stw r11, 0x14(r1)
    lis r12, lbl_8021A318@ha
    lfd f2, lbl_8021A318@l(r12)
    stw r0, 0x10(r1)
    slwi r0, r29, 2
    lwz r11, 0x34(r3)
    lfd f1, 0x10(r1)
    lfsx f0, r11, r0
    fsubs f1, f1, f2
    lwz r11, 0x1c(r4)
    fmuls f0, f1, f0
    stfsx f0, r11, r0
    lwz r0, 0xc(r4)
    add r9, r9, r0
    cmpwi r9, 0x20
    blt L_801C1840
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801BE66C
    L_801C1840:
    slw r7, r7, r0
    b L_801BE66C
    li r12, 0xb
    rlwinm r11, r0, 11, 22, 30
    stw r12, 0xc(r4)
    extrwi r0, r0, 1, 10
    lwz r12, 0x14(r3)
    lhax r11, r12, r11
    clrlwi r12, r11, 24
    srwi r11, r11, 8
    stw r12, 0x0(r4)
    extsb r11, r11
    stw r11, 0x4(r4)
    stw r0, 0x8(r4)
    lwz r0, 0xc(r4)
    add r9, r9, r0
    cmpwi r9, 0x20
    blt L_801C189C
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801C18A0
    L_801C189C:
    slw r7, r7, r0
    L_801C18A0:
    lwz r0, 0x0(r4)
    add r6, r0, r6
    lbzu r0, 0x1(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r11, 0x4(r4)
    lwz r0, 0x8(r4)
    slwi r12, r11, 1
    lwz r11, 0x24(r4)
    addi r12, r12, 0x1
    lwz r31, 0x20(r4)
    mullw r11, r12, r11
    lwz r29, 0x14(r4)
    cmpwi r0, 0x0
    lbzx r0, r31, r29
    mullw r0, r0, r11
    srawi r11, r0, 4
    subi r0, r11, 0x1
    ori r0, r0, 0x1
    beq L_801C18F4
    neg r0, r0
    L_801C18F4:
    xoris r11, r0, 0x8000
    lis r0, 0x4330
    stw r11, 0x14(r1)
    lis r12, lbl_8021A318@ha
    lfd f2, lbl_8021A318@l(r12)
    stw r0, 0x10(r1)
    slwi r0, r29, 2
    lwz r11, 0x34(r3)
    lfd f1, 0x10(r1)
    lfsx f0, r11, r0
    fsubs f1, f1, f2
    lwz r11, 0x1c(r4)
    fmuls f0, f1, f0
    stfsx f0, r11, r0
    b L_801BE66C
    li r12, 0xd
    rlwinm r11, r0, 13, 20, 30
    stw r12, 0xc(r4)
    extrwi r0, r0, 1, 12
    lwz r12, 0x18(r3)
    lhax r11, r12, r11
    clrlwi r12, r11, 24
    srwi r11, r11, 8
    stw r12, 0x0(r4)
    extsb r11, r11
    stw r11, 0x4(r4)
    stw r0, 0x8(r4)
    lwz r0, 0xc(r4)
    add r9, r9, r0
    cmpwi r9, 0x20
    blt L_801C1984
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801C1988
    L_801C1984:
    slw r7, r7, r0
    L_801C1988:
    lwz r0, 0x0(r4)
    add r6, r0, r6
    lbzu r0, 0x1(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r11, 0x4(r4)
    lwz r0, 0x8(r4)
    slwi r12, r11, 1
    lwz r11, 0x24(r4)
    addi r12, r12, 0x1
    lwz r31, 0x20(r4)
    mullw r11, r12, r11
    lwz r29, 0x14(r4)
    cmpwi r0, 0x0
    lbzx r0, r31, r29
    mullw r0, r0, r11
    srawi r11, r0, 4
    subi r0, r11, 0x1
    ori r0, r0, 0x1
    beq L_801C19DC
    neg r0, r0
    L_801C19DC:
    xoris r11, r0, 0x8000
    lis r0, 0x4330
    stw r11, 0x14(r1)
    lis r12, lbl_8021A318@ha
    lfd f2, lbl_8021A318@l(r12)
    stw r0, 0x10(r1)
    slwi r0, r29, 2
    lwz r11, 0x34(r3)
    lfd f1, 0x10(r1)
    lfsx f0, r11, r0
    fsubs f1, f1, f2
    lwz r11, 0x1c(r4)
    fmuls f0, f1, f0
    stfsx f0, r11, r0
    b L_801BE66C
    slwi r0, r0, 1
    srwi. r11, r0, 24
    beq L_801C1A40
    li r11, 0xe
    srwi r0, r0, 19
    stw r11, 0xc(r4)
    clrrwi r11, r0, 1
    lwz r12, 0x1c(r3)
    lhax r11, r12, r11
    b L_801C1AA0
    L_801C1A40:
    slwi. r11, r0, 8
    bge L_801C1A64
    li r11, 0xf
    extrwi r0, r0, 5, 9
    stw r11, 0xc(r4)
    clrrwi r11, r0, 1
    lwz r12, 0x20(r3)
    lhax r11, r12, r11
    b L_801C1AA0
    L_801C1A64:
    slwi. r11, r0, 9
    bge L_801C1A88
    li r11, 0x10
    extrwi r0, r0, 5, 10
    stw r11, 0xc(r4)
    clrrwi r11, r0, 1
    lwz r12, 0x24(r3)
    lhax r11, r12, r11
    b L_801C1AA0
    L_801C1A88:
    li r11, 0x11
    extrwi r0, r0, 5, 11
    stw r11, 0xc(r4)
    clrrwi r11, r0, 1
    lwz r12, 0x28(r3)
    lhax r11, r12, r11
    L_801C1AA0:
    clrlwi r12, r11, 24
    srwi r11, r11, 8
    stw r12, 0x0(r4)
    extsb r11, r11
    clrlwi r0, r0, 31
    stw r11, 0x4(r4)
    stw r0, 0x8(r4)
    lwz r0, 0xc(r4)
    add r9, r9, r0
    cmpwi r9, 0x20
    blt L_801C1AE0
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801C1AE4
    L_801C1AE0:
    slw r7, r7, r0
    L_801C1AE4:
    lwz r0, 0x0(r4)
    add r6, r0, r6
    lbzu r0, 0x1(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r11, 0x4(r4)
    lwz r0, 0x8(r4)
    slwi r12, r11, 1
    lwz r11, 0x24(r4)
    addi r12, r12, 0x1
    lwz r31, 0x20(r4)
    mullw r11, r12, r11
    lwz r29, 0x14(r4)
    cmpwi r0, 0x0
    lbzx r0, r31, r29
    mullw r0, r0, r11
    srawi r11, r0, 4
    subi r0, r11, 0x1
    ori r0, r0, 0x1
    beq L_801C1B38
    neg r0, r0
    L_801C1B38:
    xoris r11, r0, 0x8000
    lis r0, 0x4330
    stw r11, 0x14(r1)
    lis r12, lbl_8021A318@ha
    lfd f2, lbl_8021A318@l(r12)
    stw r0, 0x10(r1)
    slwi r0, r29, 2
    lwz r11, 0x34(r3)
    lfd f1, 0x10(r1)
    lfsx f0, r11, r0
    fsubs f1, f1, f2
    lwz r11, 0x1c(r4)
    fmuls f0, f1, f0
    stfsx f0, r11, r0
    b L_801BE66C
    lbz r11, 0x1(r6)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r5)
    stw r11, 0x14(r4)
    cmpwi r9, 0x20
    lwz r5, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    mulli r12, r5, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    lwz r5, 0x34(r3)
    mullw r11, r12, r11
    stw r0, 0x8(r1)
    lfsx f0, r5, r30
    lwz r5, 0x1c(r4)
    srawi r11, r11, 4
    subi r0, r11, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r30
    lbz r0, 0x2(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r12, 0x14(r4)
    lwz r6, 0x20(r4)
    mulli r11, r0, 0x3
    lwz r5, 0x34(r3)
    slwi r29, r12, 2
    lbzx r0, r6, r12
    lfsx f0, r5, r29
    mullw r0, r11, r0
    lwz r5, 0x1c(r4)
    srawi r6, r0, 4
    subi r0, r6, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    blt L_801C1C60
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801C2754
    L_801C1C60:
    slwi r7, r7, 8
    b L_801C2754
    lbz r11, 0x1(r6)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r5)
    stw r11, 0x14(r4)
    cmpwi r9, 0x20
    lwz r5, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    mulli r12, r5, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    lwz r5, 0x34(r3)
    mullw r11, r12, r11
    stw r0, 0x8(r1)
    lfsx f0, r5, r30
    lwz r5, 0x1c(r4)
    srawi r11, r11, 4
    subi r0, r11, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r30
    lbz r0, 0x2(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r12, 0x14(r4)
    lwz r6, 0x20(r4)
    mulli r11, r0, 0x3
    lwz r5, 0x34(r3)
    slwi r29, r12, 2
    lbzx r0, r6, r12
    lfsx f0, r5, r29
    mullw r0, r11, r0
    lwz r5, 0x1c(r4)
    srawi r6, r0, 4
    subi r0, r6, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    blt L_801C1D50
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801C2754
    L_801C1D50:
    slwi r7, r7, 8
    b L_801C2754
    lbz r6, 0x1(r6)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r9, r9, 0x5
    extsb r6, r6
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r9, 0x20
    stw r6, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r12, 0x14(r4)
    lwz r6, 0x20(r4)
    mulli r11, r0, 0x3
    lwz r5, 0x34(r3)
    slwi r29, r12, 2
    lbzx r0, r6, r12
    lfsx f0, r5, r29
    mullw r0, r11, r0
    lwz r5, 0x1c(r4)
    srawi r6, r0, 4
    subi r0, r6, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    blt L_801C1DE4
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801C2754
    L_801C1DE4:
    slwi r7, r7, 5
    b L_801C2754
    lbz r11, 0x1(r6)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r5)
    stw r11, 0x14(r4)
    cmpwi r9, 0x20
    lwz r5, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    mulli r12, r5, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    lwz r5, 0x34(r3)
    mullw r11, r12, r11
    stw r0, 0x8(r1)
    lfsx f0, r5, r30
    lwz r5, 0x1c(r4)
    srawi r11, r11, 4
    subi r0, r11, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r30
    lbz r0, 0x2(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r12, 0x14(r4)
    lwz r6, 0x20(r4)
    mulli r11, r0, 0x3
    lwz r5, 0x34(r3)
    slwi r29, r12, 2
    lbzx r0, r6, r12
    lfsx f0, r5, r29
    mullw r0, r11, r0
    lwz r5, 0x1c(r4)
    srawi r6, r0, 4
    subi r0, r6, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    blt L_801C1ED4
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801C2754
    L_801C1ED4:
    slwi r7, r7, 8
    b L_801C2754
    lbz r11, 0x1(r6)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r5)
    stw r11, 0x14(r4)
    cmpwi r9, 0x20
    lwz r5, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    mulli r12, r5, 0x3
    stw r0, 0x10(r1)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    lwz r5, 0x34(r3)
    mullw r11, r12, r11
    stw r0, 0x8(r1)
    lfsx f0, r5, r30
    lwz r5, 0x1c(r4)
    srawi r11, r11, 4
    subi r0, r11, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r30
    lbz r0, 0x2(r6)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r12, 0x14(r4)
    lwz r6, 0x20(r4)
    mulli r11, r0, 0x3
    lwz r5, 0x34(r3)
    slwi r29, r12, 2
    lbzx r0, r6, r12
    lfsx f0, r5, r29
    mullw r0, r11, r0
    lwz r5, 0x1c(r4)
    srawi r6, r0, 4
    subi r0, r6, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    blt L_801C1FC0
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801C2754
    L_801C1FC0:
    slwi r7, r7, 8
    b L_801C2754
    lbz r6, 0x1(r6)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r9, r9, 0x5
    extsb r6, r6
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r9, 0x20
    stw r6, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r12, 0x14(r4)
    lwz r6, 0x20(r4)
    mulli r11, r0, 0x3
    lwz r5, 0x34(r3)
    slwi r29, r12, 2
    lbzx r0, r6, r12
    lfsx f0, r5, r29
    mullw r0, r11, r0
    lwz r5, 0x1c(r4)
    srawi r6, r0, 4
    subi r0, r6, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    blt L_801C2050
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801C2754
    L_801C2050:
    slwi r7, r7, 5
    b L_801C2754
    addi r9, r9, 0x2
    cmpwi r9, 0x20
    blt L_801C2078
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801C2754
    L_801C2078:
    slwi r7, r7, 2
    b L_801C2754
    lbz r6, 0x2(r6)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r9, r9, 0x6
    extsb r6, r6
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r9, 0x20
    stw r6, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r12, 0x14(r4)
    lwz r6, 0x20(r4)
    mulli r11, r0, 0x3
    lwz r5, 0x34(r3)
    slwi r29, r12, 2
    lbzx r0, r6, r12
    lfsx f0, r5, r29
    mullw r0, r11, r0
    lwz r5, 0x1c(r4)
    srawi r6, r0, 4
    subi r0, r6, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    blt L_801C210C
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801C2754
    L_801C210C:
    slwi r7, r7, 6
    b L_801C2754
    lbz r6, 0x2(r6)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r9, r9, 0x6
    extsb r6, r6
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r9, 0x20
    stw r6, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r12, 0x14(r4)
    lwz r6, 0x20(r4)
    mulli r11, r0, 0x3
    lwz r5, 0x34(r3)
    slwi r29, r12, 2
    lbzx r0, r6, r12
    lfsx f0, r5, r29
    mullw r0, r11, r0
    lwz r5, 0x1c(r4)
    srawi r6, r0, 4
    subi r0, r6, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    blt L_801C219C
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801C2754
    L_801C219C:
    slwi r7, r7, 6
    b L_801C2754
    lbz r6, 0x3(r6)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r9, r9, 0x7
    extsb r6, r6
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r9, 0x20
    stw r6, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r12, 0x14(r4)
    lwz r6, 0x20(r4)
    mulli r11, r0, 0x3
    lwz r5, 0x34(r3)
    slwi r29, r12, 2
    lbzx r0, r6, r12
    lfsx f0, r5, r29
    mullw r0, r11, r0
    lwz r5, 0x1c(r4)
    srawi r6, r0, 4
    subi r0, r6, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    blt L_801C2230
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801C2754
    L_801C2230:
    slwi r7, r7, 7
    b L_801C2754
    lbz r6, 0x3(r6)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r9, r9, 0x7
    extsb r6, r6
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r9, 0x20
    stw r6, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r12, 0x14(r4)
    lwz r6, 0x20(r4)
    mulli r11, r0, 0x3
    lwz r5, 0x34(r3)
    slwi r29, r12, 2
    lbzx r0, r6, r12
    lfsx f0, r5, r29
    mullw r0, r11, r0
    lwz r5, 0x1c(r4)
    srawi r6, r0, 4
    subi r0, r6, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    blt L_801C22C0
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801C2754
    L_801C22C0:
    slwi r7, r7, 7
    b L_801C2754
    lbz r6, 0x1(r6)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r9, r9, 0x7
    extsb r6, r6
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r9, 0x20
    stw r6, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r12, 0x14(r4)
    lwz r6, 0x20(r4)
    mulli r11, r0, 0x5
    lwz r5, 0x34(r3)
    slwi r29, r12, 2
    lbzx r0, r6, r12
    lfsx f0, r5, r29
    mullw r0, r11, r0
    lwz r5, 0x1c(r4)
    srawi r6, r0, 4
    subi r0, r6, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    blt L_801C2354
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801C2754
    L_801C2354:
    slwi r7, r7, 7
    b L_801C2754
    lbz r6, 0x1(r6)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r9, r9, 0x7
    extsb r6, r6
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r9, 0x20
    stw r6, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r12, 0x14(r4)
    lwz r6, 0x20(r4)
    mulli r11, r0, 0x5
    lwz r5, 0x34(r3)
    slwi r29, r12, 2
    lbzx r0, r6, r12
    lfsx f0, r5, r29
    mullw r0, r11, r0
    lwz r5, 0x1c(r4)
    srawi r6, r0, 4
    subi r0, r6, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    blt L_801C23E4
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801C2754
    L_801C23E4:
    slwi r7, r7, 7
    b L_801C2754
    lbz r6, 0x4(r6)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r6, r6
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r9, 0x20
    stw r6, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r12, 0x14(r4)
    lwz r6, 0x20(r4)
    mulli r11, r0, 0x3
    lwz r5, 0x34(r3)
    slwi r29, r12, 2
    lbzx r0, r6, r12
    lfsx f0, r5, r29
    mullw r0, r11, r0
    lwz r5, 0x1c(r4)
    srawi r6, r0, 4
    subi r0, r6, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    blt L_801C2478
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801C2754
    L_801C2478:
    slwi r7, r7, 8
    b L_801C2754
    lbz r6, 0x4(r6)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r6, r6
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r9, 0x20
    stw r6, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r12, 0x14(r4)
    lwz r6, 0x20(r4)
    mulli r11, r0, 0x3
    lwz r5, 0x34(r3)
    slwi r29, r12, 2
    lbzx r0, r6, r12
    lfsx f0, r5, r29
    mullw r0, r11, r0
    lwz r5, 0x1c(r4)
    srawi r6, r0, 4
    subi r0, r6, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    blt L_801C2508
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801C2754
    L_801C2508:
    slwi r7, r7, 8
    b L_801C2754
    lbz r6, 0x5(r6)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r6, r6
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r9, 0x20
    stw r6, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r12, 0x14(r4)
    lwz r6, 0x20(r4)
    mulli r11, r0, 0x3
    lwz r5, 0x34(r3)
    slwi r29, r12, 2
    lbzx r0, r6, r12
    lfsx f0, r5, r29
    mullw r0, r11, r0
    lwz r5, 0x1c(r4)
    srawi r6, r0, 4
    subi r0, r6, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    blt L_801C259C
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801C2754
    L_801C259C:
    slwi r7, r7, 8
    b L_801C2754
    lbz r6, 0x5(r6)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r6, r6
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r9, 0x20
    stw r6, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r12, 0x14(r4)
    lwz r6, 0x20(r4)
    mulli r11, r0, 0x3
    lwz r5, 0x34(r3)
    slwi r29, r12, 2
    lbzx r0, r6, r12
    lfsx f0, r5, r29
    mullw r0, r11, r0
    lwz r5, 0x1c(r4)
    srawi r6, r0, 4
    subi r0, r6, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    blt L_801C262C
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801C2754
    L_801C262C:
    slwi r7, r7, 8
    b L_801C2754
    lbz r6, 0x1(r6)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r6, r6
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r9, 0x20
    stw r6, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r12, 0x14(r4)
    lwz r6, 0x20(r4)
    mulli r11, r0, 0x7
    lwz r5, 0x34(r3)
    slwi r29, r12, 2
    lbzx r0, r6, r12
    lfsx f0, r5, r29
    mullw r0, r11, r0
    lwz r5, 0x1c(r4)
    srawi r6, r0, 4
    subi r0, r6, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    blt L_801C26C0
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801C2754
    L_801C26C0:
    slwi r7, r7, 8
    b L_801C2754
    lbz r6, 0x1(r6)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r9, r9, 0x8
    extsb r6, r6
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r9, 0x20
    stw r6, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r12, 0x14(r4)
    lwz r6, 0x20(r4)
    mulli r11, r0, 0x7
    lwz r5, 0x34(r3)
    slwi r29, r12, 2
    lbzx r0, r6, r12
    lfsx f0, r5, r29
    mullw r0, r11, r0
    lwz r5, 0x1c(r4)
    srawi r6, r0, 4
    subi r0, r6, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    blt L_801C2750
    subi r9, r9, 0x20
    slw r7, r8, r9
    lwz r8, 0x0(r10)
    addi r10, r10, 0x4
    b L_801C2754
    L_801C2750:
    slwi r7, r7, 8
    L_801C2754:
    stw r7, 0x0(r3)
    stw r8, 0x4(r3)
    stw r9, 0x8(r3)
    stw r10, 0xc(r3)
    lwz r3, 0x14(r4)
    lwz r0, 0x10(r4)
    cmpw r3, r0
    beq L_801C2778
    neg r3, r3
    L_801C2778:
    stw r3, 0x14(r4)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r3, 0x14(r4)
    lwz r29, 0x24(r1)
    addi r1, r1, 0x30
    blr
}

asm void fn_801C2794(void) {
    nofralloc
    stwu r1, -0x30(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    lwz r7, 0x8(r3)
    lwz r11, 0x0(r3)
    cmpwi r7, 0x10
    lwz r6, 0x4(r3)
    lwz r8, 0xc(r3)
    srwi r12, r11, 16
    ble L_801C27CC
    subfic r0, r7, 0x30
    srw r0, r6, r0
    or r12, r12, r0
    L_801C27CC:
    lwz r5, 0x2c(r4)
    srwi r0, r12, 9
    lbzx r0, r5, r0
    srwi. r30, r0, 4
    clrlwi r29, r0, 28
    beq L_801C2824
    lwz r9, 0x30(r3)
    slwi r5, r29, 1
    add r29, r29, r30
    subi r0, r30, 0x1
    lhax r10, r9, r5
    li r5, 0x1
    subfic r9, r29, 0x10
    and r12, r12, r10
    slw r5, r5, r0
    srw r12, r12, r9
    and. r0, r12, r5
    bne L_801C2820
    slwi r0, r5, 1
    subfic r0, r0, 0x1
    add r12, r12, r0
    L_801C2820:
    slwi r30, r12, 3
    L_801C2824:
    add r7, r7, r29
    cmpwi r7, 0x20
    blt L_801C2844
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C2848
    L_801C2844:
    slw r0, r11, r29
    L_801C2848:
    lwz r12, 0x28(r4)
    lis r9, lbl_8021A318@ha
    lis r5, 0x4330
    lis r10, lbl_8021A320@ha
    lwz r11, 0x0(r12)
    stw r5, 0x8(r1)
    li r5, 0x0
    add r30, r30, r11
    lfd f1, lbl_8021A318@l(r9)
    xoris r9, r30, 0x8000
    lfs f2, lbl_8021A320@l(r10)
    stw r9, 0xc(r1)
    lfd f0, 0x8(r1)
    stw r30, 0x0(r12)
    fsubs f0, f0, f1
    lwz r9, 0x1c(r4)
    fmuls f0, f2, f0
    stfs f0, 0x0(r9)
    stw r5, 0x10(r4)
    stw r5, 0x14(r4)
    lwz r5, 0x1e8(r3)
    lwz r9, 0x2c(r3)
    cmpwi r5, 0x4
    beq L_801C6984
    lis r5, jumptable_80297938@ha
    addi r5, r5, jumptable_80297938@l
    L_801C28B0:
    cmpwi r7, 0x0
    mr r10, r0
    beq L_801C28C8
    subfic r10, r7, 0x20
    srw r10, r6, r10
    or r10, r0, r10
    L_801C28C8:
    srwi r11, r10, 24
    cmplwi r11, 0xff
    bgt L_801C6984
    slwi r11, r11, 2
    lwzx r11, r5, r11
    mtctr r11
    bctr
    lbz r11, 0x1(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x6
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r31, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r31, 2
    lbzx r10, r10, r31
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x8(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x10(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x2(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r30
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    blt L_801C29D0
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C29D0:
    slwi r0, r0, 6
    b L_801C28B0
    lbz r11, 0x1(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x6
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r30, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r30, 2
    lbzx r10, r10, r30
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r29
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    lbzu r10, 0x2(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C2AC0
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C2AC0:
    slwi r0, r0, 6
    b L_801C28B0
    lbz r11, 0x1(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x7
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x3(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C2BB4
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C2BB4:
    slwi r0, r0, 7
    b L_801C28B0
    lbz r11, 0x1(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x7
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x3(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C2CA4
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C2CA4:
    slwi r0, r0, 7
    b L_801C28B0
    lbz r11, 0x1(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x4(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C2D98
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C2D98:
    slwi r0, r0, 8
    b L_801C28B0
    lbz r11, 0x1(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x4(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C2E88
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C2E88:
    slwi r0, r0, 8
    b L_801C28B0
    lbz r11, 0x1(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x2(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 2
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C2F7C
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C2F7C:
    slwi r0, r0, 8
    b L_801C28B0
    lbz r11, 0x1(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x2(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 2
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C306C
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C306C:
    slwi r0, r0, 8
    b L_801C28B0
    lbzu r12, 0x1(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x3
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C3100
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C3100:
    slwi r0, r0, 3
    b L_801C28B0
    lbz r11, 0x1(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x6
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x2(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C31F0
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C31F0:
    slwi r0, r0, 6
    b L_801C28B0
    lbz r11, 0x1(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x6
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x2(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C32DC
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C32DC:
    slwi r0, r0, 6
    b L_801C28B0
    lbz r11, 0x1(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x7
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x3(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C33CC
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C33CC:
    slwi r0, r0, 7
    b L_801C28B0
    lbz r11, 0x1(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x7
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x3(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C34B8
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C34B8:
    slwi r0, r0, 7
    b L_801C28B0
    lbz r11, 0x1(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x4(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C35A8
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C35A8:
    slwi r0, r0, 8
    b L_801C28B0
    lbz r11, 0x1(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x4(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C3694
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C3694:
    slwi r0, r0, 8
    b L_801C28B0
    lbz r11, 0x1(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x2(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 2
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C3784
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C3784:
    slwi r0, r0, 8
    b L_801C28B0
    lbz r11, 0x1(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x2(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 2
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C3870
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C3870:
    slwi r0, r0, 8
    b L_801C28B0
    lbzu r12, 0x1(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x3
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C3900
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C3900:
    slwi r0, r0, 3
    b L_801C28B0
    lbz r11, 0x2(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x7
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x3(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C39F4
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C39F4:
    slwi r0, r0, 7
    b L_801C28B0
    lbz r11, 0x2(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x7
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x3(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C3AE4
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C3AE4:
    slwi r0, r0, 7
    b L_801C28B0
    lbz r11, 0x2(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x4(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C3BD8
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C3BD8:
    slwi r0, r0, 8
    b L_801C28B0
    lbz r11, 0x2(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x4(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C3CC8
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C3CC8:
    slwi r0, r0, 8
    b L_801C28B0
    lbzu r12, 0x2(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x4
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C3D5C
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C3D5C:
    slwi r0, r0, 4
    b L_801C28B0
    lbz r11, 0x2(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x7
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x3(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C3E4C
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C3E4C:
    slwi r0, r0, 7
    b L_801C28B0
    lbz r11, 0x2(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x7
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x3(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C3F38
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C3F38:
    slwi r0, r0, 7
    b L_801C28B0
    lbz r11, 0x2(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x4(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C4028
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C4028:
    slwi r0, r0, 8
    b L_801C28B0
    lbz r11, 0x2(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x4(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C4114
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C4114:
    slwi r0, r0, 8
    b L_801C28B0
    lbzu r12, 0x2(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x4
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C41A4
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C41A4:
    slwi r0, r0, 4
    b L_801C28B0
    lbz r11, 0x3(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x4(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C4298
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C4298:
    slwi r0, r0, 8
    b L_801C28B0
    lbz r11, 0x3(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x4(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C4388
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C4388:
    slwi r0, r0, 8
    b L_801C28B0
    lbzu r12, 0x3(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x5
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C441C
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C441C:
    slwi r0, r0, 5
    b L_801C28B0
    lbz r11, 0x3(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x4(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C450C
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C450C:
    slwi r0, r0, 8
    b L_801C28B0
    lbz r11, 0x3(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 1
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x4(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C45F8
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C45F8:
    slwi r0, r0, 8
    b L_801C28B0
    lbzu r12, 0x3(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x5
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C4688
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C4688:
    slwi r0, r0, 5
    b L_801C28B0
    lbz r11, 0x1(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 2
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x2(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C477C
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C477C:
    slwi r0, r0, 8
    b L_801C28B0
    lbz r11, 0x1(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 2
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x2(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C486C
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C486C:
    slwi r0, r0, 8
    b L_801C28B0
    lbzu r12, 0x1(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x5
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 2
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C4900
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C4900:
    slwi r0, r0, 5
    b L_801C28B0
    lbz r11, 0x1(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 2
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x2(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C49F0
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C49F0:
    slwi r0, r0, 8
    b L_801C28B0
    lbz r11, 0x1(r9)
    lis r12, 0x4330
    lis r10, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r10)
    stw r11, 0x14(r4)
    cmpwi r7, 0x20
    lwz r29, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r30, r29, 2
    lbzx r10, r10, r29
    slwi r31, r11, 2
    lwz r11, 0x34(r3)
    mullw r31, r31, r10
    stw r12, 0x10(r1)
    lfsx f0, r11, r30
    lwz r10, 0x1c(r4)
    stw r12, 0x8(r1)
    srawi r11, r31, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    lbzu r10, 0x2(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C4ADC
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C4ADC:
    slwi r0, r0, 8
    b L_801C28B0
    lbzu r12, 0x1(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x5
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 2
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C4B6C
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C4B6C:
    slwi r0, r0, 5
    b L_801C28B0
    lbzu r12, 0x4(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x6
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C4C00
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C4C00:
    slwi r0, r0, 6
    b L_801C28B0
    lbzu r12, 0x4(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x6
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C4C90
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C4C90:
    slwi r0, r0, 6
    b L_801C28B0
    lbzu r12, 0x5(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x6
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C4D24
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C4D24:
    slwi r0, r0, 6
    b L_801C28B0
    lbzu r12, 0x5(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x6
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C4DB4
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C4DB4:
    slwi r0, r0, 6
    b L_801C28B0
    lbzu r12, 0x1(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x6
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r10, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    mulli r12, r10, 0x6
    lwz r10, 0x34(r3)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    lfsx f0, r10, r30
    mullw r11, r12, r11
    lwz r10, 0x1c(r4)
    srawi r11, r11, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    blt L_801C4E48
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C4E48:
    slwi r0, r0, 6
    b L_801C28B0
    lbzu r12, 0x1(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x6
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r10, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    mulli r12, r10, 0x6
    lwz r10, 0x34(r3)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    lfsx f0, r10, r30
    mullw r11, r12, r11
    lwz r10, 0x1c(r4)
    srawi r11, r11, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r30
    blt L_801C4ED8
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C4ED8:
    slwi r0, r0, 6
    b L_801C28B0
    slwi r10, r10, 1
    lwz r12, 0x10(r3)
    rlwinm r11, r10, 9, 23, 29
    lwzx r29, r12, r11
    clrlwi r11, r29, 24
    stw r11, 0x0(r4)
    lwz r11, 0x0(r4)
    cmpwi r11, 0x40
    beq L_801C4F30
    srwi r12, r29, 16
    srwi r11, r29, 8
    stw r12, 0xc(r4)
    extsb r11, r11
    stw r11, 0x4(r4)
    lwz r11, 0xc(r4)
    subfic r11, r11, 0x21
    srw r10, r10, r11
    clrlwi r10, r10, 31
    stw r10, 0x8(r4)
    b L_801C4F94
    L_801C4F30:
    extrwi r11, r10, 16, 5
    li r12, 0x14
    srawi r29, r11, 2
    srwi r11, r29, 8
    extsb r11, r11
    extsb r29, r29
    stw r11, 0x0(r4)
    clrlwi. r11, r29, 25
    stw r12, 0xc(r4)
    bne L_801C4F70
    lwz r11, 0xc(r4)
    extrwi r12, r10, 8, 19
    slwi r31, r29, 1
    addi r10, r11, 0x8
    stw r10, 0xc(r4)
    or r29, r31, r12
    L_801C4F70:
    cmpwi r29, 0x0
    bge L_801C4F88
    li r10, 0x1
    neg r29, r29
    stw r10, 0x8(r4)
    b L_801C4F90
    L_801C4F88:
    li r10, 0x0
    stw r10, 0x8(r4)
    L_801C4F90:
    stw r29, 0x4(r4)
    L_801C4F94:
    lwz r10, 0xc(r4)
    add r7, r7, r10
    cmpwi r7, 0x20
    blt L_801C4FB8
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C4FBC
    L_801C4FB8:
    slw r0, r0, r10
    L_801C4FBC:
    lwz r10, 0x0(r4)
    add r9, r10, r9
    lbzu r10, 0x1(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r10, 0x4(r4)
    lwz r11, 0x24(r4)
    slwi r12, r10, 1
    lwz r10, 0x8(r4)
    mullw r11, r12, r11
    lwz r12, 0x20(r4)
    lwz r29, 0x14(r4)
    cmpwi r10, 0x0
    lbzx r10, r12, r29
    mullw r10, r10, r11
    srawi r10, r10, 4
    subi r10, r10, 0x1
    ori r10, r10, 0x1
    beq L_801C500C
    neg r10, r10
    L_801C500C:
    xoris r10, r10, 0x8000
    lis r11, 0x4330
    stw r10, 0x14(r1)
    lis r12, lbl_8021A318@ha
    lfd f2, lbl_8021A318@l(r12)
    stw r11, 0x10(r1)
    slwi r11, r29, 2
    lwz r10, 0x34(r3)
    lfd f1, 0x10(r1)
    lfsx f0, r10, r11
    fsubs f1, f1, f2
    lwz r10, 0x1c(r4)
    fmuls f0, f1, f0
    stfsx f0, r10, r11
    b L_801C28B0
    lbzu r12, 0x6(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x7
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C50D4
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C50D4:
    slwi r0, r0, 7
    b L_801C28B0
    lbzu r12, 0x6(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x7
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C5164
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C5164:
    slwi r0, r0, 7
    b L_801C28B0
    lbzu r12, 0x2(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x7
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 2
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C51F8
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C51F8:
    slwi r0, r0, 7
    b L_801C28B0
    lbzu r12, 0x2(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x7
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 2
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C5288
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C5288:
    slwi r0, r0, 7
    b L_801C28B0
    lbzu r12, 0x7(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x7
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C531C
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C531C:
    slwi r0, r0, 7
    b L_801C28B0
    lbzu r12, 0x7(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x7
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C53AC
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C53AC:
    slwi r0, r0, 7
    b L_801C28B0
    lbzu r12, 0x8(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x7
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C5440
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C5440:
    slwi r0, r0, 7
    b L_801C28B0
    lbzu r12, 0x8(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x7
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C54D0
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C54D0:
    slwi r0, r0, 7
    b L_801C28B0
    lbzu r12, 0x9(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C5564
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C5564:
    slwi r0, r0, 8
    b L_801C28B0
    lbzu r12, 0x9(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C55F4
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C55F4:
    slwi r0, r0, 8
    b L_801C28B0
    lbzu r12, 0x1(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 3
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C5688
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C5688:
    slwi r0, r0, 8
    b L_801C28B0
    lbzu r12, 0x1(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 3
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C5718
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C5718:
    slwi r0, r0, 8
    b L_801C28B0
    lbzu r12, 0xa(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C57AC
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C57AC:
    slwi r0, r0, 8
    b L_801C28B0
    lbzu r12, 0xa(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C583C
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C583C:
    slwi r0, r0, 8
    b L_801C28B0
    lbzu r12, 0x3(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 2
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    neg r11, r11
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C58D0
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C58D0:
    slwi r0, r0, 8
    b L_801C28B0
    lbzu r12, 0x3(r9)
    lis r10, 0x4330
    lis r11, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r12, r12
    stw r10, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r7, 0x20
    stw r12, 0x14(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r10, r10, r12
    slwi r12, r11, 2
    lwz r11, 0x34(r3)
    mullw r12, r12, r10
    lwz r10, 0x1c(r4)
    lfsx f0, r11, r29
    srawi r11, r12, 4
    subi r11, r11, 0x1
    ori r11, r11, 0x1
    xoris r11, r11, 0x8000
    stw r11, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r10, r29
    blt L_801C5960
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C5960:
    slwi r0, r0, 8
    b L_801C28B0
    extrwi r12, r10, 16, 6
    slwi r29, r10, 1
    srawi r12, r12, 2
    li r11, 0x14
    srwi r10, r12, 8
    extsb r10, r10
    extsb r12, r12
    stw r10, 0x0(r4)
    clrlwi. r10, r12, 25
    stw r11, 0xc(r4)
    bne L_801C59AC
    lwz r10, 0xc(r4)
    slwi r12, r12, 1
    extrwi r11, r29, 8, 19
    addi r10, r10, 0x8
    stw r10, 0xc(r4)
    or r12, r12, r11
    L_801C59AC:
    cmpwi r12, 0x0
    bge L_801C59C4
    li r10, 0x1
    neg r12, r12
    stw r10, 0x8(r4)
    b L_801C59CC
    L_801C59C4:
    li r10, 0x0
    stw r10, 0x8(r4)
    L_801C59CC:
    stw r12, 0x4(r4)
    lwz r10, 0x0(r4)
    add r9, r10, r9
    lbzu r10, 0x1(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r10, 0x4(r4)
    lwz r11, 0x24(r4)
    slwi r12, r10, 1
    lwz r10, 0x8(r4)
    mullw r11, r12, r11
    lwz r12, 0x20(r4)
    lwz r29, 0x14(r4)
    cmpwi r10, 0x0
    lbzx r10, r12, r29
    mullw r10, r10, r11
    srawi r10, r10, 4
    subi r10, r10, 0x1
    ori r10, r10, 0x1
    beq L_801C5A20
    neg r10, r10
    L_801C5A20:
    xoris r10, r10, 0x8000
    lis r11, 0x4330
    stw r10, 0x14(r1)
    lis r12, lbl_8021A318@ha
    lfd f2, lbl_8021A318@l(r12)
    stw r11, 0x10(r1)
    slwi r11, r29, 2
    lwz r10, 0x34(r3)
    lfd f1, 0x10(r1)
    lfsx f0, r10, r11
    fsubs f1, f1, f2
    lwz r10, 0x1c(r4)
    fmuls f0, f1, f0
    stfsx f0, r10, r11
    lwz r10, 0xc(r4)
    add r7, r7, r10
    cmpwi r7, 0x20
    blt L_801C5A7C
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C28B0
    L_801C5A7C:
    slw r0, r0, r10
    b L_801C28B0
    li r12, 0xb
    rlwinm r11, r10, 11, 22, 30
    stw r12, 0xc(r4)
    extrwi r10, r10, 1, 10
    lwz r12, 0x14(r3)
    lhax r11, r12, r11
    clrlwi r12, r11, 24
    srwi r11, r11, 8
    stw r12, 0x0(r4)
    extsb r11, r11
    stw r11, 0x4(r4)
    stw r10, 0x8(r4)
    lwz r10, 0xc(r4)
    add r7, r7, r10
    cmpwi r7, 0x20
    blt L_801C5AD8
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C5ADC
    L_801C5AD8:
    slw r0, r0, r10
    L_801C5ADC:
    lwz r10, 0x0(r4)
    add r9, r10, r9
    lbzu r10, 0x1(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r10, 0x4(r4)
    lwz r11, 0x24(r4)
    slwi r12, r10, 1
    lwz r10, 0x8(r4)
    mullw r11, r12, r11
    lwz r12, 0x20(r4)
    lwz r29, 0x14(r4)
    cmpwi r10, 0x0
    lbzx r10, r12, r29
    mullw r10, r10, r11
    srawi r10, r10, 4
    subi r10, r10, 0x1
    ori r10, r10, 0x1
    beq L_801C5B2C
    neg r10, r10
    L_801C5B2C:
    xoris r10, r10, 0x8000
    lis r11, 0x4330
    stw r10, 0x14(r1)
    lis r12, lbl_8021A318@ha
    lfd f2, lbl_8021A318@l(r12)
    stw r11, 0x10(r1)
    slwi r11, r29, 2
    lwz r10, 0x34(r3)
    lfd f1, 0x10(r1)
    lfsx f0, r10, r11
    fsubs f1, f1, f2
    lwz r10, 0x1c(r4)
    fmuls f0, f1, f0
    stfsx f0, r10, r11
    b L_801C28B0
    li r12, 0xd
    rlwinm r11, r10, 13, 20, 30
    stw r12, 0xc(r4)
    extrwi r10, r10, 1, 12
    lwz r12, 0x18(r3)
    lhax r11, r12, r11
    clrlwi r12, r11, 24
    srwi r11, r11, 8
    stw r12, 0x0(r4)
    extsb r11, r11
    stw r11, 0x4(r4)
    stw r10, 0x8(r4)
    lwz r10, 0xc(r4)
    add r7, r7, r10
    cmpwi r7, 0x20
    blt L_801C5BBC
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C5BC0
    L_801C5BBC:
    slw r0, r0, r10
    L_801C5BC0:
    lwz r10, 0x0(r4)
    add r9, r10, r9
    lbzu r10, 0x1(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r10, 0x4(r4)
    lwz r11, 0x24(r4)
    slwi r12, r10, 1
    lwz r10, 0x8(r4)
    mullw r11, r12, r11
    lwz r12, 0x20(r4)
    lwz r29, 0x14(r4)
    cmpwi r10, 0x0
    lbzx r10, r12, r29
    mullw r10, r10, r11
    srawi r10, r10, 4
    subi r10, r10, 0x1
    ori r10, r10, 0x1
    beq L_801C5C10
    neg r10, r10
    L_801C5C10:
    xoris r10, r10, 0x8000
    lis r11, 0x4330
    stw r10, 0x14(r1)
    lis r12, lbl_8021A318@ha
    lfd f2, lbl_8021A318@l(r12)
    stw r11, 0x10(r1)
    slwi r11, r29, 2
    lwz r10, 0x34(r3)
    lfd f1, 0x10(r1)
    lfsx f0, r10, r11
    fsubs f1, f1, f2
    lwz r10, 0x1c(r4)
    fmuls f0, f1, f0
    stfsx f0, r10, r11
    b L_801C28B0
    slwi r10, r10, 1
    srwi. r11, r10, 24
    beq L_801C5C74
    li r11, 0xe
    srwi r10, r10, 19
    stw r11, 0xc(r4)
    clrrwi r11, r10, 1
    lwz r12, 0x1c(r3)
    lhax r11, r12, r11
    b L_801C5CD4
    L_801C5C74:
    slwi. r11, r10, 8
    bge L_801C5C98
    li r11, 0xf
    extrwi r10, r10, 5, 9
    stw r11, 0xc(r4)
    clrrwi r11, r10, 1
    lwz r12, 0x20(r3)
    lhax r11, r12, r11
    b L_801C5CD4
    L_801C5C98:
    slwi. r11, r10, 9
    bge L_801C5CBC
    li r11, 0x10
    extrwi r10, r10, 5, 10
    stw r11, 0xc(r4)
    clrrwi r11, r10, 1
    lwz r12, 0x24(r3)
    lhax r11, r12, r11
    b L_801C5CD4
    L_801C5CBC:
    li r11, 0x11
    extrwi r10, r10, 5, 11
    stw r11, 0xc(r4)
    clrrwi r11, r10, 1
    lwz r12, 0x28(r3)
    lhax r11, r12, r11
    L_801C5CD4:
    clrlwi r12, r11, 24
    srwi r11, r11, 8
    stw r12, 0x0(r4)
    extsb r11, r11
    clrlwi r10, r10, 31
    stw r11, 0x4(r4)
    stw r10, 0x8(r4)
    lwz r10, 0xc(r4)
    add r7, r7, r10
    cmpwi r7, 0x20
    blt L_801C5D14
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C5D18
    L_801C5D14:
    slw r0, r0, r10
    L_801C5D18:
    lwz r10, 0x0(r4)
    add r9, r10, r9
    lbzu r10, 0x1(r9)
    extsb r10, r10
    stw r10, 0x14(r4)
    lwz r10, 0x4(r4)
    lwz r11, 0x24(r4)
    slwi r12, r10, 1
    lwz r10, 0x8(r4)
    mullw r11, r12, r11
    lwz r12, 0x20(r4)
    lwz r29, 0x14(r4)
    cmpwi r10, 0x0
    lbzx r10, r12, r29
    mullw r10, r10, r11
    srawi r10, r10, 4
    subi r10, r10, 0x1
    ori r10, r10, 0x1
    beq L_801C5D68
    neg r10, r10
    L_801C5D68:
    xoris r10, r10, 0x8000
    lis r11, 0x4330
    stw r10, 0x14(r1)
    lis r12, lbl_8021A318@ha
    lfd f2, lbl_8021A318@l(r12)
    stw r11, 0x10(r1)
    slwi r11, r29, 2
    lwz r10, 0x34(r3)
    lfd f1, 0x10(r1)
    lfsx f0, r10, r11
    fsubs f1, f1, f2
    lwz r10, 0x1c(r4)
    fmuls f0, f1, f0
    stfsx f0, r10, r11
    b L_801C28B0
    lbz r10, 0x1(r9)
    lis r11, 0x4330
    lis r5, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r10, r10
    lfd f2, lbl_8021A318@l(r5)
    stw r10, 0x14(r4)
    cmpwi r7, 0x20
    lwz r12, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r10, 0x24(r4)
    slwi r29, r12, 2
    lbzx r5, r5, r12
    slwi r12, r10, 1
    lwz r10, 0x34(r3)
    mullw r12, r12, r5
    stw r11, 0x10(r1)
    lfsx f0, r10, r29
    lwz r5, 0x1c(r4)
    stw r11, 0x8(r1)
    srawi r10, r12, 4
    subi r10, r10, 0x1
    ori r10, r10, 0x1
    neg r10, r10
    xoris r10, r10, 0x8000
    stw r10, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    lbz r5, 0x2(r9)
    extsb r5, r5
    stw r5, 0x14(r4)
    lwz r10, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r9, 0x24(r4)
    slwi r11, r10, 2
    lbzx r5, r5, r10
    slwi r10, r9, 1
    lwz r9, 0x34(r3)
    mullw r10, r10, r5
    lwz r5, 0x1c(r4)
    lfsx f0, r9, r11
    srawi r9, r10, 4
    subi r9, r9, 0x1
    ori r9, r9, 0x1
    neg r9, r9
    xoris r9, r9, 0x8000
    stw r9, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801C5E90
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C6984
    L_801C5E90:
    slwi r0, r0, 8
    b L_801C6984
    lbz r10, 0x1(r9)
    lis r11, 0x4330
    lis r5, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r10, r10
    lfd f2, lbl_8021A318@l(r5)
    stw r10, 0x14(r4)
    cmpwi r7, 0x20
    lwz r12, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r10, 0x24(r4)
    slwi r29, r12, 2
    lbzx r5, r5, r12
    slwi r12, r10, 1
    lwz r10, 0x34(r3)
    mullw r12, r12, r5
    stw r11, 0x10(r1)
    lfsx f0, r10, r29
    lwz r5, 0x1c(r4)
    stw r11, 0x8(r1)
    srawi r10, r12, 4
    subi r10, r10, 0x1
    ori r10, r10, 0x1
    neg r10, r10
    xoris r10, r10, 0x8000
    stw r10, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    lbz r5, 0x2(r9)
    extsb r5, r5
    stw r5, 0x14(r4)
    lwz r10, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r9, 0x24(r4)
    slwi r11, r10, 2
    lbzx r5, r5, r10
    slwi r10, r9, 1
    lwz r9, 0x34(r3)
    mullw r10, r10, r5
    lwz r5, 0x1c(r4)
    lfsx f0, r9, r11
    srawi r9, r10, 4
    subi r9, r9, 0x1
    ori r9, r9, 0x1
    xoris r9, r9, 0x8000
    stw r9, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801C5F80
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C6984
    L_801C5F80:
    slwi r0, r0, 8
    b L_801C6984
    lbz r10, 0x1(r9)
    lis r5, 0x4330
    lis r9, lbl_8021A318@ha
    addi r7, r7, 0x5
    extsb r10, r10
    stw r5, 0x10(r1)
    lfd f2, lbl_8021A318@l(r9)
    cmpwi r7, 0x20
    stw r10, 0x14(r4)
    lwz r10, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r9, 0x24(r4)
    slwi r11, r10, 2
    lbzx r5, r5, r10
    slwi r10, r9, 1
    lwz r9, 0x34(r3)
    mullw r10, r10, r5
    lwz r5, 0x1c(r4)
    lfsx f0, r9, r11
    srawi r9, r10, 4
    subi r9, r9, 0x1
    ori r9, r9, 0x1
    neg r9, r9
    xoris r9, r9, 0x8000
    stw r9, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801C6014
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C6984
    L_801C6014:
    slwi r0, r0, 5
    b L_801C6984
    lbz r10, 0x1(r9)
    lis r11, 0x4330
    lis r5, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r10, r10
    lfd f2, lbl_8021A318@l(r5)
    stw r10, 0x14(r4)
    cmpwi r7, 0x20
    lwz r12, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r10, 0x24(r4)
    slwi r29, r12, 2
    lbzx r5, r5, r12
    slwi r12, r10, 1
    lwz r10, 0x34(r3)
    mullw r12, r12, r5
    stw r11, 0x10(r1)
    lfsx f0, r10, r29
    lwz r5, 0x1c(r4)
    stw r11, 0x8(r1)
    srawi r10, r12, 4
    subi r10, r10, 0x1
    ori r10, r10, 0x1
    xoris r10, r10, 0x8000
    stw r10, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    lbz r5, 0x2(r9)
    extsb r5, r5
    stw r5, 0x14(r4)
    lwz r10, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r9, 0x24(r4)
    slwi r11, r10, 2
    lbzx r5, r5, r10
    slwi r10, r9, 1
    lwz r9, 0x34(r3)
    mullw r10, r10, r5
    lwz r5, 0x1c(r4)
    lfsx f0, r9, r11
    srawi r9, r10, 4
    subi r9, r9, 0x1
    ori r9, r9, 0x1
    neg r9, r9
    xoris r9, r9, 0x8000
    stw r9, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801C6104
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C6984
    L_801C6104:
    slwi r0, r0, 8
    b L_801C6984
    lbz r10, 0x1(r9)
    lis r11, 0x4330
    lis r5, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r10, r10
    lfd f2, lbl_8021A318@l(r5)
    stw r10, 0x14(r4)
    cmpwi r7, 0x20
    lwz r12, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r10, 0x24(r4)
    slwi r29, r12, 2
    lbzx r5, r5, r12
    slwi r12, r10, 1
    lwz r10, 0x34(r3)
    mullw r12, r12, r5
    stw r11, 0x10(r1)
    lfsx f0, r10, r29
    lwz r5, 0x1c(r4)
    stw r11, 0x8(r1)
    srawi r10, r12, 4
    subi r10, r10, 0x1
    ori r10, r10, 0x1
    xoris r10, r10, 0x8000
    stw r10, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    lbz r5, 0x2(r9)
    extsb r5, r5
    stw r5, 0x14(r4)
    lwz r10, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r9, 0x24(r4)
    slwi r11, r10, 2
    lbzx r5, r5, r10
    slwi r10, r9, 1
    lwz r9, 0x34(r3)
    mullw r10, r10, r5
    lwz r5, 0x1c(r4)
    lfsx f0, r9, r11
    srawi r9, r10, 4
    subi r9, r9, 0x1
    ori r9, r9, 0x1
    xoris r9, r9, 0x8000
    stw r9, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801C61F0
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C6984
    L_801C61F0:
    slwi r0, r0, 8
    b L_801C6984
    lbz r10, 0x1(r9)
    lis r5, 0x4330
    lis r9, lbl_8021A318@ha
    addi r7, r7, 0x5
    extsb r10, r10
    stw r5, 0x10(r1)
    lfd f2, lbl_8021A318@l(r9)
    cmpwi r7, 0x20
    stw r10, 0x14(r4)
    lwz r10, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r9, 0x24(r4)
    slwi r11, r10, 2
    lbzx r5, r5, r10
    slwi r10, r9, 1
    lwz r9, 0x34(r3)
    mullw r10, r10, r5
    lwz r5, 0x1c(r4)
    lfsx f0, r9, r11
    srawi r9, r10, 4
    subi r9, r9, 0x1
    ori r9, r9, 0x1
    xoris r9, r9, 0x8000
    stw r9, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801C6280
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C6984
    L_801C6280:
    slwi r0, r0, 5
    b L_801C6984
    addi r7, r7, 0x2
    cmpwi r7, 0x20
    blt L_801C62A8
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C6984
    L_801C62A8:
    slwi r0, r0, 2
    b L_801C6984
    lbz r10, 0x2(r9)
    lis r5, 0x4330
    lis r9, lbl_8021A318@ha
    addi r7, r7, 0x6
    extsb r10, r10
    stw r5, 0x10(r1)
    lfd f2, lbl_8021A318@l(r9)
    cmpwi r7, 0x20
    stw r10, 0x14(r4)
    lwz r10, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r9, 0x24(r4)
    slwi r11, r10, 2
    lbzx r5, r5, r10
    slwi r10, r9, 1
    lwz r9, 0x34(r3)
    mullw r10, r10, r5
    lwz r5, 0x1c(r4)
    lfsx f0, r9, r11
    srawi r9, r10, 4
    subi r9, r9, 0x1
    ori r9, r9, 0x1
    neg r9, r9
    xoris r9, r9, 0x8000
    stw r9, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801C633C
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C6984
    L_801C633C:
    slwi r0, r0, 6
    b L_801C6984
    lbz r10, 0x2(r9)
    lis r5, 0x4330
    lis r9, lbl_8021A318@ha
    addi r7, r7, 0x6
    extsb r10, r10
    stw r5, 0x10(r1)
    lfd f2, lbl_8021A318@l(r9)
    cmpwi r7, 0x20
    stw r10, 0x14(r4)
    lwz r10, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r9, 0x24(r4)
    slwi r11, r10, 2
    lbzx r5, r5, r10
    slwi r10, r9, 1
    lwz r9, 0x34(r3)
    mullw r10, r10, r5
    lwz r5, 0x1c(r4)
    lfsx f0, r9, r11
    srawi r9, r10, 4
    subi r9, r9, 0x1
    ori r9, r9, 0x1
    xoris r9, r9, 0x8000
    stw r9, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801C63CC
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C6984
    L_801C63CC:
    slwi r0, r0, 6
    b L_801C6984
    lbz r10, 0x3(r9)
    lis r5, 0x4330
    lis r9, lbl_8021A318@ha
    addi r7, r7, 0x7
    extsb r10, r10
    stw r5, 0x10(r1)
    lfd f2, lbl_8021A318@l(r9)
    cmpwi r7, 0x20
    stw r10, 0x14(r4)
    lwz r10, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r9, 0x24(r4)
    slwi r11, r10, 2
    lbzx r5, r5, r10
    slwi r10, r9, 1
    lwz r9, 0x34(r3)
    mullw r10, r10, r5
    lwz r5, 0x1c(r4)
    lfsx f0, r9, r11
    srawi r9, r10, 4
    subi r9, r9, 0x1
    ori r9, r9, 0x1
    neg r9, r9
    xoris r9, r9, 0x8000
    stw r9, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801C6460
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C6984
    L_801C6460:
    slwi r0, r0, 7
    b L_801C6984
    lbz r10, 0x3(r9)
    lis r5, 0x4330
    lis r9, lbl_8021A318@ha
    addi r7, r7, 0x7
    extsb r10, r10
    stw r5, 0x10(r1)
    lfd f2, lbl_8021A318@l(r9)
    cmpwi r7, 0x20
    stw r10, 0x14(r4)
    lwz r10, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r9, 0x24(r4)
    slwi r11, r10, 2
    lbzx r5, r5, r10
    slwi r10, r9, 1
    lwz r9, 0x34(r3)
    mullw r10, r10, r5
    lwz r5, 0x1c(r4)
    lfsx f0, r9, r11
    srawi r9, r10, 4
    subi r9, r9, 0x1
    ori r9, r9, 0x1
    xoris r9, r9, 0x8000
    stw r9, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801C64F0
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C6984
    L_801C64F0:
    slwi r0, r0, 7
    b L_801C6984
    lbz r10, 0x1(r9)
    lis r5, 0x4330
    lis r9, lbl_8021A318@ha
    addi r7, r7, 0x7
    extsb r10, r10
    stw r5, 0x10(r1)
    lfd f2, lbl_8021A318@l(r9)
    cmpwi r7, 0x20
    stw r10, 0x14(r4)
    lwz r10, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r9, 0x24(r4)
    slwi r11, r10, 2
    lbzx r5, r5, r10
    slwi r10, r9, 2
    lwz r9, 0x34(r3)
    mullw r10, r10, r5
    lwz r5, 0x1c(r4)
    lfsx f0, r9, r11
    srawi r9, r10, 4
    subi r9, r9, 0x1
    ori r9, r9, 0x1
    neg r9, r9
    xoris r9, r9, 0x8000
    stw r9, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801C6584
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C6984
    L_801C6584:
    slwi r0, r0, 7
    b L_801C6984
    lbz r10, 0x1(r9)
    lis r5, 0x4330
    lis r9, lbl_8021A318@ha
    addi r7, r7, 0x7
    extsb r10, r10
    stw r5, 0x10(r1)
    lfd f2, lbl_8021A318@l(r9)
    cmpwi r7, 0x20
    stw r10, 0x14(r4)
    lwz r10, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r9, 0x24(r4)
    slwi r11, r10, 2
    lbzx r5, r5, r10
    slwi r10, r9, 2
    lwz r9, 0x34(r3)
    mullw r10, r10, r5
    lwz r5, 0x1c(r4)
    lfsx f0, r9, r11
    srawi r9, r10, 4
    subi r9, r9, 0x1
    ori r9, r9, 0x1
    xoris r9, r9, 0x8000
    stw r9, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801C6614
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C6984
    L_801C6614:
    slwi r0, r0, 7
    b L_801C6984
    lbz r10, 0x4(r9)
    lis r5, 0x4330
    lis r9, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r10, r10
    stw r5, 0x10(r1)
    lfd f2, lbl_8021A318@l(r9)
    cmpwi r7, 0x20
    stw r10, 0x14(r4)
    lwz r10, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r9, 0x24(r4)
    slwi r11, r10, 2
    lbzx r5, r5, r10
    slwi r10, r9, 1
    lwz r9, 0x34(r3)
    mullw r10, r10, r5
    lwz r5, 0x1c(r4)
    lfsx f0, r9, r11
    srawi r9, r10, 4
    subi r9, r9, 0x1
    ori r9, r9, 0x1
    neg r9, r9
    xoris r9, r9, 0x8000
    stw r9, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801C66A8
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C6984
    L_801C66A8:
    slwi r0, r0, 8
    b L_801C6984
    lbz r10, 0x4(r9)
    lis r5, 0x4330
    lis r9, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r10, r10
    stw r5, 0x10(r1)
    lfd f2, lbl_8021A318@l(r9)
    cmpwi r7, 0x20
    stw r10, 0x14(r4)
    lwz r10, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r9, 0x24(r4)
    slwi r11, r10, 2
    lbzx r5, r5, r10
    slwi r10, r9, 1
    lwz r9, 0x34(r3)
    mullw r10, r10, r5
    lwz r5, 0x1c(r4)
    lfsx f0, r9, r11
    srawi r9, r10, 4
    subi r9, r9, 0x1
    ori r9, r9, 0x1
    xoris r9, r9, 0x8000
    stw r9, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801C6738
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C6984
    L_801C6738:
    slwi r0, r0, 8
    b L_801C6984
    lbz r10, 0x5(r9)
    lis r5, 0x4330
    lis r9, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r10, r10
    stw r5, 0x10(r1)
    lfd f2, lbl_8021A318@l(r9)
    cmpwi r7, 0x20
    stw r10, 0x14(r4)
    lwz r10, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r9, 0x24(r4)
    slwi r11, r10, 2
    lbzx r5, r5, r10
    slwi r10, r9, 1
    lwz r9, 0x34(r3)
    mullw r10, r10, r5
    lwz r5, 0x1c(r4)
    lfsx f0, r9, r11
    srawi r9, r10, 4
    subi r9, r9, 0x1
    ori r9, r9, 0x1
    neg r9, r9
    xoris r9, r9, 0x8000
    stw r9, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801C67CC
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C6984
    L_801C67CC:
    slwi r0, r0, 8
    b L_801C6984
    lbz r10, 0x5(r9)
    lis r5, 0x4330
    lis r9, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r10, r10
    stw r5, 0x10(r1)
    lfd f2, lbl_8021A318@l(r9)
    cmpwi r7, 0x20
    stw r10, 0x14(r4)
    lwz r10, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r9, 0x24(r4)
    slwi r11, r10, 2
    lbzx r5, r5, r10
    slwi r10, r9, 1
    lwz r9, 0x34(r3)
    mullw r10, r10, r5
    lwz r5, 0x1c(r4)
    lfsx f0, r9, r11
    srawi r9, r10, 4
    subi r9, r9, 0x1
    ori r9, r9, 0x1
    xoris r9, r9, 0x8000
    stw r9, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801C685C
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C6984
    L_801C685C:
    slwi r0, r0, 8
    b L_801C6984
    lbz r10, 0x1(r9)
    lis r5, 0x4330
    lis r9, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r10, r10
    stw r5, 0x10(r1)
    lfd f2, lbl_8021A318@l(r9)
    cmpwi r7, 0x20
    stw r10, 0x14(r4)
    lwz r5, 0x24(r4)
    lwz r11, 0x14(r4)
    lwz r9, 0x20(r4)
    mulli r10, r5, 0x6
    lwz r5, 0x34(r3)
    slwi r12, r11, 2
    lbzx r9, r9, r11
    lfsx f0, r5, r12
    mullw r9, r10, r9
    lwz r5, 0x1c(r4)
    srawi r9, r9, 4
    subi r9, r9, 0x1
    ori r9, r9, 0x1
    neg r9, r9
    xoris r9, r9, 0x8000
    stw r9, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r12
    blt L_801C68F0
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C6984
    L_801C68F0:
    slwi r0, r0, 8
    b L_801C6984
    lbz r10, 0x1(r9)
    lis r5, 0x4330
    lis r9, lbl_8021A318@ha
    addi r7, r7, 0x8
    extsb r10, r10
    stw r5, 0x10(r1)
    lfd f2, lbl_8021A318@l(r9)
    cmpwi r7, 0x20
    stw r10, 0x14(r4)
    lwz r5, 0x24(r4)
    lwz r11, 0x14(r4)
    lwz r9, 0x20(r4)
    mulli r10, r5, 0x6
    lwz r5, 0x34(r3)
    slwi r12, r11, 2
    lbzx r9, r9, r11
    lfsx f0, r5, r12
    mullw r9, r10, r9
    lwz r5, 0x1c(r4)
    srawi r9, r9, 4
    subi r9, r9, 0x1
    ori r9, r9, 0x1
    xoris r9, r9, 0x8000
    stw r9, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r12
    blt L_801C6980
    subi r7, r7, 0x20
    slw r0, r6, r7
    lwz r6, 0x0(r8)
    addi r8, r8, 0x4
    b L_801C6984
    L_801C6980:
    slwi r0, r0, 8
    L_801C6984:
    stw r0, 0x0(r3)
    stw r6, 0x4(r3)
    stw r7, 0x8(r3)
    stw r8, 0xc(r3)
    lwz r3, 0x14(r4)
    lwz r0, 0x10(r4)
    cmpw r3, r0
    beq L_801C69A8
    neg r3, r3
    L_801C69A8:
    stw r3, 0x14(r4)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r3, 0x14(r4)
    lwz r29, 0x24(r1)
    addi r1, r1, 0x30
    blr
}

asm void fn_801C69C4(void) {
    nofralloc
    stwu r1, -0x30(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    lwz r8, 0x8(r3)
    lwz r10, 0x0(r3)
    cmpwi r8, 0x0
    lwz r7, 0x4(r3)
    lwz r9, 0xc(r3)
    mr r6, r10
    beq L_801C69FC
    subfic r0, r8, 0x20
    srw r0, r7, r0
    or r6, r10, r0
    L_801C69FC:
    lwz r5, 0x2c(r4)
    srwi r0, r6, 22
    lbzx r0, r5, r0
    srwi. r29, r0, 4
    clrlwi r11, r0, 28
    beq L_801C6A34
    slw r6, r6, r11
    add r11, r11, r29
    srawi r0, r6, 1
    xoris r6, r0, 0x8000
    subfic r0, r29, 0x1f
    srwi r5, r6, 31
    sraw r0, r6, r0
    add r29, r5, r0
    L_801C6A34:
    add r8, r8, r11
    cmpwi r8, 0x20
    blt L_801C6A54
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6A58
    L_801C6A54:
    slw r6, r10, r11
    L_801C6A58:
    lwz r31, 0x28(r4)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    lis r11, lbl_8021A320@ha
    lwz r12, 0x0(r31)
    addi r10, r5, lbl_8021A318@l
    lis r5, jumptable_80297D38@ha
    stw r0, 0x8(r1)
    add r29, r29, r12
    lfd f1, 0x0(r10)
    xoris r0, r29, 0x8000
    stw r29, 0x0(r31)
    lfs f2, lbl_8021A320@l(r11)
    addi r5, r5, jumptable_80297D38@l
    stw r0, 0xc(r1)
    li r0, 0x0
    lwz r10, 0x1c(r4)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, 0x0(r10)
    stw r0, 0x10(r4)
    stw r0, 0x14(r4)
    lwz r10, 0x2c(r3)
    L_801C6AB8:
    cmpwi r8, 0x0
    mr r0, r6
    beq L_801C6AD0
    subfic r0, r8, 0x20
    srw r0, r7, r0
    or r0, r6, r0
    L_801C6AD0:
    srwi r11, r0, 24
    cmplwi r11, 0xff
    bgt L_801CAB8C
    slwi r11, r11, 2
    lwzx r11, r5, r11
    mtctr r11
    bctr
    lbz r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x6
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r31, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r31, 2
    lbzx r11, r11, r31
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x8(r1)
    lfsx f0, r12, r30
    stw r0, 0x10(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x2(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r30, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r30
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C6BD8
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C6BD8:
    slwi r6, r6, 6
    b L_801C6AB8
    lbz r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x6
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r30, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r29, r30, 2
    lbzx r11, r11, r30
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r29
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    lbzu r0, 0x2(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C6CC8
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C6CC8:
    slwi r6, r6, 6
    b L_801C6AB8
    lbz r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x7
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x3(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C6DBC
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C6DBC:
    slwi r6, r6, 7
    b L_801C6AB8
    lbz r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x7
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x3(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C6EAC
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C6EAC:
    slwi r6, r6, 7
    b L_801C6AB8
    lbz r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C6FA0
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C6FA0:
    slwi r6, r6, 8
    b L_801C6AB8
    lbz r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C7090
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C7090:
    slwi r6, r6, 8
    b L_801C6AB8
    lbz r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x2(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 2
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C7184
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C7184:
    slwi r6, r6, 8
    b L_801C6AB8
    lbz r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x2(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 2
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C7274
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C7274:
    slwi r6, r6, 8
    b L_801C6AB8
    lbzu r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x3
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C7308
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C7308:
    slwi r6, r6, 3
    b L_801C6AB8
    lbz r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x6
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x2(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C73F8
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C73F8:
    slwi r6, r6, 6
    b L_801C6AB8
    lbz r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x6
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x2(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C74E4
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C74E4:
    slwi r6, r6, 6
    b L_801C6AB8
    lbz r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x7
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x3(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C75D4
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C75D4:
    slwi r6, r6, 7
    b L_801C6AB8
    lbz r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x7
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x3(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C76C0
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C76C0:
    slwi r6, r6, 7
    b L_801C6AB8
    lbz r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C77B0
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C77B0:
    slwi r6, r6, 8
    b L_801C6AB8
    lbz r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C789C
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C789C:
    slwi r6, r6, 8
    b L_801C6AB8
    lbz r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x2(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 2
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C798C
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C798C:
    slwi r6, r6, 8
    b L_801C6AB8
    lbz r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x2(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 2
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C7A78
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C7A78:
    slwi r6, r6, 8
    b L_801C6AB8
    lbzu r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x3
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C7B08
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C7B08:
    slwi r6, r6, 3
    b L_801C6AB8
    lbz r12, 0x2(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x7
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x3(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C7BFC
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C7BFC:
    slwi r6, r6, 7
    b L_801C6AB8
    lbz r12, 0x2(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x7
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x3(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C7CEC
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C7CEC:
    slwi r6, r6, 7
    b L_801C6AB8
    lbz r12, 0x2(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C7DE0
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C7DE0:
    slwi r6, r6, 8
    b L_801C6AB8
    lbz r12, 0x2(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C7ED0
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C7ED0:
    slwi r6, r6, 8
    b L_801C6AB8
    lbzu r12, 0x2(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x4
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C7F64
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C7F64:
    slwi r6, r6, 4
    b L_801C6AB8
    lbz r12, 0x2(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x7
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x3(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C8054
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C8054:
    slwi r6, r6, 7
    b L_801C6AB8
    lbz r12, 0x2(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x7
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x3(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C8140
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C8140:
    slwi r6, r6, 7
    b L_801C6AB8
    lbz r12, 0x2(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C8230
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C8230:
    slwi r6, r6, 8
    b L_801C6AB8
    lbz r12, 0x2(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C831C
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C831C:
    slwi r6, r6, 8
    b L_801C6AB8
    lbzu r12, 0x2(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x4
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C83AC
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C83AC:
    slwi r6, r6, 4
    b L_801C6AB8
    lbz r12, 0x3(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C84A0
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C84A0:
    slwi r6, r6, 8
    b L_801C6AB8
    lbz r12, 0x3(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C8590
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C8590:
    slwi r6, r6, 8
    b L_801C6AB8
    lbzu r12, 0x3(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x5
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C8624
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C8624:
    slwi r6, r6, 5
    b L_801C6AB8
    lbz r12, 0x3(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C8714
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C8714:
    slwi r6, r6, 8
    b L_801C6AB8
    lbz r12, 0x3(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 1
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x4(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C8800
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C8800:
    slwi r6, r6, 8
    b L_801C6AB8
    lbzu r12, 0x3(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x5
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C8890
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C8890:
    slwi r6, r6, 5
    b L_801C6AB8
    lbz r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 2
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x2(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C8984
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C8984:
    slwi r6, r6, 8
    b L_801C6AB8
    lbz r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 2
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x2(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C8A74
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C8A74:
    slwi r6, r6, 8
    b L_801C6AB8
    lbzu r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x5
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 2
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C8B08
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C8B08:
    slwi r6, r6, 5
    b L_801C6AB8
    lbz r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 2
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x2(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C8BF8
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C8BF8:
    slwi r6, r6, 8
    b L_801C6AB8
    lbz r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    lfd f2, lbl_8021A318@l(r11)
    stw r12, 0x14(r4)
    cmpwi r8, 0x20
    lwz r29, 0x14(r4)
    lwz r11, 0x20(r4)
    lwz r12, 0x24(r4)
    slwi r30, r29, 2
    lbzx r11, r11, r29
    slwi r31, r12, 2
    lwz r12, 0x34(r3)
    mullw r31, r31, r11
    stw r0, 0x10(r1)
    lfsx f0, r12, r30
    stw r0, 0x8(r1)
    lwz r11, 0x1c(r4)
    srawi r12, r31, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    lbzu r0, 0x2(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C8CE4
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C8CE4:
    slwi r6, r6, 8
    b L_801C6AB8
    lbzu r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x5
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 2
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C8D74
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C8D74:
    slwi r6, r6, 5
    b L_801C6AB8
    lbzu r12, 0x4(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x6
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C8E08
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C8E08:
    slwi r6, r6, 6
    b L_801C6AB8
    lbzu r12, 0x4(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x6
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C8E98
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C8E98:
    slwi r6, r6, 6
    b L_801C6AB8
    lbzu r12, 0x5(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x6
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C8F2C
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C8F2C:
    slwi r6, r6, 6
    b L_801C6AB8
    lbzu r12, 0x5(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x6
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C8FBC
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C8FBC:
    slwi r6, r6, 6
    b L_801C6AB8
    lbzu r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x6
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x6
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C9050
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C9050:
    slwi r6, r6, 6
    b L_801C6AB8
    lbzu r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x6
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r29, 0x14(r4)
    lwz r12, 0x20(r4)
    mulli r31, r0, 0x6
    lwz r11, 0x34(r3)
    slwi r30, r29, 2
    lbzx r0, r12, r29
    lfsx f0, r11, r30
    mullw r0, r31, r0
    lwz r11, 0x1c(r4)
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r30
    blt L_801C90E0
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C90E0:
    slwi r6, r6, 6
    b L_801C6AB8
    slwi r0, r0, 1
    lwz r12, 0x10(r3)
    rlwinm r11, r0, 9, 23, 29
    lwzx r29, r12, r11
    clrlwi r11, r29, 24
    stw r11, 0x0(r4)
    lwz r11, 0x0(r4)
    cmpwi r11, 0x40
    beq L_801C9138
    srwi r12, r29, 16
    srwi r11, r29, 8
    stw r12, 0xc(r4)
    extsb r11, r11
    stw r11, 0x4(r4)
    lwz r11, 0xc(r4)
    subfic r11, r11, 0x21
    srw r0, r0, r11
    clrlwi r0, r0, 31
    stw r0, 0x8(r4)
    b L_801C919C
    L_801C9138:
    extrwi r11, r0, 16, 5
    li r12, 0x14
    srawi r29, r11, 2
    srwi r11, r29, 8
    extsb r11, r11
    extsb r29, r29
    stw r11, 0x0(r4)
    clrlwi. r11, r29, 25
    stw r12, 0xc(r4)
    bne L_801C9178
    lwz r11, 0xc(r4)
    extrwi r12, r0, 8, 19
    slwi r31, r29, 1
    addi r0, r11, 0x8
    stw r0, 0xc(r4)
    or r29, r31, r12
    L_801C9178:
    cmpwi r29, 0x0
    bge L_801C9190
    li r0, 0x1
    neg r29, r29
    stw r0, 0x8(r4)
    b L_801C9198
    L_801C9190:
    li r0, 0x0
    stw r0, 0x8(r4)
    L_801C9198:
    stw r29, 0x4(r4)
    L_801C919C:
    lwz r0, 0xc(r4)
    add r8, r8, r0
    cmpwi r8, 0x20
    blt L_801C91C0
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C91C4
    L_801C91C0:
    slw r6, r6, r0
    L_801C91C4:
    lwz r0, 0x0(r4)
    add r10, r0, r10
    lbzu r0, 0x1(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x4(r4)
    lwz r11, 0x24(r4)
    slwi r12, r0, 1
    lwz r0, 0x8(r4)
    mullw r11, r12, r11
    lwz r12, 0x20(r4)
    lwz r29, 0x14(r4)
    cmpwi r0, 0x0
    lbzx r0, r12, r29
    mullw r0, r0, r11
    srawi r11, r0, 4
    subi r0, r11, 0x1
    ori r0, r0, 0x1
    beq L_801C9214
    neg r0, r0
    L_801C9214:
    xoris r11, r0, 0x8000
    lis r0, 0x4330
    stw r11, 0x14(r1)
    lis r12, lbl_8021A318@ha
    lfd f2, lbl_8021A318@l(r12)
    stw r0, 0x10(r1)
    slwi r0, r29, 2
    lwz r11, 0x34(r3)
    lfd f1, 0x10(r1)
    lfsx f0, r11, r0
    fsubs f1, f1, f2
    lwz r11, 0x1c(r4)
    fmuls f0, f1, f0
    stfsx f0, r11, r0
    b L_801C6AB8
    lbzu r12, 0x6(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x7
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C92DC
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C92DC:
    slwi r6, r6, 7
    b L_801C6AB8
    lbzu r12, 0x6(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x7
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C936C
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C936C:
    slwi r6, r6, 7
    b L_801C6AB8
    lbzu r12, 0x2(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x7
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 2
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C9400
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C9400:
    slwi r6, r6, 7
    b L_801C6AB8
    lbzu r12, 0x2(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x7
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 2
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C9490
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C9490:
    slwi r6, r6, 7
    b L_801C6AB8
    lbzu r12, 0x7(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x7
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C9524
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C9524:
    slwi r6, r6, 7
    b L_801C6AB8
    lbzu r12, 0x7(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x7
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C95B4
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C95B4:
    slwi r6, r6, 7
    b L_801C6AB8
    lbzu r12, 0x8(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x7
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C9648
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C9648:
    slwi r6, r6, 7
    b L_801C6AB8
    lbzu r12, 0x8(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x7
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C96D8
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C96D8:
    slwi r6, r6, 7
    b L_801C6AB8
    lbzu r12, 0x9(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C976C
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C976C:
    slwi r6, r6, 8
    b L_801C6AB8
    lbzu r12, 0x9(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C97FC
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C97FC:
    slwi r6, r6, 8
    b L_801C6AB8
    lbzu r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 3
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C9890
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C9890:
    slwi r6, r6, 8
    b L_801C6AB8
    lbzu r12, 0x1(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 3
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C9920
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C9920:
    slwi r6, r6, 8
    b L_801C6AB8
    lbzu r12, 0xa(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C99B4
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C99B4:
    slwi r6, r6, 8
    b L_801C6AB8
    lbzu r12, 0xa(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 1
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C9A44
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C9A44:
    slwi r6, r6, 8
    b L_801C6AB8
    lbzu r12, 0x3(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 2
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C9AD8
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C9AD8:
    slwi r6, r6, 8
    b L_801C6AB8
    lbzu r12, 0x3(r10)
    lis r0, 0x4330
    lis r11, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r12, r12
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r11)
    cmpwi r8, 0x20
    stw r12, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r11, 0x20(r4)
    slwi r29, r0, 2
    lwz r12, 0x24(r4)
    lbzx r0, r11, r0
    slwi r11, r12, 2
    lwz r12, 0x34(r3)
    mullw r0, r11, r0
    lwz r11, 0x1c(r4)
    lfsx f0, r12, r29
    srawi r12, r0, 4
    subi r0, r12, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r11, r29
    blt L_801C9B68
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C9B68:
    slwi r6, r6, 8
    b L_801C6AB8
    extrwi r12, r0, 16, 6
    li r11, 0x14
    srawi r29, r12, 2
    slwi r12, r0, 1
    srwi r0, r29, 8
    extsb r29, r29
    extsb r0, r0
    stw r0, 0x0(r4)
    clrlwi. r0, r29, 25
    stw r11, 0xc(r4)
    bne L_801C9BB4
    lwz r11, 0xc(r4)
    slwi r31, r29, 1
    extrwi r12, r12, 8, 19
    addi r0, r11, 0x8
    stw r0, 0xc(r4)
    or r29, r31, r12
    L_801C9BB4:
    cmpwi r29, 0x0
    bge L_801C9BCC
    li r0, 0x1
    neg r29, r29
    stw r0, 0x8(r4)
    b L_801C9BD4
    L_801C9BCC:
    li r0, 0x0
    stw r0, 0x8(r4)
    L_801C9BD4:
    stw r29, 0x4(r4)
    lwz r0, 0x0(r4)
    add r10, r0, r10
    lbzu r0, 0x1(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x4(r4)
    lwz r11, 0x24(r4)
    slwi r12, r0, 1
    lwz r0, 0x8(r4)
    mullw r11, r12, r11
    lwz r12, 0x20(r4)
    lwz r29, 0x14(r4)
    cmpwi r0, 0x0
    lbzx r0, r12, r29
    mullw r0, r0, r11
    srawi r11, r0, 4
    subi r0, r11, 0x1
    ori r0, r0, 0x1
    beq L_801C9C28
    neg r0, r0
    L_801C9C28:
    xoris r11, r0, 0x8000
    lis r0, 0x4330
    stw r11, 0x14(r1)
    lis r12, lbl_8021A318@ha
    lfd f2, lbl_8021A318@l(r12)
    stw r0, 0x10(r1)
    slwi r0, r29, 2
    lwz r11, 0x34(r3)
    lfd f1, 0x10(r1)
    lfsx f0, r11, r0
    fsubs f1, f1, f2
    lwz r11, 0x1c(r4)
    fmuls f0, f1, f0
    stfsx f0, r11, r0
    lwz r0, 0xc(r4)
    add r8, r8, r0
    cmpwi r8, 0x20
    blt L_801C9C84
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C6AB8
    L_801C9C84:
    slw r6, r6, r0
    b L_801C6AB8
    li r12, 0xb
    rlwinm r11, r0, 11, 22, 30
    stw r12, 0xc(r4)
    extrwi r0, r0, 1, 10
    lwz r12, 0x14(r3)
    lhax r11, r12, r11
    clrlwi r12, r11, 24
    srwi r11, r11, 8
    stw r12, 0x0(r4)
    extsb r11, r11
    stw r11, 0x4(r4)
    stw r0, 0x8(r4)
    lwz r0, 0xc(r4)
    add r8, r8, r0
    cmpwi r8, 0x20
    blt L_801C9CE0
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C9CE4
    L_801C9CE0:
    slw r6, r6, r0
    L_801C9CE4:
    lwz r0, 0x0(r4)
    add r10, r0, r10
    lbzu r0, 0x1(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x4(r4)
    lwz r11, 0x24(r4)
    slwi r12, r0, 1
    lwz r0, 0x8(r4)
    mullw r11, r12, r11
    lwz r12, 0x20(r4)
    lwz r29, 0x14(r4)
    cmpwi r0, 0x0
    lbzx r0, r12, r29
    mullw r0, r0, r11
    srawi r11, r0, 4
    subi r0, r11, 0x1
    ori r0, r0, 0x1
    beq L_801C9D34
    neg r0, r0
    L_801C9D34:
    xoris r11, r0, 0x8000
    lis r0, 0x4330
    stw r11, 0x14(r1)
    lis r12, lbl_8021A318@ha
    lfd f2, lbl_8021A318@l(r12)
    stw r0, 0x10(r1)
    slwi r0, r29, 2
    lwz r11, 0x34(r3)
    lfd f1, 0x10(r1)
    lfsx f0, r11, r0
    fsubs f1, f1, f2
    lwz r11, 0x1c(r4)
    fmuls f0, f1, f0
    stfsx f0, r11, r0
    b L_801C6AB8
    li r12, 0xd
    rlwinm r11, r0, 13, 20, 30
    stw r12, 0xc(r4)
    extrwi r0, r0, 1, 12
    lwz r12, 0x18(r3)
    lhax r11, r12, r11
    clrlwi r12, r11, 24
    srwi r11, r11, 8
    stw r12, 0x0(r4)
    extsb r11, r11
    stw r11, 0x4(r4)
    stw r0, 0x8(r4)
    lwz r0, 0xc(r4)
    add r8, r8, r0
    cmpwi r8, 0x20
    blt L_801C9DC4
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C9DC8
    L_801C9DC4:
    slw r6, r6, r0
    L_801C9DC8:
    lwz r0, 0x0(r4)
    add r10, r0, r10
    lbzu r0, 0x1(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x4(r4)
    lwz r11, 0x24(r4)
    slwi r12, r0, 1
    lwz r0, 0x8(r4)
    mullw r11, r12, r11
    lwz r12, 0x20(r4)
    lwz r29, 0x14(r4)
    cmpwi r0, 0x0
    lbzx r0, r12, r29
    mullw r0, r0, r11
    srawi r11, r0, 4
    subi r0, r11, 0x1
    ori r0, r0, 0x1
    beq L_801C9E18
    neg r0, r0
    L_801C9E18:
    xoris r11, r0, 0x8000
    lis r0, 0x4330
    stw r11, 0x14(r1)
    lis r12, lbl_8021A318@ha
    lfd f2, lbl_8021A318@l(r12)
    stw r0, 0x10(r1)
    slwi r0, r29, 2
    lwz r11, 0x34(r3)
    lfd f1, 0x10(r1)
    lfsx f0, r11, r0
    fsubs f1, f1, f2
    lwz r11, 0x1c(r4)
    fmuls f0, f1, f0
    stfsx f0, r11, r0
    b L_801C6AB8
    slwi r0, r0, 1
    srwi. r11, r0, 24
    beq L_801C9E7C
    li r11, 0xe
    srwi r0, r0, 19
    stw r11, 0xc(r4)
    clrrwi r11, r0, 1
    lwz r12, 0x1c(r3)
    lhax r11, r12, r11
    b L_801C9EDC
    L_801C9E7C:
    slwi. r11, r0, 8
    bge L_801C9EA0
    li r11, 0xf
    extrwi r0, r0, 5, 9
    stw r11, 0xc(r4)
    clrrwi r11, r0, 1
    lwz r12, 0x20(r3)
    lhax r11, r12, r11
    b L_801C9EDC
    L_801C9EA0:
    slwi. r11, r0, 9
    bge L_801C9EC4
    li r11, 0x10
    extrwi r0, r0, 5, 10
    stw r11, 0xc(r4)
    clrrwi r11, r0, 1
    lwz r12, 0x24(r3)
    lhax r11, r12, r11
    b L_801C9EDC
    L_801C9EC4:
    li r11, 0x11
    extrwi r0, r0, 5, 11
    stw r11, 0xc(r4)
    clrrwi r11, r0, 1
    lwz r12, 0x28(r3)
    lhax r11, r12, r11
    L_801C9EDC:
    clrlwi r12, r11, 24
    srwi r11, r11, 8
    stw r12, 0x0(r4)
    extsb r11, r11
    clrlwi r0, r0, 31
    stw r11, 0x4(r4)
    stw r0, 0x8(r4)
    lwz r0, 0xc(r4)
    add r8, r8, r0
    cmpwi r8, 0x20
    blt L_801C9F1C
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801C9F20
    L_801C9F1C:
    slw r6, r6, r0
    L_801C9F20:
    lwz r0, 0x0(r4)
    add r10, r0, r10
    lbzu r0, 0x1(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x4(r4)
    lwz r11, 0x24(r4)
    slwi r12, r0, 1
    lwz r0, 0x8(r4)
    mullw r11, r12, r11
    lwz r12, 0x20(r4)
    lwz r29, 0x14(r4)
    cmpwi r0, 0x0
    lbzx r0, r12, r29
    mullw r0, r0, r11
    srawi r11, r0, 4
    subi r0, r11, 0x1
    ori r0, r0, 0x1
    beq L_801C9F70
    neg r0, r0
    L_801C9F70:
    xoris r11, r0, 0x8000
    lis r0, 0x4330
    stw r11, 0x14(r1)
    lis r12, lbl_8021A318@ha
    lfd f2, lbl_8021A318@l(r12)
    stw r0, 0x10(r1)
    slwi r0, r29, 2
    lwz r11, 0x34(r3)
    lfd f1, 0x10(r1)
    lfsx f0, r11, r0
    fsubs f1, f1, f2
    lwz r11, 0x1c(r4)
    fmuls f0, f1, f0
    stfsx f0, r11, r0
    b L_801C6AB8
    lbz r11, 0x1(r10)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r5)
    stw r11, 0x14(r4)
    cmpwi r8, 0x20
    lwz r12, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r5, r5, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r5
    stw r0, 0x10(r1)
    lfsx f0, r11, r29
    stw r0, 0x8(r1)
    lwz r5, 0x1c(r4)
    srawi r11, r12, 4
    subi r0, r11, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    lbz r0, 0x2(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r5, 0x20(r4)
    slwi r11, r0, 2
    lwz r10, 0x24(r4)
    lbzx r0, r5, r0
    slwi r5, r10, 1
    lwz r10, 0x34(r3)
    mullw r0, r5, r0
    lwz r5, 0x1c(r4)
    lfsx f0, r10, r11
    srawi r10, r0, 4
    subi r0, r10, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801CA098
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801CAB8C
    L_801CA098:
    slwi r6, r6, 8
    b L_801CAB8C
    lbz r11, 0x1(r10)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r5)
    stw r11, 0x14(r4)
    cmpwi r8, 0x20
    lwz r12, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r5, r5, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r5
    stw r0, 0x10(r1)
    lfsx f0, r11, r29
    stw r0, 0x8(r1)
    lwz r5, 0x1c(r4)
    srawi r11, r12, 4
    subi r0, r11, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    lbz r0, 0x2(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r5, 0x20(r4)
    slwi r11, r0, 2
    lwz r10, 0x24(r4)
    lbzx r0, r5, r0
    slwi r5, r10, 1
    lwz r10, 0x34(r3)
    mullw r0, r5, r0
    lwz r5, 0x1c(r4)
    lfsx f0, r10, r11
    srawi r10, r0, 4
    subi r0, r10, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801CA188
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801CAB8C
    L_801CA188:
    slwi r6, r6, 8
    b L_801CAB8C
    lbz r10, 0x1(r10)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r8, r8, 0x5
    extsb r10, r10
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r8, 0x20
    stw r10, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r5, 0x20(r4)
    slwi r11, r0, 2
    lwz r10, 0x24(r4)
    lbzx r0, r5, r0
    slwi r5, r10, 1
    lwz r10, 0x34(r3)
    mullw r0, r5, r0
    lwz r5, 0x1c(r4)
    lfsx f0, r10, r11
    srawi r10, r0, 4
    subi r0, r10, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801CA21C
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801CAB8C
    L_801CA21C:
    slwi r6, r6, 5
    b L_801CAB8C
    lbz r11, 0x1(r10)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r5)
    stw r11, 0x14(r4)
    cmpwi r8, 0x20
    lwz r12, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r5, r5, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r5
    stw r0, 0x10(r1)
    lfsx f0, r11, r29
    stw r0, 0x8(r1)
    lwz r5, 0x1c(r4)
    srawi r11, r12, 4
    subi r0, r11, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    lbz r0, 0x2(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r5, 0x20(r4)
    slwi r11, r0, 2
    lwz r10, 0x24(r4)
    lbzx r0, r5, r0
    slwi r5, r10, 1
    lwz r10, 0x34(r3)
    mullw r0, r5, r0
    lwz r5, 0x1c(r4)
    lfsx f0, r10, r11
    srawi r10, r0, 4
    subi r0, r10, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801CA30C
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801CAB8C
    L_801CA30C:
    slwi r6, r6, 8
    b L_801CAB8C
    lbz r11, 0x1(r10)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r11, r11
    lfd f2, lbl_8021A318@l(r5)
    stw r11, 0x14(r4)
    cmpwi r8, 0x20
    lwz r12, 0x14(r4)
    lwz r5, 0x20(r4)
    lwz r11, 0x24(r4)
    slwi r29, r12, 2
    lbzx r5, r5, r12
    slwi r12, r11, 1
    lwz r11, 0x34(r3)
    mullw r12, r12, r5
    stw r0, 0x10(r1)
    lfsx f0, r11, r29
    stw r0, 0x8(r1)
    lwz r5, 0x1c(r4)
    srawi r11, r12, 4
    subi r0, r11, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    lbz r0, 0x2(r10)
    extsb r0, r0
    stw r0, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r5, 0x20(r4)
    slwi r11, r0, 2
    lwz r10, 0x24(r4)
    lbzx r0, r5, r0
    slwi r5, r10, 1
    lwz r10, 0x34(r3)
    mullw r0, r5, r0
    lwz r5, 0x1c(r4)
    lfsx f0, r10, r11
    srawi r10, r0, 4
    subi r0, r10, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801CA3F8
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801CAB8C
    L_801CA3F8:
    slwi r6, r6, 8
    b L_801CAB8C
    lbz r10, 0x1(r10)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r8, r8, 0x5
    extsb r10, r10
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r8, 0x20
    stw r10, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r5, 0x20(r4)
    slwi r11, r0, 2
    lwz r10, 0x24(r4)
    lbzx r0, r5, r0
    slwi r5, r10, 1
    lwz r10, 0x34(r3)
    mullw r0, r5, r0
    lwz r5, 0x1c(r4)
    lfsx f0, r10, r11
    srawi r10, r0, 4
    subi r0, r10, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801CA488
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801CAB8C
    L_801CA488:
    slwi r6, r6, 5
    b L_801CAB8C
    addi r8, r8, 0x2
    cmpwi r8, 0x20
    blt L_801CA4B0
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801CAB8C
    L_801CA4B0:
    slwi r6, r6, 2
    b L_801CAB8C
    lbz r10, 0x2(r10)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r8, r8, 0x6
    extsb r10, r10
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r8, 0x20
    stw r10, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r5, 0x20(r4)
    slwi r11, r0, 2
    lwz r10, 0x24(r4)
    lbzx r0, r5, r0
    slwi r5, r10, 1
    lwz r10, 0x34(r3)
    mullw r0, r5, r0
    lwz r5, 0x1c(r4)
    lfsx f0, r10, r11
    srawi r10, r0, 4
    subi r0, r10, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801CA544
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801CAB8C
    L_801CA544:
    slwi r6, r6, 6
    b L_801CAB8C
    lbz r10, 0x2(r10)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r8, r8, 0x6
    extsb r10, r10
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r8, 0x20
    stw r10, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r5, 0x20(r4)
    slwi r11, r0, 2
    lwz r10, 0x24(r4)
    lbzx r0, r5, r0
    slwi r5, r10, 1
    lwz r10, 0x34(r3)
    mullw r0, r5, r0
    lwz r5, 0x1c(r4)
    lfsx f0, r10, r11
    srawi r10, r0, 4
    subi r0, r10, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801CA5D4
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801CAB8C
    L_801CA5D4:
    slwi r6, r6, 6
    b L_801CAB8C
    lbz r10, 0x3(r10)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r8, r8, 0x7
    extsb r10, r10
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r8, 0x20
    stw r10, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r5, 0x20(r4)
    slwi r11, r0, 2
    lwz r10, 0x24(r4)
    lbzx r0, r5, r0
    slwi r5, r10, 1
    lwz r10, 0x34(r3)
    mullw r0, r5, r0
    lwz r5, 0x1c(r4)
    lfsx f0, r10, r11
    srawi r10, r0, 4
    subi r0, r10, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801CA668
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801CAB8C
    L_801CA668:
    slwi r6, r6, 7
    b L_801CAB8C
    lbz r10, 0x3(r10)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r8, r8, 0x7
    extsb r10, r10
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r8, 0x20
    stw r10, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r5, 0x20(r4)
    slwi r11, r0, 2
    lwz r10, 0x24(r4)
    lbzx r0, r5, r0
    slwi r5, r10, 1
    lwz r10, 0x34(r3)
    mullw r0, r5, r0
    lwz r5, 0x1c(r4)
    lfsx f0, r10, r11
    srawi r10, r0, 4
    subi r0, r10, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801CA6F8
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801CAB8C
    L_801CA6F8:
    slwi r6, r6, 7
    b L_801CAB8C
    lbz r10, 0x1(r10)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r8, r8, 0x7
    extsb r10, r10
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r8, 0x20
    stw r10, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r5, 0x20(r4)
    slwi r11, r0, 2
    lwz r10, 0x24(r4)
    lbzx r0, r5, r0
    slwi r5, r10, 2
    lwz r10, 0x34(r3)
    mullw r0, r5, r0
    lwz r5, 0x1c(r4)
    lfsx f0, r10, r11
    srawi r10, r0, 4
    subi r0, r10, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801CA78C
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801CAB8C
    L_801CA78C:
    slwi r6, r6, 7
    b L_801CAB8C
    lbz r10, 0x1(r10)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r8, r8, 0x7
    extsb r10, r10
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r8, 0x20
    stw r10, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r5, 0x20(r4)
    slwi r11, r0, 2
    lwz r10, 0x24(r4)
    lbzx r0, r5, r0
    slwi r5, r10, 2
    lwz r10, 0x34(r3)
    mullw r0, r5, r0
    lwz r5, 0x1c(r4)
    lfsx f0, r10, r11
    srawi r10, r0, 4
    subi r0, r10, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801CA81C
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801CAB8C
    L_801CA81C:
    slwi r6, r6, 7
    b L_801CAB8C
    lbz r10, 0x4(r10)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r10, r10
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r8, 0x20
    stw r10, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r5, 0x20(r4)
    slwi r11, r0, 2
    lwz r10, 0x24(r4)
    lbzx r0, r5, r0
    slwi r5, r10, 1
    lwz r10, 0x34(r3)
    mullw r0, r5, r0
    lwz r5, 0x1c(r4)
    lfsx f0, r10, r11
    srawi r10, r0, 4
    subi r0, r10, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801CA8B0
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801CAB8C
    L_801CA8B0:
    slwi r6, r6, 8
    b L_801CAB8C
    lbz r10, 0x4(r10)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r10, r10
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r8, 0x20
    stw r10, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r5, 0x20(r4)
    slwi r11, r0, 2
    lwz r10, 0x24(r4)
    lbzx r0, r5, r0
    slwi r5, r10, 1
    lwz r10, 0x34(r3)
    mullw r0, r5, r0
    lwz r5, 0x1c(r4)
    lfsx f0, r10, r11
    srawi r10, r0, 4
    subi r0, r10, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801CA940
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801CAB8C
    L_801CA940:
    slwi r6, r6, 8
    b L_801CAB8C
    lbz r10, 0x5(r10)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r10, r10
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r8, 0x20
    stw r10, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r5, 0x20(r4)
    slwi r11, r0, 2
    lwz r10, 0x24(r4)
    lbzx r0, r5, r0
    slwi r5, r10, 1
    lwz r10, 0x34(r3)
    mullw r0, r5, r0
    lwz r5, 0x1c(r4)
    lfsx f0, r10, r11
    srawi r10, r0, 4
    subi r0, r10, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801CA9D4
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801CAB8C
    L_801CA9D4:
    slwi r6, r6, 8
    b L_801CAB8C
    lbz r10, 0x5(r10)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r10, r10
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r8, 0x20
    stw r10, 0x14(r4)
    lwz r0, 0x14(r4)
    lwz r5, 0x20(r4)
    slwi r11, r0, 2
    lwz r10, 0x24(r4)
    lbzx r0, r5, r0
    slwi r5, r10, 1
    lwz r10, 0x34(r3)
    mullw r0, r5, r0
    lwz r5, 0x1c(r4)
    lfsx f0, r10, r11
    srawi r10, r0, 4
    subi r0, r10, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r11
    blt L_801CAA64
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801CAB8C
    L_801CAA64:
    slwi r6, r6, 8
    b L_801CAB8C
    lbz r10, 0x1(r10)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r10, r10
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r8, 0x20
    stw r10, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    mulli r11, r0, 0x6
    lwz r5, 0x34(r3)
    slwi r29, r12, 2
    lbzx r0, r10, r12
    lfsx f0, r5, r29
    mullw r0, r11, r0
    lwz r5, 0x1c(r4)
    srawi r10, r0, 4
    subi r0, r10, 0x1
    ori r0, r0, 0x1
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    blt L_801CAAF8
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801CAB8C
    L_801CAAF8:
    slwi r6, r6, 8
    b L_801CAB8C
    lbz r10, 0x1(r10)
    lis r0, 0x4330
    lis r5, lbl_8021A318@ha
    addi r8, r8, 0x8
    extsb r10, r10
    stw r0, 0x10(r1)
    lfd f2, lbl_8021A318@l(r5)
    cmpwi r8, 0x20
    stw r10, 0x14(r4)
    lwz r0, 0x24(r4)
    lwz r12, 0x14(r4)
    lwz r10, 0x20(r4)
    mulli r11, r0, 0x6
    lwz r5, 0x34(r3)
    slwi r29, r12, 2
    lbzx r0, r10, r12
    lfsx f0, r5, r29
    mullw r0, r11, r0
    lwz r5, 0x1c(r4)
    srawi r10, r0, 4
    subi r0, r10, 0x1
    ori r0, r0, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfsx f0, r5, r29
    blt L_801CAB88
    subi r8, r8, 0x20
    slw r6, r7, r8
    lwz r7, 0x0(r9)
    addi r9, r9, 0x4
    b L_801CAB8C
    L_801CAB88:
    slwi r6, r6, 8
    L_801CAB8C:
    stw r6, 0x0(r3)
    stw r7, 0x4(r3)
    stw r8, 0x8(r3)
    stw r9, 0xc(r3)
    lwz r3, 0x14(r4)
    lwz r0, 0x10(r4)
    cmpw r3, r0
    beq L_801CABB0
    neg r3, r3
    L_801CABB0:
    stw r3, 0x14(r4)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r3, 0x14(r4)
    lwz r29, 0x24(r1)
    addi r1, r1, 0x30
    blr
}

asm void fn_801CABCC(void) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    lwz r4, 0x34c8(r3)
    lwz r31, 0x1ffc(r3)
    cmplwi r4, 0x0
    bne L_801CABF8
    li r6, 0x0
    b L_801CAC10
    L_801CABF8:
    lwz r0, 0x40(r31)
    cmpwi r0, 0x0
    ble L_801CAC0C
    li r6, 0x0
    b L_801CAC10
    L_801CAC0C:
    addi r6, r4, 0xd0c
    L_801CAC10:
    cmplwi r6, 0x0
    bne L_801CAC20
    li r3, 0x0
    b L_801CAC84
    L_801CAC20:
    lwz r0, 0x34(r31)
    lwz r30, 0x0(r31)
    cmpwi r0, 0x0
    beq L_801CAC38
    li r3, 0x0
    b L_801CAC84
    L_801CAC38:
    lwz r0, 0x0(r6)
    cmpwi r0, 0x0
    bne L_801CAC4C
    li r3, 0x0
    b L_801CAC84
    L_801CAC4C:
    lwz r4, 0xc(r6)
    mr r3, r30
    lwz r5, 0x10(r6)
    lwz r6, 0x14(r6)
    bl fn_8019EB9C
    mr r3, r30
    li r4, 0x0
    bl fn_801A2278
    li r0, 0x1
    lis r3, fn_801CB4C4@ha
    stw r0, 0x34(r31)
    addi r0, r3, fn_801CB4C4@l
    li r3, 0x0
    stw r0, 0x3c(r31)
    L_801CAC84:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
