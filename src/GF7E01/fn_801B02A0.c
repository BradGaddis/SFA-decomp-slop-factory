#include "types.h"

extern u8 cr0[];
extern u8 lbl_8021A020[];
extern u8 lbl_8021A028[];
extern u8 lbl_80297480[];

asm void fn_801B02A0(void) {
    nofralloc
    stwu r1, -0x30(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    lis r5, lbl_80297480@ha
    li r0, 0x6
    addi r5, r5, lbl_80297480@l
    lwz r8, 0x48(r3)
    mr r7, r5
    psq_lu f1, 0x0(r7), 0, 0
    psq_lu f2, 0x8(r7), 0, 0
    psq_lu f3, 0x8(r7), 0, 0
    psq_lu f4, 0x8(r7), 0, 0
    psq_lu f5, 0x8(r7), 0, 0
    psq_lu f6, 0x8(r7), 0, 0
    lwz r6, 0x2c(r3)
    lwz r7, 0x30(r3)
    mtctr r0
    L_801B02E8:
    cmpwi r4, 0x0
    bge L_801B0600
    lbz r0, 0x0(r3)
    extsb. r0, r0
    bne L_801B03D8
    lis r5, lbl_8021A028@ha
    lfs f7, 0x0(r6)
    lfd f0, lbl_8021A028@l(r5)
    lwz r9, 0x0(r7)
    fcmpo cr0, f7, f0
    bge L_801B0334
    lis r5, lbl_8021A020@ha
    lfs f0, lbl_8021A020@l(r5)
    fsubs f0, f7, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    extsh r0, r0
    b L_801B0350
    L_801B0334:
    lis r5, lbl_8021A020@ha
    lfs f0, lbl_8021A020@l(r5)
    fadds f0, f0, f7
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    extsh r0, r0
    L_801B0350:
    rlwimi r0, r0, 16, 0, 15
    stw r0, 0x7c(r9)
    stw r0, 0x78(r9)
    stw r0, 0x74(r9)
    stw r0, 0x70(r9)
    stw r0, 0x6c(r9)
    stw r0, 0x68(r9)
    stw r0, 0x64(r9)
    stw r0, 0x60(r9)
    stw r0, 0x5c(r9)
    stw r0, 0x58(r9)
    stw r0, 0x54(r9)
    stw r0, 0x50(r9)
    stw r0, 0x4c(r9)
    stw r0, 0x48(r9)
    stw r0, 0x44(r9)
    stw r0, 0x40(r9)
    stw r0, 0x3c(r9)
    stw r0, 0x38(r9)
    stw r0, 0x34(r9)
    stw r0, 0x30(r9)
    stw r0, 0x2c(r9)
    stw r0, 0x28(r9)
    stw r0, 0x24(r9)
    stw r0, 0x20(r9)
    stw r0, 0x1c(r9)
    stw r0, 0x18(r9)
    stw r0, 0x14(r9)
    stw r0, 0x10(r9)
    stw r0, 0xc(r9)
    stw r0, 0x8(r9)
    stw r0, 0x4(r9)
    stw r0, 0x0(r9)
    b L_801B0600
    L_801B03D8:
    lwz r9, 0x0(r7)
    subi r5, r6, 0x8
    subi r31, r8, 0x8
    li r0, 0x4
    L_801B03E8:
    psq_lu f0, 0x8(r5), 0, 0
    psq_lu f7, 0x8(r5), 0, 0
    psq_lu f8, 0x8(r5), 0, 0
    psq_lu f9, 0x8(r5), 0, 0
    psq_lu f10, 0x8(r5), 0, 0
    psq_lu f11, 0x8(r5), 0, 0
    psq_lu f12, 0x8(r5), 0, 0
    psq_lu f13, 0x8(r5), 0, 0
    ps_sub f31, f8, f12
    ps_add f12, f8, f12
    ps_sub f8, f0, f10
    ps_mul f31, f31, f1
    ps_add f10, f0, f10
    ps_sub f31, f31, f12
    ps_sub f0, f10, f12
    ps_add f12, f10, f12
    ps_sub f10, f8, f31
    ps_add f31, f8, f31
    ps_sub f8, f11, f9
    ps_add f9, f11, f9
    ps_sub f11, f7, f13
    ps_add f13, f7, f13
    ps_sub f7, f13, f9
    ps_add f9, f13, f9
    ps_sub f13, f8, f11
    ps_mul f11, f11, f3
    ps_mul f8, f8, f2
    ps_mul f13, f13, f4
    ps_mul f7, f7, f1
    ps_sub f11, f11, f13
    ps_sub f8, f8, f13
    ps_sub f13, f12, f9
    ps_sub f11, f11, f9
    ps_add f9, f12, f9
    ps_sub f7, f7, f11
    ps_sub f12, f31, f11
    ps_add f11, f31, f11
    ps_sub f8, f8, f7
    ps_sub f31, f0, f8
    ps_add f8, f0, f8
    ps_sub f0, f10, f7
    ps_add f7, f10, f7
    ps_merge00 f10, f9, f11
    psq_stu f10, 0x8(r31), 0, 0
    ps_merge00 f10, f7, f8
    psq_stu f10, 0x8(r31), 0, 0
    ps_merge00 f10, f31, f0
    psq_stu f10, 0x8(r31), 0, 0
    ps_merge00 f10, f12, f13
    psq_stu f10, 0x8(r31), 0, 0
    ps_merge11 f10, f9, f11
    psq_stu f10, 0x8(r31), 0, 0
    ps_merge11 f10, f7, f8
    psq_stu f10, 0x8(r31), 0, 0
    ps_merge11 f10, f31, f0
    psq_stu f10, 0x8(r31), 0, 0
    ps_merge11 f10, f12, f13
    subic. r0, r0, 0x1
    psq_stu f10, 0x8(r31), 0, 0
    bgt L_801B03E8
    mr r31, r9
    mr r5, r8
    li r0, 0x4
    L_801B04E4:
    psq_lu f0, 0x0(r5), 0, 0
    psq_lu f11, 0x20(r5), 0, 0
    psq_lu f12, 0x20(r5), 0, 0
    psq_lu f9, 0x20(r5), 0, 0
    psq_lu f31, 0x20(r5), 0, 0
    psq_lu f8, 0x20(r5), 0, 0
    psq_lu f13, 0x20(r5), 0, 0
    psq_lu f7, 0x20(r5), 0, 0
    ps_sub f10, f12, f13
    ps_add f13, f12, f13
    ps_sub f12, f0, f31
    ps_mul f10, f10, f1
    ps_add f31, f0, f31
    ps_sub f10, f10, f13
    ps_sub f0, f31, f13
    ps_add f13, f31, f13
    ps_sub f31, f12, f10
    ps_add f10, f12, f10
    ps_sub f12, f8, f9
    ps_add f9, f8, f9
    ps_sub f8, f11, f7
    ps_add f7, f11, f7
    ps_sub f11, f7, f9
    ps_add f9, f7, f9
    ps_sub f7, f12, f8
    ps_mul f8, f8, f3
    ps_mul f12, f12, f2
    ps_mul f7, f7, f4
    ps_mul f11, f11, f1
    ps_sub f8, f8, f7
    ps_sub f12, f12, f7
    ps_sub f7, f13, f9
    ps_sub f8, f8, f9
    ps_add f9, f13, f9
    ps_sub f11, f11, f8
    ps_sub f13, f10, f8
    ps_add f8, f10, f8
    ps_sub f12, f12, f11
    ps_sub f10, f0, f12
    ps_add f12, f0, f12
    ps_sub f0, f31, f11
    ps_add f11, f31, f11
    ps_sel f31, f9, f5, f6
    ps_add f9, f9, f31
    ps_sel f31, f8, f5, f6
    ps_add f8, f8, f31
    ps_sel f31, f11, f5, f6
    ps_add f11, f11, f31
    psq_stu f9, 0x0(r31), 0, 7
    ps_sel f31, f12, f5, f6
    ps_add f12, f12, f31
    psq_stu f8, 0x10(r31), 0, 7
    ps_sel f31, f10, f5, f6
    psq_stu f11, 0x10(r31), 0, 7
    ps_add f10, f10, f31
    psq_stu f12, 0x10(r31), 0, 7
    ps_sel f31, f0, f5, f6
    ps_add f0, f0, f31
    ps_sel f31, f13, f5, f6
    psq_stu f10, 0x10(r31), 0, 7
    ps_add f13, f13, f31
    psq_stu f0, 0x10(r31), 0, 7
    ps_sel f31, f7, f5, f6
    psq_stu f13, 0x10(r31), 0, 7
    ps_add f7, f7, f31
    subic. r0, r0, 0x1
    psq_stu f7, 0x10(r31), 0, 7
    ble L_801B0600
    subi r5, r5, 0xd8
    subi r31, r31, 0x6c
    b L_801B04E4
    L_801B0600:
    slwi r4, r4, 1
    addi r6, r6, 0x100
    addi r7, r7, 0x4
    addi r3, r3, 0x1
    bdnz L_801B02E8
    psq_l f31, 0x28(r1), 0, 0
    lfd f31, 0x20(r1)
    lwz r31, 0x1c(r1)
    addi r1, r1, 0x30
    blr
}
