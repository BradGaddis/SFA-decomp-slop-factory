#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 jumptable_80297D38[];
extern u8 lbl_8021A318[];
extern u8 lbl_8021A320[];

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
