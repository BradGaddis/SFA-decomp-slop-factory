#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 s10y_d_lbl_8021CD98[];
extern u8 s10y_d_lbl_8021CDA8[];
extern u8 s10y_d_lbl_8038B538[];
extern u8 s10y_d_lbl_8038B540[];
extern u8 s10y_d_lbl_8038B548[];
extern u8 s10y_d_lbl_8038B550[];
extern u8 s10y_d_lbl_8038B558[];
extern u8 s10y_d_lbl_8038B560[];
extern u8 s10y_d_lbl_8038B568[];
extern u8 s10y_d_lbl_8038B570[];
extern void _restfpr_25(void);
extern void _savefpr_25(void);
extern void fn_801FF69C(void);
extern void fn_801FF870(void);

asm void fn_801FE13C(void) {
    nofralloc
    stwu r1, -0x2d0(r1)
    mflr r0
    stw r0, 0x2d4(r1)
    addi r11, r1, 0x2d0
    bl _savefpr_25
    stmw r16, 0x258(r1)
    lis r9, 0x2aab
    mr r23, r7
    subi r0, r5, 0x3
    lis r10, s10y_d_lbl_8021CD98@ha
    subi r7, r9, 0x5555
    slwi r9, r23, 2
    mulhw r0, r7, r0
    addi r7, r10, s10y_d_lbl_8021CD98@l
    lwzx r28, r7, r9
    mr r21, r3
    mr r22, r4
    mr r24, r8
    srawi r0, r0, 2
    subi r30, r6, 0x1
    srwi r3, r0, 31
    add. r29, r0, r3
    bge L_801FE19C
    li r29, 0x0
    L_801FE19C:
    addi r0, r29, 0x1
    add. r7, r30, r28
    mulli r4, r0, 0x18
    subf r6, r30, r29
    lfd f1, s10y_d_lbl_8038B570@l(r0)
    slwi r3, r6, 2
    subf r26, r4, r5
    addi r0, r7, 0x1
    add r4, r24, r3
    addi r5, r1, 0x198
    lis r3, 0x4330
    mtctr r0
    blt L_801FE20C
    L_801FE1D0:
    cmpwi r6, 0x0
    bge L_801FE1E0
    lfd f0, s10y_d_lbl_8038B538@l(r0)
    b L_801FE1F8
    L_801FE1E0:
    lwz r0, 0x0(r4)
    stw r3, 0x238(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x23c(r1)
    lfd f0, 0x238(r1)
    fsub f0, f0, f1
    L_801FE1F8:
    stfd f0, 0x0(r5)
    addi r5, r5, 0x8
    addi r4, r4, 0x4
    addi r6, r6, 0x1
    bdnz L_801FE1D0
    L_801FE20C:
    addi r5, r1, 0x58
    li r7, 0x0
    b L_801FE370
    L_801FE218:
    cmpwi r30, 0x0
    lfd f4, s10y_d_lbl_8038B538@l(r0)
    li r6, 0x0
    blt L_801FE364
    addi r0, r30, 0x1
    subi r9, r30, 0x8
    cmpwi r0, 0x8
    ble L_801FE320
    addi r8, r9, 0x8
    mr r4, r21
    srwi r8, r8, 3
    add r0, r30, r7
    addi r3, r1, 0x198
    mtctr r8
    cmpwi r9, 0x0
    blt L_801FE320
    L_801FE258:
    subf r8, r6, r0
    addi r9, r6, 0x1
    slwi r10, r8, 3
    lfd f1, 0x0(r4)
    lfdx f0, r3, r10
    subf r9, r9, r0
    slwi r10, r9, 3
    addi r8, r6, 0x2
    fmadd f4, f1, f0, f4
    subf r9, r8, r0
    addi r8, r6, 0x3
    lfd f1, 0x8(r4)
    lfdx f0, r3, r10
    subf r8, r8, r0
    fmadd f4, f1, f0, f4
    slwi r9, r9, 3
    lfd f1, 0x10(r4)
    slwi r10, r8, 3
    lfdx f0, r3, r9
    addi r8, r6, 0x4
    fmadd f4, f1, f0, f4
    lfd f1, 0x18(r4)
    lfdx f0, r3, r10
    subf r9, r8, r0
    slwi r10, r9, 3
    addi r8, r6, 0x5
    fmadd f4, f1, f0, f4
    lfd f2, 0x20(r4)
    lfdx f0, r3, r10
    subf r8, r8, r0
    slwi r10, r8, 3
    addi r9, r6, 0x6
    fmadd f4, f2, f0, f4
    subf r9, r9, r0
    slwi r9, r9, 3
    lfd f1, 0x28(r4)
    lfdx f0, r3, r10
    addi r8, r6, 0x7
    fmadd f4, f1, f0, f4
    subf r8, r8, r0
    slwi r8, r8, 3
    lfd f3, 0x30(r4)
    lfdx f2, r3, r9
    addi r6, r6, 0x8
    lfd f1, 0x38(r4)
    fmadd f4, f3, f2, f4
    lfdx f0, r3, r8
    addi r4, r4, 0x40
    fmadd f4, f1, f0, f4
    bdnz L_801FE258
    L_801FE320:
    addi r0, r30, 0x1
    slwi r3, r6, 3
    subf r0, r6, r0
    add r8, r30, r7
    add r4, r21, r3
    addi r3, r1, 0x198
    mtctr r0
    cmpw r6, r30
    bgt L_801FE364
    L_801FE344:
    subf r0, r6, r8
    lfd f1, 0x0(r4)
    slwi r0, r0, 3
    addi r4, r4, 0x8
    lfdx f0, r3, r0
    addi r6, r6, 0x1
    fmadd f4, f1, f0, f4
    bdnz L_801FE344
    L_801FE364:
    stfd f4, 0x0(r5)
    addi r5, r5, 0x8
    addi r7, r7, 0x1
    L_801FE370:
    cmpw r7, r28
    ble L_801FE218
    subfic r18, r26, 0x18
    lfd f26, s10y_d_lbl_8038B540@l(r0)
    lfd f27, s10y_d_lbl_8038B570@l(r0)
    addi r16, r1, 0x8
    lfd f28, s10y_d_lbl_8038B548@l(r0)
    mr r31, r28
    lfd f29, s10y_d_lbl_8038B558@l(r0)
    subfic r17, r26, 0x17
    lfd f30, s10y_d_lbl_8038B550@l(r0)
    addi r20, r1, 0x198
    lfd f31, s10y_d_lbl_8038B538@l(r0)
    lis r19, 0x4330
    L_801FE3A8:
    slwi r0, r31, 3
    addi r5, r1, 0x58
    add r5, r5, r0
    cmpwi r31, 0x0
    lfd f1, 0x0(r5)
    mr r4, r16
    mr r3, r31
    ble L_801FE4B0
    srwi. r0, r31, 1
    mtctr r0
    beq L_801FE464
    L_801FE3D4:
    fmul f3, f26, f1
    stw r19, 0x240(r1)
    lfd f0, -0x8(r5)
    fctiwz f2, f3
    stfd f2, 0x238(r1)
    lwz r0, 0x23c(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x244(r1)
    lfd f2, 0x240(r1)
    fsub f3, f2, f27
    stw r19, 0x240(r1)
    fnmsub f2, f28, f3, f1
    fadd f1, f3, f0
    lfdu f0, -0x10(r5)
    fctiwz f2, f2
    fmul f3, f26, f1
    stfd f2, 0x248(r1)
    fctiwz f2, f3
    lwz r0, 0x24c(r1)
    stw r0, 0x0(r4)
    stfd f2, 0x238(r1)
    lwz r0, 0x23c(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x244(r1)
    lfd f2, 0x240(r1)
    fsub f3, f2, f27
    fnmsub f2, f28, f3, f1
    fadd f1, f3, f0
    fctiwz f2, f2
    stfd f2, 0x248(r1)
    lwz r0, 0x24c(r1)
    stw r0, 0x4(r4)
    addi r4, r4, 0x8
    bdnz L_801FE3D4
    andi. r3, r3, 0x1
    beq L_801FE4B0
    L_801FE464:
    mtctr r3
    L_801FE468:
    fmul f3, f26, f1
    stw r19, 0x240(r1)
    lfdu f0, -0x8(r5)
    fctiwz f2, f3
    stfd f2, 0x238(r1)
    lwz r0, 0x23c(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x244(r1)
    lfd f2, 0x240(r1)
    fsub f3, f2, f27
    fnmsub f2, f28, f3, f1
    fadd f1, f3, f0
    fctiwz f2, f2
    stfd f2, 0x248(r1)
    lwz r0, 0x24c(r1)
    stw r0, 0x0(r4)
    addi r4, r4, 0x4
    bdnz L_801FE468
    L_801FE4B0:
    mr r3, r26
    bl fn_801FF870
    fmr f25, f1
    fmul f1, f29, f25
    bl fn_801FF69C
    fnmsub f25, f30, f1, f25
    stw r19, 0x240(r1)
    cmpwi r26, 0x0
    li r25, 0x0
    fctiwz f0, f25
    stfd f0, 0x248(r1)
    lwz r27, 0x24c(r1)
    xoris r0, r27, 0x8000
    stw r0, 0x244(r1)
    lfd f0, 0x240(r1)
    fsub f0, f0, f27
    fsub f25, f25, f0
    ble L_801FE528
    slwi r3, r31, 2
    addi r4, r1, 0x8
    subi r5, r3, 0x4
    lwzx r3, r4, r5
    sraw r6, r3, r18
    slw r0, r6, r18
    subf r0, r0, r3
    add r27, r27, r6
    stwx r0, r4, r5
    lwzx r0, r4, r5
    sraw r25, r0, r17
    b L_801FE558
    L_801FE528:
    bne L_801FE544
    slwi r4, r31, 2
    addi r3, r1, 0x8
    subi r0, r4, 0x4
    lwzx r0, r3, r0
    srawi r25, r0, 23
    b L_801FE558
    L_801FE544:
    lfd f0, s10y_d_lbl_8038B560@l(r0)
    fcmpo cr0, f25, f0
    cror eq, gt, eq
    bne L_801FE558
    li r25, 0x2
    L_801FE558:
    cmpwi r25, 0x0
    ble L_801FE62C
    lis r5, 0x100
    mr r6, r16
    li r0, 0x0
    subi r4, r5, 0x1
    mtctr r31
    cmpwi r31, 0x0
    addi r27, r27, 0x1
    ble L_801FE5B4
    L_801FE580:
    cmpwi r0, 0x0
    lwz r3, 0x0(r6)
    bne L_801FE5A4
    cmpwi r3, 0x0
    beq L_801FE5AC
    subf r3, r3, r5
    li r0, 0x1
    stw r3, 0x0(r6)
    b L_801FE5AC
    L_801FE5A4:
    subf r3, r3, r4
    stw r3, 0x0(r6)
    L_801FE5AC:
    addi r6, r6, 0x4
    bdnz L_801FE580
    L_801FE5B4:
    cmpwi r26, 0x0
    ble L_801FE608
    cmpwi r26, 0x2
    beq L_801FE5F0
    bge L_801FE608
    cmpwi r26, 0x1
    bge L_801FE5D4
    b L_801FE608
    L_801FE5D4:
    slwi r3, r31, 2
    addi r5, r1, 0x8
    subi r4, r3, 0x4
    lwzx r3, r5, r4
    clrlwi r3, r3, 9
    stwx r3, r5, r4
    b L_801FE608
    L_801FE5F0:
    slwi r3, r31, 2
    addi r5, r1, 0x8
    subi r4, r3, 0x4
    lwzx r3, r5, r4
    clrlwi r3, r3, 10
    stwx r3, r5, r4
    L_801FE608:
    cmpwi r25, 0x2
    bne L_801FE62C
    lfd f1, s10y_d_lbl_8038B568@l(r0)
    cmpwi r0, 0x0
    fsub f25, f1, f25
    beq L_801FE62C
    mr r3, r26
    bl fn_801FF870
    fsub f25, f25, f1
    L_801FE62C:
    fcmpu cr0, f31, f25
    bne L_801FE894
    subi r3, r31, 0x1
    addi r4, r1, 0x8
    cmpw r3, r28
    li r5, 0x0
    slwi r0, r3, 2
    addi r3, r3, 0x1
    add r4, r4, r0
    subf r3, r28, r3
    blt L_801FE6C8
    srwi. r0, r3, 3
    mtctr r0
    beq L_801FE6B4
    L_801FE664:
    lwz r0, 0x0(r4)
    or r5, r5, r0
    lwz r0, -0x4(r4)
    or r5, r5, r0
    lwz r0, -0x8(r4)
    or r5, r5, r0
    lwz r0, -0xc(r4)
    or r5, r5, r0
    lwz r0, -0x10(r4)
    or r5, r5, r0
    lwz r0, -0x14(r4)
    or r5, r5, r0
    lwz r0, -0x18(r4)
    or r5, r5, r0
    lwz r0, -0x1c(r4)
    subi r4, r4, 0x20
    or r5, r5, r0
    bdnz L_801FE664
    andi. r3, r3, 0x7
    beq L_801FE6C8
    L_801FE6B4:
    mtctr r3
    L_801FE6B8:
    lwz r0, 0x0(r4)
    subi r4, r4, 0x4
    or r5, r5, r0
    bdnz L_801FE6B8
    L_801FE6C8:
    cmpwi r5, 0x0
    bne L_801FE894
    li r10, 0x1
    b L_801FE6DC
    L_801FE6D8:
    addi r10, r10, 0x1
    L_801FE6DC:
    subf r0, r10, r28
    slwi r0, r0, 2
    lwzx r0, r16, r0
    cmpwi r0, 0x0
    beq L_801FE6D8
    addi r9, r31, 0x1
    addi r5, r1, 0x58
    slwi r0, r9, 3
    add r6, r31, r10
    add r5, r5, r0
    b L_801FE884
    L_801FE708:
    add r0, r29, r9
    add r7, r30, r9
    slwi r0, r0, 2
    stw r19, 0x248(r1)
    lwzx r3, r24, r0
    cmpwi r30, 0x0
    slwi r0, r7, 3
    lfd f4, s10y_d_lbl_8038B538@l(r0)
    xoris r3, r3, 0x8000
    li r8, 0x0
    stw r3, 0x24c(r1)
    lfd f0, 0x248(r1)
    fsub f0, f0, f27
    stfdx f0, r20, r0
    blt L_801FE878
    addi r0, r30, 0x1
    subi r11, r30, 0x8
    cmpwi r0, 0x8
    ble L_801FE838
    addi r0, r11, 0x8
    mr r4, r21
    srwi r0, r0, 3
    addi r3, r1, 0x198
    mtctr r0
    cmpwi r11, 0x0
    blt L_801FE838
    L_801FE770:
    subf r11, r8, r7
    addi r0, r8, 0x1
    slwi r12, r11, 3
    lfd f1, 0x0(r4)
    lfdx f0, r3, r12
    subf r0, r0, r7
    addi r11, r8, 0x2
    lfd f2, 0x20(r4)
    fmadd f4, f1, f0, f4
    subf r12, r11, r7
    slwi r0, r0, 3
    addi r11, r8, 0x3
    lfdx f0, r3, r0
    slwi r25, r12, 3
    lfd f1, 0x8(r4)
    subf r11, r11, r7
    slwi r12, r11, 3
    addi r0, r8, 0x4
    fmadd f4, f1, f0, f4
    lfd f1, 0x10(r4)
    lfdx f0, r3, r25
    subf r11, r0, r7
    addi r0, r8, 0x5
    lfd f3, 0x30(r4)
    fmadd f4, f1, f0, f4
    lfdx f0, r3, r12
    lfd f1, 0x18(r4)
    slwi r12, r11, 3
    addi r11, r8, 0x6
    subf r0, r0, r7
    fmadd f4, f1, f0, f4
    lfdx f0, r3, r12
    slwi r12, r0, 3
    lfd f1, 0x28(r4)
    addi r0, r8, 0x7
    subf r11, r11, r7
    fmadd f4, f2, f0, f4
    lfdx f0, r3, r12
    slwi r11, r11, 3
    subf r0, r0, r7
    lfdx f2, r3, r11
    slwi r0, r0, 3
    fmadd f4, f1, f0, f4
    lfd f1, 0x38(r4)
    lfdx f0, r3, r0
    addi r4, r4, 0x40
    addi r8, r8, 0x8
    fmadd f4, f3, f2, f4
    fmadd f4, f1, f0, f4
    bdnz L_801FE770
    L_801FE838:
    addi r0, r30, 0x1
    slwi r4, r8, 3
    subf r0, r8, r0
    addi r3, r1, 0x198
    add r4, r21, r4
    mtctr r0
    cmpw r8, r30
    bgt L_801FE878
    L_801FE858:
    subf r0, r8, r7
    lfd f1, 0x0(r4)
    slwi r0, r0, 3
    addi r4, r4, 0x8
    lfdx f0, r3, r0
    addi r8, r8, 0x1
    fmadd f4, f1, f0, f4
    bdnz L_801FE858
    L_801FE878:
    stfd f4, 0x0(r5)
    addi r5, r5, 0x8
    addi r9, r9, 0x1
    L_801FE884:
    cmpw r9, r6
    ble L_801FE708
    add r31, r31, r10
    b L_801FE3A8
    L_801FE894:
    lfd f0, s10y_d_lbl_8038B538@l(r0)
    fcmpu cr0, f0, f25
    bne L_801FE8D4
    subi r31, r31, 0x1
    addi r3, r1, 0x8
    slwi r0, r31, 2
    subi r26, r26, 0x18
    add r3, r3, r0
    b L_801FE8C4
    L_801FE8B8:
    subi r3, r3, 0x4
    subi r31, r31, 0x1
    subi r26, r26, 0x18
    L_801FE8C4:
    lwz r0, 0x0(r3)
    cmpwi r0, 0x0
    beq L_801FE8B8
    b L_801FE974
    L_801FE8D4:
    fmr f1, f25
    neg r3, r26
    bl fn_801FF870
    lfd f3, s10y_d_lbl_8038B548@l(r0)
    fcmpo cr0, f1, f3
    cror eq, gt, eq
    bne L_801FE95C
    lfd f0, s10y_d_lbl_8038B540@l(r0)
    lis r0, 0x4330
    slwi r5, r31, 2
    stw r0, 0x240(r1)
    fmul f0, f0, f1
    addi r31, r31, 0x1
    lfd f2, s10y_d_lbl_8038B570@l(r0)
    addi r4, r1, 0x8
    slwi r0, r31, 2
    addi r26, r26, 0x18
    fctiwz f0, f0
    stfd f0, 0x248(r1)
    lwz r3, 0x24c(r1)
    xoris r3, r3, 0x8000
    stw r3, 0x244(r1)
    lfd f0, 0x240(r1)
    fsub f0, f0, f2
    fnmsub f1, f3, f0, f1
    fctiwz f0, f0
    fctiwz f1, f1
    stfd f0, 0x250(r1)
    stfd f1, 0x238(r1)
    lwz r3, 0x254(r1)
    lwz r6, 0x23c(r1)
    stwx r6, r4, r5
    stwx r3, r4, r0
    b L_801FE974
    L_801FE95C:
    fctiwz f0, f1
    slwi r0, r31, 2
    addi r3, r1, 0x8
    stfd f0, 0x250(r1)
    lwz r4, 0x254(r1)
    stwx r4, r3, r0
    L_801FE974:
    lfd f1, s10y_d_lbl_8038B568@l(r0)
    mr r3, r26
    bl fn_801FF870
    cmpwi r31, 0x0
    slwi r0, r31, 2
    addi r6, r1, 0x8
    slwi r8, r31, 3
    addi r7, r1, 0x58
    lfd f5, s10y_d_lbl_8038B570@l(r0)
    lfd f0, s10y_d_lbl_8038B540@l(r0)
    add r6, r6, r0
    add r7, r7, r8
    addi r3, r31, 0x1
    lis r4, 0x4330
    blt L_801FEA94
    srwi. r0, r3, 2
    mtctr r0
    beq L_801FEA60
    L_801FE9BC:
    lwz r5, 0x0(r6)
    stw r4, 0x250(r1)
    xoris r0, r5, 0x8000
    lwz r5, -0x4(r6)
    stw r0, 0x254(r1)
    xoris r0, r5, 0x8000
    lwz r5, -0x8(r6)
    lfd f4, 0x250(r1)
    stw r0, 0x254(r1)
    fsub f3, f4, f5
    xoris r0, r5, 0x8000
    lwz r5, -0xc(r6)
    stw r4, 0x250(r1)
    subi r6, r6, 0x10
    fmul f2, f1, f3
    lfd f4, 0x250(r1)
    fmul f1, f1, f0
    stw r0, 0x254(r1)
    xoris r0, r5, 0x8000
    fsub f3, f4, f5
    stw r4, 0x250(r1)
    lfd f4, 0x250(r1)
    stfd f2, 0x0(r7)
    fmul f2, f1, f3
    fmul f1, f1, f0
    stw r0, 0x254(r1)
    stw r4, 0x250(r1)
    fsub f3, f4, f5
    stfd f2, -0x8(r7)
    fmul f2, f1, f3
    lfd f4, 0x250(r1)
    fmul f1, f1, f0
    fsub f3, f4, f5
    stfd f2, -0x10(r7)
    fmul f2, f1, f3
    fmul f1, f1, f0
    stfd f2, -0x18(r7)
    subi r7, r7, 0x20
    bdnz L_801FE9BC
    andi. r3, r3, 0x3
    beq L_801FEA94
    L_801FEA60:
    mtctr r3
    L_801FEA64:
    lwz r5, 0x0(r6)
    subi r6, r6, 0x4
    stw r4, 0x250(r1)
    xoris r0, r5, 0x8000
    stw r0, 0x254(r1)
    lfd f4, 0x250(r1)
    fsub f3, f4, f5
    fmul f2, f1, f3
    fmul f1, f1, f0
    stfd f2, 0x0(r7)
    subi r7, r7, 0x8
    bdnz L_801FEA64
    L_801FEA94:
    lis r3, s10y_d_lbl_8021CDA8@ha
    addi r0, r31, 0x1
    mr r9, r31
    addi r4, r1, 0x58
    addi r5, r3, s10y_d_lbl_8021CDA8@l
    addi r3, r1, 0xf8
    mtctr r0
    cmpwi r31, 0x0
    blt L_801FEB08
    L_801FEAB8:
    lfd f2, s10y_d_lbl_8038B538@l(r0)
    mr r6, r5
    subf r7, r9, r31
    li r10, 0x0
    b L_801FEAE8
    L_801FEACC:
    add r0, r9, r10
    lfd f1, 0x0(r6)
    slwi r0, r0, 3
    addi r6, r6, 0x8
    lfdx f0, r4, r0
    addi r10, r10, 0x1
    fmadd f2, f1, f0, f2
    L_801FEAE8:
    cmpw r10, r28
    bgt L_801FEAF8
    cmpw r10, r7
    ble L_801FEACC
    L_801FEAF8:
    slwi r0, r7, 3
    subi r9, r9, 0x1
    stfdx f2, r3, r0
    bdnz L_801FEAB8
    L_801FEB08:
    cmpwi r23, 0x3
    beq L_801FED30
    bge L_801FEF70
    cmpwi r23, 0x0
    beq L_801FEB24
    bge L_801FEBC4
    b L_801FEF70
    L_801FEB24:
    cmpwi r31, 0x0
    addi r4, r1, 0xf8
    lfd f1, s10y_d_lbl_8038B538@l(r0)
    add r4, r4, r8
    addi r3, r31, 0x1
    blt L_801FEBAC
    srwi. r0, r3, 3
    mtctr r0
    beq L_801FEB98
    L_801FEB48:
    lfd f0, 0x0(r4)
    fadd f1, f1, f0
    lfd f0, -0x8(r4)
    fadd f1, f1, f0
    lfd f0, -0x10(r4)
    fadd f1, f1, f0
    lfd f0, -0x18(r4)
    fadd f1, f1, f0
    lfd f0, -0x20(r4)
    fadd f1, f1, f0
    lfd f0, -0x28(r4)
    fadd f1, f1, f0
    lfd f0, -0x30(r4)
    fadd f1, f1, f0
    lfd f0, -0x38(r4)
    subi r4, r4, 0x40
    fadd f1, f1, f0
    bdnz L_801FEB48
    andi. r3, r3, 0x7
    beq L_801FEBAC
    L_801FEB98:
    mtctr r3
    L_801FEB9C:
    lfd f0, 0x0(r4)
    subi r4, r4, 0x8
    fadd f1, f1, f0
    bdnz L_801FEB9C
    L_801FEBAC:
    cmpwi r25, 0x0
    bne L_801FEBB8
    b L_801FEBBC
    L_801FEBB8:
    fneg f1, f1
    L_801FEBBC:
    stfd f1, 0x0(r22)
    b L_801FEF70
    L_801FEBC4:
    cmpwi r31, 0x0
    addi r4, r1, 0xf8
    lfd f2, s10y_d_lbl_8038B538@l(r0)
    add r4, r4, r8
    addi r3, r31, 0x1
    blt L_801FEC4C
    srwi. r0, r3, 3
    mtctr r0
    beq L_801FEC38
    L_801FEBE8:
    lfd f0, 0x0(r4)
    fadd f2, f2, f0
    lfd f0, -0x8(r4)
    fadd f2, f2, f0
    lfd f0, -0x10(r4)
    fadd f2, f2, f0
    lfd f0, -0x18(r4)
    fadd f2, f2, f0
    lfd f0, -0x20(r4)
    fadd f2, f2, f0
    lfd f0, -0x28(r4)
    fadd f2, f2, f0
    lfd f0, -0x30(r4)
    fadd f2, f2, f0
    lfd f0, -0x38(r4)
    subi r4, r4, 0x40
    fadd f2, f2, f0
    bdnz L_801FEBE8
    andi. r3, r3, 0x7
    beq L_801FEC4C
    L_801FEC38:
    mtctr r3
    L_801FEC3C:
    lfd f0, 0x0(r4)
    subi r4, r4, 0x8
    fadd f2, f2, f0
    bdnz L_801FEC3C
    L_801FEC4C:
    cmpwi r25, 0x0
    bne L_801FEC5C
    fmr f1, f2
    b L_801FEC60
    L_801FEC5C:
    fneg f1, f2
    L_801FEC60:
    lfd f0, 0xf8(r1)
    cmpwi r31, 0x1
    stfd f1, 0x0(r22)
    li r5, 0x1
    fsub f6, f0, f2
    blt L_801FED18
    cmpwi r31, 0x8
    subi r3, r31, 0x8
    ble L_801FECE8
    addi r0, r3, 0x7
    addi r4, r1, 0x100
    srwi r0, r0, 3
    mtctr r0
    cmpwi r3, 0x1
    blt L_801FECE8
    L_801FEC9C:
    lfd f1, 0x0(r4)
    addi r5, r5, 0x8
    lfd f0, 0x8(r4)
    fadd f6, f6, f1
    lfd f5, 0x10(r4)
    lfd f4, 0x18(r4)
    lfd f3, 0x20(r4)
    fadd f6, f6, f0
    lfd f2, 0x28(r4)
    lfd f1, 0x30(r4)
    lfd f0, 0x38(r4)
    addi r4, r4, 0x40
    fadd f6, f6, f5
    fadd f6, f6, f4
    fadd f6, f6, f3
    fadd f6, f6, f2
    fadd f6, f6, f1
    fadd f6, f6, f0
    bdnz L_801FEC9C
    L_801FECE8:
    addi r0, r31, 0x1
    slwi r3, r5, 3
    addi r4, r1, 0xf8
    subf r0, r5, r0
    add r4, r4, r3
    mtctr r0
    cmpw r5, r31
    bgt L_801FED18
    L_801FED08:
    lfd f0, 0x0(r4)
    addi r4, r4, 0x8
    fadd f6, f6, f0
    bdnz L_801FED08
    L_801FED18:
    cmpwi r25, 0x0
    bne L_801FED24
    b L_801FED28
    L_801FED24:
    fneg f6, f6
    L_801FED28:
    stfd f6, 0x8(r22)
    b L_801FEF70
    L_801FED30:
    addi r5, r1, 0xf8
    cmpwi r31, 0x0
    add r5, r5, r8
    mr r3, r31
    mr r4, r5
    ble L_801FEDF4
    srwi. r0, r31, 2
    mtctr r0
    beq L_801FEDD0
    L_801FED54:
    lfd f0, -0x8(r4)
    lfd f1, 0x0(r4)
    fadd f2, f0, f1
    fsub f0, f0, f2
    fadd f0, f1, f0
    stfd f0, 0x0(r4)
    stfd f2, -0x8(r4)
    lfd f0, -0x10(r4)
    lfd f1, -0x8(r4)
    fadd f2, f0, f1
    fsub f0, f0, f2
    fadd f0, f1, f0
    stfd f0, -0x8(r4)
    stfd f2, -0x10(r4)
    lfd f0, -0x18(r4)
    lfd f1, -0x10(r4)
    fadd f2, f0, f1
    fsub f0, f0, f2
    fadd f0, f1, f0
    stfd f0, -0x10(r4)
    stfd f2, -0x18(r4)
    lfd f0, -0x20(r4)
    lfd f1, -0x18(r4)
    fadd f2, f0, f1
    fsub f0, f0, f2
    fadd f0, f1, f0
    stfd f0, -0x18(r4)
    stfdu f2, -0x20(r4)
    bdnz L_801FED54
    andi. r3, r3, 0x3
    beq L_801FEDF4
    L_801FEDD0:
    mtctr r3
    L_801FEDD4:
    lfd f0, -0x8(r4)
    lfd f1, 0x0(r4)
    fadd f2, f0, f1
    fsub f0, f0, f2
    fadd f0, f1, f0
    stfd f0, 0x0(r4)
    stfdu f2, -0x8(r4)
    bdnz L_801FEDD4
    L_801FEDF4:
    cmpwi r31, 0x1
    mr r4, r5
    subi r3, r31, 0x1
    ble L_801FEEB0
    srwi. r0, r3, 2
    mtctr r0
    beq L_801FEE8C
    L_801FEE10:
    lfd f0, -0x8(r4)
    lfd f1, 0x0(r4)
    fadd f2, f0, f1
    fsub f0, f0, f2
    fadd f0, f1, f0
    stfd f0, 0x0(r4)
    stfd f2, -0x8(r4)
    lfd f0, -0x10(r4)
    lfd f1, -0x8(r4)
    fadd f2, f0, f1
    fsub f0, f0, f2
    fadd f0, f1, f0
    stfd f0, -0x8(r4)
    stfd f2, -0x10(r4)
    lfd f0, -0x18(r4)
    lfd f1, -0x10(r4)
    fadd f2, f0, f1
    fsub f0, f0, f2
    fadd f0, f1, f0
    stfd f0, -0x10(r4)
    stfd f2, -0x18(r4)
    lfd f0, -0x20(r4)
    lfd f1, -0x18(r4)
    fadd f2, f0, f1
    fsub f0, f0, f2
    fadd f0, f1, f0
    stfd f0, -0x18(r4)
    stfdu f2, -0x20(r4)
    bdnz L_801FEE10
    andi. r3, r3, 0x3
    beq L_801FEEB0
    L_801FEE8C:
    mtctr r3
    L_801FEE90:
    lfd f0, -0x8(r4)
    lfd f1, 0x0(r4)
    fadd f2, f0, f1
    fsub f0, f0, f2
    fadd f0, f1, f0
    stfd f0, 0x0(r4)
    stfdu f2, -0x8(r4)
    bdnz L_801FEE90
    L_801FEEB0:
    cmpwi r31, 0x2
    lfd f3, s10y_d_lbl_8038B538@l(r0)
    subi r3, r31, 0x1
    blt L_801FEF30
    srwi. r0, r3, 3
    mtctr r0
    beq L_801FEF1C
    L_801FEECC:
    lfd f0, 0x0(r5)
    fadd f3, f3, f0
    lfd f0, -0x8(r5)
    fadd f3, f3, f0
    lfd f0, -0x10(r5)
    fadd f3, f3, f0
    lfd f0, -0x18(r5)
    fadd f3, f3, f0
    lfd f0, -0x20(r5)
    fadd f3, f3, f0
    lfd f0, -0x28(r5)
    fadd f3, f3, f0
    lfd f0, -0x30(r5)
    fadd f3, f3, f0
    lfd f0, -0x38(r5)
    subi r5, r5, 0x40
    fadd f3, f3, f0
    bdnz L_801FEECC
    andi. r3, r3, 0x7
    beq L_801FEF30
    L_801FEF1C:
    mtctr r3
    L_801FEF20:
    lfd f0, 0x0(r5)
    subi r5, r5, 0x8
    fadd f3, f3, f0
    bdnz L_801FEF20
    L_801FEF30:
    cmpwi r25, 0x0
    bne L_801FEF50
    lfd f1, 0xf8(r1)
    lfd f0, 0x100(r1)
    stfd f1, 0x0(r22)
    stfd f0, 0x8(r22)
    stfd f3, 0x10(r22)
    b L_801FEF70
    L_801FEF50:
    lfd f2, 0xf8(r1)
    fneg f0, f3
    lfd f1, 0x100(r1)
    fneg f2, f2
    fneg f1, f1
    stfd f2, 0x0(r22)
    stfd f1, 0x8(r22)
    stfd f0, 0x10(r22)
    L_801FEF70:
    clrlwi r3, r27, 29
    addi r11, r1, 0x2d0
    bl _restfpr_25
    lmw r16, 0x258(r1)
    lwz r0, 0x2d4(r1)
    mtlr r0
    addi r1, r1, 0x2d0
    blr
}
