#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 jumptable_80297538[];
extern u8 lbl_8021A310[];
extern u8 lbl_8021A318[];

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
