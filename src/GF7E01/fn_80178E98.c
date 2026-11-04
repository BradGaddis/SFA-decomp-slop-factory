#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 s10y_d_lbl_8038AE28[];
extern u8 s10y_d_lbl_8038AE2C[];
extern u8 s10y_d_lbl_8038AE30[];
extern u8 s10y_d_lbl_8038AE38[];
extern u8 s10y_d_lbl_8038AE40[];
extern u8 s10y_d_lbl_8038AE44[];
extern u8 s10y_d_lbl_8038AE48[];
extern u8 s10y_d_lbl_8038AE4C[];

asm void fn_80178E98(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mulli r7, r5, 0x3
    lfs f1, s10y_d_lbl_8038AE2C@l(r0)
    slwi r5, r5, 4
    lfs f0, s10y_d_lbl_8038AE28@l(r0)
    li r6, 0x0
    stfs f1, 0x8(r4)
    addi r0, r5, 0x4
    slwi r10, r7, 2
    stfs f1, 0x4(r4)
    stfs f1, 0x0(r4)
    stfs f0, 0x14(r4)
    stfs f0, 0x10(r4)
    stfs f0, 0xc(r4)
    sth r6, 0x1c(r4)
    sth r6, 0x1a(r4)
    sth r6, 0x18(r4)
    lwz r5, 0x0(r3)
    lwz r8, 0x8(r3)
    lhz r9, 0x2(r5)
    lbzx r0, r8, r0
    lwz r6, 0x10(r3)
    mulli r9, r9, 0x3
    cmpwi r0, 0x7
    lfs f0, 0x1c(r3)
    lwzx r8, r6, r10
    slwi r3, r9, 2
    add r3, r6, r3
    add r8, r5, r8
    beq L_80178F38
    bge L_80178F2C
    cmpwi r0, 0x5
    beq L_80179470
    bge L_801795B8
    cmpwi r0, 0x4
    bge L_80179328
    b L_80179A8C
    L_80178F2C:
    cmpwi r0, 0xb
    beq L_80179700
    b L_80179A8C
    L_80178F38:
    lwzx r10, r3, r10
    addi r12, r8, 0xc
    lfd f2, s10y_d_lbl_8038AE30@l(r0)
    li r11, 0x1
    subi r0, r10, 0x1
    lis r9, 0x4330
    mtctr r0
    cmpwi r10, 0x1
    ble L_80178F90
    L_80178F5C:
    lhz r0, 0x8(r12)
    stw r9, 0x8(r1)
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_80178F84
    subi r9, r11, 0x1
    b L_80178F94
    L_80178F84:
    addi r12, r12, 0xc
    addi r11, r11, 0x1
    bdnz L_80178F5C
    L_80178F90:
    subi r9, r11, 0x1
    L_80178F94:
    cmpwi r9, -0x1
    bne L_80178FA4
    li r8, 0x0
    b L_80179078
    L_80178FA4:
    mulli r10, r9, 0xc
    addi r9, r9, 0x1
    lis r0, 0x4330
    lfd f2, s10y_d_lbl_8038AE30@l(r0)
    stw r0, 0x8(r1)
    add r10, r8, r10
    mulli r9, r9, 0xc
    lhz r11, 0x8(r10)
    stw r0, 0x10(r1)
    lfd f3, s10y_d_lbl_8038AE38@l(r0)
    add r8, r8, r9
    stw r11, 0xc(r1)
    lhz r0, 0x8(r8)
    lfd f1, 0x8(r1)
    subf r0, r11, r0
    lfs f4, s10y_d_lbl_8038AE40@l(r0)
    xoris r0, r0, 0x8000
    fsubs f5, f1, f2
    stw r0, 0x14(r1)
    lfs f2, s10y_d_lbl_8038AE44@l(r0)
    lfd f1, 0x10(r1)
    fsubs f8, f0, f5
    lfs f6, s10y_d_lbl_8038AE28@l(r0)
    fsubs f1, f1, f3
    lfs f3, 0x0(r8)
    lfs f5, 0x0(r10)
    lfs f7, 0x4(r10)
    fdivs f12, f8, f1
    lfs f10, 0x4(r8)
    lfs f11, s10y_d_lbl_8038AE48@l(r0)
    lfs f1, s10y_d_lbl_8038AE4C@l(r0)
    fmuls f8, f4, f12
    fsubs f4, f6, f12
    fsubs f9, f12, f6
    fsubs f2, f2, f8
    fmuls f13, f4, f4
    fadds f4, f6, f8
    fmuls f2, f2, f12
    fmuls f8, f12, f12
    fmuls f4, f4, f13
    fmuls f2, f12, f2
    fmuls f6, f12, f13
    fmuls f8, f9, f8
    fmuls f2, f3, f2
    fmadds f2, f5, f4, f2
    fmadds f2, f7, f6, f2
    fmadds f2, f10, f8, f2
    fmuls f2, f11, f2
    fdivs f1, f2, f1
    fctiwz f1, f1
    stfd f1, 0x18(r1)
    lwz r0, 0x1c(r1)
    extsh r8, r0
    L_80179078:
    addi r0, r7, 0x1
    sth r8, 0x18(r4)
    slwi r8, r0, 2
    lfd f2, s10y_d_lbl_8038AE30@l(r0)
    lwzx r0, r6, r8
    li r10, 0x1
    lwzx r9, r3, r8
    lis r8, 0x4330
    add r12, r5, r0
    subi r0, r9, 0x1
    addi r11, r12, 0xc
    mtctr r0
    cmpwi r9, 0x1
    ble L_801790E4
    L_801790B0:
    lhz r0, 0x8(r11)
    stw r8, 0x18(r1)
    stw r0, 0x1c(r1)
    lfd f1, 0x18(r1)
    fsubs f1, f1, f2
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_801790D8
    subi r8, r10, 0x1
    b L_801790E8
    L_801790D8:
    addi r11, r11, 0xc
    addi r10, r10, 0x1
    bdnz L_801790B0
    L_801790E4:
    subi r8, r10, 0x1
    L_801790E8:
    cmpwi r8, -0x1
    bne L_801790F8
    li r8, 0x0
    b L_801791CC
    L_801790F8:
    mulli r9, r8, 0xc
    addi r8, r8, 0x1
    lis r0, 0x4330
    lfd f2, s10y_d_lbl_8038AE30@l(r0)
    stw r0, 0x18(r1)
    add r9, r12, r9
    mulli r8, r8, 0xc
    lhz r10, 0x8(r9)
    stw r0, 0x10(r1)
    lfd f3, s10y_d_lbl_8038AE38@l(r0)
    add r8, r12, r8
    stw r10, 0x1c(r1)
    lhz r0, 0x8(r8)
    lfd f1, 0x18(r1)
    subf r0, r10, r0
    lfs f4, s10y_d_lbl_8038AE40@l(r0)
    xoris r0, r0, 0x8000
    fsubs f5, f1, f2
    stw r0, 0x14(r1)
    lfs f2, s10y_d_lbl_8038AE44@l(r0)
    lfd f1, 0x10(r1)
    fsubs f8, f0, f5
    lfs f6, s10y_d_lbl_8038AE28@l(r0)
    fsubs f1, f1, f3
    lfs f3, 0x0(r8)
    lfs f5, 0x0(r9)
    lfs f7, 0x4(r9)
    fdivs f12, f8, f1
    lfs f10, 0x4(r8)
    lfs f11, s10y_d_lbl_8038AE48@l(r0)
    lfs f1, s10y_d_lbl_8038AE4C@l(r0)
    fmuls f8, f4, f12
    fsubs f4, f6, f12
    fsubs f9, f12, f6
    fsubs f2, f2, f8
    fmuls f13, f4, f4
    fadds f4, f6, f8
    fmuls f2, f2, f12
    fmuls f8, f12, f12
    fmuls f4, f4, f13
    fmuls f2, f12, f2
    fmuls f6, f12, f13
    fmuls f8, f9, f8
    fmuls f2, f3, f2
    fmadds f2, f5, f4, f2
    fmadds f2, f7, f6, f2
    fmadds f2, f10, f8, f2
    fmuls f2, f11, f2
    fdivs f1, f2, f1
    fctiwz f1, f1
    stfd f1, 0x8(r1)
    lwz r0, 0xc(r1)
    extsh r8, r0
    L_801791CC:
    addi r0, r7, 0x2
    sth r8, 0x1a(r4)
    slwi r8, r0, 2
    lfd f2, s10y_d_lbl_8038AE30@l(r0)
    lwzx r0, r6, r8
    li r7, 0x1
    lwzx r6, r3, r8
    lis r3, 0x4330
    add r8, r5, r0
    subi r0, r6, 0x1
    addi r5, r8, 0xc
    mtctr r0
    cmpwi r6, 0x1
    ble L_80179238
    L_80179204:
    lhz r0, 0x8(r5)
    stw r3, 0x18(r1)
    stw r0, 0x1c(r1)
    lfd f1, 0x18(r1)
    fsubs f1, f1, f2
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_8017922C
    subi r3, r7, 0x1
    b L_8017923C
    L_8017922C:
    addi r5, r5, 0xc
    addi r7, r7, 0x1
    bdnz L_80179204
    L_80179238:
    subi r3, r7, 0x1
    L_8017923C:
    cmpwi r3, -0x1
    bne L_8017924C
    li r0, 0x0
    b L_80179320
    L_8017924C:
    mulli r5, r3, 0xc
    addi r3, r3, 0x1
    lis r0, 0x4330
    lfd f2, s10y_d_lbl_8038AE30@l(r0)
    stw r0, 0x18(r1)
    add r5, r8, r5
    mulli r3, r3, 0xc
    lhz r6, 0x8(r5)
    stw r0, 0x10(r1)
    lfd f4, s10y_d_lbl_8038AE38@l(r0)
    add r3, r8, r3
    stw r6, 0x1c(r1)
    lhz r0, 0x8(r3)
    lfd f1, 0x18(r1)
    subf r0, r6, r0
    lfs f3, s10y_d_lbl_8038AE40@l(r0)
    xoris r0, r0, 0x8000
    fsubs f5, f1, f2
    stw r0, 0x14(r1)
    lfs f1, s10y_d_lbl_8038AE44@l(r0)
    lfd f2, 0x10(r1)
    fsubs f7, f0, f5
    lfs f5, s10y_d_lbl_8038AE28@l(r0)
    fsubs f0, f2, f4
    lfs f2, 0x0(r3)
    lfs f4, 0x0(r5)
    lfs f6, 0x4(r5)
    fdivs f11, f7, f0
    lfs f9, 0x4(r3)
    lfs f10, s10y_d_lbl_8038AE48@l(r0)
    lfs f0, s10y_d_lbl_8038AE4C@l(r0)
    fmuls f7, f3, f11
    fsubs f3, f5, f11
    fsubs f8, f11, f5
    fsubs f1, f1, f7
    fmuls f12, f3, f3
    fadds f3, f5, f7
    fmuls f1, f1, f11
    fmuls f7, f11, f11
    fmuls f3, f3, f12
    fmuls f1, f11, f1
    fmuls f5, f11, f12
    fmuls f7, f8, f7
    fmuls f1, f2, f1
    fmadds f1, f4, f3, f1
    fmadds f1, f6, f5, f1
    fmadds f1, f9, f7, f1
    fmuls f1, f10, f1
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    extsh r0, r0
    L_80179320:
    sth r0, 0x1c(r4)
    b L_80179A8C
    L_80179328:
    lwzx r5, r3, r10
    addi r7, r8, 0xc
    lfd f2, s10y_d_lbl_8038AE30@l(r0)
    li r6, 0x1
    subi r0, r5, 0x1
    lis r3, 0x4330
    mtctr r0
    cmpwi r5, 0x1
    ble L_80179380
    L_8017934C:
    lhz r0, 0x8(r7)
    stw r3, 0x18(r1)
    stw r0, 0x1c(r1)
    lfd f1, 0x18(r1)
    fsubs f1, f1, f2
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_80179374
    subi r3, r6, 0x1
    b L_80179384
    L_80179374:
    addi r7, r7, 0xc
    addi r6, r6, 0x1
    bdnz L_8017934C
    L_80179380:
    subi r3, r6, 0x1
    L_80179384:
    cmpwi r3, -0x1
    bne L_80179394
    li r0, 0x0
    b L_80179468
    L_80179394:
    mulli r5, r3, 0xc
    addi r3, r3, 0x1
    lis r0, 0x4330
    lfd f2, s10y_d_lbl_8038AE30@l(r0)
    stw r0, 0x18(r1)
    add r5, r8, r5
    mulli r3, r3, 0xc
    lhz r6, 0x8(r5)
    stw r0, 0x10(r1)
    lfd f4, s10y_d_lbl_8038AE38@l(r0)
    add r3, r8, r3
    stw r6, 0x1c(r1)
    lhz r0, 0x8(r3)
    lfd f1, 0x18(r1)
    subf r0, r6, r0
    lfs f3, s10y_d_lbl_8038AE40@l(r0)
    xoris r0, r0, 0x8000
    fsubs f5, f1, f2
    stw r0, 0x14(r1)
    lfs f1, s10y_d_lbl_8038AE44@l(r0)
    lfd f2, 0x10(r1)
    fsubs f7, f0, f5
    lfs f5, s10y_d_lbl_8038AE28@l(r0)
    fsubs f0, f2, f4
    lfs f2, 0x0(r3)
    lfs f4, 0x0(r5)
    lfs f6, 0x4(r5)
    fdivs f11, f7, f0
    lfs f9, 0x4(r3)
    lfs f10, s10y_d_lbl_8038AE48@l(r0)
    lfs f0, s10y_d_lbl_8038AE4C@l(r0)
    fmuls f7, f3, f11
    fsubs f3, f5, f11
    fsubs f8, f11, f5
    fsubs f1, f1, f7
    fmuls f12, f3, f3
    fadds f3, f5, f7
    fmuls f1, f1, f11
    fmuls f7, f11, f11
    fmuls f3, f3, f12
    fmuls f1, f11, f1
    fmuls f5, f11, f12
    fmuls f7, f8, f7
    fmuls f1, f2, f1
    fmadds f1, f4, f3, f1
    fmadds f1, f6, f5, f1
    fmadds f1, f9, f7, f1
    fmuls f1, f10, f1
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    extsh r0, r0
    L_80179468:
    sth r0, 0x18(r4)
    b L_80179A8C
    L_80179470:
    lwzx r5, r3, r10
    addi r7, r8, 0xc
    lfd f2, s10y_d_lbl_8038AE30@l(r0)
    li r6, 0x1
    subi r0, r5, 0x1
    lis r3, 0x4330
    mtctr r0
    cmpwi r5, 0x1
    ble L_801794C8
    L_80179494:
    lhz r0, 0x8(r7)
    stw r3, 0x18(r1)
    stw r0, 0x1c(r1)
    lfd f1, 0x18(r1)
    fsubs f1, f1, f2
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_801794BC
    subi r3, r6, 0x1
    b L_801794CC
    L_801794BC:
    addi r7, r7, 0xc
    addi r6, r6, 0x1
    bdnz L_80179494
    L_801794C8:
    subi r3, r6, 0x1
    L_801794CC:
    cmpwi r3, -0x1
    bne L_801794DC
    li r0, 0x0
    b L_801795B0
    L_801794DC:
    mulli r5, r3, 0xc
    addi r3, r3, 0x1
    lis r0, 0x4330
    lfd f2, s10y_d_lbl_8038AE30@l(r0)
    stw r0, 0x18(r1)
    add r5, r8, r5
    mulli r3, r3, 0xc
    lhz r6, 0x8(r5)
    stw r0, 0x10(r1)
    lfd f4, s10y_d_lbl_8038AE38@l(r0)
    add r3, r8, r3
    stw r6, 0x1c(r1)
    lhz r0, 0x8(r3)
    lfd f1, 0x18(r1)
    subf r0, r6, r0
    lfs f3, s10y_d_lbl_8038AE40@l(r0)
    xoris r0, r0, 0x8000
    fsubs f5, f1, f2
    stw r0, 0x14(r1)
    lfs f1, s10y_d_lbl_8038AE44@l(r0)
    lfd f2, 0x10(r1)
    fsubs f7, f0, f5
    lfs f5, s10y_d_lbl_8038AE28@l(r0)
    fsubs f0, f2, f4
    lfs f2, 0x0(r3)
    lfs f4, 0x0(r5)
    lfs f6, 0x4(r5)
    fdivs f11, f7, f0
    lfs f9, 0x4(r3)
    lfs f10, s10y_d_lbl_8038AE48@l(r0)
    lfs f0, s10y_d_lbl_8038AE4C@l(r0)
    fmuls f7, f3, f11
    fsubs f3, f5, f11
    fsubs f8, f11, f5
    fsubs f1, f1, f7
    fmuls f12, f3, f3
    fadds f3, f5, f7
    fmuls f1, f1, f11
    fmuls f7, f11, f11
    fmuls f3, f3, f12
    fmuls f1, f11, f1
    fmuls f5, f11, f12
    fmuls f7, f8, f7
    fmuls f1, f2, f1
    fmadds f1, f4, f3, f1
    fmadds f1, f6, f5, f1
    fmadds f1, f9, f7, f1
    fmuls f1, f10, f1
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    extsh r0, r0
    L_801795B0:
    sth r0, 0x1a(r4)
    b L_80179A8C
    L_801795B8:
    lwzx r5, r3, r10
    addi r7, r8, 0xc
    lfd f2, s10y_d_lbl_8038AE30@l(r0)
    li r6, 0x1
    subi r0, r5, 0x1
    lis r3, 0x4330
    mtctr r0
    cmpwi r5, 0x1
    ble L_80179610
    L_801795DC:
    lhz r0, 0x8(r7)
    stw r3, 0x18(r1)
    stw r0, 0x1c(r1)
    lfd f1, 0x18(r1)
    fsubs f1, f1, f2
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_80179604
    subi r3, r6, 0x1
    b L_80179614
    L_80179604:
    addi r7, r7, 0xc
    addi r6, r6, 0x1
    bdnz L_801795DC
    L_80179610:
    subi r3, r6, 0x1
    L_80179614:
    cmpwi r3, -0x1
    bne L_80179624
    li r0, 0x0
    b L_801796F8
    L_80179624:
    mulli r5, r3, 0xc
    addi r3, r3, 0x1
    lis r0, 0x4330
    lfd f2, s10y_d_lbl_8038AE30@l(r0)
    stw r0, 0x18(r1)
    add r5, r8, r5
    mulli r3, r3, 0xc
    lhz r6, 0x8(r5)
    stw r0, 0x10(r1)
    lfd f4, s10y_d_lbl_8038AE38@l(r0)
    add r3, r8, r3
    stw r6, 0x1c(r1)
    lhz r0, 0x8(r3)
    lfd f1, 0x18(r1)
    subf r0, r6, r0
    lfs f3, s10y_d_lbl_8038AE40@l(r0)
    xoris r0, r0, 0x8000
    fsubs f5, f1, f2
    stw r0, 0x14(r1)
    lfs f1, s10y_d_lbl_8038AE44@l(r0)
    lfd f2, 0x10(r1)
    fsubs f7, f0, f5
    lfs f5, s10y_d_lbl_8038AE28@l(r0)
    fsubs f0, f2, f4
    lfs f2, 0x0(r3)
    lfs f4, 0x0(r5)
    lfs f6, 0x4(r5)
    fdivs f11, f7, f0
    lfs f9, 0x4(r3)
    lfs f10, s10y_d_lbl_8038AE48@l(r0)
    lfs f0, s10y_d_lbl_8038AE4C@l(r0)
    fmuls f7, f3, f11
    fsubs f3, f5, f11
    fsubs f8, f11, f5
    fsubs f1, f1, f7
    fmuls f12, f3, f3
    fadds f3, f5, f7
    fmuls f1, f1, f11
    fmuls f7, f11, f11
    fmuls f3, f3, f12
    fmuls f1, f11, f1
    fmuls f5, f11, f12
    fmuls f7, f8, f7
    fmuls f1, f2, f1
    fmadds f1, f4, f3, f1
    fmadds f1, f6, f5, f1
    fmadds f1, f9, f7, f1
    fmuls f1, f10, f1
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    extsh r0, r0
    L_801796F8:
    sth r0, 0x1c(r4)
    b L_80179A8C
    L_80179700:
    lwzx r10, r3, r10
    addi r12, r8, 0xc
    lfd f2, s10y_d_lbl_8038AE30@l(r0)
    li r11, 0x1
    subi r0, r10, 0x1
    lis r9, 0x4330
    mtctr r0
    cmpwi r10, 0x1
    ble L_80179758
    L_80179724:
    lhz r0, 0x8(r12)
    stw r9, 0x18(r1)
    stw r0, 0x1c(r1)
    lfd f1, 0x18(r1)
    fsubs f1, f1, f2
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_8017974C
    subi r9, r11, 0x1
    b L_8017975C
    L_8017974C:
    addi r12, r12, 0xc
    addi r11, r11, 0x1
    bdnz L_80179724
    L_80179758:
    subi r9, r11, 0x1
    L_8017975C:
    cmpwi r9, -0x1
    bne L_8017976C
    lfs f1, s10y_d_lbl_8038AE2C@l(r0)
    b L_80179820
    L_8017976C:
    mulli r10, r9, 0xc
    addi r9, r9, 0x1
    lis r0, 0x4330
    lfd f2, s10y_d_lbl_8038AE30@l(r0)
    stw r0, 0x18(r1)
    add r10, r8, r10
    mulli r9, r9, 0xc
    lhz r11, 0x8(r10)
    stw r0, 0x10(r1)
    lfd f4, s10y_d_lbl_8038AE38@l(r0)
    add r8, r8, r9
    stw r11, 0x1c(r1)
    lhz r0, 0x8(r8)
    lfd f1, 0x18(r1)
    subf r0, r11, r0
    lfs f3, s10y_d_lbl_8038AE40@l(r0)
    xoris r0, r0, 0x8000
    fsubs f5, f1, f2
    stw r0, 0x14(r1)
    lfs f1, s10y_d_lbl_8038AE44@l(r0)
    lfd f2, 0x10(r1)
    fsubs f8, f0, f5
    lfs f5, s10y_d_lbl_8038AE28@l(r0)
    fsubs f7, f2, f4
    lfs f2, 0x0(r8)
    lfs f4, 0x0(r10)
    lfs f6, 0x4(r10)
    fdivs f10, f8, f7
    lfs f9, 0x4(r8)
    fmuls f7, f3, f10
    fsubs f3, f5, f10
    fsubs f8, f10, f5
    fsubs f1, f1, f7
    fmuls f11, f3, f3
    fadds f3, f5, f7
    fmuls f1, f1, f10
    fmuls f7, f10, f10
    fmuls f3, f3, f11
    fmuls f1, f10, f1
    fmuls f5, f10, f11
    fmuls f7, f8, f7
    fmuls f1, f2, f1
    fmadds f1, f4, f3, f1
    fmadds f1, f6, f5, f1
    fmadds f1, f9, f7, f1
    L_80179820:
    addi r0, r7, 0x1
    stfs f1, 0x0(r4)
    slwi r8, r0, 2
    lfd f2, s10y_d_lbl_8038AE30@l(r0)
    lwzx r0, r6, r8
    li r10, 0x1
    lwzx r9, r3, r8
    lis r8, 0x4330
    add r12, r5, r0
    subi r0, r9, 0x1
    addi r11, r12, 0xc
    mtctr r0
    cmpwi r9, 0x1
    ble L_8017988C
    L_80179858:
    lhz r0, 0x8(r11)
    stw r8, 0x18(r1)
    stw r0, 0x1c(r1)
    lfd f1, 0x18(r1)
    fsubs f1, f1, f2
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_80179880
    subi r8, r10, 0x1
    b L_80179890
    L_80179880:
    addi r11, r11, 0xc
    addi r10, r10, 0x1
    bdnz L_80179858
    L_8017988C:
    subi r8, r10, 0x1
    L_80179890:
    cmpwi r8, -0x1
    bne L_801798A0
    lfs f1, s10y_d_lbl_8038AE2C@l(r0)
    b L_80179954
    L_801798A0:
    mulli r9, r8, 0xc
    addi r8, r8, 0x1
    lis r0, 0x4330
    lfd f2, s10y_d_lbl_8038AE30@l(r0)
    stw r0, 0x18(r1)
    add r9, r12, r9
    mulli r8, r8, 0xc
    lhz r10, 0x8(r9)
    stw r0, 0x10(r1)
    lfd f4, s10y_d_lbl_8038AE38@l(r0)
    add r8, r12, r8
    stw r10, 0x1c(r1)
    lhz r0, 0x8(r8)
    lfd f1, 0x18(r1)
    subf r0, r10, r0
    lfs f3, s10y_d_lbl_8038AE40@l(r0)
    xoris r0, r0, 0x8000
    fsubs f5, f1, f2
    stw r0, 0x14(r1)
    lfs f1, s10y_d_lbl_8038AE44@l(r0)
    lfd f2, 0x10(r1)
    fsubs f8, f0, f5
    lfs f5, s10y_d_lbl_8038AE28@l(r0)
    fsubs f7, f2, f4
    lfs f2, 0x0(r8)
    lfs f4, 0x0(r9)
    lfs f6, 0x4(r9)
    fdivs f10, f8, f7
    lfs f9, 0x4(r8)
    fmuls f7, f3, f10
    fsubs f3, f5, f10
    fsubs f8, f10, f5
    fsubs f1, f1, f7
    fmuls f11, f3, f3
    fadds f3, f5, f7
    fmuls f1, f1, f10
    fmuls f7, f10, f10
    fmuls f3, f3, f11
    fmuls f1, f10, f1
    fmuls f5, f10, f11
    fmuls f7, f8, f7
    fmuls f1, f2, f1
    fmadds f1, f4, f3, f1
    fmadds f1, f6, f5, f1
    fmadds f1, f9, f7, f1
    L_80179954:
    addi r0, r7, 0x2
    stfs f1, 0x4(r4)
    slwi r8, r0, 2
    lfd f2, s10y_d_lbl_8038AE30@l(r0)
    lwzx r0, r6, r8
    li r7, 0x1
    lwzx r6, r3, r8
    lis r3, 0x4330
    add r8, r5, r0
    subi r0, r6, 0x1
    addi r5, r8, 0xc
    mtctr r0
    cmpwi r6, 0x1
    ble L_801799C0
    L_8017998C:
    lhz r0, 0x8(r5)
    stw r3, 0x18(r1)
    stw r0, 0x1c(r1)
    lfd f1, 0x18(r1)
    fsubs f1, f1, f2
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_801799B4
    subi r3, r7, 0x1
    b L_801799C4
    L_801799B4:
    addi r5, r5, 0xc
    addi r7, r7, 0x1
    bdnz L_8017998C
    L_801799C0:
    subi r3, r7, 0x1
    L_801799C4:
    cmpwi r3, -0x1
    bne L_801799D4
    lfs f0, s10y_d_lbl_8038AE2C@l(r0)
    b L_80179A88
    L_801799D4:
    mulli r5, r3, 0xc
    addi r3, r3, 0x1
    lis r0, 0x4330
    lfd f2, s10y_d_lbl_8038AE30@l(r0)
    stw r0, 0x18(r1)
    add r5, r8, r5
    mulli r3, r3, 0xc
    lhz r6, 0x8(r5)
    stw r0, 0x10(r1)
    lfd f3, s10y_d_lbl_8038AE38@l(r0)
    add r3, r8, r3
    stw r6, 0x1c(r1)
    lhz r0, 0x8(r3)
    lfd f1, 0x18(r1)
    subf r0, r6, r0
    lfs f4, s10y_d_lbl_8038AE40@l(r0)
    xoris r0, r0, 0x8000
    fsubs f5, f1, f2
    stw r0, 0x14(r1)
    lfs f1, s10y_d_lbl_8038AE44@l(r0)
    lfd f2, 0x10(r1)
    fsubs f7, f0, f5
    lfs f6, s10y_d_lbl_8038AE28@l(r0)
    fsubs f0, f2, f3
    lfs f2, 0x0(r3)
    lfs f3, 0x0(r5)
    lfs f5, 0x4(r5)
    fdivs f9, f7, f0
    lfs f8, 0x4(r3)
    fmuls f10, f4, f9
    fsubs f4, f6, f9
    fsubs f7, f9, f6
    fsubs f0, f1, f10
    fmuls f4, f4, f4
    fadds f1, f6, f10
    fmuls f0, f0, f9
    fmuls f6, f9, f9
    fmuls f1, f1, f4
    fmuls f0, f9, f0
    fmuls f4, f9, f4
    fmuls f6, f7, f6
    fmuls f0, f2, f0
    fmadds f0, f3, f1, f0
    fmadds f0, f5, f4, f0
    fmadds f0, f8, f6, f0
    L_80179A88:
    stfs f0, 0x8(r4)
    L_80179A8C:
    addi r1, r1, 0x20
    blr
}
