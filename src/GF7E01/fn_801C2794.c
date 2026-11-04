#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 jumptable_80297938[];
extern u8 lbl_8021A318[];
extern u8 lbl_8021A320[];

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
